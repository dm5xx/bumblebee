#pragma once

#include <cstddef>
#include <cstdint>

#include "core/CivProtocol.h"
#include "core/Confirmed.h"
#include "core/ICivPort.h"
#include "core/IRadioSource.h"
#include "core/PollCycle.h"

namespace bumblebxx {

struct CivLinkConfig {
  uint8_t rigAddress = civ::kDefaultRig;
  uint8_t controllerAddress = civ::kDefaultController;
  uint16_t pollIntervalMs = 200;
  // Capabilities of the rig model (core/CivModels): main + sub receiver, number of antennas (0 = no command 12).
  bool mainSub = false;
  uint8_t antennas = 0;

  bool operator==(const CivLinkConfig& o) const {
    return rigAddress == o.rigAddress && controllerAddress == o.controllerAddress && pollIntervalMs == o.pollIntervalMs &&
           mainSub == o.mainSub && antennas == o.antennas;
  }
  bool operator!=(const CivLinkConfig& o) const { return !(*this == o); }
};

// Controller side of CI-V: polls one Icom rig and takes its transceive messages; reports a RadioState
// (slice 0 = main, slice 1 = sub). Always: operating frequency/mode (03/04) and transmit state (1C 00).
// Rigs with main + sub receiver: which one is selected (07 D2) and the other one's frequency/mode
// (25/26 01), so Main and Sub stay the physical receivers when the operator switches; if the rig
// refuses 07 D2 the selected receiver counts as Main. Rigs with antennas: command 12 (ANT1..ANTn).
// Queries the rig does not support (NG reply or no answer 3x in a row while it answers others) are
// dropped until the link is lost. Model facts: knowledge/civ.md.
class CivRigClient {
 public:
  static constexpr uint32_t kSilenceTimeoutMs = 3000;
  static constexpr uint8_t kMaxMisses = PollCycle<1>::kMaxMisses;
  // "Transmitting" that the rig did not confirm for this long (and kMaxMisses polls) counts as over: it would hold
  // back the rules of hotswitch protect for ever. As long as a silent rig is waited for.
  static constexpr uint32_t kTransmitExpiryMs = kSilenceTimeoutMs;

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
  enum Query : uint8_t { Frequency, Mode, Selection, OtherFrequency, OtherMode, Antenna, Transmit, kQueryCount };

  void reset(uint32_t nowMs);
  void handle(const civ::Frame& frame, uint32_t nowMs);
  void sendQuery(Query query);
  void markUnsupported(Query query);
  bool wanted(Query query) const;
  // Rebuilds state_ from the decoded values; true when it changed. Only called when dirty_.
  bool refresh();

  CivLinkConfig config_;
  ICivPort* port_ = nullptr;
  civ::FrameParser parser_;
  RadioState state_;

  PollCycle<kQueryCount> poll_;
  uint32_t lastHeardMs_ = 0;
  uint32_t lastByteMs_ = 0;
  uint32_t lastTransmitMs_ = 0;  // last valid answer about the transmit state
  bool heard_ = false;
  uint32_t framesReceived_ = 0;

  // The receiver the operator works on (03/04, transceive) and the other one (25/26 01).
  struct Receiver {
    bool known = false;
    uint32_t hz = 0;
    const char* mode = nullptr;
    Confirmed<uint32_t> guard{kFrequencyStepHz};
  };
  // Takes a frequency from an answer; a jump has to be read twice.
  void takeFrequency(Receiver& target, const uint8_t* data, size_t length, Query query);
  // Main/Sub rigs: 03 follows the receiver the operator selected and 25 01 the other one, so a jump of either may
  // mean that the operator switched receivers. True while such a jump waits for the selection (07 D2) to be read
  // after it.
  bool heldForSelection(size_t receiver, const Receiver& target, const uint8_t* data, size_t length);
  struct Jump {
    bool seen = false;
    uint32_t hz = 0;
  };
  Jump jump_[2];              // the held jump of the selected [0] and the other [1] receiver
  bool selectionDue_ = false;  // a jump waits for the selection
  Receiver selected_, other_;
  bool selectionKnown_ = false;
  bool subSelected_ = false;
  Confirmed<int> selectionGuard_;
  Confirmed<int> antennaGuard_;
  int8_t antenna_ = -1;  // 0 = ANT1 .. 3 = ANT4, -1 = unknown
  RadioLink link_ = RadioLink::Disconnected;
  bool transmitting_ = false;
  bool dirty_ = false;  // a decoded value changed since the last refresh()
};

}  // namespace bumblebxx
