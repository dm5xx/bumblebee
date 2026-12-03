#pragma once

#include <Arduino.h>

#include "core/Channels.h"
#include "core/CivProtocol.h"

namespace bumblebxx {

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
  String password = "bumblebxx";
};

struct FlexSettings {
  String host;
  uint16_t port = 4992;
};

// CI-V rig as source. The UART pins are not chosen yet (no hardware); baud is kept for it.
struct CivSettings {
  uint8_t rigAddress = civ::kDefaultRig;
  uint8_t controllerAddress = civ::kDefaultController;
  uint32_t baud = 19200;
  uint16_t pollMs = 200;
};

// Bridge mode: the active source's TX frequency goes out over CI-V as from an Icom rig.
struct BridgeSettings {
  bool enabled = false;
  uint8_t address = civ::kDefaultRig;
  uint32_t baud = 19200;
  // Transceive messages are repeated this often even without a change.
  uint16_t intervalS = 1;
};

struct Settings {
  String hostname = "bumblebxx";
  NetworkSettings network;
  AuthSettings auth;
  // The one source that drives the rules; changing it clears the rules and reboots.
  SourceId source = SourceId::Flex;
  FlexSettings flex;
  CivSettings civ;
  BridgeSettings bridge;
  // Shows the PTT state and holds back rules while transmitting.
  bool hotSwitchProtect = true;
};

class ISettingsRepository {
 public:
  virtual ~ISettingsRepository() = default;
  virtual bool load(Settings& settings) = 0;
  virtual bool save(const Settings& settings) = 0;
};

}  // namespace bumblebxx
