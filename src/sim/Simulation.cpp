#include "sim/Simulation.h"

#if BUMBLEBXX_SIMULATION

#include <Arduino.h>

#include <cstring>

#include "core/BandPlan.h"
#include "util/Log.h"

namespace bumblebxx {

namespace {

enum Scenario : uint8_t { Bands, Tune, Vfo, Antenna, Mode, Ptt, LinkLoss, Random, kScenarioCount };

constexpr ScenarioInfo kScenarios[kScenarioCount] = {
    {"bands", "Band change (next band every 3 s)"},
    {"tune", "Tuning (5 kHz steps every 0.5 s)"},
    {"vfo", "Swap main and sub (every 4 s)"},
    {"antenna", "Switch ANT1 / ANT2 (every 4 s)"},
    {"mode", "Mode change (every 3 s)"},
    {"ptt", "PTT (2 s transmit, 3 s receive)"},
    {"linkloss", "Link loss (6 s silent, 10 s back)"},
    {"random", "Random mix (every 2 s)"},
};

constexpr uint8_t kModes[] = {0x00, 0x01, 0x03, 0x04, 0x02, 0x05};  // LSB USB CW RTTY AM FM
constexpr uint32_t kTuneStepHz = 5000;

uint32_t bandCenter(const Band& band) { return band.minHz + (band.maxHz - band.minHz) / 2; }

}  // namespace

const ScenarioInfo* Simulation::scenarios(size_t& count) {
  count = kScenarioCount;
  return kScenarios;
}

void Simulation::setEnabled(bool enabled) {
  if (enabled == enabled_) return;
  enabled_ = enabled;
  scenario_ = -1;
  rig_.reset();
  pa_.reset();
  source_.setPort(enabled ? static_cast<ICivPort*>(&rig_) : hardware_);
  bridge_.setPort(enabled ? static_cast<ICivPort*>(&pa_) : hardware_);
  BB_LOG("Simulation %s", enabled ? "on" : "off");
}

bool Simulation::start(const char* id) {
  if (id == nullptr || id[0] == '\0') {
    scenario_ = -1;
    rig_.silent = false;
    rig_.transmitting = false;
    return true;
  }
  for (uint8_t i = 0; i < kScenarioCount; ++i) {
    if (strcmp(kScenarios[i].id, id) != 0) continue;
    if (!enabled_) setEnabled(true);
    scenario_ = static_cast<int8_t>(i);
    rig_.silent = false;
    rig_.transmitting = false;
    lastStepMs_ = millis();
    BB_LOG("Simulation scenario: %s", id);
    return true;
  }
  return false;
}

const char* Simulation::scenario() const { return scenario_ < 0 ? "" : kScenarios[scenario_].id; }

void Simulation::nextBand() {
  band_ = (band_ + 1) % bandCount();
  rig_.main.hz = bandCenter(bandAt(band_));
}

void Simulation::tune() {
  const Band* band = findBand(rig_.main.hz);
  if (band == nullptr) band = &bandAt(band_);
  rig_.main.hz += kTuneStepHz;
  if (rig_.main.hz > band->maxHz) rig_.main.hz = band->minHz;
}

void Simulation::nextMode() {
  modeIndex_ = (modeIndex_ + 1) % sizeof(kModes);
  rig_.main.mode = kModes[modeIndex_];
}

void Simulation::step(uint8_t scenario, uint32_t nowMs) {
  static constexpr uint32_t kPeriods[kScenarioCount] = {3000, 500, 4000, 4000, 3000, 0, 0, 2000};
  uint32_t period = kPeriods[scenario];
  if (scenario == Ptt) period = rig_.transmitting ? 2000 : 3000;
  if (scenario == LinkLoss) period = rig_.silent ? 6000 : 10000;
  if (nowMs - lastStepMs_ < period) return;
  lastStepMs_ = nowMs;

  if (scenario == Random) scenario = static_cast<uint8_t>(random(Bands, LinkLoss));  // LinkLoss itself excluded
  switch (scenario) {
    case Bands:
      nextBand();
      rig_.announceMain();
      break;
    case Tune:
      tune();
      rig_.announceMain();
      break;
    case Vfo: {
      const VirtualIcomRig::Receiver swap = rig_.main;
      rig_.main = rig_.sub;
      rig_.sub = swap;
      rig_.announceMain();
      break;
    }
    case Antenna:
      rig_.antenna ^= 1;
      break;
    case Mode:
      nextMode();
      rig_.announceMain();
      break;
    case Ptt:
      rig_.transmitting = !rig_.transmitting;
      break;
    case LinkLoss:
      rig_.silent = !rig_.silent;
      BB_LOG("Simulation: rig %s", rig_.silent ? "silent" : "back");
      break;
    default:
      break;
  }
}

void Simulation::loop() {
  if (!enabled_) return;
  const uint32_t now = millis();
  pa_.loop(now);
  if (scenario_ >= 0) step(static_cast<uint8_t>(scenario_), now);
}

}  // namespace bumblebxx

#endif  // BUMBLEBXX_SIMULATION
