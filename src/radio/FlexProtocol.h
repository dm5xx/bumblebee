#pragma once

#include <cstdint>
#include <string_view>

#include "core/IRadioSource.h"

// Parsing helpers for the FlexRadio SmartSDR TCP API (port 4992).
// Lines from the radio:
//   V<version>                       protocol version, first line after connect
//   H<handle>                        client handle
//   R<seq>|<hex code>|<message>      response to "C<seq>|<command>"
//   S<handle>|<object> <key=value>…  status
//   M<code>|<text>                   message
// All functions work on views into the caller's line buffer and never allocate,
// except parseKeyValues, which copies into the InfoList.
namespace bumblebee {
namespace flex {

enum class LineType { Version, Handle, Response, Status, Message, Unknown };

LineType classify(std::string_view line);

struct Response {
  uint32_t sequence = 0;
  uint32_t code = 0;
  std::string_view message;  // valid as long as the line buffer
};

bool parseResponse(std::string_view line, Response& out);

// Returns the part after "S<handle>|".
bool statusBody(std::string_view line, std::string_view& body);

struct SliceUpdate {
  static constexpr size_t kModeLength = 15;
  static constexpr size_t kAntennaLength = 15;
  static constexpr size_t kAntennaListLength = 95;

  int index = -1;
  bool hasFrequency = false;
  uint32_t frequencyHz = 0;
  bool hasMode = false;
  char mode[kModeLength + 1] = {};
  bool hasRxAntenna = false;
  char rxAntenna[kAntennaLength + 1] = {};
  bool hasTxAntenna = false;
  char txAntenna[kAntennaLength + 1] = {};
  // Comma separated valid antennas, e.g. "ANT1,ANT2,RXA,RXB,XVTA".
  bool hasRxAntennaList = false;
  char rxAntennaList[kAntennaListLength + 1] = {};
  bool hasTxAntennaList = false;
  char txAntennaList[kAntennaListLength + 1] = {};
  char letter = 0;  // index_letter, sent by newer SmartSDR versions
  bool hasTx = false;
  bool tx = false;
  bool hasInUse = false;
  bool inUse = true;
};

// Parses "slice <n> key=value key=value …"; returns false for other objects.
bool parseSliceStatus(std::string_view body, SliceUpdate& out);

// Parses "interlock … state=<state> …" (needs "sub radio all"); returns false for other
// objects and interlock updates without a state. PTT_REQUESTED, TRANSMITTING and
// UNKEY_REQUESTED count as transmitting.
bool parseInterlockStatus(std::string_view body, bool& transmitting);

// Parses `key=value<sep>key="quoted value"…` as used by the "info" response.
void parseKeyValues(std::string_view text, char separator, InfoList& out);

}  // namespace flex
}  // namespace bumblebee
