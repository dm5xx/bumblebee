#include "config/LittleFsSettingsRepository.h"

#include <ArduinoJson.h>

#include "config/JsonFile.h"

namespace bumblebee {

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
  return writeJsonFile(path_, doc);
}

}  // namespace bumblebee
