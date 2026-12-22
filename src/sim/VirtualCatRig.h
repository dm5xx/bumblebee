#pragma once

// Simulation only: compiled when platformio.ini sets BUMBLEBXX_SIMULATION (env wt32_eth01_sim, and the native tests).
#if BUMBLEBXX_SIMULATION

#include <string_view>

#include "core/CatModels.h"
#include "core/CatProtocol.h"
#include "core/ICatPort.h"
#include "sim/SimLine.h"

namespace bumblebxx {

// A Kenwood, Elecraft or Yaesu rig on a simulated RS-232 line, standing in for the serial hardware. Behaves like
// the model in settings.cat.model (core/CatModels): answers the reads CatRigClient sends for that model (FA, FB, IF, MD /
// MD0 / MD1 / OM0 / OM1, TX, TQ, FT, CB, TB, AN, AI), takes AI0/AI1/AI2 and then sends IF (Kenwood/Elecraft) or FA +
// mode (Yaesu, TS-990S) after every change. No echo (RS-232); timing and faults: sim/SimLine.
// Scenarios (sim/Simulation) change its state.
class VirtualCatRig : public ICatPort {
 public:
  struct Vfo {
    uint32_t hz;
    const char* mode;  // source mode name (LSB, USB, CW, ...); the model's code is looked up from it
  };

  static constexpr uint8_t kBusyEvery = 4;  // SimFault::Busy: every 4th read gets "?;" (not now)

  // The settings of the serial source, read on every use.
  VirtualCatRig(const CatModelId& model, const uint32_t& baud, const uint8_t& stopBits, SimLine::Clock clock)
      : model_(model), line_(false, baud, &stopBits, clock) {}

  size_t read(uint8_t* buffer, size_t capacity) override { return line_.hostRead(buffer, capacity); }
  void write(const uint8_t* data, size_t length) override;
  const char* description() const override { return "simulated CAT rig"; }

  void reset();
  void setFault(SimFault fault) { line_.setFault(fault); }
  const SimLine::Stats& lineStats() const { return line_.stats(); }
  // Sends the auto information after a scenario changed the state (only while AI is on).
  void announce();
  uint8_t antennaCount() const { return model().antennas; }
  bool autoInfo() const { return autoInfo_; }

  Vfo a{14074000, "USB"};
  Vfo b{7074000, "LSB"};
  uint8_t antenna = 0;  // 0 = ANT1
  bool transmitting = false;
  // Rig switched off / cable pulled: no answers.
  bool silent = false;

 private:
  const CatModel& model() const { return catModel(model_); }
  // The model's code for the VFO's mode; a name the model lacks keeps the last code (as a rig stays in its mode).
  char modeCode(const Vfo& vfo, char& last) const;
  void handle(std::string_view request);
  void reply(const char* text, size_t length);
  void replyText(const char* text);

  const CatModelId& model_;
  cat::MessageParser parser_;
  SimLine line_;
  uint8_t reads_ = 0;
  bool autoInfo_ = false;
  char modeA_ = '2';
  char modeB_ = '1';
};

}  // namespace bumblebxx

#endif  // BUMBLEBXX_SIMULATION
