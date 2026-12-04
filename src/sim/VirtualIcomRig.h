#pragma once

// Simulation only: compiled when platformio.ini sets BUMBLEBXX_SIMULATION (env wt32_eth01_sim).
#if BUMBLEBXX_SIMULATION

#include "config/Settings.h"
#include "core/CivProtocol.h"
#include "core/ICivPort.h"
#include "sim/CivByteQueue.h"

namespace bumblebxx {

// An Icom rig on a simulated CI-V bus, standing in for the hardware. Behaves like the model in
// settings.model (core/CivModels): 03/04/05/06 and transceive work on the selected receiver; rigs
// with main + sub also answer 07 D0/D1/D2/B0 and 25/26 for the other receiver; 12 only with
// antennas; 1C 00 always. Echoes every byte written, like the one-wire bus does. Scenarios
// (sim/Simulation) change its state.
class VirtualIcomRig : public ICivPort {
 public:
  struct Receiver {
    uint32_t hz;
    uint8_t mode;
  };

  explicit VirtualIcomRig(const CivSettings& settings) : settings_(settings) {}

  size_t read(uint8_t* buffer, size_t capacity) override { return out_.pop(buffer, capacity); }
  void write(const uint8_t* data, size_t length) override;
  const char* description() const override { return "simulated Icom rig"; }

  void reset();
  // Sends 00/01 to all after the scenario changed the selected receiver's frequency or mode.
  void announceMain();
  // Antennas of the configured model (0 = no command 12).
  uint8_t antennaCount() const { return civModel(settings_.model).antennas; }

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
  void replyCode(uint8_t to, uint8_t code);
  Receiver& selected() { return subSelected ? sub : main; }
  Receiver& other() { return subSelected ? main : sub; }

  const CivSettings& settings_;
  civ::FrameParser parser_;
  CivByteQueue out_;
};

}  // namespace bumblebxx

#endif  // BUMBLEBXX_SIMULATION
