#include "serial/SerialConfigService.h"

#include "config/SettingsValidator.h"
#include "web/StateJson.h"

namespace bumblebxx {

SerialConfigService::SerialConfigService(Stream& io, Settings& settings, ISaveScheduler& saver,
                                         const INetworkStatus& network, INetworkEndpoint& radioEndpoint,
                                         ISystemControl& system)
    : io_(io), settings_(settings), saver_(saver), network_(network), radioEndpoint_(radioEndpoint), system_(system) {}

void SerialConfigService::loop() {
  size_t budget = kMaxBytesPerLoop;
  while (budget-- > 0 && io_.available() > 0) {
    const int value = io_.read();
    if (value < 0) break;
    const char c = static_cast<char>(value);

    if (c == '\n' || c == '\r') {
      if (overflow_) {
        sendError("Line too long");
      } else if (lineLength_ > 0) {
        line_[lineLength_] = '\0';
        handleLine();
      }
      lineLength_ = 0;
      overflow_ = false;
    } else if (!overflow_) {
      if (lineLength_ >= kMaxLineLength) {
        overflow_ = true;
      } else {
        line_[lineLength_++] = c;
      }
    }
  }
}

void SerialConfigService::handleLine() {
  // Ignore boot noise and anything that is not a JSON object.
  if (line_[0] != '{') return;

  JsonDocument request;
  if (deserializeJson(request, line_, lineLength_)) {
    sendError("Invalid JSON");
    return;
  }

  const char* command = request["cmd"] | "";
  if (strcmp(command, "get") == 0) {
    sendInfo();
  } else if (strcmp(command, "setNetwork") == 0) {
    setNetwork(request);
  } else if (strcmp(command, "setFlex") == 0) {
    setFlex(request);
  } else if (strcmp(command, "setAuth") == 0) {
    setAuth(request);
  } else if (strcmp(command, "reboot") == 0) {
    sendOk("reboot", true);
    system_.scheduleReboot(500);
  } else if (strcmp(command, "factoryReset") == 0) {
    sendOk("factoryReset", true);
    saver_.requestFactoryReset();
  } else {
    sendError("Unknown command");
  }
}

void SerialConfigService::sendInfo() {
  JsonDocument reply;
  JsonObject root = reply.to<JsonObject>();
  root["type"] = "info";
  writeDeviceInfo(root, settings_, network_);
  root["flex"]["host"] = settings_.flex.host;
  root["flex"]["port"] = settings_.flex.port;
  send(reply);
}

void SerialConfigService::setNetwork(const JsonDocument& request) {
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
  String hostname = request["hostname"] | settings_.hostname.c_str();
  hostname.trim();
  String error;
  if (!validateNetwork(network, error) || !validateHostname(hostname, error)) {
    sendError(error.c_str());
    return;
  }

  settings_.network = network;
  settings_.hostname = hostname;
  saver_.requestSettingsSave();
  sendOk("setNetwork", true);
  system_.scheduleReboot(1000);
}

void SerialConfigService::setFlex(const JsonDocument& request) {
  String host = request["host"] | "";
  host.trim();
  const long port = request["port"] | 4992L;
  String error;
  if (!validateFlexEndpoint(host, port, error)) {
    sendError(error.c_str());
    return;
  }

  settings_.flex.host = host;
  settings_.flex.port = static_cast<uint16_t>(port);
  saver_.requestSettingsSave();
  radioEndpoint_.setEndpoint(host.c_str(), static_cast<uint16_t>(port));
  sendOk("setFlex", false);
}

void SerialConfigService::setAuth(const JsonDocument& request) {
  const String user = request["user"] | "";
  const String password = request["password"] | "";
  String error;
  if (!validateAuth(user, password, error)) {
    sendError(error.c_str());
    return;
  }

  settings_.auth.user = user;
  settings_.auth.password = password;
  saver_.requestSettingsSave();
  sendOk("setAuth", false);
}

void SerialConfigService::sendOk(const char* command, bool rebooting) {
  JsonDocument reply;
  reply["type"] = "ok";
  reply["cmd"] = command;
  reply["reboot"] = rebooting;
  send(reply);
}

void SerialConfigService::sendError(const char* message) {
  JsonDocument reply;
  reply["type"] = "error";
  reply["message"] = message;
  send(reply);
}

void SerialConfigService::send(const JsonDocument& reply) {
  serializeJson(reply, io_);
  io_.println();
}

}  // namespace bumblebxx
