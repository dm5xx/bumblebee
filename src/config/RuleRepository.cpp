#include "config/RuleRepository.h"

#include <ArduinoJson.h>

#include "config/JsonFile.h"
#include "config/RuleJson.h"
#include "core/RuleValidator.h"
#include "util/Log.h"

namespace bumblebee {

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

  RuleList loaded;
  for (JsonObjectConst item : doc["rules"].as<JsonArrayConst>()) {
    if (!readRule(item, loaded.emplace_back())) {
      BB_LOG("Stored rule %u is invalid, stored rules ignored", static_cast<unsigned>(loaded.size()));
      return false;
    }
  }

  if (!validateRules(loaded, error, false, loadedPlaceholders)) {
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

}  // namespace bumblebee
