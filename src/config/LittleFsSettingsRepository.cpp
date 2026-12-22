#include "config/LittleFsSettingsRepository.h"

#include <ArduinoJson.h>

#include "config/JsonFile.h"
#include "config/SettingsValidator.h"
#include "util/Log.h"

namespace bumblebxx {

namespace {

// One list of every stored field (JSON section, key, member, default), walked by the Reader on load and by the
// Writer on save, so both always agree. Keys are the file format of /settings.json: never rename them.
template <typename Io, typename S>
void visitSettings(Io& io, S& s, const Settings& d) {
  io.value(nullptr, "hostname", s.hostname, d.hostname);
  io.value("network", "dhcp", s.network.dhcp, d.network.dhcp);
  io.value("network", "ip", s.network.ip, d.network.ip);
  io.value("network", "subnet", s.network.subnet, d.network.subnet);
  io.value("network", "gateway", s.network.gateway, d.network.gateway);
  io.value("network", "dns", s.network.dns, d.network.dns);
  io.value("auth", "user", s.auth.user, d.auth.user);
  io.value("auth", "password", s.auth.password, d.auth.password);
  io.value("flex", "host", s.flex.host, d.flex.host);
  io.value("flex", "port", s.flex.port, d.flex.port);
  io.value(nullptr, "hotSwitchProtect", s.hotSwitchProtect, d.hotSwitchProtect);
  for (size_t i = 0; i < kSourceCount; ++i) io.value("sources", sourceKey(static_cast<SourceId>(i)), s.sources[i], d.sources[i]);
  io.value("tci", "host", s.tci.host, d.tci.host);
  io.value("tci", "port", s.tci.port, d.tci.port);
  io.value("civ", "model", s.civ.model, d.civ.model);
  io.value("civ", "rigAddress", s.civ.rigAddress, d.civ.rigAddress);
  io.value("civ", "controllerAddress", s.civ.controllerAddress, d.civ.controllerAddress);
  io.value("civ", "baud", s.civ.baud, d.civ.baud);
  io.value("civ", "pollMs", s.civ.pollMs, d.civ.pollMs);
  io.value("serial", "model", s.cat.model, d.cat.model);
  io.value("serial", "baud", s.cat.baud, d.cat.baud);
  io.value("serial", "stopBits", s.cat.stopBits, d.cat.stopBits);
  io.value("serial", "pollMs", s.cat.pollMs, d.cat.pollMs);
  io.value("serial", "autoInfo", s.cat.autoInfo, d.cat.autoInfo);
  io.value("logger", "port", s.logger.port, d.logger.port);
  io.value("logger", "station1", s.logger.stations[0], d.logger.stations[0]);
  io.value("logger", "station2", s.logger.stations[1], d.logger.stations[1]);
  io.value("bridge", "enabled", s.bridge.enabled, d.bridge.enabled);
  io.value("bridge", "source", s.bridge.source, d.bridge.source);
  io.value("bridge", "model", s.bridge.model, d.bridge.model);
  io.value("bridge", "address", s.bridge.address, d.bridge.address);
  io.value("bridge", "baud", s.bridge.baud, d.bridge.baud);
  io.value("bridge", "intervalS", s.bridge.intervalS, d.bridge.intervalS);
  io.value("serialBridge", "enabled", s.serialBridge.enabled, d.serialBridge.enabled);
  io.value("serialBridge", "source", s.serialBridge.source, d.serialBridge.source);
  io.value("serialBridge", "model", s.serialBridge.model, d.serialBridge.model);
  io.value("serialBridge", "baud", s.serialBridge.baud, d.serialBridge.baud);
  io.value("serialBridge", "stopBits", s.serialBridge.stopBits, d.serialBridge.stopBits);
  io.value("serialBridge", "intervalS", s.serialBridge.intervalS, d.serialBridge.intervalS);
  io.value("beacon", "enabled", s.beacon.enabled, d.beacon.enabled);
  io.value("beacon", "address", s.beacon.address, d.beacon.address);
  io.value("beacon", "port", s.beacon.port, d.beacon.port);
  io.value("beacon", "cooldownS", s.beacon.cooldownS, d.beacon.cooldownS);
  io.value("beacon", "heartbeatS", s.beacon.heartbeatS, d.beacon.heartbeatS);
  io.value("beacon", "band", s.beacon.band, d.beacon.band);
  io.value("beacon", "antennas", s.beacon.antennas, d.beacon.antennas);
  io.value("beacon", "tx", s.beacon.tx, d.beacon.tx);
  io.value("beacon", "pttIsChange", s.beacon.pttIsChange, d.beacon.pttIsChange);
}

// Missing or invalid entries take the default.
struct Reader {
  JsonDocument& doc;

  JsonVariantConst at(const char* section, const char* key) const {
    const JsonDocument& in = doc;
    if (section != nullptr) return in[section][key];
    return in[key];
  }
  template <typename T>
  void value(const char* section, const char* key, T& field, const T& fallback) {
    field = at(section, key) | fallback;
  }
  void value(const char* section, const char* key, String& field, const String& fallback) {
    field = at(section, key) | fallback.c_str();
  }
  void value(const char* section, const char* key, SourceId& field, const SourceId& fallback) {
    if (!parseSourceKey(at(section, key) | sourceKey(fallback), field)) field = fallback;
  }
  void value(const char* section, const char* key, CivModelId& field, const CivModelId& fallback) {
    const CivModel* model = findCivModel(at(section, key) | civModel(fallback).key);
    field = model != nullptr ? model->id : fallback;
  }
  void value(const char* section, const char* key, CatModelId& field, const CatModelId& fallback) {
    const CatModel* model = findCatModel(at(section, key) | catModel(fallback).key);
    field = model != nullptr ? model->id : fallback;
  }
};

struct Writer {
  JsonDocument& doc;

  template <typename V>
  void set(const char* section, const char* key, const V& v) {
    if (section != nullptr) {
      doc[section][key] = v;
    } else {
      doc[key] = v;
    }
  }
  template <typename T>
  void value(const char* section, const char* key, const T& field, const T&) {
    set(section, key, field);
  }
  void value(const char* section, const char* key, const SourceId& field, const SourceId&) {
    set(section, key, sourceKey(field));
  }
  void value(const char* section, const char* key, const CivModelId& field, const CivModelId&) {
    set(section, key, civModel(field).key);
  }
  void value(const char* section, const char* key, const CatModelId& field, const CatModelId&) {
    set(section, key, catModel(field).key);
  }
};

// Settings written before sources ran in parallel (up to 0.3.0) name the one active source: it alone is on and the
// bridges follow it.
void adoptSingleSource(const char* key, Settings& settings) {
  SourceId only = SourceId::Flex;
  parseSourceKey(key, only);
  for (size_t i = 0; i < kSourceCount; ++i) settings.sources[i] = static_cast<SourceId>(i) == only;
  // A bridge cannot follow the source on its own port.
  if (only != SourceId::Civ) settings.bridge.source = only;
  if (only != SourceId::Cat) settings.serialBridge.source = only;
}

}  // namespace

bool LittleFsSettingsRepository::load(Settings& settings) {
  JsonDocument doc;
  if (!readJsonFile(path_, doc)) return false;
  const Settings defaults;
  Reader reader{doc};
  visitSettings(reader, settings, defaults);
  if (reader.at(nullptr, "sources").isNull()) adoptSingleSource(reader.at(nullptr, "source") | "", settings);
  const unsigned reset = sanitizeSettings(settings);
  if (reset > 0) BB_LOG("Stored settings: %u groups out of range, defaults used for them", reset);
  return true;
}

bool LittleFsSettingsRepository::save(const Settings& settings) {
  JsonDocument doc;
  const Settings defaults;
  Writer writer{doc};
  visitSettings(writer, settings, defaults);
  return writeJsonFile(path_, doc);
}

}  // namespace bumblebxx
