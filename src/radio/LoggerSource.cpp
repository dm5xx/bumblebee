#include "radio/LoggerSource.h"

#include <Arduino.h>

#include <string>

#include "util/Log.h"

namespace bumblebxx {

LoggerSource::~LoggerSource() { closeListener(); }

void LoggerSource::begin() {
  applySlots();
  publish();
}

bool LoggerSource::applySlots() {
  bool changed = false;
  for (size_t i = 0; i < kLoggerStations; ++i) changed |= stations_.configure(i, settings_.stations[i].c_str());
  return changed;
}

void LoggerSource::loop() {
  const uint32_t now = millis();
  const bool slotsChanged = applySlots();
  const RadioLink before = link_;
  const bool open = network_.isConnected() && ensureListener(now);
  if (!network_.isConnected()) closeListener();
  link_ = open ? RadioLink::Connected : RadioLink::Connecting;
  if (link_ != before) {
    BB_LOG("Logger: %s on UDP %u", open ? "listening" : "not listening", static_cast<unsigned>(settings_.port));
  }
  if (slotsChanged || link_ != before) publish();
}

bool LoggerSource::ensureListener(uint32_t nowMs) {
  if (connection_ != nullptr && listeningPort_ == settings_.port) return true;
  closeListener();
  if (openRetry_.waiting(nowMs, kRetryMs)) return false;
  const std::string url = "udp://0.0.0.0:" + std::to_string(settings_.port);
  connection_ = mg_listen(&manager_, url.c_str(), &LoggerSource::onEvent, this);
  // Mongoose gives a socket a 512 byte receive buffer and enlarges it only when it is full. It never is, as each
  // datagram is consumed at once, so a longer RadioInfo packet would arrive cut off: size it for the largest one.
  if (connection_ != nullptr && !mg_iobuf_resize(&connection_->recv, kMaxLoggerPacket)) {
    connection_->is_closing = 1;
    connection_ = nullptr;
  }
  if (connection_ == nullptr) {
    openRetry_.fail(nowMs);
    BB_LOG("Logger: cannot listen on %s", url.c_str());
    return false;
  }
  listeningPort_ = settings_.port;
  return true;
}

void LoggerSource::closeListener() {
  if (connection_ == nullptr) return;
  connection_->fn_data = nullptr;  // no more events to this object
  connection_->is_closing = 1;     // Mongoose closes it on the next poll
  connection_ = nullptr;
  listeningPort_ = 0;
}

void LoggerSource::onEvent(mg_connection* connection, int event, void*) {
  LoggerSource* self = static_cast<LoggerSource*>(connection->fn_data);
  if (self == nullptr || connection != self->connection_) return;
  if (event == MG_EV_READ) {
    // One datagram per read (Mongoose reads once per poll); the sender is in c->rem.
    const uint8_t* ip = connection->rem.addr.ip;
    const Ipv4 from = (static_cast<Ipv4>(ip[0]) << 24) | (static_cast<Ipv4>(ip[1]) << 16) |
                      (static_cast<Ipv4>(ip[2]) << 8) | static_cast<Ipv4>(ip[3]);
    self->onDatagram(reinterpret_cast<const char*>(connection->recv.buf), connection->recv.len, from);
    connection->recv.len = 0;
  } else if (event == MG_EV_ERROR || event == MG_EV_CLOSE) {
    // Only an error waits before the next attempt: Mongoose also closes a UDP socket on an empty datagram, and
    // that must not make the logger deaf for kRetryMs each time (loop() opens it again on the next pass).
    if (event == MG_EV_ERROR) self->openRetry_.fail(millis());
    self->connection_ = nullptr;
    self->listeningPort_ = 0;
  }
}

void LoggerSource::onDatagram(const char* data, size_t size, Ipv4 from) {
  LoggerRadioInfo info;
  if (!parseLoggerRadioInfo(std::string_view(data, size), info)) {
    ++dropped_;
    return;
  }
  const LoggerStations::Result result = stations_.onPacket(info, from, millis());
  if (result == LoggerStations::Result::Learned) {
    for (size_t i = 0; i < kLoggerStations; ++i) {
      const LoggerStationId& id = stations_.slot(i).id;
      if (settings_.stations[i] != id.c_str()) {
        settings_.stations[i] = id.c_str();
        BB_LOG("Logger: station %u is \"%s\"", static_cast<unsigned>(i + 1), id.c_str());
      }
    }
    saver_.requestSettingsSave();
  }
  if (result != LoggerStations::Result::Ignored) publish();
}

void LoggerSource::publish() {
  RadioState next = state_;
  next.link = link_;
  stations_.fill(next);
  if (published_ && next == state_) return;  // the listener only hears real changes
  published_ = true;
  state_ = next;
  if (listener_ != nullptr) listener_->onRadioStateChanged(state_);
}

void LoggerSource::describe(InfoList& out) const {
  out.emplace_back("UDP port", std::to_string(settings_.port) + (connection_ != nullptr ? " (listening)" : " (closed)"));
  out.emplace_back("Packets received", std::to_string(stations_.packets()));
  out.emplace_back("Other datagrams", std::to_string(dropped_));
}

}  // namespace bumblebxx
