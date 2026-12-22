#pragma once

#include <cstdint>

#include "core/FixedString.h"

namespace bumblebxx {

// Run or search & pounce, as a contest logger reports it (N1MM/DXLog/OpsLog RadioInfo IsRunning). Radios report
// Unknown.
enum class RunState : uint8_t { Unknown, Run, SearchPounce };

// Station role in a multi-op network (DXLog RadioInfo StationType: R, M, R1, R2, R+). Empty = not reported.
using StationRole = FixedString<3>;

// What a channel reports besides frequency and antennas; rules can require it (core/Rule.h).
struct ChannelTags {
  RunState run = RunState::Unknown;
  StationRole role;

  bool operator==(const ChannelTags& other) const { return run == other.run && role == other.role; }
  bool operator!=(const ChannelTags& other) const { return !(*this == other); }
};

}  // namespace bumblebxx
