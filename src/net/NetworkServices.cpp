#include "net/NetworkServices.h"

#include "util/Log.h"

namespace bumblebxx {

namespace {

// Mongoose errors go to the serial log as '#' lines, like all other log output.
void logChar(char c, void*) {
  static bool lineStart = true;
  if (lineStart) Serial.print("# mongoose: ");
  if (c != '\r') Serial.write(c);
  lineStart = c == '\n';
}

}  // namespace

NetworkServices::NetworkServices(const Settings& settings, const INetworkStatus& network)
    : settings_(settings), network_(network) {}

void NetworkServices::begin() {
  mg_log_set_fn(logChar, nullptr);
  mg_log_set(MG_LL_ERROR);
  mg_mgr_init(&manager_);
}

void NetworkServices::loop() {
  const bool connected = network_.isConnected();
  if (connected && !wasConnected_) onConnected();
  wasConnected_ = connected;
  mg_mgr_poll(&manager_, kPollTimeoutMs);
}

void NetworkServices::onConnected() {
  // Mongoose resolves host names itself; use the DNS server of this network instead of its 8.8.8.8 default.
  const std::string dns = network_.dnsServer();
  if (!dns.empty()) {
    dnsUrl_ = "udp://" + dns + ":53";
    manager_.dns4.url = dnsUrl_.c_str();
  }

  if (!mdnsStarted_) {
    // Mongoose keeps the pointer, and saving a new hostname reallocates the one in the settings: use a copy. The
    // new name is announced after the reboot that follows.
    mdnsName_ = settings_.hostname.c_str();
    mdnsStarted_ = mg_mdns_listen(&manager_, nullptr, &mdnsName_[0]) != nullptr;
    if (mdnsStarted_) {
      BB_LOG("mDNS: http://%s.local/", mdnsName_.c_str());
    } else {
      BB_LOG("mDNS start failed");
    }
  }
}

}  // namespace bumblebxx
