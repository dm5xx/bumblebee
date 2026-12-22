#pragma once

#include "net/Mongoose.h"

#include <deque>
#include <string>

#include "core/FireHistory.h"
#include "core/HttpUrl.h"
#include "core/ISystem.h"
#include "core/IUrlTrigger.h"
#include "core/SwitchSequencer.h"

namespace bumblebxx {

// Non-blocking HTTP GET over Mongoose (DNS included), with an overall timeout. Only the
// status code is evaluated; the connection is closed once the headers arrived.
// One request at a time, small queue; a switch job runs its OFF and ON calls back to back.
// A failed call of a switch job is repeated once after kRetryDelayMs. Queued requests wait while the network is
// down (a serial source reports its frequency before DHCP has finished).
class HttpUrlTrigger : public IUrlTrigger, public IFireLog {
 public:
  HttpUrlTrigger(const INetworkStatus& network, mg_mgr& manager, uint32_t timeoutMs);

  void fire(const std::string& url, const FireOrigin& origin = FireOrigin()) override;
  void switchTo(const SwitchJob& job) override;
  int switchedOnRule(SourceId source) const override { return sequencer_.onRule(source); }
  void assumeOn(const SwitchJob& job) override { sequencer_.assumeOn(job); }
  void renumberRules(const std::vector<int>& newIndex) override;
  void loop();

  const FireResult& lastResult() const override { return last_; }
  bool busy() const override { return connection_ != nullptr || retryWaiting_ || next_.valid || !queue_.empty(); }
  const FireResult& switchFault() const override { return fault_; }
  const FireHistory& history() const override { return history_; }

 private:
  static constexpr size_t kQueueSize = 4;
  static constexpr uint32_t kRetryDelayMs = 1000;

  struct Request {
    bool isSwitch = false;
    std::string url;  // manual calls
    FireOrigin origin;
    SwitchJob job;
  };

  static void onEvent(mg_connection* connection, int event, void* eventData);
  void handleEvent(mg_connection* connection, int event, void* eventData);

  void enqueue(Request request);
  void start(const SwitchSequencer::Step& step);
  void connect();
  void finish(int httpCode, const char* error);
  void recordSkippedOn();

  const INetworkStatus& network_;
  mg_mgr& manager_;
  const uint32_t timeoutMs_;
  std::deque<Request> queue_;

  SwitchSequencer sequencer_;
  bool inSwitch_ = false;
  SwitchSequencer::Step next_;  // step of the running switch job to start next

  mg_connection* connection_ = nullptr;
  uint32_t startedMs_ = 0;
  SwitchSequencer::Step current_;
  HttpUrl target_;
  uint8_t attempt_ = 1;
  bool retryWaiting_ = false;
  uint32_t retryFromMs_ = 0;

  FireResult last_;
  FireResult fault_;
  FireHistory history_;
};

}  // namespace bumblebxx
