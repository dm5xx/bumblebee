#include "app/FirmwareValidation.h"

#include <Arduino.h>
#include <esp_ota_ops.h>

#include "util/Log.h"

// Arduino core hook (cores/esp32/esp32-hal-misc.c, weak): true = the app confirms a new firmware itself.
extern "C" bool verifyRollbackLater() { return true; }

namespace bumblebxx {

namespace {

// esp_ota_mark_app_valid_cancel_rollback() acts on the active otadata entry, not on the running partition: after a
// failed write of that entry a retry can answer ESP_OK for the other image (read in IDF 5.3.1 esp_ota_ops.c, not
// checked against the IDF inside this core). Confirmed is only what the state of the running partition says.
bool confirmRunningImage() {
  if (esp_ota_mark_app_valid_cancel_rollback() != ESP_OK) return false;
  const esp_partition_t* running = esp_ota_get_running_partition();
  esp_ota_img_states_t state;
  return running != nullptr && esp_ota_get_state_partition(running, &state) == ESP_OK && state == ESP_OTA_IMG_VALID;
}

}  // namespace

void FirmwareValidation::begin() {
  const esp_partition_t* running = esp_ota_get_running_partition();
  if (running != nullptr) partition_ = running->label;
  esp_ota_img_states_t state;
  pending_ = running != nullptr && esp_ota_get_state_partition(running, &state) == ESP_OK &&
             state == ESP_OTA_IMG_PENDING_VERIFY;
  rolledBack_ = esp_ota_get_last_invalid_partition() != nullptr;
  if (pending_) BB_LOG("New firmware in %s: confirmed after %lu s of running", partition_,
                       static_cast<unsigned long>(kValidAfterMs / 1000));
  if (rolledBack_) BB_LOG("The last update did not start correctly: running the previous firmware (%s)", partition_);
}

void FirmwareValidation::loop(bool webServerListening) {
  const uint32_t now = millis();
  if (!pending_ || now < kValidAfterMs || !network_.isConnected() || !webServerListening) return;
  if (tried_ && now - triedMs_ < kRetryMs) return;
  tried_ = true;
  triedMs_ = now;
  if (confirmRunningImage()) {
    pending_ = false;
    confirmFailed_ = false;
    BB_LOG("New firmware confirmed");
  } else {
    // Still pending (shown as such, no new upload over the fallback slot); the next restart starts the previous one.
    if (!confirmFailed_) BB_LOG("Confirming the new firmware failed: it stays on trial");
    confirmFailed_ = true;
  }
}

}  // namespace bumblebxx
