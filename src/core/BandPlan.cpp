#include "core/BandPlan.h"

namespace bumblebee {

namespace {

constexpr Band kBands[] = {
    {"160m", 1810000, 2000000},   {"80m", 3500000, 3800000},    {"60m", 5351500, 5366500},
    {"40m", 7000000, 7200000},    {"30m", 10100000, 10150000},  {"20m", 14000000, 14350000},
    {"17m", 18068000, 18168000},  {"15m", 21000000, 21450000},  {"12m", 24890000, 24990000},
    {"10m", 28000000, 29700000},  {"6m", 50000000, 52000000},
};

}  // namespace

size_t bandCount() { return sizeof(kBands) / sizeof(kBands[0]); }

const Band& bandAt(size_t index) { return kBands[index]; }

const Band* findBand(uint32_t hz) {
  for (const Band& band : kBands) {
    if (hz >= band.minHz && hz <= band.maxHz) return &band;
  }
  return nullptr;
}

}  // namespace bumblebee
