#include "web/RestApi.h"

#include "config/RuleJson.h"
#include "config/SettingsRequests.h"
#include "config/SettingsValidator.h"
#include "core/RuleValidator.h"
#include "util/Log.h"
#include "web/TrialGuard.h"

namespace bumblebxx {

void RestApi::begin() {
  routes_.get("/api/state", [this](HttpRequest& request) { getState(request); });
  routes_.get("/api/rules", [this](HttpRequest& request) { getRules(request); });
  routes_.get("/api/settings", [this](HttpRequest& request) { getSettings(request); });
  routes_.get("/api/backup", [this](HttpRequest& request) { getBackup(request); });
  routes_.get("/api/fires", [this](HttpRequest& request) { getFires(request); });

  routes_.post("/api/rules", [this](HttpRequest& request, JsonVariantConst body) { postRules(request, body); });
  routes_.post("/api/fire", [this](HttpRequest& request, JsonVariantConst body) { postFire(request, body); });
  routes_.post("/api/network", [this](HttpRequest& request, JsonVariantConst body) { postNetwork(request, body); });
  routes_.post("/api/auth", [this](HttpRequest& request, JsonVariantConst body) { postAuth(request, body); });
  routes_.post("/api/options", [this](HttpRequest& request, JsonVariantConst body) { postOptions(request, body); });
  routes_.post("/api/reboot", [this](HttpRequest& request, JsonVariantConst body) { postReboot(request, body); });
  routes_.post("/api/backup", [this](HttpRequest& request, JsonVariantConst body) { postBackup(request, body); });
  routes_.post("/api/factory-reset", [this](HttpRequest& request, JsonVariantConst body) { postFactoryReset(request, body); });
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
  // Every source, also those that are off: their rules are kept and rest.
  JsonArray sources = doc["sources"].to<JsonArray>();
  for (size_t s = 0; s < kSourceCount; ++s) {
    const SourceId id = static_cast<SourceId>(s);
    const ChannelBlock& block = channelsOf(id);
    JsonObject source = sources.add<JsonObject>();
    source["key"] = sourceKey(id);
    source["name"] = sourceName(id);
    source["enabled"] = deps_.radios.enabled(id);
    source["frequencyRules"] = (deps_.radios.bandOnlyChannels() & channelMaskOf(id)) == 0;
    writeSourceView(source, id);
    JsonArray channels = source["channels"].to<JsonArray>();
    for (size_t i = 0; i < deps_.radios.ruleChannelCount(id); ++i) {
      JsonObject channel = channels.add<JsonObject>();
      channel["bit"] = block.first + i;
      channel["name"] = channelName(block.first + i);
    }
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
  doc["version"] = 2;
  doc["firmware"] = BUMBLEBXX_VERSION;
  doc["flex"]["host"] = deps_.settings.flex.host;
  doc["flex"]["port"] = deps_.settings.flex.port;
  doc["tci"]["host"] = deps_.settings.tci.host;
  doc["tci"]["port"] = deps_.settings.tci.port;
  doc["options"]["hotSwitchProtect"] = deps_.settings.hotSwitchProtect;
  writePlaceholders(doc["placeholders"].to<JsonArray>(), deps_.ruleEngine.placeholders());
  writeRules(doc["rules"].to<JsonArray>(), deps_.ruleEngine.rules());

  request.sendJson(doc, 200, "Content-Disposition: attachment; filename=\"bumblebxx-backup.json\"\r\n", true);
}

void RestApi::postBackup(HttpRequest& request, JsonVariantConst body) {
  if (body["type"] != "bumblebxx-backup" || (body["version"] != 1 && body["version"] != 2)) {
    request.sendError("Not a Bumblebxx backup (version 1 or 2)");
    return;
  }
  // Version 1 holds the rules of one source ("source"). Channel numbers never change, so its rules fit as they are;
  // rules of a source that is off rest until it is switched on.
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

  TciSettings tci = deps_.settings.tci;
  String tciError;
  if (!readTciRequest(body["tci"], deps_.settings.tci, tci, tciError)) {
    request.sendError(tciError.c_str());
    return;
  }

  deps_.ruleEngine.setPlaceholders(placeholders);
  deps_.ruleEngine.setRules(rules, millis());
  deps_.saver.requestRulesSave();
  if (body["tci"].is<JsonObjectConst>()) {
    deps_.settings.tci = tci;
    deps_.saver.requestSettingsSave();
    deps_.tciEndpoint.setEndpoint(tci.host.c_str(), tci.port);
  }
  if (hasFlex) {
    deps_.settings.flex.host = host;
    deps_.settings.flex.port = static_cast<uint16_t>(port);
    deps_.saver.requestSettingsSave();
    deps_.flexEndpoint.setEndpoint(host.c_str(), static_cast<uint16_t>(port));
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
  if (refusedOnTrial(request, deps_.system)) return;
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

void RestApi::getSettings(HttpRequest& request) {
  JsonDocument doc;
  writeDeviceInfo(doc.to<JsonObject>(), deps_.settings, deps_.network);
  writeSystemInfo(doc["system"].to<JsonObject>(), deps_.health);
  request.sendJson(doc);
}

void RestApi::postNetwork(HttpRequest& request, JsonVariantConst body) {
  if (refusedOnTrial(request, deps_.system)) return;  // saving restarts the device
  String error;
  if (!applyNetworkRequest(body, deps_.settings, error)) {
    request.sendError(error.c_str());
    return;
  }
  deps_.saver.requestSettingsSave();
  request.sendOk(true);
  deps_.system.scheduleReboot(1500);
}

void RestApi::postAuth(HttpRequest& request, JsonVariantConst body) {
  String error;
  if (!applyAuthRequest(body, deps_.settings, error)) {
    request.sendError(error.c_str());
    return;
  }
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
  if (refusedOnTrial(request, deps_.system)) return;
  request.sendOk(true);
  deps_.system.scheduleReboot(1000);
}

}  // namespace bumblebxx
