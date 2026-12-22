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
  // Rules on a sub receiver keep a rig model without one from being chosen.
  RuleEngine& ruleEngine;
  const RadioHub& radios;
  // FlexRadio and TCI address, applied without reboot.
  INetworkEndpoint& flexEndpoint;
  INetworkEndpoint& tciEndpoint;
  ISystemControl& system;
  // A serial interface for the CI-V / serial CAT source exists (or the simulation's virtual rigs): without one
  // the page does not offer the source, as it could never connect.
  bool civPort = false;
  bool catPort = false;
};

// GET/POST /api/connection: which sources are on and their settings (FlexRadio, Icom CI-V, serial CAT, contest logger,
// TCI) on the Connect page. GET ...?models=0 leaves out the rig model tables, which never change (the page polls).
// Switching a source on or off is saved and reboots; the rules stay. Addresses, logger port and slots apply live.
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
