#include "web/StateJson.h"

#include "core/BandPlan.h"

namespace bumblebee {

const char* networkStateName(NetworkState state) {
  switch (state) {
    case NetworkState::Connected:
      return "connected";
    case NetworkState::WaitingForAddress:
      return "waiting for address";
    case NetworkState::NoLink:
    default:
      return "no link";
  }
}

void writeDeviceInfo(JsonObject out, const Settings& settings, const INetworkStatus& network) {
  out["version"] = BUMBLEBEE_VERSION;
  out["hostname"] = settings.hostname;
  out["authUser"] = settings.auth.user;
  out["network"] = networkStateName(network.state());
  out["ip"] = network.ipAddress();
  out["mac"] = network.macAddress();
  out["link"] = network.linkDescription();
  out["dnsServer"] = network.dnsServer();

  JsonObject config = out["netConfig"].to<JsonObject>();
  config["dhcp"] = settings.network.dhcp;
  config["ip"] = settings.network.ip;
  config["subnet"] = settings.network.subnet;
  config["gateway"] = settings.network.gateway;
  config["dns"] = settings.network.dns;
  out["hotSwitchProtect"] = settings.hotSwitchProtect;
}

void writeSystemInfo(JsonObject out, const HealthMonitor& health) {
  const uint32_t freeHeap = ESP.getFreeHeap();
  const uint32_t largestBlock = ESP.getMaxAllocHeap();
  out["uptimeS"] = millis() / 1000;
  out["freeHeap"] = freeHeap;
  out["minFreeHeap"] = health.minFreeHeap();
  out["maxFreeBlock"] = largestBlock;
  out["heapFragmentation"] = freeHeap == 0 ? 0 : 100 - largestBlock * 100 / freeHeap;
  JsonObject cpu = out["cpu"].to<JsonObject>();
  cpu["core0"] = health.cpu().loadPercent(0);
  cpu["core1"] = health.cpu().loadPercent(1);
  cpu["maxLoopMs"] = health.cpu().recentMaxPassUs() / 1000;
  out["resetReason"] = health.resetReason();
}

void writeBandPlan(JsonArray out) {
  for (size_t i = 0; i < bandCount(); ++i) {
    const Band& band = bandAt(i);
    JsonObject item = out.add<JsonObject>();
    item["name"] = band.name;
    item["minHz"] = band.minHz;
    item["maxHz"] = band.maxHz;
  }
}

void StateJsonBuilder::write(JsonObject out) const {
  out["uptimeS"] = millis() / 1000;

  JsonObject net = out["network"].to<JsonObject>();
  net["state"] = networkStateName(network_.state());
  net["ip"] = network_.ipAddress();

  const RadioState& state = radio_.state();
  JsonObject radio = out["radio"].to<JsonObject>();
  radio["source"] = radio_.name();
  radio["tag"] = radio_.tag();
  radio["link"] = radioLinkName(state.link);
  radio["rxAntennas"] = state.rxAntennaList;
  radio["txAntennas"] = state.txAntennaList;
  radio["ptt"] = state.transmitting;
  JsonObject hotSwitch = out["hotSwitch"].to<JsonObject>();
  hotSwitch["enabled"] = rules_.hotSwitchProtect();
  hotSwitch["holding"] = rules_.holding();
  JsonArray slices = radio["slices"].to<JsonArray>();
  for (size_t i = 0; i < kSliceCount; ++i) {
    const SliceState& slice = state.slices[i];
    if (!slice.open) continue;
    JsonObject item = slices.add<JsonObject>();
    item["index"] = i;
    item["name"] = std::string(1, slice.letter);
    item["tx"] = slice.tx;
    item["hasFrequency"] = slice.hasFrequency;
    item["frequencyHz"] = slice.frequencyHz;
    item["mode"] = slice.mode;
    item["rxAnt"] = slice.rxAntenna;
    item["txAnt"] = slice.txAntenna;
    const Band* band = slice.hasFrequency ? findBand(slice.frequencyHz) : nullptr;
    item["band"] = band != nullptr ? band->name : "";
    item["activeRule"] = rules_.activeRule(i);
  }

  JsonObject last = out["lastFire"].to<JsonObject>();
  writeFireResult(last, fireLog_.lastResult());
  last["busy"] = fireLog_.busy();
  out["fireSeq"] = fireLog_.history().sequence();
}

void writeFireResult(JsonObject out, const FireResult& fire) {
  out["seq"] = fire.sequence;
  out["url"] = fire.url;
  out["manual"] = fire.origin.manual();
  out["off"] = fire.origin.off;
  out["rule"] = fire.origin.rule;
  out["slice"] = fire.origin.slice >= 0 ? std::string(1, sliceLetter(static_cast<size_t>(fire.origin.slice))) : "";
  out["ok"] = fire.ok();
  out["code"] = fire.httpCode;
  out["error"] = fire.error;
  out["atUptimeS"] = fire.atUptimeS;
  out["ms"] = fire.durationMs;
}

void writeFireHistory(JsonObject out, const FireHistory& history, const RuleEngine& engine) {
  out["uptimeS"] = millis() / 1000;
  JsonArray recent = out["recent"].to<JsonArray>();
  for (auto it = history.recent().rbegin(); it != history.recent().rend(); ++it) {
    writeFireResult(recent.add<JsonObject>(), *it);
  }
  JsonObject urls = out["urls"].to<JsonObject>();
  for (const Rule& rule : engine.rules()) {
    for (const std::string* url : {&rule.url, &rule.offUrl}) {
      const std::string expanded = engine.expandUrl(*url);
      const FireResult* last = expanded.empty() ? nullptr : history.lastFor(expanded);
      if (last != nullptr && urls[expanded].isNull()) writeFireResult(urls[expanded].to<JsonObject>(), *last);
    }
  }
}

}  // namespace bumblebee
