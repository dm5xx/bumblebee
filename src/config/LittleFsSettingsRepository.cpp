#include "config/LittleFsSettingsRepository.h"

#include <ArduinoJson.h>

#include "config/JsonFile.h"

namespace bumblebxx {

bool LittleFsSettingsRepository::load(Settings& settings) {
  JsonDocument doc;
  if (!readJsonFile(path_, doc)) return false;

  const Settings defaults;
  settings.hostname = doc["hostname"] | defaults.hostname.c_str();
  settings.network.dhcp = doc["network"]["dhcp"] | defaults.network.dhcp;
  settings.network.ip = doc["network"]["ip"] | "";
  settings.network.subnet = doc["network"]["subnet"] | "";
  settings.network.gateway = doc["network"]["gateway"] | "";
  settings.network.dns = doc["network"]["dns"] | "";
  settings.auth.user = doc["auth"]["user"] | defaults.auth.user.c_str();
  settings.auth.password = doc["auth"]["password"] | defaults.auth.password.c_str();
  settings.flex.host = doc["flex"]["host"] | "";
  settings.flex.port = doc["flex"]["port"] | defaults.flex.port;
  settings.hotSwitchProtect = doc["hotSwitchProtect"] | defaults.hotSwitchProtect;
  if (!parseSourceKey(doc["source"] | "flex", settings.source)) settings.source = defaults.source;
  settings.civ.rigAddress = doc["civ"]["rigAddress"] | defaults.civ.rigAddress;
  settings.civ.controllerAddress = doc["civ"]["controllerAddress"] | defaults.civ.controllerAddress;
  settings.civ.baud = doc["civ"]["baud"] | defaults.civ.baud;
  settings.civ.pollMs = doc["civ"]["pollMs"] | defaults.civ.pollMs;
  settings.bridge.enabled = doc["bridge"]["enabled"] | defaults.bridge.enabled;
  settings.bridge.address = doc["bridge"]["address"] | defaults.bridge.address;
  settings.bridge.baud = doc["bridge"]["baud"] | defaults.bridge.baud;
  settings.bridge.intervalS = doc["bridge"]["intervalS"] | defaults.bridge.intervalS;
  return true;
}

bool LittleFsSettingsRepository::save(const Settings& settings) {
  JsonDocument doc;
  doc["hostname"] = settings.hostname;
  doc["network"]["dhcp"] = settings.network.dhcp;
  doc["network"]["ip"] = settings.network.ip;
  doc["network"]["subnet"] = settings.network.subnet;
  doc["network"]["gateway"] = settings.network.gateway;
  doc["network"]["dns"] = settings.network.dns;
  doc["auth"]["user"] = settings.auth.user;
  doc["auth"]["password"] = settings.auth.password;
  doc["flex"]["host"] = settings.flex.host;
  doc["flex"]["port"] = settings.flex.port;
  doc["hotSwitchProtect"] = settings.hotSwitchProtect;
  doc["source"] = sourceKey(settings.source);
  doc["civ"]["rigAddress"] = settings.civ.rigAddress;
  doc["civ"]["controllerAddress"] = settings.civ.controllerAddress;
  doc["civ"]["baud"] = settings.civ.baud;
  doc["civ"]["pollMs"] = settings.civ.pollMs;
  doc["bridge"]["enabled"] = settings.bridge.enabled;
  doc["bridge"]["address"] = settings.bridge.address;
  doc["bridge"]["baud"] = settings.bridge.baud;
  doc["bridge"]["intervalS"] = settings.bridge.intervalS;
  return writeJsonFile(path_, doc);
}

}  // namespace bumblebxx
