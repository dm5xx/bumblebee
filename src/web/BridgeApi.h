#pragma once

#include <ArduinoJson.h>

#include "app/CatBridge.h"
#include "app/CivBridge.h"
#include "config/PersistenceService.h"
#include "config/Settings.h"
#include "core/ISystem.h"
#include "web/JsonRoutes.h"

namespace bumblebxx {

struct BridgeApiDependencies {
  Settings& settings;
  ISaveScheduler& saver;
  CivBridge& bridge;
  CatBridge& serialBridge;
  // Switching a bridge on or off reboots: its engine is only created at boot (memory).
  ISystemControl& system;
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
  // Saves; reboots when enabled changed (the engine is only created at boot).
  bool readSource(HttpRequest& request, JsonVariantConst body, SourceId own, SourceId& source);
  void saveAndAnswer(HttpRequest& request, bool enabledChanged);

  JsonRoutes routes_;
  BridgeApiDependencies deps_;
};

}  // namespace bumblebxx
