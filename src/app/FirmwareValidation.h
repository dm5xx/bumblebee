#pragma once

#include <cstdint>

#include "core/ISystem.h"

namespace bumblebxx {

// Rollback after a web update (user decision 2026-12-04): a new firmware starts as "pending verify" and counts as
// good once it has run kValidAfterMs with Ethernet connected and the web server listening. Until then a crash or
// any restart makes the bootloader start the previous firmware again. Needs verifyRollbackLater() = true (this
// module defines it), otherwise the Arduino core marks every new firmware valid at boot.
class FirmwareValidation {
 public:
  static constexpr uint32_t kValidAfterMs = 60000;
  static constexpr uint32_t kRetryMs = 10000;  // a confirmation that could not be written is tried again

  explicit FirmwareValidation(const INetworkStatus& network) : network_(network) {}

  void begin();
  // webServerListening: HttpServer is up.
  void loop(bool webServerListening);

  // This firmware came by a web update and is not confirmed yet.
  bool pendingVerify() const { return pending_; }
  // A restart now would bring the previous firmware back although this one may still be confirmed. Not when the
  // confirmation itself failed: then the restart is the way back.
  bool restartRollsBack() const { return pending_ && !confirmFailed_; }
  // The last web update did not start correctly; the bootloader went back to this firmware.
  bool rolledBack() const { return rolledBack_; }
  const char* partition() const { return partition_; }

 private:
  const INetworkStatus& network_;
  bool pending_ = false;
  bool confirmFailed_ = false;
  bool tried_ = false;
  uint32_t triedMs_ = 0;
  bool rolledBack_ = false;
  const char* partition_ = "";
};

}  // namespace bumblebxx
