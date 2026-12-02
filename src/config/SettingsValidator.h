#pragma once

#include <Arduino.h>

#include "config/Settings.h"

namespace bumblebee {

bool validateNetwork(const NetworkSettings& network, String& error);
bool validateAuth(const String& user, const String& password, String& error);
bool validateFlexEndpoint(const String& host, long port, String& error);

}  // namespace bumblebee
