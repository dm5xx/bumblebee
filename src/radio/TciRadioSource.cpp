#include "radio/TciRadioSource.h"

#include <Arduino.h>

#include "util/Log.h"

namespace bumblebxx {

void TciRadioSource::setEndpoint(const std::string& host, uint16_t port) {
  pendingHost_ = host;
  pendingPort_ = port;
  endpointPending_ = true;
}

void TciRadioSource::loop() {
  const uint32_t now = millis();
  applyPendingEndpoint(now);

  if (host_.empty()) {
    if (phase_ != Phase::Idle) goIdle("no TCI server configured");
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
      if (now - phaseSinceMs_ >= kHandshakeTimeoutMs) fail("no TCI greeting from the server", now);
      break;

    case Phase::Connected:
      if (now - lastReceiveMs_ >= kSilenceTimeoutMs) {
        fail("TCI server not responding", now);
      } else {
        if (now - lastPingMs_ >= kPingIntervalMs) {
          lastPingMs_ = now;
          if (!send("vfo:0,0;")) {
            fail("cannot send to the TCI server", now);
            break;
          }
        }
        if (rig_.tick(now)) publish();
      }
      break;
  }
}

void TciRadioSource::applyPendingEndpoint(uint32_t now) {
  if (!endpointPending_) return;
  endpointPending_ = false;
  if (pendingHost_ == host_ && pendingPort_ == port_) return;

  if (phase_ != Phase::Idle) goIdle("TCI address changed");
  host_ = pendingHost_;
  port_ = pendingPort_;
  lastError_.clear();
  retryDelayMs_ = kMinRetryDelayMs;
  nextAttemptMs_ = now;
}

void TciRadioSource::startConnect(uint32_t now) {
  mg_addr address;
  if (!mg_aton(mg_str(host_.c_str()), &address)) {
    fail("invalid IP address", now);
    return;
  }

  releaseConnection();
  rig_.reset();
  BB_LOG("Connecting to TCI server %s:%u", host_.c_str(), port_);
  setPhase(Phase::Connecting);
  const std::string url = "ws://" + host_ + ":" + std::to_string(port_) + "/";
  connection_ = mg_ws_connect(&manager_, url.c_str(), &TciRadioSource::onEvent, this, nullptr);
  if (connection_ == nullptr) fail("connect failed", now);
}

void TciRadioSource::onEvent(mg_connection* connection, int event, void* eventData) {
  static_cast<TciRadioSource*>(connection->fn_data)->handleEvent(connection, event, eventData);
}

void TciRadioSource::handleEvent(mg_connection* connection, int event, void* eventData) {
  // Events of a connection that was already released are ignored.
  if (connection != connection_) return;

  switch (event) {
    case MG_EV_WS_OPEN:
      if (phase_ != Phase::Connecting) break;
      lastReceiveMs_ = millis();
      setPhase(Phase::Handshake);
      break;

    case MG_EV_WS_MSG: {
      const mg_ws_message* message = static_cast<const mg_ws_message*>(eventData);
      lastReceiveMs_ = millis();
      // Binary messages are audio or IQ streams; they are never requested here.
      if ((message->flags & 15) == WEBSOCKET_OP_TEXT) onText(message->data.buf, message->data.len);
      break;
    }

    case MG_EV_ERROR:
      fail(static_cast<const char*>(eventData), millis());
      break;

    case MG_EV_CLOSE:
      connection_ = nullptr;
      if (isActive()) fail("connection closed by the TCI server", millis());
      break;

    default:
      break;
  }
}

void TciRadioSource::onText(const char* data, size_t length) {
  const uint32_t now = millis();
  std::string_view text(data, length);
  tci::Command command;
  bool changed = false;
  while (tci::nextCommand(text, command)) changed = rig_.apply(command, now) || changed;

  if (phase_ == Phase::Handshake && rig_.ready()) {
    // Thetis can leave the frequencies out of its greeting (an option there): ask for what is missing.
    const std::string requests = rig_.readRequests();
    if (!requests.empty() && !send(requests)) {
      fail("cannot send to the TCI server", now);
      return;
    }
    lastPingMs_ = now;
    retryDelayMs_ = kMinRetryDelayMs;
    lastError_.clear();
    BB_LOG("TCI connected: %s, %s", rig_.device(), rig_.protocol());
    setPhase(Phase::Connected);
  } else if (changed && phase_ == Phase::Connected) {
    publish();
  }
}

bool TciRadioSource::send(const std::string& text) {
  if (connection_ == nullptr || connection_->is_closing) return false;
  return mg_ws_send(connection_, text.data(), text.size(), WEBSOCKET_OP_TEXT) != 0;
}

void TciRadioSource::fail(const std::string& reason, uint32_t now) {
  releaseConnection();
  rig_.reset();
  lastError_ = reason;
  nextAttemptMs_ = now + retryDelayMs_;
  BB_LOG("TCI: %s, retrying in %lu s", reason.c_str(), static_cast<unsigned long>(retryDelayMs_ / 1000));
  retryDelayMs_ = retryDelayMs_ * 2 > kMaxRetryDelayMs ? kMaxRetryDelayMs : retryDelayMs_ * 2;
  setPhase(Phase::Waiting);
}

void TciRadioSource::goIdle(const char* reason) {
  releaseConnection();
  rig_.reset();
  lastError_ = reason;
  retryDelayMs_ = kMinRetryDelayMs;
  BB_LOG("TCI idle: %s", reason);
  setPhase(Phase::Idle);
}

void TciRadioSource::releaseConnection() {
  if (connection_ == nullptr) return;
  connection_->is_closing = 1;  // Mongoose closes it on the next poll
  connection_ = nullptr;
}

void TciRadioSource::setPhase(Phase phase) {
  phase_ = phase;
  phaseSinceMs_ = millis();
  publish();
}

void TciRadioSource::publish() {
  RadioState next;
  if (phase_ == Phase::Connected) {
    next.link = RadioLink::Connected;
    rig_.write(next);
  } else if (isActive()) {
    next.link = RadioLink::Connecting;
  }
  if (next == state_) return;
  state_ = next;
  if (listener_ != nullptr) listener_->onRadioStateChanged(state_);
}

uint8_t TciRadioSource::remoteLastOctet() const {
  return phase_ == Phase::Connected && connection_ != nullptr && !connection_->rem.is_ip6 ? connection_->rem.addr.ip[3]
                                                                                          : 0;
}

void TciRadioSource::describe(InfoList& out) const {
  std::string status = phase_ == Phase::Connected ? "Connected" : isActive() ? "Connecting" : "Disconnected";
  if (!isActive() && !lastError_.empty()) status += " (" + lastError_ + ")";
  if (phase_ == Phase::Waiting) {
    const int32_t remaining = static_cast<int32_t>(nextAttemptMs_ - millis());
    status += ", retry in " + std::to_string(remaining > 0 ? (remaining + 999) / 1000 : 0) + " s";
  }
  out.emplace_back("Status", status);
  out.emplace_back("Host", host_.empty() ? "-" : host_);
  out.emplace_back("Port", std::to_string(port_));
  if (phase_ != Phase::Connected) return;
  out.emplace_back("Device", rig_.device()[0] != '\0' ? rig_.device() : "-");
  out.emplace_back("Protocol", rig_.protocol()[0] != '\0' ? rig_.protocol() : "-");
  out.emplace_back("Receivers", std::to_string(rig_.receiverCount()));
}

}  // namespace bumblebxx
