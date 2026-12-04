CAT Operation Reference Manual
YAESU MUSEN CO., LTD.

| CAT (C   |         |  A   |  T  |            | ) o        |     |
| -------- | ------- | ---- | --- | ---------- | ---------- | --- |
|          | ompuTer | ided |     | rAnsCeiver | perATion   |     |
| Overview |         |      |     |            | COnnectiOn |     |
The CAT (Computer Aided Transceiver) System in the
|     |     |     |     |     | ? ? ? | ?   |
| --- | --- | --- | --- | --- | ----- | --- |
FT-991A transceiver provides control of frequency,
VFO, memory, and other settings such as dual-
channel memories and diversity reception using an
external personal computer. This allows multiple
control operations to be fully automated with single  ? ? ? ? ?
mouse clicks, or keystroke operations on the computer
|     |     |     |     | Pin No. Pin Name | I/O | Function |
| --- | --- | --- | --- | ---------------- | --- | -------- |
keyboard.
|     |     |     |     | ? N/A | --- | --- |
| --- | --- | --- | --- | ----- | --- | --- |
Using the RS-232C Cable (Refer to figure 1) Outputs the Serial Data from
|     |     |     |     | ? SERIAL OUT | Output |     |
| --- | --- | --- | --- | ------------ | ------ | --- |
The FT-991A transceiver has a built-in level converter,  the transceiver to the computer.
Inputs the Serial Data from the
allowing direct connection from the rear-panel CAT jack  ? SERIAL IN Input
computer to the transceiver.
to the serial port of your computer without the need of
|     |     |     |     | ? N/A | --- | --- |
| --- | --- | --- | --- | ----- | --- | --- |
any external boxes.
|     |     |     |     | ? GND | --- | Signal Ground |
| --- | --- | --- | --- | ----- | --- | ------------- |
|     |     |     |     | ? N/A | --- | ---           |
When using the RS-232C cable, set Menu item “028
| GPS/232C SELECT” to “RS232C”. |     |     |     | ? RTS | --- | --- |
| ----------------------------- | --- | --- | --- | ----- | --- | --- |
|                               |     |     |     | ? CTS | --- | --- |
You will need a serial cable for connection to the RS-
|     |     |     |     | ? N/A | --- | --- |
| --- | --- | --- | --- | ----- | --- | --- |
232C (serial or COM port) connector on your computer.
Purchase a standard serial cable (not the so-called “null
modem” type), ensuring it has the correct gender and
number of pins (some serial COM port connectors use a
9-pin rather than 25-pin configuration). If your computer
uses a custom connector, you may have to construct the
Personal Computer
cable. In this case, refer to the technical documentation
supplied with your computer for correct data connection.
Using the USB Cable (Refer to figure 2)
Note: A USB driver is required for remote control from
FT-991A
COM
a computer. Download the driver from the Yaesu
website (http://www.yaesu.com).
The FT-991A transceiver has a built-in USB to Dual
UART Bridge, allowing direct connection from the
TAC/SPG
rear-panel USB jack to the USB jack of your computer
without the need of any external boxes.
You will need a USB cable to connect to the USB jack
| on your computer. |     |     |     |     | RS-232C “Straight” Cable |     |
| ----------------- | --- | --- | --- | --- | ------------------------ | --- |
Figure 1
YAESU MUSEN does not produce CAT System
operating software due to the wide variety of per-
Personal Computer
sonal computers and operating systems in use today.
However, the information provided in this chapter
explains the serial data structure and opcodes used
by the CAT system. This information, along with
FT-991A
the short programming examples, is intended to
help you start writing programs on your own. As
you become more familiar with CAT operation, you
| can customize programs for your operating needs  |     |     |     |     | USB |     |
| ------------------------------------------------ | --- | --- | --- | --- | --- | --- |
and utilize the full operating potential of this sys-
tem.
USB
USB Cable
Figure 2
|     |     |     | 1   |     | FT-991  CAT Operation Reference Book |     |
| --- | --- | --- | --- | --- | ------------------------------------ | --- |

CAT (C ompuTer A ided T rAnsCeiver ) o perATion
cOntrOl cOmmand
A computer control command is composed of an alpha- Parameters
betical command, various parameters, and the terminator Parameters are used to specify information necessary to
that signals the end of the control command. implement the desired command.
Example: Set the VFO-A frequency to 14.250000 MHz. The parameters to be used for each command are pre-
determined. The number of digits assigned to each
FA 014250000 ;
? ? ? parameter is also predetermined. Refer to the “Control
Command Parameter Terminator Command List” and the “Control Command Tables” to
configure the appropriate parameters.
There are three commands for the Ft-991a as shown
below: When configuring parameters, be careful not to make
the following mistakes.
Set command: Set a particular condition
(to the Ft-991a) For example,
Read command: Reads an answer when the correct parameter is “IS0+1000” (IF SHIFT):
(from the Ft-991a)
IS01000;
Answer command: Transmits a condition
Not enough parameters specified (No direction (+)
(from the Ft-991a)
given for the IF shift)
For example, note the following case of the FA com- IS0+100;
mand (Set the VFO-A frequency): Not enough digits (Only three frequency digits
given)
? To set the VFO-A frequency to 14.250000 MHz, the
following command is sent from the computer to the
IS0_+_1000;
Unnecessary characters between parameters
transceiver:
“FA014250000;” (Set command)
IS0+10000;
Too many digits (Five frequency digits given)
? To read the VFO-A frequency, the following com-
mand is sent from the computer to the transceiver: Note: If a particular parameter is not applicable to the
“FA;” (Read command) Ft-991a, the parameter digits should be filled using
? When the Read command above has been sent, the any character except the ASCII control codes (00 to
following command is returned to the computer: 1Fh) and the terminator (;).
“FA014250000;” (Answer command)
Terminator
Alphabetical Commands To signal the end of a command, it is necessary to use
A command consists of 2 alphabetical characters. a semicolon (;). The digit where this special character
must appear differs depending on the command used.
You may use either lower or upper case characters. The
commands available for this transceiver are listed in the
“PC Control Command Tables” on the following pages.
2 FT-991 CAT Operation Reference Book

| CAT (C |         |  A   |  T         |     | ) o      |     |     |
| ------ | ------- | ---- | ---------- | --- | -------- | --- | --- |
|        | ompuTer | ided | rAnsCeiver |     | perATion |     |     |
Command Function Set Read Ans. AI Command Function Set Read Ans. AI
| AB VFO-A TO VFO-B |     | O X X | X   | PA PRE-AMP (IPO) |     | O O O | O   |
| ----------------- | --- | ----- | --- | ---------------- | --- | ----- | --- |
| ANTENNA TUNER     |     |       |     | PLAY BACK        |     | O O O | X   |
|                   |     | O O O | O   | PB               |     |       |     |
AC CONTROL
|                     |     |       |     | PC POWER CONTROL    |     | O O O | O   |
| ------------------- | --- | ----- | --- | ------------------- | --- | ----- | --- |
| AG AF GAIN          |     | O O O | O   | SPEECH PROCESSOR    |     |       |     |
|                     |     |       |     | PL                  |     | O O O | O   |
| AI AUTO INFORMATION |     | O O O | X   | LEVEL               |     |       |     |
| VFO-A TO MEMORY     |     |       |     | PR SPEECH PROCESSOR |     | O O O | O   |
| AM                  |     | O X X | X   |                     |     |       |     |
| CHANNEL             |     |       |     | PS POWER SWITCH     |     | O O O | X   |
| BA VFO-B TO VFO-A   |     | O X X | X   | QI QMB STORE        |     | O X X | X   |
| BC AUTO NOTCH       |     | O O O | O   | QMB RECALL          |     | O X X | X   |
QR
| BAND DOWN       |     | O X X | X   |                   |     |       |     |
| --------------- | --- | ----- | --- | ----------------- | --- | ----- | --- |
| BD              |     |       |     | QS QUICK SPLIT    |     | O X X | X   |
| BI BREAK-IN     |     | O O O | O   | RA RF ATTENUATOR  |     | O O O | O   |
| BP MANUAL NOTCH |     | O O O | O   | RC CLAR CLEAR     |     | O X X | X   |
| BS BAND SELECT  |     | O X X | X   | RD CLAR DOWN      |     | O X X | X   |
| BU BAND UP      |     | O X X | X   | RG RF GAIN        |     | O O O | O   |
| BY BUSY         |     | X O O | O   | RADIO INFORMATION |     | X O O | O   |
RI
| CHANNEL UP/DOWN     |     | O X X | X   |                      |     |       |     |
| ------------------- | --- | ----- | --- | -------------------- | --- | ----- | --- |
| CH                  |     |       |     | NOISE REDUCTION      |     |       |     |
|                     |     |       |     | RL                   |     | O O O | O   |
| CN CTCSS/DCS NUMBER |     | O O O | O   | LEVEL                |     |       |     |
| CO CONTOUR          |     | O O O | O   | RM READ METER        |     | X O O | O   |
| CS CW SPOT          |     | O O O | O   | RS RADIO STATUS      |     | X O O | X   |
| CT CTCSS            |     | O O O | O   | RT CLAR              |     | O O O | O   |
| DA DIMMER           |     | O O O | X   | RU CLAR UP           |     | O X X | X   |
| DOWN                |     | O X X | X   | SCAN                 |     | O O O | O   |
| DN                  |     |       |     | SC                   |     |       |     |
| DT DATE AND TIME    |     | O O O | X   | SEMI BREAK-IN DELAY  |     |       |     |
|                     |     |       |     | SD                   |     | O O O | O   |
| ED ENCORDER DOWN    |     | O X X | X   | TIME                 |     |       |     |
| EK ENT KEY          |     | O X X | X   | SH WIDTH             |     | O O O | O   |
| EU ENCORDER UP      |     | O X X | X   | SM S METER           |     | X O O | X   |
| EX MENU             |     | O O O | O   | SQ SQUELCH LEVEL     |     | O O O | O   |
| FREQUENCY VFO-A     |     | O O O | O   | SV SWAP VFO          |     | O X X | X   |
FA
|                    |     |       |     | TXW               |     | O O O | O   |
| ------------------ | --- | ----- | --- | ----------------- | --- | ----- | --- |
| FB FREQUENCY VFO-B |     | O O O | O   | TS                |     |       |     |
| FS FAST STEP       |     | O O O | O   | TX TX SET         |     | O O O | O   |
| FT FUNCTION TX     |     | O O O | O   | UL UNLOCK         |     | X O O | O   |
| GT AGC FUNCTION    |     | O O O | O   | UP UP             |     | O X X | X   |
| ID IDENTIFICATION  |     | X O O | X   | VD VOX DELAY TIME |     | O O O | O   |
| INFORMATION        |     | X O O | O   | VG VOX GAIN       |     | O O O | O   |
IF
|                 |     |       |     | [V/M] KEY FUNCTION |     | O X X | X   |
| --------------- | --- | ----- | --- | ------------------ | --- | ----- | --- |
| IS IF-SHIFT     |     | O O O | O   | VM                 |     |       |     |
| KM KEYER MEMORY |     | O O O | X   | VX VOX             |     | O O O | O   |
| KP KEY PITCH    |     | O O O | O   | XT TX CLAR         |     | O O O | O   |
| KR KEYER        |     | O O O | O   | ZI ZERO IN         |     | O X X | X   |
| KS KEY SPEED    |     | O O O | O   |                    |     |       |     |
| CW KEYING       |     | O X X | X   |                    |     |       |     |
KY
| LK LOCK         |     | O O O | O   |     |     |     |     |
| --------------- | --- | ----- | --- | --- | --- | --- | --- |
| LM LOAD MESSEGE |     | O O O | X   |     |     |     |     |
MEMORY CHANNEL TO
| MA  |     | O X X | X   |     |     |     |     |
| --- | --- | ----- | --- | --- | --- | --- | --- |
VFO-A
| MC MEMORY CHANNEL |     | O O O | X   |     |     |     |     |
| ----------------- | --- | ----- | --- | --- | --- | --- | --- |
| MD MODE           |     | O O O | O   |     |     |     |     |
| MIC GAIN          |     | O O O | O   |     |     |     |     |
MG
| ML MONITOR LEVEL |     | O O O | O   |     |     |     |     |
| ---------------- | --- | ----- | --- | --- | --- | --- | --- |
| MR MEMORY READ   |     | X O O | X   |     |     |     |     |
| MS METER SW      |     | O O O | O   |     |     |     |     |
MEMORY CHANNEL
| MT  |     | O O O | X   |     |     |     |     |
| --- | --- | ----- | --- | --- | --- | --- | --- |
WRITE/TAG
| MW MEMORY WRITE |     | O X X | X   |     |     |     |     |
| --------------- | --- | ----- | --- | --- | --- | --- | --- |
| MOX SET         |     | O O O | O   |     |     |     |     |
MX
| NA NARROW        |     | O O O | O   |     |     |     |     |
| ---------------- | --- | ----- | --- | --- | --- | --- | --- |
| NB NOISE BLANKER |     | O O O | O   |     |     |     |     |
NOISE BLANKER
| NL  |     | O O O | O   |     |     |     |     |
| --- | --- | ----- | --- | --- | --- | --- | --- |
LEVEL
| NR NOISE REDUCTION |     | O O O | O   |     |     |     |     |
| ------------------ | --- | ----- | --- | --- | --- | --- | --- |
OPPOSITE BAND
| OI  |     | X O O | O   |     |     |     |     |
| --- | --- | ----- | --- | --- | --- | --- | --- |
NFORMATION
OFFSET (Repeater
|     |     | O O O | O   |     |     |     |     |
| --- | --- | ----- | --- | --- | --- | --- | --- |
OS Shift)
|     |     |     | 3   |     | FT-991  CAT Operation Reference Book |     |     |
| --- | --- | --- | --- | --- | ------------------------------------ | --- | --- |

|     | CAT (C |         |     |  A   |  T         |     | ) o      |
| --- | ------ | ------- | --- | ---- | ---------- | --- | -------- |
|     |        | ompuTer |     | ided | rAnsCeiver |     | perATion |
AB VFO-A TO VFO-B
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |
| --- | --- | ----- | ----- | ---- | --- | --- | --- |
Set
;
|     | A B |       |       |      |     |     |     |
| --- | --- | ----- | ----- | ---- | --- | --- | --- |
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |
Read
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |
| --- | --- | ----- | ----- | ---- | --- | --- | --- |
Answer
AC ANTENNA TUNER CONTROL
| Set | 1 2    | 3 4 5 | 6 7 8 | 9 10 | P1  0: Fixed  | P3  0: Tuner “OFF”              |     |
| --- | ------ | ----- | ----- | ---- | ------------- | ------------------------------- | --- |
|     |        |       |       |      | P2  0: Fixed  |   1: Tuner “ON”                 |     |
|     | A C P1 | P2 P3 | ;     |      |               |                                 |     |
|     |        |       |       |      |               |   2: Tuning Start / Tuning Stop |     |
|     | 1 2    | 3 4 5 | 6 7 8 | 9 10 |               |                                 |     |
Read
|     | A C | ;     |       |      |     |     |     |
| --- | --- | ----- | ----- | ---- | --- | --- | --- |
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |
Answer
|     | A C P1 | P2 P3 | ;   |     |     |     |     |
| --- | ------ | ----- | --- | --- | --- | --- | --- |
AG AF GAIN
|     | 1 2    | 3 4 5    | 6 7 8 | 9 10 | P1  0: Fixed  |     |     |
| --- | ------ | -------- | ----- | ---- | ------------- | --- | --- |
| Set |        |          |       |      | P2  000 - 255 |     |     |
|     | A G P1 | P2 P2 P2 | ;     |      |               |     |     |
|     | 1 2    | 3 4 5    | 6 7 8 | 9 10 |               |     |     |
Read
|     | A G P1 | ;     |       |      |     |     |     |
| --- | ------ | ----- | ----- | ---- | --- | --- | --- |
|     | 1 2    | 3 4 5 | 6 7 8 | 9 10 |     |     |     |
Answer
|     | A G P1 | P2 P2 P2 | ;   |     |     |     |     |
| --- | ------ | -------- | --- | --- | --- | --- | --- |
AI AUTO INFORMATION
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 | P1  0: Auto Information “OFF” |     |     |
| --- | --- | ----- | ----- | ---- | ----------------------------- | --- | --- |
Set
|     | A I P1 | ;     |       |      |   1: Auto Information “ON” |     |     |
| --- | ------ | ----- | ----- | ---- | -------------------------- | --- | --- |
|     | 1 2    | 3 4 5 | 6 7 8 | 9 10 |                            |     |     |
Read This parameter is set to “0” (OFF) automatically when the transceiver is turned “OFF”.
|     | A I | ;     |       |      |     |     |     |
| --- | --- | ----- | ----- | ---- | --- | --- | --- |
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |
Answer
|     | A I P1 | ;   |     |     |     |     |     |
| --- | ------ | --- | --- | --- | --- | --- | --- |
AM VFO-A TO MEMORY CHANNEL
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |
| --- | --- | ----- | ----- | ---- | --- | --- | --- |
Set
|     | A M | ;     |       |      |     |     |     |
| --- | --- | ----- | ----- | ---- | --- | --- | --- |
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |
Read
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |
| --- | --- | ----- | ----- | ---- | --- | --- | --- |
Answer
BA VFO-B TO VFO-A
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |
| --- | --- | ----- | ----- | ---- | --- | --- | --- |
Set
|     | B A | ;     |       |      |     |     |     |
| --- | --- | ----- | ----- | ---- | --- | --- | --- |
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |
Read
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |
| --- | --- | ----- | ----- | ---- | --- | --- | --- |
Answer
BC AUTO NOTCH
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 | P1  0: Fixed |     |     |
| --- | --- | ----- | ----- | ---- | ------------ | --- | --- |
Set
|     | B C P1 | P2 ;  |       |      | P2  0: Auto Notch “OFF” |     |     |
| --- | ------ | ----- | ----- | ---- | ----------------------- | --- | --- |
|     | 1 2    | 3 4 5 | 6 7 8 | 9 10 |   1: Auto Notch “ON”    |     |     |
Read
|     | B C P1 | ;     |       |      |     |     |     |
| --- | ------ | ----- | ----- | ---- | --- | --- | --- |
|     | 1 2    | 3 4 5 | 6 7 8 | 9 10 |     |     |     |
Answer
|     | P1  | P2 ; |     |     |     |     |     |
| --- | --- | ---- | --- | --- | --- | --- | --- |
|     | B C |      |     |     |     |     |     |
BD BAND DOWN
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 | P1  0: Fixed |     |     |
| --- | --- | ----- | ----- | ---- | ------------ | --- | --- |
Set
|     | B D P1 | ;     |       |      |     |     |     |
| --- | ------ | ----- | ----- | ---- | --- | --- | --- |
|     | 1 2    | 3 4 5 | 6 7 8 | 9 10 |     |     |     |
Read
| Answer | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |                                      |
| ------ | --- | ----- | ----- | ---- | --- | --- | ------------------------------------ |
|        |     |       |       |      | 4   |     | FT-991  CAT Operation Reference Book |

|     | CAT (C |         |     |  A   |  T         |     |     | ) o      |
| --- | ------ | ------- | --- | ---- | ---------- | --- | --- | -------- |
|     |        | ompuTer |     | ided | rAnsCeiver |     |     | perATion |
BI BREAK-IN
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |                       |     |     |     |
| --- | --- | ----- | ----- | ---- | --------------------- | --- | --- | --- |
| Set |     |       |       |      | P1  0: Break-in “OFF” |     |     |     |
|     | P1  | ;     |       |      |   1: Break-in “ON”    |     |     |     |
|     | B I |       |       |      |                       |     |     |     |
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |                       |     |     |     |
Read
|     | B I | ;     |       |      |     |     |     |     |
| --- | --- | ----- | ----- | ---- | --- | --- | --- | --- |
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |     |
Answer
|     | B I P1 | ;   |     |     |     |     |     |     |
| --- | ------ | --- | --- | --- | --- | --- | --- | --- |
BP MANUAL NOTCH
| Set    | 1 2    | 3 4 5    | 6 7 8 | 9 10 | P1  0: Fixed                  |     |     | P3  P2=0                         |
| ------ | ------ | -------- | ----- | ---- | ----------------------------- | --- | --- | -------------------------------- |
|        |        |          |       |      | P2  0: Manual NOTCH “ON/OFF”  |     |     |     000: “OFF”                   |
|        | B P P1 | P2 P3 P3 | P3 ;  |      |                               |     |     |                                  |
|        |        |          |       |      |   1: Manual NOTCH LEVEL       |     |     |     001: “ON”                    |
|        | 1 2    | 3 4 5    | 6 7 8 | 9 10 |                               |     |     |                                  |
| Read   |        |          |       |      |                               |     |     |   P2=1                           |
|        | B P P1 | P2 ;     |       |      |                               |     |     |                                  |
|        |        |          |       |      |                               |     |     |     001 - 320                    |
|        | 1 2    | 3 4 5    | 6 7 8 | 9 10 |                               |     |     |                                  |
| Answer |        |          |       |      |                               |     |     |     (NOTCH Frequency : x 10 Hz ) |
|        | B P P1 | P2 P3 P3 | P3 ;  |      |                               |     |     |                                  |
BS BAND SELECT
|        | 1 2    | 3 4 5 | 6 7 8 | 9 10 | P1  00: 1.8 MHz  | 06: 18 MHz    |     | 12: MW      |
| ------ | ------ | ----- | ----- | ---- | ---------------- | ------------- | --- | ----------- |
| Set    |        |       |       |      |   01: 3.5 MHz    | 07: 21 MHz    |     | 13: -       |
|        | B S P1 | P1 ;  |       |      |                  |               |     |             |
|        |        |       |       |      |   02: 5 MHz      | 08: 24.5 MHz  |     | 14: AIR     |
|        | 1 2    | 3 4 5 | 6 7 8 | 9 10 |                  |               |     |             |
| Read   |        |       |       |      |   03: 7 MHz      | 09: 28 MHz    |     | 15: 144 MHz |
|        |        |       |       |      |   04: 10 MHz     | 10: 50 MHz    |     | 16: 430 MHz |
|        | 1 2    | 3 4 5 | 6 7 8 | 9 10 |                  |               |     |             |
| Answer |        |       |       |      |   05: 14 MHz     | 11: GEN       |     |             |
BU BAND UP
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 | P1  0: Fixed |     |     |     |
| --- | --- | ----- | ----- | ---- | ------------ | --- | --- | --- |
Set
|     | B U P1 | ;     |       |      |     |     |     |     |
| --- | ------ | ----- | ----- | ---- | --- | --- | --- | --- |
|     | 1 2    | 3 4 5 | 6 7 8 | 9 10 |     |     |     |     |
Read
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |     |
| --- | --- | ----- | ----- | ---- | --- | --- | --- | --- |
Answer
BY BUSY
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 | P1  0: RX BUSY “OFF” |     |     |     |
| --- | --- | ----- | ----- | ---- | -------------------- | --- | --- | --- |
Set
  1: RX BUSY “ON”
P2  0: Fixed
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |     |
| --- | --- | ----- | ----- | ---- | --- | --- | --- | --- |
Read
|     | B Y | ;     |       |      |     |     |     |     |
| --- | --- | ----- | ----- | ---- | --- | --- | --- | --- |
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |     |
Answer
|     | B Y P1 | P2 ; |     |     |     |     |     |     |
| --- | ------ | ---- | --- | --- | --- | --- | --- | --- |
CH CHANNEL UP/DOWN
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 | P1  0: Memory Channel “UP” |     |     |     |
| --- | --- | ----- | ----- | ---- | -------------------------- | --- | --- | --- |
Set
|     | C H P1 | ;     |       |      |   1: Memory Channel “DOWN” |     |     |     |
| --- | ------ | ----- | ----- | ---- | -------------------------- | --- | --- | --- |
|     | 1 2    | 3 4 5 | 6 7 8 | 9 10 |                            |     |     |     |
Read
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |     |
| --- | --- | ----- | ----- | ---- | --- | --- | --- | --- |
Answer
CN CTCSS TONE FREQUENCY
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 | P1  0: Fixed |     |     |     |
| --- | --- | ----- | ----- | ---- | ------------ | --- | --- | --- |
Set
|     | C N P1 | P2 P3 P3 | P3 ;  |      | P2  0: CTCSS |     |     |     |
| --- | ------ | -------- | ----- | ---- | ------------ | --- | --- | --- |
|     | 1 2    | 3 4 5    | 6 7 8 | 9 10 |   1: DCS     |     |     |     |
Read P3  P2=0  000 - 049: Tone Frequency Number (See Table 1)
|     | C N P1 | P2 ;  |       |      |                                                  |     |     |     |
| --- | ------ | ----- | ----- | ---- | ------------------------------------------------ | --- | --- | --- |
|     |        |       |       |      |   P2=1  000 - 103: DCS Code Number (See Table 2) |     |     |     |
|     | 1 2    | 3 4 5 | 6 7 8 | 9 10 |                                                  |     |     |     |
Answer
|     | P1  | P2 P3 P3 | P3 ; |     |     |     |     |     |
| --- | --- | -------- | ---- | --- | --- | --- | --- | --- |
|     | C N |          |      |     |     |     |     |     |
CO CONTOUR
1 2 3 4 5 6 7 8 9 10 P1  0: Fixed  P3  P2=0 0000: CONTOUR “OFF”
Set
C O P1 P2 P3 P3 P3 P3 ; P2  0: CONTOUR “ON/OFF”      0001: CONTOUR “ON”
|        |        |          |       |      |   1: CONTOUR FREQ  |     |   P2=1 0010 - 3200                                 |                                 |
| ------ | ------ | -------- | ----- | ---- | ------------------ | --- | -------------------------------------------------- | ------------------------------- |
|        | 1 2    | 3 4 5    | 6 7 8 | 9 10 |                    |     |                                                    |                                 |
| Read   |        |          |       |      |   2: APF “ON/OFF”  |     |                                                    | (CONTOUR Frequency:10 - 3200Hz) |
|        | C O P1 | P2 ;     |       |      |   3: APF FREQ      |     |   P2=2 0000: APF “OFF”                             |                                 |
|        |        |          |       |      |                    |     |                                                    | 0001: APF “ON”                  |
| Answer | 1 2    | 3 4 5    | 6 7 8 | 9 10 |                    |     |                                                    |                                 |
|        |        |          |       |      |                    |     |   P2=3 0000 - 0050 (APF Frequency: -250 - 250 Hz ) |                                 |
|        | C O P1 | P2 P3 P3 | P3 P3 | ;    |                    |     |                                                    |                                 |
|        |        |          |       |      | 5                  |     | FT-991                                             |  CAT Operation Reference Book   |

|     | CAT (C |         |     |  A   |  T         |     | ) o |          |     |
| --- | ------ | ------- | --- | ---- | ---------- | --- | --- | -------- | --- |
|     |        | ompuTer |     | ided | rAnsCeiver |     |     | perATion |     |
CS CW SPOT
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |            |     |     |     |     |
| --- | --- | ----- | ----- | ---- | ---------- | --- | --- | --- | --- |
| Set |     |       |       |      | P1  0: OFF |     |     |     |     |
|     | P1  | ;     |       |      |   1: ON    |     |     |     |     |
|     | C S |       |       |      |            |     |     |     |     |
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |            |     |     |     |     |
Read
|     | C S | ;     |       |      |     |     |     |     |     |
| --- | --- | ----- | ----- | ---- | --- | --- | --- | --- | --- |
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |     |     |
Answer
|     | C S P1 | ;   |     |     |     |     |     |     |     |
| --- | ------ | --- | --- | --- | --- | --- | --- | --- | --- |
CT CTCSS
| Set | 1 2 | 3 4 5 | 6 7 8 | 9 10 | P1  0: Fixed |     |     |     |     |
| --- | --- | ----- | ----- | ---- | ------------ | --- | --- | --- | --- |
P2  0: CTCSS “OFF”
|     | C T P1 | P2 ; |     |     |     |     |     |     |     |
| --- | ------ | ---- | --- | --- | --- | --- | --- | --- | --- |
  1: CTCSS ENC/DEC
|      | 1 2    | 3 4 5 | 6 7 8 | 9 10 |                |     |     |     |     |
| ---- | ------ | ----- | ----- | ---- | -------------- | --- | --- | --- | --- |
| Read |        |       |       |      |   2: CTCSS ENC |     |     |     |     |
|      | C T P1 | ;     |       |      |                |     |     |     |     |
  3: DCS ENC/DEC
|        | 1 2    | 3 4 5 | 6 7 8 | 9 10 |              |     |     |     |     |
| ------ | ------ | ----- | ----- | ---- | ------------ | --- | --- | --- | --- |
| Answer |        |       |       |      |   4: DCS ENC |     |     |     |     |
|        | C T P1 | P2 ;  |       |      |              |     |     |     |     |
Table 1 (CTCSS Tone Chart)
000 67.0 Hz 009 91.5 Hz 018 123.0 Hz 027 162.2 Hz 036 189.9 Hz 045 229.1 Hz
001 69.3 Hz 010 94.8 Hz 019 127.3 Hz 028 165.5 Hz 037 192.8 Hz 046 233.6 Hz
002 71.9 Hz 011 97.4 Hz 020 131.8 Hz 029 167.9 Hz 038 196.6 Hz 047 241.8 Hz
003 74.4 Hz 012 100.0 Hz 021 136.5 Hz 030 171.3 Hz 039 199.5 Hz 048 250.3 Hz
004 77.0 Hz 013 103.5 Hz 022 141.3 Hz 031 173.8 Hz 040 203.5 Hz 049 254.1 Hz
005 79.7 Hz 014 107.2 Hz 023 146.2 Hz 032 177.3 Hz 041 206.5 Hz - -
006 82.5 Hz 015 110.9 Hz 024 151.4 Hz 033 179.9 Hz 042 210.7 Hz - -
007 85.4 Hz 016 114.8 Hz 025 156.7 Hz 034 183.5 Hz 043 218.1 Hz - -
008 88.5 Hz 017 118.8 Hz 026 159.8 Hz 035 186.2 Hz 044 225.7 Hz - -
Table 2 (DCS Code Chart)
|     | 000 023 | 015 | 074 030 | 165 | 045 261 | 060 356 | 075 | 462 | 090 627 |
| --- | ------- | --- | ------- | --- | ------- | ------- | --- | --- | ------- |
|     | 001 025 | 016 | 114 031 | 172 | 046 263 | 061 364 | 076 | 464 | 091 631 |
|     | 002 026 | 017 | 115 032 | 174 | 047 265 | 062 365 | 077 | 465 | 092 632 |
|     | 003 031 | 018 | 116 033 | 205 | 048 266 | 063 371 | 078 | 466 | 093 654 |
|     | 004 032 | 019 | 122 034 | 212 | 049 271 | 064 411 | 079 | 503 | 094 662 |
|     | 005 036 | 020 | 125 035 | 223 | 050 274 | 065 412 | 080 | 506 | 095 664 |
|     | 006 043 | 021 | 131 036 | 225 | 051 306 | 066 413 | 081 | 516 | 096 703 |
|     | 007 047 | 022 | 132 037 | 226 | 052 311 | 067 423 | 082 | 523 | 097 712 |
|     | 008 051 | 023 | 134 038 | 243 | 053 315 | 068 431 | 083 | 526 | 098 723 |
|     | 009 053 | 024 | 143 039 | 244 | 054 325 | 069 432 | 084 | 532 | 099 731 |
|     | 010 054 | 025 | 145 040 | 245 | 055 331 | 070 445 | 085 | 546 | 100 732 |
|     | 011 065 | 026 | 152 041 | 246 | 056 332 | 071 446 | 086 | 565 | 101 734 |
|     | 012 071 | 027 | 155 042 | 251 | 057 343 | 072 452 | 087 | 606 | 102 743 |
|     | 013 072 | 028 | 156 043 | 252 | 058 346 | 073 454 | 088 | 612 | 103 754 |
|     | 014 073 | 029 | 162 044 | 255 | 059 351 | 074 455 | 089 | 624 | - -     |
DA DIMMER
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 | P1  00: Fixed |     |     |     |     |
| --- | --- | ----- | ----- | ---- | ------------- | --- | --- | --- | --- |
Set
|     | D A P1 | P1 P2 P2 | P3 P3 | ;    | P2  01 - 02: LED Indicators Brightness Level |     |     |     |     |
| --- | ------ | -------- | ----- | ---- | -------------------------------------------- | --- | --- | --- | --- |
|     | 1 2    | 3 4 5    | 6 7 8 | 9 10 | P3  00 - 15: TFT Display Brightness Level    |     |     |     |     |
Read
|     | D A | ;     |       |      |     |     |     |     |     |
| --- | --- | ----- | ----- | ---- | --- | --- | --- | --- | --- |
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |     |     |
Answer
|     | D A P1 | P1 P2 P2 | P3 P3 | ;   |     |     |     |     |     |
| --- | ------ | -------- | ----- | --- | --- | --- | --- | --- | --- |
DN MIC DWN
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |     |     |
| --- | --- | ----- | ----- | ---- | --- | --- | --- | --- | --- |
Set
|     | D N | ;     |       |      |     |     |     |     |     |
| --- | --- | ----- | ----- | ---- | --- | --- | --- | --- | --- |
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |     |     |
Read
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |     |     |
| --- | --- | ----- | ----- | ---- | --- | --- | --- | --- | --- |
Answer
DT DATE AND TIME
|     | 1 2 | 3 4 5 | 6 7 ~ | n-1 n | P1  0: Date |     |     |     |     |
| --- | --- | ----- | ----- | ----- | ----------- | --- | --- | --- | --- |
Set
|     | D T P1 | P2 P2 P2 | P2 ~  | P2 ; |   1: Time (UTC)                    |     |     |     |     |
| --- | ------ | -------- | ----- | ---- | ---------------------------------- | --- | --- | --- | --- |
|     | 1 2    | 3 4 5    | 6 7 8 | 9 10 |   2: Time differential (Time Zone) |     |     |     |     |
Read
|     | P1  | ;   |     |     | P2  P1=0  yyyymmdd (Year/Month/Date)                     |     |     |     |     |
| --- | --- | --- | --- | --- | -------------------------------------------------------- | --- | --- | --- | --- |
|     | D T |     |     |     |   P1=1  hhmmss (Hour/Minute/Second, 24 hour time system) |     |     |     |     |
1 2 3 4 5 6 7 ~ n-1 n   P1=2  -hhmm or +hhmm (Hour/Minute, -12:00 - +14:00, 30 minute increments)
Answer
|     | D T P1 | P2 P2 P2 | P2 ~ | P2 ; |     |     |        |                               |     |
| --- | ------ | -------- | ---- | ---- | --- | --- | ------ | ----------------------------- | --- |
|     |        |          |      |      | 6   |     | FT-991 |  CAT Operation Reference Book |     |

|     | CAT (C |     |         |     |  A  |      |  T         |     | ) o |          |     |
| --- | ------ | --- | ------- | --- | --- | ---- | ---------- | --- | --- | -------- | --- |
|     |        |     | ompuTer |     |     | ided | rAnsCeiver |     |     | perATion |     |
ED ENCORDER DOWN
|     | 1   | 2 3 | 4     | 5 6 | 7 8 | 9 10 |                     |     |     |     |     |
| --- | --- | --- | ----- | --- | --- | ---- | ------------------- | --- | --- | --- | --- |
| Set |     |     |       |     |     |      | P1  0: MAIN ENCODER |     |     |     |     |
|     |     | P1  | P2 P2 | ;   |     |      |   1: SUB ENCODER    |     |     |     |     |
|     | E   | D   |       |     |     |      |                     |     |     |     |     |
  8: MULTI ENCODER
|      | 1   | 2 3 | 4   | 5 6 | 7 8 | 9 10 |                              |     |     |     |     |
| ---- | --- | --- | --- | --- | --- | ---- | ---------------------------- | --- | --- | --- | --- |
| Read |     |     |     |     |     |      | P2  01 - 99: Frequency Steps |     |     |     |     |
  01 : (Fixed) Step (Except when encoder function is set to “frequency”)
|     | 1   | 2 3 | 4   | 5 6 | 7 8 | 9 10 |     |     |     |     |     |
| --- | --- | --- | --- | --- | --- | ---- | --- | --- | --- | --- | --- |
Answer
EK ENT KEY
| Set | 1   | 2 3 | 4   | 5 6 | 7 8 | 9 10 |     |     |     |     |     |
| --- | --- | --- | --- | --- | --- | ---- | --- | --- | --- | --- | --- |
|     | E   | K ; |     |     |     |      |     |     |     |     |     |
|     | 1   | 2 3 | 4   | 5 6 | 7 8 | 9 10 |     |     |     |     |     |
Read
|     | 1   | 2 3 | 4   | 5 6 | 7 8 | 9 10 |     |     |     |     |     |
| --- | --- | --- | --- | --- | --- | ---- | --- | --- | --- | --- | --- |
Answer
EU ENCORDER UP
|     | 1   | 2 3  | 4     | 5 6 | 7 8 | 9 10 |                     |     |     |     |     |
| --- | --- | ---- | ----- | --- | --- | ---- | ------------------- | --- | --- | --- | --- |
| Set |     |      |       |     |     |      | P1  0: MAIN ENCODER |     |     |     |     |
|     | E   | U P1 | P2 P2 | ;   |     |      |   1: SUB ENCODER    |     |     |     |     |
  8: MULTI ENCODER
|      | 1   | 2 3 | 4   | 5 6 | 7 8 | 9 10 |                              |     |     |     |     |
| ---- | --- | --- | --- | --- | --- | ---- | ---------------------------- | --- | --- | --- | --- |
| Read |     |     |     |     |     |      | P2  01 - 99: Frequency Steps |     |     |     |     |
  01 : (Fixed) Step (Except when encoder function is set to “frequency”)
|     | 1   | 2 3 | 4   | 5 6 | 7 8 | 9 10 |     |     |     |     |     |
| --- | --- | --- | --- | --- | --- | ---- | --- | --- | --- | --- | --- |
Answer
EX MENU
|     | 1   | 2 3 | 4     | 5 6   | 7 ~ | n-1 n |                               |     |     |     |     |
| --- | --- | --- | ----- | ----- | --- | ----- | ----------------------------- | --- | --- | --- | --- |
| Set |     |     |       |       |     |       | P1  : 001 - 153 (MENU Number) |     |     |     |     |
|     |     | P1  | P1 P1 | P2 P2 | P2  |       | P2  : Parameter (See Table)   |     |     |     |     |
|     | E   | X   |       |       | ~   | ;     |                               |     |     |     |     |
|     | 1   | 2 3 | 4     | 5 6   | 7 8 | 9 10  |                               |     |     |     |     |
Read
|     | E   | X P1 | P1 P1 | ;   |     |       |     |     |     |     |     |
| --- | --- | ---- | ----- | --- | --- | ----- | --- | --- | --- | --- | --- |
|     | 1   | 2 3  | 4     | 5 6 | 7 ~ | n-1 n |     |     |     |     |     |
Answer
|     | E   | X P1     | P1 P1 | P2 P2 | ~ P2 | ;   |     |     |     |     |        |
| --- | --- | -------- | ----- | ----- | ---- | --- | --- | --- | --- | --- | ------ |
| P1  |     | Function |       |       |      |     |     | P2  |     |     | Digits |
001 AGC FAST DELAY 20 ~ 4000 msec (P2= 0020 ~ 4000, 20 msec/step) 4
002 AGC MID DELAY 20 ~ 4000 msec (P2= 0020 ~ 4000, 20 msec/step) 4
003 AGC SLOW DELAY 20 ~ 4000 msec (P2= 0020 ~ 4000, 20 msec/step) 4
| 004 HOME FUNCTION      |     |     |     | 0: SCOPE     1: FUNCTION |     |     |     |     |     |     | 1   |
| ---------------------- | --- | --- | --- | ------------------------ | --- | --- | --- | --- | --- | --- | --- |
| 005 MY CALL INDICATION |     |     |     | 0 ~ 5 sec                |     |     |     |     |     |     | 1   |
006 DISPLAY COLOR 0: BLUE   1: GRAY   2: GREEN   3: ORANGE   4: PURPLE   5: RED   6: SKY BLUE 1
| 007 DIMMER LED |     |     |     | 0: 1     1: 2 |     |     |     |     |     |     | 1   |
| -------------- | --- | --- | --- | ------------- | --- | --- | --- | --- | --- | --- | --- |
| 008 DIMMER TFT |     |     |     | 00 ~ 15       |     |     |     |     |     |     | 2   |
009 BAR MTR PEAK HOLD 0: OFF     1: 0.5 sec     2: 1.0 sec     3: 2.0 sec 1
| 010 DVS RX OUT LEVEL |     |     |     | 0 ~ 100 (P2 = 000 ~ 100) |     |     |     |     |     |     | 3   |
| -------------------- | --- | --- | --- | ------------------------ | --- | --- | --- | --- | --- | --- | --- |
| 011 DVS TX OUT LEVEL |     |     |     | 0 ~ 100 (P2 = 000 ~ 100) |     |     |     |     |     |     | 3   |
012 KEYER TYPE 0: OFF     1: BUG     2: ELEKEY-A     3: ELEKEY-B     4: ELEKEY-Y     5: ACS 1
| 013 KEYER DOT/DASH |     |     |     | 0: NORMAL     1: REVERSE |     |     |     |     |     |     | 1   |
| ------------------ | --- | --- | --- | ------------------------ | --- | --- | --- | --- | --- | --- | --- |
| 014 CW WEIGHT      |     |     |     | 2.5 ~ 4.5 (P2 = 25 ~ 45) |     |     |     |     |     |     | 2   |
015 BEACON INTERVAL OFF / 1 ~ 690 sec (P2 = 000 ~ 690, 000: OFF) 3
016 NUMBER STYLE 0: 1290     1: AUNO     2: AUNT     3: A2NO     4: A2NT     5: 12NO     6: 12NT 1
| 017 CONTEST NUMBER  |     |     |     | 0000 ~ 9999                        |     |     |     |     |     |     | 4   |
| ------------------- | --- | --- | --- | ---------------------------------- | --- | --- | --- | --- | --- | --- | --- |
| 018 CW MEMORY 1     |     |     |     | 0: TEXT     1: MESSAGE             |     |     |     |     |     |     | 1   |
| 019 CW MEMORY 2     |     |     |     | 0: TEXT     1: MESSAGE             |     |     |     |     |     |     | 1   |
| 020 CW MEMORY 3     |     |     |     | 0: TEXT     1: MESSAGE             |     |     |     |     |     |     | 1   |
| 021 CW MEMORY 4     |     |     |     | 0: TEXT     1: MESSAGE             |     |     |     |     |     |     | 1   |
| 022 CW MEMORY 5     |     |     |     | 0: TEXT     1: MESSAGE             |     |     |     |     |     |     | 1   |
| 023 NB WIDTH        |     |     |     | 0: 1 ms     1: 3 ms     2: 10 ms   |     |     |     |     |     |     | 1   |
| 024 NB REJECTION    |     |     |     | 0: 10 dB     1: 30 dB     2: 50 dB |     |     |     |     |     |     | 1   |
| 025 NB LEVEL        |     |     |     | 0 ~ 10 (P2 = 00 ~ 10)              |     |     |     |     |     |     | 2   |
| 026 BEEP LEVEL      |     |     |     | 0 ~ 100 (P2 = 000 ~ 100)           |     |     |     |     |     |     | 3   |
| 027 TIME ZONE       |     |     |     | UTC –12:00 ~ +14:00                |     |     |     |     |     |     | 5   |
| 028 GPS/232C SELECT |     |     |     | 0: GPS1     1: GPS2     3: RS232C  |     |     |     |     |     |     | 1   |
029 232C RATE 0: 4800 bps  1: 9600 bps  2: 19200 bps  3: 38400 bps 1
030 232C TOT 0: 10 msec  1: 100 msec  2: 1000 msec  3: 3000 msec 1
031 CAT RATE 0: 4800 bps  1: 9600 bps  2: 19200 bps  3: 38400 bps 1
032 CAT TOT 0: 10 msec  1: 100 msec  2: 1000 msec  3: 3000 msec 1
| 033 CAT RTS   |     |     |     | 0: DISABLE     1: ENABLE |     |     |     |     |     |     | 1   |
| ------------- | --- | --- | --- | ------------------------ | --- | --- | --- | --- | --- | --- | --- |
| 034 MEM GROUP |     |     |     | 0: DISABLE     1: ENABLE |     |     |     |     |     |     | 1   |
035 QUICK SPLIT FREQ –20 kHz ~ +00 (or –00) ~ +20 kHz (P2= –20 ~ +00 or –00 ~ +20) 3
| 036 TX TOT          |     |     |     | 0 (OFF) ~ 30 min (P2= 00 ~ 30) |     |     |     |     |     |     | 2   |
| ------------------- | --- | --- | --- | ------------------------------ | --- | --- | --- | --- | --- | --- | --- |
| 037 MIC SCAN        |     |     |     | 0: DISABLE     1: ENABLE       |     |     |     |     |     |     | 1   |
| 038 MIC SCAN RESUME |     |     |     | 0: PAUSE     1: TIME           |     |     |     |     |     |     | 1   |
039 REF FREQ ADJ –25 ~ +00 (or –00) ~ +25  (P2= –25 ~ +00 or –00 ~ +25) 3
| 040 CLAR MODE SELECT |     |     |     | 0: RX     1: TX     2: TRX |     |     |     |     |     |     | 1   |
| -------------------- | --- | --- | --- | -------------------------- | --- | --- | --- | --- | --- | --- | --- |
041 AM LCUT FREQ 00: OFF     01: 100 Hz ~ 19: 1000 Hz (50 Hz steps) 2
| 042 AM LCUT SLOPE |     |     |     | 0: 6 dB/oct     1: 18 dB/oct |     |     |     |     |        |                               | 1   |
| ----------------- | --- | --- | --- | ---------------------------- | --- | --- | --- | --- | ------ | ----------------------------- | --- |
|                   |     |     |     |                              |     |     | 7   |     | FT-991 |  CAT Operation Reference Book |     |

| CAT (C |          |         |  A   |  T         | ) o |          |        |
| ------ | -------- | ------- | ---- | ---------- | --- | -------- | ------ |
|        |          | ompuTer | ided | rAnsCeiver |     | perATion |        |
| P1     | Function |         |      |            | P2  |          | Digits |
043 AM HCUT FREQ 00: OFF     01: 700 Hz ~ 67: 4000 Hz (50 Hz steps) 2
| 044 AM HCUT SLOPE  |     | 0: 6 dB/oct     1: 18 dB/oct  |     |     |     |     | 1   |
| ------------------ | --- | ----------------------------- | --- | --- | --- | --- | --- |
| 045 AM MIC SELECT  |     | 0: MIC     1: REAR            |     |     |     |     | 1   |
| 046 AM OUT LEVEL   |     | 0 ~ 100 (P2 = 000 ~ 100)      |     |     |     |     | 3   |
| 047 AM PTT SELECT  |     | 0: DAKY     1: RTS     2: DTR |     |     |     |     | 1   |
| 048 AM PORT SELECT |     | 0: DATA     1: USB            |     |     |     |     | 1   |
| 049 AM DATA GAIN   |     | 0 ~ 100 (P2 = 000 ~ 100)      |     |     |     |     | 3   |
050 CW LCUT FREQ 00: OFF     01: 100 Hz ~ 19: 1000 Hz (50 Hz steps) 2
| 051 CW LCUT SLOPE |     | 0: 6 dB/oct     1: 18 dB/oct |     |     |     |     | 1   |
| ----------------- | --- | ---------------------------- | --- | --- | --- | --- | --- |
052 CW HCUT FREQ 00: OFF     01: 700 Hz ~ 67: 4000 Hz (50 Hz steps) 2
| 053 CW HCUT SLOPE |     | 0: 6 dB/oct     1: 18 dB/oct          |     |     |     |     | 1   |
| ----------------- | --- | ------------------------------------- | --- | --- | --- | --- | --- |
| 054 CW OUT LEVEL  |     | 0 ~ 100 (P2 = 000 ~ 100)              |     |     |     |     | 3   |
| 055 CW AUTO MODE  |     | 0: OFF     1: 50 MHz     2: ON        |     |     |     |     | 1   |
| 056 CW BK-IN TYPE |     | 0: SEMI BREAK-IN     1: FULL BREAK-IN |     |     |     |     | 1   |
057 CW BK-IN DELAY 30 ~ 3000 msec (P2 = 0030 ~ 3000, 10 msec/step) 4
058 CW WAVE SHAPE 0: 1 msec     1: 2 msec     2: 4 msec     3: 6 msec 1
| 059 CW FREQ DISPLAY |     | 0: DIRECT FREQ     1: PITCH OFFSET       |     |     |     |     | 1   |
| ------------------- | --- | ---------------------------------------- | --- | --- | --- | --- | --- |
| 060 PC KEYING       |     | 0: OFF     1: DAKY     2: RTS     3: DTR |     |     |     |     | 1   |
061 QSK DELAY TIME 0: 15 msec     1: 20 msec     2: 25 mesc     3: 30 msec 1
| 062 DATA MODE |     | 0: PSK     1: OTHER                      |     |     |     |     | 1   |
| ------------- | --- | ---------------------------------------- | --- | --- | --- | --- | --- |
| 063 PSK TONE  |     | 0: 1000 Hz     1: 1500 Hz     2: 2000 Hz |     |     |     |     | 1   |
064 OTHER DISP (SSB) –3000 Hz ~ 0 ~ +3000 Hz (P2 = –3000 ~ –0000 or +0000 ~ +3000, 10 Hz steps) 5
065 OTHER SHIFT (SSB) –3000 Hz ~ 0 ~ +3000 Hz (P2 = –3000 ~ –0000 or +0000 ~ +3000, 10 Hz steps) 5
066 DATA LCUT FREQ 00: OFF     01: 100 Hz ~ 19: 1000 Hz (50 Hz steps) 2
| 067 DATA LCUT SLOPE |     | 0: 6 dB/oct     1: 18 dB/oct |     |     |     |     | 1   |
| ------------------- | --- | ---------------------------- | --- | --- | --- | --- | --- |
068 DATA HCUT FREQ 00: OFF     01: 700 Hz ~ 67: 4000 Hz (50 Hz steps) 1
| 069 DATA HCUT SLOPE    |     | 0: 6 dB/oct     1: 18 dB/oct  |     |     |     |     | 2   |
| ---------------------- | --- | ----------------------------- | --- | --- | --- | --- | --- |
| 070 DATA IN SELECT     |     | 0: MIC     1: REAR            |     |     |     |     | 1   |
| 071 DATA PTT SELECT    |     | 0: DAKY     1: RTS     2: DTR |     |     |     |     | 1   |
| 072 DATA PORT SELECT   |     | 1: DATA     2: USB            |     |     |     |     | 1   |
| 073 DATA OUT LEVEL     |     | 0 ~ 100 (P2 = 000 ~ 100)      |     |     |     |     | 3   |
| 074 FM MIC SELECT      |     | 0: MIC     1: REAR            |     |     |     |     | 1   |
| 075 FM OUT LEVEL       |     | 0 ~ 100 (P2 = 000 ~ 100)      |     |     |     |     | 3   |
| 076 FM PKT PTT SELECT  |     | 0: DAKY     1: RTS     2: DTR |     |     |     |     | 1   |
| 077 FM PKT PORT SELECT |     | 1: DATA     2: USB            |     |     |     |     | 1   |
| 078 FM PKT TX GAIN     |     | 0 ~ 100 (P2 = 000 ~ 100)      |     |     |     |     | 3   |
| 079 FM PKT MODE        |     | 0: 1200     1: 9600           |     |     |     |     | 1   |
080 RPT SHIFT 28MHz 0 ~ 1000 kHz (P2 = 0000 ~ 1000, 10 kHz/step) 4
081 RPT SHIFT 50MHz 0 ~ 4000 kHz (P2 = 0000 ~ 4000, 10 kHz/step) 4
082 RPT SHIFT 144MHz 0 ~ 4000 kHz (P2 = 0000 ~ 4000, 10 kHz/step) 4
083 RPT SHIFT 430MHz 0 ~ 10000 kHz (P2 = 0000 ~ 10000, 10 kHz/step) 5
| 084 ARS 144MHz |     | 0: OFF     1: ON |     |     |     |     | 1   |
| -------------- | --- | ---------------- | --- | --- | --- | --- | --- |
| 085 ARS 430MHz |     | 0: OFF     1: ON |     |     |     |     | 1   |
086 DCS POLARITY 0: Tn-Rn     1: Tn-Riv     2: Tiv-Rn     3: Tiv-Riv 1
| 087 RADIO ID  |     | - - - - - - - - - -         |     |     |     |     | -   |
| ------------- | --- | --------------------------- | --- | --- | --- | --- | --- |
| 088 GM DISPLY |     | 0: DISTANCE     1: STRENGTH |     |     |     |     | 1   |
| 089 DISTANCE  |     | 0: km     1: mile           |     |     |     |     | 1   |
090 AMS TX MODE 0: AUTO     1: MANUAL     2: DN     3: VW     4: ANALOG 1
| 091 STANDBY BEEP |     | 0: OFF     1: ON |     |     |     |     | 1   |
| ---------------- | --- | ---------------- | --- | --- | --- | --- | --- |
092 RTTY LCUT FREQ 00: OFF     01: 100 Hz ~ 19: 1000Hz (50 Hz steps) 2
| 093 RTTY LCUT SLOPE |     | 0: 6 dB/oct     1: 18 dB/oct |     |     |     |     | 1   |
| ------------------- | --- | ---------------------------- | --- | --- | --- | --- | --- |
094 RTTY HCUT FREQ 00: OFF     01: 700 Hz ~ 67: 4000Hz (50 Hz steps) 2
| 095 RTTY HCUT SLOPE  |     | 0: 6 dB/oct     1: 18 dB/oct   |     |     |     |     | 1   |
| -------------------- | --- | ------------------------------ | --- | --- | --- | --- | --- |
| 096 RTTY SHIFT PORT  |     | 0: SHIFT     1: DTR     2: RTS |     |     |     |     | 1   |
| 097 RTTY POLARITY-RX |     | 0: NORMAL     1: REVERSE       |     |     |     |     | 1   |
| 098 RTTY POLARITY-TX |     | 0: NORMAL     1: REVERSE       |     |     |     |     | 1   |
| 099 RTTY OUT LEVEL   |     | 0 ~ 100 (P2 = 000 ~ 100)       |     |     |     |     | 3   |
100 RTTY SHIFT FREQ 1: 170 Hz     1: 200 Hz     2: 425 Hz     3: 850 Hz 1
| 101 RTTY MARK FREQ |     | 1: 1275 Hz     2: 2125 Hz |     |     |     |     | 1   |
| ------------------ | --- | ------------------------- | --- | --- | --- | --- | --- |
102 SSB LCUT FREQ 00: OFF     01: 100 Hz ~ 19: 1000 Hz (50 Hz steps) 2
| 103 SSB LCUT SLOPE |     | 0: 6 dB/oct     1: 18 dB/oct |     |     |     |     | 1   |
| ------------------ | --- | ---------------------------- | --- | --- | --- | --- | --- |
104 SSB HCUT FREQ 00: OFF     01: 700 Hz ~ 67: 4000 Hz (50 Hz steps) 2
| 105 SSB HCUT SLOPE  |     | 0: 6 dB/oct     1: 18 dB/oct  |     |     |     |     | 1   |
| ------------------- | --- | ----------------------------- | --- | --- | --- | --- | --- |
| 106 SSB MIC SELECT  |     | 0: MIC     1: REAR            |     |     |     |     | 1   |
| 107 SSB OUT LEVEL   |     | 0 ~ 100 (P2 = 000 ~ 100)      |     |     |     |     | 3   |
| 108 SSB PTT SELECT  |     | 0: DAKY     1: RTS     2: DTR |     |     |     |     | 1   |
| 109 SSB PORT SELECT |     | 0: DATA     1: USB            |     |     |     |     | 1   |
110 SSB TX BPF 0: 50 ~ 3000     1: 100 ~ 2900     2: 200 ~ 2800     3: 300 ~ 2700     4: 400 ~ 2600 1
| 111 APF WIDTH |     | 0: NARROW     1: MEDIUM     2: WIDE |     |     |     |     | 1   |
| ------------- | --- | ----------------------------------- | --- | --- | --- | --- | --- |
112 CONTOUR LEVEL –40 ~ 0 ~ +20 (P2 = –40 ~ –00 or +00 ~ +20) 3
| 113 CONTOUR WIDTH    |     | 01 ~ 11                       |     |     |     |     | 2   |
| -------------------- | --- | ----------------------------- | --- | --- | --- | --- | --- |
| 114 IF NOTCH WIDTH   |     | 0: NARROW     1: WIDE         |     |     |     |     | 1   |
| 115 SCP DISPLAY MODE |     | 0: SPECTRUM     1: WATER FALL |     |     |     |     | 1   |
116 SCP SPAN FREQ 03: 50 kHz     04: 100 kHz     05: 200 kHz     06: 500 kHz     07: 1000 kHz 2
117 SPECTRUM COLOR 0: BLUE     1: GRAY     2: GREEN     3: ORANGE     4: PURPLE     5: RED     6: SKY BLUE 1
118 WATER FALL COLOR 0: BLUE     1: GRAY     2: GREEN     3: ORANGE     4: PURPLE     5: RED     6: SKY BLUE     7: MULTI 1
119 PRMTRC EQ1 FREQ 00 : OFF     01: 100     02: 200     03: 300     04: 400     05: 500     06: 600     07: 700 Hz 2
120 PRMTRC EQ1 LEVEL –20 ~ 0 ~ +10 (P2 = –20 ~ –00 or +00 ~ +10) 3
| 121 PRMTRC EQ1 BWTH |     | 01 ~ 10 |     |     |     |     | 2   |
| ------------------- | --- | ------- | --- | --- | --- | --- | --- |
122 PRMTRC EQ2 FREQ 00: OFF     01: 700     02: 800     03: 900     04: 1000     05: 1100     06: 1200     07: 1300     08: 1400     09: 1500 Hz 2
123 PRMTRC EQ2 LEVEL –20 ~ 0 ~ +10 (P2 = –20 ~ –00 or +00 ~ +10) 3
| 124 PRMTRC EQ2 BWTH |     | 01 ~ 10 |     |     |        |                               | 2   |
| ------------------- | --- | ------- | --- | --- | ------ | ----------------------------- | --- |
|                     |     |         |     | 8   | FT-991 |  CAT Operation Reference Book |     |

|     | CAT (C   |         |     |  A   |     |  T         |     | ) o |          |        |
| --- | -------- | ------- | --- | ---- | --- | ---------- | --- | --- | -------- | ------ |
|     |          | ompuTer |     | ided |     | rAnsCeiver |     |     | perATion |        |
| P1  | Function |         |     |      |     |            | P2  |     |          | Digits |
125 PRMTRC EQ3 FREQ 00 : OFF     01: 1500     02: 1600     03: 1700     04: 1800     05: 1900     06: 2000   ~   18: 3200 Hz 2
126 PRMTRC EQ3 LEVEL –20 ~ 0 ~ +10 (P2 = –20 ~ –00 or +00 ~ +10) 3
| 127 | PRMTRC EQ3 BWTH |     | 01 ~ 10 |     |     |     |     |     |     | 2   |
| --- | --------------- | --- | ------- | --- | --- | --- | --- | --- | --- | --- |
128 P-PRMTRC EQ1 FREQ 00 : OFF     01: 100     02: 200     03: 300     04: 400     05: 500     06: 600     07: 700 Hz 2
129 P-PRMTRC EQ1 LEVEL –20 ~ 0 ~ +10 (P2 = –20 ~ –00 or +00 ~ +10) 3
| 130 | P-PRMTRC EQ1 BWTH |     | 01 ~ 10 |     |     |     |     |     |     | 2   |
| --- | ----------------- | --- | ------- | --- | --- | --- | --- | --- | --- | --- |
131 P-PRMTRC EQ2 FREQ 00: OFF     01: 700     02: 800     03: 900     04: 1000     05: 1100     06: 1200     07: 1300     08: 1400     09: 1500 Hz 2
132 P-PRMTRC EQ2 LEVEL –20 ~ 0 ~ +10 (P2 = –20 ~ –00 or +00 ~ +10) 3
| 133 | P-PRMTRC EQ2 BWTH |     | 01 ~ 10 |     |     |     |     |     |     | 2   |
| --- | ----------------- | --- | ------- | --- | --- | --- | --- | --- | --- | --- |
134 P-PRMTRC EQ3 FREQ 00 : OFF     01: 1500     02: 1600     03: 1700     04: 1800     05: 1900     06: 2000   ~   18: 3200 Hz 2
135 P-PRMTRC EQ3 LEVEL –20 ~ 0 ~ +10 (P2 = –20 ~ –00 or +00 ~ +10) 3
| 136 | P-PRMTRC EQ3 BWTH |     | 01 ~ 10                  |     |     |     |     |     |     | 2   |
| --- | ----------------- | --- | ------------------------ | --- | --- | --- | --- | --- | --- | --- |
| 137 | HF TX MAX POWER   |     | 5 ~ 100 (P2 = 005 ~ 100) |     |     |     |     |     |     | 3   |
| 138 | 50M TX MAX POWER  |     | 5 ~ 100 (P2 = 005 ~ 100) |     |     |     |     |     |     | 3   |
| 139 | 144M TX MAX POWER |     | 5 ~ 50 (P2 = 005 ~ 050)  |     |     |     |     |     |     | 3   |
| 140 | 430M TX MAX POWER |     | 5 ~ 50 (P2 = 005 ~ 050)  |     |     |     |     |     |     | 3   |
141 TUNER SELECT 0: OFF     1: INTERNAL     2: EXTERNAL     3: ATAS     4: LAMP 1
| 142 | VOX SELECT |     | 0: MIC     1: DATA |     |     |     |     |     |     | 1   |
| --- | ---------- | --- | ------------------ | --- | --- | --- | --- | --- | --- | --- |
| 143 | VOX GAIN   |     | 000 ~ 100          |     |     |     |     |     |     | 3   |
144 VOX DELAY 30 ~ 3000 msec (P2 = 0030 ~ 3000, 10 msec/step) 4
| 145 | ANTI VOX GAIN     |     | 000 ~ 100                                |     |     |     |     |     |     | 3   |
| --- | ----------------- | --- | ---------------------------------------- | --- | --- | --- | --- | --- | --- | --- |
| 146 | DATA VOX GAIN     |     | 000 ~ 100                                |     |     |     |     |     |     | 3   |
| 147 | DATA VOX DELAY    |     | 30 ~ 3000 msec (P2 = 0030 ~ 3000)        |     |     |     |     |     |     | 4   |
| 148 | ANTI DVOX GAIN    |     | 000 ~ 100                                |     |     |     |     |     |     | 3   |
| 149 | EMERGENCY FREQ TX |     | 0: DISABLE     1: ENABLE                 |     |     |     |     |     |     | 1   |
| 150 | PRT/WIRES FREQ    |     | 0: MANUAL     1: PRESET                  |     |     |     |     |     |     | 1   |
| 151 | PRESET FREQUENCY  |     | 00030000 ~ 47000000                      |     |     |     |     |     |     | 8   |
| 152 | SEARCH SETUP      |     | 0: HISTORY     1: ACTIVITY               |     |     |     |     |     |     | 1   |
| 153 | WIRES DG-ID       |     | 00: AUTO     01: DG-ID 01 ~ 99: DG-ID 99 |     |     |     |     |     |     | 2   |
FA FREQUENCY VFO-A
|     | 1 2 | 3 4 5    | 6 7   | 8 9   | 10 P1  | 000030000 - 470000000 (Hz) |     |     |     |     |
| --- | --- | -------- | ----- | ----- | ------ | -------------------------- | --- | --- | --- | --- |
|     | F A | P1 P1 P1 | P1 P1 | P1 P1 | P1     |                            |     |     |     |     |
Set
|     | 11 12 | 13 14 15 | 16 17 | 18 19 | 20  |     |     |     |     |     |
| --- | ----- | -------- | ----- | ----- | --- | --- | --- | --- | --- | --- |
|     | P1 ;  |          |       |       |     |     |     |     |     |     |
|     | 1 2   | 3 4 5    | 6 7   | 8 9   | 10  |     |     |     |     |     |
Read
|     | F A | ;        |       |       |     |     |     |     |     |     |
| --- | --- | -------- | ----- | ----- | --- | --- | --- | --- | --- | --- |
|     | 1 2 | 3 4 5    | 6 7   | 8 9   | 10  |     |     |     |     |     |
|     | F A | P1 P1 P1 | P1 P1 | P1 P1 | P1  |     |     |     |     |     |
Answer
|     | 11 12 | 13 14 15 | 16 17 | 18 19 | 20  |     |     |     |     |     |
| --- | ----- | -------- | ----- | ----- | --- | --- | --- | --- | --- | --- |
|     | P1 ;  |          |       |       |     |     |     |     |     |     |
FB FREQUENCY VFO-B
|     | 1 2 | 3 4 5    | 6 7   | 8 9   | 10 P1  | 000030000 - 470000000 (Hz) |     |     |     |     |
| --- | --- | -------- | ----- | ----- | ------ | -------------------------- | --- | --- | --- | --- |
|     | F B | P1 P1 P1 | P1 P1 | P1 P1 | P1     |                            |     |     |     |     |
Set
|     | 11 12 | 13 14 15 | 16 17 | 18 19 | 20  |     |     |     |     |     |
| --- | ----- | -------- | ----- | ----- | --- | --- | --- | --- | --- | --- |
|     | P1 ;  |          |       |       |     |     |     |     |     |     |
|     | 1 2   | 3 4 5    | 6 7   | 8 9   | 10  |     |     |     |     |     |
Read
|     | F B | ;        |       |       |     |     |     |     |     |     |
| --- | --- | -------- | ----- | ----- | --- | --- | --- | --- | --- | --- |
|     | 1 2 | 3 4 5    | 6 7   | 8 9   | 10  |     |     |     |     |     |
|     | F B | P1 P1 P1 | P1 P1 | P1 P1 | P1  |     |     |     |     |     |
Answer
|     | 11 12 | 13 14 15 | 16 17 | 18 19 | 20  |     |     |     |     |     |
| --- | ----- | -------- | ----- | ----- | --- | --- | --- | --- | --- | --- |
|     | P1 ;  |          |       |       |     |     |     |     |     |     |
FS FAST STEP
|     | 1 2 | 3 4 5 | 6 7 | 8 9 | 10 P1  | 0:  VFO-A FAST Key “OFF” |     |     |     |     |
| --- | --- | ----- | --- | --- | ------ | ------------------------ | --- | --- | --- | --- |
Set
|     | F S | P1 ;  |     |     |     | 1:  VFO-A FAST Key “ON” |     |     |     |     |
| --- | --- | ----- | --- | --- | --- | ----------------------- | --- | --- | --- | --- |
|     | 1 2 | 3 4 5 | 6 7 | 8 9 | 10  |                         |     |     |     |     |
Read
|     | F S | ;     |     |     |     |     |     |     |     |     |
| --- | --- | ----- | --- | --- | --- | --- | --- | --- | --- | --- |
|     | 1 2 | 3 4 5 | 6 7 | 8 9 | 10  |     |     |     |     |     |
Answer
|     | F S | P1 ; |     |     |     |     |     |     |     |     |
| --- | --- | ---- | --- | --- | --- | --- | --- | --- | --- | --- |
FT FUNCTION TX
|     | 1 2 | 3 4 5 | 6 7 | 8 9 | 10 P1  | 2: VFO-A Band Transmitter: TX |     |     |     |     |
| --- | --- | ----- | --- | --- | ------ | ----------------------------- | --- | --- | --- | --- |
Set
|      | F T | P1 ;  |     |     |        | 3: VFO-B Band Transmitter: TX |     |     |     |     |
| ---- | --- | ----- | --- | --- | ------ | ----------------------------- | --- | --- | --- | --- |
|      | 1 2 | 3 4 5 | 6 7 | 8 9 | 10 P2  | 0: VFO-A Band Transmitter: TX |     |     |     |     |
| Read |     |       |     |     |        | 1: VFO-B Band Transmitter: TX |     |     |     |     |
|      | F T | ;     |     |     |        |                               |     |     |     |     |
|      | 1 2 | 3 4 5 | 6 7 | 8 9 | 10     |                               |     |     |     |     |
Answer
|     |     | P2 ; |     |     |     |     |     |        |                               |     |
| --- | --- | ---- | --- | --- | --- | --- | --- | ------ | ----------------------------- | --- |
|     | F T |      |     |     |     |     |     |        |                               |     |
|     |     |      |     |     |     | 9   |     | FT-991 |  CAT Operation Reference Book |     |

|     | CAT (C |     |         |     |  A  |      |  T         |     | ) o |          |
| --- | ------ | --- | ------- | --- | --- | ---- | ---------- | --- | --- | -------- |
|     |        |     | ompuTer |     |     | ided | rAnsCeiver |     |     | perATion |
GT AGC FUNCTION
|     | 1   | 2 3 | 4 5  | 6 7 | 8   | 9 10 |                   |     |               |     |
| --- | --- | --- | ---- | --- | --- | ---- | ----------------- | --- | ------------- | --- |
| Set |     |     |      |     |     |      | P1  0: Fixed      | P3  | 0: AGC “OFF”  |     |
|     |     | P1  | P2 ; |     |     |      | P2  0: AGC “OFF”  |     | 1: AGC “FAST” |     |
|     | G   | T   |      |     |     |      |                   |     |               |     |
|     |     |     |      |     |     |      |   1: AGC “FAST”   |     | 2: AGC “MID”  |     |
|     | 1   | 2 3 | 4 5  | 6 7 | 8   | 9 10 |   2: AGC “MID”    |     | 3: AGC “SLOW” |     |
Read
|        | G   | T P1 | ;    |     |     |      |   3: AGC “SLOW”  |     | 4: AGC “AUTO-FAST” |     |
| ------ | --- | ---- | ---- | --- | --- | ---- | ---------------- | --- | ------------------ | --- |
|        | 1   | 2 3  | 4 5  | 6 7 | 8   | 9 10 |   4: AGC “AUTO”  |     | 5: AGC “AUTO-MID”  |     |
| Answer |     |      |      |     |     |      |                  |     | 6: AGC “AUTO-SLOW” |     |
|        | G   | T P1 | P3 ; |     |     |      |                  |     |                    |     |
ID IDENTIFICATION
| Set | 1   | 2 3 | 4 5 | 6 7 | 8   | 9 10 | P1  0670: FT-991A |     |     |     |
| --- | --- | --- | --- | --- | --- | ---- | ----------------- | --- | --- | --- |
|     | 1   | 2 3 | 4 5 | 6 7 | 8   | 9 10 |                   |     |     |     |
Read
|     | I   | D ; |     |     |     |      |     |     |     |     |
| --- | --- | --- | --- | --- | --- | ---- | --- | --- | --- | --- |
|     | 1   | 2 3 | 4 5 | 6 7 | 8   | 9 10 |     |     |     |     |
Answer
|     | I   | D P1 | P1 P1 | P1 ; |     |     |     |     |     |     |
| --- | --- | ---- | ----- | ---- | --- | --- | --- | --- | --- | --- |
IF INFORMATION
1 2 3 4 5 6 7 8 9 10 P1  001-117 (Memory Channel)  P2  VFO-A Frequency (Hz)
| Set |     |     |     |     |     |     | P3	 Clarifier	Direction	+:	Plus	Shift,	--:	Minus	Shift |     |     |     |
| --- | --- | --- | --- | --- | --- | --- | ------------------------------------------------------ | --- | --- | --- |
	 Clarifier	Offset:	0000	-	9999	(Hz)
|     | 1   | 2 3 | 4 5 | 6 7 | 8   | 9 10 | P4  0: RX CLAR “OFF”  | 1: RX CLAR “ON” |     |     |
| --- | --- | --- | --- | --- | --- | ---- | --------------------- | --------------- | --- | --- |
Read
|     |     | ;   |     |     |     |     | P5  0: TX CLAR “OFF”  | 1: TX CLAR “ON” |     |     |
| --- | --- | --- | --- | --- | --- | --- | --------------------- | --------------- | --- | --- |
|     | I   | F   |     |     |     |     |                       |                 |     |     |
P6  MODE 1: LSB     2: USB     3: CW     4: FM     5: AM     6: RTTY-LSB     7: CW-R
1 2 3 4 5 6 7 8 9 10     8: DATA-LSB     9: RTTY-USB     A: DATA-FM     B: FM-N     C: DATA-USB
|     | I   | F P1 | P1 P1 | P2 P2 | P2  | P2 P2 |     D: AM-N    E: C4FM |     |     |     |
| --- | --- | ---- | ----- | ----- | --- | ----- | ---------------------- | --- | --- | --- |
P7  0: VFO 1: Memory     2: Memory Tune     3: Quick Memory Bank (QMB)
|     | 11  | 12 13 | 14 15 | 16 17 | 18  | 19 20 |   4: QMB-MT     5: PMS     6: HOME |     |     |     |
| --- | --- | ----- | ----- | ----- | --- | ----- | ---------------------------------- | --- | --- | --- |
Answer P8  0: CTCSS “OFF”     1: CTCSS ENC/DEC     2: CTCSS ENC     3: DCS ENC/DEC
|     | P2  | P2 P2 | P2 P3 | P3 P3 | P3  | P3 P4 |     |     |     |     |
| --- | --- | ----- | ----- | ----- | --- | ----- | --- | --- | --- | --- |
  4: DCS ENC
|     | 21  | 22 23 | 24 25 | 26 27 | 28  | 29 30 |     |     |     |     |
| --- | --- | ----- | ----- | ----- | --- | ----- | --- | --- | --- | --- |
P9  00: (Fixed)
|     | P5  | P6 P7 | P8 P9 | P9 P10 | ;   |     | P10 0: Simplex     1: Plus Shift     2: Minus Shift |     |     |     |
| --- | --- | ----- | ----- | ------ | --- | --- | --------------------------------------------------- | --- | --- | --- |
IS IF-SHIFT
|     | 1   | 2 3 | 4 5 | 6 7 | 8   | 9 10 | P1  0:Fixed |     |     |     |
| --- | --- | --- | --- | --- | --- | ---- | ----------- | --- | --- | --- |
Set
|     | I   | S P1 | -/+ P2 | P2 P2 | P2  | ;    | P2  -1200 ~ +1200 Hz (20 Hz steps) |     |     |     |
| --- | --- | ---- | ------ | ----- | --- | ---- | ---------------------------------- | --- | --- | --- |
|     | 1   | 2 3  | 4 5    | 6 7   | 8   | 9 10 |                                    |     |     |     |
Read
|        | I   | S P1 | ;      |       |     |      |     |     |     |     |
| ------ | --- | ---- | ------ | ----- | --- | ---- | --- | --- | --- | --- |
| Answer | 1   | 2 3  | 4 5    | 6 7   | 8   | 9 10 |     |     |     |     |
|        | I   | S P1 | -/+ P2 | P2 P2 | P2  | ;    |     |     |     |     |
KM KEYER MEMORY
|     | 1   | 2 3 | 4 5 | 6 7 | ~   | n-1 n | P1  1 - 5 : Keyer Memory Channel Number |     |     |     |
| --- | --- | --- | --- | --- | --- | ----- | --------------------------------------- | --- | --- | --- |
Set
|     | K   | M P1 | P2 P2 | P2 P2 | ~   | P2 ; | P2  Message Characters (up to 50 characters) |     |     |     |
| --- | --- | ---- | ----- | ----- | --- | ---- | -------------------------------------------- | --- | --- | --- |
|     | 1   | 2 3  | 4 5   | 6 7   | 8   | 9 10 |                                              |     |     |     |
Read
|     | K   | M P1 | ;   |     |     |       |     |     |     |     |
| --- | --- | ---- | --- | --- | --- | ----- | --- | --- | --- | --- |
|     | 1   | 2 3  | 4 5 | 6 7 | ~   | n-1 n |     |     |     |     |
Answer
|     | K   | M P1 | P2 P2 | P2 P2 | ~   | P2 ; |     |     |     |     |
| --- | --- | ---- | ----- | ----- | --- | ---- | --- | --- | --- | --- |
KP KEY PITCH
|     | 1   | 2 3 | 4 5 | 6 7 | 8   | 9 10 | P1  00: 300 Hz - 75: 1050 Hz (10Hz steps) |     |     |     |
| --- | --- | --- | --- | --- | --- | ---- | ----------------------------------------- | --- | --- | --- |
Set
|     | K   | P P1 | P1 ; |     |     |      |     |     |     |     |
| --- | --- | ---- | ---- | --- | --- | ---- | --- | --- | --- | --- |
|     | 1   | 2 3  | 4 5  | 6 7 | 8   | 9 10 |     |     |     |     |
Read
|     | K   | P ; |     |     |     |      |     |     |     |     |
| --- | --- | --- | --- | --- | --- | ---- | --- | --- | --- | --- |
|     | 1   | 2 3 | 4 5 | 6 7 | 8   | 9 10 |     |     |     |     |
Answer
|     | K   | P P1 | P1 ; |     |     |     |     |     |     |     |
| --- | --- | ---- | ---- | --- | --- | --- | --- | --- | --- | --- |
KR KEYER
|     | 1   | 2 3 | 4 5 | 6 7 | 8   | 9 10 | P1  0: KEYER “OFF” |     |     |     |
| --- | --- | --- | --- | --- | --- | ---- | ------------------ | --- | --- | --- |
Set
|     | K   | R P1 | ;   |     |     |      |   1: KEYER “ON” |     |     |     |
| --- | --- | ---- | --- | --- | --- | ---- | --------------- | --- | --- | --- |
|     | 1   | 2 3  | 4 5 | 6 7 | 8   | 9 10 |                 |     |     |     |
Read
;
|     | K   | R   |     |     |     |      |     |     |     |     |
| --- | --- | --- | --- | --- | --- | ---- | --- | --- | --- | --- |
|     | 1   | 2 3 | 4 5 | 6 7 | 8   | 9 10 |     |     |     |     |
Answer
|     | K   | R P1 | ;   |     |     |     |     |     |        |                               |
| --- | --- | ---- | --- | --- | --- | --- | --- | --- | ------ | ----------------------------- |
|     |     |      |     |     |     |     | 10  |     | FT-991 |  CAT Operation Reference Book |

|     | CAT (C |         |     |  A   |  T         |     | ) o |          |
| --- | ------ | ------- | --- | ---- | ---------- | --- | --- | -------- |
|     |        | ompuTer |     | ided | rAnsCeiver |     |     | perATion |
KS KEY SPEED
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |                     |     |     |     |
| --- | --- | ----- | ----- | ---- | ------------------- | --- | --- | --- |
| Set |     |       |       |      | P1  004 - 060 (WPM) |     |     |     |
|     | P1  | P1 P1 | ;     |      |                     |     |     |     |
|     | K S |       |       |      |                     |     |     |     |
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |                     |     |     |     |
Read
|     | K S | ;     |       |      |     |     |     |     |
| --- | --- | ----- | ----- | ---- | --- | --- | --- | --- |
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |     |
Answer
|     | K S P1 | P1 P1 | ;   |     |     |     |     |     |
| --- | ------ | ----- | --- | --- | --- | --- | --- | --- |
KY CW KEYING
Set 1 2 3 4 5 6 7 8 9 10 P1  1: Keyer Memory “1” Playback  6: Message Keyer “1” Playback
|     |        |       |       |      |   2: Keyer Memory “2” Playback  |     | 7: Message Keyer “2” Playback |     |
| --- | ------ | ----- | ----- | ---- | ------------------------------- | --- | ----------------------------- | --- |
|     | K Y P1 | ;     |       |      |                                 |     |                               |     |
|     |        |       |       |      |   3: Keyer Memory “3” Playback  |     | 8: Message Keyer “3” Playback |     |
|     | 1 2    | 3 4 5 | 6 7 8 | 9 10 |                                 |     |                               |     |
Read   4: Keyer Memory “4” Playback  9: Message Keyer “4” Playback
|     |     |       |       |      |   5: Keyer Memory “5” Playback  |     | A: Message Keyer “5” Playback |     |
| --- | --- | ----- | ----- | ---- | ------------------------------- | --- | ----------------------------- | --- |
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |                                 |     |                               |     |
Answer
LK LOCK
|     | 1 2    | 3 4 5 | 6 7 8 | 9 10 | P1  0: VFO-A DIAL Lock “OFF” |     |     |     |
| --- | ------ | ----- | ----- | ---- | ---------------------------- | --- | --- | --- |
| Set |        |       |       |      |   1: VFO-A DIAL Lock “ON”    |     |     |     |
|     | L K P1 | ;     |       |      |                              |     |     |     |
|     | 1 2    | 3 4 5 | 6 7 8 | 9 10 |                              |     |     |     |
Read
|     | L K | ;     |       |      |     |     |     |     |
| --- | --- | ----- | ----- | ---- | --- | --- | --- | --- |
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |     |
Answer
|     | L K P1 | ;   |     |     |     |     |     |     |
| --- | ------ | --- | --- | --- | --- | --- | --- | --- |
LM LOAD MESSEGE
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 | P1  0: DVS  |  P2  0: DVS (Recording Stop) |     |     |
| --- | --- | ----- | ----- | ---- | ----------- | ---------------------------- | --- | --- |
Set
|        | L M P1 | P2 ;  |       |      |        |   1: DVS (CH “1” Recording Start/Stop) |     |     |
| ------ | ------ | ----- | ----- | ---- | ------ | -------------------------------------- | --- | --- |
|        |        |       |       |      |        |   2: DVS (CH “2” Recording Start/Stop) |     |     |
|        | 1 2    | 3 4 5 | 6 7 8 | 9 10 |        |                                        |     |     |
| Read   |        |       |       |      |        |   3: DVS (CH “3” Recording Start/Stop) |     |     |
|        | L M P1 | ;     |       |      |        |                                        |     |     |
|        |        |       |       |      |        |   4: DVS (CH “4” Recording Start/Stop) |     |     |
|        | 1 2    | 3 4 5 | 6 7 8 | 9 10 |        |                                        |     |     |
| Answer |        |       |       |      |        |   5: DVS (CH “5” Recording Start/Stop) |     |     |
|        | L M P1 | P2 ;  |       |      |        |                                        |     |     |
MA MEMORY CHANNEL TO VFO-A
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |     |
| --- | --- | ----- | ----- | ---- | --- | --- | --- | --- |
Set
|     | M A | ;     |       |      |     |     |     |     |
| --- | --- | ----- | ----- | ---- | --- | --- | --- | --- |
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |     |
Read
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |     |
| --- | --- | ----- | ----- | ---- | --- | --- | --- | --- |
Answer
MC MEMORY CHANNEL
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 | P1  001 - 117: Memory Channel Number |     |     |     |
| --- | --- | ----- | ----- | ---- | ------------------------------------ | --- | --- | --- |
Set
|     | M C P1 | P1 P1 | ;   |     |   001 - 099: Regular Memory Channel |     |     |     |
| --- | ------ | ----- | --- | --- | ----------------------------------- | --- | --- | --- |
1 2 3 4 5 6 7 8 9 10   100: P-1L     101: P-1U  ~  116: P-9L     117: P-9U
Read
|     | M C | ;     |       |      |     |     |     |     |
| --- | --- | ----- | ----- | ---- | --- | --- | --- | --- |
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |     |
Answer
|     | M C P1 | P1 P1 | ;   |     |     |     |     |     |
| --- | ------ | ----- | --- | --- | --- | --- | --- | --- |
MD OPERATING MODE
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 | P1  0: MAIN RX |     |     |     |
| --- | --- | ----- | ----- | ---- | -------------- | --- | --- | --- |
Set
M D P1 P2 ; P2  MODE  1: LSB     2: USB     3: CW-U     4: FM     5: AM     6: RTTY-LSB
1 2 3 4 5 6 7 8 9 10     7: CW-L     8: DATA-LSB     9: RTTY-USB     A: DATA-FM
| Read |        |       |       |      |     | B: FM-N     C: DATA-USB     D: AM-N     E: C4FM |     |     |
| ---- | ------ | ----- | ----- | ---- | --- | ----------------------------------------------- | --- | --- |
|      | M D P1 | ;     |       |      |     |                                                 |     |     |
|      | 1 2    | 3 4 5 | 6 7 8 | 9 10 |     |                                                 |     |     |
Answer
|     | P1  | P2 ; |     |     |     |     |     |     |
| --- | --- | ---- | --- | --- | --- | --- | --- | --- |
|     | M D |      |     |     |     |     |     |     |
MG MIC GAIN
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 | P1  000 - 100 |     |     |     |
| --- | --- | ----- | ----- | ---- | ------------- | --- | --- | --- |
Set
|     | M G P1 | P1 P1 | ;     |      |     |     |     |     |
| --- | ------ | ----- | ----- | ---- | --- | --- | --- | --- |
|     | 1 2    | 3 4 5 | 6 7 8 | 9 10 |     |     |     |     |
Read
|        | M G    | ;     |       |      |     |     |        |                               |
| ------ | ------ | ----- | ----- | ---- | --- | --- | ------ | ----------------------------- |
| Answer | 1 2    | 3 4 5 | 6 7 8 | 9 10 |     |     |        |                               |
|        | M G P1 | P1 P1 | ;     |      |     |     |        |                               |
|        |        |       |       |      | 11  |     | FT-991 |  CAT Operation Reference Book |

|     | CAT (C |     |         |     |  A  |      |  T         |     | ) o |          |
| --- | ------ | --- | ------- | --- | --- | ---- | ---------- | --- | --- | -------- |
|     |        |     | ompuTer |     |     | ided | rAnsCeiver |     |     | perATion |
ML MONITOR LEVEL
|     | 1   | 2 3 | 4 5   | 6 7  | 8   | 9 10 |                      |     |     |     |
| --- | --- | --- | ----- | ---- | --- | ---- | -------------------- | --- | --- | --- |
| Set |     |     |       |      |     |      | P1  0: MONI “ON/OFF” |     |     |     |
|     |     | P1  | P2 P2 | P2 ; |     |      |   1: MONI Level      |     |     |     |
|     | M   | L   |       |      |     |      |                      |     |     |     |
P2  P1=0
|     | 1   | 2 3 | 4 5 | 6 7 | 8   | 9 10 |        000: MONI “OFF” |     |     |     |
| --- | --- | --- | --- | --- | --- | ---- | ---------------------- | --- | --- | --- |
Read
|        | M   | L P1 | ;     |      |     |      |        001: MONI “ON” |     |     |     |
| ------ | --- | ---- | ----- | ---- | --- | ---- | --------------------- | --- | --- | --- |
|        | 1   | 2 3  | 4 5   | 6 7  | 8   | 9 10 |   P1=1                |     |     |     |
| Answer |     |      |       |      |     |      |        000 - 100      |     |     |     |
|        | M   | L P1 | P2 P2 | P2 ; |     |      |                       |     |     |     |
MR MEMORY CHANNEL READ
1 2 3 4 5 6 7 8 9 10 P0/1  001-117 (Memory Channel)  P2  VFO-A Frequency (Hz)
| Set |     |     |     |     |     |     | P3	 Clarifier	Direction	+:	Plus	Shift,	--:	Minus	Shift |     |     |     |
| --- | --- | --- | --- | --- | --- | --- | ------------------------------------------------------ | --- | --- | --- |
	 Clarifier	Offset:	0000	-	9999	(Hz)
|      | 1   | 2 3  | 4 5   | 6 7 | 8   | 9 10 |                       |                 |     |     |
| ---- | --- | ---- | ----- | --- | --- | ---- | --------------------- | --------------- | --- | --- |
| Read |     |      |       |     |     |      | P4  0: RX CLAR “OFF”  | 1: RX CLAR “ON” |     |     |
|      | M   | R P0 | P0 P0 | ;   |     |      | P5  0: TX CLAR “OFF”  | 1: TX CLAR “ON” |     |     |
P6  MODE 1: LSB     2: USB     3: CW     4: FM     5: AM     6: RTTY-LSB     7: CW-R
|     | 1   | 2 3  | 4 5   | 6 7   | 8   | 9 10  |                                                                            |     |     |     |
| --- | --- | ---- | ----- | ----- | --- | ----- | -------------------------------------------------------------------------- | --- | --- | --- |
|     |     |      |       |       |     |       |     8: DATA-LSB     9: RTTY-USB     A: DATA-FM     B: FM-N     C: DATA-USB |     |     |     |
|     | M   | R P1 | P1 P1 | P2 P2 | P2  | P2 P2 |                                                                            |     |     |     |
|     |     |      |       |       |     |       |     D: AM-N    E: C4FM                                                     |     |     |     |
P7  0: VFO 1: Memory
|     | 11  | 12 13 | 14 15 | 16 17 | 18  | 19 20 |     |     |     |     |
| --- | --- | ----- | ----- | ----- | --- | ----- | --- | --- | --- | --- |
Answer P8  0: CTCSS “OFF”     1: CTCSS ENC/DEC     2: CTCSS ENC     3: DCS ENC/DEC
|     | P2  | P2 P2 | P2 P3 | P3 P3 | P3  | P3 P4 |     |     |     |     |
| --- | --- | ----- | ----- | ----- | --- | ----- | --- | --- | --- | --- |
  4: DCS ENC
|     | 21  | 22 23 | 24 25 | 26 27  | 28  | 29 30 | P9  00: (Fixed)                                     |     |     |     |
| --- | --- | ----- | ----- | ------ | --- | ----- | --------------------------------------------------- | --- | --- | --- |
|     | P5  | P6 P7 | P8 P9 | P9 P10 | ;   |       | P10 0: Simplex     1: Plus Shift     2: Minus Shift |     |     |     |
MS METER SW
|     | 1   | 2 3 | 4 5 | 6 7 | 8   | 9 10 | P1  0: COMP |     |     |     |
| --- | --- | --- | --- | --- | --- | ---- | ----------- | --- | --- | --- |
Set
|      | M   | S P1 | ;   |     |     |      |   1: ALC |     |     |     |
| ---- | --- | ---- | --- | --- | --- | ---- | -------- | --- | --- | --- |
|      | 1   | 2 3  | 4 5 | 6 7 | 8   | 9 10 |   2: PO  |     |     |     |
| Read |     |      |     |     |     |      |   3: SWR |     |     |     |
|      | M   | S ;  |     |     |     |      |          |     |     |     |
  4: ID
|        | 1   | 2 3  | 4 5 | 6 7 | 8   | 9 10 |          |     |     |     |
| ------ | --- | ---- | --- | --- | --- | ---- | -------- | --- | --- | --- |
| Answer |     |      |     |     |     |      |   5: VDD |     |     |     |
|        | M   | S P1 | ;   |     |     |      |          |     |     |     |
MT MEMORY CHANNEL WRITE/TAG
1 2 3 4 5 6 7 8 9 10 P0/1  001-117 (Memory Channel)  P2  VFO-A Frequency (Hz)
|     | M   | T P1 | P1 P1 | P2 P2 | P2  | P2 P2 | P3	 Clarifier	Direction	+:	Plus	Shift,	--:	Minus	Shift |     |     |     |
| --- | --- | ---- | ----- | ----- | --- | ----- | ------------------------------------------------------ | --- | --- | --- |
	 Clarifier	Offset:	0000	-	9999	(Hz)
|     | 11  | 12 13 | 14 15 | 16 17 | 18  | 19 20 | P4  0: RX CLAR “OFF”  | 1: RX CLAR “ON” |     |     |
| --- | --- | ----- | ----- | ----- | --- | ----- | --------------------- | --------------- | --- | --- |
|     | P2  | P2 P2 | P2 P3 | P3 P3 | P3  | P3 P4 | P5  0: TX CLAR “OFF”  | 1: TX CLAR “ON” |     |     |
21 22 23 24 25 26 27 28 29 30 P6  MODE 1: LSB     2: USB     3: CW     4: FM     5: AM     6: RTTY-LSB     7: CW-R
Set     8: DATA-LSB     9: RTTY-USB     A: DATA-FM     B: FM-N     C: DATA-USB
|     | P5  | P6 P7 | P8 P9 | P9 P10 | P11 P12P12 |       |                                               |     |     |     |
| --- | --- | ----- | ----- | ------ | ---------- | ----- | --------------------------------------------- | --- | --- | --- |
|     |     |       |       |        |            |       |     D: AM-N    E: C4FM                        |     |     |     |
|     | 31  | 32 33 | 34 35 | 36 37  | 38         | 39 40 | P7  Set: 0: (Fixed) / Read: 0: VFO  1: Memory |     |     |     |
P8  0: CTCSS “OFF”     1: CTCSS ENC/DEC     2: CTCSS ENC    3: DCS ENC/DEC
P12P12P12P12P12P12P12P12P12P12
  4: DCS ENC
|     | 41  | 42 43 | 44 45 | 46 47 | 48  | 49 50 | P9  00: (Fixed) |     |     |     |
| --- | --- | ----- | ----- | ----- | --- | ----- | --------------- | --- | --- | --- |
P10 0: Simplex     1: Plus Shift     2: Minus Shift
;
P11 0: (Fixed)
|      | 1   | 2 3   | 4 5   | 6 7   | 8   | 9 10  |                                                  |     |     |     |
| ---- | --- | ----- | ----- | ----- | --- | ----- | ------------------------------------------------ | --- | --- | --- |
| Read |     |       |       |       |     |       | P12 TAG Characters (up to 12 characters) (ASCII) |     |     |     |
|      | M   | T P0  | P0 P0 | ;     |     |       |                                                  |     |     |     |
|      | 1   | 2 3   | 4 5   | 6 7   | 8   | 9 10  |                                                  |     |     |     |
|      | M   | T P1  | P1 P1 | P2 P2 | P2  | P2 P2 |                                                  |     |     |     |
|      | 11  | 12 13 | 14 15 | 16 17 | 18  | 19 20 |                                                  |     |     |     |
|      | P2  | P2 P2 | P2 P3 | P3 P3 | P3  | P3 P4 |                                                  |     |     |     |
|      | 21  | 22 23 | 24 25 | 26 27 | 28  | 29 30 |                                                  |     |     |     |
Answer
|     | P5  | P6 P7 | P8 P9 | P9 P10 | P11 P12P12 |       |     |     |     |     |
| --- | --- | ----- | ----- | ------ | ---------- | ----- | --- | --- | --- | --- |
|     | 31  | 32 33 | 34 35 | 36 37  | 38         | 39 40 |     |     |     |     |
P12P12P12P12P12P12P12P12P12P12
|     | 41  | 42 43 | 44 45 | 46 47 | 48  | 49 50 |     |     |     |     |
| --- | --- | ----- | ----- | ----- | --- | ----- | --- | --- | --- | --- |
;
MW MEMORY CHANNEL WRITE
1 2 3 4 5 6 7 8 9 10 P1  001-117 (Memory Channel)  P2  Frequency (Hz)
|     | M   | W P1 | P1 P1 | P2 P2 | P2  | P2 P2 | P3	 Clarifier	Direction	+:	Plus	Shift,	--:	Minus	Shift |     |     |     |
| --- | --- | ---- | ----- | ----- | --- | ----- | ------------------------------------------------------ | --- | --- | --- |
	 Clarifier	Offset:	0000	-	9999	(Hz)
|     | 11  | 12 13 | 14 15 | 16 17 | 18  | 19 20 | P4  0: RX CLAR “OFF”  | 1: RX CLAR “ON” |     |     |
| --- | --- | ----- | ----- | ----- | --- | ----- | --------------------- | --------------- | --- | --- |
Set
|     | P2  | P2 P2 | P2 P3 | P3 P3 | P3  | P3 P4 | P5  0: TX CLAR “OFF”  | 1: TX CLAR “ON” |     |     |
| --- | --- | ----- | ----- | ----- | --- | ----- | --------------------- | --------------- | --- | --- |
P6  MODE 1: LSB     2: USB     3: CW     4: FM     5: AM     6: RTTY-LSB     7: CW-R
21 22 23 24 25 26 27 28 29 30     8: DATA-LSB     9: RTTY-USB     A: DATA-FM     B: FM-N     C: DATA-USB
|     | P5  | P6 P7 | P8 P9 | P9 P10 | ;   |      |     D: AM-N    E: C4FM |     |     |     |
| --- | --- | ----- | ----- | ------ | --- | ---- | ---------------------- | --- | --- | --- |
|     | 1   | 2 3   | 4 5   | 6 7    | 8   | 9 10 | P7  00: (Fixed)        |     |     |     |
Read
P8  0: CTCSS “OFF”     1: CTCSS ENC/DEC     2: CTCSS ENC     3: DCS ENC/DEC
  4: DCS ENC
|     | 1   | 2 3 | 4 5 | 6 7 | 8   | 9 10 | P9  00: (Fixed) |     |     |     |
| --- | --- | --- | --- | --- | --- | ---- | --------------- | --- | --- | --- |
Answer
P10 0: Simplex     1: Plus Shift     2: Minus Shift
|     |     |     |     |     |     |     | 12  |     | FT-991 |  CAT Operation Reference Book |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | ------ | ----------------------------- |

|     | CAT (C |         |     |  A  |      |  T         |     | ) o |          |
| --- | ------ | ------- | --- | --- | ---- | ---------- | --- | --- | -------- |
|     |        | ompuTer |     |     | ided | rAnsCeiver |     |     | perATion |
MX MOX SET
|     | 1 2 | 3 4 5 | 6 7 | 8   | 9 10 |                  |     |     |     |
| --- | --- | ----- | --- | --- | ---- | ---------------- | --- | --- | --- |
| Set |     |       |     |     |      | P1  0: MOX “OFF” |     |     |     |
|     |     | P1 ;  |     |     |      |   1: MOX “ON”    |     |     |     |
|     | M X |       |     |     |      |                  |     |     |     |
|     | 1 2 | 3 4 5 | 6 7 | 8   | 9 10 |                  |     |     |     |
Read
|     | M X | ;     |     |     |      |     |     |     |     |
| --- | --- | ----- | --- | --- | ---- | --- | --- | --- | --- |
|     | 1 2 | 3 4 5 | 6 7 | 8   | 9 10 |     |     |     |     |
Answer
|     | M X | P1 ; |     |     |     |     |     |     |     |
| --- | --- | ---- | --- | --- | --- | --- | --- | --- | --- |
NA NARROW
| Set | 1 2 | 3 4 5 | 6 7 | 8   | 9 10 | P1  0: Fixed |     |     |     |
| --- | --- | ----- | --- | --- | ---- | ------------ | --- | --- | --- |
P2  0: OFF
|     | M A | P1 P2 ; |     |     |     |     |     |     |     |
| --- | --- | ------- | --- | --- | --- | --- | --- | --- | --- |
  1: ON
|     | 1 2 | 3 4 5 | 6 7 | 8   | 9 10 |     |     |     |     |
| --- | --- | ----- | --- | --- | ---- | --- | --- | --- | --- |
Read
|     | M A | P1 ;  |     |     |      |     |     |     |     |
| --- | --- | ----- | --- | --- | ---- | --- | --- | --- | --- |
|     | 1 2 | 3 4 5 | 6 7 | 8   | 9 10 |     |     |     |     |
Answer
|     | M A | P1 P2 ; |     |     |     |     |     |     |     |
| --- | --- | ------- | --- | --- | --- | --- | --- | --- | --- |
NB NOISE BLANKER STATUS
|     | 1 2 | 3 4 5   | 6 7 | 8   | 9 10 | P1  0: Fixed               |     |     |     |
| --- | --- | ------- | --- | --- | ---- | -------------------------- | --- | --- | --- |
| Set |     |         |     |     |      | P2  0: Noise Blanker “OFF” |     |     |     |
|     | N B | P1 P2 ; |     |     |      |                            |     |     |     |
  1: Noise Blanker “ON”
|     | 1 2 | 3 4 5 | 6 7 | 8   | 9 10 |     |     |     |     |
| --- | --- | ----- | --- | --- | ---- | --- | --- | --- | --- |
Read
|     | N B | P1 ;  |     |     |      |     |     |     |     |
| --- | --- | ----- | --- | --- | ---- | --- | --- | --- | --- |
|     | 1 2 | 3 4 5 | 6 7 | 8   | 9 10 |     |     |     |     |
Answer
|     | N B | P1 P2 ; |     |     |     |     |     |     |     |
| --- | --- | ------- | --- | --- | --- | --- | --- | --- | --- |
NL NOISE BLANKER LEVEL
|     | 1 2 | 3 4 5 | 6 7 | 8   | 9 10 | P1  0: Fixed |     |     |     |
| --- | --- | ----- | --- | --- | ---- | ------------ | --- | --- | --- |
Set
|     | N L | P1 P2 P2 | P2 ; |     |      | P2  000 - 010 |     |     |     |
| --- | --- | -------- | ---- | --- | ---- | ------------- | --- | --- | --- |
|     | 1 2 | 3 4 5    | 6 7  | 8   | 9 10 |               |     |     |     |
Read
|     | N L | P1 ;  |     |     |      |     |     |     |     |
| --- | --- | ----- | --- | --- | ---- | --- | --- | --- | --- |
|     | 1 2 | 3 4 5 | 6 7 | 8   | 9 10 |     |     |     |     |
Answer
|     | N L | P1 P2 P2 | P2 ; |     |     |     |     |     |     |
| --- | --- | -------- | ---- | --- | --- | --- | --- | --- | --- |
NR NOISE REDUCTION
|     | 1 2 | 3 4 5 | 6 7 | 8   | 9 10 | P1  0: Fixed |     |     |     |
| --- | --- | ----- | --- | --- | ---- | ------------ | --- | --- | --- |
Set
|     | N R | P1 P2 ; |     |     |     | P2  0: Noise Reduction “OFF” |     |     |     |
| --- | --- | ------- | --- | --- | --- | ---------------------------- | --- | --- | --- |
  1: Noise Reduction “ON”
|     | 1 2 | 3 4 5 | 6 7 | 8   | 9 10 |     |     |     |     |
| --- | --- | ----- | --- | --- | ---- | --- | --- | --- | --- |
Read
|     | N R | P1 ;  |     |     |      |     |     |     |     |
| --- | --- | ----- | --- | --- | ---- | --- | --- | --- | --- |
|     | 1 2 | 3 4 5 | 6 7 | 8   | 9 10 |     |     |     |     |
Answer
|     | N R | P1 P2 ; |     |     |     |     |     |     |     |
| --- | --- | ------- | --- | --- | --- | --- | --- | --- | --- |
OI OPPOSITE BAND INFORMATION
1 2 3 4 5 6 7 8 9 10 P1  001-117 (Memory Channel)  P2  VFO-B Frequency (Hz)
Set
P3	 Clarifier	Direction	+:	Plus	Shift,	--:	Minus	Shift
	 Clarifier	Offset:	0000	-	9999	(Hz)
|     | 1 2 | 3 4 5 | 6 7 | 8   | 9 10 |                       |                 |     |     |
| --- | --- | ----- | --- | --- | ---- | --------------------- | --------------- | --- | --- |
|     |     |       |     |     |      | P4  0: RX CLAR “OFF”  | 1: RX CLAR “ON” |     |     |
Read
|     | O I | ;   |     |     |     | P5  0: TX CLAR “OFF”  | 1: TX CLAR “ON” |     |     |
| --- | --- | --- | --- | --- | --- | --------------------- | --------------- | --- | --- |
P6  MODE 1: LSB     2: USB     3: CW     4: FM     5: AM     6: RTTY-LSB     7: CW-R
|     | 1 2 | 3 4 5    | 6 7   | 8   | 9 10  |                                                                            |     |     |     |
| --- | --- | -------- | ----- | --- | ----- | -------------------------------------------------------------------------- | --- | --- | --- |
|     |     |          |       |     |       |     8: DATA-LSB     9: RTTY-USB     A: DATA-FM     B: FM-N     C: DATA-USB |     |     |     |
|     | O I | P1 P1 P1 | P2 P2 | P2  | P2 P2 |                                                                            |     |     |     |
|     |     |          |       |     |       |     D: AM-N    E: C4FM                                                     |     |     |     |
P7  0: VFO 1: Memory
|     | 11 12 | 13 14 15 | 16 17 | 18  | 19 20 |     |     |     |     |
| --- | ----- | -------- | ----- | --- | ----- | --- | --- | --- | --- |
Answer P8  0: CTCSS “OFF”     1: CTCSS ENC/DEC     2: CTCSS ENC     3: DCS ENC/DEC
|     | P2 P2 | P2 P2 P3 | P3 P3 | P3  | P3 P4 |     |     |     |     |
| --- | ----- | -------- | ----- | --- | ----- | --- | --- | --- | --- |
  4: DCS ENC
|     | 21 22 | 23 24 25 | 26 27 | 28  | 29 30 | P9  0: (Fixed) |     |     |     |
| --- | ----- | -------- | ----- | --- | ----- | -------------- | --- | --- | --- |
P10 0: Simplex     1: Plus Shift     2: Minus Shift
|     | P5 P6 | P7 P8 P9 | P9 P10 | ;   |     |     |     |     |     |
| --- | ----- | -------- | ------ | --- | --- | --- | --- | --- | --- |
OS OFFSET (REPEATER SHIFT)
|     | 1 2 | 3 4 5 | 6 7 | 8   | 9 10 | P1  0: Fixed |     |     |     |
| --- | --- | ----- | --- | --- | ---- | ------------ | --- | --- | --- |
Set
|     | O S | P1 P2 ; |     |     |      | P2  0: Simplex  |     |     |     |
| --- | --- | ------- | --- | --- | ---- | --------------- | --- | --- | --- |
|     | 1 2 | 3 4 5   | 6 7 | 8   | 9 10 |   1: Plus Shift |     |     |     |
Read
|     |     | P1 ;  |     |     |      |   2: Minus Shift                                       |     |     |     |
| --- | --- | ----- | --- | --- | ---- | ------------------------------------------------------ | --- | --- | --- |
|     | O S |       |     |     |      | *: This command can be activated only with an FM mode. |     |     |     |
|     | 1 2 | 3 4 5 | 6 7 | 8   | 9 10 |                                                        |     |     |     |
Answer
|     | O S | P1 P2 ; |     |     |     |     |     |        |                               |
| --- | --- | ------- | --- | --- | --- | --- | --- | ------ | ----------------------------- |
|     |     |         |     |     |     | 13  |     | FT-991 |  CAT Operation Reference Book |

|     | CAT (C |         |     |  A   |  T         |     | ) o |          |
| --- | ------ | ------- | --- | ---- | ---------- | --- | --- | -------- |
|     |        | ompuTer |     | ided | rAnsCeiver |     |     | perATion |
PA PRE-AMP (IPO)
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |             |     |     |     |
| --- | --- | ----- | ----- | ---- | ----------- | --- | --- | --- |
| Set |     |       |       |      | P1  0:Fixed |     |     |     |
|     | P1  | P2 ;  |       |      | P2  0: IPO  |     |     |     |
|     | P A |       |       |      |             |     |     |     |
  1: AMP 1
|      | 1 2    | 3 4 5 | 6 7 8 | 9 10 |            |     |     |     |
| ---- | ------ | ----- | ----- | ---- | ---------- | --- | --- | --- |
| Read |        |       |       |      |   2: AMP 2 |     |     |     |
|      | P A P1 | ;     |       |      |            |     |     |     |
|      | 1 2    | 3 4 5 | 6 7 8 | 9 10 |            |     |     |     |
Answer
|     | P A P1 | P2 ; |     |     |     |     |     |     |
| --- | ------ | ---- | --- | --- | --- | --- | --- | --- |
PB PLAY BACK
Set 1 2 3 4 5 6 7 8 9 10 P1  0: DVS  P2   0: DVS (Playback Stop)
|        |        |       |       |      |     |   1: DVS (CH “1” Playback Start) |     |     |
| ------ | ------ | ----- | ----- | ---- | --- | -------------------------------- | --- | --- |
|        | P B P1 | P2 ;  |       |      |     |                                  |     |     |
|        |        |       |       |      |     |   2: DVS (CH “2” Playback Start) |     |     |
|        | 1 2    | 3 4 5 | 6 7 8 | 9 10 |     |                                  |     |     |
| Read   |        |       |       |      |     |   3: DVS (CH “3” Playback Start) |     |     |
|        | P B P1 | ;     |       |      |     |                                  |     |     |
|        |        |       |       |      |     |   4: DVS (CH “4” Playback Start) |     |     |
|        | 1 2    | 3 4 5 | 6 7 8 | 9 10 |     |                                  |     |     |
| Answer |        |       |       |      |     |   5: DVS (CH “5” Playback Start) |     |     |
|        | P B P1 | P2 ;  |       |      |     |                                  |     |     |
PC POWER CONTROL
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 | P1  005 -100 |     |     |     |
| --- | --- | ----- | ----- | ---- | ------------ | --- | --- | --- |
Set
|     | P C P1 | P1 P1 | ;     |      |     |     |     |     |
| --- | ------ | ----- | ----- | ---- | --- | --- | --- | --- |
|     | 1 2    | 3 4 5 | 6 7 8 | 9 10 |     |     |     |     |
Read
|     | P C | ;     |       |      |     |     |     |     |
| --- | --- | ----- | ----- | ---- | --- | --- | --- | --- |
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |     |
Answer
|     | P C P1 | P1 P1 | ;   |     |     |     |     |     |
| --- | ------ | ----- | --- | --- | --- | --- | --- | --- |
PL SPEECH PROCESSOR LEVEL
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 | P1  000 -100 |     |     |     |
| --- | --- | ----- | ----- | ---- | ------------ | --- | --- | --- |
Set
|     | P L P1 | P1 P1 | ;     |      |     |     |     |     |
| --- | ------ | ----- | ----- | ---- | --- | --- | --- | --- |
|     | 1 2    | 3 4 5 | 6 7 8 | 9 10 |     |     |     |     |
Read
|     | P L | ;     |       |      |     |     |     |     |
| --- | --- | ----- | ----- | ---- | --- | --- | --- | --- |
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |     |
Answer
|     | P L P1 | P1 P1 | ;   |     |     |     |     |     |
| --- | ------ | ----- | --- | --- | --- | --- | --- | --- |
PR SPEECH PROCESSOR LEVEL
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 | P1  0: Speech Processor |     |     |     |
| --- | --- | ----- | ----- | ---- | ----------------------- | --- | --- | --- |
Set
|     | P R P1 | P2 ; |     |     |   1: Parametric Microphone Equalizer |     |     |     |
| --- | ------ | ---- | --- | --- | ------------------------------------ | --- | --- | --- |
P2  1: “OFF”
|      | 1 2    | 3 4 5 | 6 7 8 | 9 10 |           |     |     |     |
| ---- | ------ | ----- | ----- | ---- | --------- | --- | --- | --- |
| Read |        |       |       |      |   2: “ON” |     |     |     |
|      | P R P1 | ;     |       |      |           |     |     |     |
|      | 1 2    | 3 4 5 | 6 7 8 | 9 10 |           |     |     |     |
Answer
|     | P R P1 | P2 ; |     |     |     |     |     |     |
| --- | ------ | ---- | --- | --- | --- | --- | --- | --- |
PS POWER SWITCH
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 | P1  0: POWER “OFF” |     |     |     |
| --- | --- | ----- | ----- | ---- | ------------------ | --- | --- | --- |
Set
|     | P S P1 | ;     |       |      |   1: POWER “ON” |     |     |     |
| --- | ------ | ----- | ----- | ---- | --------------- | --- | --- | --- |
|     | 1 2    | 3 4 5 | 6 7 8 | 9 10 |                 |     |     |     |
Read This command requires dummy data be initially sent. Then after one second and be-
|     | P S | ;   |     |     |     |     |     |     |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
fore two seconds the command is sent.
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |     |
| --- | --- | ----- | ----- | ---- | --- | --- | --- | --- |
Answer
|     | P S P1 | ;   |     |     |     |     |     |     |
| --- | ------ | --- | --- | --- | --- | --- | --- | --- |
QI QMB STORE
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |     |
| --- | --- | ----- | ----- | ---- | --- | --- | --- | --- |
Set
|     | Q I | ;     |       |      |     |     |     |     |
| --- | --- | ----- | ----- | ---- | --- | --- | --- | --- |
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |     |
Read
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |     |
| --- | --- | ----- | ----- | ---- | --- | --- | --- | --- |
Answer
QR QMB RECALL
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |     |
| --- | --- | ----- | ----- | ---- | --- | --- | --- | --- |
Set
|     | Q R | ;     |       |      |     |     |     |     |
| --- | --- | ----- | ----- | ---- | --- | --- | --- | --- |
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |     |
Read
| Answer | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |        |                               |
| ------ | --- | ----- | ----- | ---- | --- | --- | ------ | ----------------------------- |
|        |     |       |       |      | 14  |     | FT-991 |  CAT Operation Reference Book |

|     | CAT (C |         |     |  A   |  T         |     | ) o |          |
| --- | ------ | ------- | --- | ---- | ---------- | --- | --- | -------- |
|     |        | ompuTer |     | ided | rAnsCeiver |     |     | perATion |
QS QUICK SPLIT
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |     |
| --- | --- | ----- | ----- | ---- | --- | --- | --- | --- |
Set
;
|     | Q S |       |       |      |     |     |     |     |
| --- | --- | ----- | ----- | ---- | --- | --- | --- | --- |
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |     |
Read
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |     |
| --- | --- | ----- | ----- | ---- | --- | --- | --- | --- |
Answer
RA RF ATTENUATOR
| Set | 1 2    | 3 4 5 | 6 7 8 | 9 10 | P1  0: Fixed |     |     |     |
| --- | ------ | ----- | ----- | ---- | ------------ | --- | --- | --- |
|     | R A P1 | P2 ;  |       |      | P2  0: OFF   |     |     |     |
  1: ON
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |     |
| --- | --- | ----- | ----- | ---- | --- | --- | --- | --- |
Read
|     | R A P1 | ;     |       |      |     |     |     |     |
| --- | ------ | ----- | ----- | ---- | --- | --- | --- | --- |
|     | 1 2    | 3 4 5 | 6 7 8 | 9 10 |     |     |     |     |
Answer
|     | R A P1 | P2 ; |     |     |     |     |     |     |
| --- | ------ | ---- | --- | --- | --- | --- | --- | --- |
RC CLAR CLEAR
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |     |
| --- | --- | ----- | ----- | ---- | --- | --- | --- | --- |
Set
|     | R C | ;     |       |      |     |     |     |     |
| --- | --- | ----- | ----- | ---- | --- | --- | --- | --- |
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |     |
Read
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |     |
| --- | --- | ----- | ----- | ---- | --- | --- | --- | --- |
Answer
RD CLAR DOWN
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 | P1  0000 - 9999 (Hz) |     |     |     |
| --- | --- | ----- | ----- | ---- | -------------------- | --- | --- | --- |
Set
|     | R D P1 | P1 P1 P1 | ;     |      |     |     |     |     |
| --- | ------ | -------- | ----- | ---- | --- | --- | --- | --- |
|     | 1 2    | 3 4 5    | 6 7 8 | 9 10 |     |     |     |     |
Read
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |     |
| --- | --- | ----- | ----- | ---- | --- | --- | --- | --- |
Answer
RG RF GAIN
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 | P1  0: Fixed |     |     |     |
| --- | --- | ----- | ----- | ---- | ------------ | --- | --- | --- |
Set
|     | R G P1 | P2 P2 P2 | ;     |      | P2  000 - 255 |     |     |     |
| --- | ------ | -------- | ----- | ---- | ------------- | --- | --- | --- |
|     | 1 2    | 3 4 5    | 6 7 8 | 9 10 |               |     |     |     |
Read
|     | R G P1 | ;     |       |      |     |     |     |     |
| --- | ------ | ----- | ----- | ---- | --- | --- | --- | --- |
|     | 1 2    | 3 4 5 | 6 7 8 | 9 10 |     |     |     |     |
Answer
|     | R G P1 | P2 P2 P2 | ;   |     |     |     |     |     |
| --- | ------ | -------- | --- | --- | --- | --- | --- | --- |
RI RADIO INFORMATION
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 | P1  0: Hi-SWR  | A: TX LED  |     | P2  0: OFF |
| --- | --- | ----- | ----- | ---- | -------------- | ---------- | --- | ---------- |
Set
|      |        |       |       |      |   3: REC      |     |     |   1: ON |
| ---- | ------ | ----- | ----- | ---- | ------------- | --- | --- | ------- |
|      | 1 2    | 3 4 5 | 6 7 8 | 9 10 |   4: PLAY     |     |     |         |
| Read |        |       |       |      |   5: VFO-A TX |     |     |         |
|      | R I P1 | ;     |       |      |               |     |     |         |
  6: VFO-B TX
|        | 1 2    | 3 4 5 | 6 7 8 | 9 10 |               |     |     |     |
| ------ | ------ | ----- | ----- | ---- | ------------- | --- | --- | --- |
| Answer |        |       |       |      |   7: VFO-A RX |     |     |     |
|        | R I P1 | P2 ;  |       |      |               |     |     |     |
RL NOISE REDUCTION LEVEL
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 | P1  0: Fixed |     |     |     |
| --- | --- | ----- | ----- | ---- | ------------ | --- | --- | --- |
Set
|     | R L P1 | P2 P2 | ;     |      | P2  01 - 15 |     |     |     |
| --- | ------ | ----- | ----- | ---- | ----------- | --- | --- | --- |
|     | 1 2    | 3 4 5 | 6 7 8 | 9 10 |             |     |     |     |
Read
|     | R L P1 | ;     |       |      |     |     |     |     |
| --- | ------ | ----- | ----- | ---- | --- | --- | --- | --- |
|     | 1 2    | 3 4 5 | 6 7 8 | 9 10 |     |     |     |     |
Answer
|     | P1  | P2 P2 | ;   |     |     |     |     |     |
| --- | --- | ----- | --- | --- | --- | --- | --- | --- |
|     | R L |       |     |     |     |     |     |     |
RM READ METER
1 2 3 4 5 6 7 8 9 10 P1  0: Depends on the front panel METER    4: ALC
Set
|     |     |     |     |     |   1: S   |     |     |   5: PO |
| --- | --- | --- | --- | --- | -------- | --- | --- | ------- |
1 2 3 4 5 6 7 8 9 10   2: Depends on the front panel METER    6: SWR
Read
|        | R M P1 | ;        |       |      |       (PO / COMP / ALC / SWR / ID / VDD)   |     |        | 7: ID                         |
| ------ | ------ | -------- | ----- | ---- | ------------------------------------------ | --- | ------ | ----------------------------- |
|        |        |          |       |      |   3: COMP                                  |     |        |   8: VDD                      |
| Answer | 1 2    | 3 4 5    | 6 7 8 | 9 10 | P2  0 - 255                                |     |        |                               |
|        | R M P1 | P2 P2 P2 | ;     |      |                                            |     |        |                               |
|        |        |          |       |      | 15                                         |     | FT-991 |  CAT Operation Reference Book |

|     | CAT (C |         |     |  A   |     |  T         |     | ) o |          |     |
| --- | ------ | ------- | --- | ---- | --- | ---------- | --- | --- | -------- | --- |
|     |        | ompuTer |     | ided |     | rAnsCeiver |     |     | perATion |     |
RS RADIO STATUS
|     | 1 2 | 3 4 5 | 6 7 | 8 9 | 10  |                |     |     |     |     |
| --- | --- | ----- | --- | --- | --- | -------------- | --- | --- | --- | --- |
| Set |     |       |     |     | P1  | 0: NORMAL MODE |     |     |     |     |
|     |     |       |     |     |     | 1: MENU MODE   |     |     |     |     |
|     | 1 2 | 3 4 5 | 6 7 | 8 9 | 10  |                |     |     |     |     |
Read
|     | R S | ;     |     |     |     |     |     |     |     |     |
| --- | --- | ----- | --- | --- | --- | --- | --- | --- | --- | --- |
|     | 1 2 | 3 4 5 | 6 7 | 8 9 | 10  |     |     |     |     |     |
Answer
|     | R S P1 | ;   |     |     |     |     |     |     |     |     |
| --- | ------ | --- | --- | --- | --- | --- | --- | --- | --- | --- |
RT CLAR
| Set | 1 2    | 3 4 5 | 6 7 | 8 9 | 10 P1	 | 0:	RX	Clarifier	“OFF” |     |     |     |     |
| --- | ------ | ----- | --- | --- | ------ | --------------------- | --- | --- | --- | --- |
|     | R T P1 | ;     |     |     | 	      | 1:	RX	Clarifier	“ON”  |     |     |     |     |
|     | 1 2    | 3 4 5 | 6 7 | 8 9 | 10     |                       |     |     |     |     |
Read
|     | R T | ;     |     |     |     |     |     |     |     |     |
| --- | --- | ----- | --- | --- | --- | --- | --- | --- | --- | --- |
|     | 1 2 | 3 4 5 | 6 7 | 8 9 | 10  |     |     |     |     |     |
Answer
|     | R T P1 | ;   |     |     |     |     |     |     |     |     |
| --- | ------ | --- | --- | --- | --- | --- | --- | --- | --- | --- |
RU RX CLARIFIER PLUS OFFSET
|     | 1 2 | 3 4 5 | 6 7 | 8 9 | 10 P1  | 0000 - 9999 (Hz) |     |     |     |     |
| --- | --- | ----- | --- | --- | ------ | ---------------- | --- | --- | --- | --- |
Set
|     | R U P1 | P1 P1 P1 | ;   |     |     |     |     |     |     |     |
| --- | ------ | -------- | --- | --- | --- | --- | --- | --- | --- | --- |
|     | 1 2    | 3 4 5    | 6 7 | 8 9 | 10  |     |     |     |     |     |
Read
|     | 1 2 | 3 4 5 | 6 7 | 8 9 | 10  |     |     |     |     |     |
| --- | --- | ----- | --- | --- | --- | --- | --- | --- | --- | --- |
Answer
SC SCAN
|     | 1 2 | 3 4 5 | 6 7 | 8 9 | 10 P1  | 0: Scan “OFF” |     |     |     |     |
| --- | --- | ----- | --- | --- | ------ | ------------- | --- | --- | --- | --- |
Set
|     | S C P1 | ;     |     |     |     | 1: Scan “ON” (UP ward)   |     |     |     |     |
| --- | ------ | ----- | --- | --- | --- | ------------------------ | --- | --- | --- | --- |
|     |        |       |     |     |     | 2: Scan “ON” (DOWN ward) |     |     |     |     |
|     | 1 2    | 3 4 5 | 6 7 | 8 9 | 10  |                          |     |     |     |     |
Read
|     | S C | ;     |     |     |     |     |     |     |     |     |
| --- | --- | ----- | --- | --- | --- | --- | --- | --- | --- | --- |
|     | 1 2 | 3 4 5 | 6 7 | 8 9 | 10  |     |     |     |     |     |
Answer
|     | S C P1 | ;   |     |     |     |     |     |     |     |     |
| --- | ------ | --- | --- | --- | --- | --- | --- | --- | --- | --- |
SD CW BREAK-IN DELAY TIME
|     | 1 2 | 3 4 5 | 6 7 | 8 9 | 10 P1  | 0030 - 3000 msec |     |     |     |     |
| --- | --- | ----- | --- | --- | ------ | ---------------- | --- | --- | --- | --- |
Set
|     | S D P1 | P1 P1 P1 | ;   |     |     |     |     |     |     |     |
| --- | ------ | -------- | --- | --- | --- | --- | --- | --- | --- | --- |
|     | 1 2    | 3 4 5    | 6 7 | 8 9 | 10  |     |     |     |     |     |
Read
|     | S D | ;     |     |     |     |     |     |     |     |     |
| --- | --- | ----- | --- | --- | --- | --- | --- | --- | --- | --- |
|     | 1 2 | 3 4 5 | 6 7 | 8 9 | 10  |     |     |     |     |     |
Answer
|     | S D P1 | P1 P1 P1 | ;   |     |     |     |     |     |     |     |
| --- | ------ | -------- | --- | --- | --- | --- | --- | --- | --- | --- |
SH WIDTH
|     | 1 2 | 3 4 5 | 6 7 | 8 9 | 10 P1  | 0: Fixed |     |     |     |     |
| --- | --- | ----- | --- | --- | ------ | -------- | --- | --- | --- | --- |
Set
|     | S H P1 | P2 P2 | ;   |     | P2  | 00 (See Table) |     |     |     |     |
| --- | ------ | ----- | --- | --- | --- | -------------- | --- | --- | --- | --- |
|     | 1 2    | 3 4 5 | 6 7 | 8 9 | 10  |                |     |     |     |     |
Read
|     | S H P1 | ;     |     |     |     |     |     |     |     |     |
| --- | ------ | ----- | --- | --- | --- | --- | --- | --- | --- | --- |
|     | 1 2    | 3 4 5 | 6 7 | 8 9 | 10  |     |     |     |     |     |
Answer
|     | S H P1  | P2 P2 | ;   |     |     |           |     |     |     |     |
| --- | ------- | ----- | --- | --- | --- | --------- | --- | --- | --- | --- |
|     | Command |       |     |     |     | Bandwidth |     |     |     |     |
P2 SSB (Narrow) SSB (Wide) CW (Narrow) CW (Wide) RTTY/PSK (Narrow) RTTY/PSK (Wide)
|     | 00 (Default) | 1500 Hz |     | 2400 Hz |     | 500 Hz | 2400 Hz |        | 300 Hz                        | 500 Hz  |
| --- | ------------ | ------- | --- | ------- | --- | ------ | ------- | ------ | ----------------------------- | ------- |
|     | 01           | 200 Hz  |     | -       |     | 50 Hz  | -       |        | 50 Hz                         | -       |
|     | 02           | 400 Hz  |     | -       |     | 100 Hz | -       |        | 100 Hz                        | -       |
|     | 03           | 600 Hz  |     | -       |     | 150 Hz | -       |        | 150 Hz                        | -       |
|     | 04           | 850 Hz  |     | -       |     | 200 Hz | -       |        | 200 Hz                        | -       |
|     | 05           | 1100 Hz |     | -       |     | 250 Hz | -       |        | 250 Hz                        | -       |
|     | 06           | 1350 Hz |     | -       |     | 300 Hz | -       |        | 300 Hz                        | -       |
|     | 07           | 1500 Hz |     | -       |     | 350 Hz | -       |        | 350 Hz                        | -       |
|     | 08           | 1650 Hz |     | -       |     | 400 Hz | -       |        | 400 Hz                        | -       |
|     | 09           | 1800 Hz |     | 1800 Hz |     | 450 Hz | -       |        | 450 Hz                        | -       |
|     | 10           | -       |     | 1950 Hz |     | 500 Hz | 500 Hz  |        | 500 Hz                        | 500 Hz  |
|     | 11           | -       |     | 2100 Hz |     | -      | 800 Hz  |        | -                             | 800 Hz  |
|     | 12           | -       |     | 2200 Hz |     | -      | 1200 Hz |        | -                             | 1200 Hz |
|     | 13           | -       |     | 2300 Hz |     | -      | 1400 Hz |        | -                             | 1400 Hz |
|     | 14           | -       |     | 2400 Hz |     | -      | 1700 Hz |        | -                             | 1700 Hz |
|     | 15           | -       |     | 2500 Hz |     | -      | 2000 Hz |        | -                             | 2000 Hz |
|     | 16           | -       |     | 2600 Hz |     | -      | 2400 Hz |        | -                             | 2400 Hz |
|     | 17           | -       |     | 2700 Hz |     | -      | 3000 Hz |        | -                             | 3000 Hz |
|     | 18           | -       |     | 2800 Hz |     | -      | -       |        | -                             | -       |
|     | 19           | -       |     | 2900 Hz |     | -      | -       |        | -                             | -       |
|     | 20           | -       |     | 3000 Hz |     | -      | -       |        | -                             | -       |
|     | 21           | -       |     | 3200 Hz |     | -      | -       |        | -                             | -       |
|     |              |         |     |         |     | 16     |         | FT-991 |  CAT Operation Reference Book |         |

|     | CAT (C |         |     |  A   |  T         | ) o |          |
| --- | ------ | ------- | --- | ---- | ---------- | --- | -------- |
|     |        | ompuTer |     | ided | rAnsCeiver |     | perATion |
SM S-METER READING
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |              |     |     |
| --- | --- | ----- | ----- | ---- | ------------ | --- | --- |
| Set |     |       |       |      | P1  0: Fixed |     |     |
P2  000 - 255
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |
| --- | --- | ----- | ----- | ---- | --- | --- | --- |
Read
|     | S M P1 | ;     |       |      |     |     |     |
| --- | ------ | ----- | ----- | ---- | --- | --- | --- |
|     | 1 2    | 3 4 5 | 6 7 8 | 9 10 |     |     |     |
Answer
|     | S M P1 | P2 P2 P2 | ;   |     |     |     |     |
| --- | ------ | -------- | --- | --- | --- | --- | --- |
SQ SQUELCLH LEVEL
| Set | 1 2    | 3 4 5    | 6 7 8 | 9 10 | P1  0: Fixed  |     |     |
| --- | ------ | -------- | ----- | ---- | ------------- | --- | --- |
|     | S Q P1 | P2 P2 P2 | ;     |      | P2  000 - 100 |     |     |
|     | 1 2    | 3 4 5    | 6 7 8 | 9 10 |               |     |     |
Read
|     | S Q P1 | ;     |       |      |     |     |     |
| --- | ------ | ----- | ----- | ---- | --- | --- | --- |
|     | 1 2    | 3 4 5 | 6 7 8 | 9 10 |     |     |     |
Answer
|     | S Q P1 | P2 P2 P2 | ;   |     |     |     |     |
| --- | ------ | -------- | --- | --- | --- | --- | --- |
SV SWAP VFO
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |
| --- | --- | ----- | ----- | ---- | --- | --- | --- |
Set
|     | S V | ;     |       |      |     |     |     |
| --- | --- | ----- | ----- | ---- | --- | --- | --- |
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |
Read
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |
| --- | --- | ----- | ----- | ---- | --- | --- | --- |
Answer
TS TXW
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 | P1  0: TXW “OFF” |     |     |
| --- | --- | ----- | ----- | ---- | ---------------- | --- | --- |
Set
|     | T S P1 | ;     |       |      |   1: TXW “ON” |     |     |
| --- | ------ | ----- | ----- | ---- | ------------- | --- | --- |
|     | 1 2    | 3 4 5 | 6 7 8 | 9 10 |               |     |     |
Read
|     | T S | ;     |       |      |     |     |     |
| --- | --- | ----- | ----- | ---- | --- | --- | --- |
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |
Answer
|     | T S P1 | ;   |     |     |     |     |     |
| --- | ------ | --- | --- | --- | --- | --- | --- |
TX TX SET
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 | P1  0: RADIO TX “OFF”     CAT TX “OFF” |     |     |
| --- | --- | ----- | ----- | ---- | -------------------------------------- | --- | --- |
Set
|     | T X P1 | ;     |       |      |   1: RADIO TX “OFF”     CAT TX “ON”          |     |     |
| --- | ------ | ----- | ----- | ---- | -------------------------------------------- | --- | --- |
|     | 1 2    | 3 4 5 | 6 7 8 | 9 10 |   2: RADIO TX “ON”     CAT TX “OFF” (Answer) |     |     |
Read
|     | T X | ;     |       |      |     |     |     |
| --- | --- | ----- | ----- | ---- | --- | --- | --- |
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |
Answer
|     | T X P1 | ;   |     |     |     |     |     |
| --- | ------ | --- | --- | --- | --- | --- | --- |
UL PLL UNLOCK STATUS
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 | P1  0: PLL “Lock” |     |     |
| --- | --- | ----- | ----- | ---- | ----------------- | --- | --- |
Set
  1: PLL “Unlock”
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |
| --- | --- | ----- | ----- | ---- | --- | --- | --- |
Read
|     | U L | ;     |       |      |     |     |     |
| --- | --- | ----- | ----- | ---- | --- | --- | --- |
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |
Answer
|     | U L P1 | ;   |     |     |     |     |     |
| --- | ------ | --- | --- | --- | --- | --- | --- |
UP UP
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |
| --- | --- | ----- | ----- | ---- | --- | --- | --- |
Set
|     | U P | ;     |       |      |     |     |     |
| --- | --- | ----- | ----- | ---- | --- | --- | --- |
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |
Read
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |
| --- | --- | ----- | ----- | ---- | --- | --- | --- |
Answer
VD VOX DELAY TIME / DATA VOX DELAY TIME
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 | P1  0030 - 3000 msec (10 msec multiples) |     |     |
| --- | --- | ----- | ----- | ---- | ---------------------------------------- | --- | --- |
Set
V D P1 P1 P1 P1 ; VD command has different parameters to be changed according to the setting of Menu
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 | item “142 VOX SELECT”. |     |     |
| --- | --- | ----- | ----- | ---- | ---------------------- | --- | --- |
Read
|     | V D | ;   |     |     | “MIC”:  VOX DELAY |     |     |
| --- | --- | --- | --- | --- | ----------------- | --- | --- |
“DATA”: DATA VOX DELAY
| Answer | 1 2    | 3 4 5    | 6 7 8 | 9 10 |     |        |                               |
| ------ | ------ | -------- | ----- | ---- | --- | ------ | ----------------------------- |
|        | V D P1 | P1 P1 P1 | ;     |      |     |        |                               |
|        |        |          |       |      | 17  | FT-991 |  CAT Operation Reference Book |

|     | CAT (C |         |     |  A   |     |  T         | ) o |          |
| --- | ------ | ------- | --- | ---- | --- | ---------- | --- | -------- |
|     |        | ompuTer |     | ided |     | rAnsCeiver |     | perATion |
VG VOX GAIN
|     | 1 2 | 3 4 5 | 6 7 8 | 9   | 10  |           |     |     |
| --- | --- | ----- | ----- | --- | --- | --------- | --- | --- |
| Set |     |       |       |     | P1  | 000 - 100 |     |     |
|     | P1  | P1 P1 | ;     |     |     |           |     |     |
|     | V G |       |       |     |     |           |     |     |
|     | 1 2 | 3 4 5 | 6 7 8 | 9   | 10  |           |     |     |
Read
|     | V G | ;     |       |     |     |     |     |     |
| --- | --- | ----- | ----- | --- | --- | --- | --- | --- |
|     | 1 2 | 3 4 5 | 6 7 8 | 9   | 10  |     |     |     |
Answer
|     | V G P1 | P1 P1 | ;   |     |     |     |     |     |
| --- | ------ | ----- | --- | --- | --- | --- | --- | --- |
VM VFO-A TO MEMORY CHANNEL
| Set | 1 2 | 3 4 5 | 6 7 8 | 9   | 10  |     |     |     |
| --- | --- | ----- | ----- | --- | --- | --- | --- | --- |
|     | V M | ;     | ;     |     |     |     |     |     |
|     | 1 2 | 3 4 5 | 6 7 8 | 9   | 10  |     |     |     |
Read
|     | 1 2 | 3 4 5 | 6 7 8 | 9   | 10  |     |     |     |
| --- | --- | ----- | ----- | --- | --- | --- | --- | --- |
Answer
VX VOX STATUS
|     | 1 2 | 3 4 5 | 6 7 8 | 9   | 10 P1  | 0: VOX “OFF” |     |     |
| --- | --- | ----- | ----- | --- | ------ | ------------ | --- | --- |
Set
|     | V X P1 | ;     | ;     |     |     | 1: VOX “ON” |     |     |
| --- | ------ | ----- | ----- | --- | --- | ----------- | --- | --- |
|     | 1 2    | 3 4 5 | 6 7 8 | 9   | 10  |             |     |     |
Read
|     | V X | ;     |       |     |     |     |     |     |
| --- | --- | ----- | ----- | --- | --- | --- | --- | --- |
|     | 1 2 | 3 4 5 | 6 7 8 | 9   | 10  |     |     |     |
Answer
|     | V X P1 | ;   |     |     |     |     |     |     |
| --- | ------ | --- | --- | --- | --- | --- | --- | --- |
XT TX CLAR
|     | 1 2 | 3 4 5 | 6 7 8 | 9   | 10 P1  | 0: TX CLAR “OFF” |     |     |
| --- | --- | ----- | ----- | --- | ------ | ---------------- | --- | --- |
Set
|     | X T P1 | ;     | ;     |     |     | 1: TX CLAR “ON” |     |     |
| --- | ------ | ----- | ----- | --- | --- | --------------- | --- | --- |
|     | 1 2    | 3 4 5 | 6 7 8 | 9   | 10  |                 |     |     |
Read
|     | X T | ;     |       |     |     |     |     |     |
| --- | --- | ----- | ----- | --- | --- | --- | --- | --- |
|     | 1 2 | 3 4 5 | 6 7 8 | 9   | 10  |     |     |     |
Answer
|     | X T P1 | ;   |     |     |     |     |     |     |
| --- | ------ | --- | --- | --- | --- | --- | --- | --- |
ZI ZERO IN
|     | 1 2 | 3 4 5 | 6 7 8 | 9   | 10 (CW AUTO ZERO IN Function) |     |     |     |
| --- | --- | ----- | ----- | --- | ----------------------------- | --- | --- | --- |
Set
|     | Z I | ;     | ;     |     |     |     |     |     |
| --- | --- | ----- | ----- | --- | --- | --- | --- | --- |
|     | 1 2 | 3 4 5 | 6 7 8 | 9   | 10  |     |     |     |
Read
|     | 1 2 | 3 4 5 | 6 7 8 | 9   | 10  |     |     |     |
| --- | --- | ----- | ----- | --- | --- | --- | --- | --- |
Answer
|     |     |     |     |     |     | 18  | FT-991 |  CAT Operation Reference Book |
| --- | --- | --- | --- | --- | --- | --- | ------ | ----------------------------- |
