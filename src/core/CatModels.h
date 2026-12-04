#pragma once

#include <cstddef>
#include <cstdint>
#include <string_view>

namespace bumblebxx {

// Kenwood, Elecraft and Yaesu (ASCII CAT generation) HF rigs the serial source and the serial bridge know.
// Facts and their sources: .claude/context/knowledge/cat.md and the command references in docs/cat/. Stored in
// settings.json by key; append new models, never reuse a key.
enum class CatModelId : uint8_t {
  Ts480, Ts590s, Ts590sg, Ts890s, Ts990s,
  K3, K3s, K4, Kx2, Kx3,
  Ft710, Ft891, Ft991, Ftdx10, Ftdx101d, Ftdx101mp,
};

enum class CatFamily : uint8_t { Kenwood, Elecraft, Yaesu };

// How the rig's state is read.
enum class CatDialect : uint8_t {
  // FA/FB (11 digits) + IF: TX at [28], mode at [29], RX VFO at [30], split at [32] (Kenwood, Elecraft).
  KenwoodIf,
  // TS-990S: FA = Main band, FB = Sub band, CB (operating band), TB (TX band), OM0/OM1 (mode per band).
  // Its IF has no TX state ("Always 0") and no read command for TX is documented: transmit state unknown.
  Ts990,
  // FA/FB (9 digits), MD0 (+ MD1 on rigs with a SUB band), TX (TX state), FT (TX band, where available).
  Yaesu,
};

// Mode code tables (one character per mode, from the command references).
enum class CatModeTable : uint8_t {
  Kenwood,   // TS-480/TS-590 MD: 1 LSB .. 9 FSK-R
  Ts890,     // TS-890S OM: adds A PSK .. F AM-D
  Ts990,     // TS-990S OM: adds A PSK .. N AM-D3
  Elecraft,  // K3/K4 MD: 6 DATA, 7 CW-REV, 9 DATA-REV
  Yaesu,         // FTDX10, FT-710 MD0: 1 LSB .. E PSK, F DATA-FM-N
  YaesuFtdx101,  // as Yaesu, E = PKT
  YaesuFt991,    // FT-991A: E = C4FM, no F
  YaesuFt891,    // no CAT reference: Hamlib newcat_mode_conv 1..D only
};

// Antenna read command and answer layout (Hamlib kenwood_get_ant, newcat; command references).
enum class CatAntennaQuery : uint8_t {
  None,
  An,     // "AN;" -> "ANn;" (TS-480, Elecraft)
  Ts590,  // "AN;" -> "ANnxy;" (5 characters, antenna at [2])
  Ts890,  // "AN;" -> "ANnxyz;" (6 characters, antenna at [2])
  Ts990,  // "AN0;" -> "AN0bnxy;" (7 characters, antenna at [4])
  Yaesu,  // "AN0;" -> "AN0n0;" (FTDX101: antenna at [3])
};

struct CatModel {
  CatModelId id;
  const char* key;   // settings.json / REST value, e.g. "ftdx10"
  const char* name;  // shown in the UI
  CatFamily family;
  CatDialect dialect;
  CatModeTable modes;
  CatAntennaQuery antennaQuery;
  uint8_t antennas;  // ANT1..ANTn the antenna answer can report; 0 = not read
  bool subMode;      // Yaesu: MD1 reads the SUB band mode
  bool txBandQuery;  // Yaesu: FT reads the transmitting band (not on FT-891)
  bool readsTransmit;
  // Serial defaults from Hamlib caps: stop bits and highest baud rate; hardware handshake (RTS/CTS) listed there.
  uint8_t stopBits;
  uint32_t maxBaud;
  bool hardwareHandshake;
  // Where the rig menu switches the RTS handshake off (from its CAT reference), or nullptr when not documented.
  const char* handshakeMenu;
};

size_t catModelCount();
const CatModel& catModelAt(size_t index);
const CatModel& catModel(CatModelId id);
// nullptr for an unknown key.
const CatModel* findCatModel(std::string_view key);
const char* catFamilyKey(CatFamily family);

}  // namespace bumblebxx
