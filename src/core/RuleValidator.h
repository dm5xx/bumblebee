#pragma once

#include <string>

#include "core/Placeholder.h"
#include "core/Rule.h"

namespace bumblebxx {

bool isValidHttpUrl(const std::string& url, std::string& error);
// Empty (any antenna) or up to kMaxAntennaLength letters, digits, '_' and '-'.
bool isValidAntennaName(const std::string& name);

// Checks count, range order, channels, antennas, URLs (with placeholders replaced) and that no
// two ranges of the same channel overlap, whatever their antennas. placeholders must be valid.
// A rule using any of bandOnlyChannels (sources that only report the band, e.g. BCD) must match
// a band of the band plan exactly. Rules may only use allowedChannels (those of the active source).
bool validateRules(const RuleList& rules, std::string& error, ChannelMask bandOnlyChannels = 0,
                   const PlaceholderList& placeholders = PlaceholderList(),
                   ChannelMask allowedChannels = kAllChannelsMask);

}  // namespace bumblebxx
