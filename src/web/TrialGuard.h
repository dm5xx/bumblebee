#pragma once

#include "core/ISystem.h"
#include "web/HttpServer.h"

namespace bumblebxx {

// Any restart in the first minute after a firmware update makes the bootloader start the previous firmware again
// (app/FirmwareValidation). A request that restarts the device is refused until the new firmware is confirmed
// (user decision 2026-12-23). The mock reads this text (web-tests/mock/firmware.js): keep it on one line.
// clang-format off
constexpr char kTrialRestartError[] = "The new firmware is still on trial (first minute after an update): a restart now would bring back the previous one. Try again in a minute.";
// clang-format on

// True when the request was answered with the refusal.
inline bool refusedOnTrial(HttpRequest& request, const ISystemControl& system) {
  if (system.rebootAllowed()) return false;
  request.sendError(kTrialRestartError, 409);
  return true;
}

}  // namespace bumblebxx
