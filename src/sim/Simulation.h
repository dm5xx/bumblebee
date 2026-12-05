#pragma once

// Simulation only: compiled when platformio.ini sets BUMBLEBXX_SIMULATION (env wt32_eth01_sim).
#if BUMBLEBXX_SIMULATION

#include <cstddef>
#include <cstdint>

#include "config/Settings.h"
#include "core/ICatPort.h"
#include "core/ICivPort.h"
#include "sim/VirtualCatPa.h"
#include "sim/VirtualCatRig.h"
#include "sim/VirtualIcomRig.h"
#include "sim/VirtualPa.h"

namespace bumblebxx {

struct ScenarioInfo {
  const char* id;
  const char* name;
};

// The users of one port kind and its hardware port: the source and the bridge on CI-V or on serial CAT.
template <typename Port, typename User>
struct SimPorts {
  // nullptr unless that source is the active one (only the active source exists, app/ActiveSource).
  User* source;
  User& bridge;
  Port* hardware;
};

// Switches both ports (CI-V: source + bridge, serial CAT: source + bridge) between their hardware and the simulated
// rigs/PAs, and runs a scenario that changes the rig. The scenario drives the Icom rig; the CAT rig mirrors its state
// (main -> VFO A, sub -> VFO B, mode, antenna, PTT, link loss). RAM only: off after every reboot.
class Simulation {
 public:
  Simulation(const Settings& settings, const SimPorts<ICivPort, ICivPortUser>& civ,
             const SimPorts<ICatPort, ICatPortUser>& cat)
      : rig_(settings.civ), pa_(settings.bridge), catRig_(settings.cat.model), catPa_(settings.serialBridge), civ_(civ),
        cat_(cat) {}

  static const ScenarioInfo* scenarios(size_t& count);

  // In setup(), once the active source exists: its port user (nullptr for the sources that are not active).
  void setSources(ICivPortUser* civ, ICatPortUser* cat) {
    civ_.source = civ;
    cat_.source = cat;
  }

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
  // Copies the Icom rig's state to the CAT rig; announces it when it changed.
  void mirrorToCat();

  VirtualIcomRig rig_;
  VirtualPa pa_;
  VirtualCatRig catRig_;
  VirtualCatPa catPa_;
  SimPorts<ICivPort, ICivPortUser> civ_;
  SimPorts<ICatPort, ICatPortUser> cat_;
  bool enabled_ = false;
  int8_t scenario_ = -1;
  uint32_t lastStepMs_ = 0;
  size_t band_ = 0;
  size_t modeIndex_ = 0;
  uint8_t antennaStep_ = 0;
};

}  // namespace bumblebxx

#endif  // BUMBLEBXX_SIMULATION
