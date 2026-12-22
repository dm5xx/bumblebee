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
    {"antenna", "Switch antenna ANT1..ANTn of the model (every 4 s)"},
    {"mode", "Mode change (every 3 s)"},
    {"ptt", "PTT (2 s transmit, 3 s receive)"},
    {"linkloss", "Link loss (6 s silent, 10 s back)"},
    {"random", "Random mix (every 2 s)"},
};

constexpr SimFaultInfo kFaults[] = {
    {SimFault::None, "none", "None (clean line, real baud rate timing)"},
    {SimFault::SlowRig, "slow", "Rig answers late (150 ms)"},
    {SimFault::Noise, "noise", "Interference (1 % of the bytes damaged or lost)"},
    {SimFault::Busy, "busy", "Busy rig (CI-V: dial turned all the time, collisions; CAT: \"?;\" now and then)"},
    {SimFault::NoEcho, "noecho", "CI-V interface without echo"},
    {SimFault::WrongBaud, "baud", "Baud rate does not match"},
    {SimFault::WrongAddress, "address", "CI-V address does not match"},
    {SimFault::Standby, "standby", "Rig and amplifier switched off"},
    {SimFault::Limited, "limited", "Older rig (refuses optional queries)"},
};

constexpr uint8_t kModes[] = {0x00, 0x01, 0x03, 0x04, 0x02, 0x05};  // LSB USB CW RTTY AM FM
constexpr uint32_t kTuneStepHz = 5000;

uint32_t bandCenter(const Band& band) { return band.minHz + (band.maxHz - band.minHz) / 2; }

}  // namespace

const ScenarioInfo* Simulation::scenarios(size_t& count) {
  count = kScenarioCount;
  return kScenarios;
}

const SimFaultInfo* Simulation::faults(size_t& count) {
  count = sizeof(kFaults) / sizeof(kFaults[0]);
  return kFaults;
}

uint32_t Simulation::clockUs() { return micros(); }

void Simulation::applyFault(SimFault fault) {
  fault_ = fault;
  rig_.setFault(fault);
  pa_.setFault(fault);
  catRig_.setFault(fault);
  catPa_.setFault(fault);
}

bool Simulation::setFault(const char* id) {
  for (const SimFaultInfo& info : kFaults) {
    if (id == nullptr || strcmp(info.id, id) != 0) continue;
    if (info.fault != fault_) BB_LOG("Simulation line fault: %s", id);
    applyFault(info.fault);
    return true;
  }
  return false;
}

const char* Simulation::fault() const {
  for (const SimFaultInfo& info : kFaults) {
    if (info.fault == fault_) return info.id;
  }
  return "";
}

SimLine::Stats Simulation::lineStats() const {
  SimLine::Stats sum;
  for (const SimLine::Stats* s : {&rig_.lineStats(), &pa_.lineStats(), &catRig_.lineStats(), &catPa_.lineStats()}) {
    sum.collisions += s->collisions;
    sum.damaged += s->damaged;
    sum.overruns += s->overruns;
  }
  return sum;
}

void Simulation::logPa(const char* name, const Shown& now, Shown& last) {
  if (now.lost != last.lost) BB_LOG("%s: %s", name, now.lost ? "COMMUNICATION LOST" : "receives data");
  if (now.hz != last.hz) BB_LOG("%s: %lu Hz", name, static_cast<unsigned long>(now.hz));
  if (now.mode != last.mode) BB_LOG("%s: mode %s", name, now.mode != nullptr ? now.mode : "?");
  last = now;
}

void Simulation::logPas() {
  logPa("Sim PA", {pa_.frequencyHz(), pa_.mode(), pa_.communicationLost()}, civPaShown_);
  logPa("Sim serial PA", {catPa_.frequencyHz(), catPa_.mode(), catPa_.communicationLost()}, catPaShown_);
}

void Simulation::setEnabled(bool enabled) {
  if (enabled == enabled_) return;
  enabled_ = enabled;
  scenario_ = -1;
  antennaStep_ = 0;
  rig_.reset();
  pa_.reset();
  catRig_.reset();
  catPa_.reset();
  if (!enabled) applyFault(SimFault::None);
  civPaShown_ = catPaShown_ = Shown();
  mirrorToCat();
  if (civ_.source != nullptr) civ_.source->setPort(enabled ? static_cast<ICivPort*>(&rig_) : civ_.hardware);
  civ_.bridge.setPort(enabled ? static_cast<ICivPort*>(&pa_) : civ_.hardware);
  if (cat_.source != nullptr) cat_.source->setPort(enabled ? static_cast<ICatPort*>(&catRig_) : cat_.hardware);
  cat_.bridge.setPort(enabled ? static_cast<ICatPort*>(&catPa_) : cat_.hardware);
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
    case Antenna: {
      // One step for both rigs; each wraps at its own model's antenna count.
      ++antennaStep_;
      const uint8_t antennas = rig_.antennaCount();
      rig_.antenna = antennas > 0 ? static_cast<uint8_t>(antennaStep_ % antennas) : 0;
      break;
    }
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

void Simulation::mirrorToCat() {
  const auto same = [](const VirtualCatRig::Vfo& vfo, const VirtualIcomRig::Receiver& rx) {
    const char* name = civ::modeName(rx.mode);
    return vfo.hz == rx.hz && vfo.mode == name;
  };
  const uint8_t antennas = catRig_.antennaCount();
  const uint8_t antenna = antennas > 0 ? static_cast<uint8_t>(antennaStep_ % antennas) : 0;
  const bool changed = !same(catRig_.a, rig_.main) || !same(catRig_.b, rig_.sub) || catRig_.antenna != antenna ||
                       catRig_.transmitting != rig_.transmitting;
  catRig_.a = {rig_.main.hz, civ::modeName(rig_.main.mode)};
  catRig_.b = {rig_.sub.hz, civ::modeName(rig_.sub.mode)};
  catRig_.antenna = antenna;
  catRig_.transmitting = rig_.transmitting;
  catRig_.silent = rig_.silent;
  if (changed) catRig_.announce();
}

void Simulation::loop() {
  if (!enabled_) return;
  const uint32_t now = millis();
  rig_.loop(now);
  pa_.loop(now);
  catPa_.loop(now);
  if (scenario_ >= 0) step(static_cast<uint8_t>(scenario_), now);
  mirrorToCat();
  logPas();
}

}  // namespace bumblebxx

#endif  // BUMBLEBXX_SIMULATION
