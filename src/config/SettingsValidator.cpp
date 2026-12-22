#include "config/SettingsValidator.h"

#include <IPAddress.h>

#include "core/LoggerPacket.h"

namespace bumblebxx {

namespace {

bool parseAddress(const String& text, const __FlashStringHelper* name, IPAddress& out, String& error) {
  if (!out.fromString(text) || static_cast<uint32_t>(out) == 0) {
    error = String(name) + F(" must look like 192.168.1.50");
    return false;
  }
  return true;
}

bool isContiguousMask(const IPAddress& mask) {
  const uint32_t value = (static_cast<uint32_t>(mask[0]) << 24) | (static_cast<uint32_t>(mask[1]) << 16) |
                         (static_cast<uint32_t>(mask[2]) << 8) | mask[3];
  const uint32_t inverted = ~value;
  return value != 0 && (inverted & (inverted + 1)) == 0;
}

}  // namespace

bool validateNetwork(const NetworkSettings& network, String& error) {
  if (network.dhcp) return true;
  IPAddress ip, subnet, gateway, dns;
  if (!parseAddress(network.ip, F("IP address"), ip, error)) return false;
  if (!parseAddress(network.subnet, F("Subnet mask"), subnet, error)) return false;
  if (!isContiguousMask(subnet)) {
    error = F("Subnet mask must look like 255.255.255.0");
    return false;
  }
  if (!parseAddress(network.gateway, F("Gateway"), gateway, error)) return false;
  if (!network.dns.isEmpty() && !parseAddress(network.dns, F("DNS server"), dns, error)) return false;
  return true;
}

bool validateHostname(const String& hostname, String& error) {
  const size_t length = hostname.length();
  bool valid = length >= 1 && length <= 63 && hostname[0] != '-' && hostname[length - 1] != '-';
  for (size_t i = 0; valid && i < length; ++i) {
    const char c = hostname[i];
    valid = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '-';
  }
  if (!valid) error = F("Hostname must be 1-63 letters, digits or '-', not starting or ending with '-'");
  return valid;
}

namespace {

// Browsers do not agree on how they encode other characters in the Basic login, so those would lock the user out.
bool isPrintableAscii(const String& text) {
  for (size_t i = 0; i < text.length(); ++i) {
    if (text[i] < 0x20 || text[i] > 0x7E) return false;
  }
  return true;
}

}  // namespace

bool validateAuth(const String& user, const String& password, String& error) {
  if (user.isEmpty() || user.length() > 32) {
    error = F("User must be 1-32 characters");
    return false;
  }
  // The Basic login is "user:password": a colon in the user would end the name early.
  if (user.indexOf(':') >= 0) {
    error = F("User must not contain ':'");
    return false;
  }
  if (password.length() < 4 || password.length() > 64) {
    error = F("Password must be 4-64 characters");
    return false;
  }
  if (!isPrintableAscii(user) || !isPrintableAscii(password)) {
    error = F("User and password: letters, digits and signs only (no umlauts or other special letters)");
    return false;
  }
  return true;
}

bool validateFlexEndpoint(const String& host, long port, String& error) {
  IPAddress address;
  if (!host.isEmpty() && !address.fromString(host)) {
    error = F("IP address must look like 192.168.1.50 (empty = disabled)");
    return false;
  }
  if (port < 1 || port > 65535) {
    error = F("Port must be 1-65535");
    return false;
  }
  return true;
}

namespace {

constexpr long kBaudRates[] = {4800, 9600, 19200, 38400, 57600, 115200};

// 00 is the broadcast address, FA-FF are protocol codes (knowledge/civ.md).
bool isCivAddress(long address) { return address >= 0x01 && address <= 0xEF; }

bool isBaudRate(long baud) {
  for (const long rate : kBaudRates) {
    if (rate == baud) return true;
  }
  return false;
}

}  // namespace

bool validateCiv(long rigAddress, long controllerAddress, long baud, long pollMs, String& error) {
  if (!isCivAddress(rigAddress) || !isCivAddress(controllerAddress)) {
    error = F("CI-V addresses must be 01-EF (hex)");
    return false;
  }
  if (rigAddress == controllerAddress) {
    error = F("Rig and own CI-V address must differ");
    return false;
  }
  if (!isBaudRate(baud)) {
    error = F("Baud rate must be 4800, 9600, 19200, 38400, 57600 or 115200");
    return false;
  }
  if (pollMs < 50 || pollMs > 5000) {
    error = F("Poll interval must be 50-5000 ms");
    return false;
  }
  return true;
}

namespace {

// Baud rate within what the model supports, 1 or 2 stop bits.
bool validCatSerial(const CatModel& model, long baud, long stopBits, String& error) {
  if (!isBaudRate(baud)) {
    error = F("Baud rate must be 4800, 9600, 19200, 38400, 57600 or 115200");
    return false;
  }
  if (static_cast<unsigned long>(baud) > model.maxBaud) {
    error = String(model.name) + F(" supports up to ") + String(model.maxBaud) + F(" baud");
    return false;
  }
  if (stopBits != 1 && stopBits != 2) {
    error = F("Stop bits must be 1 or 2");
    return false;
  }
  return true;
}

}  // namespace

bool validateSerialBridge(const CatModel& model, long baud, long stopBits, long intervalS, String& error) {
  if (!validCatSerial(model, baud, stopBits, error)) return false;
  if (intervalS < 1 || intervalS > 60) {
    error = F("Repeat interval must be 1-60 s");
    return false;
  }
  return true;
}

bool validateCat(const CatModel& model, long baud, long stopBits, long pollMs, String& error) {
  if (!validCatSerial(model, baud, stopBits, error)) return false;
  if (pollMs < 50 || pollMs > 5000) {
    error = F("Poll interval must be 50-5000 ms");
    return false;
  }
  return true;
}

bool validateLogger(long port, const String stations[kLoggerStations], String& error) {
  if (port < 1 || port > 65535) {
    error = F("Logger port must be 1-65535");
    return false;
  }
  for (size_t i = 0; i < kLoggerStations; ++i) {
    const String& id = stations[i];
    bool printable = true;
    for (size_t k = 0; k < id.length(); ++k) printable = printable && id[k] >= 0x20 && id[k] != 0x7F;
    if (id.length() > kMaxLoggerStationId || !printable) {
      error = "Station " + String(static_cast<unsigned>(i + 1)) + ": at most " + String(kMaxLoggerStationId) +
              " printable characters";
      return false;
    }
  }
  return true;
}

bool validateBridge(long address, long baud, long intervalS, String& error) {
  if (!isCivAddress(address)) {
    error = F("CI-V address must be 01-EF (hex)");
    return false;
  }
  if (!isBaudRate(baud)) {
    error = F("Baud rate must be 4800, 9600, 19200, 38400, 57600 or 115200");
    return false;
  }
  if (intervalS < 1 || intervalS > 60) {
    error = F("Repeat interval must be 1-60 s");
    return false;
  }
  return true;
}

unsigned sanitizeSettings(Settings& settings) {
  const Settings defaults;
  unsigned reset = 0;
  String error;
  if (!validateHostname(settings.hostname, error)) {
    settings.hostname = defaults.hostname;
    ++reset;
  }
  // A static address that cannot work would leave the device unreachable: DHCP instead.
  if (!validateNetwork(settings.network, error)) {
    settings.network.dhcp = true;
    ++reset;
  }
  if (settings.auth.user.isEmpty() || settings.auth.password.isEmpty()) {
    settings.auth = defaults.auth;
    ++reset;
  }
  if (!validateFlexEndpoint(settings.flex.host, settings.flex.port, error)) {
    settings.flex = defaults.flex;
    ++reset;
  }
  if (!validateFlexEndpoint(settings.tci.host, settings.tci.port, error)) {
    settings.tci = defaults.tci;
    ++reset;
  }
  if (!validateCiv(settings.civ.rigAddress, settings.civ.controllerAddress, settings.civ.baud, settings.civ.pollMs,
                   error)) {
    const CivModelId model = settings.civ.model;
    settings.civ = defaults.civ;
    settings.civ.model = model;
    ++reset;
  }
  if (!validateCat(catModel(settings.cat.model), settings.cat.baud, settings.cat.stopBits, settings.cat.pollMs,
                   error)) {
    settings.cat = defaults.cat;
    ++reset;
  }
  if (!validateLogger(settings.logger.port, settings.logger.stations, error)) {
    settings.logger = defaults.logger;
    ++reset;
  }
  if (!validateBridge(settings.bridge.address, settings.bridge.baud, settings.bridge.intervalS, error)) {
    settings.bridge = defaults.bridge;
    ++reset;
  }
  if (!validateSerialBridge(catModel(settings.serialBridge.model), settings.serialBridge.baud,
                            settings.serialBridge.stopBits, settings.serialBridge.intervalS, error)) {
    settings.serialBridge = defaults.serialBridge;
    ++reset;
  }
  if (!validateBeacon(settings.beacon.address, settings.beacon.port, settings.beacon.cooldownS,
                      settings.beacon.heartbeatS, error)) {
    settings.beacon = defaults.beacon;
    ++reset;
  }
  return reset;
}

bool validateBeacon(const String& address, long port, long cooldownS, long heartbeatS, String& error) {
  IPAddress ip;
  if (!parseAddress(address, F("Beacon address"), ip, error)) {
    error = F("Beacon address must look like 255.255.255.255 or 192.168.1.255");
    return false;
  }
  if (port < 1 || port > 65535) {
    error = F("Port must be 1-65535");
    return false;
  }
  if (cooldownS < 0 || cooldownS > 60) {
    error = F("Cool-down must be 0-60 s");
    return false;
  }
  if (heartbeatS < 5 || heartbeatS > 3600) {
    error = F("Heartbeat must be 5-3600 s");
    return false;
  }
  return true;
}

}  // namespace bumblebxx
