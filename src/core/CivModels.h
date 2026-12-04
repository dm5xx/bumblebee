#pragma once

#include <cstddef>
#include <cstdint>
#include <string_view>

namespace bumblebxx {

// Icom HF rigs the CI-V source and the bridge know (IC-7300 and newer, plus IC-7800 and IC-7850/51).
// Facts and their sources: .claude/context/knowledge/civ.md ("HF model profiles"). Stored in settings.json
// by key; append new models, never reuse a key.
enum class CivModelId : uint8_t { Generic, Ic7300, Ic7300Mk2, Ic705, Ic7610, Ic7760, Ic7800, Ic785x };

struct CivModel {
  CivModelId id;
  const char* key;   // settings.json / REST value, e.g. "ic7300"
  const char* name;  // shown in the UI
  uint8_t defaultAddress;
  // Main and sub receiver (07 D2 tells which one is selected; 25/26 01 read the other one). Without:
  // VFO A/B rigs, only the operating frequency (channel Main) is used.
  bool mainSub;
  // Antennas selectable with command 12 (ANT1..ANTn); 0 = the rig has no command 12.
  uint8_t antennas;
};

size_t civModelCount();
const CivModel& civModelAt(size_t index);
const CivModel& civModel(CivModelId id);
// nullptr for an unknown key.
const CivModel* findCivModel(std::string_view key);

}  // namespace bumblebxx
