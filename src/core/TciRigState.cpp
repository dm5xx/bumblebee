#include "core/TciRigState.h"

#include <algorithm>

namespace bumblebxx {

namespace {

// Modes are shown and mapped in upper case; servers send either.
template <size_t N>
void assignUpper(FixedString<N>& out, std::string_view text) {
  char upper[N] = {};
  const size_t length = std::min(text.size(), N);
  for (size_t i = 0; i < length; ++i) {
    const char c = text[i];
    upper[i] = c >= 'a' && c <= 'z' ? static_cast<char>(c - 'a' + 'A') : c;
  }
  out.assign(std::string_view(upper, length));
}

}  // namespace

bool TciRigState::apply(const tci::Command& command, uint32_t nowMs) {
  size_t receiver = 0, vfo = 0;
  bool on = false;

  if (command.is("ready")) {
    ready_ = true;
    readySinceMs_ = nowMs;
    return true;
  }
  if (command.is("device")) {
    if (command.argCount > 0) device_.assign(command.args[0]);
    return true;
  }
  if (command.is("protocol")) {
    std::string text;
    if (command.argCount > 0) text.append(command.args[0]);
    if (command.argCount > 1) text.append(" ").append(command.args[1]);
    protocol_.assign(text);
    return true;
  }
  if (command.is("trx_count")) {
    size_t count = 0;
    if (!command.index(0, 100, count)) return false;
    receivers_ = std::max<size_t>(1, std::min(count, kTciReceivers));
    return true;
  }
  if (command.is("tx_frequency")) {
    if (!command.frequencyTooHigh(0)) return command.frequency(0, txHz_);
    txHz_ = 0;
    return true;
  }

  // Everything below is about one receiver.
  if (!command.index(0, kTciReceivers, receiver)) return false;
  Receiver& rx = rx_[receiver];

  if (command.is("vfo")) {
    uint32_t hz = 0;
    if (!command.index(1, kTciVfos, vfo)) return false;
    if (command.frequencyTooHigh(2)) {
      rx.vfo[vfo] = Vfo();  // the old frequency is wrong now: better none, the bridges then stay silent
      return true;
    }
    if (!command.frequency(2, hz)) return false;
    rx.vfo[vfo] = Vfo{true, hz};
    return true;
  }
  if (command.is("modulation")) {
    if (command.argCount < 2) return false;
    assignUpper(rx.mode, command.args[1]);
    return true;
  }
  if (command.is("trx")) {
    if (!command.flag(1, on)) return false;
    rx.transmitting = on;
    rx.transmitKnown = true;
    if (on) txReceiver_ = receiver;
    return true;
  }
  if (command.is("tune")) {
    if (!command.flag(1, on)) return false;
    rx.tuning = on;
    if (on) txReceiver_ = receiver;
    return true;
  }
  if (command.is("split_enable")) {
    if (!command.flag(1, on)) return false;
    rx.split = on;
    rx.splitKnown = true;
    return true;
  }
  if (command.is("rx_channel_enable")) {
    if (!command.index(1, kTciVfos, vfo) || !command.flag(2, on)) return false;
    if (vfo != 1) return false;
    rx.channelB = on;
    rx.channelBKnown = true;
    return true;
  }
  if (command.is("rx_enable")) {
    if (!command.flag(1, on)) return false;
    setEnabled(receiver, on, nowMs);
    return true;
  }
  return false;
}

void TciRigState::setEnabled(size_t receiver, bool enabled, uint32_t nowMs) {
  Receiver& rx = rx_[receiver];
  rx.enableKnown = true;
  if (enabled) {
    rx.open = true;
    rx.closing = false;
  } else if (rx.open && !rx.closing) {
    rx.closing = true;
    rx.closingSinceMs = nowMs;
  }
}

bool TciRigState::tick(uint32_t nowMs) {
  bool changed = false;
  const bool sending = transmitting();
  for (Receiver& rx : rx_) {
    if (rx.closing) {
      if (sending) {
        rx.closingSinceMs = nowMs;  // the time counts from the end of the transmission
      } else if (nowMs - rx.closingSinceMs >= kCloseDelayMs) {
        rx.closing = false;
        rx.open = false;
        changed = true;
      }
    } else if (ready_ && !rx.enableKnown && !rx.open && nowMs - readySinceMs_ >= kCloseDelayMs) {
      rx.open = true;
      changed = true;
    }
  }
  return changed;
}

std::string TciRigState::readRequests() const {
  std::string out;
  const auto ask = [&out](const char* name, size_t receiver, const char* rest) {
    out.append(name).append(":").append(1, static_cast<char>('0' + receiver)).append(rest).append(";");
  };
  for (size_t i = 0; i < receivers_; ++i) {
    const Receiver& rx = rx_[i];
    if (!rx.vfo[0].known) ask("vfo", i, ",0");
    if (!rx.vfo[1].known) ask("vfo", i, ",1");
    if (rx.mode.empty()) ask("modulation", i, "");
    if (!rx.splitKnown) ask("split_enable", i, "");
    if (!rx.channelBKnown) ask("rx_channel_enable", i, ",1");
    if (!rx.enableKnown) ask("rx_enable", i, "");
    if (!rx.transmitKnown) ask("trx", i, "");
  }
  return out;
}

bool TciRigState::transmitting() const {
  for (const Receiver& rx : rx_) {
    if (rx.transmitting || rx.tuning) return true;
  }
  return false;
}

bool TciRigState::vfoOpen(size_t receiver, size_t vfo) const {
  if (receiver >= receivers_) return false;
  const Receiver& rx = rx_[receiver];
  if (receiver != 0 && !rx.open) return false;
  return vfo == 0 || rx.channelB || rx.split;
}

void TciRigState::txVfo(size_t& receiver, size_t& vfo) const {
  // Keyed last, unless it was closed since: then receiver 1, which never closes.
  const bool sending = transmitting();
  receiver = txReceiver_ < receivers_ && (sending || vfoOpen(txReceiver_, 0)) ? txReceiver_ : 0;
  vfo = rx_[receiver].split ? 1 : 0;
  if (txHz_ == 0 || rx_[receiver].vfo[vfo].hz == txHz_) return;
  // The server names the transmit frequency: the open VFO on exactly that frequency is the transmitting one. While
  // transmitting the keyed receiver is certain, so only its VFOs are compared.
  for (size_t r = 0; r < receivers_; ++r) {
    if (sending && r != receiver) continue;
    for (size_t v = 0; v < kTciVfos; ++v) {
      if (!vfoOpen(r, v) || !rx_[r].vfo[v].known || rx_[r].vfo[v].hz != txHz_) continue;
      receiver = r;
      vfo = v;
      return;
    }
  }
}

void TciRigState::write(RadioState& out) const {
  out.transmitting = transmitting();
  size_t txReceiver = 0, txChannel = 0;
  txVfo(txReceiver, txChannel);
  for (size_t r = 0; r < kTciReceivers; ++r) {
    for (size_t v = 0; v < kTciVfos; ++v) {
      SliceState& slice = out.slices[r * kTciVfos + v];
      slice = SliceState();
      if (!vfoOpen(r, v)) continue;
      const Vfo& vfo = rx_[r].vfo[v];
      slice.open = true;
      slice.tx = r == txReceiver && v == txChannel;
      slice.hasFrequency = vfo.known;
      slice.frequencyHz = vfo.hz;
      slice.mode = rx_[r].mode.c_str();
    }
  }
}

}  // namespace bumblebxx
