#pragma once

#include <cstddef>
#include <cstdint>

namespace bumblebee {

// Slices A-D are shown and can trigger rules; further slices of large radios are ignored.
constexpr size_t kSliceCount = 4;

inline char sliceLetter(size_t index) { return static_cast<char>('A' + index); }
inline uint8_t sliceBit(size_t index) { return static_cast<uint8_t>(1u << index); }
constexpr uint8_t kAllSlicesMask = (1u << kSliceCount) - 1;

}  // namespace bumblebee
