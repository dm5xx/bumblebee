# FlexRadio simulator

Simulates 1-8 FlexRadios on this PC for Bumblebxx (SmartSDR TCP API as far as the firmware uses it: `V`/`H`
greeting, `info`, `sub slice all`, `sub radio all`, `ping`, slice and interlock status). Needs only Node.js.

## Start

- Windows: double-click `tools/flexsim/flexsim.cmd`, or in a terminal `node tools/flexsim/flexsim.js`.
- Options: `--gui-port 8099` (GUI port, localhost only), `--sink-port 14990` (URL sink), `--no-open` (do not open the browser), `--config <file>`.
- Stop with Ctrl+C. Settings are saved to `flexsim.config.json` next to the script (checked in) and restored on
  the next start.

## Addresses

Flex n listens on `<PC-IP>:14991+n`: Flex 1 = 14992 ... Flex 8 = 14999 (outside the ports the tests use: 4173 UI
test server, 4992 load-test fake Flex, 8089 URL sink, so simulator and load test can run at the same time). Ports are fixed, so a radio's address only
changes if the PC's IP changes (give the PC a DHCP reservation if it must stay put). In Bumblebxx enter the PC's IP as
Flex host and the port of the radio. The GUI header lists the PC's IPv4 addresses.
Windows firewall must allow Node.js inbound on TCP 14990-14999 (14990 = URL sink).

## URL sink

`http://<PC-IP>:14990` answers every request with HTTP 200 and lists the hits in the GUI (and in the terminal).
Target of the simulation ruleset that the Bumblebxx simulation firmware generates (Settings > Simulation >
Generate ruleset: placeholder `[sim]` = this address, rules `[sim]/<band>/on` and `/off`).

## Per radio (GUI)

- On/off, 1-4 slices (A-D), band per slice (bands parsed from `src/core/BandPlan.cpp`), TX slice.
- Random intervals, each uniform between 1 s and the maximum (0 = off): frequency change (1 kHz steps within the
  slice's band), mode change (among the ticked modes), PTT (key every ... s for at most ... s).
- Look and feel follow `web/index.html`.
- PTT button: manual key, stays on until clicked again; interlock goes PTT_REQUESTED -> TRANSMITTING, and
  UNKEY_REQUESTED -> READY.
- Shows connected clients; several clients per radio are allowed.

Not simulated: UDP discovery broadcast, commands that change the radio (they are acknowledged with `R<seq>|0|`
and ignored), meters and other status objects.
