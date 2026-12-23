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

// Mongoose closes any UDP socket on a 0-byte datagram or a failed send, and mg_close_conn() clears dns4.c and dns6.c
// but not mgr->mdns: the next ".local" name would be resolved through the freed connection. Clear the pointer here;
// loop() opens the listener again.
void onMdnsEvent(mg_connection* connection, int event, void*) {
  if (event == MG_EV_CLOSE && connection->mgr->mdns == connection) connection->mgr->mdns = nullptr;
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
  if (connected) {
    const uint32_t now = millis();
    if (!wasConnected_ || now - lastDnsCheckMs_ >= kDnsCheckMs) {
      lastDnsCheckMs_ = now;
      applyDnsServer();
    }
    if (manager_.mdns == nullptr && !mdnsRetry_.waiting(now, kMdnsRetryMs)) startMdns(now);
  }
  wasConnected_ = connected;
  mg_mgr_poll(&manager_, kPollTimeoutMs);
}

void NetworkServices::applyDnsServer() {
  // Mongoose resolves host names itself; use the DNS server of this network instead of its 8.8.8.8 default.
  const std::string dns = network_.dnsServer();
  if (dns.empty()) return;
  const std::string url = "udp://" + dns + ":53";
  if (url == dnsUrl_) return;
  dnsUrl_ = url;
  manager_.dns4.url = dnsUrl_.c_str();
  // Mongoose opens the resolver connection once and reuses it: without this the old server is asked until reboot.
  if (manager_.dns4.c != nullptr) manager_.dns4.c->is_closing = 1;
}

void NetworkServices::startMdns(uint32_t nowMs) {
  // Mongoose keeps the pointer, and saving a new hostname reallocates the one in the settings: use a copy. The
  // new name is announced after the reboot that follows.
  if (mdnsName_.empty()) mdnsName_ = settings_.hostname.c_str();
  if (mg_mdns_listen(&manager_, &onMdnsEvent, &mdnsName_[0]) == nullptr) {
    mdnsRetry_.fail(nowMs);
    BB_LOG("mDNS start failed");
    return;
  }
  if (!mdnsAnnounced_) BB_LOG("mDNS: http://%s.local/", mdnsName_.c_str());  // once: it may be reopened often
  mdnsAnnounced_ = true;
}

}  // namespace bumblebxx
