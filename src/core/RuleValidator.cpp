#include "core/RuleValidator.h"

#include <algorithm>

#include "core/BandPlan.h"
#include "core/FrequencyFormat.h"
#include "core/HttpUrl.h"

namespace bumblebxx {

bool isValidHttpUrl(const std::string& url, std::string& error) {
  if (url.size() > kMaxUrlLength) {
    error = "URL is longer than " + std::to_string(kMaxUrlLength) + " characters";
    return false;
  }
  HttpUrl parsed;
  return parseHttpUrl(url, parsed, error);
}

bool isValidAntennaName(const std::string& name) {
  if (name.size() > kMaxAntennaLength) return false;
  for (const char c : name) {
    const bool ok = (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '_' || c == '-';
    if (!ok) return false;
  }
  return true;
}

bool isValidStationRole(const std::string& role) {
  for (const char* known : {"", "R", "M", "R1", "R2", "R+"}) {
    if (role == known) return true;
  }
  return false;
}

namespace {

bool withinOneSource(ChannelMask mask) {
  for (size_t s = 0; s < kSourceCount; ++s) {
    if ((mask & ~channelMaskOf(static_cast<SourceId>(s))) == 0) return true;
  }
  return false;
}

bool isValidRuleUrl(const std::string& url, const PlaceholderList& placeholders, std::string& error) {
  if (url.empty()) return true;
  if (url.size() > kMaxRuleUrlLength) {
    error = "longer than " + std::to_string(kMaxRuleUrlLength) + " characters";
    return false;
  }
  std::string expanded;
  if (!expandPlaceholders(url, placeholders, expanded, error)) return false;
  if (expanded.size() > kMaxUrlLength) {
    error = "longer than " + std::to_string(kMaxUrlLength) + " characters with placeholders replaced";
    return false;
  }
  return isValidHttpUrl(expanded, error);
}

}  // namespace

bool validateRules(const RuleList& rules, std::string& error, ChannelMask bandOnlyChannels,
                   const PlaceholderList& placeholders, ChannelMask allowedChannels) {
  if (rules.size() > kMaxRules) {
    error = "At most " + std::to_string(kMaxRules) + " rules are allowed";
    return false;
  }

  for (size_t i = 0; i < rules.size(); ++i) {
    const Rule& rule = rules[i];
    const std::string prefix = "Rule " + std::to_string(i + 1) + ": ";
    if (rule.minHz >= rule.maxHz) {
      error = prefix + "'from' must be lower than 'to'";
      return false;
    }
    if ((rule.channelMask & ~(kAllChannelsMask & allowedChannels)) != 0) {
      error = prefix + "slice or VFO not available";
      return false;
    }
    // Every source switches its own rules, so a rule cannot be shared between them.
    if (!withinOneSource(rule.channelMask)) {
      error = prefix + "slices or VFOs of different sources";
      return false;
    }
    if ((rule.channelMask & channelMaskOf(SourceId::Tci)) != 0 && !(rule.rxAntenna.empty() && rule.txAntenna.empty())) {
      error = prefix + "TCI reports no antenna";
      return false;
    }
    if (!isValidAntennaName(rule.rxAntenna) || !isValidAntennaName(rule.txAntenna)) {
      error = prefix + "invalid antenna name";
      return false;
    }
    if (!isValidStationRole(rule.role)) {
      error = prefix + "invalid role (R, M, R1, R2 or R+)";
      return false;
    }
    if (rule.hasTagCondition() && (rule.channelMask & ~channelMaskOf(SourceId::Logger)) != 0) {
      error = prefix + "Run/S&P and role need the logger source";
      return false;
    }
    std::string urlError;
    if (!isValidRuleUrl(rule.url, placeholders, urlError)) {
      error = prefix + "ON URL: " + urlError;
      return false;
    }
    if (!isValidRuleUrl(rule.offUrl, placeholders, urlError)) {
      error = prefix + "OFF URL: " + urlError;
      return false;
    }
    if ((rule.channelMask & bandOnlyChannels) != 0) {
      const Band* band = findBand(rule.minHz);
      if (band == nullptr || band->minHz != rule.minHz || band->maxHz != rule.maxHz) {
        error = prefix + "choose a band";
        return false;
      }
    }
  }

  // Ranges may overlap only for rules that share no channel or whose antennas, Run/S&P or role conditions exclude
  // each other.
  std::vector<size_t> order(rules.size());
  for (size_t i = 0; i < order.size(); ++i) order[i] = i;
  std::sort(order.begin(), order.end(), [&rules](size_t a, size_t b) { return rules[a].minHz < rules[b].minHz; });

  for (size_t i = 0; i < order.size(); ++i) {
    const Rule& previous = rules[order[i]];
    for (size_t j = i + 1; j < order.size() && rules[order[j]].minHz <= previous.maxHz; ++j) {
      const Rule& current = rules[order[j]];
      if ((previous.channelMask & current.channelMask) == 0 || previous.excludes(current)) continue;
      error = "Rule " + std::to_string(order[i] + 1) + " (" + formatMHz(previous.minHz) + " - " +
              formatMHz(previous.maxHz) + ") overlaps rule " + std::to_string(order[j] + 1) + " (" +
              formatMHz(current.minHz) + " - " + formatMHz(current.maxHz) + ") for the same slice and antenna";
      return false;
    }
  }
  return true;
}

}  // namespace bumblebxx
