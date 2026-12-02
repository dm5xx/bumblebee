# Workflows and commands (read when building, testing or flashing)

| Task | Command | Notes |
|---|---|---|
| Build firmware | `pio run -s` | env `wt32_eth01` is the default; `build_web.py` regenerates `src/web/IndexHtml.h` |
| Flash | `pio run -t upload` | WT32-ETH01 has no USB-UART: needs an external adapter; upload_speed 460800 |
| Serial monitor | `pio device monitor` | 115200, exception decoder enabled; interactive, do not run it from the assistant |
| Firmware unit tests | `pio test -e native` | needs a native gcc; **not installed on the dev PC** (checked), so not runnable here |
| UI tests | `cd web-tests && npm test` | Playwright + mocks, ~30 s, prints only failures (dot reporter) |
| One UI spec | `npx playwright test rules` | substring of the spec file name |
| Contract tests only | `npx playwright test contract` | mock vs firmware sources, ~5 s |
| Refresh compile db | `pio run -t compiledb -s` | writes `compile_commands.json` for Serena/clangd; rerun after adding files or changing build flags |
| Refresh code index | `python tools/gen_context.py` | also checked by `npm test` (context.spec.js) |

## UI test stack (web-tests/)

- `mock/device.js`: REST + WebSocket mock; `mock/serial.js`: Web Serial mock; `mock/firmware.js`: parses the C++ sources.
- `tests/contract.spec.js` fails when mock responses, routes, request bodies or serial commands drift from the firmware.
- Customise the mock per test: `test.use(withDevice(dev => { ... }))`; fake timers: `test.use({ useClock: true })`.
- Failure injection: `dev.fail['POST /api/rules'] = 'message'`; push live state: change `dev.radio`, call `dev.push()`.
- Rules for keeping it in sync: see CLAUDE.md.

## Gotchas

- Native tests build only `core/` and `radio/FlexProtocol.cpp` (`build_src_filter` in platformio.ini); code outside
  those must not leak Arduino headers into them.
- `src/web/IndexHtml.h`, `.pio/`, `web-tests/node_modules/`, `lib/mongoose/` are generated or vendored: do not read them.
- The project directory is not a git repository (no history, no .gitignore filtering); `.ignore` keeps search tools out of
  vendored and generated folders.

## Assistant tooling (installed globally on the dev PC, entries in ~/.claude.json)

- `serena` (`~/.local/bin/serena.exe`, installed with `uv tool install -p 3.13 serena-agent`): symbol-level code navigation
  and editing; downloads clangd on first start; project state in `.serena/` (cache is local). Needs `compile_commands.json`.
- `context7` (remote MCP `https://mcp.context7.com/mcp`, no API key, rate limited): current library docs.
- `fetch` (`mcp-server-fetch`, uv tool): fetch a URL as markdown, with `max_length`/`start_index`.
- Web search is the built-in WebSearch tool. `uv` itself lives in `C:\Python314\Scripts` (`python -m uv ...`).
- Servers connect at session start: after config changes restart the session; check with `/mcp`.
