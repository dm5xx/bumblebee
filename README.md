# Bumblebxx

Bumblebxx is a small box (firmware for the **WT32-ETH01** board) that watches your radio and **switches other devices
automatically when you change the frequency**. Tune your FlexRadio to 20 m, and Bumblebxx calls a web address (URL)
that, for example, switches a relay board to the 20 m antenna. Tune to 40 m, and it first switches the 20 m relay off
and then the 40 m relay on.

![Bumblebxx web page, Status tab (example data)](docs/img/status.png)

## Contents

1. [Words you will meet](#words-you-will-meet)
2. [What you can do with it](#what-you-can-do-with-it)
3. [What you need](#what-you-need)
4. [Step 1: put the firmware on the board](#step-1-put-the-firmware-on-the-board)
5. [Step 2: find the board in your network](#step-2-find-the-board-in-your-network)
6. [Step 3: connect your radio](#step-3-connect-your-radio)
7. [Step 4: write your first rules](#step-4-write-your-first-rules)
8. [Step 5: watch it work](#step-5-watch-it-work)
9. [Settings tab](#settings-tab)
10. [Bridges: tell an amplifier the frequency](#bridges-tell-an-amplifier-the-frequency)
11. [Trying it without a radio](#trying-it-without-a-radio)
12. [For developers](#for-developers)

All screenshots in this file come from the project's own test setup (`web-tests/mock`), not from a real radio. The
addresses and frequencies in them are **example values**.

## Words you will meet

| Word | What it means |
|---|---|
| **Firmware** | The program that runs on the board. |
| **Flashing** | Copying firmware onto the board. |
| **WT32-ETH01** | A small ESP32 board with a network (Ethernet) socket. Bumblebxx runs on it. |
| **IP address** | The "house number" of a device in your network, for example `192.168.0.118`. |
| **URL** | A web address such as `http://192.168.0.104:59/set1/0/1`. Many relay boards switch when such an address is called. |
| **Slice** | A FlexRadio can listen on several frequencies at once. Each one is a "slice" (A, B, C, D). |
| **VFO** | The frequency knob of a "normal" radio (Icom, Yaesu, Kenwood, Elecraft). Bumblebxx shows VFOs where Flex shows slices. |
| **Rule** | "If slice A is between 14.000 and 14.350 MHz, call this URL." |
| **Placeholder** | A short name for a part of a URL, for example `[relay]` for `http://192.168.0.104:59`. |
| **PTT** | "Push to talk": the radio is transmitting. |
| **TCI** | The network language of the programs ExpertSDR3, Thetis and AetherSDR. |
| **Source** | A radio or program Bumblebxx follows: FlexRadio, TCI, Icom CI-V, serial CAT or a contest logger. |
| **CI-V / CAT** | The cable languages that Icom (CI-V) and Yaesu/Kenwood/Elecraft (CAT) radios speak. |
| **DHCP** | Your router gives the board an IP address automatically. |

## What you can do with it

**Example 1: switch antennas by band.** A relay board at `http://192.168.0.104:59` switches relay 1 with
`/set1/0/1` (on) and `/set1/0/0` (off). You write one rule:

| From (MHz) | To (MHz) | Slices | ON URL | OFF URL |
|---|---|---|---|---|
| `14.000` | `14.350` | A | `[relay]/set1/0/1` | `[relay]/set1/0/0` |

When slice A stays inside 14.000-14.350 MHz, Bumblebxx calls `http://192.168.0.104:59/set1/0/1`. When you later
move into another rule, it first calls the OFF URL of this rule, then the ON URL of the new rule. A call that fails
is repeated once after a second. If the OFF call fails again, the ON call is not made. The Status page then shows a
red **Switching failed** box with the rule and the reason, until the next switch works.

**Example 2: different antenna for receive and transmit.** A FlexRadio rule can also require an RX antenna and a TX
antenna (for example "RX ANT2"). The rule only switches when slice, frequency and antennas all match. "Any" matches
every antenna.

**Example 3: one rule per band in one click.** The **Default** button in the Rules tab creates one rule for each band
of the band plan (160 m, 80 m, 60 m, 40 m, 30 m, 20 m, 17 m, 15 m, 12 m, 10 m, 6 m). You only fill in the URLs.

**Example 4: never switch while transmitting.** With **Hotswitch protect** on, a rule that would switch while PTT is
pressed is held back and called as soon as you stop transmitting, so your relays never switch under power.

**Example 5: tell an amplifier the frequency.** The **CI-V bridge** and **Serial bridge** send the transmit frequency
out the way an Icom, Yaesu, Kenwood or Elecraft radio would, for example to an OM Power OM4000A amplifier. See
[Bridges](#bridges-tell-an-amplifier-the-frequency) (needs the cable hardware, read the note there).

**Example 6: let other programs know the frequency.** The **UDP beacon** sends a short JSON message on your network,
for example:

```json
{"src":"flex118","hostname":"bbxx","ptt":false,"slices":[{"name":"A","frequencyHz":14074000,"mode":"USB","band":"20m","rxAnt":"ANT1","txAnt":"ANT1","tx":true}]}
```

## What you need

- A **WT32-ETH01** board, a power supply and a network cable to your router or switch.
- Once, to put the firmware on: a **USB-to-serial adapter** (3.3 V signals) and a wire to connect IO0 to GND.
- A **radio** Bumblebxx can follow. Today that is a **FlexRadio** in the same network (SmartSDR network API), a radio
  whose PC program speaks **TCI** (Hermes Lite 2 with Thetis or AetherSDR, SunSDR2 Pro with ExpertSDR3), or a
  **contest logger** (N1MM Logger+, DXLog.net, OpsLog) that broadcasts its radio status in the network. Icom CI-V
  and Yaesu/Kenwood/Elecraft serial CAT are built into the firmware, but the board has no cable port for them yet
  (see [Bridges](#bridges-tell-an-amplifier-the-frequency)).
- Devices that switch when a URL is called (for example a network relay board).
- A PC with a web browser. For the USB setup page: Google Chrome or Microsoft Edge.

## Step 1: put the firmware on the board

The ready-made files are in [`dist/`](dist/):

| Folder | Use it for |
|---|---|
| `dist/normal/` | your Bumblebxx at home |
| `dist/simulation/` | tests: the same plus simulated Icom/Yaesu radios and amplifiers |

**First time (USB):**

1. Connect the USB-to-serial adapter to the board: adapter TX to board RX0, adapter RX to TX0, GND to GND, 5 V to 5 V.
2. Connect IO0 to GND, then power the board on (or reset it). Now it waits for new firmware.
3. In `dist/normal` run the `esptool` command from [`dist/README.md`](dist/README.md) (replace `COM3` with your port).
4. Remove the IO0 wire and reset the board.

**Later updates (no cable):** in the web page, **Settings > Firmware update > Choose firmware...**, pick
`dist/normal/bumblebxx-<version>-normal.bin`, click **Install**. If the new firmware does not start properly,
Bumblebxx goes back to the old one by itself. Settings and rules are kept.

## Step 2: find the board in your network

Plug in the network cable. The board gets its address from your router (DHCP). Open in your browser:

```text
http://bbxx.local/
```

(`bbxx` is the default hostname.) If that does not work, look for the board in your router's device list and open its
IP address, for example `http://192.168.1.50/`.

The browser asks for a login. The default is user **`admin`**, password **`bumblebxx`**. Change it under
**Settings > Web login**.

**No network yet?** Open [`tools/serial-config.html`](tools/serial-config.html) in Chrome or Edge, connect the board by
USB and press **Connect via COM port**. There you can set the network (DHCP or fixed address), the FlexRadio address and
the web login.

![USB setup page](docs/img/serial-config.png)

## Step 3: connect your radio

Open the **Connect** tab.

![Connect tab (example data)](docs/img/connect.png)

1. Tick **FlexRadio (SmartSDR network)** (it is on when the board is new).
2. **IP address**: the address of your FlexRadio, for example `192.168.0.118`. **Port**: leave `4992`.
3. Click **Save & connect**. Below the address the page then shows the radio model, its firmware and the number of slices,
   and the header shows **FlexRadio connected**.

**Several sources at once.** Tick every source you use and leave the others off: a source that is off costs no memory and
no connection. Every source works on its own rules. If FlexRadio and logger both have a rule for 20 m, both URLs are
called one after the other, and the last one wins. Switching a source on or off restarts the board. Its rules are
kept: they turn grey and rest until the source is on again.

**TCI (Hermes Lite 2, SunSDR2 Pro):** tick `TCI`, enter the IP address of the **PC** that runs the radio program and
port `50001` (ExpertSDR2: `40001`), and switch the TCI server on in that program. Thetis only listens on its own PC
(`127.0.0.1`) at first: enter the PC's network address as the bind address in its TCI setup, and allow the port in the
Windows firewall. The rules see receiver 1 and 2 with VFO A and B (`1-A`, `1-B`, `2-A`, `2-B`). TCI reports no antenna.
Bumblebxx only listens and never tunes or keys your radio.

**Contest logger:** tick `Contest logger (N1MM, DXLog, OpsLog over UDP)`. In the logger, send the
radio info to Bumblebxx: N1MM Configurer > Broadcast Data > Radio, DXLog Options > Network, OpsLog Settings >
Connections > Outbound "N1MM RadioInfo". Enter `<Bumblebxx-IP>:12060` or the subnet broadcast `x.x.x.255:12060`.
Bumblebxx follows two stations (for example a run and a mult PC). Leave **Station 1/2** empty: the first two
stations heard take the slots and keep them (or pick them under **Stations heard**). Per station the rules see
**Radio 1**, **Radio 2** and **TX** (the radio the logger transmits on), and they can also require **Run** or
**S&P** and a DXLog station role. When a logger goes quiet, nothing is switched off; the status only shows the age.

## Step 4: write your first rules

Open the **Rules** tab.

![Rules tab with a placeholder and two rules (example data)](docs/img/rules.png)

1. **Placeholders** (top card): click **+ Add placeholder**. Name `relay`, value `http://192.168.0.104:59`. Now you can
   write `[relay]/set1/0/1` instead of the whole address. Upper and lower case do not matter. Up to 20 placeholders.
2. **Rules**: click **+ Add rule** (or **Default** for one rule per band). For each rule fill in:
   - **From / To (MHz)**: the frequency range, for example `14.000` to `14.350`.
   - **Source** (only shown with several sources): whose frequency counts.
   - **Slices**: tick the slices that count (A, B, C, D).
   - **RX ant / TX ant**: an antenna or `Any`.
   - **ON URL**: called when a ticked slice settles in the range. **OFF URL**: called before the next rule switches on
     (may be empty).
3. Click **Save rules** (green). Only now the board uses the new rules.

Good to know:

- Ranges of rules that share a slice must not overlap, unless the rules name different antennas (for example 20 m
  with ANT1 and 20 m with ANT2). The page shows a hint in the row if something is wrong.
- The **ON** and **OFF** buttons at the end of a row call that URL once, so you can test your relay right away.
- **Export file** downloads all rules and placeholders as a file, **Import file...** loads such a file into the editor
  (then click **Save rules**).
- Up to 32 rules.

## Step 5: watch it work

The **Status** tab (picture at the top) shows for each slice:

- the frequency, big, for example **14.074000 MHz**,
- band, mode, RX antenna and TX antenna,
- a red frame around the slice that transmits,
- **Active rules**: which rule each slice is in now, for example `Slice A: #1 20m 14.000 - 14.350 MHz`,
- **Fired URLs**: the last 10 URL calls with time, slice, rule and result, for example
  `30 s ago · Slice A · #1 ON · HTTP 200, 35 ms`. A green dot means the call worked.

In the header: **FlexRadio connected** = the radio link is up; **live** = the page gets updates from the board right
away.

## Settings tab

![Settings tab (example data)](docs/img/settings-full.png)

| Card | What you can do |
|---|---|
| **Device** | See firmware version, hostname, IP address, uptime, free memory, CPU load, last reset reason. |
| **Network** | Hostname, DHCP on/off, fixed IP address, subnet mask, gateway, DNS. **Save & reboot**. |
| **Hotswitch protect** | Never switch while transmitting (see Example 4). |
| **UDP beacon** | Send the status as JSON over UDP. Off by default. Default address `255.255.255.255`, port `14555`. |
| **Web login** | User name and new password. Letters, digits and signs only (no umlauts), no `:` in the user name. |
| **Backup** | **Download backup** saves rules, placeholders, the FlexRadio and TCI address and hotswitch protect into a file. **Restore backup...** loads it again. Network settings and login are not in the backup. |
| **Firmware update** | Install a new firmware file (see Step 1). |
| **System** | **Reboot**, or **Factory reset** (deletes settings and rules). |

## Bridges: tell an amplifier the frequency

On the **Connect** tab there are more cards. Each bridge has its own **Source**, for example TCI in and CI-V out, runs next to
the rules and also works without any rule:

- **CI-V bridge**: sends the frequency and mode of the transmitting slice over CI-V like an Icom radio (TRX model, rig
  address, baud rate, repeat interval).
- **Serial bridge**: does the same over serial CAT like a Kenwood, Elecraft or Yaesu radio (default Yaesu FTDX10,
  9600 baud, 8N2). Example: OM Power OM4000A, TCVR port. Wiring hint in the page: TX, RX and GND only.
- **URL command**: other devices can set the bridge frequency without login, for example
  `http://bbxx.local/api/bridge/set?band=20m&mode=USB` (or `hz=14074000` or `mhz=14.074`). It is valid until the radio
  changes frequency, mode or TX slice.

**Note:** the firmware contains the CI-V and serial CAT code, but the pins for these cable ports are not chosen yet, so
the current board has no CI-V or CAT port. The **simulation** firmware lets you try them with simulated radios and
amplifiers.

## Trying it without a radio

- **Simulation firmware** (`dist/simulation/`): adds a **Simulation** card under Settings with simulated Icom and
  Yaesu/Kenwood/Elecraft radios, scenarios (band change, tuning, ...) and a button that generates one test rule per band.
- **FlexRadio simulator** (`tools/flexsim/`, needs Node.js): pretends to be 1 to 8 FlexRadios on your PC. Start it with
  `tools/flexsim/flexsim.cmd` (or `node tools/flexsim/flexsim.js`); its page opens at `http://127.0.0.1:8099`. In
  Bumblebxx enter your PC's IP address as the FlexRadio address and port `14992` for Flex 1. It also has a "URL sink"
  on port `14990` that answers every URL with HTTP 200 and lists it, so you can see which URLs Bumblebxx calls, and
  two simulated contest loggers (N1MM, DXLog or OpsLog packets) for the logger source, and
  a TCI server (port `50001`) that behaves like Thetis or ExpertSDR3.
  Details: [`tools/flexsim/README.md`](tools/flexsim/README.md).

## For developers

| Task | Command |
|---|---|
| Build the firmware | `pio run -s` |
| Build the simulation firmware | `pio run -s -e wt32_eth01_sim` |
| Flash over USB | `pio run -t upload` (needs the USB-to-serial adapter, IO0 to GND) |
| Firmware unit tests (PC) | `pio test -e native` |
| Web page tests (Playwright against mocks) | `cd web-tests && npm test` |
| Release files into `dist/` | `python tools/make_dist.py` |
| Code index | `python tools/gen_context.py` |

Project layout:

| Path | Contents |
|---|---|
| `src/` | firmware (Arduino, C++17): `core/` rules and protocols, `radio/` sources, `net/`, `web/` REST API, `app/` |
| `web/index.html` | the web page (built into the firmware) |
| `tools/serial-config.html` | USB setup page |
| `tools/flexsim/` | FlexRadio simulator |
| `web-tests/` | Playwright tests, device mock, load test |
| `test/` | firmware unit tests |
| `dist/` | release files (see [`dist/README.md`](dist/README.md)) |

More technical details: `.claude/context/architecture.md` and `.claude/context/workflows.md`.
