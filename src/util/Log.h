#pragma once

#include <Arduino.h>

// Log lines start with '#' so the serial config page can tell them apart from JSON replies.
#define BB_LOG(fmt, ...) Serial.printf("# " fmt "\n", ##__VA_ARGS__)
