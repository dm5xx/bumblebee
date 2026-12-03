#pragma once

// Simulation only: compiled when platformio.ini sets BUMBLEBXX_SIMULATION (env wt32_eth01_sim).
#if BUMBLEBXX_SIMULATION

#include "config/Settings.h"
#include "core/CivProtocol.h"
#include "core/ICivPort.h"
#include "sim/CivByteQueue.h"

namespace bumblebxx {

// An Icom rig on a simulated CI-V bus, standing in for the hardware: answers the requests of
// CivRigClient at the configured rig address (03, 04, 25, 26, 12, 1C 00; sets 05, 06, 07, 12),
// sends transceive messages when its frequency or mode changes, and echoes every byte written,
// like the one-wire bus does. Scenarios (sim/Simulation) change its state.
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
  // Sends 00/01 to all after the scenario changed main frequency or mode.
  void announceMain();

  Receiver main{14074000, 0x01};
  Receiver sub{7074000, 0x00};
  uint8_t antenna = 0;  // 0 = ANT1, 1 = ANT2
  bool transmitting = false;
  // Rig switched off / cable pulled: no answers, no echo.
  bool silent = false;

 private:
  void handle(const civ::Frame& frame);
  void reply(uint8_t to, const uint8_t* body, size_t length);
  void replyCode(uint8_t to, uint8_t code);

  const CivSettings& settings_;
  civ::FrameParser parser_;
  CivByteQueue out_;
};

}  // namespace bumblebxx

#endif  // BUMBLEBXX_SIMULATION
