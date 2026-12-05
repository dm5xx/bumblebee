> superseded by ~/knowledge/proto/civ.md (2026-12-05); kept for history, do not extend.

# Icom CI-V protocol, CIVmasterLib, OM Power OM4000A (CI-V input)

source: Icom IC-9700 CI-V Reference Guide (https://www.rigpix.com/icom/ic9700_civ_v2.pdf, local `docs/icom-ic9700-civ-reference.md`,
markitdown, table layout partly mangled); https://plicht.de/ci-v/general-command-structure ; https://plicht.de/ci-v/civ-bus-adressing ;
https://github.com/WillyIoBrok/CIVmasterLib README ; OM4000A manual pp. 17-19 (manualshive.com/en/manual/om-power/om4000a/3895261)
version: IC-9700 guide v2; CIVmasterLib 1.01 (2022-05-05); OM4000A manual (no revision shown)
retrieved: 2026-12-03
license: CIVmasterLib "freeware for HAMs, released into the public domain" (DK8RW)
not covered: OM4000A poll vs. listen behaviour, which CI-V address/baud it expects per TCVR entry; IC-7300 command table.

## Frame (plicht.de, IC-9700 guide p. 3)
- `FE FE <to> <from> <cmd> [sub] [data] FD`. OK reply `FE FE <to> <from> FB FD`, NG reply `... FA FD`.
- Controller address `E0` by convention. `to = 00` = broadcast: rigs with "CI-V Transceive" ON send changes to 00.
- Commands 00 and 01 get no reply. Command without data = read, with data = set.
- One-wire bus: sender sees its own echo; mismatch = collision -> send jammer `FC FC FC FC FC`, retry after bus silence.
- Addresses 01..EF usable, FA..FF reserved. Defaults: IC-7300 0x94, IC-7610 0x98, IC-705 0xA4, IC-9700 0xA2, IC-7000 0x70.

## Commands (IC-9700 guide p. 4, formats p. 13)
- 00 send frequency (transceive), 01 send mode (transceive), 03 read frequency, 04 read mode, 05 set frequency, 06 set mode.
- Frequency data (00/03/05): 5 bytes BCD, least significant first: b1 = 10 Hz|1 Hz, b2 = 1 kHz|100 Hz, b3 = 100 kHz|10 kHz,
  b4 = 10 MHz|1 MHz, b5 = 1 GHz|100 MHz.
- Mode data (01/04/06): mode byte (00 LSB, 01 USB, 02 AM, 03 CW, 05 FM, 07 CW-R, 08 RTTY-R, 17 DV as listed) + filter byte
  (01 FIL1, 02 FIL2, 03 FIL3).

## Main/Sub and antenna (model specific)
- IC-9700 and IC-7610: `07 D0` select main band, `07 D1` select sub band, `07 B0` exchange; IC-7610 `07 D2` read main/sub selection.
- IC-9700 `25 00|01` read/set selected|unselected VFO frequency, `26 00|01` same for mode (IC-9700: sub band cannot be set).
- IC-7610 (reference manual p. 3, manualshive.com/en/manual/icom/ic-7610/4140935?page=4): `12 00` select/read ANT1,
  `12 01` ANT2 (data 00 = RX ANT OFF, 01 = RX ANT ON). `1A 05 0114` CI-V Output (for ANT) on/off. IC-9700 has no `12`.
- Which command yields the sub frequency/antenna differs per rig: decide when the real rig model is known.
- Not in any source read: the reply format of a `12` read. Firmware assumes `12 <00|01> [rx]` (unverified).
- IC-9700 `1C 00` read: data 00 = receive, 01 = transmit (guide, command table).

## HF model profiles (IC-7300 and newer + IC-7800, IC-7850/51), retrieved 2026-12-04
source: Hamlib rigs/icom/{ic7300,ic705,ic7610,ic7760,ic7800,ic785x,icom}.c, icom_defs.h at commit 1b47b605096c (github.com/Hamlib/Hamlib,
LGPL: facts only, no code taken); Icom IC-7300 full manual CI-V command table pp. 19-3..19-7 (manualslib.com/manual/1106166, p. 156/160);
plicht.de address table. not covered: Icom originals for IC-7610/7760/7800/785x/705/7300MK2 command tables (only Hamlib).

| Model | Default addr | Receivers | Antennas (cmd 12) | Baud (Hamlib min-max) | 25/26 |
| --- | --- | --- | --- | --- | --- |
| IC-7300 | 0x94 (Hamlib, plicht) | VFO A/B | 1, no `12` in Icom table | 4800-115200 | yes (Icom table) |
| IC-7300MK2 | 0xB6 (Hamlib; status BETA) | VFO A/B | 1 | 4800-115200 | yes |
| IC-705 | 0xA4 (Hamlib, plicht) | VFO A/B | 1 | 4800-19200 | yes |
| IC-7610 | 0x98 | Main/Sub | 2 (ant_count 2, antack_len 2) | 300-115200 | yes |
| IC-7760 | 0xB2 (Hamlib; status ALPHA) | Main/Sub | 4 (ant_count 4, antack_len 3) | 4800-19200 | yes |
| IC-7800 | 0x6A (Hamlib, plicht) | Main/Sub | 4: Icom manual p. 14-3 lists `12 00..03 + RX ANT` = ANT1..ANT4 (manualshive.com/en/manual/icom/ic-7800/4148585?page=182); Hamlib itself is inconsistent (IC7800_ANTS ANT1-4 vs ant_count 3) | 300-19200 | only "possibly" (firmware dependent) |
| IC-7850/51 | 0x8E (Hamlib, plicht) | Main/Sub | 4 (ant_count 4, antack_len 3) | 300-19200 | yes |

- IC-7300 (Icom table): `07 00/01` VFO A/B (no D0/D1), `1C 00` read RX(00)/TX(01), `1C 03` read TX frequency, `25`/`26` selected/
  unselected VFO frequency/mode. No `12`.
- `07 D2` read Main/Sub selection, reply `07 D2 <00=Main | else Sub>` (Hamlib icom_get_vfo): IC-7600 fw 2.0+, IC-7610,
  IC-7800 fw 3.1+, IC-785x; IC-7760 refuses commands in standby (Hamlib comment). `07 D0`/`D1` select Main/Sub.
- `12` read reply (Hamlib icom_get_ant): `12 <ant 00..03> [rx-ant option]`, 2 or 3 bytes after the frame header -> confirms the
  firmware's assumed format; antenna index 0..3 = ANT1..ANT4.
- OM4000A (manual p. 17/18): TCVR list only by brand ("ICOM"); accepts "frequency information in ICOM format"; no model or
  address named -> any of the above as emulated rig; baud must match.

## CIVmasterLib
- Master (controller) side only: `CIV` (raw read/write frames) + `ICradio` (polls freq, mode, filter of one radio).
  The client/rig-emulation part was removed in this version -> not usable for answering polls as a fake rig.
- ESP32: uses HardwareSerial2 or BluetoothSerial (pin choice inside lib: check before use).

## OM4000A CI-V input
- Accepts frequency "in ICOM format through the CI-V output" of third-party devices (e.g. MicroHAM) -> bridge use case is supported.
- Menu: CHOOSE TCVR (ICOM, ...), BAUD RATE must match the rig. "COMMUNICATION LOST" if no data -> MANUAL mode still works.
- OM2000A+ manual (sibling): CI-V on a 3.5 mm mono jack; "set other address" lets you enter an Icom address + baud.
