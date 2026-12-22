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

struct SimFaultInfo {
  SimFault fault;
  const char* id;
  const char* name;
};

// The users of one port kind and its hardware port: the source and the bridge on CI-V or on serial CAT.
template <typename Port, typename User>
struct SimPorts {
  // nullptr while that source is off (app/SourceSet).
  User* source;
  User& bridge;
  Port* hardware;
};

// Switches both ports (CI-V: source + bridge, serial CAT: source + bridge) between their hardware and the simulated
// rigs/PAs, and runs a scenario that changes the rig. The scenario drives the Icom rig; the CAT rig mirrors its state
// (main -> VFO A, sub -> VFO B, mode, antenna, PTT, link loss). Independent of the scenario, a line fault
// (sim/SimLine) disturbs all four simulated devices. RAM only: off after every reboot.
class Simulation {
 public:
  Simulation(const Settings& settings, const SimPorts<ICivPort, ICivPortUser>& civ,
             const SimPorts<ICatPort, ICatPortUser>& cat)
      : rig_(settings.civ.model, settings.civ.rigAddress, settings.civ.baud, clockUs),
        pa_(settings.bridge.address, settings.bridge.baud, clockUs),
        catRig_(settings.cat.model, settings.cat.baud, settings.cat.stopBits, clockUs),
        catPa_(settings.serialBridge.model, settings.serialBridge.baud, settings.serialBridge.stopBits, clockUs),
        civ_(civ), cat_(cat) {}

  static const ScenarioInfo* scenarios(size_t& count);
  static const SimFaultInfo* faults(size_t& count);

  // In setup(), once the sources exist: their port users (nullptr for a source that is off).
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
  // False for an unknown id. Stays set until it is changed or the simulation is switched off.
  bool setFault(const char* id);
  const char* fault() const;
  // Sum of all simulated lines since the simulation was switched on.
  SimLine::Stats lineStats() const;

  void loop();

 private:
  static uint32_t clockUs();
  void applyFault(SimFault fault);
  // Logs what the simulated PAs show when it changed.
  void logPas();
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
  SimFault fault_ = SimFault::None;

  struct Shown {
    uint32_t hz = 0;
    const char* mode = nullptr;
    bool lost = true;
  };
  static void logPa(const char* name, const Shown& now, Shown& last);
  Shown civPaShown_, catPaShown_;
};

}  // namespace bumblebxx

#endif  // BUMBLEBXX_SIMULATION
