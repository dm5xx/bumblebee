#include "web/BeaconApi.h"

#include "config/SettingsValidator.h"

namespace bumblebxx {

void BeaconApi::begin() {
  routes_.get("/api/beacon", [this](HttpRequest& request) { getBeacon(request); });
  routes_.post("/api/beacon", [this](HttpRequest& request, JsonVariantConst body) { postBeacon(request, body); });
}

void BeaconApi::getBeacon(HttpRequest& request) {
  const BeaconSettings& beacon = settings_.beacon;
  JsonDocument doc;
  doc["enabled"] = beacon.enabled;
  doc["address"] = beacon.address;
  doc["port"] = beacon.port;
  doc["cooldownS"] = beacon.cooldownS;
  doc["heartbeatS"] = beacon.heartbeatS;
  doc["band"] = beacon.band;
  doc["antennas"] = beacon.antennas;
  doc["tx"] = beacon.tx;
  doc["pttIsChange"] = beacon.pttIsChange;
  request.sendJson(doc);
}

void BeaconApi::postBeacon(HttpRequest& request, JsonVariantConst body) {
  for (const char* key : {"enabled", "band", "antennas", "tx", "pttIsChange"}) {
    if (!body[key].is<bool>()) {
      request.sendError((String("Expected \"") + key + "\": true or false").c_str());
      return;
    }
  }
  String address = body["address"] | "";
  address.trim();
  const long port = body["port"] | -1L;
  const long cooldownS = body["cooldownS"] | -1L;
  const long heartbeatS = body["heartbeatS"] | -1L;
  String error;
  if (!validateBeacon(address, port, cooldownS, heartbeatS, error)) {
    request.sendError(error.c_str());
    return;
  }
  BeaconSettings& beacon = settings_.beacon;
  beacon.enabled = body["enabled"].as<bool>();
  beacon.address = address;
  beacon.port = static_cast<uint16_t>(port);
  beacon.cooldownS = static_cast<uint16_t>(cooldownS);
  beacon.heartbeatS = static_cast<uint16_t>(heartbeatS);
  beacon.band = body["band"].as<bool>();
  beacon.antennas = body["antennas"].as<bool>();
  beacon.tx = body["tx"].as<bool>();
  beacon.pttIsChange = body["pttIsChange"].as<bool>();
  saver_.requestSettingsSave();
  request.sendOk();
}

}  // namespace bumblebxx
