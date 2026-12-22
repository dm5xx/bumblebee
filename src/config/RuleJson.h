#pragma once

#include <ArduinoJson.h>

#include "core/Placeholder.h"
#include "core/Rule.h"

namespace bumblebxx {

// {"minHz":…,"maxHz":…,"url":"…","offUrl":"…","sliceMask":1,"band":"20m","rxAnt":"","txAnt":"","run":"","role":""};
// used for the API, backups and flash. An empty antenna means any antenna. run: "" (any), "run" or "sp";
// role: "" (any) or a logger station role (R, M, R1, R2, R+).
void writeRules(JsonArray out, const RuleList& rules);

// Missing fields default to slice A, no OFF URL, any antenna, any run state and role; band is always derived from
// minHz. An unknown run value is refused.
bool readRule(JsonObjectConst item, Rule& rule);

// [{"name":"relay","value":"http://192.168.0.104:59"}]
void writePlaceholders(JsonArray out, const PlaceholderList& placeholders);
// A missing array means no placeholders. Checks the types only, see validatePlaceholders().
bool readPlaceholders(JsonVariantConst value, PlaceholderList& placeholders);
const char* runConditionKey(RunCondition run);
bool parseRunCondition(const char* text, RunCondition& out);

}  // namespace bumblebxx
