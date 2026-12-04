#include "sim/SimulationApi.h"

#if BUMBLEBXX_SIMULATION

#include <ArduinoJson.h>

namespace bumblebxx {

void SimulationApi::begin() {
  server_.on("GET", "/api/sim", [this](HttpRequest& request) { getSim(request); });
  server_.on("POST", "/api/sim", [this](HttpRequest& request) { postSim(request); });
  server_.on("POST", "/api/sim-restart", [this](HttpRequest& request) {
    health_.simulateCriticalHeap();
    request.sendOk(true);
  });
}

void SimulationApi::getSim(HttpRequest& request) {
  JsonDocument doc;
  doc["enabled"] = simulation_.enabled();
  doc["scenario"] = simulation_.scenario();
  JsonArray list = doc["scenarios"].to<JsonArray>();
  size_t count = 0;
  const ScenarioInfo* scenarios = Simulation::scenarios(count);
  for (size_t i = 0; i < count; ++i) {
    JsonObject item = list.add<JsonObject>();
    item["id"] = scenarios[i].id;
    item["name"] = scenarios[i].name;
  }
  request.sendJson(doc);
}

void SimulationApi::postSim(HttpRequest& request) {
  const mg_str body = request.body();
  JsonDocument doc;
  if (body.len == 0 || body.len > 256 || deserializeJson(doc, body.buf, body.len)) {
    request.sendError("Invalid JSON");
    return;
  }
  if (!doc["enabled"].is<bool>()) {
    request.sendError("Expected \"enabled\": true or false");
    return;
  }
  if (!doc["scenario"].isNull() && !doc["scenario"].is<const char*>()) {
    request.sendError("Expected \"scenario\": \"<id>\" or \"\"");
    return;
  }
  const bool enabled = doc["enabled"].as<bool>();
  simulation_.setEnabled(enabled);
  if (enabled && !doc["scenario"].isNull() && !simulation_.start(doc["scenario"].as<const char*>())) {
    request.sendError("Unknown scenario");
    return;
  }
  request.sendOk();
}

}  // namespace bumblebxx

#endif  // BUMBLEBXX_SIMULATION
