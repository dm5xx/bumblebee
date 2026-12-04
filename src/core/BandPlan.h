#pragma once

#include <cstddef>
#include <cstdint>
#include <string_view>

namespace bumblebxx {

struct Band {
  const char* name;
  uint32_t minHz;
  uint32_t maxHz;
};

// HF + 6 m band edges for Germany, class A (AFuV Anlage 1, BGBl. 2024 I Nr. 175).
size_t bandCount();
const Band& bandAt(size_t index);
// Returns nullptr when hz is outside all bands.
const Band* findBand(uint32_t hz);
// Band by name ("20m", case-insensitive); nullptr when unknown.
const Band* findBandByName(std::string_view name);

}  // namespace bumblebxx
