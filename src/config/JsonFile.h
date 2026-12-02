#pragma once

#include <ArduinoJson.h>

namespace bumblebee {

bool readJsonFile(const char* path, JsonDocument& doc);
// Writes to a temporary file first and renames it, so a power loss never leaves a half-written file.
bool writeJsonFile(const char* path, const JsonDocument& doc);

}  // namespace bumblebee
