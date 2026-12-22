# Bumblebxx architecture (hand-written; types and methods: see code-index.md)

Frequency watcher on a WT32-ETH01. It follows one radio source (FlexRadio slices over the SmartSDR TCP API, or an
Icom rig over CI-V), and when a slice/VFO settles in a configured frequency range it calls HTTP URLs (relay boards
etc.). Bridge mode re-sends the source's TX frequency over CI-V as an Icom rig (e.g. for an OM Power PA).
Web UI + USB setup page. Roadmap and user decisions: roadmap.md; protocol facts: ~/knowledge/proto/{civ,cat,flexradio-smartsdr-api}.md.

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
CivBridge (app/, thin: blocked reason + RadioHub value) -> core/CivBridgeEngine (port, CivRigEmulator, RigOverride,
  BridgeSchedule, counters; native tests) -> ICivPort: transceive 00/01 on change
  and every intervalS, answers 03/04 polls to its address. Blocked while CI-V is the source (one CI-V port).
  URL command GET /api/bridge/set?band=20m|hz=..|mhz=..[&mode=USB] (NO login, user decision 2026-12-04, e.g. to
  switch an OM4000A from other devices): core/BridgeCommand parses it (band = centre rounded down to kHz), RigOverride
  makes it win until the source's value (frequency/mode/TX slice) changes. It goes to every running bridge (reply
  `bridges: [civ, serial]`); 409 only when none runs. RigValue carries the mode NAME (txSliceValue()); each bridge maps
  it to its own code or sends no mode (URL accepts names known to CI-V or any CAT table). bridgeModeName(): every
  RTTY variant (RTTY-R, FSK, FSK-R, RTTY-L/U, RTTY-LSB/USB) is "RTTY" (user decision 2026-12-04); CAT alias RTTY ->
  FSK / RTTY-L / RTTY-LSB / RTTY, Elecraft none.
CatBridge (app/, thin) -> core/CatBridgeEngine: same TX slice value -> CatRigEmulator (settings.serialBridge.model, default FTDX10) -> ICatPort:
  FA + mode on change and every intervalS, answers reads. Runs in parallel to CivBridge; blocked while serial CAT is
  the source (shares `catHardware` with CatRadioSource). REST GET/POST /api/serial-bridge.
```

UDP status beacon (user decisions 2026-12-05): `net/UdpBeacon` (loop) -> core/UdpBeacon (`beaconFingerprint`,
`BeaconScheduler`, `beaconSourceTag`; native tests) -> one Mongoose UDP socket to settings.beacon address:port
(default 255.255.255.255:14555), open only while the beacon is on. Off by default; off = nothing is sent. On: a packet
when the fingerprint changed and then stayed unchanged for cooldownS (default 2 s, every change restarts the wait,
switching on counts as a change), otherwise heartbeatS (default 60 s) after the last packet (or after switching on); the heartbeat
also fires while the status keeps changing faster than the cool-down (user decision 2026-12-05). JSON with the /api/state
field names: `{"src":"flex118","hostname":"bbxx","ptt":false,"slices":[{"name":"A","frequencyHz":..,"mode":"USB","band":"20m",
"rxAnt":"ANT1","txAnt":"ANT1","tx":true}]}`; src/hostname/name/frequencyHz/mode always, band / rxAnt+txAnt / tx+ptt by
checkbox (default off); slices only while the radio is connected. src = flex<last octet of the connected radio's IP,
before that of settings.flex.host> | civ<own IP octet> | ser<own IP octet>. PTT counts as a change only with
`pttIsChange` (default off). GET/POST /api/beacon (web/BeaconApi, live, no reboot); live state `beacon {enabled,
sent}` -> neon blue dot (#1f51ff) right of "live" in the header, hidden while off, 1 s on per packet. lwIP here has
IP_SOF_BROADCAST=0, so no SO_BROADCAST is needed. Sockets: +1 (about 15 of 16 at most).

## Sources and channels (one active source, decided 2026-12-03)

- `core/Channels.h`: `SourceId {Flex, Civ, Cat, Logger}` + `kChannelBlocks`: Flex = channels 0-3 (slices A-D), CI-V = 4-5
  ("Main", "Sub"), Serial CAT = 6-7 ("A", "B"; key "serial"), Logger = 8-13 ("1-R1", "1-R2", "1-TX", "2-R1", "2-R2",
  "2-TX"; key "logger"; 14 of 16 mask bits used). `RadioState::slices` has `kStateChannels` = 6 entries (the largest
  block; static_assert `blocksFitState`). `RestartMemo::kMagic` changes with the channel count. `Rule::channelMask` (JSON key still `"sliceMask"`) addresses channels; `validateRules` allows only
  `RadioHub::ruleChannels()` (the active source's block). Blocks are persisted bit positions: append new sources.
- Memory (user decision 2026-12-05): only the configured source exists. `app/ActiveSource` creates it once in
  setup() on the heap (Flex ~1.5 KB line buffer, CI-V/CAT less) and is the Flex `INetworkEndpoint` (a new Flex address
  only reaches a Flex source that exists). RadioHub gets just that one source. CivBridge/CatBridge are thin shells;
  their engine is created in `begin()` only when enabled at boot and the port is not the source's, so switching a
  bridge on or off (POST /api/bridge, /api/serial-bridge) saves and reboots (`reboot: true`; status "restart
  pending" until then). Other bridge settings apply live. Static RAM 51432 -> 46464 bytes (2026-12-05).
  A/B on hardware (sim firmware, Flex source, bridges off, idle, uptime 124-136 s, 2026-12-05): dc68f78 free heap
  ~259660 / min 257560 -> 641356e ~263950 / min 262024 (+~4.3 KB free, +4.5 KB min); largest block 110580 in both;
  loop stack free at the lowest ~5050 of 8192 bytes. (Those heap figures are still ESP.getFreeHeap(), see below.)
- Heap figures (since 2026-12-05) count only what malloc/new can use: `HealthMonitor::freeHeap/largestFreeBlock/
  minFreeHeap` = heap_caps_*(MALLOC_CAP_8BIT). ESP.getFreeHeap() (MALLOC_CAP_INTERNAL) also counts ~52 KB of
  32-bit-only IRAM (measured idle: 266492 vs 213980), so HeapGuard thresholds would have fired too late. Regions
  measured with heap_caps_print_heap_info: 0x3FFE4350 113840 B (largest block 110580 lives here), 0x3FFC9AE0
  91424 B, 0x3FFE0440 15072 B, six small regions full. `heapOutsideLargestBlock` (was heapFragmentation) is
  structural (separate regions), never 0: watch its trend only.
- One rule set. Switching the source (POST /api/connection with another `source`) clears the rules, saves and reboots.
  Backups carry `source`; restoring a backup of another source is refused (no `source` = flex).
- UI wording per source comes from `writeSourceView()`: `channelWord` ("Slice"/"VFO"), `antennaMode` ("rxtx"/"single").
  CI-V has one antenna (ANT1..ANTn of the model), stored in a rule as rxAnt = txAnt.
- CI-V rig model (`core/CivModels`, settings `civ.model`/`bridge.model` by key, default `generic`): presets the
  address in the UI and sets the command set via `CivLinkConfig{mainSub, antennas}`. Main/Sub rigs (7610, 7760, 7800,
  785x) poll 07 D2 and expose the physical Main/Sub (swapped when D2 says sub is selected); VFO A/B rigs and generic
  have only channel Main (`IRadioSource::channelCount` -> `RadioHub::ruleChannelCount`). POST /api/connection refuses
  a model without Sub while rules use Sub; the UI reloads the rules after a model change.
- CI-V: `CivRigClient` polls 03, 04, [07 D2, 25 01, 26 01 if mainSub], [12 if antennas], 1C 00 round robin (pollMs) and takes transceive frames; a
  query answered NG or missed 3x while the rig answers others is dropped until the link is lost (3 s silence).
  It rebuilds its `RadioState` only after a frame, timeout or reset (`dirty_`), so idle `loop()` passes stay cheap.
  TX is always Main (split on Main/Sub rigs not handled; 1C 03 unused). Model facts: ~/knowledge/proto/civ.md.
- CI-V hardware: none yet (`civHardware = nullptr` in main.cpp, link stays disconnected). Planned UART with
  opto-coupler/level shifter on free WT32-ETH01 pins (UART0 = USB setup port); pins to be chosen from the datasheet
  (avoid IO12 = MTDI strapping, care with IO2/5/15; IO35/36/39 input only, external pull-up; pass RX/TX pins
  explicitly: ~/knowledge/hw/esp32-soc.md, hw/wt32-eth01.md).
- UART constraint for the CI-V/CAT ports: the core's UART ISR is not in IRAM (`CONFIG_UART_ISR_IN_IRAM` unset in
  core 2.0.17), so during every flash write/erase (settings/rules save, OTA chunks) only the 128-byte hardware FIFO
  buffers (~67 ms at 19200 baud, ~11 ms at 115200). Frames can be lost during an OTA update; size RX buffers
  (`setRxBufferSize` before `begin`) for the longest loop pass (~200 ms while LittleFS writes).
- Serial CAT (step 3, roadmap.md; phases 1-2 done = core + source "serial"): `core/CatModels` (16 Kenwood/Elecraft/Yaesu
  profiles: dialect KenwoodIf | Ts990 | Yaesu, mode table, antenna query, serial defaults), `core/CatProtocol` (';'
  message parser, mode tables, frequency format), `core/CatRigClient` (round-robin polling + optional auto information,
  slice 0 = VFO A/Main, 1 = VFO B/Sub), `core/CatRigEmulator` (bridge side), port `core/ICatPort` (no echo).
  TS-990S transmit state is not readable (no documented read command): hotswitch protect cannot work there.
  `radio/CatRadioSource` (IRadioSource + ICatPortUser, reads `settings.cat` every pass); `catHardware = nullptr` in
  main.cpp until the UART pins are chosen. Settings JSON object `"serial"` {model, baud, stopBits, pollMs, autoInfo},
  defaults FTDX10 / 9600 / 8N2 / 200 ms / AI off; `validateCat` checks baud <= model maxBaud. `GET /api/connection`
  adds `serial` + `serialModels` (writeCatModels); the CI-V bridge stays allowed with source Serial.
- Contest logger source (step 4, roadmap.md, 2026-12-22): `core/LoggerPacket` parses N1MM-compatible `<RadioInfo>`
  (N1MM, DXLog `Station`/`StationType`, OpsLog without `app`; tag scan, no DOM, max 2048 B; TXFreq else Freq in 10 Hz;
  RadioNr 0/missing refused). `core/LoggerStations`: 2 slots, id = StationName/Station, else "ip a.b.c.d"; a free slot
  learns the next unknown station (LoggerSource copies it into `settings.logger.stations` + save), a slot id from
  another IP within 30 s is refused, up to 6 stations heard are listed. Channels per slot: R1, R2, TX (= the radio
  `ActiveRadioNr` names, else the packet's own); antenna = `Antenna` number as text (single). Silence switches
  nothing (no channel lost; only the age shows). `radio/LoggerSource`: Mongoose `udp://0.0.0.0:<port>` (default
  12060; one datagram per poll, lwIP mbox 6), reopens live on a port change, 5 s retry; `transmitting` always false,
  so hotswitch protect does nothing. Settings `"logger"` {port, station1, station2}; `/api/connection` `logger`
  {port, stations[2]} applied live; `/api/state` `radio.stations` (slots first, then heard with slot 0, refused) only
  with this source. Not tested against a real N1MM/DXLog/OpsLog or on hardware yet; tools/flexsim sends the packets.
- Run/S&P and role (logger only): `core/ChannelTags` {RunState run, role (R, M, R1, R2, R+)} on every SliceState;
  RuleEngine re-evaluates when tags change. Rule conditions `run` ("", "run", "sp") and `role`; RuleValidator refuses
  them on non-logger channels, and lets ranges overlap when `Rule::excludes` (Run vs S&P, or two different
  non-empty roles). `writeSourceView` sends `tagConditions`; RestartMemo fingerprint includes run/role.
- Adding a source (Serial CAT, BCD): enum entry + block in Channels.h, an `IRadioSource`, `radios.add(...)`, settings
  section + validator, `sourceKey`/`parseSourceKey`, `writeSourceView`, Connect form, mocks (`fw.channels`) and tests.

## Simulation (build flag, decided 2026-12-03)

- `env:wt32_eth01_sim` sets `-DBUMBLEBXX_SIMULATION=1`. Everything in `src/sim/` is inside `#if BUMBLEBXX_SIMULATION`;
  the normal build contains no simulation code (checked: 0 symbols, no `/api/sim` string).
- `Simulation` swaps the ports of CivRadioSource and CivBridge (`ICivPortUser::setPort`) between hardware and
  `VirtualIcomRig` / `VirtualPa` (both echo like the one-wire bus), and of CatRadioSource and CatBridge between
  `catHardware` and `VirtualCatRig` (model = settings.cat.model, answers every read CatRigClient sends, AI0/1/2 ->
  IF or FA+mode on change, no echo) / `VirtualCatPa` (takes FA/mode/IF, polls FA and the mode read). Scenarios drive
  the Icom rig; `mirrorToCat()` copies main/sub -> VFO A/B, mode name, antenna step, PTT, silence to the CAT rig.
  `sim/VirtualCatRig.cpp` is also built in env:native (`-DBUMBLEBXX_SIMULATION=1`): round trip with all 16 models. Scenarios: bands, tune, vfo, antenna, mode, ptt,
  linkloss, random. RAM only, off after reboot. `/api/sim` (SimulationApi) is registered only in that build. `POST /api/sim-restart` forces
  HeapGuard critical (`HeapGuard::forceCritical`) to run the real planned low-memory restart (button + load/restart.js).
- Simulation ruleset (UI only, sim build): Settings > Simulation generates one rule per band (`bands` of /api/rules)
  for all channels of the active source, ON/OFF `[sim]/<band>/on|off`, placeholder `[sim]` = URL sink of tools/flexsim
  (`http://<PC-IP>:14990`, prefilled from an existing [sim] or the Flex host), into the Rules editor (Save rules applies).
  New fires whose URL starts with [sim] are logged to the browser console (`[Bumblebxx simulation] ...`); the sim block
  wraps `showFires`.
- UI: simulation parts of web/index.html sit between `<!--sim-->`/`<!--/sim-->` and `//sim:begin`/`//sim:end`;
  `tools/web_variant.py` strips them unless the env's build_flags define the flag (used by build_web.py and tests).

UI side: `HttpServer` (port 80, Basic auth on every route except `onPublic` ones = only GET /api/bridge/set, checked
by contract test; serves gzipped UI on `/`) + `RestApi` (state, rules, fires, backup, device settings),
`ConnectionApi` (/api/connection), `BridgeApi` (/api/bridge, /api/serial-bridge, /api/bridge/set); all register through
`web/JsonRoutes` (POST body limit 20 KB + JSON parse) +
`LiveStatePublisher` (WebSocket `/ws`, pushes `StateJsonBuilder` JSON on change, check every 200 ms).
Connection hygiene (`core/ConnectionPolicy`, applied in HttpServer on MG_EV_POLL, last traffic time in
`mg_connection::data`): HTTP idle 30 s -> closed; any connection whose peer takes no data for 15 s -> closed
(dead browsers would otherwise hold the 8 connection slots / 3 live slots until reboot). The UI reconnects.
USB side: `SerialConfigService` (line-based JSON at 115200 baud) for `tools/serial-config.html`.

## Runtime model

- Loop watchdog: `enableLoopWDT()` at the end of setup(); the task WDT (5 s, panic -> reset) would otherwise only
  watch CPU0's idle task, while loop() runs on CPU1. A reset by it before FirmwareValidation confirms a new image
  rolls the update back. The lowest free loop-task stack (`HealthMonitor::loopStackFree`, of 8192 B) is in the
  60 s status log and in GET /api/settings (`loopStackFree`, Settings > Device "Loop stack").
- Single-threaded: everything runs from `loop()` in main.cpp (order matters little, each part is non-blocking).
  No own RTOS tasks. One shared Mongoose manager (`NetworkServices::manager()`) serves HTTP server, WebSocket,
  Flex TCP connection and URL calls. Never block in a handler.
- Request handlers must not write flash: they call `ISaveScheduler::request*Save()`; `PersistenceService::loop()`
  writes later. Reboots go through `SystemControl::scheduleReboot()` (done in loop so replies still go out).
- Low heap (user decision 2026-12-04, `core/HeapGuard`, driven by `HealthMonitor` every 1 s, free AND largest block):
  stage 1 shedding (< 40 KB free or < 16 KB block; back at >= 48/20 KB): live push max 1/s and no new /ws (page
  polls), HTTP idle timeout 5 s, POST bodies > 1 KB answer 503 (`IHealthStatus` into HttpServer, LiveStatePublisher).
  Stage 2 (< 16 KB free or < 8 KB block for 5 s): restart at a quiet moment (`app/QuietCheck`: no TX, no URL call,
  no rule in debounce, nothing to save), at the latest after 45 s. `app/LowMemoryRestart` writes `core/RestartMemo`
  (active rule per channel + SwitchSequencer's on-rule per source, rules fingerprint, checksum) into RTC_NOINIT
  memory (0x5000xxxx); at boot (ESP_RST_SW + valid memo + same rules) `RuleEngine::resumeActive` takes the rule
  back without firing if the channel's first frequency within 120 s is in it, and the trigger `assumeOn`s the
  switched-on rule (OFF still comes before the next ON). State `lowMemoryRestart` -> one-time UI notice per boot
  (localStorage, boot = now - uptime +-120 s); resetReason "low memory (planned restart)". No preventive restart
  (waits for the soak test). `CpuMonitor` measures core load via idle tasks.
- Firmware update from the web UI (user decision 2026-12-04): `POST /api/update?offset=&size=` with a raw chunk
  (max 8 KB, `web/FirmwareUpdateApi`). `core/FirmwareUpload` checks and buffers the chunk in the handler (in order,
  offset 0 starts over, first byte 0xE9, size <= update slot; the 8 KB chunk buffer is allocated at offset 0 and
  freed on Done/Failed, 503 if the heap has no 8 KB) and writes it in `loop()` through `IFirmwareWriter`
  (`app/OtaFirmwareWriter`, Arduino `Update`); 503 = previous chunk not written yet, the page sends again. After
  the last chunk the image must contain `BUMBLEBXX-FIRMWARE:<version>:<variant>` (`app/FirmwareInfo`, scanned by
  `FirmwareMarkerScanner`, the bare marker constant is skipped), then reboot after 2 s. No data for 30 s = failed.
  `QuietCheck` counts a running upload as not quiet. Rollback: `verifyRollbackLater()` returns true, so a new
  image boots as PENDING_VERIFY; `app/FirmwareValidation` marks it valid after 60 s with Ethernet up and the web
  server listening. Any restart before that (crash, watchdog, also the planned low-memory restart or a reboot from
  the UI) makes the bootloader go back to the previous slot; `rolledBack` stays true until the next good update.
  While shedding (stage 1) chunks get 503 like every POST > 1 KB; the page retries up to 40 x 500 ms.

## Persistence

LittleFS: `/settings.json` (`Settings`: hostname (default `BUMBLEBXX_HOSTNAME` from platformio.ini, "bbxx";
set with the network settings in the web UI / USB page, saved value wins, reboot applies it), network, auth user/password, source, flex host/port, civ
{model, rigAddress, controllerAddress, baud, pollMs}, bridge {enabled, model, address, baud, intervalS}, serial {model, baud, stopBits,
pollMs, autoInfo}, serialBridge {enabled, model, baud, stopBits, intervalS}, logger {port, station1, station2}, hotSwitchProtect; one field list
`visitSettings()` in LittleFsSettingsRepository drives load and save: a new field = one line, keys never renamed) and
`/rules.json` (rules + placeholders, format in `config/RuleJson.cpp`). Validation: `SettingsValidator`,
`RuleValidator`, `Placeholder`. `readJsonFile` refuses files > 32 KB (`kMaxJsonFileSize`), rules.json with
more than kMaxRules entries is ignored before parsing the rules. Factory reset deletes them (`PersistenceService`). Default login admin/bumblebxx.

## Domain rules worth knowing

- Rule = frequency range + channel mask (bit 0 = Flex slice A, bit 4 = CI-V Main, bit 8 = logger 1-R1) + optional rx/tx
  antenna + optional run/role (logger) + ON url + OFF url.
  Ranges of rules sharing a channel must not overlap, unless their run/role conditions exclude each other. Max sizes: see `constexpr k*` in code-index.md.
- URLs may contain `[name]` placeholders (case-insensitive), expanded by `RuleEngine::expandUrl` and mirrored in the UI.
- Hotswitch protect: while a source transmits, a rule that settles on its channels becomes active without firing
  (and is not fired later).
- `IRadioSource::providesExactFrequency() == false` (e.g. BCD sources) -> rules on its channels are band + URL only.
  Flex, CI-V, Serial CAT and Contest logger exist; BCD (older Yaesu) is open.
- Band plan: `core/BandPlan.cpp`.

## Web UI (web/index.html, one file, no build step except minify)

`tools/build_web.py` runs before every PlatformIO build: minifies `web/index.html`, gzips it into the generated
`src/web/IndexHtml.h` (never edit or read that file). Its JS minifier only strips indentation and whole-line comments.
Ruleset (user term) = rules + placeholders. Rules card: "Save ruleset" downloads the editor state (only without
errors, unsaved edits included) as `bumblebxx-ruleset-<source>-<date>.json` = `{format:"bumblebxx-ruleset", version:1,
source, savedAt, placeholders, rules}` (rule fields as POST /api/rules); "Load ruleset" fills the editor only (Save
rules applies it); a ruleset of another source keeps frequencies/URLs, clears channels and antennas. Pure UI, no endpoint.
UI talks to the firmware via the endpoints in `src/web/{RestApi,ConnectionApi,BridgeApi}.cpp` and the `/ws` socket; the page falls back to polling
`/api/state` when the socket is down. Tests: see workflows.md.

## Hardware (WT32-ETH01)

Ethernet only (LAN8720, PHY address 1, power/oscillator enable GPIO16, MDC 23, MDIO 18, clock GPIO0 input);
WiFi and Bluetooth stay off: WiFi is never started; Bluetooth controller memory is returned to the heap by
`initArduino()` because no `bt*` function is linked (calling `btStop()` would prevent that). Constants live in `src/net/EthernetManager.cpp`. Board: `wt32-eth01`, arduino framework,
`platform = espressif32@6.11.0`, LittleFS. Own `partitions.csv` (OTA since 2026-12-04, same offsets as the core's
min_spiffs.csv): nvs 0x9000, otadata 0xE000, app0 0x10000 and app1 0x1F0000 (1.875 MB each), LittleFS 0x3D0000
(128 KB, label stays `spiffs`, the default of `LittleFS.begin()`), coredump 0x3F0000. nvs, LittleFS and coredump kept
their offsets from the former single-app layout, so the one USB flash to the OTA layout keeps settings and rules.
Firmware uses about 52 % of an app slot. Releases: `python tools/make_dist.py` -> `dist/` (checked in, see workflows.md).
Measured 2026-12-03 (load test, sim firmware): free heap 263 KB after boot, 203-237 KB under load, largest block
110 KB steady; loop pass 36-52 ms under load, ~200 ms while settings/rules are written to LittleFS.
