#pragma once

#include <Arduino.h>

namespace bumblebee {

struct NetworkSettings {
  bool dhcp = true;
  // Used when dhcp is false. An empty DNS server means: use the gateway.
  String ip;
  String subnet;
  String gateway;
  String dns;
};

struct AuthSettings {
  String user = "admin";
  String password = "bumblebee";
};

struct FlexSettings {
  String host;
  uint16_t port = 4992;
};

struct Settings {
  String hostname = "bumblebee";
  NetworkSettings network;
  AuthSettings auth;
  FlexSettings flex;
  // Shows the PTT state and holds back rules while transmitting.
  bool hotSwitchProtect = true;
};

class ISettingsRepository {
 public:
  virtual ~ISettingsRepository() = default;
  virtual bool load(Settings& settings) = 0;
  virtual bool save(const Settings& settings) = 0;
};

}  // namespace bumblebee
