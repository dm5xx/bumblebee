#pragma once

#include <string>

#include "core/Placeholder.h"
#include "core/Rule.h"

namespace bumblebee {

bool isValidHttpUrl(const std::string& url, std::string& error);
// Empty (any antenna) or up to kMaxAntennaLength letters, digits, '_' and '-'.
bool isValidAntennaName(const std::string& name);

// Checks count, range order, slices, antennas, URLs (with placeholders replaced) and that no
// two ranges of the same slice overlap, whatever their antennas. placeholders must be valid.
// With bandsOnly every range must match a band of the band plan exactly.
bool validateRules(const RuleList& rules, std::string& error, bool bandsOnly = false,
                   const PlaceholderList& placeholders = PlaceholderList());

}  // namespace bumblebee
