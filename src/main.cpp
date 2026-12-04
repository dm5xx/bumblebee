#include <Arduino.h>
#include <LittleFS.h>

#include "app/CatBridge.h"
#include "app/CivBridge.h"
#include "app/HealthMonitor.h"
#include "app/FirmwareValidation.h"
#include "app/LowMemoryRestart.h"
#include "app/OtaFirmwareWriter.h"
#include "app/QuietCheck.h"
#include "app/RadioHub.h"
#include "app/SystemControl.h"
#include "config/LittleFsSettingsRepository.h"
#include "config/PersistenceService.h"
#include "config/RuleRepository.h"
#include "core/RuleEngine.h"
#include "net/EthernetManager.h"
#include "net/HttpUrlTrigger.h"
#include "net/NetworkServices.h"
#include "radio/CatRadioSource.h"
#include "radio/CivRadioSource.h"
#include "radio/FlexRadioSource.h"
#include "serial/SerialConfigService.h"
#if BUMBLEBXX_SIMULATION
#include "sim/Simulation.h"
#include "sim/SimulationApi.h"
#endif
#include "util/Log.h"
#include "web/FirmwareUpdateApi.h"
#include "web/HttpServer.h"
#include "web/LiveStatePublisher.h"
#include "web/BridgeApi.h"
#include "web/ConnectionApi.h"
#include "web/RestApi.h"
#include "web/StateJson.h"

using namespace bumblebxx;

namespace {

constexpr uint32_t kRuleDebounceMs = 500;
constexpr uint32_t kHttpTimeoutMs = 5000;
constexpr uint32_t kLiveUpdateIntervalMs = 200;
constexpr uint32_t kDiagnosticsIntervalMs = 60000;

Settings settings;
LittleFsSettingsRepository settingsRepository("/settings.json");
LittleFsRuleRepository ruleRepository("/rules.json");
SystemControl systemControl;

EthernetManager ethernet(settings);
NetworkServices networkServices(settings, ethernet);

HttpUrlTrigger urlTrigger(ethernet, networkServices.manager(), kHttpTimeoutMs);
RuleEngine ruleEngine(urlTrigger, kRuleDebounceMs);
PersistenceService persistence(settings, settingsRepository, ruleEngine, ruleRepository, systemControl);

FlexRadioSource flexRadio(ethernet, networkServices.manager());
CivRadioSource civRadio(settings.civ);
CatRadioSource catRadio(settings.cat);
RadioHub radios(ruleEngine);
CivBridge civBridge(radios, settings.bridge);
CatBridge catBridge(radios, settings.serialBridge);

// Low heap: shed web load, then restart at a quiet moment and resume the active rules (core/HeapGuard).
// Firmware update from the web UI into the second app partition, confirmed after a minute (rollback otherwise).
OtaFirmwareWriter firmwareWriter;
FirmwareUpload firmwareUpload(firmwareWriter);
FirmwareValidation firmwareValidation(ethernet);

QuietCheck quietCheck(radios, ruleEngine, urlTrigger, persistence, firmwareUpload);
LowMemoryRestart lowMemoryRestart(ruleEngine, urlTrigger);
HealthMonitor health(systemControl, quietCheck, lowMemoryRestart);

// The CI-V UART: none until the interface hardware and its pins are chosen.
ICivPort* const civHardware = nullptr;
// The serial CAT UART (RS-232 via TTL converter, TX/RX only): none until its pins are chosen.
ICatPort* const catHardware = nullptr;

SerialConfigService serialConfig(Serial, settings, persistence, ethernet, flexRadio, systemControl);

HttpServer httpServer(settings, networkServices.manager(), health);
StateJsonBuilder stateJson(radios, ruleEngine, urlTrigger, ethernet, health);
RestApi restApi(httpServer, RestApiDependencies{settings, persistence, ruleEngine, radios, flexRadio, urlTrigger,
                                                urlTrigger, ethernet, stateJson, health, systemControl});
ConnectionApi connectionApi(httpServer, ConnectionApiDependencies{settings, persistence, ruleEngine, radios, flexRadio,
                                                                  systemControl});
BridgeApi bridgeApi(httpServer, BridgeApiDependencies{settings, persistence, civBridge, catBridge});
FirmwareUpdateApi firmwareUpdateApi(httpServer, firmwareUpload, firmwareValidation, systemControl);
LiveStatePublisher livePublisher(networkServices.manager(), stateJson, health, kLiveUpdateIntervalMs);

#if BUMBLEBXX_SIMULATION
Simulation simulation(settings, {civRadio, civBridge, civHardware}, {catRadio, catBridge, catHardware});
SimulationApi simulationApi(httpServer, simulation, health);
#endif

void logDiagnostics() {
  static uint32_t lastMs = 0;
  const uint32_t now = millis();
  if (now - lastMs < kDiagnosticsIntervalMs) return;
  lastMs = now;

  static uint32_t lastRadioBytes = 0, lastRadioLines = 0;
  const uint32_t radioBytes = flexRadio.receivedBytes() - lastRadioBytes;
  const uint32_t radioLines = flexRadio.receivedLines() - lastRadioLines;
  lastRadioBytes = flexRadio.receivedBytes();
  lastRadioLines = flexRadio.receivedLines();

  const CpuMonitor::Report cpu = health.cpu().takeReport();
  BB_LOG("Status: network %s %s | heap free %u, largest block %u, min %u | http %d, ws %u | radio %s, rx %lu B / %lu lines"
         " | cpu core0 %u%% (peak %u%%), core1 %u%% (peak %u%%), loop max %lu ms, %lu loops/s",
         networkStateName(ethernet.state()), ethernet.ipAddress().c_str(), ESP.getFreeHeap(), ESP.getMaxAllocHeap(),
         health.minFreeHeap(), httpServer.openConnections(), static_cast<unsigned>(livePublisher.clientCount()),
         radioLinkName(flexRadio.state().link), static_cast<unsigned long>(radioBytes),
         static_cast<unsigned long>(radioLines), cpu.averagePercent[0], cpu.peakPercent[0], cpu.averagePercent[1],
         cpu.peakPercent[1], static_cast<unsigned long>(cpu.maxPassUs / 1000), static_cast<unsigned long>(cpu.passesPerS));
}

}  // namespace

void setup() {
  // Holds about 90 ms of input at 115200 baud, enough for slow loop passes.
  Serial.setRxBufferSize(1024);
  Serial.begin(115200);
  Serial.println();
  BB_LOG("Bumblebxx %s", BUMBLEBXX_VERSION);

  if (!LittleFS.begin(true)) BB_LOG("LittleFS mount failed, using defaults");
  if (!settingsRepository.load(settings)) BB_LOG("No stored settings, using defaults");

  RuleList rules;
  PlaceholderList placeholders;
  ruleRepository.load(rules, placeholders);
  ruleEngine.setPlaceholders(placeholders);
  ruleEngine.setRules(rules, millis());
  ruleEngine.setHotSwitchProtect(settings.hotSwitchProtect);
  health.begin(lowMemoryRestart.resumeAfterBoot(millis()));
  firmwareValidation.begin();
  BB_LOG("%u rules, %u placeholders loaded, hotswitch protect %s", static_cast<unsigned>(rules.size()),
         static_cast<unsigned>(placeholders.size()), settings.hotSwitchProtect ? "on" : "off");

  networkServices.begin();
  ethernet.begin();

  flexRadio.setEndpoint(settings.flex.host.c_str(), settings.flex.port);
  civRadio.setPort(civHardware);
  civBridge.setPort(civHardware);
  catRadio.setPort(catHardware);
  // Same serial port: the bridge stays blocked while serial CAT is the source.
  catBridge.setPort(catHardware);
  radios.add(SourceId::Flex, flexRadio);
  radios.add(SourceId::Civ, civRadio);
  radios.add(SourceId::Cat, catRadio);
  radios.setActive(settings.source);
  BB_LOG("Source: %s", radios.active().name());
  radios.begin();

  restApi.begin();
  connectionApi.begin();
  bridgeApi.begin();
  firmwareUpdateApi.begin();
#if BUMBLEBXX_SIMULATION
  simulationApi.begin();
  BB_LOG("Simulation build: enable it on the Settings page");
#endif
  livePublisher.begin(httpServer);
  httpServer.begin();
}

void loop() {
  serialConfig.loop();
  ethernet.loop();
  networkServices.loop();
#if BUMBLEBXX_SIMULATION
  simulation.loop();
#endif
  radios.loop();
  civBridge.loop();
  catBridge.loop();
  ruleEngine.tick(millis());
  urlTrigger.loop();
  firmwareUpdateApi.loop();
  firmwareValidation.loop(httpServer.listening());
  livePublisher.loop();
  persistence.loop();
  health.loop();
  systemControl.loop();
  logDiagnostics();
}
