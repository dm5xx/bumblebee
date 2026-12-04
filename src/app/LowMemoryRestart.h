#pragma once

#include <cstdint>

#include "core/ISystem.h"
#include "core/IUrlTrigger.h"
#include "core/RuleEngine.h"

namespace bumblebxx {

// Hands the active rules across the planned low-memory restart in RTC memory (kept over a software reset,
// ESP-IDF RTC_NOINIT_ATTR), so the user notices as little as possible: after the restart the same rule does not
// fire again, and the UI can say once why the device restarted.
class LowMemoryRestart : public IRestartHook {
 public:
  // How long after boot a channel may take to report its frequency again and still resume its rule.
  static constexpr uint32_t kResumeWindowMs = 120000;

  LowMemoryRestart(RuleEngine& rules, IUrlTrigger& trigger) : rules_(rules), trigger_(trigger) {}

  // Call once at boot after the rules are loaded. True when this boot follows the planned restart; the active
  // rules then resume (only if the stored rules did not change). Clears the memo either way.
  bool resumeAfterBoot(uint32_t nowMs);

  void beforeLowMemoryRestart(uint32_t freeHeap, uint32_t largestBlock) override;

 private:
  RuleEngine& rules_;
  IUrlTrigger& trigger_;
};

}  // namespace bumblebxx
