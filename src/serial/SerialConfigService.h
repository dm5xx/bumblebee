#pragma once

#include <Arduino.h>
#include <ArduinoJson.h>

#include "config/PersistenceService.h"
#include "config/Settings.h"
#include "core/INetworkEndpoint.h"
#include "core/ISystem.h"

namespace bumblebxx {

// Line based JSON protocol on the USB serial port, used by tools/serial-config.html.
//   {"cmd":"get"}
//   {"cmd":"setNetwork","dhcp":false,"ip":"...","subnet":"...","gateway":"...","dns":"..."}   saves and reboots
//   {"cmd":"setFlex","host":"...","port":4992}
//   {"cmd":"setAuth","user":"...","password":"..."}
//   {"cmd":"reboot"}
//   {"cmd":"factoryReset"}                             deletes everything and reboots
// Every reply is one JSON line with a "type" of "info", "ok" or "error".
class SerialConfigService {
 public:
  SerialConfigService(Stream& io, Settings& settings, ISaveScheduler& saver, const INetworkStatus& network,
                      INetworkEndpoint& radioEndpoint, ISystemControl& system);

  void loop();

 private:
  static constexpr size_t kMaxLineLength = 384;
  static constexpr size_t kMaxBytesPerLoop = 256;

  void handleLine();
  void sendInfo();
  void setNetwork(const JsonDocument& request);
  void setFlex(const JsonDocument& request);
  void setAuth(const JsonDocument& request);
  void sendOk(const char* command, bool rebooting);
  void sendError(const char* message);
  void send(const JsonDocument& reply);

  Stream& io_;
  Settings& settings_;
  ISaveScheduler& saver_;
  const INetworkStatus& network_;
  INetworkEndpoint& radioEndpoint_;
  ISystemControl& system_;
  char line_[kMaxLineLength + 1];
  size_t lineLength_ = 0;
  bool overflow_ = false;
};

}  // namespace bumblebxx
