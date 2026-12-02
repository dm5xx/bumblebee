#pragma once

// Arduino.h must come first: mongoose.h pulls in lwIP's inet.h, whose INADDR_NONE macro
// breaks Arduino's IPAddress.h when that is parsed afterwards.
#include <Arduino.h>
#include <mongoose.h>
