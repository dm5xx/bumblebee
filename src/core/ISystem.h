#pragma once

#include <cstdint>
#include <string>

namespace bumblebxx {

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
  // False while a restart would make the bootloader go back to the previous firmware (a new one is on trial).
  virtual bool rebootAllowed() const { return true; }
};

// Memory state for the parts that shed load (core/HeapGuard).
class IHealthStatus {
 public:
  virtual ~IHealthStatus() = default;
  // Heap low: do less on the web side (radio following and switching go on).
  virtual bool shedding() const = 0;
  // This boot follows a planned restart because the heap ran low (shown once in the UI).
  virtual bool lowMemoryRestart() const = 0;
};

// Whether a restart now would disturb the user.
class IQuietCheck {
 public:
  virtual ~IQuietCheck() = default;
  virtual bool quiet() const = 0;
};

// Called right before the planned low-memory restart.
class IRestartHook {
 public:
  virtual ~IRestartHook() = default;
  virtual void beforeLowMemoryRestart(uint32_t freeHeap, uint32_t largestBlock) = 0;
};

}  // namespace bumblebxx
