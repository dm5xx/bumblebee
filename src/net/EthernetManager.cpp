#include "net/EthernetManager.h"

#include <ETH.h>
#include <WiFi.h>

#include "util/Log.h"

namespace bumblebxx {

namespace {

// WT32-ETH01: LAN8720 at address 1, GPIO16 enables the 50 MHz oscillator that clocks GPIO0.
constexpr uint8_t kPhyAddress = 1;
constexpr int kPhyPowerPin = 16;
constexpr int kMdcPin = 23;
constexpr int kMdioPin = 18;

IPAddress toAddress(const String& text) {
  IPAddress address;
  address.fromString(text);
  return address;
}

}  // namespace

void EthernetManager::begin() {
  // WiFi is never started, so this is a no-op that keeps it off. Bluetooth: do not call btStop() or
  // any other bt* function here; linking esp32-hal-bt.c makes btInUse() true, and initArduino() then
  // keeps the BT controller memory instead of returning it to the heap.
  WiFi.mode(WIFI_OFF);

  // The hostname can only be set once the interface exists, i.e. on ETH_START.
  WiFi.onEvent(
      [this](arduino_event_id_t, arduino_event_info_t) { ETH.setHostname(settings_.hostname.c_str()); },
      ARDUINO_EVENT_ETH_START);

  started_ = ETH.begin(kPhyAddress, kPhyPowerPin, kMdcPin, kMdioPin, ETH_PHY_LAN8720, ETH_CLOCK_GPIO0_IN);
  if (!started_) {
    BB_LOG("Ethernet start failed (LAN8720 not found)");
    return;
  }

  const NetworkSettings& net = settings_.network;
  if (!net.dhcp) {
    const IPAddress gateway = toAddress(net.gateway);
    const IPAddress dns = net.dns.isEmpty() ? gateway : toAddress(net.dns);
    if (!ETH.config(toAddress(net.ip), gateway, toAddress(net.subnet), dns)) BB_LOG("Static IP config failed");
  }
  BB_LOG("Ethernet started, MAC %s, %s", ETH.macAddress().c_str(), net.dhcp ? "DHCP" : "static IP");
}

void EthernetManager::loop() {
  const uint32_t now = millis();
  if (!started_ || now - lastPollMs_ < kPollIntervalMs) return;
  lastPollMs_ = now;

  const NetworkState next = readState();
  if (next == state_) return;
  const NetworkState previous = state_;
  state_ = next;

  switch (next) {
    case NetworkState::NoLink:
      BB_LOG("Ethernet link down");
      break;
    case NetworkState::WaitingForAddress:
      if (previous == NetworkState::NoLink) BB_LOG("Ethernet link up, %s", linkDescription().c_str());
      if (settings_.network.dhcp) BB_LOG("Waiting for DHCP");
      break;
    case NetworkState::Connected:
      if (previous == NetworkState::NoLink) BB_LOG("Ethernet link up, %s", linkDescription().c_str());
      logConnected();
      break;
  }
}

NetworkState EthernetManager::readState() const {
  if (!ETH.linkUp()) return NetworkState::NoLink;
  if (static_cast<uint32_t>(ETH.localIP()) == 0) return NetworkState::WaitingForAddress;
  return NetworkState::Connected;
}

void EthernetManager::logConnected() const {
  BB_LOG("Ethernet connected (%s): IP %s, subnet %s, gateway %s, DNS %s", settings_.network.dhcp ? "DHCP" : "static",
         ETH.localIP().toString().c_str(), ETH.subnetMask().toString().c_str(), ETH.gatewayIP().toString().c_str(),
         ETH.dnsIP().toString().c_str());
  BB_LOG("Web UI: http://%s/  or  http://%s.local/", ETH.localIP().toString().c_str(), settings_.hostname.c_str());
}

std::string EthernetManager::ipAddress() const {
  return isConnected() ? ETH.localIP().toString().c_str() : "";
}

std::string EthernetManager::macAddress() const { return started_ ? ETH.macAddress().c_str() : ""; }

std::string EthernetManager::linkDescription() const {
  if (!started_ || !ETH.linkUp()) return "";
  return std::to_string(ETH.linkSpeed()) + " Mbit/s " + (ETH.fullDuplex() ? "full" : "half") + " duplex";
}

std::string EthernetManager::dnsServer() const {
  if (!isConnected()) return "";
  const IPAddress dns = ETH.dnsIP();
  return static_cast<uint32_t>(dns) == 0 ? "" : dns.toString().c_str();
}

}  // namespace bumblebxx
