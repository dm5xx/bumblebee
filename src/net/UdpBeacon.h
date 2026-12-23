#pragma once

#include <string>

#include "app/RadioHub.h"
#include "app/SourceSet.h"
#include "config/Settings.h"
#include "core/ISystem.h"
#include "core/RetryGate.h"
#include "core/UdpBeacon.h"
#include "mongoose.h"

namespace bumblebxx {

// UDP status beacon: sends the status of the open slices as JSON to settings.address:port (default the limited
// broadcast 255.255.255.255:14555) when it changed and then stayed unchanged for cooldownS, otherwise every
// heartbeatS (core/BeaconScheduler). Packet:
//   {"src":"flex118","ptt":false,"slices":[{"name":"A","frequencyHz":14074000,"mode":"USB",
//     "band":"20m","rxAnt":"ANT1","txAnt":"ANT1","tx":true}]}
// src, name, frequencyHz and mode always; band, rxAnt/txAnt, tx + ptt only when selected. "slices" is empty while
// the radio is not connected. Every source that is on has its own packets and timing (told apart by src). Settings apply live; the UDP socket exists only while the beacon is on.
class UdpBeacon : public IBeaconStatus {
 public:
  UdpBeacon(const Settings& settings, const RadioHub& radios, const SourceSet& sources,
            const INetworkStatus& network, mg_mgr& manager)
      : settings_(settings), radios_(radios), sources_(sources), network_(network), manager_(manager) {}

  void loop();

  bool beaconEnabled() const override { return settings_.beacon.enabled; }
  uint32_t beaconSent() const override { return sent_; }

 private:
  static constexpr uint32_t kRetryMs = 5000;
  static constexpr uint32_t kSendRetryMs = 1000;
  static constexpr uint32_t kCheckIntervalMs = 100;
  // Six logger channels with every field, a 63 character hostname and long mode names come to about 810 bytes.
  static constexpr size_t kMaxPacket = 1024;

  BeaconFields fields() const;
  std::string sourceTag(SourceId id) const;
  void check(SourceId id, const IRadioSource& source, uint32_t nowMs);
  // Opens the UDP socket for the configured target; reopens it when the target changed.
  bool ensureConnection(uint32_t nowMs);
  void closeConnection();
  bool send(SourceId id, const RadioState& state, const std::string& tag);
  static void onEvent(mg_connection* connection, int event, void* eventData);

  const Settings& settings_;
  const RadioHub& radios_;
  const SourceSet& sources_;
  const INetworkStatus& network_;
  mg_mgr& manager_;
  BeaconScheduler schedulers_[kSourceCount];
  mg_connection* connection_ = nullptr;
  std::string target_;
  RetryGate openRetry_;
  RetryGate sendRetry_[kSourceCount];  // after a failed send, per source: one that fails must not hold up the others
  uint32_t lastCheckMs_ = 0;
  bool checked_ = false;
  uint32_t sent_ = 0;
};

}  // namespace bumblebxx
