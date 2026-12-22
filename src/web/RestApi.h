#pragma once

#include <ArduinoJson.h>

#include "app/HealthMonitor.h"
#include "app/RadioHub.h"
#include "config/PersistenceService.h"
#include "config/Settings.h"
#include "core/INetworkEndpoint.h"
#include "core/IRadioSource.h"
#include "core/ISystem.h"
#include "core/IUrlTrigger.h"
#include "core/RuleEngine.h"
#include "web/HttpServer.h"
#include "web/JsonRoutes.h"
#include "web/StateJson.h"

namespace bumblebxx {

struct RestApiDependencies {
  Settings& settings;
  ISaveScheduler& saver;
  RuleEngine& ruleEngine;
  // Channels of the sources for the rules.
  const RadioHub& radios;
  // FlexRadio and TCI address from a restored backup, applied without reboot.
  INetworkEndpoint& flexEndpoint;
  INetworkEndpoint& tciEndpoint;
  IUrlTrigger& urlTrigger;
  const IFireLog& fireLog;
  const INetworkStatus& network;
  const StateJsonBuilder& state;
  const HealthMonitor& health;
  ISystemControl& system;
};

// JSON endpoints under /api used by the web UI: state, rules, fires, backup, device settings. The connection
// (web/ConnectionApi) and the bridges (web/BridgeApi) have their own classes.
class RestApi {
 public:
  RestApi(HttpServer& server, const RestApiDependencies& deps) : routes_(server), deps_(deps) {}

  void begin();

 private:

  void getState(HttpRequest& request);
  void getRules(HttpRequest& request);
  void postRules(HttpRequest& request, JsonVariantConst body);
  void postFire(HttpRequest& request, JsonVariantConst body);
  void getSettings(HttpRequest& request);
  void postNetwork(HttpRequest& request, JsonVariantConst body);
  void postAuth(HttpRequest& request, JsonVariantConst body);
  void postOptions(HttpRequest& request, JsonVariantConst body);
  void postReboot(HttpRequest& request, JsonVariantConst body);
  void getBackup(HttpRequest& request);
  void getFires(HttpRequest& request);
  void postBackup(HttpRequest& request, JsonVariantConst body);
  void postFactoryReset(HttpRequest& request, JsonVariantConst body);

  // Parses and validates {"rules":[...]}; sends the error response itself on failure.
  // Reads and validates "placeholders" and "rules" of body.
  bool readRules(HttpRequest& request, JsonVariantConst body, RuleList& rules, PlaceholderList& placeholders);
  void setHotSwitchProtect(bool enabled);

  JsonRoutes routes_;
  RestApiDependencies deps_;
};

}  // namespace bumblebxx
