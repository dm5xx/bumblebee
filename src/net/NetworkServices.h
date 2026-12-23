#pragma once

#include "net/Mongoose.h"

#include <string>

#include "config/Settings.h"
#include "core/ISystem.h"
#include "core/RetryGate.h"

namespace bumblebxx {

// Owns the Mongoose event manager that runs every connection (web server, Flex, URL calls)
// in loop(), plus the mDNS responder for <hostname>.local.
class NetworkServices {
 public:
  NetworkServices(const Settings& settings, const INetworkStatus& network);

  // Before any other component creates a connection.
  void begin();
  void loop();

  mg_mgr& manager() { return manager_; }

 private:
  // Socket activity ends the wait early, so this only paces the rest of loop().
  static constexpr int kPollTimeoutMs = 10;

  static constexpr uint32_t kDnsCheckMs = 5000;
  static constexpr uint32_t kMdnsRetryMs = 30000;
  // Takes the DNS server of the network; a changed one (new DHCP lease, other network) also ends the open resolver
  // connection, which would keep asking the old server.
  void applyDnsServer();
  void startMdns(uint32_t nowMs);

  const Settings& settings_;
  const INetworkStatus& network_;
  mg_mgr manager_ = {};
  bool wasConnected_ = false;
  bool mdnsAnnounced_ = false;
  RetryGate mdnsRetry_;
  uint32_t lastDnsCheckMs_ = 0;
  std::string dnsUrl_;
  std::string mdnsName_;
};

}  // namespace bumblebxx
