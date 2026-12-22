#pragma once

#include <cstddef>
#include <cstdint>
#include <string>

#include "core/Channels.h"
#include "core/FixedString.h"
#include "core/IRadioSource.h"
#include "core/TciProtocol.h"

namespace bumblebxx {

// What a TCI server has reported so far, as RadioState: receiver 1 and 2, each with VFO A and B (channels 1-A .. 2-B).
// Server differences handled here:
// - Thetis reports rx_enable:<n>,false for every receiver while it transmits. That is no closed receiver: a receiver
//   closes only when it stays disabled for kCloseDelayMs without a transmission (otherwise its rule would fire again
//   after every over). Receiver 1 never closes.
// - VFO B counts as open only while it is used: its own receive channel (rx_channel_enable) or split.
// - Servers older than TCI 2.0 have no rx_enable: receiver 2 opens when nothing was said kCloseDelayMs after ready.
// Only reads: readRequest() gives the queries for values the server did not send by itself.
class TciRigState {
 public:
  static constexpr uint32_t kCloseDelayMs = 1000;

  void reset() { *this = TciRigState(); }
  // Returns true when the reported state may have changed.
  bool apply(const tci::Command& command, uint32_t nowMs);
  // Delayed closing and opening of receivers; true when something changed.
  bool tick(uint32_t nowMs);

  // The server finished its greeting: the state is complete enough to be used.
  bool ready() const { return ready_; }
  // Queries for everything still unknown, e.g. "vfo:0,0;modulation:0;"; empty when nothing is missing. Commands without
  // the value argument are pure reads in TCI, they never change or key the radio.
  std::string readRequests() const;

  // Fills slices and transmitting; the link is up to the caller.
  void write(RadioState& out) const;

  size_t receiverCount() const { return receivers_; }
  const char* device() const { return device_.c_str(); }
  const char* protocol() const { return protocol_.c_str(); }

 private:
  struct Vfo {
    bool known = false;
    uint32_t hz = 0;
  };
  struct Receiver {
    Vfo vfo[kTciVfos];
    FixedString<15> mode;
    bool open = false;
    bool enableKnown = false;
    bool closing = false;
    uint32_t closingSinceMs = 0;
    bool channelB = false;
    bool channelBKnown = false;
    bool split = false;
    bool splitKnown = false;
    bool transmitting = false;
    bool transmitKnown = false;
    bool tuning = false;
  };

  bool transmitting() const;
  bool vfoOpen(size_t receiver, size_t vfo) const;
  // Receiver and VFO the transmitter is on.
  void txVfo(size_t& receiver, size_t& vfo) const;
  void setEnabled(size_t receiver, bool enabled, uint32_t nowMs);

  Receiver rx_[kTciReceivers];
  size_t receivers_ = 1;
  size_t txReceiver_ = 0;  // keyed last
  uint32_t txHz_ = 0;
  bool ready_ = false;
  uint32_t readySinceMs_ = 0;
  FixedString<31> device_;
  FixedString<31> protocol_;
};

}  // namespace bumblebxx
