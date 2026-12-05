> superseded by ~/knowledge/proto/cat.md (2026-12-05); kept for history, do not extend.

# Serial CAT: Kenwood, Elecraft, Yaesu (ASCII), OM4000A RS232 input

source: vendor command references in `docs/cat/` (PDF + markitdown `.md`, grep these):
kenwood-ts480 (2003/11/28, radioamatore.info copy), kenwood-ts590s (passion-radio.fr copy), kenwood-ts590sg (kenwood.com,
B5A-0316-00 2014), kenwood-ts890 (kasc.kenwood.com, 2018-08-30), kenwood-ts990 (freebsd.org copy), elecraft-k3-kx3-kx2
(Rev G5 2019-02-20, ftp.elecraft.com), elecraft-k4 (Rev D12, ftp.elecraft.com), yaesu-ftdx101 (FTDX101D CAT OM 1904-A,
radioamatore.info), yaesu-ft991a (rigpix.com), yaesu-ftdx10 (rigpix.com), yaesu-ft710 (Japanese distributor CAT doc,
exseli.com; command tables ASCII). Hamlib master 1b47b605 (rigs/kenwood/*.c, rigs/yaesu/newcat.c + model files).
OM4000A manual pp. 11, 17-19 (manualshive.com/en/manual/om-power/om4000a/3895261).
retrieved: 2026-12-04
license: Hamlib LGPL (facts only, no code taken); vendor manuals: reference only.
not covered: FT-891 CAT reference (download blocked: rigreference.com; Hamlib facts only); Yaesu serial data format
(stop bits) is not in the CAT references' text (Hamlib: 8N2); OM4000A: which commands it sends/expects on RS232.

## Common (all three families)
- ASCII commands: 2-letter command + parameters + `;`. Read = command + `;` (e.g. `FA;`), answer = command + value + `;`.
- Kenwood/Elecraft frequency: 11 digits Hz (`FA00014195000;`). Yaesu: 9 digits (`FA014250000;`, FTDX101 CAT p. 1).
- FA/FB: Kenwood/Elecraft/most Yaesu = VFO A/B; TS-990S = Main band / Sub band (TS-990 ref "FA Main Band Frequency",
  "FB Sub Band Frequency"); FTDX101: FA = MAIN band (CAT p. 1 example).
- Auto information: `AI` command, all families (formats differ per model: Hamlib kenwood.c AI0/AI1/AI2, newcat AI0/AI1).

## Kenwood IF answer (Hamlib kenwood.c, TS-590SG ref p. 13)
- `IF` + 11-digit freq at [2..12]; [28] 0=RX 1=TX; [29] mode (MD codes); [30] VFO/function (FR/FT: 0=A 1=B 2=mem);
  [32] 0=simplex 1=split. Hamlib default if_len 37 (without ';').
- Antenna (Hamlib kenwood_get_ant): TS-990S `AN0` -> 7 chars, ant at offset 4; TS-890S `AN` -> 6 chars, offs 2;
  TS-590S/SG `AN` -> 5 chars, offs 2; others (TS-480, Elecraft K3/K3S/K4/KX3/KX2 via kenwood_get_ant) `AN` -> 3 chars.
  TS-590SG ref: "AN Selects the antenna connector ANT1/ANT2".
- AN answer layouts (command references, checked 2026-12-04): TS-590S/SG `AN P1 P2 P3;` P1 **0 = ANT1, 1 = ANT2**
  (0-based!), P2 RX ANT 0/1, P3 drive out 0/1; TS-890S `AN P1 P2 P3 P4;` P1 1/2; TS-990S `AN0 P1 P2 P3 P4;` P1 0 Main
  1 Sub, P2 1-4; FTDX101 `AN P1 P2 P4;` P1 0 Main 1 Sub, P2 1-3, P4 0; Elecraft K3/KX `ANn;` n 1/2. TS-480: AN not in
  the copy of its reference in docs/cat (Hamlib: 3 chars; 1-based assumed like Elecraft, unverified).

## Yaesu newcat (Hamlib newcat.c command table)
- AN (antenna) valid on FTDX101D/MP; not on FT-891, FT-991, FTDX10, FT-710 (Hamlib get_ant NULL for FTDX10/FT-710).
- FT (TX VFO) not on FT-891; FR not on FT-891/FT-991. FA, FB, IF, MD, TX, AI, ID, OI valid on all listed models.
- Menu "CAT RTS" 0: DISABLE 1: ENABLE (default 1): FT-991A menu 033, FTDX10 (CAT menu item 10), FTDX101 (item 13);
  "CAT RATE" 4800/9600/19200/38400 (FT-991A menu 031, FTDX10 item 08, FTDX101 item 11). FT-710: "CAT RTS" present (JP doc).

## Serial defaults per model (Hamlib caps: rate min-max, format, handshake)
TS-480 4800-115200 8N1 none; TS-590S/SG 4800-115200 8N1 hardware; TS-890S 4800-115200 8N1 none; TS-990S 4800-115200
8N1 hardware; K3/K3S/KX3/KX2 4800-38400 8N1 none; K4 4800-115200 8N1 none; FT-710 4800-115200 8N1 none; FT-891, FT-991,
FTDX10, FTDX101D/MP 4800-38400 8N2 hardware. All RIG_STATUS_STABLE.

## OM4000A RS232 ("TCVR" DB9)
- p. 11: "DB9 serial port RS232 for KENWOOD, YAESU and ELECRAFT TCVRs. Correct baud rate and type is required ... If both
  CI-V and TCVR cables are connected then CI-V disables RS232." PC DB9 port: PC uses the settings it would use with the TCVR.
- p. 17/18: CHOOSE TCVR (ICOM, ELECRAFT, KENWOOD, TEN-TEC, ORION, YAESU), BAUD RATE must match the TCVR; Yaesu: also STOP BIT.
  AUTO mode only with correct settings and an established connection; else "COMMUNICATION LOST" (p. 19).
