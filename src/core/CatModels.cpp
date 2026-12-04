#include "core/CatModels.h"

namespace bumblebxx {

namespace {

using F = CatFamily;
using D = CatDialect;
using M = CatModeTable;
using A = CatAntennaQuery;

constexpr const char* kYaesuRts991 = "Menu 033 CAT RTS: DISABLE";
constexpr const char* kYaesuRts = "Menu CAT RTS: DISABLE";

// Sources (details in knowledge/cat.md): dialect, modes, antennas from the command references in docs/cat/
// (TS-480/590/890/990 PC command references, Elecraft K3/KX3/KX2 Rev G5 and K4 Rev D12, Yaesu FTDX10/FTDX101/
// FT-991A/FT-710 CAT references); FT-891 from Hamlib only. Stop bits, highest baud rate and RTS/CTS handshake: Hamlib
// rig caps (commit 1b47b605). Handshake menu: FT-991A menu 033, FTDX10/FTDX101/FT-710 "CAT RTS" (CAT references).
constexpr CatModel kModels[] = {
    {CatModelId::Ts480, "ts480", "Kenwood TS-480", F::Kenwood, D::KenwoodIf, M::Kenwood, A::An, 2, false, false, true, 1, 115200, false, nullptr},
    {CatModelId::Ts590s, "ts590s", "Kenwood TS-590S", F::Kenwood, D::KenwoodIf, M::Kenwood, A::Ts590, 2, false, false, true, 1, 115200, true, nullptr},
    {CatModelId::Ts590sg, "ts590sg", "Kenwood TS-590SG", F::Kenwood, D::KenwoodIf, M::Kenwood, A::Ts590, 2, false, false, true, 1, 115200, true, nullptr},
    {CatModelId::Ts890s, "ts890s", "Kenwood TS-890S", F::Kenwood, D::KenwoodIf, M::Ts890, A::Ts890, 2, false, false, true, 1, 115200, false, nullptr},
    {CatModelId::Ts990s, "ts990s", "Kenwood TS-990S", F::Kenwood, D::Ts990, M::Ts990, A::Ts990, 4, false, false, false, 1, 115200, true, nullptr},
    {CatModelId::K3, "k3", "Elecraft K3", F::Elecraft, D::KenwoodIf, M::Elecraft, A::An, 2, false, false, true, 1, 38400, false, nullptr},
    {CatModelId::K3s, "k3s", "Elecraft K3S", F::Elecraft, D::KenwoodIf, M::Elecraft, A::An, 2, false, false, true, 1, 38400, false, nullptr},
    {CatModelId::K4, "k4", "Elecraft K4", F::Elecraft, D::KenwoodIf, M::Elecraft, A::An, 3, false, false, true, 1, 115200, false, nullptr},
    {CatModelId::Kx2, "kx2", "Elecraft KX2", F::Elecraft, D::KenwoodIf, M::Elecraft, A::An, 2, false, false, true, 1, 38400, false, nullptr},
    {CatModelId::Kx3, "kx3", "Elecraft KX3", F::Elecraft, D::KenwoodIf, M::Elecraft, A::An, 2, false, false, true, 1, 38400, false, nullptr},
    {CatModelId::Ft710, "ft710", "Yaesu FT-710", F::Yaesu, D::Yaesu, M::Yaesu, A::None, 0, true, true, true, 1, 115200, false, kYaesuRts},
    {CatModelId::Ft891, "ft891", "Yaesu FT-891", F::Yaesu, D::Yaesu, M::YaesuFt891, A::None, 0, false, false, true, 2, 38400, true, nullptr},
    {CatModelId::Ft991, "ft991", "Yaesu FT-991/FT-991A", F::Yaesu, D::Yaesu, M::YaesuFt991, A::None, 0, false, true, true, 2, 38400, true, kYaesuRts991},
    {CatModelId::Ftdx10, "ftdx10", "Yaesu FTDX10", F::Yaesu, D::Yaesu, M::Yaesu, A::None, 0, true, true, true, 2, 38400, true, kYaesuRts},
    {CatModelId::Ftdx101d, "ftdx101d", "Yaesu FTDX101D", F::Yaesu, D::Yaesu, M::YaesuFtdx101, A::Yaesu, 3, true, true, true, 2, 38400, true, kYaesuRts},
    {CatModelId::Ftdx101mp, "ftdx101mp", "Yaesu FTDX101MP", F::Yaesu, D::Yaesu, M::YaesuFtdx101, A::Yaesu, 3, true, true, true, 2, 38400, true, kYaesuRts},
};

}  // namespace

size_t catModelCount() { return sizeof(kModels) / sizeof(kModels[0]); }

const CatModel& catModelAt(size_t index) { return kModels[index < catModelCount() ? index : 0]; }

const CatModel& catModel(CatModelId id) {
  for (const CatModel& model : kModels) {
    if (model.id == id) return model;
  }
  return kModels[0];
}

const CatModel* findCatModel(std::string_view key) {
  for (const CatModel& model : kModels) {
    if (key == model.key) return &model;
  }
  return nullptr;
}

const char* catFamilyKey(CatFamily family) {
  switch (family) {
    case CatFamily::Elecraft: return "elecraft";
    case CatFamily::Yaesu: return "yaesu";
    case CatFamily::Kenwood:
    default: return "kenwood";
  }
}

}  // namespace bumblebxx
