#include "net/HttpUrlTrigger.h"

#include <Arduino.h>

#include <utility>

#include "util/Log.h"
#include "util/Uptime.h"

namespace bumblebxx {

HttpUrlTrigger::HttpUrlTrigger(const INetworkStatus& network, mg_mgr& manager, uint32_t timeoutMs)
    : network_(network), manager_(manager), timeoutMs_(timeoutMs) {}

void HttpUrlTrigger::fire(const std::string& url, const FireOrigin& origin) {
  UrlRequest request;
  request.url = url;
  request.origin = origin;
  enqueue(std::move(request));
}

void HttpUrlTrigger::switchTo(const SwitchJob& job) {
  UrlRequest request;
  request.isSwitch = true;
  request.job = job;
  enqueue(std::move(request));
}

void HttpUrlTrigger::enqueue(UrlRequest request) {
  UrlRequest dropped;
  if (queue_.push(std::move(request), dropped)) {
    BB_LOG("Fire queue full, dropping %s", (dropped.isSwitch ? dropped.job.onUrl : dropped.url).c_str());
  }
}

void HttpUrlTrigger::renumberRules(const std::vector<int>& newIndex) {
  sequencer_.renumber(newIndex);
  queue_.renumber(newIndex);
}

void HttpUrlTrigger::loop() {
  if (connection_ != nullptr) {
    if (millis() - startedMs_ >= timeoutMs_) finish(0, "timeout");
    return;
  }
  // The second attempt and the ON after an OFF wait for the network: tried while the link is down they end as
  // "network not connected" at once, and the rule engine would take a rule as on that never was switched.
  if ((retryWaiting_ || next_.valid) && !network_.isConnected()) return;
  if (retryWaiting_) {
    if (millis() - retryFromMs_ < kRetryDelayMs) return;
    retryWaiting_ = false;
    attempt_ = 2;
    connect();
    return;
  }
  if (next_.valid) {
    const SwitchSequencer::Step step = next_;
    next_ = SwitchSequencer::Step();
    start(step);
    return;
  }
  if (queue_.empty() || !network_.isConnected()) return;
  const UrlRequest request = queue_.pop();
  inSwitch_ = request.isSwitch;
  if (request.isSwitch) {
    start(sequencer_.begin(request.job));
  } else {
    SwitchSequencer::Step step;
    step.valid = true;
    step.url = request.url;
    step.origin = request.origin;
    start(step);
  }
}

void HttpUrlTrigger::start(const SwitchSequencer::Step& step) {
  current_ = step;
  attempt_ = 1;
  connect();
}

void HttpUrlTrigger::connect() {
  startedMs_ = millis();

  if (!network_.isConnected()) {
    finish(0, "network not connected");
    return;
  }
  std::string error;
  if (!parseHttpUrl(current_.url, target_, error)) {
    finish(0, "invalid URL");
    return;
  }

  const std::string address = "tcp://" + target_.host + ":" + std::to_string(target_.port);
  connection_ = mg_connect(&manager_, address.c_str(), &HttpUrlTrigger::onEvent, this);
  if (connection_ == nullptr) finish(0, "connect failed");
}

void HttpUrlTrigger::onEvent(mg_connection* connection, int event, void* eventData) {
  static_cast<HttpUrlTrigger*>(connection->fn_data)->handleEvent(connection, event, eventData);
}

void HttpUrlTrigger::handleEvent(mg_connection* connection, int event, void* eventData) {
  if (connection != connection_) return;

  switch (event) {
    case MG_EV_CONNECT:
      if (target_.port == 80) {
        mg_printf(connection,
                  "GET %s HTTP/1.1\r\nHost: %s\r\nUser-Agent: Bumblebxx/" BUMBLEBXX_VERSION
                  "\r\nConnection: close\r\n\r\n",
                  target_.path.c_str(), target_.host.c_str());
      } else {
        mg_printf(connection,
                  "GET %s HTTP/1.1\r\nHost: %s:%u\r\nUser-Agent: Bumblebxx/" BUMBLEBXX_VERSION
                  "\r\nConnection: close\r\n\r\n",
                  target_.path.c_str(), target_.host.c_str(), static_cast<unsigned>(target_.port));
      }
      break;

    case MG_EV_READ: {
      // Only the status line matters, so the body is never buffered.
      const int length = mg_http_get_request_len(connection->recv.buf, connection->recv.len);
      if (length < 0) {
        finish(0, "invalid HTTP response");
      } else if (length > 0) {
        mg_http_message response;
        if (mg_http_parse(reinterpret_cast<const char*>(connection->recv.buf), connection->recv.len, &response) < 0) {
          finish(0, "invalid HTTP response");
        } else {
          finish(mg_http_status(&response), nullptr);
        }
      }
      break;
    }

    case MG_EV_ERROR:
      finish(0, static_cast<const char*>(eventData));
      break;

    case MG_EV_CLOSE:
      connection_ = nullptr;
      finish(0, "connection closed before response");
      break;

    default:
      break;
  }
}

void HttpUrlTrigger::finish(int httpCode, const char* error) {
  if (connection_ != nullptr) {
    connection_->is_closing = 1;
    connection_ = nullptr;
  }

  // A rule's call that failed is repeated once: a busy device or a lost packet must not leave the wrong antenna on.
  const bool failed = error != nullptr || httpCode <= 0 || httpCode >= 400;
  if (failed && inSwitch_ && attempt_ == 1) {
    BB_LOG("Firing %s%s failed (%s, HTTP %d), trying again", current_.origin.off ? "OFF " : "", current_.url.c_str(),
           error != nullptr ? error : "refused", error != nullptr ? 0 : httpCode);
    retryWaiting_ = true;
    retryFromMs_ = millis();
    return;
  }

  last_.sequence++;
  last_.url = current_.url;
  last_.origin = current_.origin;
  last_.httpCode = error == nullptr ? httpCode : 0;
  last_.error = error == nullptr ? "" : error;
  last_.atUptimeS = uptimeSeconds();
  last_.durationMs = millis() - startedMs_;
  last_.attempts = attempt_;
  if (!current_.origin.manual()) history_.record(last_);
  const char* kind = current_.origin.off ? "OFF " : "";
  if (error == nullptr) {
    BB_LOG("Fired %s%s -> HTTP %d (%lu ms)", kind, current_.url.c_str(), httpCode,
           static_cast<unsigned long>(last_.durationMs));
  } else {
    BB_LOG("Firing %s%s failed: %s", kind, current_.url.c_str(), error);
  }

  if (!inSwitch_) return;
  const SourceId source = sequencer_.job().source;
  if (!last_.ok()) faults_.set(source, last_);
  next_ = sequencer_.finished(last_.ok());
  if (next_.valid) return;
  inSwitch_ = false;
  if (sequencer_.onSkipped()) {
    recordSkippedOn();
  } else if (last_.ok()) {
    faults_.clear(source);
  }
}

void HttpUrlTrigger::recordSkippedOn() {
  const SwitchJob& job = sequencer_.job();
  FireResult skipped;
  skipped.sequence = last_.sequence;
  skipped.url = job.onUrl;
  skipped.origin = FireOrigin{job.rule, job.channel, false};
  const int offRule = sequencer_.offRule();
  skipped.error = offRule >= 0 ? "skipped, OFF of #" + std::to_string(offRule + 1) + " failed"
                               : std::string("skipped, OFF of a removed rule failed");
  skipped.atUptimeS = uptimeSeconds();
  history_.record(skipped);
  BB_LOG("Not firing %s: %s", job.onUrl.c_str(), skipped.error.c_str());
}

}  // namespace bumblebxx
