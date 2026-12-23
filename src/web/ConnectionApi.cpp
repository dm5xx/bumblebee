#include "web/ConnectionApi.h"

#include <Arduino.h>

#include <string>

#include "config/SettingsRequests.h"
#include "core/BridgeCommand.h"
#include "core/CatModels.h"
#include "core/CivModels.h"
#include "util/Log.h"
#include "web/TrialGuard.h"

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

namespace {

// One entry of "sources": info holds the connection details, only while the source is on.
void writeSource(JsonObject out, SourceId id, const IRadioSource* source) {
  out["key"] = sourceKey(id);
  out["name"] = sourceName(id);
  out["enabled"] = source != nullptr;
  out["link"] = source != nullptr ? radioLinkName(source->state().link) : "off";
  JsonArray items = out["info"].to<JsonArray>();
  if (source == nullptr) return;
  InfoList info;
  source->describe(info);
  for (const auto& entry : info) {
    JsonArray pair = items.add<JsonArray>();
    pair.add(entry.first);
    pair.add(entry.second);
  }
}

}  // namespace

void ConnectionApi::getConnection(HttpRequest& request) {
  char flag[4] = {};
  const bool withModels = !(request.query("models", flag, sizeof(flag)) && strcmp(flag, "0") == 0);

  JsonDocument doc;
  JsonArray sources = doc["sources"].to<JsonArray>();
  for (size_t i = 0; i < kSourceCount; ++i) {
    const SourceId id = static_cast<SourceId>(i);
    writeSource(sources.add<JsonObject>(), id, deps_.radios.source(id));
  }
  doc["host"] = deps_.settings.flex.host;
  doc["port"] = deps_.settings.flex.port;
  JsonObject tci = doc["tci"].to<JsonObject>();
  tci["host"] = deps_.settings.tci.host;
  tci["port"] = deps_.settings.tci.port;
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
  request.sendJson(doc);
}

void ConnectionApi::postConnection(HttpRequest& request, JsonVariantConst body) {
  // {"sources":{"flex":true,"tci":false}}: a source that is not named stays as it is.
  bool sources[kSourceCount];
  for (size_t i = 0; i < kSourceCount; ++i) {
    JsonVariantConst wanted = body["sources"][sourceKey(static_cast<SourceId>(i))];
    if (!wanted.isNull() && !wanted.is<bool>()) {
      request.sendError("Expected \"sources\":{\"flex\":true or false, ...}");
      return;
    }
    sources[i] = wanted | deps_.settings.sources[i];
  }
  FlexSettings flex;
  CivSettings civ;
  CatSettings cat;
  LoggerSettings logger;
  TciSettings tci;
  String error;
  if (!readFlexRequest(body, deps_.settings.flex, flex, error) || !readCivRequest(body["civ"], deps_.settings.civ, civ, error) ||
      !readCatRequest(body["serial"], deps_.settings.cat, cat, error) ||
      !readLoggerRequest(body["logger"], deps_.settings.logger, logger, error) ||
      !readTciRequest(body["tci"], deps_.settings.tci, tci, error)) {
    request.sendError(error.c_str());
    return;
  }
  // A rig without sub receiver has only channel Main: rules on Sub would be left without a channel.
  const CivModel& model = civModel(civ.model);
  if (sources[static_cast<size_t>(SourceId::Civ)] && !model.mainSub) {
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

  // Switching a source on or off restarts the device: not while a new firmware is on trial.
  bool willSwitch = false;
  for (size_t i = 0; i < kSourceCount; ++i) willSwitch = willSwitch || sources[i] != deps_.settings.sources[i];
  if (willSwitch && refusedOnTrial(request, deps_.system)) return;

  deps_.settings.flex = flex;
  deps_.settings.civ = civ;
  deps_.settings.cat = cat;
  deps_.settings.logger = logger;
  deps_.settings.tci = tci;
  deps_.flexEndpoint.setEndpoint(flex.host.c_str(), flex.port);
  deps_.tciEndpoint.setEndpoint(tci.host.c_str(), tci.port);

  // Sources are created at boot only: one that is off takes no memory and no socket.
  bool switched = false;
  for (size_t i = 0; i < kSourceCount; ++i) {
    switched = switched || sources[i] != deps_.settings.sources[i];
    deps_.settings.sources[i] = sources[i];
  }
  deps_.saver.requestSettingsSave();
  request.sendOk(switched);
  if (switched) {
    BB_LOG("Sources switched on or off: rebooting");
    deps_.system.scheduleReboot(1500);
  }
}

}  // namespace bumblebxx
