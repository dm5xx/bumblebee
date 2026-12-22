#include <Arduino.h>
#include <LittleFS.h>

#include "app/ActiveSource.h"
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
#include "net/UdpBeacon.h"
#include "serial/SerialConfigService.h"
#if BUMBLEBXX_SIMULATION
#include "sim/Simulation.h"
#include "sim/SimulationApi.h"
#endif
#include "util/Log.h"
#include "web/FirmwareUpdateApi.h"
#include "web/HttpServer.h"
#include "web/LiveStatePublisher.h"
#include "web/BeaconApi.h"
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

// Only the source the settings select is created (in setup()); the bridges create their engines only when enabled.
ActiveSource activeSource(settings, persistence, ethernet, networkServices.manager());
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

// The CI-V and serial CAT sources can connect: an interface exists, or the simulation firmware plays the rigs.
#if BUMBLEBXX_SIMULATION
constexpr bool kVirtualRigs = true;
#else
constexpr bool kVirtualRigs = false;
#endif

SerialConfigService serialConfig(Serial, settings, persistence, ethernet, activeSource, systemControl);

HttpServer httpServer(settings, networkServices.manager(), health);
UdpBeacon beacon(settings, radios, activeSource, ethernet, networkServices.manager());
StateJsonBuilder stateJson(radios, ruleEngine, urlTrigger, ethernet, health, beacon, persistence);
RestApi restApi(httpServer, RestApiDependencies{settings, persistence, ruleEngine, radios, activeSource, urlTrigger,
                                                urlTrigger, ethernet, stateJson, health, systemControl});
ConnectionApi connectionApi(httpServer,
                            ConnectionApiDependencies{settings, persistence, ruleEngine, radios, activeSource, systemControl,
                                                      civHardware != nullptr || kVirtualRigs,
                                                      catHardware != nullptr || kVirtualRigs});
BridgeApi bridgeApi(httpServer, BridgeApiDependencies{settings, persistence, civBridge, catBridge, systemControl});
BeaconApi beaconApi(httpServer, settings, persistence);
FirmwareUpdateApi firmwareUpdateApi(httpServer, firmwareUpload, firmwareValidation, systemControl);
LiveStatePublisher livePublisher(networkServices.manager(), stateJson, health, kLiveUpdateIntervalMs);

#if BUMBLEBXX_SIMULATION
Simulation simulation(settings, {nullptr, civBridge, civHardware}, {nullptr, catBridge, catHardware});
SimulationApi simulationApi(httpServer, simulation, health);
#endif

void logDiagnostics() {
  static uint32_t lastMs = 0;
  const uint32_t now = millis();
  if (now - lastMs < kDiagnosticsIntervalMs) return;
  lastMs = now;

  // Byte/line counters exist only for the Flex source.
  const FlexRadioSource* flex = activeSource.flex();
  static uint32_t lastRadioBytes = 0, lastRadioLines = 0;
  const uint32_t totalBytes = flex != nullptr ? flex->receivedBytes() : 0;
  const uint32_t totalLines = flex != nullptr ? flex->receivedLines() : 0;
  const uint32_t radioBytes = totalBytes - lastRadioBytes;
  const uint32_t radioLines = totalLines - lastRadioLines;
  lastRadioBytes = totalBytes;
  lastRadioLines = totalLines;

  const CpuMonitor::Report cpu = health.cpu().takeReport();
  BB_LOG("Status: network %s %s | heap free %u, largest block %u, min %u, loop stack free %u | http %d, ws %u"
         " | radio %s, rx %lu B / %lu lines"
         " | cpu core0 %u%% (peak %u%%), core1 %u%% (peak %u%%), loop max %lu ms, %lu loops/s",
         networkStateName(ethernet.state()), ethernet.ipAddress().c_str(), HealthMonitor::freeHeap(), HealthMonitor::largestFreeBlock(),
         health.minFreeHeap(), static_cast<unsigned>(health.loopStackFree()), httpServer.openConnections(),
         static_cast<unsigned>(livePublisher.clientCount()), radioLinkName(radios.active().state().link), static_cast<unsigned long>(radioBytes),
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

  // Only the selected source exists; switching it reboots (ConnectionApi).
  radios.add(settings.source, activeSource.create(settings.source, civHardware, catHardware));
  radios.setActive(settings.source);
  BB_LOG("Source: %s", radios.active().name());
  radios.begin();
  civBridge.setPort(civHardware);
  // Same serial port: the bridge stays blocked while serial CAT is the source.
  catBridge.setPort(catHardware);
  // After setActive(): a bridge creates its engine only when enabled and its port is not the source's.
  civBridge.begin();
  catBridge.begin();
#if BUMBLEBXX_SIMULATION
  simulation.setSources(activeSource.civ(), activeSource.cat());
#endif
  if (activeSource.logger() != nullptr) stateJson.setLoggerStations(&activeSource.logger()->stations());

  restApi.begin();
  connectionApi.begin();
  bridgeApi.begin();
  beaconApi.begin();
  firmwareUpdateApi.begin();
#if BUMBLEBXX_SIMULATION
  simulationApi.begin();
  BB_LOG("Simulation build: enable it on the Settings page");
#endif
  livePublisher.begin(httpServer);
  httpServer.begin();
  // The task watchdog (5 s, panic = restart) checks only CPU0's idle task by default; loop() runs on CPU1, so a hung
  // loop would go unnoticed. The core feeds it after every loop() pass (longest measured pass ~200 ms, flash writes).
  enableLoopWDT();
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
  beacon.loop();
  firmwareUpdateApi.loop();
  firmwareValidation.loop(httpServer.listening());
  livePublisher.loop();
  persistence.loop();
  health.loop();
  systemControl.loop();
  logDiagnostics();
}
