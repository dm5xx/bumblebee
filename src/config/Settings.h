#pragma once

#include <Arduino.h>

#include "core/CatModels.h"
#include "core/Channels.h"
#include "core/CivModels.h"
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
  // Rig model: decides which commands are polled (main/sub, antennas); presets the address in the UI.
  CivModelId model = CivModelId::Generic;
  uint8_t rigAddress = civ::kDefaultRig;
  uint8_t controllerAddress = civ::kDefaultController;
  uint32_t baud = 19200;
  uint16_t pollMs = 200;
};

// Serial CAT rig (Kenwood, Elecraft, Yaesu ASCII CAT) as source. UART pins: later, with the hardware (TX/RX only,
// RS-232 through a TTL converter). Data format 8 bits, no parity, stopBits 1 or 2.
struct CatSettings {
  // Rig model: decides what is read (core/CatModels); the UI presets stop bits from it.
  CatModelId model = CatModelId::Ftdx10;
  uint32_t baud = 9600;
  uint8_t stopBits = 2;
  uint16_t pollMs = 200;
  // Auto information: the rig reports changes by itself (AI command), polling continues at 1 s at least.
  bool autoInfo = false;
};

// Contest logger as source (radio/LoggerSource): N1MM-format RadioInfo datagrams (N1MM Logger+, DXLog.net, OpsLog)
// received on UDP port. stations[i] is the station id slot i follows (StationName / Station, or "ip a.b.c.d");
// empty = the slot takes the next unknown station and stores it here.
struct LoggerSettings {
  uint16_t port = 12060;
  String stations[kLoggerStations];
};

// Bridge mode: the active source's TX frequency goes out over CI-V as from an Icom rig.
struct BridgeSettings {
  bool enabled = false;
  // Emulated rig model: only presets the address in the UI; what is sent is the same for all models.
  CivModelId model = CivModelId::Generic;
  uint8_t address = civ::kDefaultRig;
  uint32_t baud = 19200;
  // Transceive messages are repeated this often even without a change.
  uint16_t intervalS = 1;
};

// Serial bridge (app/CatBridge): emulated Kenwood/Elecraft/Yaesu rig on the serial CAT port. Serial format
// defaults follow the model (Hamlib); the UI presets the stop bits when the model changes.
struct SerialBridgeSettings {
  bool enabled = false;
  CatModelId model = CatModelId::Ftdx10;
  uint32_t baud = 9600;
  uint8_t stopBits = 2;
  // FA + mode are repeated this often even without a change.
  uint16_t intervalS = 1;
};

// UDP status beacon (net/UdpBeacon): JSON with frequency, mode and source tag of every open slice, sent to
// address:port when the status changed and stayed unchanged for cooldownS, else every heartbeatS. Off by default.
struct BeaconSettings {
  bool enabled = false;
  String address = "255.255.255.255";
  uint16_t port = 14555;
  uint16_t cooldownS = 2;
  uint16_t heartbeatS = 60;
  // Optional fields (core/BeaconFields).
  bool band = false;
  bool antennas = false;
  bool tx = false;
  bool pttIsChange = false;
};

// Hostname at first start (platformio.ini); the one saved from the web UI / USB setup page wins afterwards.
#ifndef BUMBLEBXX_HOSTNAME
#define BUMBLEBXX_HOSTNAME "bbxx"
#endif

struct Settings {
  String hostname = BUMBLEBXX_HOSTNAME;
  NetworkSettings network;
  AuthSettings auth;
  // The one source that drives the rules; changing it clears the rules and reboots.
  SourceId source = SourceId::Flex;
  FlexSettings flex;
  CivSettings civ;
  CatSettings cat;
  LoggerSettings logger;
  BridgeSettings bridge;
  SerialBridgeSettings serialBridge;
  BeaconSettings beacon;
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
