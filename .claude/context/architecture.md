# Bumblebee architecture (hand-written; types and methods: see code-index.md)

FlexRadio frequency watcher on a WT32-ETH01. It follows the slices of a FlexRadio (SmartSDR TCP API), and when a
slice settles in a configured frequency range it calls HTTP URLs (relay boards etc.). Web UI + USB setup page.

## Data flow

```
FlexRadioSource (TCP, FlexProtocol parses lines)          radio/
  -> IRadioListener::onRadioStateChanged(RadioState)
RadioRuleBridge  -> RuleEngine.onFrequency/onSliceLost/onSourceLost/setTransmitting      app/ -> core/
RuleEngine (debounce 500 ms, per slice) -> IUrlTrigger::switchTo(SwitchJob)               core/
HttpUrlTrigger + SwitchSequencer: OFF url of the active rule, then ON url (HTTP GET)       net/ + core/
  -> FireHistory (RAM, last results per URL), IFireLog
```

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

LittleFS: `/settings.json` (`Settings`: hostname, network, auth user/password, flex host/port, hotSwitchProtect) and
`/rules.json` (rules + placeholders, format in `config/RuleJson.cpp`). Validation: `SettingsValidator`,
`RuleValidator`, `Placeholder`. Factory reset deletes them (`PersistenceService`). Default login admin/bumblebee.

## Domain rules worth knowing

- Rule = frequency range + slice mask (bit 0 = slice A) + optional rx/tx antenna + ON url + OFF url.
  Ranges of rules sharing a slice must not overlap. Max sizes: see `constexpr k*` in code-index.md.
- URLs may contain `[name]` placeholders (case-insensitive), expanded by `RuleEngine::expandUrl` and mirrored in the UI.
- Hotswitch protect: while transmitting, a rule that settles becomes active without firing (and is not fired later).
- `IRadioSource::providesExactFrequency() == false` (e.g. BCD sources) -> rules are band + URL only. Only Flex exists
  today; TCI, CI-V and BCD are planned.
- Band plan: `core/BandPlan.cpp`.

## Web UI (web/index.html, one file, no build step except minify)

`tools/build_web.py` runs before every PlatformIO build: minifies `web/index.html`, gzips it into the generated
`src/web/IndexHtml.h` (never edit or read that file). Its JS minifier only strips indentation and whole-line comments.
UI talks to the firmware via the endpoints in `src/web/RestApi.cpp` and the `/ws` socket; the page falls back to polling
`/api/state` when the socket is down. Tests: see workflows.md.

## Hardware (WT32-ETH01)

Ethernet only (LAN8720, PHY address 1, power/oscillator enable GPIO16, MDC 23, MDIO 18, clock GPIO0 input);
WiFi and Bluetooth stay off. Constants live in `src/net/EthernetManager.cpp`. Board: `wt32-eth01`, arduino framework,
`platform = espressif32@6.11.0`, LittleFS.
