#pragma once

#include <Arduino.h>

#include "config/Settings.h"
#include "core/ISystem.h"

namespace bumblebxx {

// Wired Ethernet of the WT32-ETH01 (LAN8720 PHY) with DHCP or a static address.
// WiFi and Bluetooth stay off.
class EthernetManager : public INetworkStatus {
 public:
  explicit EthernetManager(const Settings& settings) : settings_(settings) {}

  void begin();
  void loop();

  NetworkState state() const override { return state_; }
  std::string ipAddress() const override;
  std::string macAddress() const override;
  std::string linkDescription() const override;
  std::string dnsServer() const override;

 private:
  static constexpr uint32_t kPollIntervalMs = 250;

  NetworkState readState() const;
  void logConnected() const;

  const Settings& settings_;
  bool started_ = false;
  NetworkState state_ = NetworkState::NoLink;
  uint32_t lastPollMs_ = 0;
};

}  // namespace bumblebxx
