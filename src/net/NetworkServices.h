#pragma once

#include "net/Mongoose.h"

#include <string>

#include "config/Settings.h"
#include "core/ISystem.h"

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

  void onConnected();

  const Settings& settings_;
  const INetworkStatus& network_;
  mg_mgr manager_ = {};
  bool wasConnected_ = false;
  bool mdnsStarted_ = false;
  std::string dnsUrl_;
  std::string mdnsName_;
};

}  // namespace bumblebxx
