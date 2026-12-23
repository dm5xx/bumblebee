#include "core/CatRigClient.h"

namespace bumblebxx {

namespace {

constexpr const char* kAntennaNames[] = {"ANT1", "ANT2", "ANT3", "ANT4"};
constexpr const char* kAntennaLists[] = {"", "ANT1", "ANT1,ANT2", "ANT1,ANT2,ANT3", "ANT1,ANT2,ANT3,ANT4"};
constexpr uint8_t kMaxAntennas = 4;
constexpr size_t kMaxBytesPerLoop = 256;
static_assert(kSliceCount >= 2, "CAT uses slice 0 (VFO A / Main) and 1 (VFO B / Sub)");

bool startsWith(std::string_view text, std::string_view prefix) { return text.substr(0, prefix.size()) == prefix; }

// Error answers: "?" (all families), "E" (communication error) and "O" (overflow) on Kenwood rigs.
bool isError(std::string_view text) { return text == "?" || text == "E" || text == "O"; }

}  // namespace

void CatRigClient::configure(const CatLinkConfig& config, uint32_t nowMs) {
  if (config == config_ && model_ == &catModel(config.model)) return;
  config_ = config;
  model_ = &catModel(config_.model);
  reset(nowMs);
  refresh();
}

void CatRigClient::setPort(ICatPort* port, uint32_t nowMs) {
  port_ = port;
  reset(nowMs);
  refresh();
}

bool CatRigClient::wanted(Query query) const {
  const CatModel& m = *model_;
  switch (query) {
    case FreqA:
    case FreqB:
      return true;
    case Info:
      return m.dialect == CatDialect::KenwoodIf;
    case ModeMain:
      return m.dialect != CatDialect::KenwoodIf;
    case ModeSub:
      return m.dialect == CatDialect::Ts990 || (m.dialect == CatDialect::Yaesu && m.subMode);
    case TxState:
      return m.dialect == CatDialect::Yaesu && m.readsTransmit;
    case TxBand:
      return m.dialect == CatDialect::Ts990 || (m.dialect == CatDialect::Yaesu && m.txBandQuery);
    case OpBand:
      return m.dialect == CatDialect::Ts990;
    case Antenna:
      return m.antennaQuery != CatAntennaQuery::None && m.antennas > 0;
    default:
      return false;
  }
}

const char* CatRigClient::queryText(Query query) const {
  const CatDialect d = model_->dialect;
  switch (query) {
    case FreqA: return "FA;";
    case FreqB: return "FB;";
    case Info: return "IF;";
    case ModeMain: return d == CatDialect::Ts990 ? "OM0;" : "MD0;";
    case ModeSub: return d == CatDialect::Ts990 ? "OM1;" : "MD1;";
    case TxState: return "TX;";
    case TxBand: return d == CatDialect::Ts990 ? "TB;" : "FT;";
    case OpBand: return "CB;";
    case Antenna:
      return model_->antennaQuery == CatAntennaQuery::Ts990 || model_->antennaQuery == CatAntennaQuery::Yaesu ? "AN0;"
                                                                                                              : "AN;";
    default: return "";
  }
}

uint32_t CatRigClient::pollInterval() const {
  return config_.autoInfo && config_.pollIntervalMs < kAutoInfoPollMs ? kAutoInfoPollMs : config_.pollIntervalMs;
}

int CatRigClient::transmitQuery() const {
  return wanted(Info) ? Info : wanted(TxState) ? TxState : PollCycle<kQueryCount>::kNoPriority;
}

void CatRigClient::reset(uint32_t nowMs) {
  link_ = port_ != nullptr ? RadioLink::Connecting : RadioLink::Disconnected;
  transmitting_ = false;
  dirty_ = true;
  parser_ = cat::MessageParser{};
  poll_.reset(nowMs, pollInterval(), [this](size_t query) { return wanted(static_cast<Query>(query)); },
              transmitQuery());
  heard_ = false;
  vfo_[0] = vfo_[1] = Vfo();
  rxVfo_ = txVfo_ = 0;
  split_ = memory_ = false;
  antenna_ = -1;
  antennaGuard_.reset();
}

// Without frequency and transmit state there is no rig (as CivRigClient::markUnsupported): a rig that refuses them
// for a moment, as right after power-on, would leave PTT and split unknown until the retry 30 s later.
void CatRigClient::giveUp(size_t query) {
  if (query == FreqA || static_cast<int>(query) == transmitQuery()) return;
  poll_.drop(query);
}

void CatRigClient::send(std::string_view text) {
  if (port_ != nullptr && !text.empty()) {
    port_->write(reinterpret_cast<const uint8_t*>(text.data()), text.size());
  }
}

bool CatRigClient::loop(uint32_t nowMs) {
  if (port_ == nullptr) return false;

  uint8_t buffer[64];
  for (size_t total = 0; total < kMaxBytesPerLoop;) {
    const size_t count = port_->read(buffer, sizeof(buffer));
    if (count == 0) break;
    total += count;
    for (size_t i = 0; i < count; ++i) {
      if (parser_.push(buffer[i])) handle(parser_.text(), nowMs);
    }
  }

  if (heard_ && nowMs - lastHeardMs_ > kSilenceTimeoutMs) reset(nowMs);

  const uint32_t interval = pollInterval();
  if (poll_.timedOut(nowMs, interval, heard_)) giveUp(poll_.pendingQuery());
  if (transmitting_ && nowMs - lastTransmitMs_ >= kTransmitExpiryMs) {
    const int asked = transmitQuery();
    if (asked >= 0 && poll_.misses(static_cast<size_t>(asked)) >= kMaxMisses) {
      transmitting_ = false;
      dirty_ = true;
    }
  }
  const int query = poll_.next(nowMs, interval);
  if (query >= 0) send(queryText(static_cast<Query>(query)));
  return dirty_ && refresh();
}

void CatRigClient::handle(std::string_view message, uint32_t nowMs) {
  ++messagesReceived_;
  lastHeardMs_ = nowMs;
  if (!heard_) {
    heard_ = true;
    link_ = RadioLink::Connected;
    dirty_ = true;
    if (config_.autoInfo) send(model_->dialect == CatDialect::Ts990 ? "AI2;" : "AI1;");
  }
  // The answer starts with the query without its ';' ("FA;" -> "FA...", "AN0;" -> "AN0...").
  const std::string_view query = queryText(static_cast<Query>(poll_.pendingQuery()));
  const bool answersPending = poll_.pending() && startsWith(message, query.substr(0, query.size() - 1));
  if (isError(message)) {
    // One refusal proves nothing: "?" also means "not now" and E/O are transmission errors. Only a query refused
    // kMaxMisses times in a row is given up.
    if (poll_.refused()) giveUp(poll_.pendingQuery());
    return;
  }
  if (answersPending) poll_.answered();
  if (decode(message)) dirty_ = true;
}

bool CatRigClient::decode(std::string_view m) {
  const CatModel& model = *model_;
  const uint8_t digits = cat::frequencyDigits(model.family);
  // exact: the text is the frequency alone (FA/FB). Another length is another rig family or two messages run
  // together after a lost ';', never a frequency.
  auto setFrequency = [&](uint8_t index, std::string_view text, bool exact = false) {
    uint32_t hz = 0;
    if (exact && text.size() != digits) return false;
    if (!cat::parseDigits(text, digits, hz)) return false;
    Vfo& vfo = vfo_[index];
    if (!vfo.guard.accept(vfo.known, vfo.hz, hz)) {
      poll_.recheck(index == 0 ? FreqA : FreqB);  // a jump has to be read twice
      return false;
    }
    const uint32_t step = hz > vfo.hz ? hz - vfo.hz : vfo.hz - hz;
    if (vfo.known && step >= kRecheckStepHz) poll_.recheck(index == 0 ? FreqA : FreqB);
    vfo.known = true;
    vfo.hz = hz;
    return true;
  };
  auto setMode = [&](uint8_t index, char code) {
    vfo_[index].mode = cat::modeName(model.modes, code);
    return true;
  };

  // In memory mode IF tells the frequency in use; FA is VFO A and would move the channel to another band.
  if (startsWith(m, "FA")) return !memory_ && setFrequency(0, m.substr(2), true);
  if (startsWith(m, "FB")) return setFrequency(1, m.substr(2), true);

  switch (model.dialect) {
    case CatDialect::KenwoodIf:
      if (startsWith(m, "IF") && m.size() >= 33) {
        // [28] TX, [29] mode, [30] RX VFO (0 = A, 1 = B, 2 = memory), [32] split (TS-590SG reference p. 13).
        transmitting_ = m[28] == '1';
        lastTransmitMs_ = lastHeardMs_;
        rxVfo_ = m[30] == '1' ? 1 : 0;
        memory_ = m[30] == '2';
        split_ = m[32] == '1';
        txVfo_ = split_ ? static_cast<uint8_t>(1 - rxVfo_) : rxVfo_;
        setMode(rxVfo_, m[29]);
        vfo_[1 - rxVfo_].mode = nullptr;  // IF only tells the mode of the RX VFO
        // While transmitting in split, the IF frequency may be the TX VFO's: take it only on receive.
        if (!transmitting_) setFrequency(rxVfo_, m.substr(2));
        return true;
      }
      if (startsWith(m, "MD") && m.size() >= 3) return setMode(rxVfo_, m[2]);
      break;
    case CatDialect::Ts990:
      if (startsWith(m, "OM") && m.size() >= 4) return setMode(m[2] == '1' ? 1 : 0, m[3]);
      if (startsWith(m, "CB") && m.size() >= 3) {
        rxVfo_ = m[2] == '1' ? 1 : 0;
        return true;
      }
      if (startsWith(m, "TB") && m.size() >= 3) {
        txVfo_ = m[2] == '1' ? 1 : 0;
        return true;
      }
      break;
    case CatDialect::Yaesu:
      if (startsWith(m, "MD") && m.size() >= 4) return setMode(m[2] == '1' ? 1 : 0, m[3]);
      if (startsWith(m, "TX") && m.size() >= 3) {
        transmitting_ = m[2] != '0';  // 1: CAT TX on, 2: radio TX on
        lastTransmitMs_ = lastHeardMs_;
        return true;
      }
      if (startsWith(m, "FT") && m.size() >= 3) {
        txVfo_ = m[2] == '1' ? 1 : 0;
        return true;
      }
      // IF (auto information and read): VFO-A frequency [5..13], mode [21] (FTDX10 CAT reference).
      if (startsWith(m, "IF") && m.size() >= 22) {
        setFrequency(0, m.substr(5));
        setMode(0, m[21]);
        return true;
      }
      break;
  }

  if (startsWith(m, "AN")) {
    if (model.antennaQuery == CatAntennaQuery::None) return false;
    const int8_t antenna = cat::parseAntenna(model, m);
    if (!antennaGuard_.accept(antenna_ >= 0, antenna_, antenna)) {
      poll_.recheck(Antenna);
      return false;
    }
    antenna_ = antenna;
    return true;
  }
  return false;
}

bool CatRigClient::refresh() {
  dirty_ = false;
  RadioState next;
  next.link = link_;
  if (link_ == RadioLink::Connected) {
    const uint8_t antennas = model_->antennas > kMaxAntennas ? kMaxAntennas : model_->antennas;
    const bool antennaKnown = model_->antennaQuery != CatAntennaQuery::None && antenna_ >= 0;
    for (uint8_t i = 0; i < 2; ++i) {
      SliceState& slice = next.slices[i];
      slice.open = true;
      slice.letter = static_cast<char>('A' + i);
      slice.tx = i == txVfo_;
      slice.hasFrequency = vfo_[i].known;
      slice.frequencyHz = vfo_[i].hz;
      slice.mode = vfo_[i].mode != nullptr ? vfo_[i].mode : "";
      if (antennaKnown) slice.rxAntenna = slice.txAntenna = kAntennaNames[antenna_];
    }
    if (model_->antennaQuery != CatAntennaQuery::None) next.rxAntennaList = next.txAntennaList = kAntennaLists[antennas];
    next.transmitting = transmitting_;
  }
  if (next == state_) return false;
  state_ = next;
  return true;
}

}  // namespace bumblebxx
