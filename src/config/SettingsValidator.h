#pragma once

#include <Arduino.h>

#include "config/Settings.h"

namespace bumblebxx {

bool validateNetwork(const NetworkSettings& network, String& error);
// DNS label: 1-63 letters, digits or '-', not starting or ending with '-'.
bool validateHostname(const String& hostname, String& error);
// User 1-32 characters without ':', password 4-64, both printable ASCII (what every browser sends alike).
bool validateAuth(const String& user, const String& password, String& error);
bool validateFlexEndpoint(const String& host, long port, String& error);
// Raw values from a request; ranges checked before they are narrowed into CivSettings/BridgeSettings.
bool validateCiv(long rigAddress, long controllerAddress, long baud, long pollMs, String& error);
// Serial CAT source: baud up to the model's highest rate (Hamlib), 1 or 2 stop bits, poll 50-5000 ms.
bool validateCat(const CatModel& model, long baud, long stopBits, long pollMs, String& error);
bool validateBridge(long address, long baud, long intervalS, String& error);
// Logger source: UDP port 1-65535; station ids empty or 1-31 printable characters.
bool validateLogger(long port, const String stations[kLoggerStations], String& error);
// Serial bridge: baud and stop bits as for the serial source, repeat interval 1-60 s.
bool validateSerialBridge(const CatModel& model, long baud, long stopBits, long intervalS, String& error);
// UDP beacon: IPv4 address (broadcast, subnet broadcast or a host), port 1-65535, cool-down 0-60 s, heartbeat
// 5-3600 s.
bool validateBeacon(const String& address, long port, long cooldownS, long heartbeatS, String& error);

// For settings read from flash (edited by hand, damaged, or from an older version): every group whose values are
// out of range goes back to its defaults; a static network configuration that cannot work becomes DHCP. Stored
// logins are kept as they are. Returns the number of groups reset.
unsigned sanitizeSettings(Settings& settings);

}  // namespace bumblebxx
