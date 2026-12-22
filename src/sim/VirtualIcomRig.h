#pragma once

// Simulation only: compiled when platformio.ini sets BUMBLEBXX_SIMULATION (env wt32_eth01_sim, and the native tests).
#if BUMBLEBXX_SIMULATION

#include "core/CivModels.h"
#include "core/CivProtocol.h"
#include "core/ICivPort.h"
#include "sim/SimLine.h"

namespace bumblebxx {

// An Icom rig on a simulated CI-V bus, standing in for the hardware. Behaves like the model in
// model (core/CivModels): 03/04/05/06 and transceive work on the selected receiver; rigs
// with main + sub also answer 07 D0/D1/D2/B0 and 25/26 for the other receiver; 12 only with
// antennas; 1C 00 always. Timing, echo, collisions and faults: sim/SimLine. Scenarios
// (sim/Simulation) change its state.
class VirtualIcomRig : public ICivPort {
 public:
  struct Receiver {
    uint32_t hz;
    uint8_t mode;
  };

  // SimFault::Busy: a transceive message every 30 to 93 ms, irregular like a hand on the dial.
  static constexpr uint32_t kDialStepMs = 30;

  // The settings of the CI-V source, read on every use.
  VirtualIcomRig(const CivModelId& model, const uint8_t& address, const uint32_t& baud, SimLine::Clock clock)
      : model_(model), address_(address), line_(true, baud, nullptr, clock) {}

  size_t read(uint8_t* buffer, size_t capacity) override { return line_.hostRead(buffer, capacity); }
  void write(const uint8_t* data, size_t length) override;
  const char* description() const override { return "simulated Icom rig"; }

  void reset();
  // Sends what the rig sends by itself (SimFault::Busy).
  void loop(uint32_t nowMs);
  void setFault(SimFault fault) { line_.setFault(fault); }
  const SimLine::Stats& lineStats() const { return line_.stats(); }
  // Sends 00/01 to all after the scenario changed the selected receiver's frequency or mode.
  void announceMain();
  // Antennas of the configured model (0 = no command 12).
  uint8_t antennaCount() const { return civModel(model_).antennas; }

  // Physical receivers; rigs without sub receiver use main only (sub stands for the other VFO).
  Receiver main{14074000, 0x01};
  Receiver sub{7074000, 0x00};
  // The operator works on the sub receiver (rigs with main + sub).
  bool subSelected = false;
  uint8_t antenna = 0;  // 0 = ANT1 .. 3 = ANT4
  bool transmitting = false;
  // Rig switched off / cable pulled: no answers, no echo.
  bool silent = false;

 private:
  void handle(const civ::Frame& frame);
  void reply(uint8_t to, const uint8_t* body, size_t length);
  void sendFrequency();
  void replyCode(uint8_t to, uint8_t code);
  Receiver& selected() { return subSelected ? sub : main; }
  Receiver& other() { return subSelected ? main : sub; }

  // The address the rig really has: another one than configured with SimFault::WrongAddress.
  uint8_t ownAddress() const;

  const CivModelId& model_;
  const uint8_t& address_;
  civ::FrameParser parser_;
  SimLine line_;
  uint32_t lastDialMs_ = 0;
  uint32_t dialPauseMs_ = kDialStepMs;
  uint32_t dialRandom_ = 1;
};

}  // namespace bumblebxx

#endif  // BUMBLEBXX_SIMULATION
