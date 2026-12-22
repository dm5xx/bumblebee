#pragma once

#include <ArduinoJson.h>

#include "app/HealthMonitor.h"
#include "app/RadioHub.h"
#include "config/PersistenceService.h"
#include "config/Settings.h"
#include "core/FireHistory.h"
#include "core/IRadioSource.h"
#include "core/ISystem.h"
#include "core/UdpBeacon.h"
#include "core/IUrlTrigger.h"
#include "core/LoggerStations.h"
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
// CI-V "VFO Main" with one antenna, logger "Radio 1-R1" with one antenna number and Run/S&P + role conditions
// (tagConditions), TCI "VFO 1-A" without antenna.
void writeSourceView(JsonObject out, SourceId source);

// Live state shown in the web UI: radios (every source that is on), band, active rule, last fired URL.
// fireSeq changes with every rule call; the UI then fetches /api/fires.
class StateJsonBuilder {
 public:
  StateJsonBuilder(const RadioHub& radios, const RuleEngine& rules, const IFireLog& fireLog,
                   const INetworkStatus& network, const IHealthStatus& health, const IBeaconStatus& beacon,
                   const ISaveStatus& saves)
      : radios_(radios),
        rules_(rules),
        fireLog_(fireLog),
        network_(network),
        health_(health),
        beacon_(beacon),
        saves_(saves) {}

  void write(JsonObject out) const;
  // The logger source's stations (stations of its entry in radios); nullptr while it is off.
  void setLoggerStations(const LoggerStations* stations) { loggerStations_ = stations; }

 private:
  void writeRadio(JsonObject out, SourceId id, const IRadioSource& source) const;

  const RadioHub& radios_;
  const RuleEngine& rules_;
  const IFireLog& fireLog_;
  const INetworkStatus& network_;
  const IHealthStatus& health_;
  const IBeaconStatus& beacon_;
  const ISaveStatus& saves_;
  const LoggerStations* loggerStations_ = nullptr;
};

// [{"slot":1,"id":"RUN-PC","ip":"192.168.1.5","app":"N1MM","ageS":3,"activeRadio":1,"radios":[ageS or null, ...],
//   "refused":false}, ...]: the slots first (also empty ones, id ""), then stations heard but not followed.
void writeLoggerStations(JsonArray out, const LoggerStations& stations, uint32_t nowMs);

}  // namespace bumblebxx
