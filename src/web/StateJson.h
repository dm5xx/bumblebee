#pragma once

#include <ArduinoJson.h>

#include "app/HealthMonitor.h"
#include "config/Settings.h"
#include "core/FireHistory.h"
#include "core/IRadioSource.h"
#include "core/ISystem.h"
#include "core/IUrlTrigger.h"
#include "core/RuleEngine.h"

namespace bumblebee {

const char* networkStateName(NetworkState state);

// Firmware, hostname, network configuration and status (no secrets).
void writeDeviceInfo(JsonObject out, const Settings& settings, const INetworkStatus& network);

// Heap and reset diagnostics.
void writeSystemInfo(JsonObject out, const HealthMonitor& health);

void writeBandPlan(JsonArray out);

void writeFireResult(JsonObject out, const FireResult& fire);

// {"recent":[newest first], "urls":{"<ON or OFF url of a current rule, as called>": last result}}.
void writeFireHistory(JsonObject out, const FireHistory& history, const RuleEngine& engine);

// Live state shown in the web UI: radio, band, active rule, last fired URL. fireSeq changes
// with every rule call; the UI then fetches /api/fires.
class StateJsonBuilder {
 public:
  StateJsonBuilder(const IRadioSource& radio, const RuleEngine& rules, const IFireLog& fireLog,
                   const INetworkStatus& network)
      : radio_(radio), rules_(rules), fireLog_(fireLog), network_(network) {}

  void write(JsonObject out) const;

 private:
  const IRadioSource& radio_;
  const RuleEngine& rules_;
  const IFireLog& fireLog_;
  const INetworkStatus& network_;
};

}  // namespace bumblebee
