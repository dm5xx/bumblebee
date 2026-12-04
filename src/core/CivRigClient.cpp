#include "core/CivRigClient.h"

#include <utility>

namespace bumblebxx {

namespace {

constexpr const char* kAntennaNames[] = {"ANT1", "ANT2", "ANT3", "ANT4"};
constexpr const char* kAntennaLists[] = {"", "ANT1", "ANT1,ANT2", "ANT1,ANT2,ANT3", "ANT1,ANT2,ANT3,ANT4"};
constexpr uint8_t kMaxAntennas = 4;
constexpr size_t kMaxBytesPerLoop = 256;
static_assert(kSliceCount >= 2, "CI-V uses slice 0 (main) and 1 (sub)");

}  // namespace

void CivRigClient::configure(const CivLinkConfig& config, uint32_t nowMs) {
  if (config == config_) return;
  config_ = config;
  if (config_.antennas > kMaxAntennas) config_.antennas = kMaxAntennas;
  reset(nowMs);
  refresh();
}

void CivRigClient::setPort(ICivPort* port, uint32_t nowMs) {
  port_ = port;
  reset(nowMs);
  refresh();
}

bool CivRigClient::wanted(Query query) const {
  switch (query) {
    case Selection:
    case OtherFrequency:
    case OtherMode:
      return config_.mainSub;
    case Antenna:
      return config_.antennas > 0;
    default:
      return true;
  }
}

void CivRigClient::reset(uint32_t nowMs) {
  link_ = port_ != nullptr ? RadioLink::Connecting : RadioLink::Disconnected;
  transmitting_ = false;
  dirty_ = true;
  parser_ = civ::FrameParser{};
  for (size_t i = 0; i < kQueryCount; ++i) {
    supported_[i] = wanted(static_cast<Query>(i));
    misses_[i] = 0;
  }
  pending_ = false;
  nextQuery_ = Frequency;
  lastPollMs_ = nowMs - config_.pollIntervalMs;
  heard_ = false;
  selected_ = other_ = Receiver();
  selectionKnown_ = subSelected_ = false;
  antenna_ = -1;
}

bool CivRigClient::loop(uint32_t nowMs) {
  if (port_ == nullptr) return false;

  uint8_t buffer[64];
  for (size_t total = 0; total < kMaxBytesPerLoop;) {
    const size_t count = port_->read(buffer, sizeof(buffer));
    if (count == 0) break;
    total += count;
    for (size_t i = 0; i < count; ++i) {
      if (parser_.push(buffer[i])) handle(parser_.frame(), nowMs);
    }
  }

  if (heard_ && nowMs - lastHeardMs_ > kSilenceTimeoutMs) reset(nowMs);

  if (pending_ && nowMs - lastPollMs_ >= config_.pollIntervalMs) {
    pending_ = false;
    // Count misses only while the rig answers at all; a silent rig is a lost link instead.
    if (heard_ && ++misses_[pendingQuery_] >= kMaxMisses) markUnsupported(pendingQuery_);
  }
  if (!pending_ && nowMs - lastPollMs_ >= config_.pollIntervalMs) {
    for (size_t i = 0; i < kQueryCount; ++i) {
      const Query query = static_cast<Query>((nextQuery_ + i) % kQueryCount);
      if (!supported_[query]) continue;
      nextQuery_ = static_cast<Query>((query + 1) % kQueryCount);
      sendQuery(query, nowMs);
      break;
    }
  }

  // Rebuilding the state (strings) only after a change keeps idle passes cheap.
  if (!dirty_) return false;
  return refresh();
}

void CivRigClient::sendQuery(Query query, uint32_t nowMs) {
  static constexpr uint8_t kBodies[kQueryCount][2] = {
      {civ::kReadFrequency, 0},          {civ::kReadMode, 0},     {civ::kSelectVfo, civ::kMainSubSelection},
      {civ::kVfoFrequency, 0x01},        {civ::kVfoMode, 0x01},   {civ::kAntenna, 0},
      {civ::kTransceiverStatus, 0x00},
  };
  static constexpr uint8_t kLengths[kQueryCount] = {1, 1, 2, 2, 2, 1, 2};
  uint8_t frame[civ::kMaxFrame];
  const size_t length =
      civ::buildFrame(config_.rigAddress, config_.controllerAddress, kBodies[query], kLengths[query], frame, sizeof(frame));
  if (length > 0) port_->write(frame, length);
  pending_ = true;
  pendingQuery_ = query;
  lastPollMs_ = nowMs;
}

void CivRigClient::handle(const civ::Frame& frame, uint32_t nowMs) {
  // Own frames come back as echo on the one-wire bus.
  if (frame.from != config_.rigAddress) return;
  if (frame.to != config_.controllerAddress && frame.to != civ::kBroadcast) return;

  ++framesReceived_;
  heard_ = true;
  lastHeardMs_ = nowMs;
  link_ = RadioLink::Connected;
  dirty_ = true;

  const uint8_t* b = frame.body;
  const size_t n = frame.length;
  bool answered = false;
  Query answer = Frequency;
  switch (b[0]) {
    case civ::kOk:
      pending_ = false;
      return;
    case civ::kNg:
      if (pending_) markUnsupported(pendingQuery_);
      pending_ = false;
      return;
    case civ::kSendFrequency:
    case civ::kReadFrequency:
      if (civ::decodeFrequency(b + 1, n - 1, selected_.hz)) selected_.known = true;
      answered = b[0] == civ::kReadFrequency;
      answer = Frequency;
      break;
    case civ::kSendMode:
    case civ::kReadMode:
      if (n >= 2) selected_.mode = civ::modeName(b[1]);
      answered = b[0] == civ::kReadMode;
      answer = Mode;
      break;
    case civ::kSelectVfo:
      // Read reply: 07 D2 <00 = main | else sub> (Hamlib icom_get_vfo).
      if (n < 3 || b[1] != civ::kMainSubSelection) return;
      if (selectionKnown_ && subSelected_ != (b[2] != 0x00)) std::swap(selected_, other_);  // the operator switched
      subSelected_ = b[2] != 0x00;
      selectionKnown_ = true;
      answered = true;
      answer = Selection;
      break;
    case civ::kVfoFrequency:
      if (n >= 2 + civ::kFrequencyBytes) {
        Receiver& target = b[1] == 0x01 ? other_ : selected_;
        if (civ::decodeFrequency(b + 2, n - 2, target.hz)) target.known = true;
      }
      answered = true;
      answer = OtherFrequency;
      break;
    case civ::kVfoMode:
      if (n >= 3) (b[1] == 0x01 ? other_ : selected_).mode = civ::modeName(b[2]);
      answered = true;
      answer = OtherMode;
      break;
    case civ::kAntenna:
      // Read reply: 12 <00..03 = ANT1..ANT4> [RX ANT] (Hamlib icom_get_ant, IC-7800 command table).
      if (n >= 2 && b[1] < config_.antennas) antenna_ = static_cast<int8_t>(b[1]);
      answered = true;
      answer = Antenna;
      break;
    case civ::kTransceiverStatus:
      if (n >= 3 && b[1] == 0x00) transmitting_ = b[2] == 0x01;
      answered = true;
      answer = Transmit;
      break;
    default:
      return;
  }
  if (answered && pending_ && pendingQuery_ == answer) {
    pending_ = false;
    misses_[answer] = 0;
  }
}

void CivRigClient::markUnsupported(Query query) {
  // Without frequency and mode there is no rig; keep asking for them.
  if (query == Frequency || query == Mode) return;
  supported_[query] = false;
  dirty_ = true;
  if (query == OtherFrequency) {
    supported_[OtherMode] = false;
    other_ = Receiver();
  }
  if (query == Selection) selectionKnown_ = subSelected_ = false;
  if (query == Antenna) antenna_ = -1;
  if (query == Transmit) transmitting_ = false;
}

bool CivRigClient::refresh() {
  dirty_ = false;
  RadioState next;
  next.link = link_;
  const bool connected = link_ == RadioLink::Connected;
  const bool hasAntenna = connected && supported_[Antenna] && antenna_ >= 0;
  const char* antenna = hasAntenna ? kAntennaNames[antenna_] : "";
  if (hasAntenna) next.rxAntennaList = next.txAntennaList = kAntennaLists[config_.antennas];
  next.transmitting = connected && transmitting_;

  // Main/Sub are the physical receivers: swapped when the rig reports the sub receiver as selected.
  const bool hasOther = config_.mainSub && supported_[OtherFrequency] && other_.known;
  const bool swapped = config_.mainSub && selectionKnown_ && subSelected_;
  const Receiver none;
  const Receiver& main = swapped ? (hasOther ? other_ : none) : selected_;
  const Receiver& sub = !config_.mainSub ? none : swapped ? selected_ : (hasOther ? other_ : none);
  const Receiver* receivers[2] = {&main, &sub};

  for (size_t i = 0; i < 2; ++i) {
    SliceState& slice = next.slices[i];
    if (!connected || !receivers[i]->known) continue;
    slice.open = true;
    slice.tx = i == 0;
    slice.letter = sliceLetter(i);
    slice.hasFrequency = true;
    slice.frequencyHz = receivers[i]->hz;
    slice.mode = receivers[i]->mode != nullptr ? receivers[i]->mode : "";
    slice.rxAntenna = slice.txAntenna = antenna;
  }
  if (next == state_) return false;
  state_ = std::move(next);
  return true;
}

}  // namespace bumblebxx
