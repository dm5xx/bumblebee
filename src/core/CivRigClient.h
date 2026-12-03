#pragma once

#include <cstddef>
#include <cstdint>

#include "core/CivProtocol.h"
#include "core/ICivPort.h"
#include "core/IRadioSource.h"

namespace bumblebxx {

struct CivLinkConfig {
  uint8_t rigAddress = civ::kDefaultRig;
  uint8_t controllerAddress = civ::kDefaultController;
  uint16_t pollIntervalMs = 200;

  bool operator==(const CivLinkConfig& o) const {
    return rigAddress == o.rigAddress && controllerAddress == o.controllerAddress && pollIntervalMs == o.pollIntervalMs;
  }
  bool operator!=(const CivLinkConfig& o) const { return !(*this == o); }
};

// Controller side of CI-V: polls one Icom rig for main frequency and mode, sub receiver frequency
// and mode, antenna and transmit state, and also takes the rig's transceive messages. Reports the
// result as a RadioState (slice 0 = main, slice 1 = sub). Queries the rig does not support (NG
// reply, or no answer while it answers others) are dropped until the link is lost.
// The sub, antenna and transmit commands are model specific (see knowledge/civ.md).
class CivRigClient {
 public:
  static constexpr uint32_t kSilenceTimeoutMs = 3000;
  static constexpr uint8_t kMaxMisses = 3;

  void configure(const CivLinkConfig& config, uint32_t nowMs);
  const CivLinkConfig& config() const { return config_; }
  // nullptr = no interface: the link stays disconnected.
  void setPort(ICivPort* port, uint32_t nowMs);
  ICivPort* port() const { return port_; }

  // Reads answers and sends the next poll; true when state() changed.
  bool loop(uint32_t nowMs);

  const RadioState& state() const { return state_; }
  uint32_t framesReceived() const { return framesReceived_; }

 private:
  enum Query : uint8_t { MainFrequency, MainMode, SubFrequency, SubMode, Antenna, Transmit, kQueryCount };

  void reset(uint32_t nowMs);
  void handle(const civ::Frame& frame, uint32_t nowMs);
  void sendQuery(Query query, uint32_t nowMs);
  void markUnsupported(Query query);
  // Rebuilds state_ from the decoded values; true when it changed. Only called when dirty_.
  bool refresh();

  CivLinkConfig config_;
  ICivPort* port_ = nullptr;
  civ::FrameParser parser_;
  RadioState state_;

  bool supported_[kQueryCount] = {};
  uint8_t misses_[kQueryCount] = {};
  bool pending_ = false;
  Query pendingQuery_ = MainFrequency;
  Query nextQuery_ = MainFrequency;
  uint32_t lastPollMs_ = 0;
  uint32_t lastHeardMs_ = 0;
  bool heard_ = false;
  uint32_t framesReceived_ = 0;

  bool mainKnown_ = false, subKnown_ = false;
  uint32_t mainHz_ = 0, subHz_ = 0;
  const char* mainMode_ = nullptr;
  const char* subMode_ = nullptr;
  int8_t antenna_ = -1;  // 0 = ANT1, 1 = ANT2, -1 = unknown
  RadioLink link_ = RadioLink::Disconnected;
  bool transmitting_ = false;
  bool dirty_ = false;  // a decoded value changed since the last refresh()
};

}  // namespace bumblebxx
