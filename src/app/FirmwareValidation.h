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

  explicit FirmwareValidation(const INetworkStatus& network) : network_(network) {}

  void begin();
  // webServerListening: HttpServer is up.
  void loop(bool webServerListening);

  // This firmware came by a web update and is not confirmed yet.
  bool pendingVerify() const { return pending_; }
  // The last web update did not start correctly; the bootloader went back to this firmware.
  bool rolledBack() const { return rolledBack_; }
  const char* partition() const { return partition_; }

 private:
  const INetworkStatus& network_;
  bool pending_ = false;
  bool rolledBack_ = false;
  const char* partition_ = "";
};

}  // namespace bumblebxx
