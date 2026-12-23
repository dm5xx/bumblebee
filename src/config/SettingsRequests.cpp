#include "config/SettingsRequests.h"

#include "config/SettingsValidator.h"

namespace bumblebxx {

bool applyNetworkRequest(JsonVariantConst request, Settings& settings, String& error) {
  NetworkSettings network;
  network.dhcp = request["dhcp"] | true;
  network.ip = request["ip"] | "";
  network.subnet = request["subnet"] | "";
  network.gateway = request["gateway"] | "";
  network.dns = request["dns"] | "";
  network.ip.trim();
  network.subnet.trim();
  network.gateway.trim();
  network.dns.trim();
  // Optional for older clients: missing = keep the current name.
  String hostname = request["hostname"] | settings.hostname.c_str();
  hostname.trim();
  if (!validateNetwork(network, error) || !validateHostname(hostname, error)) return false;

  settings.network = network;
  settings.hostname = hostname;
  return true;
}

bool applyAuthRequest(JsonVariantConst request, Settings& settings, String& error) {
  const String user = request["user"] | "";
  const String password = request["password"] | "";
  if (!validateAuth(user, password, error)) return false;

  settings.auth.user = user;
  settings.auth.password = password;
  return true;
}

bool readFlexRequest(JsonVariantConst request, const FlexSettings& current, FlexSettings& out, String& error) {
  // Fields missing from the request keep their value (as every other source): a client that only switches a
  // source on must not erase the radio's address.
  String host = request["host"] | current.host.c_str();
  host.trim();
  const long port = request["port"] | static_cast<long>(current.port);
  if (!validateFlexEndpoint(host, port, error)) return false;

  out.host = host;
  out.port = static_cast<uint16_t>(port);
  return true;
}

bool readTciRequest(JsonVariantConst request, const TciSettings& current, TciSettings& out, String& error) {
  String host = request["host"] | current.host.c_str();
  host.trim();
  const long port = request["port"] | static_cast<long>(current.port);
  if (!validateFlexEndpoint(host, port, error)) {
    error = "TCI: " + error;
    return false;
  }

  out.host = host;
  out.port = static_cast<uint16_t>(port);
  return true;
}

bool readCivRequest(JsonVariantConst request, const CivSettings& current, CivSettings& out, String& error) {
  const long rigAddress = request["rigAddress"] | static_cast<long>(current.rigAddress);
  const long controllerAddress = request["controllerAddress"] | static_cast<long>(current.controllerAddress);
  const long baud = request["baud"] | static_cast<long>(current.baud);
  const long pollMs = request["pollMs"] | static_cast<long>(current.pollMs);
  if (!validateCiv(rigAddress, controllerAddress, baud, pollMs, error)) return false;
  const CivModel* model = findCivModel(request["model"] | civModel(current.model).key);
  if (model == nullptr) {
    error = F("Unknown rig model");
    return false;
  }

  out.model = model->id;
  out.rigAddress = static_cast<uint8_t>(rigAddress);
  out.controllerAddress = static_cast<uint8_t>(controllerAddress);
  out.baud = static_cast<uint32_t>(baud);
  out.pollMs = static_cast<uint16_t>(pollMs);
  return true;
}

bool readCatRequest(JsonVariantConst request, const CatSettings& current, CatSettings& out, String& error) {
  const CatModel* model = findCatModel(request["model"] | catModel(current.model).key);
  if (model == nullptr) {
    error = F("Unknown serial rig model");
    return false;
  }
  const long baud = request["baud"] | static_cast<long>(current.baud);
  const long stopBits = request["stopBits"] | static_cast<long>(current.stopBits);
  const long pollMs = request["pollMs"] | static_cast<long>(current.pollMs);
  if (!validateCat(*model, baud, stopBits, pollMs, error)) return false;

  out.model = model->id;
  out.baud = static_cast<uint32_t>(baud);
  out.stopBits = static_cast<uint8_t>(stopBits);
  out.pollMs = static_cast<uint16_t>(pollMs);
  out.autoInfo = request["autoInfo"] | current.autoInfo;
  return true;
}

bool readLoggerRequest(JsonVariantConst request, const LoggerSettings& current, LoggerSettings& out, String& error) {
  const long port = request["port"] | static_cast<long>(current.port);
  String stations[kLoggerStations];
  JsonVariantConst list = request["stations"];
  bool wellFormed = list.isNull() || (list.is<JsonArrayConst>() && list.size() == kLoggerStations);
  for (size_t i = 0; wellFormed && i < kLoggerStations; ++i) {
    wellFormed = list.isNull() || list[i].is<const char*>();
    if (!wellFormed) break;
    stations[i] = list.isNull() ? current.stations[i] : String(list[i].as<const char*>());
    stations[i].trim();
  }
  if (!wellFormed) {
    error = F("logger.stations must be a list of 2 station ids");
    return false;
  }
  if (!validateLogger(port, stations, error)) return false;

  out.port = static_cast<uint16_t>(port);
  for (size_t i = 0; i < kLoggerStations; ++i) out.stations[i] = stations[i];
  return true;
}

}  // namespace bumblebxx
