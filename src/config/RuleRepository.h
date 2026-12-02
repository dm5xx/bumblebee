#pragma once

#include "core/Placeholder.h"
#include "core/Rule.h"

namespace bumblebee {

class IRuleRepository {
 public:
  virtual ~IRuleRepository() = default;
  virtual bool load(RuleList& rules, PlaceholderList& placeholders) = 0;
  virtual bool save(const RuleList& rules, const PlaceholderList& placeholders) = 0;
};

class LittleFsRuleRepository : public IRuleRepository {
 public:
  explicit LittleFsRuleRepository(const char* path) : path_(path) {}

  bool load(RuleList& rules, PlaceholderList& placeholders) override;
  bool save(const RuleList& rules, const PlaceholderList& placeholders) override;

 private:
  const char* path_;
};

}  // namespace bumblebee
