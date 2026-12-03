#include "core/CivRigClient.h"

#include <utility>

namespace bumblebxx {

namespace {

constexpr const char* kAntennaNames[] = {"ANT1", "ANT2"};
constexpr size_t kMaxBytesPerLoop = 256;
static_assert(kSliceCount >= 2, "CI-V uses slice 0 (main) and 1 (sub)");

}  // namespace

void CivRigClient::configure(const CivLinkConfig& config, uint32_t nowMs) {
  if (config == config_) return;
  config_ = config;
  reset(nowMs);
  refresh();
}

void CivRigClient::setPort(ICivPort* port, uint32_t nowMs) {
  port_ = port;
  reset(nowMs);
  refresh();
}

void CivRigClient::reset(uint32_t nowMs) {
  link_ = port_ != nullptr ? RadioLink::Connecting : RadioLink::Disconnected;
  transmitting_ = false;
  dirty_ = true;
  parser_ = civ::FrameParser{};
  for (size_t i = 0; i < kQueryCount; ++i) {
    supported_[i] = true;
    misses_[i] = 0;
  }
  pending_ = false;
  nextQuery_ = MainFrequency;
  lastPollMs_ = nowMs - config_.pollIntervalMs;
  heard_ = false;
  mainKnown_ = subKnown_ = false;
  mainHz_ = subHz_ = 0;
  mainMode_ = subMode_ = nullptr;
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
      {civ::kReadFrequency, 0},   {civ::kReadMode, 0},  {civ::kVfoFrequency, 0x01},
      {civ::kVfoMode, 0x01},      {civ::kAntenna, 0},   {civ::kTransceiverStatus, 0x00},
  };
  static constexpr uint8_t kLengths[kQueryCount] = {1, 1, 2, 2, 1, 2};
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
  Query answer = MainFrequency;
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
      if (civ::decodeFrequency(b + 1, n - 1, mainHz_)) mainKnown_ = true;
      answered = b[0] == civ::kReadFrequency;
      answer = MainFrequency;
      break;
    case civ::kSendMode:
    case civ::kReadMode:
      if (n >= 2) mainMode_ = civ::modeName(b[1]);
      answered = b[0] == civ::kReadMode;
      answer = MainMode;
      break;
    case civ::kVfoFrequency:
      if (n >= 2 + civ::kFrequencyBytes) {
        uint32_t hz = 0;
        if (civ::decodeFrequency(b + 2, n - 2, hz)) {
          if (b[1] == 0x01) {
            subHz_ = hz;
            subKnown_ = true;
          } else {
            mainHz_ = hz;
            mainKnown_ = true;
          }
        }
      }
      answered = true;
      answer = SubFrequency;
      break;
    case civ::kVfoMode:
      if (n >= 3 && b[1] == 0x01) subMode_ = civ::modeName(b[2]);
      answered = true;
      answer = SubMode;
      break;
    case civ::kAntenna:
      // Assumed read reply: 12 <00 = ANT1 | 01 = ANT2> [RX ANT]; verify with the real rig.
      if (n >= 2 && b[1] <= 1) antenna_ = static_cast<int8_t>(b[1]);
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
  if (query == MainFrequency || query == MainMode) return;
  supported_[query] = false;
  dirty_ = true;
  if (query == SubFrequency) {
    supported_[SubMode] = false;
    subKnown_ = false;
  }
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
  if (hasAntenna) next.rxAntennaList = next.txAntennaList = "ANT1,ANT2";
  next.transmitting = connected && transmitting_;

  const struct {
    bool known;
    uint32_t hz;
    const char* mode;
    bool tx;
  } receivers[2] = {{mainKnown_, mainHz_, mainMode_, true}, {subKnown_ && supported_[SubFrequency], subHz_, subMode_, false}};

  for (size_t i = 0; i < 2; ++i) {
    SliceState& slice = next.slices[i];
    if (!connected || !receivers[i].known) continue;
    slice.open = true;
    slice.tx = receivers[i].tx;
    slice.letter = sliceLetter(i);
    slice.hasFrequency = true;
    slice.frequencyHz = receivers[i].hz;
    slice.mode = receivers[i].mode != nullptr ? receivers[i].mode : "";
    slice.rxAntenna = slice.txAntenna = antenna;
  }
  if (next == state_) return false;
  state_ = std::move(next);
  return true;
}

}  // namespace bumblebxx
