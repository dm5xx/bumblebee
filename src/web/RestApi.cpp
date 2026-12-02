#include "web/RestApi.h"

#include "config/RuleJson.h"
#include "config/SettingsValidator.h"
#include "core/RuleValidator.h"
#include "util/Log.h"

namespace bumblebee {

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

  post("/api/rules", &RestApi::postRules);
  post("/api/fire", &RestApi::postFire);
  post("/api/connection", &RestApi::postConnection);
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
  doc["frequencyRules"] = deps_.radio.providesExactFrequency();
  doc["sliceCount"] = kSliceCount;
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

  if (!validateRules(rules, error, !deps_.radio.providesExactFrequency(), placeholders)) {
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
  doc["type"] = "bumblebee-backup";
  doc["version"] = 1;
  doc["firmware"] = BUMBLEBEE_VERSION;
  doc["flex"]["host"] = deps_.settings.flex.host;
  doc["flex"]["port"] = deps_.settings.flex.port;
  doc["options"]["hotSwitchProtect"] = deps_.settings.hotSwitchProtect;
  writePlaceholders(doc["placeholders"].to<JsonArray>(), deps_.ruleEngine.placeholders());
  writeRules(doc["rules"].to<JsonArray>(), deps_.ruleEngine.rules());

  std::string body;
  serializeJsonPretty(doc, body);
  request.send(200, "application/json", body.data(), body.size(),
               "Content-Disposition: attachment; filename=\"bumblebee-backup.json\"\r\n");
}

void RestApi::postBackup(HttpRequest& request, JsonVariantConst body) {
  if (body["type"] != "bumblebee-backup" || body["version"] != 1) {
    request.sendError("Not a Bumblebee backup (version 1)");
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
  InfoList info;
  deps_.radio.describe(info);

  JsonDocument doc;
  doc["source"] = deps_.radio.name();
  doc["link"] = radioLinkName(deps_.radio.state().link);
  doc["host"] = deps_.settings.flex.host;
  doc["port"] = deps_.settings.flex.port;
  JsonArray items = doc["info"].to<JsonArray>();
  for (const auto& entry : info) {
    JsonArray pair = items.add<JsonArray>();
    pair.add(entry.first);
    pair.add(entry.second);
  }
  request.sendJson(doc);
}

void RestApi::postConnection(HttpRequest& request, JsonVariantConst body) {
  String host = body["host"] | "";
  host.trim();
  const long port = body["port"] | 4992L;
  String error;
  if (!validateFlexEndpoint(host, port, error)) {
    request.sendError(error.c_str());
    return;
  }

  deps_.settings.flex.host = host;
  deps_.settings.flex.port = static_cast<uint16_t>(port);
  deps_.saver.requestSettingsSave();
  deps_.radioEndpoint.setEndpoint(host.c_str(), static_cast<uint16_t>(port));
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

}  // namespace bumblebee
