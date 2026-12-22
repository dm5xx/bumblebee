#include "config/RuleJson.h"

#include "core/BandPlan.h"

namespace bumblebxx {

const char* runConditionKey(RunCondition run) {
  switch (run) {
    case RunCondition::Run: return "run";
    case RunCondition::SearchPounce: return "sp";
    case RunCondition::Any:
    default: return "";
  }
}

bool parseRunCondition(const char* text, RunCondition& out) {
  const std::string key = text != nullptr ? text : "";
  if (key.empty()) out = RunCondition::Any;
  else if (key == "run") out = RunCondition::Run;
  else if (key == "sp") out = RunCondition::SearchPounce;
  else return false;
  return true;
}

void writeRules(JsonArray out, const RuleList& rules) {
  for (const Rule& rule : rules) {
    JsonObject item = out.add<JsonObject>();
    item["minHz"] = rule.minHz;
    item["maxHz"] = rule.maxHz;
    item["url"] = rule.url;
    item["offUrl"] = rule.offUrl;
    item["sliceMask"] = rule.channelMask;  // key kept for stored rules and the UI
    item["band"] = rule.band;
    item["rxAnt"] = rule.rxAntenna;
    item["txAnt"] = rule.txAntenna;
    item["run"] = runConditionKey(rule.run);
    item["role"] = rule.role;
  }
}

bool readRule(JsonObjectConst item, Rule& rule) {
  if (!item["minHz"].is<uint32_t>() || !item["maxHz"].is<uint32_t>() || !item["url"].is<const char*>()) return false;
  if (!item["sliceMask"].isNull() && !item["sliceMask"].is<ChannelMask>()) return false;
  for (const char* key : {"offUrl", "rxAnt", "txAnt", "run", "role"}) {
    if (!item[key].isNull() && !item[key].is<const char*>()) return false;
  }
  rule.minHz = item["minHz"].as<uint32_t>();
  rule.maxHz = item["maxHz"].as<uint32_t>();
  rule.url = item["url"].as<const char*>();
  rule.offUrl = item["offUrl"] | "";
  rule.channelMask = item["sliceMask"] | channelBit(0);
  rule.rxAntenna = item["rxAnt"] | "";
  rule.txAntenna = item["txAnt"] | "";
  if (!parseRunCondition(item["run"] | "", rule.run)) return false;
  rule.role = item["role"] | "";
  const Band* band = findBand(rule.minHz);
  rule.band = band != nullptr ? band->name : "";
  return true;
}

void writePlaceholders(JsonArray out, const PlaceholderList& placeholders) {
  for (const Placeholder& placeholder : placeholders) {
    JsonObject item = out.add<JsonObject>();
    item["name"] = placeholder.name;
    item["value"] = placeholder.value;
  }
}

bool readPlaceholders(JsonVariantConst value, PlaceholderList& placeholders) {
  placeholders.clear();
  if (value.isNull()) return true;
  if (!value.is<JsonArrayConst>() || value.size() > kMaxPlaceholders) return false;
  for (JsonObjectConst item : value.as<JsonArrayConst>()) {
    if (!item["name"].is<const char*>() || !item["value"].is<const char*>()) return false;
    placeholders.push_back(Placeholder{item["name"].as<const char*>(), item["value"].as<const char*>()});
  }
  return true;
}

}  // namespace bumblebxx
