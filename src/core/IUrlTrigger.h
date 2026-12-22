#pragma once

#include <cstdint>
#include <string>
#include <vector>

#include "core/Channels.h"

namespace bumblebxx {

// Who asked for a URL call: a rule fired by a channel, or a button in the UI (rule < 0).
struct FireOrigin {
  int rule = -1;
  int channel = -1;
  bool off = false;  // the OFF URL of the rule

  bool manual() const { return rule < 0; }
};

// A rule switching on: the OFF URL of the rule currently on for the same source is called first,
// then onUrl. Each source keeps its own rule that is on, so radios used in parallel do not switch
// each other off.
struct SwitchJob {
  int rule = -1;
  int channel = -1;
  std::string onUrl;
  std::string offUrl;  // called before the next rule of this source switches on
  SourceId source = SourceId::Flex;
};

class IUrlTrigger {
 public:
  virtual ~IUrlTrigger() = default;
  // Must not block; implementations queue the request.
  virtual void fire(const std::string& url, const FireOrigin& origin = FireOrigin()) = 0;
  virtual void switchTo(const SwitchJob& job) = 0;
  // The rule switched on last for the source (its OFF URL comes before the next ON); -1 if none.
  virtual int switchedOnRule(SourceId source) const = 0;
  // After a planned restart: the job's rule is still on at the device, take it as switched on without a call.
  virtual void assumeOn(const SwitchJob& job) = 0;
  // The rule list changed: newIndex[old] is the rule's index now, -1 if it is gone. Its URLs as switched on stay.
  virtual void renumberRules(const std::vector<int>& newIndex) { (void)newIndex; }
};

struct FireResult {
  uint32_t sequence = 0;  // 0 = nothing fired yet
  std::string url;
  FireOrigin origin;
  int httpCode = 0;  // HTTP status; 0 when error is set
  std::string error;
  uint32_t atUptimeS = 0;
  uint32_t durationMs = 0;
  uint8_t attempts = 1;  // 2: the first call failed and was repeated

  // Unreachable, timed out or HTTP 400 and above count as failed.
  bool ok() const { return error.empty() && httpCode > 0 && httpCode < 400; }
};

class FireHistory;

class IFireLog {
 public:
  virtual ~IFireLog() = default;
  virtual const FireResult& lastResult() const = 0;
  virtual bool busy() const = 0;
  // A rule's failed call (after its repeat): the device may not be switched as the active rule says. Kept per source
  // until that source switches successfully; the newest one is returned, sequence == 0 when there is none.
  virtual const FireResult& switchFault() const = 0;
  // Calls made by rules only.
  virtual const FireHistory& history() const = 0;
};

}  // namespace bumblebxx
