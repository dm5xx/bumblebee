#pragma once

#include "app/FirmwareValidation.h"
#include "core/FirmwareUpload.h"
#include "core/ISystem.h"
#include "web/HttpServer.h"

namespace bumblebxx {

// Firmware update from the web UI (Settings > Firmware update):
// GET  /api/update -> {running, partition, pendingVerify, rolledBack, maxSize, maxChunk, state, received, size,
//                      uploaded, error}
// POST /api/update?offset=<n>&size=<total>, body = raw bytes of the image (at most FirmwareUpload::kMaxChunk)
//      -> {ok, received}; after the last chunk the device writes, checks and reboots (state "done").
class FirmwareUpdateApi {
 public:
  static constexpr uint32_t kRebootDelayMs = 2000;  // the page can still read state "done"

  FirmwareUpdateApi(HttpServer& server, FirmwareUpload& upload, const FirmwareValidation& validation,
                    ISystemControl& system)
      : server_(server), upload_(upload), validation_(validation), system_(system) {}

  void begin();
  void loop();

 private:
  void getUpdate(HttpRequest& request);
  void postUpdate(HttpRequest& request);

  HttpServer& server_;
  FirmwareUpload& upload_;
  const FirmwareValidation& validation_;
  ISystemControl& system_;
};

}  // namespace bumblebxx
