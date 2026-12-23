#pragma once

#include <cstdint>

#include "config/PersistenceService.h"
#include "config/Settings.h"
#include "core/IRadioSource.h"
#include "core/ISystem.h"
#include "core/LoggerStations.h"
#include "core/RetryGate.h"
#include "mongoose.h"

namespace bumblebxx {

// Contest logger as source (user decisions 2026-12-22): listens on UDP settings.port (default 12060) for N1MM-format
// <RadioInfo> datagrams (N1MM Logger+, DXLog.net, OpsLog), sent to Bumblebxx's address or the subnet broadcast.
// Two station slots x radio 1, radio 2, TX are the rule channels (core/LoggerStations). A free slot learns the next
// unknown station; the id is stored in settings.stations and saved. Slot changes and the port apply live.
// The link is "connected" while the UDP socket is open. Loggers report PTT only for their own keying, so the
// source never reports transmitting (no hotswitch protect).
class LoggerSource : public IRadioSource {
 public:
  LoggerSource(LoggerSettings& settings, ISaveScheduler& saver, const INetworkStatus& network, mg_mgr& manager)
      : settings_(settings), saver_(saver), network_(network), manager_(manager) {}
  ~LoggerSource() override;

  const char* name() const override { return "Contest logger"; }
  const char* tag() const override { return "LOG"; }
  size_t channelCount(size_t blockCount) const override { return blockCount; }
  void begin() override;
  void loop() override;
  const RadioState& state() const override { return state_; }
  void setListener(IRadioListener* listener) override { listener_ = listener; }
  void describe(InfoList& out) const override;

  const LoggerStations& stations() const { return stations_; }

 private:
  static constexpr uint32_t kRetryMs = 5000;

  // True when a slot changed.
  bool applySlots();
  bool ensureListener(uint32_t nowMs);
  void closeListener();
  void onDatagram(const char* data, size_t size, Ipv4 from);
  void publish();
  static void onEvent(mg_connection* connection, int event, void* eventData);

  LoggerSettings& settings_;
  ISaveScheduler& saver_;
  const INetworkStatus& network_;
  mg_mgr& manager_;
  LoggerStations stations_;
  RadioState state_;
  IRadioListener* listener_ = nullptr;
  mg_connection* connection_ = nullptr;
  uint16_t listeningPort_ = 0;
  RetryGate openRetry_;  // after a failed listen
  uint32_t dropped_ = 0;  // datagrams that are not RadioInfo or too large
  RadioLink link_ = RadioLink::Connecting;
  bool published_ = false;
};

}  // namespace bumblebxx
