# Workflows and commands (read when building, testing or flashing)

| Task | Command | Notes |
|---|---|---|
| Build firmware | `pio run -s` | env `wt32_eth01` is the default; `build_web.py` regenerates `src/web/IndexHtml.h` |
| Build with simulation | `pio run -s -e wt32_eth01_sim` | adds `src/sim/` + simulation UI; normal build has neither |
| Page variant | `python tools/web_variant.py [--sim]` | prints web/index.html as a (simulation) firmware ships it |
| Flash | `pio run -t upload` | WT32-ETH01 has no USB-UART: needs an external adapter; upload_speed 460800 |
| Serial monitor | `pio device monitor` | 115200, exception decoder enabled; interactive, do not run it from the assistant |
| Firmware unit tests | `pio test -e native` | host gcc: MSYS2 UCRT64 g++ 16.2 (`C:\msys64\ucrt64\bin`, in user PATH since 2026-12-03); ~12 s |
| UI tests | `cd web-tests && npm test` | Playwright + mocks, ~30 s, prints only failures (dot reporter) |
| One UI spec | `npx playwright test rules` | substring of the spec file name |
| Contract tests only | `npx playwright test contract` | mock vs firmware sources, ~5 s |
| Load test (real device) | `cd web-tests && npm run load -- --device <ip> --source flex\|civ --duration 5m` | changes the device and restores it; password via env `BUMBLEBXX_PASSWORD`; firewall + details: `web-tests/load/README.md`; results in `web-tests/load-results/` |
| Refresh compile db | `pio run -t compiledb -s` | writes `compile_commands.json` for Serena/clangd; rerun after adding files or changing build flags |
| Refresh code index | `python tools/gen_context.py` | also checked by `npm test` (context.spec.js) |

## UI test stack (web-tests/)

- `mock/device.js`: REST + WebSocket mock; `mock/serial.js`: Web Serial mock; `mock/firmware.js`: parses the C++ sources.
- `tests/contract.spec.js` fails when mock responses, routes, request bodies or serial commands drift from the firmware.
- Customise the mock per test: `test.use(withDevice(dev => { ... }))`; fake timers: `test.use({ useClock: true })`.
- CI-V as source: `dev.useSource('civ')`. Simulation firmware: `test.use({ simBuild: true })` (page `/?sim`, `/api/sim`).
- `serve.js` and `mock/page.js` serve the page through `tools/web_variant.py` (needs python), like the firmware build.
- Failure injection: `dev.fail['POST /api/rules'] = 'message'`; push live state: change `dev.radio`, call `dev.push()`.
- Rules for keeping it in sync: see CLAUDE.md.

## Gotchas

- Native tests build only `core/` and `radio/FlexProtocol.cpp` (`build_src_filter` in platformio.ini); code outside
  those must not leak Arduino headers into them.
- `pio run -s` hides the RAM/Flash summary: for sizes run `pio run -e <env> | grep -E "RAM:|Flash:"`.
- The assistant's Bash sandbox cannot reach the LAN (ping works, TCP times out): talk to the device from PowerShell.
- Device in the dev LAN: DHCP 192.168.97.159, flash via CH340 on COM3 (IO0 to GND + reset; no auto reset).
- Never call `btStop()`/`btStart()` (Arduino core 2.0.17): it links `esp32-hal-bt.c`, whose `btInUse()` returns true,
  so the BT memory is not released (and cost 128 KB flash). Check: `xtensa-esp32-elf-nm firmware.elf | grep btInUse` shows `W`.
- Both envs write the same `src/web/IndexHtml.h` (with or without simulation UI): the last build wins; rebuild the env
  you flash.
- CSS: `.form`/`.row` set `display`, which beats the `hidden` attribute; `[hidden]{display:none!important}` fixes it.
- `src/web/IndexHtml.h`, `.pio/`, `web-tests/node_modules/`, `lib/mongoose/` are generated or vendored: do not read them.
- Changing `partitions.csv` moves the LittleFS area: the first flash afterwards loses settings and rules (download a
  backup in the UI first, restore it afterwards).
- The project is a git repository (branch `main`); `.ignore` keeps search tools out of vendored and generated folders.
- gcc installed with `winget install MSYS2.MSYS2` + `pacman -S mingw-w64-ucrt-x86_64-gcc`; update with `pacman -Syu`
  in the MSYS2 shell. A shell started before the PATH change needs `export PATH="/c/msys64/ucrt64/bin:$PATH"`.
- Fallback without a native gcc: syntax-check the native tests with the ESP32 toolchain:
  `xtensa-esp32-elf-g++ -std=gnu++17 -fsyntax-only -Isrc -I<framework-arduinoespressif32>/tools/sdk/esp32/include/unity/unity/src test/test_core/test_main.cpp src/core/*.cpp`
  (catches API drift; does not run the tests).
- In the assistant's sandboxed shell `pio run` failed with a missing `.pio/build/wt32_eth01/.sconsign*.dblite`; setting
  `PLATFORMIO_BUILD_DIR` to a scratch folder worked around it.

## Assistant tooling (installed globally on the dev PC, entries in ~/.claude.json)

- `serena` (`~/.local/bin/serena.exe`, installed with `uv tool install -p 3.13 serena-agent`): symbol-level code navigation
  and editing; downloads clangd on first start; project state in `.serena/` (cache is local). Needs `compile_commands.json`.
- `context7` (remote MCP `https://mcp.context7.com/mcp`, no API key, rate limited): current library docs.
- `fetch` (`mcp-server-fetch`, uv tool): fetch a URL as markdown, with `max_length`/`start_index`.
- Web search is the built-in WebSearch tool. `uv` itself lives in `C:\Python314\Scripts` (`python -m uv ...`).
- Servers connect at session start: after config changes restart the session; check with `/mcp`.
