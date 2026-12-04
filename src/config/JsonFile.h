#pragma once

#include <ArduinoJson.h>

namespace bumblebxx {

// Largest file read back: well above a full rules.json (the REST API accepts 20 KB); a bigger file is damaged
// and would only take the heap at boot.
constexpr size_t kMaxJsonFileSize = 32768;

// false when the file is missing, larger than kMaxJsonFileSize or not valid JSON.
bool readJsonFile(const char* path, JsonDocument& doc);
// Writes to a temporary file first and renames it, so a power loss never leaves a half-written file.
bool writeJsonFile(const char* path, const JsonDocument& doc);

}  // namespace bumblebxx
