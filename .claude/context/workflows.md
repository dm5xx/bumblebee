# Workflows and commands (read when building, testing or flashing)

| Task | Command | Notes |
|---|---|---|
| Build firmware | `pio run -s` | env `wt32_eth01` is the default; `build_web.py` regenerates `src/web/IndexHtml.h` |
| Build with simulation | `pio run -s -e wt32_eth01_sim` | adds `src/sim/` + simulation UI; normal build has neither |
| Page variant | `python tools/web_variant.py [--sim]` | prints web/index.html as a (simulation) firmware ships it |
| Flash | `pio run -t upload` | WT32-ETH01 has no USB-UART: needs an external adapter; upload_speed 460800 |
| Release files | `python tools/make_dist.py [--no-build]` | builds both envs, writes `dist/<normal|simulation>/bumblebxx-<version>-<variant>.bin` (UI update file) + `usb/` (bootloader 0x1000, partitions 0x8000, boot_app0 0xe000, firmware 0x10000), `dist/README.md`, `SHA256SUMS`; checks the marker; dist is checked in; version from `BUMBLEBXX_VERSION` in platformio.ini |
| Update over the network | Settings > Firmware update | or `POST /api/update?offset=&size=` raw chunks of `maxChunk`; specs `web-tests/tests/update.spec.js` |
| Serial monitor | `pio device monitor` | 115200, exception decoder enabled; interactive, do not run it from the assistant |
| Firmware unit tests | `pio test -e native` | host gcc: MSYS2 UCRT64 g++ 16.2 (`C:\msys64\ucrt64\bin`, in user PATH since 2026-12-03); ~12 s |
| UI tests | `cd web-tests && npm test` | Playwright + mocks, ~30 s, prints only failures (dot reporter) |
| One UI spec | `npx playwright test rules` | substring of the spec file name |
| Contract tests only | `npx playwright test contract` | mock vs firmware sources, ~5 s |
| Load test (real device) | `cd web-tests && npm run load -- --device <ip> --source flex\|civ --duration 5m` | changes the device and restores it; password via env `BUMBLEBXX_PASSWORD`; firewall + details: `web-tests/load/README.md`; results in `web-tests/load-results/` |
| Restart test (real device) | `cd web-tests && npm run restart-test -- --device <ip>` | ~3 min; normal reboot with every firmware, planned low-memory restart (`POST /api/sim-restart`) only with `wt32_eth01_sim`; checks stored data, no re-fire, OFF before ON; shared helpers in `load/common.js` |
| FlexRadio simulator | `tools/flexsim/flexsim.cmd` or `node tools/flexsim/flexsim.js [--no-open] [--gui-port 8099]` | 1-8 simulated radios on `<PC-IP>:14992..14999` + URL sink `<PC-IP>:14990` (target of the simulation ruleset) + TCI server `<PC-IP>:50001` (`tci-server.js`, profiles Thetis / ExpertSDR3) + 2 contest loggers sending N1MM/DXLog/OpsLog RadioInfo over UDP (`logger-sender.js`, target `IP:port`, default 255.255.255.255:12060), GUI `http://127.0.0.1:8099`; bands parsed from `src/core/BandPlan.cpp`; settings in `tools/flexsim/flexsim.config.json` (checked in); ports kept outside the test ports (4173, 4992, 8089); GUI styled after `web/index.html` (keep in step); details `tools/flexsim/README.md`; self-tests `web-tests/tests/flexsim.spec.js` |
| Refresh compile db | `pio run -t compiledb -s` | writes `compile_commands.json` for Serena/clangd; rerun after adding files or changing build flags |
| Refresh code index | `python tools/gen_context.py` | also checked by `npm test` (context.spec.js) |

## UI test stack (web-tests/)

- `mock/device.js`: REST + WebSocket mock; `mock/serial.js`: Web Serial mock; `mock/firmware.js`: parses the C++ sources.
- `mock/firmware.js` `body()` blanks comments and literals before matching braces (an apostrophe in a C++ comment once broke it); `lib/mongoose/` may only be grepped (reading it with sed/cat is blocked).
- `tests/contract.spec.js` fails when mock responses, routes, request bodies or serial commands drift from the firmware.
- env:native builds `sim/SimLine.cpp` and `sim/Virtual*.cpp` with `-DBUMBLEBXX_SIMULATION=1`; they must stay free of Arduino/Settings.h (they
  take references to the single settings and a clock).
- Do not run firmware builds next to `npm test`: under load 3 UI tests timed out (2026-12-22), alone all pass.
- `mock/firmware.js` reads `src/web/{RestApi,ConnectionApi,BridgeApi,JsonRoutes}.cpp` as one text (handlers matched as `void \w+Api::name(`); a new API class must be added to that list.
- Memory facts (2026-12-04): the embedded UI (`kIndexHtmlGz`, 19.5 KB) is in flash, not DRAM (build RAM figure unchanged with a 51-byte page); nm types are misleading here. `std::string` <= 15 chars needs no heap (SSO); only antenna lists use `AntennaList` (FixedString<95>).
- `sim-ruleset.spec.js` can time out once under full parallel load; it passes alone (flaky timing, not a firmware bug).
- `mock/firmware.js` reads the CAT model table row by row (positional regex on `core/CatModels.cpp`): new columns there need the regex adjusted; `writeSourceView` must keep its conditional form (`logger ? "x" : rig || tci ? ...`).
- Flaky UI test = look for a real race first (2026-12-04: both "flakes" were UI bugs: stale poll answer after WS reconnect, late sim prefill). No retries in playwright.config.js: they would hide such bugs. Reproduce with `npx playwright test <spec> --repeat-each=5`; a regression test holds the late answer with `page.route` + a promise.
- Customise the mock per test: `test.use(withDevice(dev => { ... }))`; fake timers: `test.use({ useClock: true })`.
- One source: `dev.useSource('civ')`; several: `dev.useSources(['flex', 'tci'])` (none: `[]`). `dev.radio`/`dev.source` = the first one, `dev.radios.tci` = a certain one. Connect page helpers in `fixtures.js`: `tickSources`, `sourceBox`, `sourceLink`, `sourceInfo`. Simulation firmware: `test.use({ simBuild: true })` (page `/?sim`, `/api/sim`).
- `serve.js` and `mock/page.js` serve the page through `tools/web_variant.py` (needs python), like the firmware build.
- Failure injection: `dev.fail['POST /api/rules'] = 'message'`; push live state: change `dev.radio`, call `dev.push()`.
- `dev.refuse()` answers like HttpServer before a handler: 415 for a POST without `application/json` /
  `application/octet-stream`, 413 over the request limits. A new client (script, curl, load tool) must send
  `-H "Content-Type: application/json"` with every POST, also with `{}`.
- README screenshots (`docs/img/*.png`) come from the mock: 1280x860 viewport, rules/status viewport only, the
  others full page; renew them when a tab changes visibly (no script in the repo; a short Playwright script with
  `makeDevice()` + `dev.install(page)` and `pageHtml(false)` does it).
- Rules for keeping it in sync: see CLAUDE.md.

## Gotchas

- Native tests build only `core/` and `radio/FlexProtocol.cpp` (`build_src_filter` in platformio.ini); code outside
  those must not leak Arduino headers into them.
- `pio run -s` hides the RAM/Flash summary: for sizes run `pio run -e <env> | grep -E "RAM:|Flash:"`.
- The assistant's Bash sandbox cannot reach the LAN (ping works, TCP times out): talk to the device from PowerShell.
  The assistant's PowerShell tool does reach it (restart test run 2026-12-04: 12/12 PASS on the sim firmware).
- Flash with esptool directly (no auto reset on the CH340 adapter): IO0 to GND + reset, then
  `~/.platformio/penv/Scripts/python.exe ~/.platformio/packages/tool-esptoolpy/esptool.py --chip esp32 --port COM3
  --baud 460800 --before no_reset --after no_reset write_flash -z 0x10000 <build dir>/<env>/firmware.bin`
  (LittleFS untouched); IO0 off + reset. With the OTA layout a lone firmware at 0x10000 only runs if otadata
  points to app0: flash the whole `dist/<variant>/usb` set (command in `dist/README.md`, `--flash_mode keep`
  etc.; boot_app0.bin resets otadata). No merged image: it would pad over nvs (0x9000-0xE000). Serial read-only check: a short pyserial
  read (15-70 s) instead of `pio device monitor`.
- Device in the dev LAN: DHCP 192.168.97.159, flash via CH340 on COM3 (IO0 to GND + reset; no auto reset).
- Never call `btStop()`/`btStart()` (Arduino core 2.0.17): it links `esp32-hal-bt.c`, whose `btInUse()` returns true,
  so the BT memory is not released (and cost 128 KB flash). Check: `xtensa-esp32-elf-nm firmware.elf | grep btInUse` shows `W`.
- Both envs write the same `src/web/IndexHtml.h` (with or without simulation UI): the last build wins; rebuild the env
  you flash.
- CSS: `.form`/`.row` set `display`, which beats the `hidden` attribute; `[hidden]{display:none!important}` fixes it.
- The firmware writes `stations` in `/api/state` `radios[]` only for the logger source: the contract compares flex/civ/serial
  against `fw.response.state` and the logger against `fw.response.stateLogger`. Rules always carry `run`/`role` ("").
- Logger source on hardware: the sandboxed Bash cannot reach the LAN, so start flexsim from PowerShell (or a normal
  terminal) when its packets must reach the device; Windows needs no firewall rule for sending.
- `src/web/IndexHtml.h`, `.pio/`, `web-tests/node_modules/`, `lib/mongoose/` are generated or vendored: do not read them.
- Changing `partitions.csv` so that the LittleFS area moves loses settings and rules on the first flash (download a
  backup in the UI first, restore it afterwards). The 2026-12-04 switch to OTA kept the offset.
- Any restart within 60 s of an update (also the planned low-memory restart) rolls back to the previous firmware.
- OTA on hardware 2026-12-04 (device switched to the OTA layout by one USB flash of `dist/simulation/usb`, LittleFS
  kept): ~1 MB upload 7-9 s with 8 KB chunks, back after ~6 s, valid after 60 s; reboot during the trial -> previous
  slot, `rolledBack` true; an ESP32 image without marker -> "Not a Bumblebxx firmware".
- The project is a git repository (branch `main`); `.ignore` keeps search tools out of vendored and generated folders.
- gcc installed with `winget install MSYS2.MSYS2` + `pacman -S mingw-w64-ucrt-x86_64-gcc`; update with `pacman -Syu`
  in the MSYS2 shell. A shell started before the PATH change needs `export PATH="/c/msys64/ucrt64/bin:$PATH"`.
- Fallback without a native gcc: syntax-check the native tests with the ESP32 toolchain:
  `xtensa-esp32-elf-g++ -std=gnu++17 -fsyntax-only -Isrc -I<framework-arduinoespressif32>/tools/sdk/esp32/include/unity/unity/src test/test_core/test_main.cpp src/core/*.cpp`
  (catches API drift; does not run the tests).
- One PlatformIO Core only: `~/.platformio/penv/Scripts` (6.2.0, same as the VS Code extension) in the user PATH. An old
  second core (`C:\Python38\Scripts\pio.exe` 6.1.18) was removed 2026-12-04: it caused "Obsolete PIO Core" warnings,
  the SCons `FortranCommon`/`.sconsign` build failures and VS Code's "Multiple requests to rebuild the project index".
  Check: `(Get-Command pio -All).Source` lists only the penv one. A shell started before the PATH change needs a restart.

## Assistant tooling (installed globally on the dev PC, entries in ~/.claude.json)

- `serena` (`~/.local/bin/serena.exe`, installed with `uv tool install -p 3.13 serena-agent`): symbol-level code navigation
  and editing; downloads clangd on first start; project state in `.serena/` (cache is local). Needs `compile_commands.json`.
- `context7` (remote MCP `https://mcp.context7.com/mcp`, no API key, rate limited): current library docs.
- `fetch` (`mcp-server-fetch`, uv tool): fetch a URL as markdown, with `max_length`/`start_index`.
- Web search is the built-in WebSearch tool. `uv` itself lives in `C:\Python314\Scripts` (`python -m uv ...`).
- Servers connect at session start: after config changes restart the session; check with `/mcp`.
