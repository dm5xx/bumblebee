#pragma once

// Simulation only: compiled when platformio.ini sets BUMBLEBXX_SIMULATION (env wt32_eth01_sim).
#if BUMBLEBXX_SIMULATION

#include <cstddef>
#include <cstdint>

#include "config/Settings.h"
#include "core/ICivPort.h"
#include "sim/VirtualIcomRig.h"
#include "sim/VirtualPa.h"

namespace bumblebxx {

struct ScenarioInfo {
  const char* id;
  const char* name;
};

// Switches the CI-V users (the CI-V source and the bridge) between the hardware port and the
// simulated rig/PA, and runs a scenario that changes the rig. RAM only: off after every reboot.
class Simulation {
 public:
  Simulation(const CivSettings& civ, const BridgeSettings& bridge, ICivPortUser& source, ICivPortUser& bridgeUser,
             ICivPort* hardware)
      : rig_(civ), pa_(bridge), source_(source), bridge_(bridgeUser), hardware_(hardware) {}

  static const ScenarioInfo* scenarios(size_t& count);

  void setEnabled(bool enabled);
  bool enabled() const { return enabled_; }
  // nullptr or "" stops the scenario; false for an unknown id.
  bool start(const char* id);
  // "" when no scenario runs.
  const char* scenario() const;

  void loop();

 private:
  void step(uint8_t scenario, uint32_t nowMs);
  void nextBand();
  void tune();
  void nextMode();

  VirtualIcomRig rig_;
  VirtualPa pa_;
  ICivPortUser& source_;
  ICivPortUser& bridge_;
  ICivPort* hardware_;
  bool enabled_ = false;
  int8_t scenario_ = -1;
  uint32_t lastStepMs_ = 0;
  size_t band_ = 0;
  size_t modeIndex_ = 0;
};

}  // namespace bumblebxx

#endif  // BUMBLEBXX_SIMULATION
