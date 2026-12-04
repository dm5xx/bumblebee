#include "app/FirmwareValidation.h"

#include <Arduino.h>
#include <esp_ota_ops.h>

#include "util/Log.h"

// Arduino core hook (cores/esp32/esp32-hal-misc.c, weak): true = the app confirms a new firmware itself.
extern "C" bool verifyRollbackLater() { return true; }

namespace bumblebxx {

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
  if (!pending_ || millis() < kValidAfterMs || !network_.isConnected() || !webServerListening) return;
  pending_ = false;
  if (esp_ota_mark_app_valid_cancel_rollback() == ESP_OK) {
    BB_LOG("New firmware confirmed");
  } else {
    BB_LOG("Confirming the new firmware failed");
  }
}

}  // namespace bumblebxx
