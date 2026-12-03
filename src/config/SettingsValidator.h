#pragma once

#include <Arduino.h>

#include "config/Settings.h"

namespace bumblebxx {

bool validateNetwork(const NetworkSettings& network, String& error);
bool validateAuth(const String& user, const String& password, String& error);
bool validateFlexEndpoint(const String& host, long port, String& error);
// Raw values from a request; ranges checked before they are narrowed into CivSettings/BridgeSettings.
bool validateCiv(long rigAddress, long controllerAddress, long baud, long pollMs, String& error);
bool validateBridge(long address, long baud, long intervalS, String& error);

}  // namespace bumblebxx
