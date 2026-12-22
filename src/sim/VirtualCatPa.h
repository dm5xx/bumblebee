#pragma once

// Simulation only: compiled when platformio.ini sets BUMBLEBXX_SIMULATION (env wt32_eth01_sim, and the native tests).
#if BUMBLEBXX_SIMULATION

#include <string_view>

#include "core/CatModels.h"
#include "core/CatProtocol.h"
#include "core/ICatPort.h"
#include "sim/SimLine.h"

namespace bumblebxx {

// A PA on the simulated RS-232 line of the serial bridge: takes what the bridge sends (FA, mode, IF) and also polls
// it (FA and the mode read of the bridge's model, in turn), since it is not known which of the two a real PA such as
// the OM4000A uses. Without data for kLostMs it shows "COMMUNICATION LOST" (time assumed, see sim/VirtualPa).
class VirtualCatPa : public ICatPort {
 public:
  static constexpr uint32_t kPollIntervalMs = 2000;

  static constexpr uint32_t kLostMs = 5000;

  // The settings of the serial bridge, read on every use.
  VirtualCatPa(const CatModelId& model, const uint32_t& baud, const uint8_t& stopBits, SimLine::Clock clock)
      : model_(model), line_(false, baud, &stopBits, clock) {}

  size_t read(uint8_t* buffer, size_t capacity) override { return line_.hostRead(buffer, capacity); }
  void write(const uint8_t* data, size_t length) override;
  const char* description() const override { return "simulated PA (serial)"; }

  void reset();
  void loop(uint32_t nowMs);
  void setFault(SimFault fault) { line_.setFault(fault); }
  const SimLine::Stats& lineStats() const { return line_.stats(); }

  // What the PA shows: 0 = no frequency yet, nullptr = no mode yet.
  uint32_t frequencyHz() const { return hz_; }
  const char* mode() const { return cat::modeName(model().modes, mode_); }
  bool communicationLost() const { return lost_; }

 private:
  void handle(std::string_view message);
  const CatModel& model() const { return catModel(model_); }

  const CatModelId& model_;
  cat::MessageParser parser_;
  SimLine line_;
  bool heard_ = false;
  bool lost_ = true;
  uint32_t lastHeardMs_ = 0;
  uint32_t lastPollMs_ = 0;
  bool pollMode_ = false;
  uint32_t hz_ = 0;
  char mode_ = 0;
};

}  // namespace bumblebxx

#endif  // BUMBLEBXX_SIMULATION
