#include "core/CivModels.h"

#include "core/CivProtocol.h"

namespace bumblebxx {

namespace {

// Default addresses: Hamlib icom priv caps (commit 1b47b605096c) and plicht.de; receivers and antennas: Hamlib
// caps, IC-7300 and IC-7800 Icom command tables. Details in knowledge/civ.md.
constexpr CivModel kModels[] = {
    {CivModelId::Generic, "generic", "Other / generic (frequency, mode, PTT)", civ::kDefaultRig, false, 0},
    {CivModelId::Ic7300, "ic7300", "IC-7300", 0x94, false, 0},
    {CivModelId::Ic7300Mk2, "ic7300mk2", "IC-7300MK2", 0xB6, false, 0},
    {CivModelId::Ic705, "ic705", "IC-705", 0xA4, false, 0},
    {CivModelId::Ic7610, "ic7610", "IC-7610", 0x98, true, 2},
    {CivModelId::Ic7760, "ic7760", "IC-7760", 0xB2, true, 4},
    {CivModelId::Ic7800, "ic7800", "IC-7800", 0x6A, true, 4},
    {CivModelId::Ic785x, "ic785x", "IC-7850/7851", 0x8E, true, 4},
};

}  // namespace

size_t civModelCount() { return sizeof(kModels) / sizeof(kModels[0]); }

const CivModel& civModelAt(size_t index) { return kModels[index < civModelCount() ? index : 0]; }

const CivModel& civModel(CivModelId id) {
  for (const CivModel& model : kModels) {
    if (model.id == id) return model;
  }
  return kModels[0];
}

const CivModel* findCivModel(std::string_view key) {
  for (const CivModel& model : kModels) {
    if (key == model.key) return &model;
  }
  return nullptr;
}

}  // namespace bumblebxx
