#pragma once

// Simulation only: compiled when platformio.ini sets BUMBLEBXX_SIMULATION (env wt32_eth01_sim).
#if BUMBLEBXX_SIMULATION

#include "app/HealthMonitor.h"
#include "sim/Simulation.h"
#include "web/HttpServer.h"

namespace bumblebxx {

// GET /api/sim -> {enabled, scenario, scenarios:[{id,name}], fault, faults:[{id,name}], collisions, damaged, overruns}
//   (the counters: all simulated lines since the simulation was switched on)
// POST /api/sim {"enabled":true|false, "scenario":"<id>" or "", "fault":"<id>"} (scenario and fault optional)
// POST /api/sim-restart {} -> the heap counts as critical: planned low-memory restart at the next quiet moment
//   (tests web-tests/load/restart.js and the Settings > Simulation button)
class SimulationApi {
 public:
  SimulationApi(HttpServer& server, Simulation& simulation, HealthMonitor& health)
      : server_(server), simulation_(simulation), health_(health) {}
  void begin();

 private:
  void getSim(HttpRequest& request);
  void postSim(HttpRequest& request);

  HttpServer& server_;
  Simulation& simulation_;
  HealthMonitor& health_;
};

}  // namespace bumblebxx

#endif  // BUMBLEBXX_SIMULATION
