#include "web/BridgeApi.h"

#include <string>

#include "config/SettingsValidator.h"
#include "core/BridgeCommand.h"
#include "core/CatModels.h"
#include "core/CivModels.h"
#include "util/Log.h"
#include "web/TrialGuard.h"

namespace bumblebxx {

void BridgeApi::begin() {
  routes_.get("/api/bridge", [this](HttpRequest& request) { getBridge(request); });
  routes_.get("/api/serial-bridge", [this](HttpRequest& request) { getSerialBridge(request); });
  // No login (user decision 2026-12-04): URL commands from other devices, e.g. to switch an OM Power PA.
  routes_.server().onPublic("GET", "/api/bridge/set", [this](HttpRequest& request) { getBridgeSet(request); });
  routes_.post("/api/bridge", [this](HttpRequest& request, JsonVariantConst body) { postBridge(request, body); });
  routes_.post("/api/serial-bridge", [this](HttpRequest& request, JsonVariantConst body) { postSerialBridge(request, body); });
}

void BridgeApi::getBridge(HttpRequest& request) {
  const BridgeSettings& settings = deps_.settings.bridge;
  const CivBridge& bridge = deps_.bridge;
  JsonDocument doc;
  doc["enabled"] = settings.enabled;
  doc["source"] = sourceKey(settings.source);
  doc["sourceOn"] = deps_.settings.sourceOn(settings.source);
  doc["model"] = civModel(settings.model).key;
  doc["address"] = settings.address;
  doc["baud"] = settings.baud;
  doc["intervalS"] = settings.intervalS;
  doc["running"] = bridge.running();
  doc["reason"] = bridge.blockedReason();
  doc["interface"] = bridge.portDescription();
  doc["hasFrequency"] = bridge.hasFrequency();
  doc["frequencyHz"] = bridge.frequencyHz();
  doc["mode"] = bridge.modeName();
  doc["framesSent"] = bridge.framesSent();
  doc["pollsAnswered"] = bridge.pollsAnswered();
  doc["urlCommand"] = bridge.commandActive();
  request.sendJson(doc);
}

void BridgeApi::getBridgeSet(HttpRequest& request) {
  char band[16], hz[16], mhz[16], mode[16];
  const auto param = [&request](const char* name, char* out, size_t size) {
    return request.query(name, out, size) ? out : nullptr;
  };
  BridgeCommand command;
  const char* error = parseBridgeCommand(param("band", band, sizeof(band)), param("hz", hz, sizeof(hz)),
                                         param("mhz", mhz, sizeof(mhz)), param("mode", mode, sizeof(mode)), command);
  if (error != nullptr) {
    request.sendError(error);
    return;
  }
  // Every running bridge takes the value; 409 only when none runs.
  const char* civBlocked = deps_.bridge.command(command.value);
  const char* serialBlocked = deps_.serialBridge.command(command.value);
  if (civBlocked != nullptr && serialBlocked != nullptr) {
    const std::string text = std::string("no bridge running (CI-V: ") + civBlocked + ", serial: " + serialBlocked + ")";
    request.sendError(text.c_str(), 409);
    return;
  }
  BB_LOG("Bridge: URL command %lu Hz", static_cast<unsigned long>(command.value.hz));
  JsonDocument doc;
  doc["ok"] = true;
  doc["frequencyHz"] = command.value.hz;
  doc["mode"] = command.value.mode;
  doc["band"] = command.band != nullptr ? command.band : "";
  JsonArray bridges = doc["bridges"].to<JsonArray>();
  if (civBlocked == nullptr) bridges.add("civ");
  if (serialBlocked == nullptr) bridges.add("serial");
  request.sendJson(doc);
}

void BridgeApi::getSerialBridge(HttpRequest& request) {
  const SerialBridgeSettings& settings = deps_.settings.serialBridge;
  const CatBridge& bridge = deps_.serialBridge;
  JsonDocument doc;
  doc["enabled"] = settings.enabled;
  doc["source"] = sourceKey(settings.source);
  doc["sourceOn"] = deps_.settings.sourceOn(settings.source);
  doc["model"] = catModel(settings.model).key;
  doc["baud"] = settings.baud;
  doc["stopBits"] = settings.stopBits;
  doc["intervalS"] = settings.intervalS;
  doc["running"] = bridge.running();
  doc["reason"] = bridge.blockedReason();
  doc["interface"] = bridge.portDescription();
  doc["hasFrequency"] = bridge.hasFrequency();
  doc["frequencyHz"] = bridge.frequencyHz();
  doc["mode"] = bridge.modeName();
  doc["messagesSent"] = bridge.messagesSent();
  doc["pollsAnswered"] = bridge.pollsAnswered();
  doc["urlCommand"] = bridge.commandActive();
  request.sendJson(doc);
}

// The source a bridge follows, applied live. own: the source on the bridge's own port, which can never feed it.
bool BridgeApi::readSource(HttpRequest& request, JsonVariantConst body, SourceId own, SourceId& source) {
  if (body["source"].isNull()) return true;
  if (!parseSourceKey(body["source"].as<const char*>(), source) || source == own) {
    request.sendError("Unknown source for this bridge");
    return false;
  }
  return true;
}

void BridgeApi::postSerialBridge(HttpRequest& request, JsonVariantConst body) {
  if (!body["enabled"].is<bool>()) {
    request.sendError("Expected \"enabled\": true or false");
    return;
  }
  SerialBridgeSettings& settings = deps_.settings.serialBridge;
  const CatModel* model = findCatModel(body["model"] | catModel(settings.model).key);
  if (model == nullptr) {
    request.sendError("Unknown serial rig model");
    return;
  }
  const long baud = body["baud"] | -1L;
  const long stopBits = body["stopBits"] | -1L;
  const long intervalS = body["intervalS"] | -1L;
  String error;
  if (!validateSerialBridge(*model, baud, stopBits, intervalS, error)) {
    request.sendError(error.c_str());
    return;
  }
  SourceId source = settings.source;
  if (!readSource(request, body, SourceId::Cat, source)) return;
  const bool enabled = body["enabled"].as<bool>();
  const bool enabledChanged = enabled != settings.enabled;
  if (enabledChanged && refusedOnTrial(request, deps_.system)) return;  // switching on or off restarts
  settings.enabled = enabled;
  settings.source = source;
  settings.model = model->id;
  settings.baud = static_cast<uint32_t>(baud);
  settings.stopBits = static_cast<uint8_t>(stopBits);
  settings.intervalS = static_cast<uint16_t>(intervalS);
  saveAndAnswer(request, enabledChanged);
}

void BridgeApi::postBridge(HttpRequest& request, JsonVariantConst body) {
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
  const CivModel* model = findCivModel(body["model"] | civModel(deps_.settings.bridge.model).key);
  if (model == nullptr) {
    request.sendError("Unknown rig model");
    return;
  }
  BridgeSettings& settings = deps_.settings.bridge;
  SourceId source = settings.source;
  if (!readSource(request, body, SourceId::Civ, source)) return;
  const bool enabled = body["enabled"].as<bool>();
  const bool enabledChanged = enabled != settings.enabled;
  if (enabledChanged && refusedOnTrial(request, deps_.system)) return;  // switching on or off restarts
  settings.enabled = enabled;
  settings.source = source;
  settings.model = model->id;
  settings.address = static_cast<uint8_t>(address);
  settings.baud = static_cast<uint32_t>(baud);
  settings.intervalS = static_cast<uint16_t>(intervalS);
  saveAndAnswer(request, enabledChanged);
}

void BridgeApi::saveAndAnswer(HttpRequest& request, bool enabledChanged) {
  deps_.saver.requestSettingsSave();
  request.sendOk(enabledChanged);
  if (enabledChanged) {
    BB_LOG("Bridge switched on/off: rebooting");
    deps_.system.scheduleReboot(1500);
  }
}

}  // namespace bumblebxx
