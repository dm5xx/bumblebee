#pragma once

#include <cstddef>
#include <cstdint>
#include <string>

#include "core/Channels.h"
#include "core/IRadioSource.h"

namespace bumblebxx {

// UDP status beacon (net/UdpBeacon sends it): which optional fields go into the packet and whether a PTT change
// counts as a status change. Frequency, mode and the source tag are always in it.
struct BeaconFields {
  bool band = false;
  bool antennas = false;     // rxAnt + txAnt per slice
  bool tx = false;           // tx per slice + ptt
  bool pttIsChange = false;  // a PTT change alone triggers a packet
};

// Fingerprint of everything that counts as a change of the beaconed status: the source tag and, for every open
// slice of the source's block, name, frequency, mode, plus the optional fields that are selected. PTT counts only
// when fields.pttIsChange. The band follows from the frequency, so it needs no own entry.
uint32_t beaconFingerprint(const RadioState& state, size_t channelCount, const BeaconFields& fields,
                           const std::string& sourceTag);

// "flex118", "civ159", "ser159", "log159": the source plus the last octet of its IP address (Flex: the radio, others:
// Bumblebxx itself). Without a known octet just the prefix.
std::string beaconSourceTag(SourceId source, uint8_t lastOctet);

// Last octet of a dotted IPv4 address, 0 when text is not one.
uint8_t lastIpv4Octet(const char* text);

// What the live state reports about the beacon (header indicator in the UI).
class IBeaconStatus {
 public:
  virtual ~IBeaconStatus() = default;
  virtual bool beaconEnabled() const = 0;
  // Packets sent since boot; the UI flashes its indicator when it grows.
  virtual uint32_t beaconSent() const = 0;
};

// When to send. Off: nothing. On: a changed fingerprint is sent once it has stayed unchanged for cooldownMs (every
// further change restarts the wait; going back to the last sent value cancels it); without a change the current
// status is sent heartbeatMs after the last packet. Switching on counts as a change.
class BeaconScheduler {
 public:
  // True when a packet is due now; call sent() after it went out (a failed send is retried on the next call).
  bool due(bool enabled, uint32_t fingerprint, uint32_t nowMs, uint32_t cooldownMs, uint32_t heartbeatMs);
  void sent(uint32_t fingerprint, uint32_t nowMs);

 private:
  bool active_ = false;
  bool pending_ = false;
  bool hasSent_ = false;
  uint32_t seen_ = 0;
  uint32_t changedAtMs_ = 0;
  uint32_t sentFingerprint_ = 0;
  uint32_t sentAtMs_ = 0;  // heartbeat reference: last packet, or the moment the beacon was switched on
};

}  // namespace bumblebxx
