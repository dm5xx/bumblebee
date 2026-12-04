#include "radio/FlexRadioSource.h"

#include <Arduino.h>

#include <cstring>

#include "util/Log.h"

namespace bumblebxx {

static_assert(AntennaList::kCapacity >= flex::SliceUpdate::kAntennaListLength, "antenna lists from the radio must fit");

FlexRadioSource::FlexRadioSource(const INetworkStatus& network, mg_mgr& manager)
    : network_(network), manager_(manager) {}

void FlexRadioSource::setEndpoint(const std::string& host, uint16_t port) {
  pendingHost_ = host;
  pendingPort_ = port;
  endpointPending_ = true;
}

void FlexRadioSource::loop() {
  const uint32_t now = millis();
  applyPendingEndpoint(now);

  if (host_.empty()) {
    if (phase_ != Phase::Idle) goIdle("no radio configured");
    return;
  }
  if (!network_.isConnected()) {
    if (phase_ != Phase::Idle) goIdle("waiting for network");
    return;
  }

  switch (phase_) {
    case Phase::Idle:
      nextAttemptMs_ = now;
      setPhase(Phase::Waiting);
      break;

    case Phase::Waiting:
      if (static_cast<int32_t>(now - nextAttemptMs_) >= 0) startConnect(now);
      break;

    case Phase::Connecting:
      if (now - phaseSinceMs_ >= kConnectTimeoutMs) fail("connect timeout", now);
      break;

    case Phase::Handshake:
      if (now - phaseSinceMs_ >= kHandshakeTimeoutMs) fail("no handshake from radio", now);
      break;

    case Phase::Connected:
      if (now - lastReceiveMs_ >= kSilenceTimeoutMs) {
        fail("radio not responding", now);
      } else if (now - lastPingMs_ >= kPingIntervalMs) {
        lastPingMs_ = now;
        if (!sendCommand("ping", nullptr)) fail("cannot send to radio", now);
      }
      break;
  }
}

void FlexRadioSource::applyPendingEndpoint(uint32_t now) {
  if (!endpointPending_) return;
  endpointPending_ = false;
  if (pendingHost_ == host_ && pendingPort_ == port_) return;

  if (phase_ != Phase::Idle) goIdle("radio address changed");
  host_ = pendingHost_;
  port_ = pendingPort_;
  lastError_.clear();
  retryDelayMs_ = kMinRetryDelayMs;
  nextAttemptMs_ = now;
}

void FlexRadioSource::startConnect(uint32_t now) {
  mg_addr address;
  if (!mg_aton(mg_str(host_.c_str()), &address)) {
    fail("invalid IP address", now);
    return;
  }

  releaseConnection();
  resetSession();
  BB_LOG("Connecting to FlexRadio %s:%u", host_.c_str(), port_);
  setPhase(Phase::Connecting);
  const std::string url = "tcp://" + host_ + ":" + std::to_string(port_);
  connection_ = mg_connect(&manager_, url.c_str(), &FlexRadioSource::onEvent, this);
  if (connection_ == nullptr) fail("connect failed", now);
}

void FlexRadioSource::onEvent(mg_connection* connection, int event, void* eventData) {
  static_cast<FlexRadioSource*>(connection->fn_data)->handleEvent(connection, event, eventData);
}

void FlexRadioSource::handleEvent(mg_connection* connection, int event, void* eventData) {
  // Events of a connection that was already released are ignored.
  if (connection != connection_) return;

  switch (event) {
    case MG_EV_CONNECT:
      if (phase_ != Phase::Connecting) break;
      lastReceiveMs_ = millis();
      setPhase(Phase::Handshake);
      break;

    case MG_EV_READ:
      onReceive(reinterpret_cast<const char*>(connection->recv.buf), connection->recv.len);
      mg_iobuf_del(&connection->recv, 0, connection->recv.len);
      break;

    case MG_EV_ERROR:
      fail(static_cast<const char*>(eventData), millis());
      break;

    case MG_EV_CLOSE:
      connection_ = nullptr;
      if (isActive()) fail("connection closed by radio", millis());
      break;

    default:
      break;
  }
}

void FlexRadioSource::fail(const std::string& reason, uint32_t now) {
  setPhase(Phase::Waiting);
  releaseConnection();
  resetSession();
  lastError_ = reason;
  nextAttemptMs_ = now + retryDelayMs_;
  BB_LOG("FlexRadio: %s, retrying in %lu s", reason.c_str(), static_cast<unsigned long>(retryDelayMs_ / 1000));
  retryDelayMs_ = retryDelayMs_ * 2 > kMaxRetryDelayMs ? kMaxRetryDelayMs : retryDelayMs_ * 2;
  publish();
}

void FlexRadioSource::goIdle(const char* reason) {
  setPhase(Phase::Idle);
  releaseConnection();
  resetSession();
  lastError_ = reason;
  retryDelayMs_ = kMinRetryDelayMs;
  BB_LOG("FlexRadio idle: %s", reason);
  publish();
}

void FlexRadioSource::releaseConnection() {
  if (connection_ == nullptr) return;
  connection_->is_closing = 1;  // Mongoose closes it on the next poll
  connection_ = nullptr;
}

void FlexRadioSource::setPhase(Phase phase) {
  phase_ = phase;
  phaseSinceMs_ = millis();
  publish();
}

void FlexRadioSource::resetSession() {
  lineLength_ = 0;
  discardingLine_ = false;
  version_.clear();
  handle_.clear();
  info_.clear();
  infoSequence_ = 0;
  subscribeSequence_ = 0;
  radioSubscribeSequence_ = 0;
  for (Slice& slice : slices_) slice = Slice();
  rxAntennaList_.clear();
  txAntennaList_.clear();
  transmitting_ = false;
}

void FlexRadioSource::onReceive(const char* data, size_t length) {
  lastReceiveMs_ = millis();
  receivedBytes_ += length;
  for (size_t i = 0; i < length && connection_ != nullptr; ++i) {
    const char c = data[i];
    if (c == '\n') {
      ++receivedLines_;
      if (!discardingLine_ && lineLength_ > 0) handleLine(std::string_view(line_, lineLength_));
      lineLength_ = 0;
      discardingLine_ = false;
    } else if (c != '\r' && !discardingLine_) {
      if (lineLength_ >= kLineBufferSize) {
        discardingLine_ = true;  // overlong line: drop it instead of overflowing
        lineLength_ = 0;
      } else {
        line_[lineLength_++] = c;
      }
    }
  }
}

void FlexRadioSource::handleLine(std::string_view line) {
  switch (flex::classify(line)) {
    case flex::LineType::Version:
      version_.assign(line.data() + 1, line.size() - 1);
      break;

    case flex::LineType::Handle:
      handle_.assign(line.data() + 1, line.size() - 1);
      if (!sendCommand("info", &infoSequence_) || !sendCommand("sub slice all", &subscribeSequence_) ||
          !sendCommand("sub radio all", &radioSubscribeSequence_)) {
        fail("cannot send to radio", millis());
        return;
      }
      lastPingMs_ = millis();
      retryDelayMs_ = kMinRetryDelayMs;
      lastError_.clear();
      BB_LOG("FlexRadio connected, API %s", version_.c_str());
      setPhase(Phase::Connected);
      break;

    case flex::LineType::Response: {
      flex::Response response;
      if (!flex::parseResponse(line, response)) break;
      if (response.sequence == infoSequence_ && response.code == 0) {
        info_.clear();
        flex::parseKeyValues(response.message, ',', info_);
      } else if (response.sequence == subscribeSequence_ && response.code != 0) {
        lastError_ = "slice subscription rejected";
        BB_LOG("FlexRadio: slice subscription rejected (code %08lx)", static_cast<unsigned long>(response.code));
      } else if (response.sequence == radioSubscribeSequence_ && response.code != 0) {
        lastError_ = "radio subscription rejected, PTT state unknown";
        BB_LOG("FlexRadio: radio subscription rejected (code %08lx)", static_cast<unsigned long>(response.code));
      }
      break;
    }

    case flex::LineType::Status: {
      std::string_view body;
      if (!flex::statusBody(line, body)) break;
      flex::SliceUpdate update;
      bool transmitting = false;
      if (flex::parseSliceStatus(body, update)) {
        handleSlice(update);
      } else if (flex::parseInterlockStatus(body, transmitting)) {
        transmitting_ = transmitting;
        publish();
      }
      break;
    }

    default:
      break;
  }
}

void FlexRadioSource::handleSlice(const flex::SliceUpdate& update) {
  if (update.index < 0 || static_cast<size_t>(update.index) >= kMaxRadioSlices) return;

  Slice& slice = slices_[update.index];
  if (update.hasInUse && !update.inUse) {
    slice = Slice();
  } else {
    slice.inUse = true;
    if (update.hasTx) slice.tx = update.tx;
    if (update.letter != 0) slice.letter = update.letter;
    if (update.hasMode) memcpy(slice.mode, update.mode, sizeof(slice.mode));
    if (update.hasRxAntenna) memcpy(slice.rxAntenna, update.rxAntenna, sizeof(slice.rxAntenna));
    if (update.hasTxAntenna) memcpy(slice.txAntenna, update.txAntenna, sizeof(slice.txAntenna));
    if (update.hasRxAntennaList) rxAntennaList_ = update.rxAntennaList;
    if (update.hasTxAntennaList) txAntennaList_ = update.txAntennaList;
    if (update.hasFrequency) {
      slice.hasFrequency = true;
      slice.frequencyHz = update.frequencyHz;
    }
  }
  publish();
}

bool FlexRadioSource::sendCommand(const char* command, uint32_t* sequenceOut) {
  if (connection_ == nullptr || connection_->is_closing) return false;
  const uint32_t sequence = ++sequence_;
  if (mg_printf(connection_, "C%lu|%s\n", static_cast<unsigned long>(sequence), command) == 0) return false;
  if (sequenceOut != nullptr) *sequenceOut = sequence;
  return true;
}

void FlexRadioSource::publish() {
  RadioState next;
  switch (phase_) {
    case Phase::Connected:
      next.link = RadioLink::Connected;
      break;
    case Phase::Connecting:
    case Phase::Handshake:
      next.link = RadioLink::Connecting;
      break;
    default:
      next.link = RadioLink::Disconnected;
      break;
  }

  if (next.link == RadioLink::Connected) {
    next.rxAntennaList = rxAntennaList_;
    next.txAntennaList = txAntennaList_;
    next.transmitting = transmitting_;
    for (size_t i = 0; i < kSliceCount; ++i) {
      const Slice& slice = slices_[i];
      if (!slice.inUse) continue;
      SliceState& out = next.slices[i];
      out.open = true;
      out.tx = slice.tx;
      out.letter = slice.letter != 0 ? slice.letter : sliceLetter(i);
      out.hasFrequency = slice.hasFrequency;
      out.frequencyHz = slice.frequencyHz;
      out.mode = slice.mode;
      out.rxAntenna = slice.rxAntenna;
      out.txAntenna = slice.txAntenna;
    }
  }

  if (next == state_) return;
  state_ = next;
  if (listener_ != nullptr) listener_->onRadioStateChanged(state_);
}

void FlexRadioSource::describe(InfoList& out) const {
  std::string status;
  switch (phase_) {
    case Phase::Connected:
      status = "Connected";
      break;
    case Phase::Connecting:
    case Phase::Handshake:
      status = "Connecting";
      break;
    case Phase::Waiting: {
      const int32_t remaining = static_cast<int32_t>(nextAttemptMs_ - millis());
      status = "Disconnected";
      if (!lastError_.empty()) status += " (" + lastError_ + ")";
      status += ", retry in " + std::to_string(remaining > 0 ? (remaining + 999) / 1000 : 0) + " s";
      break;
    }
    case Phase::Idle:
    default:
      status = lastError_.empty() ? "Disconnected" : "Disconnected (" + lastError_ + ")";
      break;
  }

  out.emplace_back("Status", status);
  out.emplace_back("Host", host_.empty() ? "-" : host_);
  out.emplace_back("Port", std::to_string(port_));
  if (phase_ != Phase::Connected) return;

  out.emplace_back("API version", version_.empty() ? "-" : version_);
  out.emplace_back("Client handle", handle_.empty() ? "-" : handle_);
  std::string open, tx;
  for (const SliceState& slice : state_.slices) {
    if (!slice.open) continue;
    if (!open.empty()) open += ", ";
    open += slice.letter;
    if (slice.tx) tx = slice.letter;
  }
  out.emplace_back("Open slices", open.empty() ? "none" : open);
  out.emplace_back("TX slice", tx.empty() ? "none" : tx);
  if (!lastError_.empty()) out.emplace_back("Last error", lastError_);
  for (const auto& item : info_) out.push_back(item);
}

}  // namespace bumblebxx
