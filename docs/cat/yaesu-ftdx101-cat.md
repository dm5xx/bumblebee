CAT Operation Reference Manual
YAESU MUSEN CO., LTD.

CAT (Computer Aided Transceiver) Operation
Overview Connection
The CAT (Computer Aided Transceiver) System in the  ? ? ? ? ?
FTDX101D transceiver provides control of frequency,
VFO, memory, and other settings such as dual-channel
memories and diversity reception using an external
personal computer. This allows multiple control
? ? ? ?
operations to be fully automated with single mouse clicks,
or keystroke operations on the computer keyboard. Pin No. Pin Name I/O Function
?
|     | N/A | --- | --- |
| --- | --- | --- | --- |
Using the RS-232C Cable (Refer to figure 1)
|     |     | O u tp u ts  t | h e   S e r ia l  D a ta   f ro m the  |
| --- | --- | -------------- | -------------------------------------- |
The FTDX101D transceiver has a built-in level converter,  ? SERIAL OUT Output
|     |     | tra n s ce iv e | r  t o  t h e  c o m p u t e r. |
| --- | --- | --------------- | ------------------------------- |
allowing direct connection from the rear-panel RS-232C  Inputs the Serial Data from the
|     | ? SERIAL IN | Input |     |
| --- | ----------- | ----- | --- |
jack to the serial port of your computer without the need  computer to the transceiver.
|     | ? N/A | --- | --- |
| --- | ----- | --- | --- |
of any external boxes.
?
|                                              | GND   | --- | Signal Ground |
| -------------------------------------------- | ----- | --- | ------------- |
| When using the RS-232C cable, set Menu item  | ? N/A | --- | ---           |
| [OPERATION SETTING] ? [GENERAL] ?            | ?     |     |               |
|                                              | RTS   | --- | ---           |
| [TUNER/232C SELECT] to “RS232C”.             | ? CTS | --- | ---           |
?
You will need a serial cable for connection to the RS- N/A --- ---
232C (serial or COM port) connector on your computer.
Purchase a standard serial cable (not the so-called “null
Personal Computer
modem” type), ensuring it has the correct gender and
number of pins (some serial COM port connectors use a
9-pin rather than 25-pin configuration). If your computer
uses a custom connector, you may have to construct the  RS-232C “Straight” Cable
cable. In this case, refer to the technical documentation  COM
supplied with your computer for correct data connection.
Using the USB Cable (Refer to figure 2)
RS-232C
FTDX101D
Note: A USB driver is required for remote control from
|                                                 |     | ANT  1 ANT  2 | EXT SPKR KEY REM METEREXT ALC RS-232C |
| ----------------------------------------------- | --- | ------------- | ------------------------------------- |
| a computer. Download the driver from the Yaesu  |     |               | A B                                   |
LINEAR ACC PTT+13.8VTUNER
website (http://www.yaesu.com).
| The FTDX101D transceiver has a built-in USB to Dual  |     | GND |     |
| ---------------------------------------------------- | --- | --- | --- |
UART Bridge, allowing direct connection from the rear-
panel USB jack to the USB jack of your computer without  Figure 1
the need of any external boxes.
| You will need a USB cable to connect to the USB jack on  | Personal Computer |     |     |
| -------------------------------------------------------- | ----------------- | --- | --- |
your computer.
YAESU MUSEN does not produce CAT System
| operating software due to the wide variety of per- |     | USB Cable |     |
| -------------------------------------------------- | --- | --------- | --- |
sonal computers and operating systems in use today.
USB
However, the information provided in this chapter
USB
explains the serial data structure and opcodes used  FTDX101D
by the CAT system. This information, along with the  EXT SPKR KEY REM METEREXT ALC RS-232C
|     |     | ANT  1 ANT  2 |     |
| --- | --- | ------------- | --- |
A B
short programming examples, is intended to help you  LINEAR ACC PTT+13.8VTUNER
start writing programs on your own. As you become
GND
more familiar with CAT operation, you can custom-
ize programs for your operating needs and utilize the
Figure 2
full operating potential of this system.
1

CAT (Computer Aided Transceiver) Operation
Control Command
A computer control command is composed of an alpha- Parameters
betical command, various parameters, and the terminator Parameters are used to specify information necessary to
that signals the end of the control command. implement the desired command.
Example: Set the MAIN Band frequency to 14.250000 The parameters to be used for each command are prede-
MHz. termined. The number of digits assigned to each parame-
ter is also predetermined. Refer to the “Control Command
FA 014250000 ;
? ? ? List” and the “Control Command Tables” to configure
Command Parameter Terminator the appropriate parameters.
There are three commands for the FTDX101D as shown When configuring parameters, be careful not to make the
below: following mistakes.
Set command: Set a particular condition For example,
(to the FTDX101D) when the correct parameter is “IS00+1000” (IF SHIFT):
Read command: Reads an answer
IS001000;
(from the FTDX101D)
Not enough parameters specified (No direction (+)
Answer command: Transmits a condition
given for the IF shift)
(from the FTDX101D)
IS00+100;
For example, note the following case of the FA command Not enough digits (Only three frequency digits
(Set the MAIN Band frequency): given)
? To set the MAIN Band frequency to 14.250000 MHz, IS00_+_1000;
Unnecessary characters between parameters
the following command is sent from the computer to
the transceiver:
IS00+10000;
Too many digits (Five frequency digits given)
“FA014250000;” (Set command)
? To read the MAIN Band frequency, the following Note: If a particular parameter is not applicable to the FT-
command is sent from the computer to the transceiver: DX101D, the parameter digits should be filled using any
“FA;” (Read command) character except the ASCII control codes (00 to 1Fh) and
? When the Read command above has been sent, the the terminator (;).
following command is returned to the computer:
Terminator
“FA014250000;” (Answer command)
To signal the end of a command, it is necessary to use a
Alphabetical Commands semicolon (;). The digit where this special character must
A command consists of 2 alphabetical characters. appear differs depending on the command used.
You may use either lower or upper case characters. The
commands available for this transceiver are listed in the
“PC Control Command Tables” on the following pages.
2

CAT (Computer Aided Transceiver) Operation
Command Function Set Read Ans. AI Command Function Set Read Ans. AI
| MAIN BAND TO SUB    |       |     | NL NOISE BLANKER LEVEL     | O O O | O   |
| ------------------- | ----- | --- | -------------------------- | ----- | --- |
| AB                  | O X X | X   |                            |       |     |
| Band                |       |     | NR NOISE REDUCTION         | O O O | O   |
| ANTENNA TUNER       |       |     | OPPOSITE BAND              |       |     |
| AC                  | O O O | O   | OI                         | X O O | O   |
| CONTROL             |       |     | NFORMATION                 |       |     |
| AG AF GAIN          | O O O | O   | OS OFFSET (Repeater Shift) | O O O | O   |
| AI AUTO INFORMATION | O O O | X   |                            |       |     |
|                     |       |     | PA PRE-AMP (IPO)           | O O O | O   |
| MAIN BAND TO        |       |     | PB PLAY BACK               | O O O | X   |
| AM                  | O X X | X   |                            |       |     |
| MEMORY CHANNEL      |       |     | PC POWER CONTROL           | O O O | O   |
| AN ANTENNA NUMBER   | O O O | O   | SPEECH PROCESSOR           |       |     |
|                     |       |     | PL                         | O O O | O   |
| SUB BAND TO MAIN    |       |     | LEVEL                      |       |     |
| BA                  | O X X | X   |                            |       |     |
| BAND                |       |     | PR SPEECH PROCESSOR        | O O O | O   |
| BC AUTO NOTCH       | O O O | O   | PS POWER SWITCH            | O O O | X   |
| BD BAND DOWN        | O X X | X   |                            |       |     |
|                     |       |     | QI QMB STORE               | O X X | X   |
| BI BREAK-IN         | O O O | O   |                            |       |     |
|                     |       |     | QR QMB RECALL              | O X X | X   |
| SUB BAND TO MEMORY  |       |     | QS QUICK SPLIT             | O X X | X   |
| BM                  | O X X | X   |                            |       |     |
| CHANNEL             |       |     | RA RF ATTENUATOR           | O O O | O   |
| BP MANUAL NOTCH     | O O O | O   | RC CLAR CLEAR              | O X X | X   |
| BS BAND SELECT      | O X X | X   | RD CLAR DOWN               | O X X | X   |
| BU BAND UP          | O X X | X   |                            |       |     |
|                     |       |     | RF ROOFING FILTER          | O O O | O   |
| BY BUSY             | X O O | O   |                            |       |     |
|                     |       |     | RG RF GAIN                 | O O O | O   |
| CH CHANNEL UP/DOWN  | O X X | X   |                            |       |     |
|                     |       |     | RI RADIO INFORMATION       | X O O | O   |
| CN CTCSS/DCS NUMBER | O O O | O   | NOISE REDUCTION            |       |     |
|                     |       |     | RL                         | O O O | O   |
| CO CONTOUR          | O O O | O   | LEVEL                      |       |     |
| CS CW SPOT          | O O O | O   | RM READ METER              | X O O | O   |
| CT CTCSS            | O O O | O   | RS RADIO STATUS            | X O O | X   |
| DA DIMMER           | O O O | X   |                            |       |     |
|                     |       |     | RT CLAR                    | O O O | O   |
| DN DOWN             | O X X | X   |                            |       |     |
|                     |       |     | RU CLAR UP                 | O X X | X   |
| DT DATE AND TIME    | O O O | X   | SC SCAN                    | O O O | O   |
| ED ENCORDER DOWN    | O X X | X   | SEMI BREAK-IN DELAY        |       |     |
|                     |       |     | SD                         | O O O | O   |
| EM ENCODE MEMORY    | O O O | X   | TIME                       |       |     |
| EN ENCODE           | O X X | X   | SF SUB DIAL                | O O O | O   |
| EU ENCORDER UP      | O X X | X   | SH WIDTH                   | O O O | O   |
| EX MENU             | O O O | O   |                            |       |     |
|                     |       |     | SM S METER                 | X O O | X   |
| FREQUENCY MAIN      |       |     | SQ SQUELCH LEVEL           | O O O | O   |
| FA                  | O O O | O   |                            |       |     |
| BAND                |       |     | ST SPLIT                   | O O O | O   |
| FREQUENCY SUB       |       |     | SV SWAP VFO                | O X X | X   |
| FB                  | O O O | O   |                            |       |     |
| BAND                |       |     | SY SYNC                    | O O O | O   |
| FN FINE TUNING      | O O O | O   | TX TX SET                  | O O O | O   |
| FS FAST STEP        | O O O | O   |                            |       |     |
|                     |       |     | UL UNLOCK                  | X O O | O   |
| FT FUNCTION TX      | O O O | O   |                            |       |     |
|                     |       |     | UP UP                      | O X X | X   |
| GT AGC FUNCTION     | O O O | O   |                            |       |     |
|                     |       |     | VD VOX DELAY TIME          | O O O | O   |
| ID IDENTIFICATION   | X O O | X   | VG VOX GAIN                | O O O | O   |
| IF INFORMATION      | X O O | O   | VM [V/M] KEY FUNCTION      | O X X | X   |
| IS IF-SHIFT         | O O O | O   | VS VFO SELECT              | O O O | O   |
| KM KEYER MEMORY     | O O O | X   |                            |       |     |
|                     |       |     | VT VCT(VC TUNE)            | O O O | O   |
| KP KEY PITCH        | O O O | O   |                            |       |     |
|                     |       |     | VX VOX                     | O O O | O   |
| KR KEYER            | O O O | O   |                            |       |     |
|                     |       |     | XT TX CLAR                 | O O O | O   |
| KS KEY SPEED        | O O O | O   | ZI ZERO IN                 | O X X | X   |
| KY CW KEYING        | O X X | X   |                            |       |     |
| LK LOCK             | O O O | O   |                            |       |     |
| LM LOAD MESSEGE     | O O O | X   |                            |       |     |
MEMORY CHANNEL TO
| MA  | O X X | X   |     |     |     |
| --- | ----- | --- | --- | --- | --- |
MAIN BAND
MEMORY CHANNEL TO
| MB  | O X X | X   |     |     |     |
| --- | ----- | --- | --- | --- | --- |
SUB BAND
| MC MEMORY CHANNEL | O O O | X   |     |     |     |
| ----------------- | ----- | --- | --- | --- | --- |
| MD MODE           | O O O | O   |     |     |     |
| MG MIC GAIN       | O O O | O   |     |     |     |
| ML MONITOR LEVEL  | O O O | O   |     |     |     |
| MR MEMORY READ    | X O O | X   |     |     |     |
| MS METER SW       | O O O | O   |     |     |     |
MEMORY CHANNEL
| MT  | O O O | X   |     |     |     |
| --- | ----- | --- | --- | --- | --- |
WRITE/TAG
| MW MEMORY WRITE  | O X X | X   |     |     |     |
| ---------------- | ----- | --- | --- | --- | --- |
| MX MOX SET       | O O O | O   |     |     |     |
| NA NARROW        | O O O | O   |     |     |     |
| NB NOISE BLANKER | O O O | O   |     |     |     |
3

CAT (Computer Aided Transceiver) Operation
AB MAIN BAND TO SUB BAND
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10  |     |
| --- | --- | ----- | ------- | --- | --- |
Set
|     | A B | ;     |         |     |     |
| --- | --- | ----- | ------- | --- | --- |
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10  |     |
Read
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10  |     |
| --- | --- | ----- | ------- | --- | --- |
Answer
AC ANTENNA TUNER CONTROL
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10 P1  0: Fixed  | P3  0: Tuner “OFF” |
| --- | --- | ----- | ------- | ---------------- | ------------------ |
Set
|     | A C P1 | P2 P3 | ;       | P2  0: Fixed  |   1: Tuner “ON”                 |
| --- | ------ | ----- | ------- | ------------- | ------------------------------- |
|     | 1 2    | 3 4 5 | 6 7 8 9 | 10            |   2: Tuning Start / Tuning Stop |
Read
|     | A C | ;     |         |     |     |
| --- | --- | ----- | ------- | --- | --- |
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10  |     |
Answer
|     | A C P1 | P2 P3 | ;   |     |     |
| --- | ------ | ----- | --- | --- | --- |
AG AF GAIN
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10 P1  0: MAIN BAND |     |
| --- | --- | ----- | ------- | ------------------- | --- |
Set
|     | A G P1 | P2 P2 P2 | ;       |   1: SUB BAND    |     |
| --- | ------ | -------- | ------- | ---------------- | --- |
|     | 1 2    | 3 4 5    | 6 7 8 9 | 10 P2  000 - 255 |     |
Read
|     | P1  | ;     |         |     |     |
| --- | --- | ----- | ------- | --- | --- |
|     | A G |       |         |     |     |
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10  |     |
Answer
|     | A G P1 | P2 P2 P2 | ;   |     |     |
| --- | ------ | -------- | --- | --- | --- |
AI AUTO INFORMATION
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10 P1  0: Auto Information “OFF” |     |
| --- | --- | ----- | ------- | -------------------------------- | --- |
Set
|      | A I P1 | ;     |         |   1: Auto Information “ON” |     |
| ---- | ------ | ----- | ------- | -------------------------- | --- |
| Read | 1 2    | 3 4 5 | 6 7 8 9 | 10                         |     |
This parameter is set to “0” (OFF) automatically when the transceiver is turned “OFF”.
|     | A I | ;     |         |     |     |
| --- | --- | ----- | ------- | --- | --- |
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10  |     |
Answer
|     | A I P1 | ;   |     |     |     |
| --- | ------ | --- | --- | --- | --- |
AM MAIN BAND TO MEMORY CHANNEL
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10  |     |
| --- | --- | ----- | ------- | --- | --- |
Set
|     | A M | ;     |         |     |     |
| --- | --- | ----- | ------- | --- | --- |
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10  |     |
Read
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10  |     |
| --- | --- | ----- | ------- | --- | --- |
Answer
AN ANTENNA NUMBER
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10 P1  0: MAIN BAND |     |
| --- | --- | ----- | ------- | ------------------- | --- |
Set
|     | A N P1 | P2 ; |     |   1: SUB BAND |     |
| --- | ------ | ---- | --- | ------------- | --- |
P2  1: ANT1
|      | 1 2    | 3 4 5 | 6 7 8 9 | 10        |     |
| ---- | ------ | ----- | ------- | --------- | --- |
| Read |        |       |         |   2: ANT2 |     |
|      | A N P1 | ;     |         |           |     |
  3: ANT3
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10 P4  0: Fixed |     |
| --- | --- | ----- | ------- | --------------- | --- |
Answer
|     | A N P1 | P2 P4 | ;   |     |     |
| --- | ------ | ----- | --- | --- | --- |
BA SUB BAND TO MAIN BAND
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10  |     |
| --- | --- | ----- | ------- | --- | --- |
Set
|     | B A | ;     |         |     |     |
| --- | --- | ----- | ------- | --- | --- |
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10  |     |
Read
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10  |     |
| --- | --- | ----- | ------- | --- | --- |
Answer
BC AUTO NOTCH
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10               |     |
| --- | --- | ----- | ------- | ---------------- | --- |
| Set |     |       |         | P1  0: MAIN BAND |     |
|     | P1  | P2 ;  |         |   1: SUB BAND    |     |
|     | B C |       |         |                  |     |
P2  0: Auto Notch “OFF”
|      | 1 2    | 3 4 5 | 6 7 8 9 | 10                   |     |
| ---- | ------ | ----- | ------- | -------------------- | --- |
| Read |        |       |         |   1: Auto Notch “ON” |     |
|      | B C P1 | ;     |         |                      |     |
|      | 1 2    | 3 4 5 | 6 7 8 9 | 10                   |     |
Answer
|     | B C P1 | P2 ; |     |     |     |
| --- | ------ | ---- | --- | --- | --- |
4

CAT (Computer Aided Transceiver) Operation
BD BAND DOWN
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10 P1  0: MAIN BAND |     |     |
| --- | --- | ----- | ------- | ------------------- | --- | --- |
Set
|     | B D P1 | ;     |         |   1: SUB BAND |     |     |
| --- | ------ | ----- | ------- | ------------- | --- | --- |
|     | 1 2    | 3 4 5 | 6 7 8 9 | 10            |     |     |
Read
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10  |     |     |
| --- | --- | ----- | ------- | --- | --- | --- |
Answer
BI BREAK-IN
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10 P1  0: Break-in “OFF” |     |     |
| --- | --- | ----- | ------- | ------------------------ | --- | --- |
Set
|     | B I P1 | ;     |         |   1: Break-in “ON” |     |     |
| --- | ------ | ----- | ------- | ------------------ | --- | --- |
|     | 1 2    | 3 4 5 | 6 7 8 9 | 10                 |     |     |
Read
|     | B I | ;     |         |     |     |     |
| --- | --- | ----- | ------- | --- | --- | --- |
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10  |     |     |
Answer
|     | B I P1 | ;   |     |     |     |     |
| --- | ------ | --- | --- | --- | --- | --- |
BM SUB BAND TO MEMORY CHANNEL
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10  |     |     |
| --- | --- | ----- | ------- | --- | --- | --- |
Set
|     | B M | ;     |         |     |     |     |
| --- | --- | ----- | ------- | --- | --- | --- |
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10  |     |     |
Read
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10  |     |     |
| --- | --- | ----- | ------- | --- | --- | --- |
Answer
BP MANUAL NOTCH
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10 P1  0: MAIN BAND  |     | P3  P2=0 |
| --- | --- | ----- | ------- | -------------------- | --- | -------- |
Set
|      | B P P1 | P2 P3 P3 | P3 ;    |   1: SUB BAND                 |     |     000: “OFF”                   |
| ---- | ------ | -------- | ------- | ----------------------------- | --- | -------------------------------- |
|      |        |          |         | P2  0: Manual NOTCH “ON/OFF”  |     |     001: “ON”                    |
| Read | 1 2    | 3 4 5    | 6 7 8 9 | 10                            |     |                                  |
|      |        |          |         |   1: Manual NOTCH LEVEL       |     |   P2=1                           |
|      | B P P1 | P2 ;     |         |                               |     |                                  |
|      |        |          |         |                               |     |     001 - 320                    |
|      | 1 2    | 3 4 5    | 6 7 8 9 | 10                            |     |     (NOTCH Frequency : x 10 Hz ) |
Answer
|     | B P P1 | P2 P3 P3 | P3 ; |     |     |     |
| --- | ------ | -------- | ---- | --- | --- | --- |
BS BAND SELECT
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10 P1  00: 1.8 MHz  | 06: 18 MHz  | 12: MW |
| --- | --- | ----- | ------- | ------------------- | ----------- | ------ |
Set
|      | B S P1 | P1 ;  |         |   01: 3.5 MHz    | 07: 21 MHz    | 13: -      |
| ---- | ------ | ----- | ------- | ---------------- | ------------- | ---------- |
|      |        |       |         |   02: 5 MHz      | 08: 24.5 MHz  | 14: -      |
|      | 1 2    | 3 4 5 | 6 7 8 9 | 10               |               |            |
| Read |        |       |         |   03: 7 MHz      | 09: 28 MHz    | 15: -      |
|      |        |       |         |   04: 10 MHz     | 10: 50 MHz    | 16: -      |
|      | 1 2    | 3 4 5 | 6 7 8 9 | 10   05: 14 MHz  | 11: GEN       | 17: 70 MHz |
Answer
BU BAND UP
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10 P1  0: MAIN BAND |     |     |
| --- | --- | ----- | ------- | ------------------- | --- | --- |
Set
|     | B U P1 | ;     |         |   1: SUB BAND |     |     |
| --- | ------ | ----- | ------- | ------------- | --- | --- |
|     | 1 2    | 3 4 5 | 6 7 8 9 | 10            |     |     |
Read
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10  |     |     |
| --- | --- | ----- | ------- | --- | --- | --- |
Answer
BY BUSY
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10                             |     |     |
| --- | --- | ----- | ------- | ------------------------------ | --- | --- |
| Set |     |       |         | P1  0: MAIN BAND RX BUSY “OFF” |     |     |
  1: MAIN BAND RX BUSY “ON”
P2  0: SUB BAND RX BUSY “OFF”
|      | 1 2 | 3 4 5 | 6 7 8 9 | 10                         |     |     |
| ---- | --- | ----- | ------- | -------------------------- | --- | --- |
| Read |     |       |         |   1: SUB BAND RX BUSY “ON” |     |     |
|      | B Y | ;     |         |                            |     |     |
|      | 1 2 | 3 4 5 | 6 7 8 9 | 10                         |     |     |
Answer
|     | B Y P1 | P2 ; |     |     |     |     |
| --- | ------ | ---- | --- | --- | --- | --- |
CH CHANNEL UP/DOWN
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10                         |     |     |
| --- | --- | ----- | ------- | -------------------------- | --- | --- |
| Set |     |       |         | P1  0: Memory Channel “UP” |     |     |
|     | P1  | ;     |         |   1: Memory Channel “DOWN” |     |     |
|     | C H |       |         |                            |     |     |
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10                         |     |     |
Read
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10  |     |     |
| --- | --- | ----- | ------- | --- | --- | --- |
Answer
5

CAT (Computer Aided Transceiver) Operation
CN CTCSS TONE FREQUENCY
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 P1  0: MAIN BAND |     |
| --- | --- | ----- | ----- | --------------------- | --- |
Set
|     | C N P1 | P2 P3 P3 | P3 ;  |   1: SUB BAND     |     |
| --- | ------ | -------- | ----- | ----------------- | --- |
|     | 1 2    | 3 4 5    | 6 7 8 | 9 10 P2  0: CTCSS |     |
Read
C N P1 P2 ; P3  000 - 049: Tone Frequency Number (See Table 1)
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |
| --- | --- | ----- | ----- | ---- | --- |
Answer
|     | C N P1 | P2 P3 P3 | P3 ; |     |     |
| --- | ------ | -------- | ---- | --- | --- |
CO CONTOUR
1 2 3 4 5 6 7 8 9 10 P1  0: MAIN BAND  P3  P2=0 0000: CONTOUR “OFF”
Set
C O P1 P2 P3 P3 P3 P3 ;   1: SUB BAND      0001: CONTOUR “ON”
|      |        |       |       | P2  0: CONTOUR “ON/OFF”  |   P2=1 0010 - 3200                  |
| ---- | ------ | ----- | ----- | ------------------------ | ----------------------------------- |
|      | 1 2    | 3 4 5 | 6 7 8 | 9 10                     |                                     |
| Read |        |       |       |   1: CONTOUR FREQ        |     (CONTOUR Frequency:10 - 3200Hz) |
|      | C O P1 | P2 ;  |       |                          |                                     |
|      |        |       |       |   2: APF “ON/OFF”        |   P2=2 0000: APF “OFF”              |
|      |        |       |       |   3: APF FREQ            |     0001: APF “ON”                  |
|      | 1 2    | 3 4 5 | 6 7 8 | 9 10                     |                                     |
Answer       P2=3 0000 - 0050 (APF Frequency: -250 - 250 Hz )
|     | C O P1 | P2 P3 P3 | P3 P3 | ;   |     |
| --- | ------ | -------- | ----- | --- | --- |
CS CW SPOT
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 P1  0: OFF |     |
| --- | --- | ----- | ----- | --------------- | --- |
Set
|     | C S P1 | ;     |       |   1: ON |     |
| --- | ------ | ----- | ----- | ------- | --- |
|     | 1 2    | 3 4 5 | 6 7 8 | 9 10    |     |
Read
;
|     | C S |       |       |      |     |
| --- | --- | ----- | ----- | ---- | --- |
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |
Answer
|     | C S P1 | ;   |     |     |     |
| --- | ------ | --- | --- | --- | --- |
CT CTCSS
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 P1  0: MAIN BAND |     |
| --- | --- | ----- | ----- | --------------------- | --- |
Set
|     | C T P1 | P2 ; |     |   1: SUB BAND |     |
| --- | ------ | ---- | --- | ------------- | --- |
P2  0: CTCSS “OFF”
| Read | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |
| ---- | --- | ----- | ----- | ---- | --- |
  1: CTCSS ENC/DEC
|     | C T P1 | ;   |     |     |     |
| --- | ------ | --- | --- | --- | --- |
  2: CTCSS ENC
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |
| --- | --- | ----- | ----- | ---- | --- |
Answer
|     | C T P1 | P2 ; |     |     |     |
| --- | ------ | ---- | --- | --- | --- |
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
DA DIMMER
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 11 P1  00: Fixed |     |
| --- | --- | ----- | ----- | --------------------- | --- |
Set
|     | D A P1 | P1 P2 P2 | P3 P3 P4 | P4 ; P2  00: Fixed                                |     |
| --- | ------ | -------- | -------- | ------------------------------------------------- | --- |
|     | 1 2    | 3 4 5    | 6 7 8    | 9 10 11 P3  00 - 20: TFT Display Brightness Level |     |
Read
|     | D A | ;     |       | P4  00 - 20: LED Indicators Brightness Level |     |
| --- | --- | ----- | ----- | -------------------------------------------- | --- |
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 11                                      |     |
Answer
|     | D A P1 | P1 P2 P2 | P3 P3 P4 | P4 ; |     |
| --- | ------ | -------- | -------- | ---- | --- |
DN MIC DWN
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |
| --- | --- | ----- | ----- | ---- | --- |
Set
|     | D N | ;     |       |      |     |
| --- | --- | ----- | ----- | ---- | --- |
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |
Read
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |
| --- | --- | ----- | ----- | ---- | --- |
Answer
DT DATE AND TIME
|     | 1 2 | 3 4 5 | 6 7 ~ | n-1 n P1  0: Date |     |
| --- | --- | ----- | ----- | ----------------- | --- |
Set
|     | D T P1 | P2 P2 P2 | P2 ~ P2 | ;   1: Time (UTC) |     |
| --- | ------ | -------- | ------- | ----------------- | --- |
P2  P1=0  yyyymmdd (Year/Month/Date)
| Read | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |
| ---- | --- | ----- | ----- | ---- | --- |
  P1=1  hhmmss (Hour/Minute/Second, 24 hour time system)
|     | D T P1 | ;     |       |       |     |
| --- | ------ | ----- | ----- | ----- | --- |
|     | 1 2    | 3 4 5 | 6 7 ~ | n-1 n |     |
Answer
|     | D T P1 | P2 P2 P2 | P2 ~ P2 | ;   |     |
| --- | ------ | -------- | ------- | --- | --- |
6

CAT (Computer Aided Transceiver) Operation
ED ENCORDER DOWN
1 2 3 4 5 6 7 8 9 10 P1  0: MAIN ENCODER  5: MAIN CONT ENCODER
Set
|     | E D P1 | P2 P2 | ;   |   1: MPVD  |     | 6: SUB NOTCH ENCODER |
| --- | ------ | ----- | --- | ---------- | --- | -------------------- |
1 2 3 4 5 6 7 8 9 10   2: MIC/SPEED ENCODER  7: SUB CONT ENCODER
Read
|     |     |     |     |   3: PROC/PITCH ENCODER  |     | 8: MULTI |
| --- | --- | --- | --- | ------------------------ | --- | -------- |
  4: MAIN NOTCH ENCODER
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10 P2  01 - 99: Frequency Steps |     |     |
| --- | --- | ----- | ------- | ------------------------------- | --- | --- |
Answer
EM ENCODE MEMORY
|     | 1 2 | 3 4 5 | 6 7 54 | 55 P1  0: RTTY |     |     |
| --- | --- | ----- | ------ | -------------- | --- | --- |
Set
|     | E M P1 | P2 P3 P3 | P3 ~ P3 | ;   1: DATA  |         |     |
| --- | ------ | -------- | ------- | ------------ | ------- | --- |
|     | 1 2    | 3 4 5    | 6 7 54  | 55 P2  0: -  | 3: 3 ch |     |
Read
|     | E M P1 | P2 ; |     |   1: 1 ch  | 4: 4 ch |     |
| --- | ------ | ---- | --- | ---------- | ------- | --- |
|     |        |      |     |   2: 2 ch  | 5: 5 ch |     |
1 2 3 4 5 6 7 54 55 P3  Message Characters (up to 50 characters) (ASCII)
Answer
|     | E M P1 | P2 P3 P3 | P3 ~ P3 | ;   |     |     |
| --- | ------ | -------- | ------- | --- | --- | --- |
EN ENCODE
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10 P1  0: RTTY |     |     |
| --- | --- | ----- | ------- | -------------- | --- | --- |
Set
|     | E N P1 | P2 ;  |         |   1: DATA    |         |     |
| --- | ------ | ----- | ------- | ------------ | ------- | --- |
|     | 1 2    | 3 4 5 | 6 7 8 9 | 10 P2  0: -  | 3: 3 ch |     |
Read
|     |     |       |         |   1: 1 ch  | 4: 4 ch |     |
| --- | --- | ----- | ------- | ---------- | ------- | --- |
|     |     |       |         |   2: 2 ch  | 5: 5 ch |     |
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10         |         |     |
Answer
EU ENCORDER UP
1 2 3 4 5 6 7 8 9 10 P1  0: MAIN ENCODER  5: MAIN CONT ENCODER
Set
|      | E U P1 | P2 P2 | ;       |   1: MPVD                |     | 6: SUB NOTCH ENCODER |
| ---- | ------ | ----- | ------- | ------------------------ | --- | -------------------- |
|      |        |       |         |   2: MIC/SPEED ENCODER   |     | 7: SUB CONT ENCODER  |
| Read | 1 2    | 3 4 5 | 6 7 8 9 | 10                       |     |                      |
|      |        |       |         |   3: PROC/PITCH ENCODER  |     | 8: MULTI             |
  4: MAIN NOTCH ENCODER
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10 P2  01 - 99: Frequency Steps |     |     |
| --- | --- | ----- | ------- | ------------------------------- | --- | --- |
Answer
EX MENU
|     | 1 2 | 3 4 5 | 6 7 8 9 | nn ** | P1  : 01 - 05 |     |
| --- | --- | ----- | ------- | ----- | ------------- | --- |
Set
|      | E X P1 | P1 P2 P2 | P3 P3 P4 | ~ P4 ;   | P2  : 01 - 07               |     |
| ---- | ------ | -------- | -------- | -------- | --------------------------- | --- |
|      |        |          |          |          | P3  : 01 - 23               |     |
|      | 1 2    | 3 4 5    | 6 7 8 9  | 10 nn ** |                             |     |
| Read |        |          |          |          | P2  : Parameter (See Table) |     |
|      | E X P1 | P1 P2 P2 | P3 P3 ;  |          |                             |     |
|      | 1 2    | 3 4 5    | 6 7 8 9  | nn **    |                             |     |
Answer
|     | E X P1 | P1 P2 P2 | P3 P3 P4 | ~ P4 ; |     |     |
| --- | ------ | -------- | -------- | ------ | --- | --- |
7

CAT (Computer Aided Transceiver) Operation
| P1  | P2  | P3 Function |     | P2  | Digits |
| --- | --- | ----------- | --- | --- | ------ |
01 AGC FAST DELAY 20 ~ 4000 msec (P2= 0020 ~ 4000, 20 msec/step) 4
02 AGC MID DELAY 20 ~ 4000 msec (P2= 0020 ~ 4000, 20 msec/step) 4
03 AGC SLOW DELAY 20 ~ 4000 msec (P2= 0020 ~ 4000, 20 msec/step) 4
04 LCUT FREQ 00: OFF     01: 100 Hz ~ 19: 1000 Hz (50 Hz steps) 2
|     |     | 05 LCUT SLOP | 0: 6 dB/oct     1: 18 dB/oct |     | 1   |
| --- | --- | ------------ | ---------------------------- | --- | --- |
06 HCUT FREQ 00: OFF     01: 700 Hz ~ 67: 4000 Hz (50 Hz steps) 1
|     | 01         | 07 HCUT SLOPE     | 0: 6 dB/oct     1: 18 dB/oct |     | 1   |
| --- | ---------- | ----------------- | ---------------------------- | --- | --- |
|     | (MODE SSB) | 08 SSB OUT SELECT | 0: MAIN     1: SUB           |     | 1   |
|     |            | 09 SSB OUT LEVEL  | 0 ~ 100 (P2 = 000 ~ 100)     |     | 3   |
10 TX BPF SEL 0: 50 ~ 3050     1: 100 ~ 2900     2: 200 ~ 2800     3: 300 ~ 2700     4: 400 ~ 2600 1
|     |     | 11 SSB MOD SOURCE | 0: MIC     1: REAR            |     | 1   |
| --- | --- | ----------------- | ----------------------------- | --- | --- |
|     |     | 12 REAR SELECT    | 0: DATA     1: USB            |     | 1   |
|     |     | 13 RPORT GAIN     | 0 ~ 100 (P2 = 000 ~ 100)      |     | 3   |
|     |     | 14 RPTT SELECT    | 0: DAKY     1: RTS     2: DTR |     | 1   |
01 AGC FAST DELAY 20 ~ 4000 msec (P2= 0020 ~ 4000, 20 msec/step) 4
02 AGC MID DELAY 20 ~ 4000 msec (P2= 0020 ~ 4000, 20 msec/step) 4
03 AGC SLOW DELAY 20 ~ 4000 msec (P2= 0020 ~ 4000, 20 msec/step) 4
04 LCUT FREQ 00: OFF     01: 100 Hz ~ 19: 1000 Hz (50 Hz steps) 2
|     |     | 05 LCUT SLOP | 0: 6 dB/oct     1: 18 dB/oct |     | 1   |
| --- | --- | ------------ | ---------------------------- | --- | --- |
06 HCUT FREQ 00: OFF     01: 700 Hz ~ 67: 4000 Hz (50 Hz steps) 2
|     |     | 07 HCUT SLOPE    | 0: 6 dB/oct     1: 18 dB/oct |     | 1   |
| --- | --- | ---------------- | ---------------------------- | --- | --- |
|     | 02  | 08 AM OUT SELECT | 0: MAIN     1: SUB           |     | 1   |
(MODE AM)
|     |     | 09 AM OUT LEVEL | 0 ~ 100 (P2 = 000 ~ 100) |     | 3   |
| --- | --- | --------------- | ------------------------ | --- | --- |
10 TX BPF SEL 0: 50 ~ 3050     1: 100 ~ 2900     2: 200 ~ 2800     3: 300 ~ 2700     4: 400 ~ 2600 1
|     |     | 11 AM MOD SOURCE | 0: MIC     1: REAR              |     | 1   |
| --- | --- | ---------------- | ------------------------------- | --- | --- |
|     |     | 12 MIC GAIN      | 1000: MCVR     0000 ~ 0100: FIX |     | 1   |
|     |     | 13 REAR SELECT   | 0: DATA     1: USB              |     | 1   |
|     |     | 14 RPORT GAIN    | 0 ~ 100 (P2 = 000 ~ 100)        |     | 3   |
|     |     | 15 RPTT SELECT   | 0: DAKY     1: RTS     2: DTR   |     | 1   |
01 AGC FAST DELAY 20 ~ 4000 msec (P2= 0020 ~ 4000, 20 msec/step) 4
02 AGC MID DELAY 20 ~ 4000 msec (P2= 0020 ~ 4000, 20 msec/step) 4
03 AGC SLOW DELAY 20 ~ 4000 msec (P2= 0020 ~ 4000, 20 msec/step) 4
04 LCUT FREQ 00: OFF     01: 100 Hz ~ 19: 1000 Hz (50 Hz steps) 2
|     |     | 05 LCUT SLOP | 0: 6 dB/oct     1: 18 dB/oct |     | 1   |
| --- | --- | ------------ | ---------------------------- | --- | --- |
06 HCUT FREQ 00: OFF     01: 700 Hz ~ 67: 4000 Hz (50 Hz steps) 2
|                 |           | 07 HCUT SLOPE    | 0: 6 dB/oct     1: 18 dB/oct    |     | 1   |
| --------------- | --------- | ---------------- | ------------------------------- | --- | --- |
|                 | 03        | 08 FM OUT SELECT | 0: MAIN     1: SUB              |     | 1   |
|                 | (MODE FM) | 09 FM OUT LEVEL  | 0 ~ 100 (P2 = 000 ~ 100)        |     | 3   |
|                 |           | 10 FM MOD SOURCE | 0: MIC     1: REAR              |     | 1   |
| 01              |           | 11 MIC GAIN      | 1000: MCVR     0000 ~ 0100: FIX |     | 1   |
| (RADIO SETTING) |           | 12 REAR SELECT   | 0: DATA     1: USB              |     | 1   |
|                 |           | 13 RPORT GAIN    | 0 ~ 100 (P2 = 000 ~ 100)        |     | 3   |
|                 |           | 14 RPTT SELECT   | 0: DAKY     1: RTS     2: DTR   |     | 1   |
15 RPT SHIFT(28MHz) 0 ~ 1000 kHz (P2 = 0000 ~ 1000, 10 kHz/step) 4
16 RPT SHIFT(50MHz) 0 ~ 4000 kHz (P2 = 0000 ~ 4000, 10 kHz/step) 4
01 AGC FAST DELAY 20 ~ 4000 msec (P2= 0020 ~ 4000, 20 msec/step) 4
02 AGC MID DELAY 20 ~ 4000 msec (P2= 0020 ~ 4000, 20 msec/step) 4
03 AGC SLOW DELAY 20 ~ 4000 msec (P2= 0020 ~ 4000, 20 msec/step) 4
|     |     | 04 DATA MODE | 0: PSK     1: OTHERS |     | 1   |
| --- | --- | ------------ | -------------------- | --- | --- |
05 OTHER SHIFT (SSB) 0 ~ 3000 Hz (P2 = 0000 ~ 3000, 10 Hz steps) 4
06 LCUT FREQ 00: OFF     01: 100 Hz ~ 19: 1000 Hz (50 Hz steps) 2
|     |     | 07 LCUT SLOP | 0: 6 dB/oct     1: 18 dB/oct |     | 1   |
| --- | --- | ------------ | ---------------------------- | --- | --- |
04 08 HCUT FREQ 00: OFF     01: 700 Hz ~ 67: 4000 Hz (50 Hz steps) 2
|     | (MODE PSK/DATA) | 09 HCUT SLOPE    | 0: 6 dB/oct     1: 18 dB/oct |     | 1   |
| --- | --------------- | ---------------- | ---------------------------- | --- | --- |
|     |                 | 10 FM OUT SELECT | 0: MAIN     1: SUB           |     | 1   |
|     |                 | 11 FM OUT LEVEL  | 0 ~ 100 (P2 = 000 ~ 100)     |     | 3   |
12 TX BPF SEL 0: 50 ~ 3050     1: 100 ~ 2900     2: 200 ~ 2800     3: 300 ~ 2700     4: 400 ~ 2600 1
|     |     | 13 DATA MOD SOURCE | 0: MIC     1: REAR            |     | 1   |
| --- | --- | ------------------ | ----------------------------- | --- | --- |
|     |     | 14 REAR SELECT     | 0: DATA     1: USB            |     | 1   |
|     |     | 15 RPORT GAIN      | 0 ~ 100 (P2 = 000 ~ 100)      |     | 3   |
|     |     | 16 RPTT SELECT     | 0: DAKY     1: RTS     2: DTR |     | 1   |
01 AGC FAST DELAY 20 ~ 4000 msec (P2= 0020 ~ 4000, 20 msec/step) 4
02 AGC MID DELAY 20 ~ 4000 msec (P2= 0020 ~ 4000, 20 msec/step) 4
03 AGC SLOW DELAY 20 ~ 4000 msec (P2= 0020 ~ 4000, 20 msec/step) 4
|     |     | 04 POLARITY-RX | 0: NOR     1: REV |     | 1   |
| --- | --- | -------------- | ----------------- | --- | --- |
|     |     | 05 POLARITY-TX | 0: NOR     1: REV |     | 1   |
06 LCUT FREQ 00: OFF     01: 100 Hz ~ 19: 1000 Hz (50 Hz steps) 2
|     | 05  | 07 LCUT SLOP | 0: 6 dB/oct     1: 18 dB/oct |     | 1   |
| --- | --- | ------------ | ---------------------------- | --- | --- |
(MODE RTTY) 08 HCUT FREQ 00: OFF     01: 700 Hz ~ 67: 4000 Hz (50 Hz steps) 2
|     |     | 09 HCUT SLOPE      | 0: 6 dB/oct     1: 18 dB/oct   |     | 1   |
| --- | --- | ------------------ | ------------------------------ | --- | --- |
|     |     | 10 DATA OUT SELECT | 0: MAIN     1: SUB             |     | 1   |
|     |     | 11 RTTY OUT LEVEL  | 0 ~ 100 (P2 = 000 ~ 100)       |     | 3   |
|     |     | 12 SHIFT PORT      | 0: SHIFT     1: DTR     2: RTS |     | 1   |
|     |     | 13 MARK FREQUENCY  | 1: 1275 Hz     2: 2125 Hz      |     | 1   |
14 SHIFT FREQUENCY 1: 170 Hz     1: 200 Hz     2: 425 Hz     3: 850 Hz 1
|     |     | 01 PSK MODE         | 0: BPSK     1: QPSK          |     | 1   |
| --- | --- | ------------------- | ---------------------------- | --- | --- |
|     |     | 02 DECODE AFC RANGE | 0: 8     1: 1.5     2: 30 Hz |     | 1   |
|     | 06  | 03 QPSK POLARITY RX | 0: NOR     1: REV            |     | 1   |
(ENCDEC PSK)
|     |     | 04 QPSK POLARITY TX | 0: NOR     1: REV        |     | 1   |
| --- | --- | ------------------- | ------------------------ | --- | --- |
|     |     | 05 QPSK TX LEVEL    | 0 ~ 100 (P2 = 000 ~ 100) |     | 3   |
8

CAT (Computer Aided Transceiver) Operation
| P1  | P2  | P3 Function |                          |     | P2  |     | Digits |
| --- | --- | ----------- | ------------------------ | --- | --- | --- | ------ |
|     |     | 01 RX USOS  | 0: DISABLE     1: ENABLE |     |     |     | 1      |
|     |     | 02 TX USOS  | 0: DISABLE     1: ENABLE |     |     |     | 1      |
01 07 03 RX NEW LINE CODE 0: CR or LF or CR+LF     1: CR,LF,CR+LF 1
| (RADIO SETTING) | (ENCDEC RTTY) |                  |                                 |     |     |     |     |
| --------------- | ------------- | ---------------- | ------------------------------- | --- | --- | --- | --- |
|                 |               | 04 TX AUTO CR+LF | 0: DISABLE     1: ENABLE        |     |     |     | 1   |
|                 |               | 05 TX DIDDLE     | 0: OFF     1: BLANK     2: LTRS |     |     |     | 1   |
|                 |               | 06 BAUDOT CODE   | 0: CCIT     1: US               |     |     |     | 1   |
01 AGC FAST DELAY 20 ~ 4000 msec (P2= 0020 ~ 4000, 20 msec/step) 4
02 AGC MID DELAY 20 ~ 4000 msec (P2= 0020 ~ 4000, 20 msec/step) 4
03 AGC SLOW DELAY 20 ~ 4000 msec (P2= 0020 ~ 4000, 20 msec/step) 4
04 LCUT FREQ 00: OFF     01: 100 Hz ~ 19: 1000 Hz (50 Hz steps) 2
|     |     | 05 LCUT SLOP | 0: 6 dB/oct     1: 18 dB/oct |     |     |     | 1   |
| --- | --- | ------------ | ---------------------------- | --- | --- | --- | --- |
06 HCUT FREQ 00: OFF     01: 700 Hz ~ 67: 4000 Hz (50 Hz steps) 2
|     |     | 07 HCUT SLOPE    | 0: 6 dB/oct     1: 18 dB/oct |     |     |     | 1   |
| --- | --- | ---------------- | ---------------------------- | --- | --- | --- | --- |
|     |     | 08 CW OUT SELECT | 0: MAIN     1: SUB           |     |     |     | 1   |
01
|     | (MODE CW) | 09 CW OUT LEVEL  | 0 ~ 100 (P2 = 000 ~ 100)       |     |     |     | 3   |
| --- | --------- | ---------------- | ------------------------------ | --- | --- | --- | --- |
|     |           | 10 CW AUTO MODE  | 0: OFF     1: 50 MHz     2: ON |     |     |     | 1   |
|     |           | 11 CW BK-IN TYPE | 0: SEMI     1: FULL            |     |     |     | 1   |
12 CW BK-IN DELAY 30 ~ 3000 msec (P2 = 0030 ~ 3000, 10 msec/step) 4
13 CW WAVE SHAPE 0: 1 msec     1: 2 msec     2: 4 msec     3: 6 msec 1
|     |     | 14 CW FREQ DISPLAY | 0: DIRECT FREQ     1: PITCH OFFSET       |     |     |     | 1   |
| --- | --- | ------------------ | ---------------------------------------- | --- | --- | --- | --- |
|     |     | 15 PC KEYING       | 0: OFF     1: DAKY     2: RTS     3: DTR |     |     |     | 1   |
02 16 QSK DELAY TIME 0: 15 msec     1: 20 msec     2: 25 mesc     3: 30 msec 1
(CW SETTING)
01 F KEYER TYPE 0: OFF     1: BUG     2: ELEKEY-A     3: ELEKEY-B     4: ELEKEY-Y     5: ACS 1
|     |     | 02 F KEYER DOT/DASH | 0: NOR     1: REV |     |     |     | 1   |
| --- | --- | ------------------- | ----------------- | --- | --- | --- | --- |
03 R KEYER TYPE 0: OFF     1: BUG     2: ELEKEY-A     3: ELEKEY-B     4: ELEKEY-Y     5: ACS 1
|     |     | 04 R KEYER DOT/DASH | 0: NOR     1: REV        |     |     |     | 1   |
| --- | --- | ------------------- | ------------------------ | --- | --- | --- | --- |
|     |     | 05 CW WEIGHT        | 2.5 ~ 4.5 (P2 = 25 ~ 45) |     |     |     | 2   |
06 NUMBER STYLE 0: 1290     1: AUNO     2: AUNT     3: A2NO     4: A2NT     5: 12NO     6: 12NT 1
02
|     |     | 07 CONTEST NUMBER | 001 ~ 999 |     |     |     | 3   |
| --- | --- | ----------------- | --------- | --- | --- | --- | --- |
(KEYER)
|     |     | 08 CW MEMORY 1     | 0: TEXT     1: MESSAGE    |     |     |     | 1   |
| --- | --- | ------------------ | ------------------------- | --- | --- | --- | --- |
|     |     | 09 CW MEMORY 2     | 0: TEXT     1: MESSAGE    |     |     |     | 1   |
|     |     | 10 CW MEMORY 3     | 0: TEXT     1: MESSAGE    |     |     |     | 1   |
|     |     | 11 CW MEMORY 4     | 0: TEXT     1: MESSAGE    |     |     |     | 1   |
|     |     | 12 CW MEMORY 5     | 0: TEXT     1: MESSAGE    |     |     |     | 1   |
|     |     | 13 REPEAT INTERVAL | 1 ~ 60 sec (P2 = 01 ~ 60) |     |     |     | 2   |
03
|     |     | 01 CW DECODE BW | 0: 25     1: 50     2: 100     3: 250 (Hz) |     |     |     | 1   |
| --- | --- | --------------- | ------------------------------------------ | --- | --- | --- | --- |
(DECODE CW)
|     |     | 01 DECODE RX SELECT | 0: MAIN     1: SUB |     |     |     | 1   |
| --- | --- | ------------------- | ------------------ | --- | --- | --- | --- |
02 HEADPHONE MIX 0: SEPARATE     1: COMBINE-1     2: COMBINE-2 1
|     |     | 03 ANT3 SELECT       | 0: TRX     1: RX ANT               |     |     |     |     |
| --- | --- | -------------------- | ---------------------------------- | --- | --- | --- | --- |
|     |     | 04 NB WIDTH          | 0: 1 ms     1: 3 ms     2: 10 ms   |     |     |     | 1   |
|     |     | 05 NB REJECTION      | 0: 10 dB     1: 30 dB     2: 50 dB |     |     |     | 1   |
|     |     | 06 BEEP LEVEL        | 0 ~ 100 (P2 = 000 ~ 100)           |     |     |     | 3   |
|     |     | 07 RF/SQL VR         | 0: RF     1: SQL                   |     |     |     | 1   |
|     |     | 08 TUNER/232C SELECT | 0: TUNER     1: RS232C             |     |     |     | 1   |
09 232C RATE 0: 4800 bps  1: 9600 bps  2: 19200 bps  3: 38400 bps 1
10 232C TIME OUT TIMER 0: 10 msec  1: 100 msec  2: 1000 msec  3: 3000 msec 1
11 CAT RATE 0: 4800 bps  1: 9600 bps  2: 19200 bps  3: 38400 bps 1
12 CAT TIME OUT TIMER 0: 10 msec  1: 100 msec  2: 1000 msec  3: 3000 msec 1
|     | 01        | 13 CAT RTS   | 0: DISABLE     1: ENABLE |     |     |     | 1   |
| --- | --------- | ------------ | ------------------------ | --- | --- | --- | --- |
|     | (GENERAL) | 14 QMB CH    | 0: 5ch     1: 10ch       |     |     |     | 1   |
|     |           | 15 MEM GROUP | 0: DISABLE     1: ENABLE |     |     |     | 1   |
03
|     |     | 16 QUICK SPLIT INPUT | 0: DISABLE     1: ENABLE |     |     |     | 1   |
| --- | --- | -------------------- | ------------------------ | --- | --- | --- | --- |
(OPERATION SETTING)
17 QUICK SPLIT FREQ –20 kHz ~ +00 (or –00) ~ +20 kHz (P2= –20 ~ +00 or –00 ~ +20) 3
|     |     | 18 TX TIME OUT TIMER | 0 (OFF) ~ 30 min (P2= 00 ~ 30) |     |     |     | 2   |
| --- | --- | -------------------- | ------------------------------ | --- | --- | --- | --- |
|     |     | 19 MIC SCAN          | 0: DISABLE     1: ENABLE       |     |     |     | 1   |
|     |     | 20 MIC SCAN RESUME   | 0: PAUSE     1: TIME           |     |     |     | 1   |
21 REF FREQ ADJ –25 ~ +00 (or –00) ~ +25  (P2= –25 ~ +00 or –00 ~ +25) 3
|     |     |     | 00: RF POWER  | 01: MONI LEVEL  | 02: DNR LEVEL  | 03: NB LEVEL |     |
| --- | --- | --- | ------------- | --------------- | -------------- | ------------ | --- |
22 CS DIAL 04: VOX GAIN  05: VOX DELAY  06: ANTI VOX  07: STEP DIAL 2
|     |     |     | 08: MEM CH    | 09: GROUP        | 10: R.FIL        |            |     |
| --- | --- | --- | ------------- | ---------------- | ---------------- | ---------- | --- |
|     |     |     | 00: JAPANESE  | 01: ENGLISH(US)  | 02: ENGLISH(UK)  | 03: FRENCH |     |
23 KEYBOARD LANGUAGE 04: FRENCH(CA)  05: GERMAN  06: PORTUGUESE 2
|     |     |              | 07: PORTUGUESE(BR)                  | 08: SPANISH  | 09: SPANISH(LATAM)  | 10: ITALIAN |     |
| --- | --- | ------------ | ----------------------------------- | ------------ | ------------------- | ----------- | --- |
|     |     | 01 APF WIDTH | 0: NARROW     1: MEDIUM     2: WIDE |              |                     |             | 1   |
02 CONTOUR LEVEL –40 ~ 0 ~ +20 (P2 = –40 ~ –00 or +00 ~ +20) 3
02
|     |     | 03 CONTOUR WIDTH | 01 ~ 11 |     |     |     | 2   |
| --- | --- | ---------------- | ------- | --- | --- | --- | --- |
(RX-DSP)
|     |     | 04 DNR LEVEL      | 01 ~ 15               |     |     |     | 2   |
| --- | --- | ----------------- | --------------------- | --- | --- | --- | --- |
|     |     | 05 IF NOTCH WIDTH | 0: NARROW     1: WIDE |     |     |     | 1   |
9

CAT (Computer Aided Transceiver) Operation
| P1  | P2  | P3 Function         |                                | P2  | Digits |
| --- | --- | ------------------- | ------------------------------ | --- | ------ |
|     |     | 01 PROC TYPE        | 0: COMP     1: AMC             |     | 1      |
|     |     | 02 AMC RELEASE TIME | 0: FAST     1: MID     2: SLOW |     | 1      |
03 PRMTRC EQ1 FREQ 00 : OFF    01: 100    02: 200    03: 300    04: 400    05: 500    06: 600    07: 700 Hz 2
04 PRMTRC EQ1 LEVEL –10 ~ 0 ~ +10 (P2 = –10 ~ –00 or +00 ~ +10) 3
|     |     | 05 PRMTRC EQ1 BWTH | 01 ~ 10 |     | 2   |
| --- | --- | ------------------ | ------- | --- | --- |
00: OFF    01: 700    02: 800    03: 900    04: 1000    05: 1100    06: 1200
|     |     | 06 PRMTRC EQ2 FREQ |     |     | 2   |
| --- | --- | ------------------ | --- | --- | --- |
07: 1300   08: 1400  09: 1500 Hz
07 PRMTRC EQ2 LEVEL –10 ~ 0 ~ +10 (P2 = –10 ~ –00 or +00 ~ +10) 3
|     |     | 08 PRMTRC EQ2 BWTH | 01 ~ 10 |     | 2   |
| --- | --- | ------------------ | ------- | --- | --- |
00 : OFF    01: 1500    02: 1600    03: 1700    04: 1800    05: 1900
|     |     | 09 PRMTRC EQ3 FREQ | 06: 2000   ~   18: 3200 Hz |     | 2   |
| --- | --- | ------------------ | -------------------------- | --- | --- |
03 10 PRMTRC EQ3 LEVEL –10 ~ 0 ~ +10 (P2 = –10 ~ –00 or +00 ~ +10) 3
|     | (TX AUDIO) | 11 PRMTRC EQ3 BWTH | 01 ~ 10 |     | 2   |
| --- | ---------- | ------------------ | ------- | --- | --- |
12 P PRMTRC EQ1 FREQ 00 : OFF    01: 100    02: 200    03: 300    04: 400    05: 500    06: 600    07: 700 Hz 2
13 P PRMTRC EQ1 LEVEL –10 ~ 0 ~ +10 (P2 = –10 ~ –00 or +00 ~ +10) 3
|     |     | 14 P PRMTRC EQ1 BWTH | 01 ~ 10 |     | 2   |
| --- | --- | -------------------- | ------- | --- | --- |
00: OFF    01: 700    02: 800    03: 900    04: 1000    05: 1100
15 P PRMTRC EQ2 FREQ 06: 1200    07: 1300     08: 1400     09: 1500 Hz 2
16 P PRMTRC EQ2 LEVEL –10 ~ 0 ~ +10 (P2 = –10 ~ –00 or +00 ~ +10) 3
03
| (OPERATION SETTING) |     | 17 P PRMTRC EQ2 BWTH | 01 ~ 10 |     | 2   |
| ------------------- | --- | -------------------- | ------- | --- | --- |
18 P PRMTRC EQ3 FREQ 00 : OFF    01: 1500    02: 1600    03: 1700    04: 1800    05: 1900     2
06: 2000   ~   18: 3200 Hz
19 P PRMTRC EQ3 LEVEL –10 ~ 0 ~ +10 (P2 = –10 ~ –00 or +00 ~ +10) 3
|     |     | 20 P PRMTRC EQ3 BWTH | 01 ~ 10                  |     | 2   |
| --- | --- | -------------------- | ------------------------ | --- | --- |
|     |     | 01 HF MAX POWER      | 5 ~ 100 (P2 = 005 ~ 100) |     | 3   |
|     |     | 02 50M MAX POWER     | 5 ~ 100 (P2 = 005 ~ 100) |     | 3   |
|     |     | 03 70M MAX POWER     | 5 ~ 50 (P2 = 005 ~ 050)  |     | 3   |
04
|     | (TX GNRL) | 04 AM MAX POWER       | 5 ~ 25 (P2 = 005 ~ 025)      |     | 3   |
| --- | --------- | --------------------- | ---------------------------- | --- | --- |
|     |           | 05 VOX SELECT         | 0: MIC     1: DATA           |     | 1   |
|     |           | 06 DATA VOX GAIN      | 0 ~ 100 (P2 = 000 ~ 100)     |     | 3   |
|     |           | 07 EMERGENCY FREQ TX  | 0: DISABLE     1: ENABLE     |     | 1   |
|     |           | 01 SSB/CW DIAL STEP   | 0: 5    1: 10 (Hz)           |     | 1   |
|     |           | 02 RTTY/PSK DIAL STEP | 0: 5    1: 10 (Hz)           |     | 1   |
|     |           | 03 CH STEP            | 0: 1    1: 2.5    2: 5 (kHz) |     | 1   |
05
04 AM CH STEP 0: 2.5    1: 5    2: 9    3: 10    4: 12.5    5: 25 (kHz) 1
(TUNING)
05 FM CH STEP 0: 5    1: 6.25    2: 10    3: 12.5    4: 20    5: 25 (kHz) 1
|     |     | 06 MAIN STEPS PER REV. | 0: 250    1: 500    2: 1000 |     | 1   |
| --- | --- | ---------------------- | --------------------------- | --- | --- |
|     |     | 07 MPVD STEPS PER REV. | 0: 250    1: 500            |     | 1   |
|     |     | 01 MY CALL.            | Up to 12 characters         |     | 12  |
02 MY CALL TIME 0: OFF    1: 0.5    2: 1    3: 2    4: 3    5: 5 (sec) 1
|     |     | 03 SCREEN SAVER | 0: OFF    1: 15    2: 30    3: 60 (min) |     | 1   |
| --- | --- | --------------- | --------------------------------------- | --- | --- |
|     |     | 04 TFT CONTRAST | 00 ~ 20                                 |     | 2   |
01
|     |     | 05 DIMMER TFT | 00 ~ 20 |     | 2   |
| --- | --- | ------------- | ------- | --- | --- |
(DISPLAY)
|     |     | 06 DIMMER LED     | 00 ~ 20 |     | 2   |
| --- | --- | ----------------- | ------- | --- | --- |
|     |     | 07 MOUSE POINTER  | 00 ~ 20 |     | 2   |
| 04  |     | SPEED             |         |     |     |
(DISPLAY SETTING)
|     |     | 08 FREQ STYLE | 0: LIGHT        1: BOLD             |     | 1   |
| --- | --- | ------------- | ----------------------------------- | --- | --- |
|     |     | 01 RBW        | 0: HIGH        1: MID        2: LOW |     | 1   |
|     |     | 02 SCOPE CTR  | 0: FILTER        1: CAR POINT       |     | 1   |
02
|     | (SCOPE)       | 03 2D DISP SENSITIVITY   | 0: NORMAL        1: HI       |     | 1   |
| --- | ------------- | ------------------------ | ---------------------------- | --- | --- |
|     |               | 04 3DSS DISP SENSITIVITY | 0: NORMAL        1: HI       |     | 1   |
|     | 03            | 01 EXT DISPLAY           | 0: DISABLE        1: ENABLE  |     | 1   |
|     | (EXT-MONITOR) | 02 PIXEL                 | 0: 800x480        1: 800x600 |     | 1   |
|     |               | 01 DAY                   | -                            |     | -   |
|     |               | 02 MONTH                 | -                            |     | -   |
01
|                     | (DATE&TIME) | 03 YEAR            | -   |     | -   |
| ------------------- | ----------- | ------------------ | --- | --- | --- |
|                     |             | 04 HOUR            | -   |     | -   |
|                     |             | 05 MINUTE          | -   |     | -   |
|                     |             | 01 MEM LIST LOAD   | -   |     | -   |
|                     |             | 02 MEM LIST SAVE   | -   |     | -   |
|                     |             | 03 MENU LOAD       | -   |     | -   |
|                     | 02          | 04 MENU SAVE       | -   |     | -   |
| 05                  | (SD CARD)   |                    |     |     |     |
| (EXTENTION SETTING) |             | 05 INFORMATION     | -   |     | -   |
|                     |             | 06 FIRMWARE UPDATE | -   |     | -   |
|                     |             | 07 FORMAT          | -   |     | -   |
03
|     |     | 01 - | -   |     | -   |
| --- | --- | ---- | --- | --- | --- |
(SOFT VERSION)
|     | 04  | 01 - | -   |     | -   |
| --- | --- | ---- | --- | --- | --- |
(CALIBRATION)
|     |     | 01 MEMORY CLEAR | -   |     | -   |
| --- | --- | --------------- | --- | --- | --- |
|     | 05  | 02 MENU CLEAR   | -   |     | -   |
(RESET)
|     |     | 03 ALL RESET | -   |     | -   |
| --- | --- | ------------ | --- | --- | --- |
10

CAT (Computer Aided Transceiver) Operation
FA FREQUENCY MAIN BAND
|     | 1 2 | 3 4 5    | 6 7 8    | 9 10 P1  000030000 - 075000000 (Hz) |     |
| --- | --- | -------- | -------- | ----------------------------------- | --- |
|     | F A | P1 P1 P1 | P1 P1 P1 | P1 P1                               |     |
Set
|     | 11 12 | 13 14 15 | 16 17 18 | 19 20 |     |
| --- | ----- | -------- | -------- | ----- | --- |
|     | P1 ;  |          |          |       |     |
|     | 1 2   | 3 4 5    | 6 7 8    | 9 10  |     |
Read
|     | F A | ;        |          |       |     |
| --- | --- | -------- | -------- | ----- | --- |
|     | 1 2 | 3 4 5    | 6 7 8    | 9 10  |     |
|     | F A | P1 P1 P1 | P1 P1 P1 | P1 P1 |     |
Answer
|     | 11 12 | 13 14 15 | 16 17 18 | 19 20 |     |
| --- | ----- | -------- | -------- | ----- | --- |
|     | P1 ;  |          |          |       |     |
FB FREQUENCY SUB BAND
|     | 1 2 | 3 4 5    | 6 7 8    | 9 10 P1  000030000 - 075000000 (Hz) |     |
| --- | --- | -------- | -------- | ----------------------------------- | --- |
|     | F B | P1 P1 P1 | P1 P1 P1 | P1 P1                               |     |
Set
|     | 11 12 | 13 14 15 | 16 17 18 | 19 20 |     |
| --- | ----- | -------- | -------- | ----- | --- |
|     | P1 ;  |          |          |       |     |
|     | 1 2   | 3 4 5    | 6 7 8    | 9 10  |     |
Read
|     | F B | ;        |          |       |     |
| --- | --- | -------- | -------- | ----- | --- |
|     | 1 2 | 3 4 5    | 6 7 8    | 9 10  |     |
|     | F B | P1 P1 P1 | P1 P1 P1 | P1 P1 |     |
Answer
|     | 11 12 | 13 14 15 | 16 17 18 | 19 20 |     |
| --- | ----- | -------- | -------- | ----- | --- |
|     | P1 ;  |          |          |       |     |
FN FINE TUNING
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10                      |     |
| --- | --- | ----- | ----- | ------------------------- | --- |
| Set |     |       |       | P1  0:  Fine Tuning “OFF” |     |
|     |     | P1 ;  |       |   1:  Fine Tuning “ON”    |     |
|     | F N |       |       |                           |     |
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10                      |     |
Read
|     | F N | ;     |       |      |     |
| --- | --- | ----- | ----- | ---- | --- |
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |
Answer
|     | F N | P1 ; |     |     |     |
| --- | --- | ---- | --- | --- | --- |
FS FAST STEP
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 P1  0:  MAIN Band FAST Key “OFF” |     |
| --- | --- | ----- | ----- | ------------------------------------- | --- |
| Set |     |       |       |   1:  MAIN Band FAST Key “ON”         |     |
|     | F S | P1 ;  |       |                                       |     |
  2:  SUB Band FAST Key “OFF”
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10   3:  SUB Band FAST Key “ON” |     |
| --- | --- | ----- | ----- | --------------------------------- | --- |
Read
F S ;   4:  MAIN Band FAST Key “OFF” / SUB Band FAST Key “OFF”
  5:  MAIN Band FAST Key “ON” / SUB Band FAST Key “OFF”
1 2 3 4 5 6 7 8 9 10   6:  MAIN Band FAST Key “OFF” / SUB Band FAST Key “ON”
Answer
F S P1 ;   7:  MAIN Band FAST Key “ON” / SUB Band FAST Key “ON”
FT FUNCTION TX
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 P1  0: MAIN Band: TX/RX |     |
| --- | --- | ----- | ----- | ---------------------------- | --- |
Set
|      | F T | P1 ;  |       |   1: SUB Band: TX/RX                |     |
| ---- | --- | ----- | ----- | ----------------------------------- | --- |
|      | 1 2 | 3 4 5 | 6 7 8 | 9 10   2: MAIN Band Transmitter: TX |     |
| Read |     |       |       |   3: SUB Band Transmitter: TX       |     |
|      | F T | ;     |       |                                     |     |
P2  0: MAIN Band Transmitter: TX
| Answer | 1 2 | 3 4 5 | 6 7 8 | 9 10   1: SUB Band Transmitter: TX |     |
| ------ | --- | ----- | ----- | ---------------------------------- | --- |
|        | F T | P2 ;  |       |                                    |     |
GT AGC FUNCTION
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 P1  0: MAIN Band  | P3  0: AGC “OFF” |
| --- | --- | ----- | ----- | ---------------------- | ---------------- |
Set
|        | G T | P1 P2 ; |       |   1: SUB Band     |   1: AGC “FAST”      |
| ------ | --- | ------- | ----- | ----------------- | -------------------- |
|        |     |         |       | P2  0: AGC “OFF”  |   2: AGC “MID”       |
|        | 1 2 | 3 4 5   | 6 7 8 | 9 10              |                      |
| Read   |     |         |       |   1: AGC “FAST”   |   3: AGC “SLOW”      |
|        | G T | P1 ;    |       |   2: AGC “MID”    |   4: AGC “AUTO-FAST” |
|        |     |         |       |   3: AGC “SLOW”   |   5: AGC “AUTO-MID”  |
|        | 1 2 | 3 4 5   | 6 7 8 | 9 10              |                      |
| Answer |     |         |       |   4: AGC “AUTO”   |   6: AGC “AUTO-SLOW” |
|        | G T | P1 P3 ; |       |                   |                      |
ID IDENTIFICATION
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 P1  0681: FTDX101D |     |
| --- | --- | ----- | ----- | ----------------------- | --- |
Set
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |
| --- | --- | ----- | ----- | ---- | --- |
Read
|     | I D | ;     |       |      |     |
| --- | --- | ----- | ----- | ---- | --- |
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |
Answer
|     | I D | P1 P1 P1 | P1 ; |     |     |
| --- | --- | -------- | ---- | --- | --- |
11

CAT (Computer Aided Transceiver) Operation
IF INFORMATION
1 2 3 4 5 6 7 8 9 10 P1  001-099 (Memory Channel)  P2  VFO-A Frequency (Hz)
Set
|      |     |       |       |       |       | P3	 Clarifier	Direction	+:	Plus	Shift,	--:	Minus	Shift                               |                 |
| ---- | --- | ----- | ----- | ----- | ----- | ------------------------------------------------------------------------------------ | --------------- |
|      |     |       |       |       |       | 	 Clarifier	Offset:	0000	-	9999	(Hz)                                                 |                 |
|      | 1   | 2 3   | 4 5   | 6 7   | 8 9   | 10 P4  0: RX CLAR “OFF”                                                              | 1: RX CLAR “ON” |
| Read |     |       |       |       |       | P5  0: TX CLAR “OFF”                                                                 | 1: TX CLAR “ON” |
|      | I   | F ;   |       |       |       |                                                                                      |                 |
|      |     |       |       |       |       | P6  MODE 1: LSB     2: USB     3: CW-U     4: FM     5: AM     6: RTTY-L     7: CW-L |                 |
|      | 1   | 2 3   | 4 5   | 6 7   | 8 9   | 10                                                                                   |                 |
|      |     |       |       |       |       |     8: DATA-L     9: RTTY-U     A: DATA-FM     B: FM-N     C: DATA-U                 |                 |
|      |     |       |       |       |       |     D: AM-N    E: PKT    F: DATA-FM-N                                                |                 |
|      | I   | F P1  | P1 P1 | P2 P2 | P2 P2 | P2                                                                                   |                 |
|      |     |       |       |       |       | P7  0: VFO 1: Memory     2: Memory Tune     3: Quick Memory Bank (QMB)               |                 |
|      | 11  | 12 13 | 14 15 | 16 17 | 18 19 | 20   4: -     5: PMS                                                                 |                 |
Answer
P2 P2 P2 P2 P3 P3 P3 P3 P3 P4 P8  0: OFF     1: CTCSS ENC/DEC     2: CTCSS ENC
|     |     |       |       |        |       | P9  00: (Fixed)                                        |     |
| --- | --- | ----- | ----- | ------ | ----- | ------------------------------------------------------ | --- |
|     | 21  | 22 23 | 24 25 | 26 27  | 28 29 | 30 P10 0: Simplex     1: Plus Shift     2: Minus Shift |     |
|     | P5  | P6 P7 | P8 P9 | P9 P10 | ;     |                                                        |     |
IS IF-SHIFT
|     | 1   | 2 3 | 4 5 | 6 7 | 8 9 | 10 P1  0: MAIN Band RX |     |
| --- | --- | --- | --- | --- | --- | ---------------------- | --- |
Set
|      | I   | S P1 | P2 P3 | P4 P4 | P4 P4 | ;   1: SUB Band RX            |     |
| ---- | --- | ---- | ----- | ----- | ----- | ----------------------------- | --- |
|      |     |      |       |       |       | P2  0: (Fixed)                |     |
|      | 1   | 2 3  | 4 5   | 6 7   | 8 9   | 10                            |     |
| Read |     |      |       |       |       | P3  + / -                     |     |
|      | I   | S P1 | ;     |       |       |                               |     |
|      |     |      |       |       |       | P4  0 ~ 1200 Hz (20 Hz steps) |     |
|      | 1   | 2 3  | 4 5   | 6 7   | 8 9   | 10                            |     |
Answer
|     | I   | S P1 | P2 P3 | P4 P4 | P4 P4 | ;   |     |
| --- | --- | ---- | ----- | ----- | ----- | --- | --- |
KM KEYER MEMORY
|     | 1   | 2 3 | 4 5   | 6 7   | ~ n-1 | n                                              |     |
| --- | --- | --- | ----- | ----- | ----- | ---------------------------------------------- | --- |
| Set |     |     |       |       |       | P1  1 - 5 : Keyer Memory Channel Number        |     |
|     |     | P1  | P2 P2 | P2 P2 | ~ P2  | ; P2  Message Characters (up to 50 characters) |     |
|     | K   | M   |       |       |       |                                                |     |
|     | 1   | 2 3 | 4 5   | 6 7   | 8 9   | 10                                             |     |
Read
|     | K   | M P1 | ;   |     |       |     |     |
| --- | --- | ---- | --- | --- | ----- | --- | --- |
|     | 1   | 2 3  | 4 5 | 6 7 | ~ n-1 | n   |     |
Answer
|     | K   | M P1 | P2 P2 | P2 P2 | ~ P2 | ;   |     |
| --- | --- | ---- | ----- | ----- | ---- | --- | --- |
KP KEY PITCH
|     | 1   | 2 3 | 4 5  | 6 7 | 8 9 | 10                                        |     |
| --- | --- | --- | ---- | --- | --- | ----------------------------------------- | --- |
| Set |     |     |      |     |     | P1  00: 300 Hz - 75: 1050 Hz (10Hz steps) |     |
|     |     | P1  | P1 ; |     |     |                                           |     |
|     | K   | P   |      |     |     |                                           |     |
|     | 1   | 2 3 | 4 5  | 6 7 | 8 9 | 10                                        |     |
Read
|     | K   | P ; |     |     |     |     |     |
| --- | --- | --- | --- | --- | --- | --- | --- |
|     | 1   | 2 3 | 4 5 | 6 7 | 8 9 | 10  |     |
Answer
|     | K   | P P1 | P1 ; |     |     |     |     |
| --- | --- | ---- | ---- | --- | --- | --- | --- |
KR KEYER
| Set | 1   | 2 3  | 4 5 | 6 7 | 8 9 | 10 P1  0: KEYER “OFF” |     |
| --- | --- | ---- | --- | --- | --- | --------------------- | --- |
|     |     |      |     |     |     |   1: KEYER “ON”       |     |
|     | K   | R P1 | ;   |     |     |                       |     |
|     | 1   | 2 3  | 4 5 | 6 7 | 8 9 | 10                    |     |
Read
|     | K   | R ; |     |     |     |     |     |
| --- | --- | --- | --- | --- | --- | --- | --- |
|     | 1   | 2 3 | 4 5 | 6 7 | 8 9 | 10  |     |
Answer
|     | K   | R P1 | ;   |     |     |     |     |
| --- | --- | ---- | --- | --- | --- | --- | --- |
KS KEY SPEED
|     | 1   | 2 3 | 4 5 | 6 7 | 8 9 | 10 P1  004 - 060 (WPM) |     |
| --- | --- | --- | --- | --- | --- | ---------------------- | --- |
Set
|     | K   | S P1 | P1 P1 | ;   |     |     |     |
| --- | --- | ---- | ----- | --- | --- | --- | --- |
|     | 1   | 2 3  | 4 5   | 6 7 | 8 9 | 10  |     |
Read
|     | K   | S ; |     |     |     |     |     |
| --- | --- | --- | --- | --- | --- | --- | --- |
|     | 1   | 2 3 | 4 5 | 6 7 | 8 9 | 10  |     |
Answer
|     | K   | S P1 | P1 P1 | ;   |     |     |     |
| --- | --- | ---- | ----- | --- | --- | --- | --- |
KY CW KEYING
1 2 3 4 5 6 7 8 9 10 P1  1: Keyer Memory “1” Playback  6: Message Keyer “1” Playback
Set
K Y P1 ;   2: Keyer Memory “2” Playback  7: Message Keyer “2” Playback
|     |     |     |     |     |     |   3: Keyer Memory “3” Playback  | 8: Message Keyer “3” Playback |
| --- | --- | --- | --- | --- | --- | ------------------------------- | ----------------------------- |
|     | 1   | 2 3 | 4 5 | 6 7 | 8 9 | 10                              |                               |
Read   4: Keyer Memory “4” Playback  9: Message Keyer “4” Playback
|     |     |     |     |     |     |   5: Keyer Memory “5” Playback  | A: Message Keyer “5” Playback |
| --- | --- | --- | --- | --- | --- | ------------------------------- | ----------------------------- |
|     | 1   | 2 3 | 4 5 | 6 7 | 8 9 | 10                              |                               |
Answer
12

CAT (Computer Aided Transceiver) Operation
LK LOCK
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10 P1  0: MAIN Band DIAL Lock “OFF” |     |
| --- | --- | ----- | ------- | ----------------------------------- | --- |
Set
  1: MAIN Band DIAL Lock “ON”
|     | L K P1 | ;   |     |     |     |
| --- | ------ | --- | --- | --- | --- |
  2: SUB Band DIAL Lock “OFF”
|      | 1 2 | 3 4 5 | 6 7 8 9 | 10                           |     |
| ---- | --- | ----- | ------- | ---------------------------- | --- |
| Read |     |       |         |   3: SUB Band DIAL Lock “ON” |     |
  4: MAIN Band DIAL Lock “OFF” / SUB Band DIAL Lock “OFF”
L K ;
  5: MAIN Band DIAL Lock “ON” / SUB Band DIAL Lock “OFF”
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10  |     |
| --- | --- | ----- | ------- | --- | --- |
  6: MAIN Band DIAL Lock “OFF” / SUB Band DIAL Lock “ON”
Answer
L K P1 ;   7: MAIN Band DIAL Lock “ON” / SUB Band DIAL Lock “ON”
LM LOAD MESSEGE
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10          |                                        |
| --- | --- | ----- | ------- | ----------- | -------------------------------------- |
| Set |     |       |         | P1  0: DVS  |  P2  0: DVS (Recording Stop)           |
|     | P1  | P2 ;  |         |             |   1: DVS (CH “1” Recording Start/Stop) |
L M
|        |        |       |         |     |   2: DVS (CH “2” Recording Start/Stop) |
| ------ | ------ | ----- | ------- | --- | -------------------------------------- |
|        | 1 2    | 3 4 5 | 6 7 8 9 | 10  |                                        |
| Read   |        |       |         |     |   3: DVS (CH “3” Recording Start/Stop) |
|        | L M P1 | ;     |         |     |                                        |
|        |        |       |         |     |   4: DVS (CH “4” Recording Start/Stop) |
|        | 1 2    | 3 4 5 | 6 7 8 9 | 10  |                                        |
| Answer |        |       |         |     |   5: DVS (CH “5” Recording Start/Stop) |
|        | L M P1 | P2 ;  |         |     |                                        |
MA MEMORY CHANNEL TO MAIN BAND
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10  |     |
| --- | --- | ----- | ------- | --- | --- |
Set
;
|     | M A |       |         |     |     |
| --- | --- | ----- | ------- | --- | --- |
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10  |     |
Read
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10  |     |
| --- | --- | ----- | ------- | --- | --- |
Answer
MB MEMORY CHANNEL TO SUB BAND
| Set | 1 2 | 3 4 5 | 6 7 8 9 | 10  |     |
| --- | --- | ----- | ------- | --- | --- |
|     | M B | ;     |         |     |     |
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10  |     |
Read
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10  |     |
| --- | --- | ----- | ------- | --- | --- |
Answer
MC MEMORY CHANNEL
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10 P1  001 - 099: Regular Memory Channel |     |
| --- | --- | ----- | ------- | ---------------------------------------- | --- |
Set
M C P1 P1 P1 ;   P1L: P1L     P1U: P1U  ~  P9L: P9L     P9U: P9U
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10   EMG: EMG |     |
| --- | --- | ----- | ------- | ------------- | --- |
Read
|     | M C | ;     |         |     |     |
| --- | --- | ----- | ------- | --- | --- |
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10  |     |
Answer
|     | M C P1 | P1 P1 | ;   |     |     |
| --- | ------ | ----- | --- | --- | --- |
MD OPERATING MODE
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10 P1  0: MAIN Band RX |     |
| --- | --- | ----- | ------- | ---------------------- | --- |
Set
|      | M D P1 | P2 ;  |         |   1: SUB Band RX |                                                                 |
| ---- | ------ | ----- | ------- | ---------------- | --------------------------------------------------------------- |
|      |        |       |         | P2  MODE         | 1: LSB     2: USB     3: CW-U     4: FM     5: AM     6: RTTY-L |
|      | 1 2    | 3 4 5 | 6 7 8 9 | 10               |                                                                 |
| Read |        |       |         |                  | 7: CW-L     8: DATA-L     9: RTTY-U     A: DATA-FM              |
|      | M D P1 | ;     |         |                  |                                                                 |
|      |        |       |         |                  | B: FM-N     C: DATA-U     D: AM-N     E: PKT     F: DATA-FM-N   |
|      | 1 2    | 3 4 5 | 6 7 8 9 | 10               |                                                                 |
Answer
|     | M D P1 | P2 ; |     |     |     |
| --- | ------ | ---- | --- | --- | --- |
MG MIC GAIN
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10 P1  000 - 100 |     |
| --- | --- | ----- | ------- | ---------------- | --- |
Set
|     | M G P1 | P1 P1 | ;       |     |     |
| --- | ------ | ----- | ------- | --- | --- |
|     | 1 2    | 3 4 5 | 6 7 8 9 | 10  |     |
Read
|     | M G | ;     |         |     |     |
| --- | --- | ----- | ------- | --- | --- |
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10  |     |
Answer
|     | M G P1 | P1 P1 | ;   |     |     |
| --- | ------ | ----- | --- | --- | --- |
ML MONITOR LEVEL
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10 P1  0: MONI “ON/OFF” |     |
| --- | --- | ----- | ------- | ----------------------- | --- |
Set
|     | M L P1 | P2 P2 P2 | ;   |   1: MONI Level |     |
| --- | ------ | -------- | --- | --------------- | --- |
P2  P1=0
|      | 1 2    | 3 4 5 | 6 7 8 9 | 10                     |     |
| ---- | ------ | ----- | ------- | ---------------------- | --- |
| Read |        |       |         |        000: MONI “OFF” |     |
|      | M L P1 | ;     |         |        001: MONI “ON”  |     |
|      | 1 2    | 3 4 5 | 6 7 8 9 | 10   P1=1              |     |
Answer
|     | P1  | P2 P2 P2 | ;   |        000 - 100 |     |
| --- | --- | -------- | --- | ---------------- | --- |
|     | M L |          |     |                  |     |
13

CAT (Computer Aided Transceiver) Operation
MR MEMORY CHANNEL READ
1 2 3 4 5 6 7 8 9 10 P0/1  001-099 (Memory Channel)  P2  VFO-A Frequency (Hz)
Set
P3	 Clarifier	Direction	+:	Plus	Shift,	--:	Minus	Shift
	 Clarifier	Offset:	0000	-	9999	(Hz)
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 P4  0: RX CLAR “OFF”  | 1: RX CLAR “ON” |
| --- | --- | ----- | ----- | -------------------------- | --------------- |
Read
|     | M R | P0 P0 P0 | ;   | P5  0: TX CLAR “OFF”  | 1: TX CLAR “ON” |
| --- | --- | -------- | --- | --------------------- | --------------- |
1 2 3 4 5 6 7 8 9 10 P6  MODE 1: LSB     2: USB     3: CW-U    4: FM     5: AM     6: RTTY-L     7: CW-L
|     |       |          |          |                            | 8: DATA-L     9: RTTY-U     A: DATA-FM     B: FM-N     C: DATA-U |
| --- | ----- | -------- | -------- | -------------------------- | ---------------------------------------------------------------- |
|     | M R   | P1 P1 P1 | P2 P2 P2 | P2 P2                      | D: AM-N    E: PKT    F: DATA-FM-N                                |
|     | 11 12 | 13 14 15 | 16 17 18 | 19 20 P7  0: VFO 1: Memory |                                                                  |
Answer P8  0: CTCSS “OFF”     1: CTCSS ENC/DEC     2: CTCSS ENC
|     | P2 P2 | P2 P2 P3 | P3 P3 P3 | P3 P4 |     |
| --- | ----- | -------- | -------- | ----- | --- |
P9  00: (Fixed)
|     | 21 22 | 23 24 25 | 26 27 28 | 29 30 P10 0: Simplex     1: Plus Shift     2: Minus Shift |     |
| --- | ----- | -------- | -------- | --------------------------------------------------------- | --- |
|     | P5 P6 | P7 P8 P9 | P9 P10 ; |                                                           |     |
MS METER SW
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 P1  MAIN  | P2  SUB |
| --- | --- | ----- | ----- | -------------- | ------- |
Set
|      | M S | P1 P2 ; |       |   0: POW   |   0: ALC |
| ---- | --- | ------- | ----- | ---------- | -------- |
|      |     |         |       |   1: COMP  |   1: VDD |
|      | 1 2 | 3 4 5   | 6 7 8 | 9 10       |          |
| Read |     |         |       |   2: TEMP  |   2: ID  |
|      | M S | ;       |       |            |          |
|      |     |         |       |            |   3: SWR |
|      | 1 2 | 3 4 5   | 6 7 8 | 9 10       |          |
Answer
|     | M S | P1 P2 ; |     |     |     |
| --- | --- | ------- | --- | --- | --- |
MT MEMORY CHANNEL WRITE/TAG
1 2 3 4 5 6 7 8 9 10 P0/1  001-099 (Memory Channel)  P2  VFO-A Frequency (Hz)
P3	 Clarifier	Direction	+:	Plus	Shift,	--:	Minus	Shift
|     | M T | P1 P1 P1 | P2 P2 P2 | P2 P2 |     |
| --- | --- | -------- | -------- | ----- | --- |
	 Clarifier	Offset:	0000	-	9999	(Hz)
|     | 11 12 | 13 14 15 | 16 17 18 | 19 20                       |                 |
| --- | ----- | -------- | -------- | --------------------------- | --------------- |
|     |       |          |          | P4  0: RX CLAR “OFF”        | 1: RX CLAR “ON” |
|     | P2 P2 | P2 P2 P3 | P3 P3 P3 | P3 P4 P5  0: TX CLAR “OFF”  | 1: TX CLAR “ON” |
P6  MODE 1: LSB     2: USB     3: CW-U     4: FM     5: AM     6: RTTY-L     7: CW-L
|     | 21 22 | 23 24 25 | 26 27 28 | 29 30 |     |
| --- | ----- | -------- | -------- | ----- | --- |
Set     8: DATA-L     9: RTTY-U     A: DATA-FM     B: FM-N     C: DATA-U
|     | P5 P6 | P7 P8 P9 | P9 P10 P11 | P12P12                                              | D: AM-N    E: PKT    F: DATA-FM-N |
| --- | ----- | -------- | ---------- | --------------------------------------------------- | --------------------------------- |
|     | 31 32 | 33 34 35 | 36 37 38   | 39 40 P7  Set: 0: (Fixed) / Read: 0: VFO  1: Memory |                                   |
P8  0: CTCSS “OFF”     1: CTCSS ENC/DEC     2: CTCSS ENC
P12P12P12P12P12P12P12P12P12P12
P9  00: (Fixed)
|     | 41 42 | 43 44 45 | 46 47 48 | 49 50 P10 0: Simplex     1: Plus Shift     2: Minus Shift |     |
| --- | ----- | -------- | -------- | --------------------------------------------------------- | --- |
|     | ;     |          |          | P11 0: (Fixed)                                            |     |
P12 TAG Characters (up to 12 characters) (ASCII)
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |
| --- | --- | ----- | ----- | ---- | --- |
Read
|     | M T   | P0 P0 P0 | ;        |       |     |
| --- | ----- | -------- | -------- | ----- | --- |
|     | 1 2   | 3 4 5    | 6 7 8    | 9 10  |     |
|     | M T   | P1 P1 P1 | P2 P2 P2 | P2 P2 |     |
|     | 11 12 | 13 14 15 | 16 17 18 | 19 20 |     |
|     | P2 P2 | P2 P2 P3 | P3 P3 P3 | P3 P4 |     |
|     | 21 22 | 23 24 25 | 26 27 28 | 29 30 |     |
Answer
|     | P5 P6 | P7 P8 P9 | P9 P10 P11 | P12P12 |     |
| --- | ----- | -------- | ---------- | ------ | --- |
|     | 31 32 | 33 34 35 | 36 37 38   | 39 40  |     |
P12P12P12P12P12P12P12P12P12P12
|     | 41 42 | 43 44 45 | 46 47 48 | 49 50 |     |
| --- | ----- | -------- | -------- | ----- | --- |
;
MW MEMORY CHANNEL WRITE
1 2 3 4 5 6 7 8 9 10 P1  001-099 (Memory Channel)  P2  Frequency (Hz)
P3	 Clarifier	Direction	+:	Plus	Shift,	--:	Minus	Shift
|     | M W | P1 P1 P1 | P2 P2 P2 | P2 P2 |     |
| --- | --- | -------- | -------- | ----- | --- |
	 Clarifier	Offset:	0000	-	9999	(Hz)
|     | 11 12 | 13 14 15 | 16 17 18 | 19 20                       |                 |
| --- | ----- | -------- | -------- | --------------------------- | --------------- |
| Set |       |          |          | P4  0: RX CLAR “OFF”        | 1: RX CLAR “ON” |
|     | P2 P2 | P2 P2 P3 | P3 P3 P3 | P3 P4 P5  0: TX CLAR “OFF”  | 1: TX CLAR “ON” |
P6  MODE 1: LSB     2: USB     3: CW-U     4: FM     5: AM     6: RTTY-L     7: CW-L
|     | 21 22 | 23 24 25 | 26 27 28 | 29 30 |                                                                  |
| --- | ----- | -------- | -------- | ----- | ---------------------------------------------------------------- |
|     |       |          |          |       | 8: DATA-L     9: RTTY-U     A: DATA-FM     B: FM-N     C: DATA-U |
|     | P5 P6 | P7 P8 P9 | P9 P10 ; |       |                                                                  |
|     |       |          |          |       | D: AM-N    E: PKT    F: DATA-FM-N                                |
P7  00: (Fixed)
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |
| --- | --- | ----- | ----- | ---- | --- |
Read P8  0: CTCSS “OFF”     1: CTCSS ENC/DEC     2: CTCSS ENC
P9  00: (Fixed)
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 P10 0: Simplex     1: Plus Shift     2: Minus Shift |     |
| --- | --- | ----- | ----- | -------------------------------------------------------- | --- |
Answer
MX MOX SET
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 P1  0: MOX “OFF” |     |
| --- | --- | ----- | ----- | --------------------- | --- |
Set
|     | M X | P1 ;  |       |   1: MOX “ON” |     |
| --- | --- | ----- | ----- | ------------- | --- |
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10          |     |
Read
|     | M X | ;     |       |      |     |
| --- | --- | ----- | ----- | ---- | --- |
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |
Answer
|     | M X | P1 ; |     |     |     |
| --- | --- | ---- | --- | --- | --- |
14

CAT (Computer Aided Transceiver) Operation
NA NARROW
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 P1  0: MAIN Band |     |
| --- | --- | ----- | ----- | --------------------- | --- |
Set
|     | M A | P1 P2 ; |       |   1: SUB Band   |     |
| --- | --- | ------- | ----- | --------------- | --- |
|     | 1 2 | 3 4 5   | 6 7 8 | 9 10 P2  0: OFF |     |
Read
|     | M A | P1 ;  |       |   1: ON |     |
| --- | --- | ----- | ----- | ------- | --- |
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10    |     |
Answer
|     | M A | P1 P2 ; |     |     |     |
| --- | --- | ------- | --- | --- | --- |
NB NOISE BLANKER STATUS
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 P1  0: MAIN Band |     |
| --- | --- | ----- | ----- | --------------------- | --- |
Set
|     | N B | P1 P2 ; |       |   1: SUB Band                   |     |
| --- | --- | ------- | ----- | ------------------------------- | --- |
|     | 1 2 | 3 4 5   | 6 7 8 | 9 10 P2  0: Noise Blanker “OFF” |     |
Read
|     | N B | P1 ;  |       |   1: Noise Blanker “ON” |     |
| --- | --- | ----- | ----- | ----------------------- | --- |
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10                    |     |
Answer
|     | N B | P1 P2 ; |     |     |     |
| --- | --- | ------- | --- | --- | --- |
NL NOISE BLANKER LEVEL
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 P1  0: Fixed |     |
| --- | --- | ----- | ----- | ----------------- | --- |
Set
|     | N L | P1 P2 P2 | P2 ;  | P2  000 - 010 |     |
| --- | --- | -------- | ----- | ------------- | --- |
|     | 1 2 | 3 4 5    | 6 7 8 | 9 10          |     |
Read
|     |     | P1 ;  |       |      |     |
| --- | --- | ----- | ----- | ---- | --- |
|     | N L |       |       |      |     |
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |
Answer
|     | N L | P1 P2 P2 | P2 ; |     |     |
| --- | --- | -------- | ---- | --- | --- |
NR NOISE REDUCTION
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 P1  0: MAIN Band |     |
| --- | --- | ----- | ----- | --------------------- | --- |
Set
|     | N R | P1 P2 ; |     |   1: SUB Band |     |
| --- | --- | ------- | --- | ------------- | --- |
P2  0: Noise Reduction “OFF”
| Read | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |
| ---- | --- | ----- | ----- | ---- | --- |
  1: Noise Reduction “ON”
|     | N R | P1 ;  |       |      |     |
| --- | --- | ----- | ----- | ---- | --- |
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |
Answer
|     | N R | P1 P2 ; |     |     |     |
| --- | --- | ------- | --- | --- | --- |
OI OPPOSITE BAND INFORMATION
1 2 3 4 5 6 7 8 9 10 P1  001-099 (Memory Channel)  P2  VFO-B Frequency (Hz)
Set
P3	 Clarifier	Direction	+:	Plus	Shift,	--:	Minus	Shift
	 Clarifier	Offset:	0000	-	9999	(Hz)
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 P4  0: RX CLAR “OFF”  | 1: RX CLAR “ON” |
| --- | --- | ----- | ----- | -------------------------- | --------------- |
Read
|     | O I | ;   |     | P5  0: TX CLAR “OFF”  | 1: TX CLAR “ON” |
| --- | --- | --- | --- | --------------------- | --------------- |
P6  MODE 1: LSB     2: USB     3: CW-U     4: FM     5: AM     6: RTTY-L     7: CW-L
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |
| --- | --- | ----- | ----- | ---- | --- |
    8: DATA-L     9: RTTY-U     A: DATA-FM     B: FM-N     C: DATA-U
|     | O I   | P1 P1 P1 | P2 P2 P2 | P2 P2     D: AM-N    E: PKT    E: DATA-FM-N |     |
| --- | ----- | -------- | -------- | ------------------------------------------- | --- |
|     | 11 12 | 13 14 15 | 16 17 18 | 19 20 P7  0: VFO 1: Memory                  |     |
Answer
P2 P2 P2 P2 P3 P3 P3 P3 P3 P4 P8  0: CTCSS “OFF”     1: CTCSS ENC/DEC     2: CTCSS ENC
P9  0: (Fixed)
|     | 21 22 | 23 24 25 | 26 27 28 | 29 30 P10 0: Simplex     1: Plus Shift     2: Minus Shift |     |
| --- | ----- | -------- | -------- | --------------------------------------------------------- | --- |
|     | P5 P6 | P7 P8 P9 | P9 P10 ; |                                                           |     |
OS OFFSET (REPEATER SHIFT)
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 P1  0: MAIN Band |     |
| --- | --- | ----- | ----- | --------------------- | --- |
Set
|     | O S | P1 P2 ; |     |   1: SUB Band |     |
| --- | --- | ------- | --- | ------------- | --- |
P2  0: Simplex
|      | 1 2 | 3 4 5 | 6 7 8 | 9 10            |     |
| ---- | --- | ----- | ----- | --------------- | --- |
| Read |     |       |       |   1: Plus Shift |     |
|      | O S | P1 ;  |       |                 |     |
  2: Minus Shift
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |
| --- | --- | ----- | ----- | ---- | --- |
Answer *: This command can be activated only with an FM mode.
|     | O S | P1 P2 ; |     |     |     |
| --- | --- | ------- | --- | --- | --- |
PA PRE-AMP (IPO)
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 P1  0: MAIN Band |     |
| --- | --- | ----- | ----- | --------------------- | --- |
Set
|     | P A | P1 P2 ; |     |   1: SUB Band |     |
| --- | --- | ------- | --- | ------------- | --- |
P2  0: IPO
|      | 1 2 | 3 4 5 | 6 7 8 | 9 10       |     |
| ---- | --- | ----- | ----- | ---------- | --- |
| Read |     |       |       |   1: AMP 1 |     |
|      | P A | P1 ;  |       |            |     |
  2: AMP 2
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |
| --- | --- | ----- | ----- | ---- | --- |
Answer
|     | P A | P1 P2 ; |     |     |     |
| --- | --- | ------- | --- | --- | --- |
15

CAT (Computer Aided Transceiver) Operation
PB PLAY BACK
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10 P1  0: DVS  | P2   0: DVS (Playback Stop) |
| --- | --- | ----- | ------- | -------------- | --------------------------- |
Set
|     | P B P1 | P2 ;  |         |        |   1: DVS (CH “1” Playback Start) |
| --- | ------ | ----- | ------- | ------ | -------------------------------- |
|     | 1 2    | 3 4 5 | 6 7 8 9 | 10     |   2: DVS (CH “2” Playback Start) |
Read
|     | P B P1 | ;     |         |        |   3: DVS (CH “3” Playback Start) |
| --- | ------ | ----- | ------- | ------ | -------------------------------- |
|     |        |       |         |        |   4: DVS (CH “4” Playback Start) |
|     | 1 2    | 3 4 5 | 6 7 8 9 | 10     |   5: DVS (CH “5” Playback Start) |
Answer
|     | P B P1 | P2 ; |     |     |     |
| --- | ------ | ---- | --- | --- | --- |
PC POWER CONTROL
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10 P1  005 -100 |     |
| --- | --- | ----- | ------- | --------------- | --- |
Set
|     | P C P1 | P1 P1 | ;       |     |     |
| --- | ------ | ----- | ------- | --- | --- |
|     | 1 2    | 3 4 5 | 6 7 8 9 | 10  |     |
Read
|     | P C | ;     |         |     |     |
| --- | --- | ----- | ------- | --- | --- |
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10  |     |
Answer
|     | P C P1 | P1 P1 | ;   |     |     |
| --- | ------ | ----- | --- | --- | --- |
PL SPEECH PROCESSOR LEVEL
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10 P1  000 -100 |     |
| --- | --- | ----- | ------- | --------------- | --- |
Set
|     | P L P1 | P1 P1 | ;       |     |     |
| --- | ------ | ----- | ------- | --- | --- |
|     | 1 2    | 3 4 5 | 6 7 8 9 | 10  |     |
Read
;
|     | P L |       |         |     |     |
| --- | --- | ----- | ------- | --- | --- |
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10  |     |
Answer
|     | P L P1 | P1 P1 | ;   |     |     |
| --- | ------ | ----- | --- | --- | --- |
PR SPEECH PROCESSOR LEVEL
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10 P1  0: Speech Processor |     |
| --- | --- | ----- | ------- | -------------------------- | --- |
Set
|     | P R P1 | P2 ; |     |   1: Parametric Microphone Equalizer |     |
| --- | ------ | ---- | --- | ------------------------------------ | --- |
P2  1: “OFF”
| Read | 1 2 | 3 4 5 | 6 7 8 9 | 10  |     |
| ---- | --- | ----- | ------- | --- | --- |
  2: “ON”
|     | P R P1 | ;     |         |     |     |
| --- | ------ | ----- | ------- | --- | --- |
|     | 1 2    | 3 4 5 | 6 7 8 9 | 10  |     |
Answer
|     | P R P1 | P2 ; |     |     |     |
| --- | ------ | ---- | --- | --- | --- |
PS POWER SWITCH
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10 P1  0: POWER “OFF” |     |
| --- | --- | ----- | ------- | --------------------- | --- |
Set
|     | P S P1 | ;     |         |   1: POWER “ON” |     |
| --- | ------ | ----- | ------- | --------------- | --- |
|     | 1 2    | 3 4 5 | 6 7 8 9 | 10              |     |
Read This command requires dummy data be initially sent. Then after one second and before
|     | P S | ;   |     |     |     |
| --- | --- | --- | --- | --- | --- |
two seconds the command is sent.
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10  |     |
| --- | --- | ----- | ------- | --- | --- |
Answer
|     | P S P1 | ;   |     |     |     |
| --- | ------ | --- | --- | --- | --- |
QI QMB STORE
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10  |     |
| --- | --- | ----- | ------- | --- | --- |
Set
|     | Q I | ;     |         |     |     |
| --- | --- | ----- | ------- | --- | --- |
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10  |     |
Read
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10  |     |
| --- | --- | ----- | ------- | --- | --- |
Answer
QR QMB RECALL
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10  |     |
| --- | --- | ----- | ------- | --- | --- |
Set
|     | Q R | ;     |         |     |     |
| --- | --- | ----- | ------- | --- | --- |
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10  |     |
Read
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10  |     |
| --- | --- | ----- | ------- | --- | --- |
Answer
QS QUICK SPLIT
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10  |     |
| --- | --- | ----- | ------- | --- | --- |
Set
;
|     | Q S |       |         |     |     |
| --- | --- | ----- | ------- | --- | --- |
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10  |     |
Read
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10  |     |
| --- | --- | ----- | ------- | --- | --- |
Answer
16

CAT (Computer Aided Transceiver) Operation
RA RF ATTENUATOR
|     | 1 2 3 | 4 5 6 | 7 8 9 10 P1  0: MAIN Band |     |     |     |
| --- | ----- | ----- | ------------------------- | --- | --- | --- |
Set
|     | R A P1 P2 | ;     |   1: SUB Band       |     |     |     |
| --- | --------- | ----- | ------------------- | --- | --- | --- |
|     | 1 2 3     | 4 5 6 | 7 8 9 10 P2  0: OFF |     |     |     |
Read
|     | R A P1 | ;   |   1: 6dB |     |     |     |
| --- | ------ | --- | -------- | --- | --- | --- |
  2: 12dB
|     | 1 2 3 | 4 5 6 | 7 8 9 10   3: 18dB |     |     |     |
| --- | ----- | ----- | ------------------ | --- | --- | --- |
Answer
|     | R A P1 P2 | ;   |     |     |     |     |
| --- | --------- | --- | --- | --- | --- | --- |
RC CLAR CLEAR
|     | 1 2 3 | 4 5 6 | 7 8 9 10 |     |     |     |
| --- | ----- | ----- | -------- | --- | --- | --- |
Set
|     | R C ; |       |          |     |     |     |
| --- | ----- | ----- | -------- | --- | --- | --- |
|     | 1 2 3 | 4 5 6 | 7 8 9 10 |     |     |     |
Read
|     | 1 2 3 | 4 5 6 | 7 8 9 10 |     |     |     |
| --- | ----- | ----- | -------- | --- | --- | --- |
Answer
RD CLAR DOWN
|     | 1 2 3 | 4 5 6 | 7 8 9 10 P1  0000 - 9999 (Hz) |     |     |     |
| --- | ----- | ----- | ----------------------------- | --- | --- | --- |
Set
|     | R D P1 P1 | P1 P1 | ;        |     |     |     |
| --- | --------- | ----- | -------- | --- | --- | --- |
|     | 1 2 3     | 4 5 6 | 7 8 9 10 |     |     |     |
Read
|     | 1 2 3 | 4 5 6 | 7 8 9 10 |     |     |     |
| --- | ----- | ----- | -------- | --- | --- | --- |
Answer
RF ROOFING FILTER
|     | 1 2 3 | 4 5 6 | 7 8 9 10 P1  0: MAIN Band |     |     |     |
| --- | ----- | ----- | ------------------------- | --- | --- | --- |
Set
|     | R F P1 P2 | ;   |   1: SUB Band |     |     |     |
| --- | --------- | --- | ------------- | --- | --- | --- |
P2  1: 12kHz
|     | 1 2 3 | 4 5 6 | 7 8 9 10 |     |     |     |
| --- | ----- | ----- | -------- | --- | --- | --- |
Read   2: 3kHz
|     | R F P1 | ;   |     |     |     |     |
| --- | ------ | --- | --- | --- | --- | --- |
  3: 1.2kHz (option)
|     | 1 2 3 | 4 5 6 | 7 8 9 10   4: 600Hz |     |     |     |
| --- | ----- | ----- | ------------------- | --- | --- | --- |
Answer
|     | P1 P2 | ;   |   5: 300Hz (option) |     |     |     |
| --- | ----- | --- | ------------------- | --- | --- | --- |
|     | R F   |     |                     |     |     |     |
RG RF GAIN
|     | 1 2 3 | 4 5 6 | 7 8 9 10 P1  0: MAIN Band |     |     |     |
| --- | ----- | ----- | ------------------------- | --- | --- | --- |
Set
|     | R G P1 P2 | P2 P2 | ;   1: SUB Band        |     |     |     |
| --- | --------- | ----- | ---------------------- | --- | --- | --- |
|     | 1 2 3     | 4 5 6 | 7 8 9 10 P2  000 - 255 |     |     |     |
Read
|        | R G P1    | ;     |          |     |     |     |
| ------ | --------- | ----- | -------- | --- | --- | --- |
| Answer | 1 2 3     | 4 5 6 | 7 8 9 10 |     |     |     |
|        | R G P1 P2 | P2 P2 | ;        |     |     |     |
RI RADIO INFORMATION
|     | 1 2 3 | 4 5 6 | 7 8 9 10 P1  0: Hi-SWR |     |     |     |
| --- | ----- | ----- | ---------------------- | --- | --- | --- |
Set
  3: REC
|     | 1 2 3 | 4 5 6 | 7 8 9 10   4: PLAY |     |     |     |
| --- | ----- | ----- | ------------------ | --- | --- | --- |
Read
|     | R I P1 | ;   | P2  0: OFF |     |     |     |
| --- | ------ | --- | ---------- | --- | --- | --- |
  1: ON
|     | 1 2 3 | 4 5 6 | 7 8 9 10 |     |     |     |
| --- | ----- | ----- | -------- | --- | --- | --- |
Answer
|     | R I P1 P2 | ;   |     |     |     |     |
| --- | --------- | --- | --- | --- | --- | --- |
RL NOISE REDUCTION LEVEL
|     | 1 2 3 | 4 5 6 | 7 8 9 10 P1  0: MAIN Band |     |     |     |
| --- | ----- | ----- | ------------------------- | --- | --- | --- |
Set
|     | R L P1 P2 | P2 ;  |   1: SUB Band        |     |     |     |
| --- | --------- | ----- | -------------------- | --- | --- | --- |
|     | 1 2 3     | 4 5 6 | 7 8 9 10 P2  01 - 15 |     |     |     |
Read
|     | R L P1 | ;     |          |     |     |     |
| --- | ------ | ----- | -------- | --- | --- | --- |
|     | 1 2 3  | 4 5 6 | 7 8 9 10 |     |     |     |
Answer
|     | R L P1 P2 | P2 ; |     |     |     |     |
| --- | --------- | ---- | --- | --- | --- | --- |
RM READ METER
|     | 1 2 3 | 4 5 6 | 7 8 9 10 P1=0  |     |     |     |
| --- | ----- | ----- | -------------- | --- | --- | --- |
Set
  P2: Left side Meter  0 - 255
  P3: Right side Meter  0 - 255
|     | 1 2 3 | 4 5 6 | 7 8 9 10 |     |     |     |
| --- | ----- | ----- | -------- | --- | --- | --- |
Read P1= 1: S (MAIN Band)  2: S (SUB Band)  3: COMP  4: ALC  5: PO
|     | R M P1 | ;     |                        |         |                 |         |
| --- | ------ | ----- | ---------------------- | ------- | --------------- | ------- |
|     |        |       |                        | 6: SWR  | 7: IDD  8: VDD  | 9: TEMP |
|     | 1 2 3  | 4 5 6 | 7 8 9 10   P2: 0 - 255 |         |                 |         |
Answer
|     | R M P1 P2 | P2 P2 P3 | P3 P3 ;   P3: 0 |     |     |     |
| --- | --------- | -------- | --------------- | --- | --- | --- |
17

CAT (Computer Aided Transceiver) Operation
RS RADIO STATUS
|     | 1 2 3 | 4 5 6 | 7 8 9 10 P1  0: NORMAL MODE |     |     |     |     |
| --- | ----- | ----- | --------------------------- | --- | --- | --- | --- |
Set
  1: MENU MODE
|     | 1 2 3 | 4 5 6 | 7 8 9 10 |     |     |     |     |
| --- | ----- | ----- | -------- | --- | --- | --- | --- |
Read
|     | R S ; |       |          |     |     |     |     |
| --- | ----- | ----- | -------- | --- | --- | --- | --- |
|     | 1 2 3 | 4 5 6 | 7 8 9 10 |     |     |     |     |
Answer
|     | R S P1 | ;   |     |     |     |     |     |
| --- | ------ | --- | --- | --- | --- | --- | --- |
RT CLAR
|     | 1 2 3 | 4 5 6 | 7 8 9 10 P1	 0:	RX	Clarifier	“OFF” |     |     |     |     |
| --- | ----- | ----- | ---------------------------------- | --- | --- | --- | --- |
Set
|     | R T P1 | ;     | 	 1:	RX	Clarifier	“ON” |     |     |     |     |
| --- | ------ | ----- | ---------------------- | --- | --- | --- | --- |
|     | 1 2 3  | 4 5 6 | 7 8 9 10               |     |     |     |     |
Read
|     | R T ; |       |          |     |     |     |     |
| --- | ----- | ----- | -------- | --- | --- | --- | --- |
|     | 1 2 3 | 4 5 6 | 7 8 9 10 |     |     |     |     |
Answer
|     | R T P1 | ;   |     |     |     |     |     |
| --- | ------ | --- | --- | --- | --- | --- | --- |
RU RX CLARIFIER PLUS OFFSET
|     | 1 2 3 | 4 5 6 | 7 8 9 10 P1  0000 - 9999 (Hz) |     |     |     |     |
| --- | ----- | ----- | ----------------------------- | --- | --- | --- | --- |
Set
|     | R U P1 P1 | P1 P1 | ;        |     |     |     |     |
| --- | --------- | ----- | -------- | --- | --- | --- | --- |
|     | 1 2 3     | 4 5 6 | 7 8 9 10 |     |     |     |     |
Read
|     | 1 2 3 | 4 5 6 | 7 8 9 10 |     |     |     |     |
| --- | ----- | ----- | -------- | --- | --- | --- | --- |
Answer
SC SCAN
|     | 1 2 3 | 4 5 6 | 7 8 9 10 P1  0: Scan “OFF” |     |     |     |     |
| --- | ----- | ----- | -------------------------- | --- | --- | --- | --- |
Set
|     | S C P1 | ;   |   1: Scan “ON” (UP ward) |     |     |     |     |
| --- | ------ | --- | ------------------------ | --- | --- | --- | --- |
  2: Scan “ON” (DOWN ward)
| Read | 1 2 3 | 4 5 6 | 7 8 9 10 |     |     |     |     |
| ---- | ----- | ----- | -------- | --- | --- | --- | --- |
|      | S C ; |       |          |     |     |     |     |
|      | 1 2 3 | 4 5 6 | 7 8 9 10 |     |     |     |     |
Answer
|     | S C P1 | ;   |     |     |     |     |     |
| --- | ------ | --- | --- | --- | --- | --- | --- |
SD CW BREAK-IN DELAY TIME
|     | 1 2 3 | 4 5 6 | 7 8 9 10 |     |     |     |     |
| --- | ----- | ----- | -------- | --- | --- | --- | --- |
Set P1  0030 - 3000 msec
|     | S D P1 P1 | P1 P1 | ;        |     |     |     |     |
| --- | --------- | ----- | -------- | --- | --- | --- | --- |
|     | 1 2 3     | 4 5 6 | 7 8 9 10 |     |     |     |     |
Read
|     | S D ; |       |          |     |     |     |     |
| --- | ----- | ----- | -------- | --- | --- | --- | --- |
|     | 1 2 3 | 4 5 6 | 7 8 9 10 |     |     |     |     |
Answer
|     | S D P1 P1 | P1 P1 | ;   |     |     |     |     |
| --- | --------- | ----- | --- | --- | --- | --- | --- |
SF SUB DIAL
|     | 1 2 3 | 4 5 6 | 7 8 9 10 P1  0: MPVD |     |     |     |     |
| --- | ----- | ----- | -------------------- | --- | --- | --- | --- |
Set   1: MULTI knob
|     | S F P1 P2 | ;   |     |     |     |     |     |
| --- | --------- | --- | --- | --- | --- | --- | --- |
P2  P1=0
|     | 1 2 3 | 4 5 6 | 7 8 9 10   1: CLAR     2: VCT     3: SUB     4: CS |     |     |     |     |
| --- | ----- | ----- | -------------------------------------------------- | --- | --- | --- | --- |
Read
|     | S F P1 | ;   |   P1=1         |                |               |              |             |
| --- | ------ | --- | -------------- | -------------- | ------------- | ------------ | ----------- |
|     |        |     |   0: RF POWER  | 1: MONI LEVEL  | 2: DNR LEVEL  | 3: NB LEVEL  | 4: VOX GAIN |
1 2 3 4 5 6 7 8 9 10   5: VOX DELAY  6: ANTI VOX  7: STEP DIAL  8: MEM CH  9: GROUP
Answer
S F P1 P2 ;   A: R.FIL  B: SPEED  C: PEAK  D: COLOR  E: LEVEL
18

CAT (Computer Aided Transceiver) Operation
SH WIDTH
|     | 1 2 | 3   | 4 5 | 6   | 7 8 | 9 10 | P1  0: MAIN Band |     |     |     |     |
| --- | --- | --- | --- | --- | --- | ---- | ---------------- | --- | --- | --- | --- |
Set
|     | S H | P1  | P2 P3 | P3  | ;   |      |   1: SUB Band |     |     |     |     |
| --- | --- | --- | ----- | --- | --- | ---- | ------------- | --- | --- | --- | --- |
|     | 1 2 | 3   | 4 5   | 6   | 7 8 | 9 10 | P2  0 (Fixed) |     |     |     |     |
Read
|     | S H | P1  | ;   |     |     |      | P3  00 (See Table) |     |     |     |     |
| --- | --- | --- | --- | --- | --- | ---- | ------------------ | --- | --- | --- | --- |
|     | 1 2 | 3   | 4 5 | 6   | 7 8 | 9 10 |                    |     |     |     |     |
Answer
|         | S H | P1  | P2 P3 | P3  | ;   |     |           |     |     |     |     |
| ------- | --- | --- | ----- | --- | --- | --- | --------- | --- | --- | --- | --- |
| Command |     |     |       |     |     |     | Bandwidth |     |     |     |     |
P3 SSB (Narrow) SSB (Wide) CW (Narrow) CW (Wide) RTTY (Narrow) RTTY (Wide) PSK (Narrow) PSK (Wide)
00 (Default) 1500 Hz 2400 Hz 500 Hz 2400 Hz 300 Hz 500 Hz 300 Hz 500 Hz
|     | 01  | 200 Hz  |     | -       |     | 50 Hz  | -       | 50 Hz  | -       | 50 Hz  | -       |
| --- | --- | ------- | --- | ------- | --- | ------ | ------- | ------ | ------- | ------ | ------- |
|     | 02  | 400 Hz  |     | -       |     | 100 Hz | -       | 100 Hz | -       | 100 Hz | -       |
|     | 03  | 600 Hz  |     | -       |     | 150 Hz | -       | 150 Hz | -       | 150 Hz | -       |
|     | 04  | 850 Hz  |     | -       |     | 200 Hz | -       | 200 Hz | -       | 200 Hz | -       |
|     | 05  | 1100 Hz |     | -       |     | 250 Hz | -       | 250 Hz | -       | 250 Hz | -       |
|     | 06  | 1350 Hz |     | -       |     | 300 Hz | -       | 300 Hz | -       | 300 Hz | -       |
|     | 07  | 1500 Hz |     | -       |     | 350 Hz | -       | 350 Hz | -       | 350 Hz | -       |
|     | 08  | 1650 Hz |     | -       |     | 400 Hz | -       | 400 Hz | -       | 400 Hz | -       |
|     | 09  | 1800 Hz |     | 1800 Hz |     | 450 Hz | -       | 450 Hz | -       | 450 Hz | -       |
|     | 10  | -       |     | 1950 Hz |     | 500 Hz | 500 Hz  | 500 Hz | 500 Hz  | 500 Hz | 500 Hz  |
|     | 11  | -       |     | 2100 Hz |     | -      | 600 Hz  | -      | 600 Hz  | -      | 600 Hz  |
|     | 12  | -       |     | 2200 Hz |     | -      | 800 Hz  | -      | 800 Hz  | -      | 800 Hz  |
|     | 13  | -       |     | 2300 Hz |     | -      | 1200 Hz | -      | 1200 Hz | -      | 1200 Hz |
|     | 14  | -       |     | 2400 Hz |     | -      | 1400 Hz | -      | 1400 Hz | -      | 1400 Hz |
|     | 15  | -       |     | 2500 Hz |     | -      | 1700 Hz | -      | 1700 Hz | -      | 1700 Hz |
|     | 16  | -       |     | 2600 Hz |     | -      | 2000 Hz | -      | 2000 Hz | -      | 2000 Hz |
|     | 17  | -       |     | 2700 Hz |     | -      | 2400 Hz | -      | 2400 Hz | -      | 2400 Hz |
|     | 18  | -       |     | 2800 Hz |     | -      | 3000 Hz | -      | 3000 Hz | -      | 3000 Hz |
|     | 19  | -       |     | 2900 Hz |     | -      | -       | -      | -       | -      | -       |
|     | 20  | -       |     | 3000 Hz |     | -      | -       | -      | -       | -      | -       |
|     | 21  | -       |     | 3200 Hz |     | -      | -       | -      | -       | -      | -       |
SM S-METER READING
|     | 1 2 | 3   | 4 5 | 6   | 7 8 | 9 10 | P1  0: MAIN Band |     |     |     |     |
| --- | --- | --- | --- | --- | --- | ---- | ---------------- | --- | --- | --- | --- |
Set
  1: SUB Band
P2  000 - 255
|     | 1 2 | 3   | 4 5 | 6   | 7 8 | 9 10 |     |     |     |     |     |
| --- | --- | --- | --- | --- | --- | ---- | --- | --- | --- | --- | --- |
Read
|     | S M | P1  | ;   |     |     |      |     |     |     |     |     |
| --- | --- | --- | --- | --- | --- | ---- | --- | --- | --- | --- | --- |
|     | 1 2 | 3   | 4 5 | 6   | 7 8 | 9 10 |     |     |     |     |     |
Answer
|     | S M | P1  | P2 P2 | P2  | ;   |     |     |     |     |     |     |
| --- | --- | --- | ----- | --- | --- | --- | --- | --- | --- | --- | --- |
SQ SQUELCLH LEVEL
|     | 1 2 | 3   | 4 5   | 6   | 7 8 | 9 10 |               |     |     |     |     |
| --- | --- | --- | ----- | --- | --- | ---- | ------------- | --- | --- | --- | --- |
| Set |     |     |       |     |     |      | P1  0: Fixed  |     |     |     |     |
|     | S Q | P1  | P2 P2 | P2  | ;   |      | P2  000 - 100 |     |     |     |     |
|     | 1 2 | 3   | 4 5   | 6   | 7 8 | 9 10 |               |     |     |     |     |
Read
|     | S Q | P1  | ;   |     |     |      |     |     |     |     |     |
| --- | --- | --- | --- | --- | --- | ---- | --- | --- | --- | --- | --- |
|     | 1 2 | 3   | 4 5 | 6   | 7 8 | 9 10 |     |     |     |     |     |
Answer
|     | S Q | P1  | P2 P2 | P2  | ;   |     |     |     |     |     |     |
| --- | --- | --- | ----- | --- | --- | --- | --- | --- | --- | --- | --- |
ST SPLIT
|     | 1 2 | 3   | 4 5 | 6   | 7 8 | 9 10 |                    |     |     |     |     |
| --- | --- | --- | --- | --- | --- | ---- | ------------------ | --- | --- | --- | --- |
| Set |     |     |     |     |     |      | P1  0: SPLIT “OFF” |     |     |     |     |
|     | S T | P1  | ;   |     |     |      |   1: SPLIT “ON”    |     |     |     |     |
  2: SPLIT “ON” + 5 kHz Up
|     | 1 2 | 3   | 4 5 | 6   | 7 8 | 9 10 |     |     |     |     |     |
| --- | --- | --- | --- | --- | --- | ---- | --- | --- | --- | --- | --- |
Read
|     | S T | ;   |     |     |     |      |     |     |     |     |     |
| --- | --- | --- | --- | --- | --- | ---- | --- | --- | --- | --- | --- |
|     | 1 2 | 3   | 4 5 | 6   | 7 8 | 9 10 |     |     |     |     |     |
Answer
|     | S T | P1  | ;   |     |     |     |     |     |     |     |     |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
SV SWAP VFO
|     | 1 2 | 3   | 4 5 | 6   | 7 8 | 9 10 |                                                      |     |     |     |     |
| --- | --- | --- | --- | --- | --- | ---- | ---------------------------------------------------- | --- | --- | --- | --- |
| Set |     |     |     |     |     |      | Exchanges the MAIN band and SUB band frequency data. |     |     |     |     |
;
|     | S V |     |     |     |     |      |     |     |     |     |     |
| --- | --- | --- | --- | --- | --- | ---- | --- | --- | --- | --- | --- |
|     | 1 2 | 3   | 4 5 | 6   | 7 8 | 9 10 |     |     |     |     |     |
Read
|     | 1 2 | 3   | 4 5 | 6   | 7 8 | 9 10 |     |     |     |     |     |
| --- | --- | --- | --- | --- | --- | ---- | --- | --- | --- | --- | --- |
Answer
SY SYNC
| Set | 1 2 | 3   | 4 5 | 6   | 7 8 | 9 10 | P1  0: SYNC “OFF” |     |     |     |     |
| --- | --- | --- | --- | --- | --- | ---- | ----------------- | --- | --- | --- | --- |
|     | S Y | P1  | ;   |     |     |      |   1: SYNC “ON”    |     |     |     |     |
  2: SYNC “ON” + Copy (Frequency, Mode)
|     | 1 2 | 3   | 4 5 | 6   | 7 8 | 9 10 |     |     |     |     |     |
| --- | --- | --- | --- | --- | --- | ---- | --- | --- | --- | --- | --- |
Read
|     | S Y | ;   |     |     |     |      |     |     |     |     |     |
| --- | --- | --- | --- | --- | --- | ---- | --- | --- | --- | --- | --- |
|     | 1 2 | 3   | 4 5 | 6   | 7 8 | 9 10 |     |     |     |     |     |
Answer
|     | S Y | P1  | ;   |     |     |     |     |     |     |     |     |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
19

CAT (Computer Aided Transceiver) Operation
TX TX SET
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10 P1  0: RADIO TX “OFF”  | CAT TX “OFF” |
| --- | --- | ----- | ------- | ------------------------- | ------------ |
Set
|     | T X P1 | ;   |     |   1: RADIO TX “OFF”  | CAT TX “ON” |
| --- | ------ | --- | --- | -------------------- | ----------- |
1 2 3 4 5 6 7 8 9 10   2: RADIO TX “ON”  CAT TX “OFF” (Answer)
Read
|     | T X | ;     |         |     |     |
| --- | --- | ----- | ------- | --- | --- |
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10  |     |
Answer
|     | T X P1 | ;   |     |     |     |
| --- | ------ | --- | --- | --- | --- |
UL PLL UNLOCK STATUS
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10 P1  0: PLL “Lock” |     |
| --- | --- | ----- | ------- | -------------------- | --- |
Set
  1: PLL “Unlock”
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10  |     |
| --- | --- | ----- | ------- | --- | --- |
Read
|     | U L | ;     |         |     |     |
| --- | --- | ----- | ------- | --- | --- |
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10  |     |
Answer
|     | U L P1 | ;   |     |     |     |
| --- | ------ | --- | --- | --- | --- |
UP MIC UP
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10  |     |
| --- | --- | ----- | ------- | --- | --- |
Set
|     | U P | ;     |         |     |     |
| --- | --- | ----- | ------- | --- | --- |
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10  |     |
Read
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10  |     |
| --- | --- | ----- | ------- | --- | --- |
Answer
VD VOX DELAY TIME / DATA VOX DELAY TIME
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10 P1  0030 - 3000 msec (10 msec multiples) |     |
| --- | --- | ----- | ------- | ------------------------------------------- | --- |
Set
V D P1 P1 P1 P1 ; VD command has different parameters to be changed according to the setting of Menu
item	[OPERATION	SETTING]	?	[TX	GENERAL]	?	[VOX	SELECT].
| Read | 1 2 | 3 4 5 | 6 7 8 9 | 10  |     |
| ---- | --- | ----- | ------- | --- | --- |
“MIC”:  VOX DELAY
|     | V D | ;   |     |     |     |
| --- | --- | --- | --- | --- | --- |
“DATA”: DATA VOX DELAY
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10  |     |
| --- | --- | ----- | ------- | --- | --- |
Answer
|     | V D P1 | P1 P1 P1 | ;   |     |     |
| --- | ------ | -------- | --- | --- | --- |
VG VOX GAIN
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10 P1  000 - 100 |     |
| --- | --- | ----- | ------- | ---------------- | --- |
Set
|     | V G P1 | P1 P1 | ;       |     |     |
| --- | ------ | ----- | ------- | --- | --- |
|     | 1 2    | 3 4 5 | 6 7 8 9 | 10  |     |
Read
|     | V G | ;     |         |     |     |
| --- | --- | ----- | ------- | --- | --- |
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10  |     |
Answer
|     | V G P1 | P1 P1 | ;   |     |     |
| --- | ------ | ----- | --- | --- | --- |
VM MAIN BAND TO MEMORY CHANNEL
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10  |     |
| --- | --- | ----- | ------- | --- | --- |
Set
|     | V M | ;     | ;       |     |     |
| --- | --- | ----- | ------- | --- | --- |
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10  |     |
Read
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10  |     |
| --- | --- | ----- | ------- | --- | --- |
Answer
VS VFO SELECT
|     | 1 2    | 3 4 5 | 6 7 8 9 | 10                         |     |
| --- | ------ | ----- | ------- | -------------------------- | --- |
| Set |        |       |         | P1  0: MAIN Band Operation |     |
|     | V S P1 | ;     |         |   1: Sub Band Operation    |     |
|     | 1 2    | 3 4 5 | 6 7 8 9 | 10                         |     |
Read
|     | V S | ;     |         |     |     |
| --- | --- | ----- | ------- | --- | --- |
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10  |     |
Answer
|     | V S P1 | ;   |     |     |     |
| --- | ------ | --- | --- | --- | --- |
VT VCT (VC TUNE)
|      | 1 2    | 3 4 5    | 6 7 8 9 | 10 P1  0: MAIN Band  | P4  0 ~ 9                      |
| ---- | ------ | -------- | ------- | -------------------- | ------------------------------ |
| Set  |        |          |         |   1: SUB Band        | P5  0 ~ 255 (VCT Meter)        |
|      | V T P1 | P2 P3 P4 | ;       |                      |                                |
|      |        |          |         | P2  0: OFF           | P6  0: VC TUNE (not installed) |
|      | 1 2    | 3 4 5    | 6 7 8 9 | 10                   |                                |
| Read |        |          |         |   1: ON              |   1: VC TUNE                   |
|      | V T P1 | ;        |         |                      |                                |
  2: Default
|        | 1 2    | 3 4 5    | 6 7 8 9 | 10 P3  + |     |
| ------ | ------ | -------- | ------- | -------- | --- |
| Answer |        |          |         |   -      |     |
|        | V T P1 | P2 P5 P5 | P5 P6 ; |          |     |
20

CAT (Computer Aided Transceiver) Operation
VX VOX STATUS
| 1 2 | 3 4 5 | 6 7 8 9 | 10 P1  0: VOX “OFF” |
| --- | ----- | ------- | ------------------- |
Set
| V X P1 | ;     | ;       |   1: VOX “ON” |
| ------ | ----- | ------- | ------------- |
| 1 2    | 3 4 5 | 6 7 8 9 | 10            |
Read
V X ;
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
Answer
| V X P1 | ;   |     |     |
| ------ | --- | --- | --- |
XT TX CLAR
| 1 2 | 3 4 5 | 6 7 8 9 | 10 P1  0: TX CLAR “OFF” |
| --- | ----- | ------- | ----------------------- |
Set
| X T P1 | ;     | ;       |   1: TX CLAR “ON” |
| ------ | ----- | ------- | ----------------- |
| 1 2    | 3 4 5 | 6 7 8 9 | 10                |
Read
X T ;
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
Answer
| X T P1 | ;   |     |     |
| ------ | --- | --- | --- |
ZI ZERO IN
| 1 2 | 3 4 5 | 6 7 8 9 | 10 (CW AUTO ZERO IN Function) |
| --- | ----- | ------- | ----------------------------- |
Set
| Z I | ;     | ;       |     |
| --- | ----- | ------- | --- |
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
Read
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
Answer
21

Copyright 2019
YAESU MUSEN CO., LTD.
All rights reserved.
No portion of this manual ma y be
reproduced without the permissio n of
YAESU MUSEN CO., LTD.
YAESU MUSEN CO., LTD.
Tennozu Parkside Building
2-5-8 Higashi-Shinagawa, Shinagawa-ku, Tokyo 140-0002 Japan
YAESU USA
6125 Phyllis Drive, Cypress, CA 90630, U.S.A.
YAESU UK
Unit 12, Sun Valley Business Park, Winnall Close
Winchester, Hampshire, SO23 0LB, U.K. 1904-A
