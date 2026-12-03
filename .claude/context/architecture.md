# Bumblebxx architecture (hand-written; types and methods: see code-index.md)

Frequency watcher on a WT32-ETH01. It follows one radio source (FlexRadio slices over the SmartSDR TCP API, or an
Icom rig over CI-V), and when a slice/VFO settles in a configured frequency range it calls HTTP URLs (relay boards
etc.). Bridge mode re-sends the source's TX frequency over CI-V as an Icom rig (e.g. for an OM Power PA).
Web UI + USB setup page. Roadmap and user decisions: roadmap.md; CI-V protocol facts: knowledge/civ.md.

## Data flow

```
RadioHub (app/): all sources added, ONE active (settings.source); only it gets begin()/loop()
FlexRadioSource (TCP, FlexProtocol)  |  CivRadioSource (CivRigClient over ICivPort)    radio/ + core/
  -> IRadioListener::onRadioStateChanged(RadioState)
RadioRuleBridge(source): slice i -> channel block.first+i
  -> RuleEngine.onFrequency/onChannelLost/onSourceLost(source)/setTransmitting(source)    app/ -> core/
RuleEngine (debounce 500 ms, per channel) -> IUrlTrigger::switchTo(SwitchJob{.., source})  core/
HttpUrlTrigger + SwitchSequencer: OFF url of the rule that is on, then ON url              net/ + core/
  -> FireHistory (RAM, last results per URL), IFireLog
CivBridge (app/): active source's TX slice -> CivRigEmulator (core/) -> ICivPort: transceive 00/01 on change
  and every intervalS, answers 03/04 polls to its address. Blocked while CI-V is the source (one CI-V port).
```

## Sources and channels (one active source, decided 2026-12-03)

- `core/Channels.h`: `SourceId {Flex, Civ}` + `kChannelBlocks`: Flex = channels 0-3 (slices A-D), CI-V = 4-5
  ("Main", "Sub"). `Rule::channelMask` (JSON key still `"sliceMask"`) addresses channels; `validateRules` allows only
  `RadioHub::ruleChannels()` (the active source's block). Blocks are persisted bit positions: append new sources.
- One rule set. Switching the source (POST /api/connection with another `source`) clears the rules, saves and reboots.
  Backups carry `source`; restoring a backup of another source is refused (no `source` = flex).
- UI wording per source comes from `writeSourceView()`: `channelWord` ("Slice"/"VFO"), `antennaMode` ("rxtx"/"single").
  CI-V has one antenna (ANT1/ANT2), stored in a rule as rxAnt = txAnt.
- CI-V: `CivRigClient` polls 03, 04, 25 01, 26 01, 12, 1C 00 round robin (pollMs) and takes transceive frames; a
  query answered NG or missed 3x while the rig answers others is dropped until the link is lost (3 s silence).
  It rebuilds its `RadioState` only after a frame, timeout or reset (`dirty_`), so idle `loop()` passes stay cheap.
  Sub/antenna/TX commands are model specific; the 12 read reply format is an assumption (see knowledge/civ.md).
- CI-V hardware: none yet (`civHardware = nullptr` in main.cpp, link stays disconnected). Planned UART with
  opto-coupler/level shifter on free WT32-ETH01 pins (UART0 = USB setup port); pins to be chosen from the datasheet.
- Adding a source (Serial CAT, BCD): enum entry + block in Channels.h, an `IRadioSource`, `radios.add(...)`, settings
  section + validator, `sourceKey`/`parseSourceKey`, `writeSourceView`, Connect form, mocks (`fw.channels`) and tests.

## Simulation (build flag, decided 2026-12-03)

- `env:wt32_eth01_sim` sets `-DBUMBLEBXX_SIMULATION=1`. Everything in `src/sim/` is inside `#if BUMBLEBXX_SIMULATION`;
  the normal build contains no simulation code (checked: 0 symbols, no `/api/sim` string).
- `Simulation` swaps the ports of CivRadioSource and CivBridge (`ICivPortUser::setPort`) between hardware and
  `VirtualIcomRig` / `VirtualPa` (both echo like the one-wire bus). Scenarios: bands, tune, vfo, antenna, mode, ptt,
  linkloss, random. RAM only, off after reboot. `/api/sim` (SimulationApi) is registered only in that build.
- UI: simulation parts of web/index.html sit between `<!--sim-->`/`<!--/sim-->` and `//sim:begin`/`//sim:end`;
  `tools/web_variant.py` strips them unless the env's build_flags define the flag (used by build_web.py and tests).

UI side: `HttpServer` (port 80, Basic auth on every route, serves gzipped UI on `/`) + `RestApi` (`/api/*`) +
`LiveStatePublisher` (WebSocket `/ws`, pushes `StateJsonBuilder` JSON on change, check every 200 ms).
USB side: `SerialConfigService` (line-based JSON at 115200 baud) for `tools/serial-config.html`.

## Runtime model

- Single-threaded: everything runs from `loop()` in main.cpp (order matters little, each part is non-blocking).
  No own RTOS tasks. One shared Mongoose manager (`NetworkServices::manager()`) serves HTTP server, WebSocket,
  Flex TCP connection and URL calls. Never block in a handler.
- Request handlers must not write flash: they call `ISaveScheduler::request*Save()`; `PersistenceService::loop()`
  writes later. Reboots go through `SystemControl::scheduleReboot()` (done in loop so replies still go out).
- `HealthMonitor` reboots when the heap stays critically low; `CpuMonitor` measures core load via idle tasks.

## Persistence

LittleFS: `/settings.json` (`Settings`: hostname, network, auth user/password, source, flex host/port, civ
{rigAddress, controllerAddress, baud, pollMs}, bridge {enabled, address, baud, intervalS}, hotSwitchProtect) and
`/rules.json` (rules + placeholders, format in `config/RuleJson.cpp`). Validation: `SettingsValidator`,
`RuleValidator`, `Placeholder`. Factory reset deletes them (`PersistenceService`). Default login admin/bumblebxx.

## Domain rules worth knowing

- Rule = frequency range + channel mask (bit 0 = Flex slice A, bit 4 = CI-V Main) + optional rx/tx antenna + ON url + OFF url.
  Ranges of rules sharing a channel must not overlap. Max sizes: see `constexpr k*` in code-index.md.
- URLs may contain `[name]` placeholders (case-insensitive), expanded by `RuleEngine::expandUrl` and mirrored in the UI.
- Hotswitch protect: while a source transmits, a rule that settles on its channels becomes active without firing
  (and is not fired later).
- `IRadioSource::providesExactFrequency() == false` (e.g. BCD sources) -> rules on its channels are band + URL only.
  Flex and CI-V exist; Serial CAT (Yaesu) and BCD (older Yaesu) are next.
- Band plan: `core/BandPlan.cpp`.

## Web UI (web/index.html, one file, no build step except minify)

`tools/build_web.py` runs before every PlatformIO build: minifies `web/index.html`, gzips it into the generated
`src/web/IndexHtml.h` (never edit or read that file). Its JS minifier only strips indentation and whole-line comments.
UI talks to the firmware via the endpoints in `src/web/RestApi.cpp` and the `/ws` socket; the page falls back to polling
`/api/state` when the socket is down. Tests: see workflows.md.

## Hardware (WT32-ETH01)

Ethernet only (LAN8720, PHY address 1, power/oscillator enable GPIO16, MDC 23, MDIO 18, clock GPIO0 input);
WiFi and Bluetooth stay off: WiFi is never started; Bluetooth controller memory is returned to the heap by
`initArduino()` because no `bt*` function is linked (calling `btStop()` would prevent that). Constants live in `src/net/EthernetManager.cpp`. Board: `wt32-eth01`, arduino framework,
`platform = espressif32@6.11.0`, LittleFS. Own `partitions.csv` (decided 2026-12): one 3.75 MB factory app, **no OTA**
(updates over USB only), 128 KB LittleFS (label stays `spiffs`, the default of `LittleFS.begin()`), nvs, coredump kept.
Firmware uses 25 % of the app partition.
Measured 2026-12-03 (load test, sim firmware): free heap 263 KB after boot, 203-237 KB under load, largest block
110 KB steady; loop pass 36-52 ms under load, ~200 ms while settings/rules are written to LittleFS.
