#include "net/UdpBeacon.h"

#include <Arduino.h>
#include <ArduinoJson.h>

#include "core/BandPlan.h"
#include "util/Log.h"

namespace bumblebxx {

BeaconFields UdpBeacon::fields() const {
  BeaconFields f;
  f.band = settings_.beacon.band;
  f.antennas = settings_.beacon.antennas;
  f.tx = settings_.beacon.tx;
  f.pttIsChange = settings_.beacon.pttIsChange;
  return f;
}

std::string UdpBeacon::sourceTag(SourceId id) const {
  uint8_t octet = 0;
  if (id == SourceId::Flex) {
    // The connected radio; before that the address from the settings.
    const FlexRadioSource* flex = sources_.flex();
    octet = flex != nullptr ? flex->remoteLastOctet() : 0;
    if (octet == 0) octet = lastIpv4Octet(settings_.flex.host.c_str());
  } else if (id == SourceId::Tci) {
    octet = sources_.tci() != nullptr ? sources_.tci()->remoteLastOctet() : 0;
    if (octet == 0) octet = lastIpv4Octet(settings_.tci.host.c_str());
  } else {
    octet = lastIpv4Octet(network_.ipAddress().c_str());
  }
  return beaconSourceTag(id, octet);
}

void UdpBeacon::loop() {
  const BeaconSettings& config = settings_.beacon;
  if (!config.enabled) {
    checked_ = false;
    for (BeaconScheduler& scheduler : schedulers_) scheduler.due(false, 0, 0, 0, 0);
    closeConnection();
    return;
  }
  const uint32_t now = millis();
  // Tag and fingerprint cost a few allocations: ten checks a second follow every change closely enough.
  if (checked_ && now - lastCheckMs_ < kCheckIntervalMs) return;
  checked_ = true;
  lastCheckMs_ = now;
  for (size_t i = 0; i < kSourceCount; ++i) {
    const SourceId id = static_cast<SourceId>(i);
    if (const IRadioSource* source = radios_.source(id)) check(id, *source, now);
  }
}

void UdpBeacon::check(SourceId id, const IRadioSource& source, uint32_t now) {
  const BeaconSettings& config = settings_.beacon;
  BeaconScheduler& scheduler = schedulers_[static_cast<size_t>(id)];
  const std::string tag = sourceTag(id);
  const RadioState& state = source.state();
  const uint32_t fingerprint = beaconFingerprint(state, channelsOf(id).count, fields(), tag);
  if (!scheduler.due(true, fingerprint, now, config.cooldownS * 1000UL, config.heartbeatS * 1000UL)) return;
  RetryGate& retry = sendRetry_[static_cast<size_t>(id)];
  if (retry.waiting(now, kSendRetryMs)) return;
  if (!network_.isConnected() || !ensureConnection(now)) return;  // retried on the next pass
  if (send(id, state, tag)) {
    scheduler.sent(fingerprint, now);
  } else {
    retry.fail(now);
  }
}

bool UdpBeacon::ensureConnection(uint32_t nowMs) {
  const std::string target =
      std::string("udp://") + settings_.beacon.address.c_str() + ":" + std::to_string(settings_.beacon.port);
  if (connection_ != nullptr && target == target_) return true;
  closeConnection();
  if (openRetry_.waiting(nowMs, kRetryMs)) return false;
  connection_ = mg_connect(&manager_, target.c_str(), &UdpBeacon::onEvent, this);
  if (connection_ == nullptr) {
    openRetry_.fail(nowMs);
    BB_LOG("Beacon: cannot open %s", target.c_str());
    return false;
  }
  target_ = target;
  return true;
}

void UdpBeacon::closeConnection() {
  if (connection_ == nullptr) return;
  connection_->fn_data = nullptr;  // no more events to this object
  connection_->is_closing = 1;     // Mongoose closes it on the next poll
  connection_ = nullptr;
  target_.clear();
}

void UdpBeacon::onEvent(mg_connection* connection, int event, void*) {
  UdpBeacon* self = static_cast<UdpBeacon*>(connection->fn_data);
  if (self == nullptr || connection != self->connection_) return;
  if (event == MG_EV_READ) {
    connection->recv.len = 0;  // answers to the beacon are of no interest and must not pile up
  } else if (event == MG_EV_ERROR || event == MG_EV_CLOSE) {
    if (event == MG_EV_ERROR) self->openRetry_.fail(millis());  // a plain close (empty datagram) reopens at once
    self->connection_ = nullptr;
    self->target_.clear();
  }
}

bool UdpBeacon::send(SourceId id, const RadioState& state, const std::string& tag) {
  const BeaconSettings& config = settings_.beacon;
  const ChannelBlock& channels = channelsOf(id);
  JsonDocument doc;
  doc["src"] = tag;
  doc["hostname"] = settings_.hostname;
  if (config.tx) doc["ptt"] = state.transmitting;
  JsonArray slices = doc["slices"].to<JsonArray>();
  for (size_t i = 0; state.connected() && i < channels.count && i < kStateChannels; ++i) {
    const SliceState& slice = state.slices[i];
    if (!slice.open) continue;
    JsonObject item = slices.add<JsonObject>();
    item["name"] = sliceName(channels, i, slice.letter);
    item["frequencyHz"] = slice.frequencyHz;
    item["mode"] = slice.mode;
    if (config.band) {
      const Band* band = slice.hasFrequency ? findBand(slice.frequencyHz) : nullptr;
      item["band"] = band != nullptr ? band->name : "";
    }
    if (config.antennas) {
      item["rxAnt"] = slice.rxAntenna;
      item["txAnt"] = slice.txAntenna;
    }
    if (config.tx) item["tx"] = slice.tx;
  }
  char packet[kMaxPacket];
  const size_t length = serializeJson(doc, packet, sizeof(packet));
  if (length == 0 || length >= sizeof(packet)) {
    BB_LOG("Beacon: packet too large (%u bytes)", static_cast<unsigned>(measureJson(doc)));
    return false;
  }
  if (!mg_send(connection_, packet, length)) return false;
  ++sent_;
  return true;
}

}  // namespace bumblebxx
