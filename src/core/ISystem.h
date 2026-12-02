#pragma once

#include <cstdint>
#include <string>

namespace bumblebee {

enum class NetworkState { NoLink, WaitingForAddress, Connected };

class INetworkStatus {
 public:
  virtual ~INetworkStatus() = default;
  virtual NetworkState state() const = 0;
  bool isConnected() const { return state() == NetworkState::Connected; }
  virtual std::string ipAddress() const = 0;
  virtual std::string macAddress() const = 0;
  // e.g. "100 Mbit/s full duplex", empty without link
  virtual std::string linkDescription() const = 0;
  // DNS server from DHCP or the static configuration, empty if none
  virtual std::string dnsServer() const = 0;
};

class ISystemControl {
 public:
  virtual ~ISystemControl() = default;
  virtual void scheduleReboot(uint32_t delayMs) = 0;
};

}  // namespace bumblebee
