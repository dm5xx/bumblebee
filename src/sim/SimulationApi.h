#pragma once

// Simulation only: compiled when platformio.ini sets BUMBLEBXX_SIMULATION (env wt32_eth01_sim).
#if BUMBLEBXX_SIMULATION

#include "sim/Simulation.h"
#include "web/HttpServer.h"

namespace bumblebxx {

// GET /api/sim -> {enabled, scenario, scenarios:[{id,name}]}
// POST /api/sim {"enabled":true|false, "scenario":"<id>" or ""} (scenario optional)
class SimulationApi {
 public:
  SimulationApi(HttpServer& server, Simulation& simulation) : server_(server), simulation_(simulation) {}
  void begin();

 private:
  void getSim(HttpRequest& request);
  void postSim(HttpRequest& request);

  HttpServer& server_;
  Simulation& simulation_;
};

}  // namespace bumblebxx

#endif  // BUMBLEBXX_SIMULATION
