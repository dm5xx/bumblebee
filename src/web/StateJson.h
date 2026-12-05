#pragma once

#include <ArduinoJson.h>

#include "app/HealthMonitor.h"
#include "app/RadioHub.h"
#include "config/Settings.h"
#include "core/FireHistory.h"
#include "core/IRadioSource.h"
#include "core/ISystem.h"
#include "core/UdpBeacon.h"
#include "core/IUrlTrigger.h"
#include "core/RuleEngine.h"

namespace bumblebxx {

const char* networkStateName(NetworkState state);

// Firmware, hostname, network configuration and status (no secrets).
void writeDeviceInfo(JsonObject out, const Settings& settings, const INetworkStatus& network);

// Heap and reset diagnostics.
void writeSystemInfo(JsonObject out, const HealthMonitor& health);

void writeBandPlan(JsonArray out);

void writeFireResult(JsonObject out, const FireResult& fire);

// {"recent":[newest first], "urls":{"<ON or OFF url of a current rule, as called>": last result}}.
void writeFireHistory(JsonObject out, const FireHistory& history, const RuleEngine& engine);

// How the UI labels the channels and antennas of a source: Flex "Slice A" with RX and TX antenna,
// CI-V "VFO Main" with one antenna.
void writeSourceView(JsonObject out, SourceId source);

// Live state shown in the web UI: radio (the active source), band, active rule, last fired URL.
// fireSeq changes with every rule call; the UI then fetches /api/fires.
class StateJsonBuilder {
 public:
  StateJsonBuilder(const RadioHub& radios, const RuleEngine& rules, const IFireLog& fireLog,
                   const INetworkStatus& network, const IHealthStatus& health, const IBeaconStatus& beacon)
      : radios_(radios), rules_(rules), fireLog_(fireLog), network_(network), health_(health), beacon_(beacon) {}

  void write(JsonObject out) const;

 private:
  const RadioHub& radios_;
  const RuleEngine& rules_;
  const IFireLog& fireLog_;
  const INetworkStatus& network_;
  const IHealthStatus& health_;
  const IBeaconStatus& beacon_;
};

}  // namespace bumblebxx
