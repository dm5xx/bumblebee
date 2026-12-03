#include "web/RestApi.h"

#include "config/RuleJson.h"
#include "config/SettingsValidator.h"
#include "core/RuleValidator.h"
#include "util/Log.h"

namespace bumblebxx {

namespace {

// 32 rules with two 100 character URLs and 20 placeholders serialize to roughly 13 KB; backups
// are pretty-printed.
constexpr size_t kMaxJsonBody = 20480;

}  // namespace

void RestApi::begin() {
  get("/api/state", &RestApi::getState);
  get("/api/rules", &RestApi::getRules);
  get("/api/connection", &RestApi::getConnection);
  get("/api/settings", &RestApi::getSettings);
  get("/api/backup", &RestApi::getBackup);
  get("/api/fires", &RestApi::getFires);
  get("/api/bridge", &RestApi::getBridge);

  post("/api/rules", &RestApi::postRules);
  post("/api/fire", &RestApi::postFire);
  post("/api/connection", &RestApi::postConnection);
  post("/api/bridge", &RestApi::postBridge);
  post("/api/network", &RestApi::postNetwork);
  post("/api/auth", &RestApi::postAuth);
  post("/api/options", &RestApi::postOptions);
  post("/api/reboot", &RestApi::postReboot);
  post("/api/backup", &RestApi::postBackup);
  post("/api/factory-reset", &RestApi::postFactoryReset);
}

void RestApi::get(const char* path, void (RestApi::*handler)(HttpRequest&)) {
  server_.on("GET", path, [this, handler](HttpRequest& request) { (this->*handler)(request); });
}

void RestApi::post(const char* path, JsonHandler handler) {
  server_.on("POST", path, [this, handler](HttpRequest& request) {
    const mg_str body = request.body();
    if (body.len > kMaxJsonBody) {
      request.sendError("Request too large", 413);
      return;
    }
    JsonDocument doc;
    if (body.len > 0 && deserializeJson(doc, body.buf, body.len)) {
      request.sendError("Invalid JSON");
      return;
    }
    (this->*handler)(request, doc.as<JsonVariantConst>());
  });
}

void RestApi::getState(HttpRequest& request) {
  JsonDocument doc;
  deps_.state.write(doc.to<JsonObject>());
  request.sendJson(doc);
}

void RestApi::getRules(HttpRequest& request) {
  JsonDocument doc;
  doc["maxRules"] = kMaxRules;
  doc["maxUrlLength"] = kMaxRuleUrlLength;
  doc["maxExpandedUrlLength"] = kMaxUrlLength;
  doc["maxPlaceholders"] = kMaxPlaceholders;
  doc["maxPlaceholderName"] = kMaxPlaceholderName;
  doc["maxPlaceholderValue"] = kMaxPlaceholderValue;
  doc["frequencyRules"] = deps_.radios.bandOnlyChannels() == 0;
  const SourceId source = deps_.radios.activeId();
  doc["source"] = sourceKey(source);
  writeSourceView(doc.as<JsonObject>(), source);
  const ChannelBlock& block = channelsOf(source);
  JsonArray channels = doc["channels"].to<JsonArray>();
  for (size_t i = 0; i < block.count; ++i) {
    JsonObject channel = channels.add<JsonObject>();
    channel["bit"] = block.first + i;
    channel["name"] = channelName(block.first + i);
  }
  writeBandPlan(doc["bands"].to<JsonArray>());
  writePlaceholders(doc["placeholders"].to<JsonArray>(), deps_.ruleEngine.placeholders());
  writeRules(doc["rules"].to<JsonArray>(), deps_.ruleEngine.rules());
  request.sendJson(doc);
}

bool RestApi::readRules(HttpRequest& request, JsonVariantConst body, RuleList& rules, PlaceholderList& placeholders) {
  std::string error;
  if (!readPlaceholders(body["placeholders"], placeholders)) {
    request.sendError("Expected \"placeholders\":[{\"name\":\"...\",\"value\":\"...\"}]");
    return false;
  }
  if (!validatePlaceholders(placeholders, error)) {
    request.sendError(error.c_str());
    return false;
  }

  JsonArrayConst items = body["rules"].as<JsonArrayConst>();
  if (items.isNull()) {
    request.sendError("Expected \"rules\":[...]");
    return false;
  }
  if (items.size() > kMaxRules) {
    request.sendError("Too many rules");
    return false;
  }

  rules.clear();
  rules.reserve(items.size());
  for (JsonObjectConst item : items) {
    if (!readRule(item, rules.emplace_back())) {
      const String error = "Rule " + String(rules.size()) + ": invalid entry";
      request.sendError(error.c_str());
      return false;
    }
  }

  if (!validateRules(rules, error, deps_.radios.bandOnlyChannels(), placeholders, deps_.radios.ruleChannels())) {
    request.sendError(error.c_str());
    return false;
  }
  return true;
}

void RestApi::postRules(HttpRequest& request, JsonVariantConst body) {
  RuleList rules;
  PlaceholderList placeholders;
  if (!readRules(request, body, rules, placeholders)) return;
  deps_.ruleEngine.setPlaceholders(placeholders);
  deps_.ruleEngine.setRules(rules, millis());
  deps_.saver.requestRulesSave();
  request.sendOk();
}

void RestApi::getBackup(HttpRequest& request) {
  JsonDocument doc;
  doc["type"] = "bumblebxx-backup";
  doc["version"] = 1;
  doc["firmware"] = BUMBLEBXX_VERSION;
  // Rules use the channels of this source.
  doc["source"] = sourceKey(deps_.radios.activeId());
  doc["flex"]["host"] = deps_.settings.flex.host;
  doc["flex"]["port"] = deps_.settings.flex.port;
  doc["options"]["hotSwitchProtect"] = deps_.settings.hotSwitchProtect;
  writePlaceholders(doc["placeholders"].to<JsonArray>(), deps_.ruleEngine.placeholders());
  writeRules(doc["rules"].to<JsonArray>(), deps_.ruleEngine.rules());

  std::string body;
  serializeJsonPretty(doc, body);
  request.send(200, "application/json", body.data(), body.size(),
               "Content-Disposition: attachment; filename=\"bumblebxx-backup.json\"\r\n");
}

void RestApi::postBackup(HttpRequest& request, JsonVariantConst body) {
  if (body["type"] != "bumblebxx-backup" || body["version"] != 1) {
    request.sendError("Not a Bumblebxx backup (version 1)");
    return;
  }
  // Backups without "source" were made when Flex was the only source.
  SourceId backupSource = SourceId::Flex;
  if (!body["source"].isNull() && !parseSourceKey(body["source"].as<const char*>(), backupSource)) {
    request.sendError("Unknown source in backup");
    return;
  }
  if (backupSource != deps_.radios.activeId()) {
    const String error = String("The backup is for source ") + sourceKey(backupSource) +
                         ": choose that source on the Connect page first";
    request.sendError(error.c_str());
    return;
  }

  RuleList rules;
  PlaceholderList placeholders;
  if (!readRules(request, body, rules, placeholders)) return;

  const bool hasFlex = body["flex"].is<JsonObjectConst>();
  String host = body["flex"]["host"] | "";
  host.trim();
  const long port = body["flex"]["port"] | 4992L;
  if (hasFlex) {
    String error;
    if (!validateFlexEndpoint(host, port, error)) {
      request.sendError(error.c_str());
      return;
    }
  }

  deps_.ruleEngine.setPlaceholders(placeholders);
  deps_.ruleEngine.setRules(rules, millis());
  deps_.saver.requestRulesSave();
  if (hasFlex) {
    deps_.settings.flex.host = host;
    deps_.settings.flex.port = static_cast<uint16_t>(port);
    deps_.saver.requestSettingsSave();
    deps_.radioEndpoint.setEndpoint(host.c_str(), static_cast<uint16_t>(port));
  }
  if (body["options"]["hotSwitchProtect"].is<bool>()) setHotSwitchProtect(body["options"]["hotSwitchProtect"].as<bool>());
  BB_LOG("Backup restored: %u rules, %u placeholders", static_cast<unsigned>(rules.size()),
         static_cast<unsigned>(placeholders.size()));
  request.sendOk();
}

void RestApi::postFactoryReset(HttpRequest& request, JsonVariantConst body) {
  if (body["confirm"] != "RESET") {
    request.sendError("Confirmation missing");
    return;
  }
  request.sendOk(true);
  deps_.saver.requestFactoryReset();
}

void RestApi::postFire(HttpRequest& request, JsonVariantConst body) {
  const std::string url = body["url"] | "";
  std::string error;
  if (!isValidHttpUrl(url, error)) {
    request.sendError(error.c_str());
    return;
  }
  deps_.urlTrigger.fire(url);
  request.sendOk();
}

void RestApi::getFires(HttpRequest& request) {
  JsonDocument doc;
  writeFireHistory(doc.to<JsonObject>(), deps_.fireLog.history(), deps_.ruleEngine);
  request.sendJson(doc);
}

void RestApi::getConnection(HttpRequest& request) {
  const IRadioSource& radio = deps_.radios.active();
  InfoList info;
  radio.describe(info);

  JsonDocument doc;
  doc["source"] = sourceKey(deps_.radios.activeId());
  doc["name"] = radio.name();
  doc["link"] = radioLinkName(radio.state().link);
  doc["host"] = deps_.settings.flex.host;
  doc["port"] = deps_.settings.flex.port;
  JsonObject civ = doc["civ"].to<JsonObject>();
  civ["rigAddress"] = deps_.settings.civ.rigAddress;
  civ["controllerAddress"] = deps_.settings.civ.controllerAddress;
  civ["baud"] = deps_.settings.civ.baud;
  civ["pollMs"] = deps_.settings.civ.pollMs;
  JsonArray items = doc["info"].to<JsonArray>();
  for (const auto& entry : info) {
    JsonArray pair = items.add<JsonArray>();
    pair.add(entry.first);
    pair.add(entry.second);
  }
  request.sendJson(doc);
}

void RestApi::postConnection(HttpRequest& request, JsonVariantConst body) {
  SourceId source = deps_.radios.activeId();
  if (!body["source"].isNull() && !parseSourceKey(body["source"].as<const char*>(), source)) {
    request.sendError("Source must be \"flex\" or \"civ\"");
    return;
  }
  String host = body["host"] | "";
  host.trim();
  const long port = body["port"] | 4992L;
  String error;
  if (!validateFlexEndpoint(host, port, error)) {
    request.sendError(error.c_str());
    return;
  }
  const CivSettings& current = deps_.settings.civ;
  const long rigAddress = body["civ"]["rigAddress"] | static_cast<long>(current.rigAddress);
  const long controllerAddress = body["civ"]["controllerAddress"] | static_cast<long>(current.controllerAddress);
  const long baud = body["civ"]["baud"] | static_cast<long>(current.baud);
  const long pollMs = body["civ"]["pollMs"] | static_cast<long>(current.pollMs);
  if (!validateCiv(rigAddress, controllerAddress, baud, pollMs, error)) {
    request.sendError(error.c_str());
    return;
  }

  deps_.settings.flex.host = host;
  deps_.settings.flex.port = static_cast<uint16_t>(port);
  deps_.settings.civ.rigAddress = static_cast<uint8_t>(rigAddress);
  deps_.settings.civ.controllerAddress = static_cast<uint8_t>(controllerAddress);
  deps_.settings.civ.baud = static_cast<uint32_t>(baud);
  deps_.settings.civ.pollMs = static_cast<uint16_t>(pollMs);
  deps_.radioEndpoint.setEndpoint(host.c_str(), static_cast<uint16_t>(port));

  if (source == deps_.radios.activeId()) {
    deps_.saver.requestSettingsSave();
    request.sendOk();
    return;
  }
  // Rules address the channels of one source: a new source starts without rules.
  BB_LOG("Source changed to %s: rules cleared, rebooting", sourceKey(source));
  deps_.settings.source = source;
  deps_.ruleEngine.setRules(RuleList(), millis());
  deps_.saver.requestSettingsSave();
  deps_.saver.requestRulesSave();
  request.sendOk(true);
  deps_.system.scheduleReboot(1500);
}

void RestApi::getBridge(HttpRequest& request) {
  const BridgeSettings& settings = deps_.settings.bridge;
  const CivBridge& bridge = deps_.bridge;
  JsonDocument doc;
  doc["enabled"] = settings.enabled;
  doc["address"] = settings.address;
  doc["baud"] = settings.baud;
  doc["intervalS"] = settings.intervalS;
  doc["running"] = bridge.running();
  doc["reason"] = bridge.blockedReason();
  doc["interface"] = bridge.portDescription();
  doc["hasFrequency"] = bridge.rig().hasFrequency();
  doc["frequencyHz"] = bridge.rig().frequencyHz();
  const char* mode = bridge.rig().modeKnown() ? civ::modeName(bridge.rig().mode()) : nullptr;
  doc["mode"] = mode != nullptr ? mode : "";
  doc["framesSent"] = bridge.framesSent();
  doc["pollsAnswered"] = bridge.pollsAnswered();
  request.sendJson(doc);
}

void RestApi::postBridge(HttpRequest& request, JsonVariantConst body) {
  if (!body["enabled"].is<bool>()) {
    request.sendError("Expected \"enabled\": true or false");
    return;
  }
  const long address = body["address"] | -1L;
  const long baud = body["baud"] | -1L;
  const long intervalS = body["intervalS"] | -1L;
  String error;
  if (!validateBridge(address, baud, intervalS, error)) {
    request.sendError(error.c_str());
    return;
  }
  BridgeSettings& settings = deps_.settings.bridge;
  settings.enabled = body["enabled"].as<bool>();
  settings.address = static_cast<uint8_t>(address);
  settings.baud = static_cast<uint32_t>(baud);
  settings.intervalS = static_cast<uint16_t>(intervalS);
  deps_.saver.requestSettingsSave();
  request.sendOk();
}

void RestApi::getSettings(HttpRequest& request) {
  JsonDocument doc;
  writeDeviceInfo(doc.to<JsonObject>(), deps_.settings, deps_.network);
  writeSystemInfo(doc["system"].to<JsonObject>(), deps_.health);
  request.sendJson(doc);
}

void RestApi::postNetwork(HttpRequest& request, JsonVariantConst body) {
  NetworkSettings network;
  network.dhcp = body["dhcp"] | true;
  network.ip = body["ip"] | "";
  network.subnet = body["subnet"] | "";
  network.gateway = body["gateway"] | "";
  network.dns = body["dns"] | "";
  network.ip.trim();
  network.subnet.trim();
  network.gateway.trim();
  network.dns.trim();
  String error;
  if (!validateNetwork(network, error)) {
    request.sendError(error.c_str());
    return;
  }

  deps_.settings.network = network;
  deps_.saver.requestSettingsSave();
  request.sendOk(true);
  deps_.system.scheduleReboot(1500);
}

void RestApi::postAuth(HttpRequest& request, JsonVariantConst body) {
  const String user = body["user"] | "";
  const String password = body["password"] | "";
  String error;
  if (!validateAuth(user, password, error)) {
    request.sendError(error.c_str());
    return;
  }

  deps_.settings.auth.user = user;
  deps_.settings.auth.password = password;
  deps_.saver.requestSettingsSave();
  request.sendOk();
}

void RestApi::postOptions(HttpRequest& request, JsonVariantConst body) {
  if (!body["hotSwitchProtect"].is<bool>()) {
    request.sendError("Expected \"hotSwitchProtect\": true or false");
    return;
  }
  setHotSwitchProtect(body["hotSwitchProtect"].as<bool>());
  request.sendOk();
}

void RestApi::setHotSwitchProtect(bool enabled) {
  if (deps_.settings.hotSwitchProtect == enabled) return;
  deps_.settings.hotSwitchProtect = enabled;
  deps_.ruleEngine.setHotSwitchProtect(enabled);
  deps_.saver.requestSettingsSave();
  BB_LOG("Hotswitch protect %s", enabled ? "on" : "off");
}

void RestApi::postReboot(HttpRequest& request, JsonVariantConst) {
  request.sendOk(true);
  deps_.system.scheduleReboot(1000);
}

}  // namespace bumblebxx
