#pragma once

// Simulation only: compiled when platformio.ini sets BUMBLEBXX_SIMULATION (env wt32_eth01_sim, and the native tests).
#if BUMBLEBXX_SIMULATION

#include "core/CivProtocol.h"
#include "core/ICivPort.h"
#include "sim/SimLine.h"

namespace bumblebxx {

// A PA on the simulated CI-V bus, for the bridge: listens to transceive messages and also polls
// the bridge's address for frequency and mode (03/04), since it is not known which of the two a
// real PA uses. Without data for kLostMs it shows "COMMUNICATION LOST" like the OM4000A (the time is assumed, the
// manual names none). sim/Simulation logs what it shows.
class VirtualPa : public ICivPort {
 public:
  static constexpr uint8_t kAddress = 0xE1;
  static constexpr uint32_t kPollIntervalMs = 2000;

  static constexpr uint32_t kLostMs = 5000;

  // The settings of the CI-V bridge, read on every use.
  VirtualPa(const uint8_t& address, const uint32_t& baud, SimLine::Clock clock)
      : address_(address), line_(true, baud, nullptr, clock) {}

  size_t read(uint8_t* buffer, size_t capacity) override { return line_.hostRead(buffer, capacity); }
  void write(const uint8_t* data, size_t length) override;
  const char* description() const override { return "simulated PA"; }

  void reset();
  void loop(uint32_t nowMs);
  void setFault(SimFault fault) { line_.setFault(fault); }
  const SimLine::Stats& lineStats() const { return line_.stats(); }

  // What the PA shows: 0 = no frequency yet, nullptr = no mode yet.
  uint32_t frequencyHz() const { return hz_; }
  const char* mode() const { return civ::modeName(mode_); }
  bool communicationLost() const { return lost_; }
  uint32_t pollsSent() const { return pollsSent_; }
  uint32_t pollsAnswered() const { return pollsAnswered_; }

 private:
  void handle(const civ::Frame& frame);

  const uint8_t& address_;
  civ::FrameParser parser_;
  SimLine line_;
  bool heard_ = false;
  bool lost_ = true;
  uint32_t lastHeardMs_ = 0;
  uint32_t pollsSent_ = 0;
  uint32_t pollsAnswered_ = 0;
  uint32_t lastPollMs_ = 0;
  bool pollMode_ = false;
  uint32_t hz_ = 0;
  uint8_t mode_ = 0xFF;
};

}  // namespace bumblebxx

#endif  // BUMBLEBXX_SIMULATION
