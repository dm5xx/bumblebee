#include "web/StateJson.h"

#include "core/BandPlan.h"
#include "util/Uptime.h"

namespace bumblebxx {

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
  out["version"] = BUMBLEBXX_VERSION;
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
  const uint32_t freeHeap = HealthMonitor::freeHeap();
  const uint32_t largestBlock = HealthMonitor::largestFreeBlock();
  out["uptimeS"] = uptimeSeconds();
  out["freeHeap"] = freeHeap;
  out["minFreeHeap"] = health.minFreeHeap();
  out["maxFreeBlock"] = largestBlock;
  out["loopStackFree"] = health.loopStackFree();
  // Not fragmentation: the heap is several separate RAM regions, so the largest block is at most the largest region
  // (~113 KB) and this share never reaches 0. Watch it for change over time, not for its absolute value.
  out["heapOutsideLargestBlock"] = freeHeap == 0 ? 0 : 100 - largestBlock * 100 / freeHeap;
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

void writeSourceView(JsonObject out, SourceId source) {
  // CI-V and serial CAT rigs: VFOs with one antenna (stored as rxAnt = txAnt); Flex: slices with RX and TX antenna.
  // TCI has no antenna command.
  const bool rig = source == SourceId::Civ || source == SourceId::Cat;
  const bool logger = source == SourceId::Logger;
  const bool tci = source == SourceId::Tci;
  out["channelWord"] = logger ? "Radio" : rig || tci ? "VFO" : "Slice";
  out["antennaMode"] = tci ? "none" : rig || logger ? "single" : "rxtx";
  out["tagConditions"] = logger;
}

namespace {

const char* runStateKey(RunState run) {
  switch (run) {
    case RunState::Run: return "run";
    case RunState::SearchPounce: return "sp";
    case RunState::Unknown:
    default: return "";
  }
}

}  // namespace

void writeLoggerStations(JsonArray out, const LoggerStations& stations, uint32_t nowMs) {
  for (size_t i = 0; i < kLoggerStations; ++i) {
    const LoggerStations::Slot& slot = stations.slot(i);
    JsonObject item = out.add<JsonObject>();
    item["slot"] = i + 1;
    item["id"] = slot.id.c_str();
    item["ip"] = slot.seen ? formatIpv4(slot.ip) : "";
    item["app"] = slot.app.c_str();
    if (slot.seen) {
      item["ageS"] = (nowMs - slot.lastMs) / 1000;
    } else {
      item["ageS"] = nullptr;
    }
    item["activeRadio"] = slot.activeRadio;
    JsonArray radios = item["radios"].to<JsonArray>();
    for (const LoggerStations::Radio& radio : slot.radios) {
      if (radio.seen) {
        radios.add((nowMs - radio.lastMs) / 1000);
      } else {
        radios.add(nullptr);
      }
    }
    item["refused"] = false;
  }
  for (size_t i = 0; i < stations.heardCount(); ++i) {
    const LoggerStations::Heard& heard = stations.heard(i);
    if (heard.slot >= 0) continue;
    JsonObject item = out.add<JsonObject>();
    item["slot"] = 0;
    item["id"] = heard.id.c_str();
    item["ip"] = formatIpv4(heard.ip);
    item["app"] = heard.app.c_str();
    item["ageS"] = (nowMs - heard.lastMs) / 1000;
    item["activeRadio"] = 0;
    item["radios"].to<JsonArray>();
    item["refused"] = heard.refused;
  }
}

void StateJsonBuilder::writeRadio(JsonObject radio, SourceId id, const IRadioSource& source) const {
  const RadioState& state = source.state();
  radio["key"] = sourceKey(id);
  radio["source"] = source.name();
  radio["tag"] = source.tag();
  writeSourceView(radio, id);
  radio["link"] = radioLinkName(state.link);
  radio["rxAntennas"] = state.rxAntennaList.c_str();
  radio["txAntennas"] = state.txAntennaList.c_str();
  radio["ptt"] = state.transmitting;
  radio["holding"] = rules_.holding(id);
  JsonArray slices = radio["slices"].to<JsonArray>();
  const ChannelBlock& channels = channelsOf(id);
  for (size_t i = 0; i < channels.count && i < kStateChannels; ++i) {
    const SliceState& slice = state.slices[i];
    if (!slice.open) continue;
    JsonObject item = slices.add<JsonObject>();
    item["index"] = i;
    // Flex reports its own slice letter; other sources use the channel name.
    item["name"] = sliceName(channels, i, slice.letter);
    item["tx"] = slice.tx;
    item["hasFrequency"] = slice.hasFrequency;
    item["frequencyHz"] = slice.frequencyHz;
    item["mode"] = slice.mode;
    item["rxAnt"] = slice.rxAntenna;
    item["txAnt"] = slice.txAntenna;
    item["run"] = runStateKey(slice.tags.run);
    item["role"] = slice.tags.role.c_str();
    const Band* band = slice.hasFrequency ? findBand(slice.frequencyHz) : nullptr;
    item["band"] = band != nullptr ? band->name : "";
    item["activeRule"] = rules_.activeRule(channels.first + i);
  }

  if (id == SourceId::Logger && loggerStations_ != nullptr) writeLoggerStations(radio["stations"].to<JsonArray>(), *loggerStations_, millis());
}

void StateJsonBuilder::write(JsonObject out) const {
  out["uptimeS"] = uptimeSeconds();
  // The page shows once that the device restarted by itself because its memory ran low.
  out["lowMemoryRestart"] = health_.lowMemoryRestart();
  // Settings or rules could not be written to flash: the page warns that they are lost at the next restart.
  out["saveFailed"] = saves_.saveFailed();

  JsonObject net = out["network"].to<JsonObject>();
  net["state"] = networkStateName(network_.state());
  net["ip"] = network_.ipAddress();

  JsonArray radios = out["radios"].to<JsonArray>();
  for (size_t i = 0; i < kSourceCount; ++i) {
    const SourceId id = static_cast<SourceId>(i);
    if (const IRadioSource* source = radios_.source(id)) writeRadio(radios.add<JsonObject>(), id, *source);
  }
  JsonObject hotSwitch = out["hotSwitch"].to<JsonObject>();
  hotSwitch["enabled"] = rules_.hotSwitchProtect();
  hotSwitch["holding"] = rules_.holding();
  // UDP beacon: the header indicator flashes when "sent" grows.
  JsonObject beacon = out["beacon"].to<JsonObject>();
  beacon["enabled"] = beacon_.beaconEnabled();
  beacon["sent"] = beacon_.beaconSent();
  JsonObject last = out["lastFire"].to<JsonObject>();
  writeFireResult(last, fireLog_.lastResult());
  last["busy"] = fireLog_.busy();
  // A rule switch that failed after its repeat: the page warns until a later switch goes through.
  const FireResult& fault = fireLog_.switchFault();
  JsonObject failed = out["switchFault"].to<JsonObject>();
  failed["active"] = fault.sequence != 0;
  if (fault.sequence != 0) writeFireResult(failed, fault);
  out["fireSeq"] = fireLog_.history().sequence();
}

void writeFireResult(JsonObject out, const FireResult& fire) {
  out["seq"] = fire.sequence;
  out["url"] = fire.url;
  out["manual"] = fire.origin.manual();
  out["off"] = fire.origin.off;
  out["rule"] = fire.origin.rule;
  out["slice"] = fire.origin.channel >= 0 ? channelName(static_cast<size_t>(fire.origin.channel)) : "";
  // Channel names repeat between sources (Flex slice A, CAT VFO A).
  out["source"] = fire.origin.channel >= 0 ? sourceKey(sourceOfChannel(static_cast<size_t>(fire.origin.channel))) : "";
  out["ok"] = fire.ok();
  out["code"] = fire.httpCode;
  out["error"] = fire.error;
  out["atUptimeS"] = fire.atUptimeS;
  out["ms"] = fire.durationMs;
  out["tries"] = fire.attempts;
}

void writeFireHistory(JsonObject out, const FireHistory& history, const RuleEngine& engine) {
  out["uptimeS"] = uptimeSeconds();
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

}  // namespace bumblebxx
