#pragma once

// Simulation only: compiled when platformio.ini sets BUMBLEBXX_SIMULATION (env wt32_eth01_sim).
#if BUMBLEBXX_SIMULATION

#include "config/Settings.h"
#include "core/CivProtocol.h"
#include "core/ICivPort.h"
#include "sim/CivByteQueue.h"

namespace bumblebxx {

// A PA on the simulated CI-V bus, for the bridge: listens to transceive messages and also polls
// the bridge's address for frequency and mode (03/04), since it is not known which of the two a
// real PA uses. Logs every frequency it learns to the serial port.
class VirtualPa : public ICivPort {
 public:
  static constexpr uint8_t kAddress = 0xE1;
  static constexpr uint32_t kPollIntervalMs = 2000;

  explicit VirtualPa(const BridgeSettings& settings) : settings_(settings) {}

  size_t read(uint8_t* buffer, size_t capacity) override { return out_.pop(buffer, capacity); }
  void write(const uint8_t* data, size_t length) override;
  const char* description() const override { return "simulated PA"; }

  void reset();
  void loop(uint32_t nowMs);

 private:
  void handle(const civ::Frame& frame);

  const BridgeSettings& settings_;
  civ::FrameParser parser_;
  CivByteQueue out_;
  uint32_t lastPollMs_ = 0;
  bool pollMode_ = false;
  uint32_t hz_ = 0;
  uint8_t mode_ = 0xFF;
};

}  // namespace bumblebxx

#endif  // BUMBLEBXX_SIMULATION
