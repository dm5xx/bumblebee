#pragma once

#include <cstddef>

namespace bumblebxx {

// Slices A-D of a FlexRadio are shown and can trigger rules; further slices of large radios are
// ignored. Rules address them as channels, see core/Channels.h.
constexpr size_t kSliceCount = 4;

inline char sliceLetter(size_t index) { return static_cast<char>('A' + index); }

}  // namespace bumblebxx
