#pragma once

#include <ArduinoJson.h>

#include "config/Settings.h"

namespace bumblebxx {

// Request bodies that change settings, read the same way by the REST API and the USB setup protocol: each function
// reads its fields, validates them (config/SettingsValidator) and only then writes. false: error is set and nothing
// was changed.

// dhcp, ip, subnet, gateway, dns and hostname (missing = keep the current name).
bool applyNetworkRequest(JsonVariantConst request, Settings& settings, String& error);
// user, password.
bool applyAuthRequest(JsonVariantConst request, Settings& settings, String& error);

// The sources of POST /api/connection, one reader each. Fields missing in the request keep their current value,
// except the FlexRadio address: a missing host means "disabled", a missing port 4992.
bool readFlexRequest(JsonVariantConst request, const FlexSettings& current, FlexSettings& out, String& error);
// TCI server address; missing fields keep their current value, an empty host means "not connected".
bool readTciRequest(JsonVariantConst request, const TciSettings& current, TciSettings& out, String& error);
bool readCivRequest(JsonVariantConst request, const CivSettings& current, CivSettings& out, String& error);
bool readCatRequest(JsonVariantConst request, const CatSettings& current, CatSettings& out, String& error);
bool readLoggerRequest(JsonVariantConst request, const LoggerSettings& current, LoggerSettings& out, String& error);

}  // namespace bumblebxx
