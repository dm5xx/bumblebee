# FlexRadio simulator

Simulates 1-8 FlexRadios on this PC for Bumblebxx (SmartSDR TCP API as far as the firmware uses it: `V`/`H`
greeting, `info`, `sub slice all`, `sub radio all`, `ping`, slice and interlock status), plus two contest loggers
that send N1MM-compatible RadioInfo over UDP for the Bumblebxx source "Contest logger", and a TCI server for the
source "TCI". Needs only Node.js.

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
Windows firewall must allow Node.js inbound on TCP 14990-14999 (14990 = URL sink) and 50001 (TCI).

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

## TCI server (GUI, `tci-server.js`)

WebSocket server on `<PC-IP>:50001` with the greeting, notifications and read answers of TCI 2.x as far as Bumblebxx uses
them (knowledge base entry `proto/tci.md`). A real Thetis or ExpertSDR3 on the same PC uses the same port: stop it first.

- Program: **Thetis** (Hermes Lite 2; `rx_enable:<n>,false` while transmitting, modes `CWL`/`CWU`) or **ExpertSDR3**
  (SunSDR2 Pro; receivers stay enabled, lower-case modes). 1-2 receivers, TX receiver, split (TX on VFO B = 5 kHz above A).
- Random frequency, mode and PTT as for the Flex radios. Commands that would set something are ignored and counted:
  the counter must stay 0, Bumblebxx only reads.

## Network faults (GUI header, `net-fault.js`)

One selection for all Flex and TCI connections, off after every start: messages in pieces of 1-7 bytes, 800 ms delay,
connection open but silent (Bumblebxx must give up after 30 s and connect again), reset 20 s after connecting. The
serial counterpart is Settings > Simulation > Line fault of the simulation firmware.

## Contest loggers (GUI, `logger-sender.js`)

Two loggers, each one station of the Bumblebxx logger source (slots 1 and 2). Packet layouts follow the knowledge
base entry `proto/logger-udp-n1mm-dxlog.md` (N1MM docs, DXLog Additional_Information, OpsLog wiki):

- **N1MM**: `<app>N1MM`, `StationName`, one packet per radio (SO2R: RadioNr 1 and 2), every 10 s and on change.
- **DXLog**: `<app>DXLog`, `<logger>`, `Station` instead of StationName, `StationType` = role (R, M, R1, R2, R+),
  `Technique` SO1R/SO2R, `InactiveFreq`; sent like N1MM (DXLog's own interval is not documented).
- **OpsLog**: no `<app>`, one line, radio 1 only, sent on frequency or mode change only (no heartbeat).

Settings: program, station id (max. 31 characters, as the firmware), target `IP:port` (Bumblebxx IP or subnet
broadcast `x.x.x.255:12060`; `255.255.255.255` only reaches the PC's own subnet), 1-2 radios with band, TX radio
(`ActiveRadioNr`), Running (`IsRunning`), role (DXLog only). Random intervals (0 = off): band change of a radio,
TX radio swap (SO2R), Run <-> S&P. Frequencies are sent in 10 Hz units; `Antenna` = radio number.
No firewall rule is needed for sending.

Not simulated: UDP discovery broadcast, commands that change the radio (they are acknowledged with `R<seq>|0|`
and ignored), meters and other status objects.
