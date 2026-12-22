# End-to-end load test (real WT32-ETH01)

Puts load on a real device, lets rules fire into the void and records heap, CPU and loop time.
Not part of `npm test` (that runs only the tool self-tests, `tests/load-tools.spec.js`).

## What happens

1. **Backup** (nothing changed yet): `/api/backup`, `/api/connection`, `/api/settings`, `/api/bridge` are saved as
   `before-*.json` in the result folder.
2. **Setup**: switches the other sources off if needed (the device reboots), turns hotswitch protect off,
   loads one rule per (slice/VFO, band) with placeholders `[sink]` = this PC, `[hole]` = 192.0.2.1 (RFC 5737, never
   answers).
3. **Load** for `--duration`:
   - `--source flex`: this PC plays the FlexRadio (TCP 4992). Every slice hops bands (~`--hop-ms`), 15 % of hops come
     as a burst of short-lived frequencies (debounce must swallow them), plus ignored status lines (`--noise`/s) and
     every 30 s a line longer than the firmware's line buffer.
   - `--source civ`: the simulation firmware's virtual Icom rig runs `--scenario` (default `random`).
   - ON URLs by `--mix`: `ok` 200, `slow` 200 after 800 ms, `err` 500, `drop` reset, `hang` no answer (device
     timeout 5 s), `hole` black hole. OFF URLs: `ok`. The firmware's queue holds 4 calls per source
     (logger 6) and drops the oldest superseded one of that source when full: that is intended behaviour.
   - `--ws` live WebSocket clients and `--rest` REST pollers like open browsers.
4. **Monitor** every `--interval-ms`: `GET /api/settings` (heap, largest block, CPU, longest loop pass, uptime) and
   `GET /api/state` (link, finished URL calls).
5. **Restore** (also after Ctrl+C or an error): simulation off, the sources that were on, Flex address, CI-V settings, then the backup
   (rules, placeholders, hotswitch protect). Bridge settings are not touched. `--keep` skips the restore.
6. **Report**: `load-results/<time>/report.html` (charts), `samples.csv`, `summary.json`. Exit code 0 = passed.

## Pass/fail

| Check | Fails when (default, override with the option) |
|---|---|
| Device reachable | > 5 % of monitor polls failed |
| No reboot | uptime went back |
| Free heap floor | free or min heap < 32768 B (`--min-heap`) |
| Heap trend | heap shrinks > 4096 B/h after warmup (`--leak-per-hour`); runs < 30 min only warn |
| Loop pass time | > 1000 ms fails, > 200 ms warns (`--fail-loop-ms`, `--warn-loop-ms`) |
| Source connected | < 95 % of samples after warmup (`--warmup-s`, default 60) |
| Rules fired | no URL call finished on the device |
| Live client n | a WebSocket client got no message (more than 3 clients: the firmware refuses with 503) |

## Before the first run

- PC and device in the same subnet (the PC address is found automatically, else `--host-ip`).
- Windows firewall must let the device reach this PC on TCP 4992 (flex) and the sink port (8089). Check first, a rule
  for node.exe on the active profile may already exist:
  `Get-NetConnectionProfile` (profile) and
  `Get-NetFirewallApplicationFilter -Program (Get-Command node).Source | Get-NetFirewallRule` (Allow/Block, Profile).
  A Block rule for node.exe wins over any Allow rule. Otherwise, in an admin PowerShell, for the profile in use:
  `New-NetFirewallRule -DisplayName "Bumblebxx load test" -Direction Inbound -Protocol TCP -LocalPort 4992,8089 -Action Allow -Profile Public`
  (remove: `Remove-NetFirewallRule -DisplayName "Bumblebxx load test"`).
- The password must be visible to the shell that runs the test. A user environment variable works for every new
  shell (plain text in the registry, remove it afterwards):
  `$p = Read-Host 'Password' -AsSecureString; [Environment]::SetEnvironmentVariable('BUMBLEBXX_PASSWORD', [Net.NetworkCredential]::new('', $p).Password, 'User')`
  remove: `[Environment]::SetEnvironmentVariable('BUMBLEBXX_PASSWORD', $null, 'User')`.
  A shell started earlier reads it with `$env:BUMBLEBXX_PASSWORD = [Environment]::GetEnvironmentVariable('BUMBLEBXX_PASSWORD', 'User')`.
- The assistant's Bash sandbox cannot reach the LAN (ping works, TCP does not): run the test from PowerShell.
- `--source civ` needs the simulation firmware (`pio run -e wt32_eth01_sim -t upload`), afterwards flash the normal
  one again.

## Run

```
cd web-tests
$env:BUMBLEBXX_PASSWORD = "..."          # PowerShell; bash: export BUMBLEBXX_PASSWORD=...
npm run load -- --device 192.168.1.60 --source flex --duration 5m      # short run
npm run load -- --device 192.168.1.60 --source flex --duration 2h      # soak run
npm run load -- --device 192.168.1.60 --source civ --duration 5m       # simulation firmware
```

## Restart test (`npm run restart-test -- --device <ip>`, about 2-3 minutes)

Checks that a restart loses nothing and that the planned low-memory restart is invisible. Same preparation as
above (firewall for TCP 4992 and 8089, password in `BUMBLEBXX_PASSWORD`, run from PowerShell). Uses the fake
FlexRadio and the URL sink on this PC with two rules on slice A: 20 m and 40 m, each with ON and OFF URL.

1. **Planned low-memory restart** (only with the simulation firmware `wt32_eth01_sim`, else SKIP):
   `POST /api/sim-restart` makes the heap count as critical, the device restarts at the next quiet moment.
   PASS when: reset reason "low memory (planned restart)", state `lowMemoryRestart` true, rule 20m is active again
   and did **not** call its ON URL again, stored data unchanged, and the next band change calls OFF 20m before ON 40m.
2. **Normal reboot** (`POST /api/reboot`, every firmware): reset reason "software restart", no low-memory flag,
   rule 20m calls its ON URL exactly once again (by design: a normal reboot does not resume), stored data unchanged.

"Stored data" = rules, placeholders, sources that are on, Flex and TCI address, options, hostname, network config, login user,
CI-V settings incl. model, bridge settings (`load/snapshot.js`). The device is restored afterwards (`--keep` skips
it). Result: `load-results/restart-<time>/summary.json` with every check and every URL call in order. Exit code 0 =
passed.
