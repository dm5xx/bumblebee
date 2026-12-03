#pragma once

#include <ArduinoJson.h>

#include "app/CivBridge.h"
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
#include "web/StateJson.h"

namespace bumblebxx {

struct RestApiDependencies {
  Settings& settings;
  ISaveScheduler& saver;
  RuleEngine& ruleEngine;
  // The active source is shown on the connection page.
  const RadioHub& radios;
  // FlexRadio address, applied without reboot.
  INetworkEndpoint& radioEndpoint;
  const CivBridge& bridge;
  IUrlTrigger& urlTrigger;
  const IFireLog& fireLog;
  const INetworkStatus& network;
  const StateJsonBuilder& state;
  const HealthMonitor& health;
  ISystemControl& system;
};

// JSON endpoints under /api used by the web UI.
class RestApi {
 public:
  RestApi(HttpServer& server, const RestApiDependencies& deps) : server_(server), deps_(deps) {}

  void begin();

 private:
  using JsonHandler = void (RestApi::*)(HttpRequest&, JsonVariantConst);

  void get(const char* path, void (RestApi::*handler)(HttpRequest&));
  // Parses the JSON body and answers 400/413 itself when it is missing or too large.
  void post(const char* path, JsonHandler handler);

  void getState(HttpRequest& request);
  void getRules(HttpRequest& request);
  void postRules(HttpRequest& request, JsonVariantConst body);
  void postFire(HttpRequest& request, JsonVariantConst body);
  void getConnection(HttpRequest& request);
  void postConnection(HttpRequest& request, JsonVariantConst body);
  void getBridge(HttpRequest& request);
  void postBridge(HttpRequest& request, JsonVariantConst body);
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

  HttpServer& server_;
  RestApiDependencies deps_;
};

}  // namespace bumblebxx
