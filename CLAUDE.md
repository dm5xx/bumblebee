# Bumblebxx

ESP32 firmware for the WT32-ETH01 (PlatformIO, Arduino, C++17, `src/`): follows radios (FlexRadio, TCI, CI-V,
serial CAT, contest loggers, in parallel) and calls HTTP URLs by frequency rules. Web UI `web/index.html` (embedded into the firmware), USB setup page
`tools/serial-config.html`.
kb: flexradio tci civ cat hamlib om4000a wt32-eth01 playwright
General working rules for ESP32 projects: `~/.claude/CLAUDE.md` (applies on top of this file).

## Context (read before exploring; do not re-derive)

1. `.claude/context/architecture.md` - data flow, runtime model, persistence, domain rules, hardware. **Read first.**
2. `.claude/context/code-index.md` - generated map: every header's types, public methods, constants, UI functions.
   Use it to find where something lives, then open only that file (Grep, or Read with offset/limit).
3. `.claude/context/workflows.md` - build, flash, test commands and gotchas. Read when building or testing.
4. `.claude/context/roadmap.md` - user decisions for the next steps (sources, simulator, bridge mode). Read before
   working on sources, rules model or bridge. Protocol facts (CI-V, CAT, FlexRadio API, WT32-ETH01): shared knowledge base `~/knowledge` (hook lists the entries).

Never read: `src/web/IndexHtml.h` (generated), `compile_commands.json` (2 MB), `lib/mongoose/` (vendored), `.pio/`,
`web-tests/node_modules/`. Serena (MCP, C++ via clangd) knows the symbols: prefer it for "where is X / who calls X / edit
function X" over reading files. It is configured to skip the folders above (`.serena/project.yml`).

## Rules

- Ask when unclear (AskUserQuestion). Do not guess pins, hardware behaviour, protocol details or intent.
- Keep tokens low: index and architecture first, targeted Grep/Read, no re-reading what is in context, quiet command
  output (`pio run -s`, `npm test` prints failures only; pipe long output through `tail`/`grep`).
- Keep the context current in the same change (below). Stale context is worse than none.

## Keep in sync (always)

Run `cd web-tests && npm test` before reporting work as done when you touched anything listed here.

- `src/web/*`, `src/config/RuleJson.*`, `src/serial/*`, `src/core/{Rule,Placeholder,Slices}.h`, `src/core/BandPlan.cpp`
  -> mocks (`web-tests/mock/*`) must follow the firmware. A failing contract test means update the mock to the new
  firmware behaviour; never weaken a contract test to make it pass. Then adjust the UI specs.
- `web/index.html`, `tools/serial-config.html` -> add or adjust specs in `web-tests/tests/`, including error and edge cases.
- New endpoint, field or serial command -> handler in `mock/device.js` or `mock/serial.js`, entry in `mock/firmware.js`
  if fields must be compared, case in `tests/contract.spec.js`.
- REST paths/fields used by the load test (`web-tests/load/`: rules, connection, backup, options, sim, settings,
  state, ws) -> keep `load/` and `tests/load-tools.spec.js` in step.
- Added, removed or renamed files, types or public methods -> `python tools/gen_context.py` (`npm test` fails when stale).
- Changed data flow, runtime model, persistence, hardware or domain rules -> edit `architecture.md`.
- Changed commands, tools or gotchas -> edit `workflows.md`.
- A test that fails because firmware/UI changed on purpose: fix mock or test. Otherwise: fix the code.

## Tests at a glance

UI: Playwright against mocks, `cd web-tests && npm test` (~30 s). Firmware: `pio test -e native` (~12 s, MSYS2 gcc).
Run both when touching `src/core/` or `radio/FlexProtocol.cpp`. Details: `workflows.md`.
