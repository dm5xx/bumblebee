#include "config/RuleRepository.h"

#include <ArduinoJson.h>

#include "config/JsonFile.h"
#include "config/RuleJson.h"
#include "core/RuleValidator.h"
#include "util/Log.h"

namespace bumblebxx {

bool LittleFsRuleRepository::load(RuleList& rules, PlaceholderList& placeholders) {
  JsonDocument doc;
  if (!readJsonFile(path_, doc)) return false;

  PlaceholderList loadedPlaceholders;
  std::string error;
  if (!readPlaceholders(doc["placeholders"], loadedPlaceholders) ||
      !validatePlaceholders(loadedPlaceholders, error)) {
    BB_LOG("Stored placeholders are invalid, stored rules ignored: %s", error.c_str());
    return false;
  }

  const JsonArrayConst items = doc["rules"].as<JsonArrayConst>();
  if (items.size() > kMaxRules) {
    BB_LOG("Stored rules: %u, more than %u, stored rules ignored", static_cast<unsigned>(items.size()),
           static_cast<unsigned>(kMaxRules));
    return false;
  }
  RuleList loaded;
  loaded.reserve(items.size());
  for (JsonObjectConst item : items) {
    if (!readRule(item, loaded.emplace_back())) {
      BB_LOG("Stored rule %u is invalid, stored rules ignored", static_cast<unsigned>(loaded.size()));
      return false;
    }
  }

  if (!validateRules(loaded, error, 0, loadedPlaceholders)) {
    BB_LOG("Stored rules are invalid and were ignored: %s", error.c_str());
    return false;
  }
  rules = loaded;
  placeholders = loadedPlaceholders;
  return true;
}

bool LittleFsRuleRepository::save(const RuleList& rules, const PlaceholderList& placeholders) {
  JsonDocument doc;
  writePlaceholders(doc["placeholders"].to<JsonArray>(), placeholders);
  writeRules(doc["rules"].to<JsonArray>(), rules);
  return writeJsonFile(path_, doc);
}

}  // namespace bumblebxx
