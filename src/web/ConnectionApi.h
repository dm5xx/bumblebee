#pragma once

#include <ArduinoJson.h>

#include "app/RadioHub.h"
#include "config/PersistenceService.h"
#include "config/Settings.h"
#include "core/INetworkEndpoint.h"
#include "core/ISystem.h"
#include "core/RuleEngine.h"
#include "web/JsonRoutes.h"

namespace bumblebxx {

struct ConnectionApiDependencies {
  Settings& settings;
  ISaveScheduler& saver;
  // Switching the source clears the rules (they address the channels of one source).
  RuleEngine& ruleEngine;
  const RadioHub& radios;
  // FlexRadio address, applied without reboot.
  INetworkEndpoint& radioEndpoint;
  ISystemControl& system;
  // A serial interface for the CI-V / serial CAT source exists (or the simulation's virtual rigs): without one
  // the page does not offer the source, as it could never connect and switching to it deletes the rules.
  bool civPort = false;
  bool catPort = false;
};

// GET/POST /api/connection: the active source and its settings (FlexRadio, Icom CI-V, serial CAT, contest logger)
// on the Connect page. GET ...?models=0 leaves out the rig model tables, which never change (the page polls). Another source is saved and the device reboots without rules. Logger port and station slots
// apply live.
class ConnectionApi {
 public:
  ConnectionApi(HttpServer& server, const ConnectionApiDependencies& deps) : routes_(server), deps_(deps) {}

  void begin();

 private:
  void getConnection(HttpRequest& request);
  void postConnection(HttpRequest& request, JsonVariantConst body);

  JsonRoutes routes_;
  ConnectionApiDependencies deps_;
};

}  // namespace bumblebxx
