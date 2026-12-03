# Roadmap and decisions (user, 2026-12-03)

Protocol facts: `knowledge/civ.md`. This file is intent; architecture.md describes what the code does today.

## Step 1 (done): FlexRadio source
Rules for 4 slices, UI is functionally fine as built. Future sources: CI-V (Icom, CIVmasterLib as reference),
Serial CAT (Yaesu), BCD (older Yaesu). Every source sits behind `IRadioSource` (SOLID: new source = new type).

## Step 2 (implemented 2026-12-03, see architecture.md): CI-V source (simulated, no hardware yet) + bridge mode
- **One active source** drives the URL sink. Chosen in the Connect card (Flex | CI-V, later Serial | BCD); source-specific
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

## End-to-end load test on the real device (decided 2026-12-03, implemented in web-tests/load/)
- Run 2026-12-03: short flex + civ runs passed on hardware (sim firmware). Soak run (flex, ~2 h): only once the
  complete firmware is done (user decision); it decides the heap-leak question.
- Separate, manually started suite (Node, in web-tests/), device IP + credentials as parameters; not part of `npm test`.
- Load sources, two runs: (1) fake FlexRadio TCP server on the PC (normal firmware), (2) simulation firmware with a
  CI-V scenario on the device.
- URL targets mixed: black hole (RFC 5737 192.0.2.x, timeouts) + local sink server on the PC (200, delay, error,
  connection drop; counts arrivals). Extra load: parallel WebSocket clients and REST requests.
- Observation: poll `GET /api/settings` (`system`: heap, min, largest block, fragmentation, cpu, maxLoopMs) every 1 s
  -> CSV + HTML report; pass/fail (no reboot, no heap decline over time).
- Device data: automatic backup before, restore after; CI-V and bridge settings saved separately (not in the backup).
- Duration: short run (~5 min) + soak run with selectable length.

## Open points
- CI-V hardware: interface circuit and UART pins (WT32-ETH01 datasheet); then a UART ICivPort replaces nullptr.
- Which real Icom model: decides the sub-frequency and antenna commands (model specific, see civ.md); the reply
  format of `12` (antenna read) is assumed, verify on the rig.
- OM4000A: poll vs. transceive unknown -> bridge does both. Which TCVR entry/address to set on the PA: test.
- Backup does not contain CI-V or bridge settings yet (only rules, placeholders, flex address, hotswitch protect).
