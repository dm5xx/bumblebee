#pragma once

// Simulation only: compiled when platformio.ini sets BUMBLEBXX_SIMULATION (env wt32_eth01_sim).
#if BUMBLEBXX_SIMULATION

#include <string_view>

#include "config/Settings.h"
#include "core/CatProtocol.h"
#include "core/ICatPort.h"
#include "sim/CivByteQueue.h"

namespace bumblebxx {

// A PA on the simulated RS-232 line of the serial bridge: takes what the bridge sends (FA, mode, IF) and also polls
// it (FA and the mode read of the bridge's model, in turn), since it is not known which of the two a real PA such as
// the OM4000A uses. Logs every frequency and mode it learns to the serial port.
class VirtualCatPa : public ICatPort {
 public:
  static constexpr uint32_t kPollIntervalMs = 2000;

  explicit VirtualCatPa(const SerialBridgeSettings& settings) : settings_(settings) {}

  size_t read(uint8_t* buffer, size_t capacity) override { return out_.pop(buffer, capacity); }
  void write(const uint8_t* data, size_t length) override;
  const char* description() const override { return "simulated PA (serial)"; }

  void reset();
  void loop(uint32_t nowMs);

 private:
  void handle(std::string_view message);
  const CatModel& model() const { return catModel(settings_.model); }

  const SerialBridgeSettings& settings_;
  cat::MessageParser parser_;
  CivByteQueue out_;
  uint32_t lastPollMs_ = 0;
  bool pollMode_ = false;
  uint32_t hz_ = 0;
  char mode_ = 0;
};

}  // namespace bumblebxx

#endif  // BUMBLEBXX_SIMULATION
