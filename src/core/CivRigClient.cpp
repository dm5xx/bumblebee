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
  poll_.reset(nowMs, config_.pollIntervalMs, [this](size_t query) { return wanted(static_cast<Query>(query)); },
              Transmit);
  heard_ = false;
  selected_ = other_ = Receiver();
  selectionKnown_ = subSelected_ = false;
  jump_[0] = jump_[1] = Jump();
  selectionDue_ = false;
  antenna_ = -1;
  selectionGuard_.reset();
  antennaGuard_.reset();
}

bool CivRigClient::loop(uint32_t nowMs) {
  if (port_ == nullptr) return false;

  uint8_t buffer[64];
  for (size_t total = 0; total < kMaxBytesPerLoop;) {
    const size_t count = port_->read(buffer, sizeof(buffer));
    if (count == 0) break;
    total += count;
    lastByteMs_ = nowMs;
    for (size_t i = 0; i < count; ++i) {
      if (parser_.push(buffer[i])) handle(parser_.frame(), nowMs);
    }
  }

  if (heard_ && nowMs - lastHeardMs_ > kSilenceTimeoutMs) reset(nowMs);

  if (poll_.timedOut(nowMs, config_.pollIntervalMs, heard_)) {
    markUnsupported(static_cast<Query>(poll_.pendingQuery()));
  }
  if (transmitting_ && poll_.misses(Transmit) >= kMaxMisses && nowMs - lastTransmitMs_ >= kTransmitExpiryMs) {
    transmitting_ = false;
    dirty_ = true;
  }
  // Never talk into a running frame of the rig: on the one-wire bus both would be lost.
  const bool busy = parser_.receiving() && nowMs - lastByteMs_ < kCivTornFrameMs;
  const int query = busy ? -1 : poll_.next(nowMs, config_.pollIntervalMs);
  if (query >= 0) sendQuery(static_cast<Query>(query));

  // Rebuilding the state (strings) only after a change keeps idle passes cheap.
  if (!dirty_) return false;
  return refresh();
}

void CivRigClient::sendQuery(Query query) {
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
}

void CivRigClient::takeFrequency(Receiver& target, const uint8_t* data, size_t length, Query query) {
  uint32_t hz = 0;
  if (!civ::decodeFrequency(data, length, hz)) return;
  if (target.guard.accept(target.known, target.hz, hz)) {
    const uint32_t step = hz > target.hz ? hz - target.hz : target.hz - hz;
    if (target.known && step >= kRecheckStepHz) poll_.recheck(query);
    target.known = true;
    target.hz = hz;
  } else {
    poll_.recheck(query);
  }
}

// When the operator selects the other receiver, 03 and 25 01 tell the swapped frequencies at once, but the selection
// is only read once per round: taken as they come, Main showed the Sub frequency for up to a round and fired Main's
// rules. So a jump of either receiver waits until the selection was read after it. If the operator switched, the
// receivers are swapped first and the frequency is no jump any more; if not, it is a band change and is taken (read
// twice, as every jump).
bool CivRigClient::heldForSelection(size_t receiver, const Receiver& target, const uint8_t* data, size_t length) {
  uint32_t hz = 0;
  if (!config_.mainSub || !poll_.supported(Selection) || !target.known || !civ::decodeFrequency(data, length, hz)) {
    return false;
  }
  const auto near = [](uint32_t a, uint32_t b) { return (a > b ? a - b : b - a) <= kFrequencyStepHz; };
  Jump& jump = jump_[receiver];
  if (near(hz, target.hz)) {
    jump.seen = false;
    return false;
  }
  // The selection was read after this very jump: take it.
  if (!selectionDue_ && jump.seen && near(hz, jump.hz)) return false;
  jump.seen = true;
  jump.hz = hz;
  selectionDue_ = true;
  poll_.recheck(Selection);
  return true;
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
      poll_.settle();
      return;
    case civ::kNg:
      // One NG proves nothing (a collision on the bus looks the same): only kMaxMisses in a row give a query up.
      if (poll_.refused()) markUnsupported(static_cast<Query>(poll_.pendingQuery()));
      return;
    case civ::kSendFrequency:
    case civ::kReadFrequency:
      if (!heldForSelection(0, selected_, b + 1, n - 1)) takeFrequency(selected_, b + 1, n - 1, Frequency);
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
      if (selectionGuard_.accept(true, subSelected_, b[2] != 0x00)) {
        if (selectionKnown_ && subSelected_ != (b[2] != 0x00)) {
          std::swap(selected_, other_);  // the operator switched
          jump_[0] = jump_[1] = Jump();   // what was held were the swapped receivers
        }
        subSelected_ = b[2] != 0x00;
        selectionKnown_ = true;
        if (selectionDue_) {
          selectionDue_ = false;
          poll_.recheck(Frequency);
        }
      } else {
        poll_.recheck(Selection);
      }
      answered = true;
      answer = Selection;
      break;
    case civ::kVfoFrequency:
      // Only 01 (the other receiver) is ever asked for: another number is a damaged byte.
      if (n < 2 || b[1] != 0x01) return;
      if (!heldForSelection(1, other_, b + 2, n - 2)) takeFrequency(other_, b + 2, n - 2, OtherFrequency);
      answered = true;
      answer = OtherFrequency;
      break;
    case civ::kVfoMode:
      if (n < 3 || b[1] != 0x01) return;
      other_.mode = civ::modeName(b[2]);
      answered = true;
      answer = OtherMode;
      break;
    case civ::kAntenna:
      // Read reply: 12 <00..03 = ANT1..ANT4> [RX ANT] (Hamlib icom_get_ant, IC-7800 command table).
      if (n >= 2 && b[1] < config_.antennas) {
        if (antennaGuard_.accept(antenna_ >= 0, antenna_, b[1])) antenna_ = static_cast<int8_t>(b[1]);
        else poll_.recheck(Antenna);
      }
      answered = true;
      answer = Antenna;
      break;
    case civ::kTransceiverStatus:
      // Only the two documented values: anything else is a damaged byte.
      if (n >= 3 && b[1] == 0x00 && b[2] <= 0x01) {
        transmitting_ = b[2] == 0x01;
        lastTransmitMs_ = nowMs;
      }
      answered = true;
      answer = Transmit;
      break;
    default:
      return;
  }
  if (answered && poll_.pending() && poll_.pendingQuery() == answer) poll_.answered();
}

void CivRigClient::markUnsupported(Query query) {
  // Without frequency and mode there is no rig; keep asking for them.
  if (query == Frequency || query == Mode) return;
  poll_.drop(query);
  dirty_ = true;
  if (query == OtherFrequency) {
    poll_.drop(OtherMode);
    other_ = Receiver();
  }
  if (query == Selection) {
    selectionKnown_ = subSelected_ = false;
    selectionDue_ = false;
  }
  if (query == Antenna) antenna_ = -1;
  if (query == Transmit) transmitting_ = false;
}

bool CivRigClient::refresh() {
  dirty_ = false;
  RadioState next;
  next.link = link_;
  const bool connected = link_ == RadioLink::Connected;
  const bool hasAntenna = connected && poll_.supported(Antenna) && antenna_ >= 0;
  const char* antenna = hasAntenna ? kAntennaNames[antenna_] : "";
  if (hasAntenna) next.rxAntennaList = next.txAntennaList = kAntennaLists[config_.antennas];
  next.transmitting = connected && transmitting_;

  // Main/Sub are the physical receivers: swapped when the rig reports the sub receiver as selected.
  const bool hasOther = config_.mainSub && poll_.supported(OtherFrequency) && other_.known;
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
