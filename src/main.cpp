#include <Arduino.h>
#include <LittleFS.h>

#include "app/HealthMonitor.h"
#include "app/RadioRuleBridge.h"
#include "app/SystemControl.h"
#include "config/LittleFsSettingsRepository.h"
#include "config/PersistenceService.h"
#include "config/RuleRepository.h"
#include "core/RuleEngine.h"
#include "net/EthernetManager.h"
#include "net/HttpUrlTrigger.h"
#include "net/NetworkServices.h"
#include "radio/FlexRadioSource.h"
#include "serial/SerialConfigService.h"
#include "util/Log.h"
#include "web/HttpServer.h"
#include "web/LiveStatePublisher.h"
#include "web/RestApi.h"
#include "web/StateJson.h"

using namespace bumblebee;

namespace {

constexpr uint32_t kRuleDebounceMs = 500;
constexpr uint32_t kHttpTimeoutMs = 5000;
constexpr uint32_t kLiveUpdateIntervalMs = 200;
constexpr uint32_t kDiagnosticsIntervalMs = 60000;

Settings settings;
LittleFsSettingsRepository settingsRepository("/settings.json");
LittleFsRuleRepository ruleRepository("/rules.json");
SystemControl systemControl;
HealthMonitor health(systemControl);

EthernetManager ethernet(settings);
NetworkServices networkServices(settings, ethernet);

HttpUrlTrigger urlTrigger(ethernet, networkServices.manager(), kHttpTimeoutMs);
RuleEngine ruleEngine(urlTrigger, kRuleDebounceMs);
PersistenceService persistence(settings, settingsRepository, ruleEngine, ruleRepository, systemControl);

FlexRadioSource flexRadio(ethernet, networkServices.manager());
RadioRuleBridge radioRuleBridge(ruleEngine);

SerialConfigService serialConfig(Serial, settings, persistence, ethernet, flexRadio, systemControl);

HttpServer httpServer(settings, networkServices.manager());
StateJsonBuilder stateJson(flexRadio, ruleEngine, urlTrigger, ethernet);
RestApi restApi(httpServer, RestApiDependencies{settings, persistence, ruleEngine, flexRadio, flexRadio, urlTrigger,
                                                urlTrigger, ethernet, stateJson, health, systemControl});
LiveStatePublisher livePublisher(networkServices.manager(), stateJson, kLiveUpdateIntervalMs);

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
  BB_LOG("Bumblebee %s", BUMBLEBEE_VERSION);
  health.begin();

  if (!LittleFS.begin(true)) BB_LOG("LittleFS mount failed, using defaults");
  if (!settingsRepository.load(settings)) BB_LOG("No stored settings, using defaults");

  RuleList rules;
  PlaceholderList placeholders;
  ruleRepository.load(rules, placeholders);
  ruleEngine.setPlaceholders(placeholders);
  ruleEngine.setRules(rules, millis());
  ruleEngine.setHotSwitchProtect(settings.hotSwitchProtect);
  BB_LOG("%u rules, %u placeholders loaded, hotswitch protect %s", static_cast<unsigned>(rules.size()),
         static_cast<unsigned>(placeholders.size()), settings.hotSwitchProtect ? "on" : "off");

  networkServices.begin();
  ethernet.begin();

  flexRadio.setListener(&radioRuleBridge);
  flexRadio.setEndpoint(settings.flex.host.c_str(), settings.flex.port);
  flexRadio.begin();

  restApi.begin();
  livePublisher.begin(httpServer);
  httpServer.begin();
}

void loop() {
  serialConfig.loop();
  ethernet.loop();
  networkServices.loop();
  flexRadio.loop();
  ruleEngine.tick(millis());
  urlTrigger.loop();
  livePublisher.loop();
  persistence.loop();
  health.loop();
  systemControl.loop();
  logDiagnostics();
}
