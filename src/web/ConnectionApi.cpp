#include "web/ConnectionApi.h"

#include <Arduino.h>

#include <string>

#include "config/SettingsValidator.h"
#include "core/BridgeCommand.h"
#include "core/CatModels.h"
#include "core/CivModels.h"
#include "util/Log.h"

namespace bumblebxx {

namespace {

// Serial CAT rig models (core/CatModels) for the Connect page: family, serial defaults and the handshake hint.
void writeCatModels(JsonArray out) {
  for (size_t i = 0; i < catModelCount(); ++i) {
    const CatModel& model = catModelAt(i);
    JsonObject item = out.add<JsonObject>();
    item["key"] = model.key;
    item["name"] = model.name;
    item["family"] = catFamilyKey(model.family);
    item["maxBaud"] = model.maxBaud;
    item["stopBits"] = model.stopBits;
    item["antennas"] = model.antennas;
    item["readsTransmit"] = model.readsTransmit;
    item["handshake"] = model.hardwareHandshake;
    item["handshakeMenu"] = model.handshakeMenu != nullptr ? model.handshakeMenu : "";
  }
}

}  // namespace

void ConnectionApi::begin() {
  routes_.get("/api/connection", [this](HttpRequest& request) { getConnection(request); });
  routes_.post("/api/connection", [this](HttpRequest& request, JsonVariantConst body) { postConnection(request, body); });
}

void ConnectionApi::getConnection(HttpRequest& request) {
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
  civ["model"] = civModel(deps_.settings.civ.model).key;
  civ["rigAddress"] = deps_.settings.civ.rigAddress;
  civ["controllerAddress"] = deps_.settings.civ.controllerAddress;
  civ["baud"] = deps_.settings.civ.baud;
  civ["pollMs"] = deps_.settings.civ.pollMs;
  // Rig models for the CI-V source and the bridge (core/CivModels).
  JsonArray models = doc["civModels"].to<JsonArray>();
  for (size_t i = 0; i < civModelCount(); ++i) {
    const CivModel& model = civModelAt(i);
    JsonObject item = models.add<JsonObject>();
    item["key"] = model.key;
    item["name"] = model.name;
    item["address"] = model.defaultAddress;
    item["mainSub"] = model.mainSub;
    item["antennas"] = model.antennas;
  }
  JsonObject serial = doc["serial"].to<JsonObject>();
  serial["model"] = catModel(deps_.settings.cat.model).key;
  serial["baud"] = deps_.settings.cat.baud;
  serial["stopBits"] = deps_.settings.cat.stopBits;
  serial["pollMs"] = deps_.settings.cat.pollMs;
  serial["autoInfo"] = deps_.settings.cat.autoInfo;
  writeCatModels(doc["serialModels"].to<JsonArray>());
  JsonObject logger = doc["logger"].to<JsonObject>();
  logger["port"] = deps_.settings.logger.port;
  JsonArray stations = logger["stations"].to<JsonArray>();
  for (const String& id : deps_.settings.logger.stations) stations.add(id);
  JsonArray items = doc["info"].to<JsonArray>();
  for (const auto& entry : info) {
    JsonArray pair = items.add<JsonArray>();
    pair.add(entry.first);
    pair.add(entry.second);
  }
  request.sendJson(doc);
}

void ConnectionApi::postConnection(HttpRequest& request, JsonVariantConst body) {
  SourceId source = deps_.radios.activeId();
  if (!body["source"].isNull() && !parseSourceKey(body["source"].as<const char*>(), source)) {
    request.sendError("Source must be \"flex\", \"civ\", \"serial\" or \"logger\"");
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
  const CivModel* model = findCivModel(body["civ"]["model"] | civModel(current.model).key);
  if (model == nullptr) {
    request.sendError("Unknown rig model");
    return;
  }
  const CatSettings& currentCat = deps_.settings.cat;
  const CatModel* catModelEntry = findCatModel(body["serial"]["model"] | catModel(currentCat.model).key);
  if (catModelEntry == nullptr) {
    request.sendError("Unknown serial rig model");
    return;
  }
  const long catBaud = body["serial"]["baud"] | static_cast<long>(currentCat.baud);
  const long catStopBits = body["serial"]["stopBits"] | static_cast<long>(currentCat.stopBits);
  const long catPollMs = body["serial"]["pollMs"] | static_cast<long>(currentCat.pollMs);
  if (!validateCat(*catModelEntry, catBaud, catStopBits, catPollMs, error)) {
    request.sendError(error.c_str());
    return;
  }
  const LoggerSettings& currentLogger = deps_.settings.logger;
  const long loggerPort = body["logger"]["port"] | static_cast<long>(currentLogger.port);
  String loggerStations[kLoggerStations];
  JsonVariantConst stationsIn = body["logger"]["stations"];
  if (!stationsIn.isNull() && (!stationsIn.is<JsonArrayConst>() || stationsIn.size() != kLoggerStations)) {
    request.sendError("logger.stations must be a list of 2 station ids");
    return;
  }
  for (size_t i = 0; i < kLoggerStations; ++i) {
    if (!stationsIn.isNull() && !stationsIn[i].is<const char*>()) {
      request.sendError("logger.stations must be a list of 2 station ids");
      return;
    }
    loggerStations[i] = stationsIn.isNull() ? currentLogger.stations[i] : String(stationsIn[i].as<const char*>());
    loggerStations[i].trim();
  }
  if (!validateLogger(loggerPort, loggerStations, error)) {
    request.sendError(error.c_str());
    return;
  }
  // A rig without sub receiver has only channel Main: rules on Sub would be left without a channel.
  if (source == SourceId::Civ && deps_.radios.activeId() == SourceId::Civ && !model->mainSub) {
    const ChannelMask subBit = channelBit(channelsOf(SourceId::Civ).first + 1);
    size_t onSub = 0;
    for (const Rule& rule : deps_.ruleEngine.rules()) {
      if (rule.channelMask & subBit) ++onSub;
    }
    if (onSub > 0) {
      const std::string text = std::to_string(onSub) + (onSub == 1 ? " rule uses" : " rules use") + " Sub, which the " +
                               model->name + " does not have. Remove Sub from the rules first.";
      request.sendError(text.c_str());
      return;
    }
  }

  deps_.settings.flex.host = host;
  deps_.settings.flex.port = static_cast<uint16_t>(port);
  deps_.settings.civ.model = model->id;
  deps_.settings.civ.rigAddress = static_cast<uint8_t>(rigAddress);
  deps_.settings.civ.controllerAddress = static_cast<uint8_t>(controllerAddress);
  deps_.settings.civ.baud = static_cast<uint32_t>(baud);
  deps_.settings.civ.pollMs = static_cast<uint16_t>(pollMs);
  deps_.settings.cat.model = catModelEntry->id;
  deps_.settings.cat.baud = static_cast<uint32_t>(catBaud);
  deps_.settings.cat.stopBits = static_cast<uint8_t>(catStopBits);
  deps_.settings.cat.pollMs = static_cast<uint16_t>(catPollMs);
  deps_.settings.cat.autoInfo = body["serial"]["autoInfo"] | currentCat.autoInfo;
  deps_.settings.logger.port = static_cast<uint16_t>(loggerPort);
  for (size_t i = 0; i < kLoggerStations; ++i) deps_.settings.logger.stations[i] = loggerStations[i];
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

}  // namespace bumblebxx
