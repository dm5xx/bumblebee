#pragma once

#include <ArduinoJson.h>

#include "core/Placeholder.h"
#include "core/Rule.h"

namespace bumblebxx {

// {"minHz":…,"maxHz":…,"url":"…","offUrl":"…","sliceMask":1,"band":"20m","rxAnt":"","txAnt":""};
// used for the API, backups and flash. An empty antenna means any antenna.
void writeRules(JsonArray out, const RuleList& rules);

// Missing fields default to slice A, no OFF URL and any antenna; band is always derived from minHz.
bool readRule(JsonObjectConst item, Rule& rule);

// [{"name":"relay","value":"http://192.168.0.104:59"}]
void writePlaceholders(JsonArray out, const PlaceholderList& placeholders);
// A missing array means no placeholders. Checks the types only, see validatePlaceholders().
bool readPlaceholders(JsonVariantConst value, PlaceholderList& placeholders);

}  // namespace bumblebxx
