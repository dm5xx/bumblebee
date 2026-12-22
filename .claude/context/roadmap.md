# Roadmap and decisions (user, 2026-12-03)

Protocol facts: `~/knowledge/proto/civ.md`, `cat.md`. This file is intent; architecture.md describes what the code does today.

## Step 1 (done): FlexRadio source
Rules for 4 slices, UI is functionally fine as built. Future sources: CI-V (Icom, CIVmasterLib as reference),
Serial CAT (Yaesu), BCD (older Yaesu). Every source sits behind `IRadioSource` (SOLID: new source = new type).

## Step 2 (implemented 2026-12-03, see architecture.md): CI-V source (simulated, no hardware yet) + bridge mode
- (Replaced by step 5: sources run in parallel, switching keeps the rules.) **One active source** drives the URL sink. Chosen in the Connect card (Flex | CI-V, later Serial | BCD); source-specific
  settings appear there. Replaces the earlier "sources in parallel, rule masks may span sources" decision.
- **One rule set.** Switching the active source clears the rules (after confirmation in the UI).
- Rules view follows the active source: Flex = slices A-D + rx/tx antenna; CI-V = Main/Sub (default Main) + antenna
  ANT1/ANT2 as rule condition. Status view shows CI-V frequency, mode, band, Main/Sub, antenna where Flex data is shown.
- CI-V settings (Connect): rig address hex (default 0x94), own address (default 0xE0), baud 4800..115200, poll interval ms.
  UART pins: later, from the datasheet, with the hardware.
- **Simulator** = build flag in platformio.ini (env wt32_eth01_sim). Without it no simulation code, UI or reachable
  test path is in the firmware. With it: a Settings card switches the simulation on/off and starts/stops a scenario
  (RAM only, off after reboot). A virtual Icom rig and PA sit behind the same byte port, so the real CI-V code runs.
- **Bridge mode** (new card): outputs the active source's frequency over CI-V; only allowed when the active source is
  not CI-V (one CI-V port). Flex: TX slice. Emulates an Icom rig: address (default 0x94) + baud configurable,
  sends 00/01 (to 00) on change and cyclically, and answers 03/04 polls to its address. Use case: OM Power OM4000A PA.

## Step 3 (decided 2026-12-04; phases 1-4 done: core, source, serial bridge, simulation; open: UART pins + hardware ports): Serial CAT source (simulated, no hardware yet) + serial bridge
- Hardware later: RX/TX pins of a free UART + TTL-RS232 converter, **TX/RX only** (no RTS/CTS). UART0 stays USB/log;
  2 free UARTs = one CI-V port, one serial port. Each port is source OR bridge: source Flex -> both bridges possible
  (two different devices, same frequency); source CI-V -> serial bridge only; source Serial -> CI-V bridge only.
- Rigs, as model profiles like CivModels (Hamlib STABLE): Kenwood TS-480, TS-590S, TS-590SG, TS-890S, TS-990S;
  Elecraft K3, K3S, K4, KX2, KX3; Yaesu FT-710, FT-891, FT-991(A), FTDX10, FTDX101D, FTDX101MP. Yaesu: only the ASCII
  CAT generation (no binary 5-byte CAT). Profile carries VFO A/B, antenna query where the rig reports it, mode codes,
  serial defaults, and a UI hint where Hamlib lists RTS/CTS (menu to switch it off, from the rig manual).
- Rule channels: VFO A / VFO B. Antenna as rule condition where the model reports it.
- Reading: polling and auto-information (AI), selectable. Connect settings: model, baud, data format/stop bits, poll ms.
- Serial bridge: like the CI-V bridge (send on change + cyclically, answer polls); protocol selectable
  Kenwood/Yaesu/Elecraft, **default Yaesu**. First use case OM4000A "TCVR" DB9 RS232 (manual p. 11/17/18: CHOOSE TCVR,
  BAUD RATE, Yaesu also STOP BIT; CI-V cable plugged in disables RS232). Which commands the PA sends: unknown, test.
- Serial bridge default emulated rig: Yaesu **FTDX10**. FT-891: Hamlib facts only (no CAT reference). Serial format
  default per model from Hamlib (Yaesu FT-891/991/FTDX10/FTDX101 8N2, others 8N1), changeable in the UI.
- Simulation like CI-V: one switch for both ports, virtual Kenwood/Yaesu/Elecraft rig (per model) behind the same byte
  port, same scenarios, simulated PA on the serial bridge.

## Step 4 (decided and implemented 2026-12-22; open: hardware test, real loggers): Contest logger source
- Loggers: **N1MM Logger+, DXLog.net, OpsLog** (N1MM-compatible RadioInfo over UDP). Not supported: Win-Test and
  Logger32 (dropped by the user), HAM OFFICE (sends no UDP). Facts: `~/knowledge/proto/logger-udp-n1mm-dxlog.md`,
  `logger-udp-wintest-logger32.md`, `opslog-station-control.md`.
- **Own source** like Flex/CI-V/Serial.
- **2 stations** x channels **Radio 1 / Radio 2 / TX**. Station = logger id (StationName / Station), else sender IP.
  Slots **learn + keep**: a free slot takes the next unknown station and stores it.
- **Run/S&P and role** (DXLog StationType) are rule conditions. Overlap allowed when the conditions exclude each other
  (Run vs S&P, or two different non-empty roles); antennas behave as before.
- **Silence**: switch nothing, only show the age.
- Open: hardware test (sim firmware, flexsim logger sender, unicast and subnet broadcast), test with a real N1MM /
  DXLog / OpsLog, DXLog SO2V ("Report SO2V as two radios"), multicast (not in v1).

## Step 5 (decided and implemented 2026-12-22; open: hardware and real programs): parallel sources, TCI, bridge source
- **All sources in parallel**, each with its own rules; each calls only its own OFF/ON, calls go out one after another, the
  last one wins. A rule belongs to exactly one source.
- **Everything can be switched off individually to save resources**: every source, every bridge, the beacon; also all
  sources at once. Off = not created (no RAM, socket, CPU). Rules of a source that is off are kept and rest.
- **TCI** as a new source (one connection): Hermes Lite 2 via Thetis/AetherSDR, SunSDR2 Pro via ExpertSDR3. Read only.
- **Bridges** follow a source chosen per bridge (e.g. TCI -> CI-V) and always run next to the rules, also without rules.
- CI-V stays simulated: UART and pins are a separate step.
- Open: test on the device (heap and sockets with Flex + logger + TCI), real Thetis + HL2, real ExpertSDR3 + SunSDR2 Pro.

## End-to-end load test on the real device (decided 2026-12-03, implemented in web-tests/load/)
- Run 2026-12-03: short flex + civ runs passed on hardware (sim firmware). Soak run (flex, ~2 h): only once the
  complete firmware is done (user decision); it decides the heap-leak question and whether a preventive restart
  (after X h uptime at a quiet moment) is needed (user decision 2026-12-04: wait for it).
- Separate, manually started suite (Node, in web-tests/), device IP + credentials as parameters; not part of `npm test`.
- Load sources, two runs: (1) fake FlexRadio TCP server on the PC (normal firmware), (2) simulation firmware with a
  CI-V scenario on the device.
- URL targets mixed: black hole (RFC 5737 192.0.2.x, timeouts) + local sink server on the PC (200, delay, error,
  connection drop; counts arrivals). Extra load: parallel WebSocket clients and REST requests.
- Observation: poll `GET /api/settings` (`system`: heap, min, largest block, heapOutsideLargestBlock, cpu, maxLoopMs) every 1 s
  -> CSV + HTML report; pass/fail (no reboot, no heap decline over time).
- Device data: automatic backup before, restore after; CI-V and bridge settings saved separately (not in the backup).
- Duration: short run (~5 min) + soak run with selectable length.

## Open points
- CI-V hardware: interface circuit and UART pins (WT32-ETH01 datasheet); then a UART ICivPort replaces nullptr.
- Icom model profiles done (CivModels). Open: TX on Main/Sub rigs in split (1C 03 unused, TX = Main); default baud
  per model not documented (only the address is preset); IC-7760 and IC-7300MK2 are ALPHA/BETA in Hamlib, verify on
  a rig; existing settings load as `generic` (no Sub/antenna polling until a model is chosen).
- OM4000A: poll vs. transceive unknown -> bridge does both. Which TCVR entry/address to set on the PA: test.
- Backup does not contain CI-V or bridge settings yet (only rules, placeholders, flex and TCI address, hotswitch protect).
