#include "web/FirmwareUpdateApi.h"

#include <ArduinoJson.h>

#include <cstdlib>

#include "app/FirmwareInfo.h"
#include "util/Log.h"

namespace bumblebxx {

namespace {

const char* stateName(FirmwareUpload::State state) {
  switch (state) {
    case FirmwareUpload::State::Receiving: return "receiving";
    case FirmwareUpload::State::Done: return "done";
    case FirmwareUpload::State::Failed: return "failed";
    case FirmwareUpload::State::Idle:
    default: return "idle";
  }
}

// Decimal query parameter; false when missing or not a number.
bool number(const HttpRequest& request, const char* name, size_t& out) {
  char text[16];
  if (!request.query(name, text, sizeof(text)) || text[0] == '\0') return false;
  char* end = nullptr;
  const unsigned long value = strtoul(text, &end, 10);
  if (*end != '\0') return false;
  out = value;
  return true;
}

}  // namespace

void FirmwareUpdateApi::begin() {
  server_.on("GET", "/api/update", [this](HttpRequest& request) { getUpdate(request); });
  server_.on("POST", "/api/update", [this](HttpRequest& request) { postUpdate(request); });
}

void FirmwareUpdateApi::loop() {
  const FirmwareUpload::State before = upload_.state();
  if (upload_.loop(millis())) {
    BB_LOG("Firmware %s written, rebooting into it", upload_.uploadedInfo().c_str());
    system_.scheduleReboot(kRebootDelayMs);
  } else if (before != FirmwareUpload::State::Failed && upload_.state() == FirmwareUpload::State::Failed) {
    BB_LOG("Firmware update failed: %s", upload_.error().c_str());
  }
}

void FirmwareUpdateApi::getUpdate(HttpRequest& request) {
  JsonDocument doc;
  doc["running"] = firmwareInfo();
  doc["partition"] = validation_.partition();
  doc["pendingVerify"] = validation_.pendingVerify();
  doc["rolledBack"] = validation_.rolledBack();
  doc["maxSize"] = upload_.maxSize();
  doc["maxChunk"] = FirmwareUpload::kMaxChunk;
  doc["state"] = stateName(upload_.state());
  doc["received"] = upload_.received();
  doc["size"] = upload_.size();
  doc["uploaded"] = upload_.uploadedInfo();
  doc["error"] = upload_.error();
  request.sendJson(doc);
}

void FirmwareUpdateApi::postUpdate(HttpRequest& request) {
  size_t offset = 0, size = 0;
  if (!number(request, "offset", offset) || !number(request, "size", size)) {
    request.sendError("Expected ?offset=<n>&size=<total>");
    return;
  }
  const mg_str body = request.body();
  upload_.setOnTrial(validation_.pendingVerify());
  const FirmwareUpload::Answer answer =
      upload_.accept(offset, size, reinterpret_cast<const uint8_t*>(body.buf), body.len, millis());
  if (!answer.ok()) {
    request.sendError(answer.error.c_str(), answer.status);
    return;
  }
  if (offset == 0) BB_LOG("Firmware update started: %u bytes", static_cast<unsigned>(size));
  JsonDocument doc;
  doc["ok"] = true;
  doc["received"] = upload_.received();
  request.sendJson(doc);
}

}  // namespace bumblebxx
