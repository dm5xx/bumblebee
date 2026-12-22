#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>

#include "core/Channels.h"
#include "core/IRadioSource.h"
#include "core/LoggerPacket.h"

namespace bumblebxx {

// IPv4 address as a.b.c.d in the bytes from most to least significant (a = 192 for 192.168.1.5); 0 = unknown.
using Ipv4 = uint32_t;
std::string formatIpv4(Ipv4 ip);

// The stations (logger PCs) a contest logger source follows (user decisions 2026-12-22): two slots, each with
// radio 1, radio 2 and the transmitting radio as rule channels (core/Channels.h, kLoggerChannelNames). A station
// is known by the id in its packets (StationName / Station), or "ip <address>" when it sends none. A free slot
// takes the next unknown station and keeps it (the caller stores the id). Silence switches nothing: a radio keeps
// its last state until the slot changes or the source stops.
class LoggerStations {
 public:
  // A packet with a slot's id from another address is refused while the slot heard its own address within this.
  static constexpr uint32_t kAddressTakeoverMs = 30000;
  static constexpr size_t kMaxHeard = 6;

  struct Radio {
    bool seen = false;
    uint32_t lastMs = 0;
    SliceState slice;
  };
  struct Slot {
    LoggerStationId id;  // empty = free (learns)
    Ipv4 ip = 0;
    FixedString<15> app;
    bool seen = false;
    uint32_t lastMs = 0;
    uint8_t activeRadio = 0;  // 1 or 2; 0 = not known yet
    Radio radios[2];
  };
  struct Heard {
    LoggerStationId id;
    Ipv4 ip = 0;
    FixedString<15> app;
    uint32_t lastMs = 0;
    int8_t slot = -1;       // slot that follows it, -1 = none
    bool refused = false;   // last packet refused: id taken by another address (conflict) or no free slot
  };
  enum class Result : uint8_t { Ignored, Updated, Learned };

  // The ids as configured (empty = free). A slot whose id changes starts empty (returns true).
  bool configure(size_t slot, std::string_view id);
  // One parsed packet from ip. Learned = a free slot took the station (store slot(i).id now).
  Result onPacket(const LoggerRadioInfo& info, Ipv4 ip, uint32_t nowMs);
  // Channels of the logger block, slot s at s * kLoggerChannelsPerStation: radio 1, radio 2, TX.
  void fill(RadioState& state) const;

  const Slot& slot(size_t i) const { return slots_[i]; }
  size_t heardCount() const { return heardCount_; }
  const Heard& heard(size_t i) const { return heard_[i]; }
  uint32_t packets() const { return packets_; }

 private:
  static LoggerStationId stationId(const LoggerRadioInfo& info, Ipv4 ip);
  void remember(const LoggerStationId& id, Ipv4 ip, const LoggerRadioInfo& info, uint32_t nowMs, int slot,
                bool refused);

  Slot slots_[kLoggerStations];
  Heard heard_[kMaxHeard];
  size_t heardCount_ = 0;
  uint32_t packets_ = 0;
};

}  // namespace bumblebxx
