#pragma once

#include <cstddef>
#include <cstdint>
#include <string_view>

#include "core/ChannelTags.h"
#include "core/FixedString.h"

namespace bumblebxx {

// Largest datagram the logger source looks at; a RadioInfo packet is about 1 KB. Larger ones (contactinfo with many
// fields, spectrum data) are not RadioInfo and are dropped unread.
constexpr size_t kMaxLoggerPacket = 2048;
// N1MM limits StationName to 15 characters (NetBIOS); DXLog station IDs and OpsLog calls are short too.
constexpr size_t kMaxLoggerStationId = 31;

using LoggerStationId = FixedString<kMaxLoggerStationId>;

// The fields of one N1MM-format <RadioInfo> datagram that drive rules (N1MM Logger+, DXLog.net, OpsLog;
// ~/knowledge/proto/logger-udp-n1mm-dxlog.md).
struct LoggerRadioInfo {
  FixedString<15> app;       // "N1MM", "DXLog"; empty when not sent (OpsLog)
  LoggerStationId station;   // <StationName> (N1MM, OpsLog) or <Station> (DXLog); empty when not sent
  uint8_t radioNr = 0;       // <RadioNr>
  uint8_t activeRadioNr = 0; // <ActiveRadioNr>, the transmitting radio; 0 = not sent
  bool hasFrequency = false;
  uint32_t frequencyHz = 0;  // <TXFreq>, or <Freq> when TXFreq is missing or 0 (both in units of 10 Hz)
  FixedString<15> mode;      // <Mode>: CW, USB, LSB, RTTY, ...
  ChannelTags tags;          // <IsRunning>, <StationType> (DXLog)
  int16_t antenna = -1;      // <Antenna> 0-63; -1 = not sent
};

// Parses one datagram. False when it is not a complete <RadioInfo> message or has no valid <RadioNr>. Tags are
// found by name (case-insensitive) without an XML parser; values are trimmed, &amp; &lt; &gt; &quot; &apos; decoded.
// Booleans: True/true/1. A frequency of 0, empty or above 4.29 GHz counts as missing.
bool parseLoggerRadioInfo(std::string_view payload, LoggerRadioInfo& out);

}  // namespace bumblebxx
