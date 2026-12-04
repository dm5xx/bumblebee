#pragma once

#include <ArduinoJson.h>

#include "app/CatBridge.h"
#include "app/CivBridge.h"
#include "config/PersistenceService.h"
#include "config/Settings.h"
#include "web/JsonRoutes.h"

namespace bumblebxx {

struct BridgeApiDependencies {
  Settings& settings;
  ISaveScheduler& saver;
  CivBridge& bridge;
  CatBridge& serialBridge;
};

// Bridge settings and status: GET/POST /api/bridge (CI-V), GET/POST /api/serial-bridge, and the URL command
// GET /api/bridge/set (no login) for every running bridge.
class BridgeApi {
 public:
  BridgeApi(HttpServer& server, const BridgeApiDependencies& deps) : routes_(server), deps_(deps) {}

  void begin();

 private:
  void getBridge(HttpRequest& request);
  void postBridge(HttpRequest& request, JsonVariantConst body);
  void getBridgeSet(HttpRequest& request);
  void getSerialBridge(HttpRequest& request);
  void postSerialBridge(HttpRequest& request, JsonVariantConst body);

  JsonRoutes routes_;
  BridgeApiDependencies deps_;
};

}  // namespace bumblebxx
