#pragma once

#include <ArduinoJson.h>

#include "config/PersistenceService.h"
#include "config/Settings.h"
#include "web/JsonRoutes.h"

namespace bumblebxx {

// GET/POST /api/beacon: settings of the UDP status beacon (net/UdpBeacon). Applied live, no reboot.
class BeaconApi {
 public:
  BeaconApi(HttpServer& server, Settings& settings, ISaveScheduler& saver)
      : routes_(server), settings_(settings), saver_(saver) {}

  void begin();

 private:
  void getBeacon(HttpRequest& request);
  void postBeacon(HttpRequest& request, JsonVariantConst body);

  JsonRoutes routes_;
  Settings& settings_;
  ISaveScheduler& saver_;
};

}  // namespace bumblebxx
