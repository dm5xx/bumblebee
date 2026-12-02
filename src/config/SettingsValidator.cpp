#include "config/SettingsValidator.h"

#include <IPAddress.h>

namespace bumblebee {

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

bool validateAuth(const String& user, const String& password, String& error) {
  if (user.isEmpty() || user.length() > 32) {
    error = F("User must be 1-32 characters");
    return false;
  }
  if (password.length() < 4 || password.length() > 64) {
    error = F("Password must be 4-64 characters");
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

}  // namespace bumblebee
