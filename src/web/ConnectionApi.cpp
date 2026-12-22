#include "web/ConnectionApi.h"

#include <Arduino.h>

#include <string>

#include "config/SettingsRequests.h"
#include "core/BridgeCommand.h"
#include "core/CatModels.h"
#include "core/CivModels.h"
#include "util/Log.h"

namespace bumblebxx {

namespace {

// Rig models for the CI-V source and the bridge (core/CivModels).
void writeCivModels(JsonArray out) {
  for (size_t i = 0; i < civModelCount(); ++i) {
    const CivModel& model = civModelAt(i);
    JsonObject item = out.add<JsonObject>();
    item["key"] = model.key;
    item["name"] = model.name;
    item["address"] = model.defaultAddress;
    item["mainSub"] = model.mainSub;
    item["antennas"] = model.antennas;
  }
}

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

  char flag[4] = {};
  const bool withModels = !(request.query("models", flag, sizeof(flag)) && strcmp(flag, "0") == 0);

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
  civ["available"] = deps_.civPort;
  if (withModels) writeCivModels(doc["civModels"].to<JsonArray>());
  JsonObject serial = doc["serial"].to<JsonObject>();
  serial["model"] = catModel(deps_.settings.cat.model).key;
  serial["baud"] = deps_.settings.cat.baud;
  serial["stopBits"] = deps_.settings.cat.stopBits;
  serial["pollMs"] = deps_.settings.cat.pollMs;
  serial["autoInfo"] = deps_.settings.cat.autoInfo;
  serial["available"] = deps_.catPort;
  if (withModels) writeCatModels(doc["serialModels"].to<JsonArray>());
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
  FlexSettings flex;
  CivSettings civ;
  CatSettings cat;
  LoggerSettings logger;
  String error;
  if (!readFlexRequest(body, flex, error) || !readCivRequest(body["civ"], deps_.settings.civ, civ, error) ||
      !readCatRequest(body["serial"], deps_.settings.cat, cat, error) ||
      !readLoggerRequest(body["logger"], deps_.settings.logger, logger, error)) {
    request.sendError(error.c_str());
    return;
  }
  // A rig without sub receiver has only channel Main: rules on Sub would be left without a channel.
  const CivModel& model = civModel(civ.model);
  if (source == SourceId::Civ && deps_.radios.activeId() == SourceId::Civ && !model.mainSub) {
    const ChannelMask subBit = channelBit(channelsOf(SourceId::Civ).first + 1);
    size_t onSub = 0;
    for (const Rule& rule : deps_.ruleEngine.rules()) {
      if (rule.channelMask & subBit) ++onSub;
    }
    if (onSub > 0) {
      const std::string text = std::to_string(onSub) + (onSub == 1 ? " rule uses" : " rules use") + " Sub, which the " +
                               model.name + " does not have. Remove Sub from the rules first.";
      request.sendError(text.c_str());
      return;
    }
  }

  deps_.settings.flex = flex;
  deps_.settings.civ = civ;
  deps_.settings.cat = cat;
  deps_.settings.logger = logger;
  deps_.radioEndpoint.setEndpoint(flex.host.c_str(), flex.port);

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
