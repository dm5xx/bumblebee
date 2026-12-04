PC CONTROL COMMAND
REFERENCE FOR THE
TS-990S TRANSCEIVER
© March/29/2013

PC CONTROL COMMAND REFERENCE GUIDE
ABOUT THIS REFERENCE GUIDE COM/ USB-B (VIRTUAL COM) CONNECTOR
All descriptions in this reference guide are for the
Entry Specifications
user’s convenience. JVC Kenwood Corporation
Protocol UART (RS-232C)
does not support nor warrant the applicability of this
documentation in any way. Baud Rate Selectable from 4800/ 9600/ 19200/ 38400/
57600/ 115200 bps
CONNECTING TO A PC Start Bit 1
Data Bit 8
You can connect the TS-590S transceiver to a PC
Stop Bit 1 (2 is available only when using 4800 bps)
COM port using a RS-232C connector, to a USB port
using a USB 2.0 (AB type) cable, or to a LAN port Parity Bit None
Flow Control Hardware flow control is possible
Through the transceiver menu, select a baud rate for
communications between the PC and the transceiver.
LAN CONNECTOR
? Using a RS-232C Straight Cable
Entry Specifications
Directly connect the RS-232C straight cable
Protocol TCP/IP
between the COM port of the PC and the COM
Character Encoding Mode UTF-16
terminal of the transceiver.
CHARACTER CODING
? Using a USB Cable
When using a USB cable, you must first pre- Character coding is based on the ASCII code.
install a virtual COM port driver on the PC. Then, However, the letters assigned to 80h ~ FFh are
connect the USB cable A connector to the USB replaced as follows by Menu 9-01 (Keyboard
port of the PC and the B connector the USB Language):
terminal of the transceiver.
Menu 9-01 Setting Character Coding
Note: No warranty for the operation is granted when
connecting through a USB hub. Japanese ISO-2022-JP
Other than Japanese ISO-8859-1
? Using a LAN Cable
AI (AUTO INFORMATION) FUNCTION
When connecting the TS-990S and a PC using
a hub, connect them with a straight LAN cable. The AI (Auto Information) function automatically
When connecting the TS-990S directly to a PC, outputs contents of commands whenever various
connect them with a cross LAN cable. states of the transceiver changes.
LAN COMMUNICATION PROCEDURES For example, the frequency information of the main
band is automatically output to the PC with the FA
1 Through the LAN menu of the transceiver, set command when you change the operating frequency
the various IP addresses and your user ID and of the main band. It is not necessary to first send a
password. read command from the PC. Besides the frequency
of the main band, almost all changes of state of
2 Set the TCP/IP using the PC.
the transceiver are automatically output with each
3 Send the ##CN command from the PC to connect command.
with the transceiver.
Using this function, you can see the state of the
4 When a connection response comes from the transceiver on a PC in real time. This is useful
transceiver, send the ##ID command to transmit when making an application using log management
your user ID and password. software.
5 If the transmitted ID and password are Turn this function on using the AI command (the initial
authenticated with those set up in the transceiver, state is OFF).
the connection is completed.
Note: If there are no communications for 10 seconds, the TCP/
IP connection with the transceiver is terminated.
– 1 –

PC CONTROL COMMAND REFERENCE GUIDE
CONTROL OPERATION COMPUTER CONTROL COMMANDS
Most computers handle data in the form of “bits” and Note: PC control commands will not be available when “MSQ/
PKS Pin Assignment (COM Connector)” from the Advanced
“bytes”. A bit is the smallest piece of information a
Menu is set to “On”.
computer can handle. A byte is composed of eight
bits. This is the most convenient form for most A computer control command is composed of a
computer data. This data may be sent in the form 2-letter alphabetical command-name, a set of
of either serial or parallel data strings. The parallel parameters, and the terminator that signals the end of
method is faster but more complicated, while the the command.
serial method is slower and requires less complicated
Example: Command to set the Main Band VFO to 7 MHz
equipment. The serial form is, therefore, a less
expensive alternative.
Serial data transmission uses time-division methods FA 00007000000 ;
over a single line. Using a single line also offers the
advantage of reducing the number of errors due to Terminator
line noise. Parameters
Theoretically, only three lines are required to control
the transceiver via the computer: Alphabetical command
• Transmit data
Commands can be classified as shown below:
• Receive data
Set command
• Ground
(sets a particular
However, from a practical standpoint, it is also Input command condition)
necessary to incorporate some means of controlling (input to the
when this data transfer will occur. The computer and transceiver)
Read command
transceiver cannot be allowed to send data at the
Computer
(reads an answer)
same time! The required control is achieved by using
control
the RTS and CTS lines.
commands
Output command Answer command
For example, the transceiver is placed into the
(from the (transmits a
transmit mode whenever the character string “TX;”
is sent from the computer. The character string transceiver) condition)
“TX;” is called a computer control command; it tells
For example, note the following in the case of the above
the transceiver what to do. There are numerous
FA command (Frequency of the Main Band VFO):
commands available for control of the transceiver.
These commands may be incorporated into a • To set the frequency to 7 MHz, the following
computer program written in any high level language. command is sent from the computer to the
Programming methods vary from computer to transceiver:
computer; refer to the instruction manuals provided “FA00007000000;” (Set command)
with the terminal program and computer.
• To read the frequency of VFO A, the following
command is sent from the computer to the
transceiver:
“FA;” (Read command)
• When the Read command above has been
sent, the following command is returned to the
computer:
“FA00007000000;” (Answer command)
Note:
? Do not use the control characters 00 to 1Fh since they are
either ignored or cause a “?” answer.
? Program execution may be delayed while turning the Tuning
control rapidly.
? Receive data is not processed if the frequency is entered
from the keypad.
? When Power-Saving Mode is ON, you cannot start up the
transceiver using a PC command.
? When a PC command is used, the timer for the Automatic
Power Off is reset.
? When a PC command is used, the timer for the Screen
Saver is reset.
– 2 –

PC Control Command referenCe guide
? Command ? Terminator
A command consists of 2 characters. You may To signal the end of a command, it is necessary to
use either lower or upper case characters. The use a semicolon (;). The digit where this special
commands available for this transceiver are listed character must appear differs depending on the
in the PC Control Command Tables, beginning on command used.
page 4.
? Error Messages
? Parameters
In addition to the Answer command, the
Parameters are used to specify information transceiver can send the error messages listed
necessary to implement the desired command. below.
The parameters to be used for each command are
predetermined. The number of digits assigned
to each parameter is also predetermined. Refer Error
Reason for Error
to the PC Control Command Tables {page 4} to Message
configure the appropriate parameters.
• Command syntax was incorrect.
When configuring parameters, be sure not to make
• Command was not executed
the following mistakes.
due to the current status of the
Correct parameter example: “IS+1000;” transceiver (even though the
?;
command syntax was correct).
IS1000; Not enough parameters specified
(No direction given for the IF shift) Note: Occasionally, this message may not
appear due to microprocessor transients in
IS+100; Not enough digits the transceiver.
(Only three frequency digits given)
A communication error occurred, such
IS_+_1000; Unnecessary characters (spaces)
E; as an overrun or framing error during
between parameters
a serial data transmission.
IS+10000; Too many digits Receive data was sent but processing
O;
(Five frequency digits given) was not completed.
– 3 –

PC Control Command referenCe guide
PC CONTROL COMMAND TABLES
AC
| Antenna Tuner |     |     | Parameters: |
| ------------- | --- | --- | ----------- |
P1
| 1 2    | 3 4 5 6 | 7 8 9 | 10   0:  RX-AT THRU |
| ------ | ------- | ----- | ------------------- |
| Set    |         |       |   1:  RX-AT IN      |
| A C P1 | P2 P3 ; |       |                     |
(This parameter is invalid during the Setting command. Always
enter 1.)
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
P2
Read
| A C | ;   |     |   0:  TX-AT THRU |
| --- | --- | --- | ---------------- |
  1:  TX-AT IN
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
P3
Answer
| A C P1 | P2 P3 ; |     |   0:  Stop Tuning/ Tuning is inactive |
| ------ | ------- | --- | ------------------------------------- |
  1:  Start Tuning/ Tuning is active
•  The RX AT circuit sets when the EX command is received.
•  To begin tuning, use command “AC111;”.
| AG AF Control |     |     | Parameters: |
| ------------- | --- | --- | ----------- |
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10   0:  Main Band |
| --- | ------- | ----- | ------------------ |
Set
  1:  Sub Band
| A G P1 | P2 P2 P2 | ;   | P2  |
| ------ | -------- | --- | --- |
  000 ~ 255
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
Read
| A G P1 | ;       |       |     |
| ------ | ------- | ----- | --- |
| 1 2    | 3 4 5 6 | 7 8 9 | 10  |
Answer
| A G P1 | P2 P2 P2 | ;   |     |
| ------ | -------- | --- | --- |

AI
| Auto Information |     |     | Parameters: |
| ---------------- | --- | --- | ----------- |
P1
| 1 2    | 3 4 5 6 | 7 8 9 | 10   0:  AI OFF |
| ------ | ------- | ----- | --------------- |
| Set    |         |       |   1:  Not used  |
| A I P1 | ;       |       |                 |
  2:  AI ON
| 1 2 | 3 4 5 6 | 7 8 9 | 10   3:  Not used |
| --- | ------- | ----- | ----------------- |
Read
| A I | ;   |     |     |
| --- | --- | --- | --- |
•  When AI is ON, the respective response command is sent
when the parameter is changed by the command with the
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
response command.
Answer
A I P1 ; •  AI turns OFF when the transceiver power is turned OFF.

| AM  |     |     | Parameters: |
| --- | --- | --- | ----------- |
Auto Mode
P1
| 1 2    | 3 4 5 6 | 7 8 9 | 10   0:  AM OFF |
| ------ | ------- | ----- | --------------- |
| Set    |         |       |   1:  AM ON     |
| A M P1 | ;       |       |                 |
| 1 2    | 3 4 5 6 | 7 8 9 | 10              |
Read
| A M | ;       |       |     |
| --- | ------- | ----- | --- |
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
Answer
| A M P1 | ;   |     |     |
| ------ | --- | --- | --- |
– 4 –

PC Control Command referenCe guide
AN0
| Antenna Selection |     |     | Parameters: |
| ----------------- | --- | --- | ----------- |
P1
| 1 2   | 3 4 5    | 6 7 8 | 9 10   0:  Main Band |
| ----- | -------- | ----- | -------------------- |
| Set   |          |       |   1:  Sub Band       |
| A N 0 | P1 P2 P3 | P4 ;  |                      |
P2
| 1 2   | 3 4 5 | 6 7 8 | 9 10   1:  ANT1 |
| ----- | ----- | ----- | --------------- |
| Read  |       |       |   2:  ANT2      |
| A N 0 | ;     |       |   3:  ANT3      |
  4:  ANT4
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
  9:  No change (setting command only)
Answer
| A N 0 | P1 P2 P3 | P4 ; | P3  |
| ----- | -------- | ---- | --- |
  0:  RX ANT is not used
  1:  RX ANT is used
  9:  No change (setting command only)
P4
  0:  Drive Out OFF
  1:  Drive Out ON
  9:  No change (setting command only)
•  When setting the command, enter only the parameters you are
changing.  For parameters you are not changing, enter “9”.
•  For a response command, parameter P2, P3, and P4 cannot
be “9”.
AN1 Parameters:
Antenna Name
P1
| 1 2 | 3 4 5 | 6 7 8 | 9 10   1 ~ 4:  Antenna Number |
| --- | ----- | ----- | ----------------------------- |
P2
| A N 1 | P1 P2 P3 | P3 P3 P3 | P3  |
| ----- | -------- | -------- | --- |
  Always a space
Set
| 11 12 13 | 14 15 16 | 17 18 19 | 20 P3 |
| -------- | -------- | -------- | ----- |
  String of alphanumeric characters for the Antenna Name
| ;   |       |       |   (up to 5 characters) |
| --- | ----- | ----- | ---------------------- |
| 1 2 | 3 4 5 | 6 7 8 | 9 10                   |
Read
| A N 1 | P1 ;     |          |      |
| ----- | -------- | -------- | ---- |
| 1 2   | 3 4 5    | 6 7 8    | 9 10 |
| A N 1 | P1 P2 P3 | P3 P3 P3 | P3   |
Answer
| 11 12 13 | 14 15 16 | 17 18 19 | 20  |
| -------- | -------- | -------- | --- |
;
AP0
| Audio Peak Filter |     |     | Parameters: |
| ----------------- | --- | --- | ----------- |
P1
| 1 2   | 3 4 5 | 6 7 8 | 9 10   0:  Main Band |
| ----- | ----- | ----- | -------------------- |
| Set   |       |       |   1:  Sub Band       |
| A P 0 | P1 P2 | ;     |                      |
P2
| 1 2   | 3 4 5 | 6 7 8 | 9 10   1:  APF OFF |
| ----- | ----- | ----- | ------------------ |
| Read  |       |       |   2:  APF ON       |
| A P 0 | P1 ;  |       |                    |
| 1 2   | 3 4 5 | 6 7 8 | 9 10               |
Answer
| A P 0 | P1 P2 | ;   |     |
| ----- | ----- | --- | --- |
AP1
| Audio Peak Filter Shift |     |     | Parameters: |
| ----------------------- | --- | --- | ----------- |
P1
| 1 2   | 3 4 5    | 6 7 8 | 9 10   0:  Main Band |
| ----- | -------- | ----- | -------------------- |
| Set   |          |       |   1:  Sub Band       |
| A P 1 | P1 P2 P2 | ;     |                      |
P2
| 1 2 | 3 4 5 | 6 7 8 | 9 10   00 ~ 80 |
| --- | ----- | ----- | -------------- |
Read (40 is the center (CW pitch frequency). 00 represents a –200 Hz
A P 1 P1 ; shift and 80 represents a +200 Hz shift from center. Each step
represents a 5 Hz shift. Entering a value of 99 results in the initial
| 1 2 | 3 4 5 | 6 7 8 | 9 10 value being entered.) |
| --- | ----- | ----- | -------------------------- |
Answer
| A P 1 | P1 P2 P2 | ;   |     |
| ----- | -------- | --- | --- |
– 5 –

PC Control Command referenCe guide
AP2
| Audio Peak Filter Pass Bandwidth |     |     | Parameters: |
| -------------------------------- | --- | --- | ----------- |
P1
| 1 2   | 3 4 5 | 6 7 8 | 9 10   0:  Main Band |
| ----- | ----- | ----- | -------------------- |
| Set   |       |       |   1:  Sub Band       |
| A P 2 | P1 P2 | ;     |                      |
P2
| 1 2   | 3 4 5 | 6 7 8 | 9 10   0:  NAR |
| ----- | ----- | ----- | -------------- |
| Read  |       |       |   1:  MID      |
| A P 2 | P1 ;  |       |   2:  WIDE     |
(Entering a value of 9 results in the initial value being entered.)
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
Answer
| A P 2 | P1 P2 | ;   |     |
| ----- | ----- | --- | --- |
AS0 Parameters:
Auto Mode Frequency Division Registration
P1
1 2 3 4 5 6 7 8 9 10   11-digit Frequency in Hz (unused digits must be 0)
P2 (Mode (refer to the P2 parameter of the OM command))
| A S 0 | P1 P1 P1 | P1 P1 P1 | P1  |
| ----- | -------- | -------- | --- |
Set
•  You can set a maximum of 32 divisions.
| 11 12 13                                    | 14 15 16 | 17 18 19 | 20          |
| ------------------------------------------- | -------- | -------- | ----------- |
| P1 P1 P1                                    | P1 P2    | ;        |             |
| AS1 Number of Auto Mode Frequency Divisions |          |          | Parameters: |
P1
| 1 2 | 3 4 5 | 6 7 8 | 9 10   01 ~ 32 |
| --- | ----- | ----- | -------------- |
Read
| A S 1 | ;     |       |      |
| ----- | ----- | ----- | ---- |
| 1 2   | 3 4 5 | 6 7 8 | 9 10 |
Answer
| A S 1 | P1 P1 | ;   |     |
| ----- | ----- | --- | --- |
AS2
| Auto Mode Frequency Division Readout |     |     | Parameters: |
| ------------------------------------ | --- | --- | ----------- |
P1
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
  00 ~ 31:  Frequency division number
| Read  |       |     | P2  |
| ----- | ----- | --- | --- |
| A S 2 | P1 P1 | ;   |     |
  11 digit displayed frequency (for example, 14.175 MHz is
| 1 2 | 3 4 5 | 6 7 8 | 9 10   displayed as 00014175000) |
| --- | ----- | ----- | -------------------------------- |
P3 (Mode (refer to the P2 parameter of the OM command))
| A S 2 | P1 P1 P2 | P2 P2 P2 | P2  |
| ----- | -------- | -------- | --- |
Answer •  If the selected frequency division has no information, P2 and
| 11 12 13 | 14 15 16 | 17 18 19 | 20  |
| -------- | -------- | -------- | --- |
P3 are all set to “0”.
P2 P2 P1 P2 P2 P2 P3 ; •  While the Auto Information (AI) function is ON, this command
will not automatically respond.
AS3
| Deleting an Auto Mode Frequency Division |     |     | Parameters: |
| ---------------------------------------- | --- | --- | ----------- |
P1
1 2 3 4 5 6 7 8 9 10   00 ~ 31:  Frequency division number to be deleted
Set
| A S 3 | P1 P1 | ;   |     |
| ----- | ----- | --- | --- |
•  If there is only 1 frequency division available, it cannot be
deleted.
| BC  |     |     | Parameters: |
| --- | --- | --- | ----------- |
Beat Cancel
P1
| 1 2 | 3 4 5 | 6 7 8 | 9 10   0:  Main Band |
| --- | ----- | ----- | -------------------- |
Set
  1:  Sub Band
| B C P1 | P2 ; |     |     |
| ------ | ---- | --- | --- |
P2
  0:  Beat Cancel OFF
| 1 2    | 3 4 5 | 6 7 8 | 9 10                   |
| ------ | ----- | ----- | ---------------------- |
| Read   |       |       |   1:  Beat Cancel 1 ON |
| B C P1 | ;     |       |   2:  Beat Cancel 2 ON |
| 1 2    | 3 4 5 | 6 7 8 | 9 10                   |
Answer
| B C P1 | P2 ; |     |     |
| ------ | ---- | --- | --- |
– 6 –

PC Control Command referenCe guide
BD / BU
| Frequency Band Selection (Setting 1) /   |     |     | Parameters: |
| ---------------------------------------- | --- | --- | ----------- |
| [UP]/[DOWN] Operating (Setting 2)        |     |     | P1          |
  0:  Main Band
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
  1:  Sub Band
Set 1
B D / U P1 P2 P2 ; (This parameter is invalid during the Setting command; the
operating band is always selected. Enter any value.)
| 1 2     | 3 4 5 6 | 7 8 9 | 10 P2 (Band Number) |
| ------- | ------- | ----- | ------------------- |
| Set 2   |         |       |   00:  1.8 MHz band |
| B D / U | ;       |       |                     |
  01:  3.5 MHz band
| 1 2        | 3 4 5 6 | 7 8 9 | 10   02:  7 MHz band |
| ---------- | ------- | ----- | -------------------- |
| Read       |         |       |   03:  10 MHz band   |
| B D / U P1 | ;       |       |   04:  14 MHz band   |
  05:  18 MHz band
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
  06:  21 MHz band
Answer
| B D / U P1 | P3 ; |     |   07:  24 MHz band |
| ---------- | ---- | --- | ------------------ |
  08:  28 MHz band
  09:  50 MHz band
  10:  GEN1
  11:  GEN2
P3
  1 ~ 5:  Band memory number
(0 is returned when the frequency range does not support the
band memory.)
•  When changing the band memory of the same frequency
band, appoint the same band direct number for the setting 1
command.
•  Using BU; as the setting 2 command performs the same
operation as pressing [UP], and using BD; as the setting 2
command performs the same operation as pressing [DOWN].
•  When the AI function automatically responds, the BU;
command responds.
BI
| Break-in |     |     | Parameters: |
| -------- | --- | --- | ----------- |
P1
| 1 2    | 3 4 5 6 | 7 8 9 | 10   0:  Break-in Off |
| ------ | ------- | ----- | --------------------- |
| Set    |         |       |   1:  Semi Break-in   |
| B I P1 | ;       |       |                       |
  2:  Full Break-in
| 1 2  | 3 4 5 6 | 7 8 9 | 10                                            |
| ---- | ------- | ----- | --------------------------------------------- |
| Read |         |       | •  Settings can only be performed in CW mode. |
| B I  | ;       |       |                                               |
•  “0” is returned when reading in any mode other than CW mode.
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
Answer
| B I P1 | ;   |     |             |
| ------ | --- | --- | ----------- |
| BP     |     |     | Parameters: |
Notch Control
P1
| 1 2    | 3 4 5 6  | 7 8 9 | 10   0:  Main Band |
| ------ | -------- | ----- | ------------------ |
| Set    |          |       |   1:  Sub Band     |
| B P P1 | P2 P2 P2 | ;     |                    |
P2
| 1 2 | 3 4 5 6 | 7 8 9 | 10   000 (minimum) ~ 127 (maximum) |
| --- | ------- | ----- | ---------------------------------- |
Read (Turning the Notch knob fully to the left selects 000 and turning it
| B P | ;       |       | fully to the right selects 127.) |
| --- | ------- | ----- | -------------------------------- |
| 1 2 | 3 4 5 6 | 7 8 9 | 10                               |
•  When manual notch function is ON, the Notch knob reflects
the notch frequency. When the band eliminator function is ON,
Answer
B P P1 P2 P2 P2 ; the Notch knob reflects the center frequency of the elimnated
band.
BS0
| Scope Image ON/OFF |     |     | Parameters: |
| ------------------ | --- | --- | ----------- |
P1
| 1 2   | 3 4 5 6 | 7 8 9 | 10   0:  Scope Display OFF |
| ----- | ------- | ----- | -------------------------- |
| Set   |         |       |   1:  Scope Display ON     |
| B S 0 | P1 ;    |       |                            |
1 2 3 4 5 6 7 8 9 10 •  In some cases, the scope image may be used by another
display, but the response will remain the same.
Read
| B S 0 | ;       |       |     |
| ----- | ------- | ----- | --- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10  |
Answer
| B S 0 | P1 ; |     |     |
| ----- | ---- | --- | --- |
– 7 –

PC Control Command referenCe guide
BS1
| Scope Image Type |     |     | Parameters: |
| ---------------- | --- | --- | ----------- |
P1
| 1 2   | 3 4 5 | 6 7 8 | 9 10   0:  Bandscope           |
| ----- | ----- | ----- | ------------------------------ |
| Set   |       |       |   1:  Bandscope with Waterfall |
| B S 1 | P1 ;  |       |                                |
  2:  Audio Scope
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
Read •  There are times when the transceiver screen display cannot
B S 1 ; be changed (corresponding to the operating conditions of the
[SCP] key).
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
•  In some cases, the scope display may be temporarily
Answer displaying a different screen. However, the response does not
| B S 1 | P1 ; |     |     |
| ----- | ---- | --- | --- |
change, even in that case.
| BS2 Bandscope Object |     |     | Parameters: |
| -------------------- | --- | --- | ----------- |
P1
| 1 2 | 3 4 5 | 6 7 8 | 9 10   0:  Main Band |
| --- | ----- | ----- | -------------------- |
Set
| B S 2 | P1 ;  |       |   1:  Sub Band |
| ----- | ----- | ----- | -------------- |
| 1 2   | 3 4 5 | 6 7 8 | 9 10           |
Read
| B S 2 | ;     |       |      |
| ----- | ----- | ----- | ---- |
| 1 2   | 3 4 5 | 6 7 8 | 9 10 |
Answer
| B S 2 | P1 ; |     |     |
| ----- | ---- | --- | --- |
BS3
| Bandscope Operation Mode |     |     | Parameters: |
| ------------------------ | --- | --- | ----------- |
P1
| 1 2   | 3 4 5 | 6 7 8 | 9 10   0:  Center Mode |
| ----- | ----- | ----- | ---------------------- |
| Set   |       |       |   1:  Fixed Mode       |
| B S 3 | P1 ;  |       |                        |
  2:  Keeping the scope range from Center mode to Fix mode
| 1 2 | 3 4 5 | 6 7 8 | 9 10   (Setting command only) |
| --- | ----- | ----- | ----------------------------- |
Read
| B S 3 | ;     |       |      |
| ----- | ----- | ----- | ---- |
| 1 2   | 3 4 5 | 6 7 8 | 9 10 |
Answer
| B S 3 | P1 ; |     |             |
| ----- | ---- | --- | ----------- |
| BS4   |      |     | Parameters: |
Bandscope Span (Center Mode)
P1
| 1 2   | 3 4 5 | 6 7 8 | 9 10   0:  ±2.5 kHz |
| ----- | ----- | ----- | ------------------- |
| Set   |       |       |   1:  ±5 kHz        |
| B S 4 | P1 ;  |       |                     |
  2:  ±10 kHz
  3:  ±25 kHz
| 1 2   | 3 4 5 | 6 7 8 | 9 10           |
| ----- | ----- | ----- | -------------- |
| Read  |       |       |   4:  ±50 kHz  |
| B S 4 | ;     |       |   5:  ±100 kHz |
  6:  ±250 kHz
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
Answer (Entering a value of 9 results in the initial value being entered.)
| B S 4 | P1 ; |     |     |
| ----- | ---- | --- | --- |
BS5
| Bandscope Lower/Upper Frequency Limit (Fixed Mode) |     |     | Parameters: |
| -------------------------------------------------- | --- | --- | ----------- |
P1 (Lower Limit Frequency)
1 2 3 4 5 6 7 8 9 10   8 digit frequency in Hz (unused digits must be 0)
| Read  |     |     | P2 (Upper Limit Frequency) |
| ----- | --- | --- | -------------------------- |
| B S 5 | ;   |     |                            |
  8 digit frequency in Hz (unused digits must be 0)
| 1 2   | 3 4 5    | 6 7 8    | 9 10 |
| ----- | -------- | -------- | ---- |
| B S 5 | P1 P1 P1 | P1 P1 P1 | P1   |
Answer
| 11 12 13 | 14 15 16 | 17 18 19 | 20  |
| -------- | -------- | -------- | --- |
| P1 P2 P2 | P2 P2 P2 | P2 P2 P2 | ;   |
BS6
| Bandscope Display Pause |     |     | Parameters: |
| ----------------------- | --- | --- | ----------- |
P1
| 1 2   | 3 4 5 | 6 7 8 | 9 10   0:  Pause OFF |
| ----- | ----- | ----- | -------------------- |
| Set   |       |       |   1:  Pause ON       |
| B S 6 | P1 ;  |       |                      |
| 1 2   | 3 4 5 | 6 7 8 | 9 10                 |
Read
| B S 6 | ;     |       |      |
| ----- | ----- | ----- | ---- |
| 1 2   | 3 4 5 | 6 7 8 | 9 10 |
Answer
| B S 6 | P1 ; |     |     |
| ----- | ---- | --- | --- |
– 8 –

PC Control Command referenCe guide
BS7
| Bandscope Marker |     |     | Parameters: |
| ---------------- | --- | --- | ----------- |
P1
1 2 3 4 5 6 7 8 9 10   0:  Scope object receive frequency only
Set   1:  Scope object receive frequency and non-scope object
| B S 7 | P1 ; |     |     |
| ----- | ---- | --- | --- |
  receive frequency
1 2 3 4 5 6 7 8 9 10   2:  Scope object receive and transmit frequency
  3:  Scope object receive frequency and non-scope object
Read
| B S 7 | ;       |       |   receive and transmit frequency |
| ----- | ------- | ----- | -------------------------------- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10                               |
Answer
| B S 7 | P1 ; |     |     |
| ----- | ---- | --- | --- |
BS8 Parameters:
Bandscope Attenuator
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10   0:  OFF |
| --- | ------- | ----- | ------------ |
Set
  1:  10 dB
| B S 8 | P1 ; |     |     |
| ----- | ---- | --- | --- |
  2:  20 dB
  3:  30 dB
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
Read
| B S 8 | ;       |       |     |
| ----- | ------- | ----- | --- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10  |
Answer
| B S 8 | P1 ; |     |     |
| ----- | ---- | --- | --- |
BS9
| Bandscope Max Hold |     |     | Parameters: |
| ------------------ | --- | --- | ----------- |
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
  0:  OFF
| Set   |         |       |   1:  ON |
| ----- | ------- | ----- | -------- |
| B S 9 | P1 ;    |       |          |
| 1 2   | 3 4 5 6 | 7 8 9 | 10       |
Read
| B S 9 | ;       |       |     |
| ----- | ------- | ----- | --- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10  |
Answer
| B S 9 | P1 ; |     |     |
| ----- | ---- | --- | --- |
BSA
| Bandscope Display Averaging |     |     | Parameters: |
| --------------------------- | --- | --- | ----------- |
P1
| 1 2   | 3 4 5 6 | 7 8 9 | 10   0:  OFF  |
| ----- | ------- | ----- | ------------- |
| Set   |         |       |   1:  Level 1 |
| B S A | P1 ;    |       |               |
  2:  Level 2
| 1 2 | 3 4 5 6 | 7 8 9 | 10   3:  Level 3 |
| --- | ------- | ----- | ---------------- |
Read
| B S A | ;       |       |     |
| ----- | ------- | ----- | --- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10  |
Answer
| B S A | P1 ; |     |     |
| ----- | ---- | --- | --- |
BSB Parameters:
Bandscope With Waterfall Display Speed
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10   1 ~ 3 |
| --- | ------- | ----- | ---------- |
Set
| B S B | P1 ;    |       |     |
| ----- | ------- | ----- | --- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10  |
Read
| B S B | ;       |       |     |
| ----- | ------- | ----- | --- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10  |
Answer
| B S B | P1 ; |     |     |
| ----- | ---- | --- | --- |
BSC
| Bandscope Reference Display Level |     |     | Parameters: |
| --------------------------------- | --- | --- | ----------- |
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
  000 ~ 080
| Set   |          |     | (000 represents –20 dB, 040 represents 0 dB, and 080  |
| ----- | -------- | --- | ----------------------------------------------------- |
| B S C | P1 P1 P1 | ;   |                                                       |
represents +20 dB. Each step represents 0.5 dB.)
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
Read
| B S C | ;       |       |     |
| ----- | ------- | ----- | --- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10  |
Answer
| B S C | P1 P1 P1 | ;   |     |
| ----- | -------- | --- | --- |
– 9 –

PC Control Command referenCe guide
BSD
| Bandscope Waterfall Display Clear |     |     | Parameters: |
| --------------------------------- | --- | --- | ----------- |
No parameters are used with this command.
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
Set •  When the AI function is ON, the waterfall display clear timing is
| B S D | ;   |     |     |
| ----- | --- | --- | --- |
returned as a response.
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
Answer
| B S D                                                          | ;       |       |                                           |
| -------------------------------------------------------------- | ------- | ----- | ----------------------------------------- |
| BSE Bandscope Range Shift (Marker is moved to the center zone  |         |       | Parameters:                               |
| with Fixed mode)                                               |         |       | No parameters are used with this command. |
| 1 2                                                            | 3 4 5 6 | 7 8 9 | 10                                        |
| Set                                                            |         |       | •  Only valid during FIX mode.            |
| B S E                                                          | ;       |       |                                           |
BSF
| Audio Scope Sound Generator Selection |     |     | Parameters: |
| ------------------------------------- | --- | --- | ----------- |
P1
| 1 2   | 3 4 5 6 | 7 8 9 | 10   0:  Main Band Reception Sound |
| ----- | ------- | ----- | ---------------------------------- |
| Set   |         |       |   1:  Sub Band Reception Sound     |
| B S F | P1 ;    |       |                                    |
| 1 2   | 3 4 5 6 | 7 8 9 | 10                                 |
Read
| B S F | ;       |       |     |
| ----- | ------- | ----- | --- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10  |
Answer
| B S F | P1 ; |     |     |
| ----- | ---- | --- | --- |
BSG Parameters:
Audio Scope Antenna
P1
| 1 2   | 3 4 5 6 | 7 8 9 | 10   0:  0 dB |
| ----- | ------- | ----- | ------------- |
| Set   |         |       |   1:  10 dB   |
| B S G | P1 ;    |       |               |
  2:  20 dB
| 1 2 | 3 4 5 6 | 7 8 9 | 10   3:  30 dB |
| --- | ------- | ----- | -------------- |
Read
| B S G | ;       |       |     |
| ----- | ------- | ----- | --- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10  |
Answer
| B S G                              | P1 ; |     |             |
| ---------------------------------- | ---- | --- | ----------- |
| BSH Audio Scope Span (Audio Scope) |      |     | Parameters: |
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10   0:  3 kHz |
| --- | ------- | ----- | -------------- |
Set
| B S H | P1 ;    |       |   1:  8 kHz |
| ----- | ------- | ----- | ----------- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10          |
Read
| B S H | ;       |       |     |
| ----- | ------- | ----- | --- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10  |
Answer
| B S H | P1 ; |     |     |
| ----- | ---- | --- | --- |
BSI
| Oscilloscope Level |     |     | Parameters: |
| ------------------ | --- | --- | ----------- |
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10   0:  0 dB |
| --- | ------- | ----- | ------------- |
| Set |         |       |   1:  -10 dB  |
| B S | I P1 ;  |       |               |
  2:  -20 dB
| 1 2 | 3 4 5 6 | 7 8 9 | 10   3:  -30 dB |
| --- | ------- | ----- | --------------- |
Read
| B S | I ;     |       |     |
| --- | ------- | ----- | --- |
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
Answer
| B S | I P1 ; |     |     |
| --- | ------ | --- | --- |
– 10 –

PC Control Command referenCe guide
BSJ
| Oscilloscope Sweep Time |     |     | Parameters: |
| ----------------------- | --- | --- | ----------- |
P1
| 1 2 3 | 4 5 6 | 7 8 9 | 10   0:  1 ms |
| ----- | ----- | ----- | ------------- |
| Set   |       |       |   1:  3 ms    |
| B S J | P1 ;  |       |               |
  2:  10 ms
| 1 2 3 | 4 5 6 | 7 8 9 | 10   3:  30 ms |
| ----- | ----- | ----- | -------------- |
| Read  |       |       |   4:  100 ms   |
| B S J | ;     |       |   5:  300 ms   |
| 1 2 3 | 4 5 6 | 7 8 9 | 10             |
Answer
| B S J | P1 ; |     |             |
| ----- | ---- | --- | ----------- |
| BY    |      |     | Parameters: |
BUSY LED Status
P1 (Main Band)
| 1 2 3 | 4 5 6 | 7 8 | 9 10   0:  BUSY LED Off |
| ----- | ----- | --- | ----------------------- |
| Read  |       |     |   1:  BUSY LED lit      |
| B Y ; |       |     |                         |
P2 (Sub Band)
  0:  BUSY LED Off
| 1 2 3 | 4 5 6 | 7 8 | 9 10 |
| ----- | ----- | --- | ---- |
  1:  BUSY LED lit
Answer
| B Y P1 | P2 ; |     |             |
| ------ | ---- | --- | ----------- |
| CA     |      |     | Parameters: |
CW Auto Tune
P1
| 1 2 3 | 4 5 6 | 7 8 9 | 10   0:  Main Band |
| ----- | ----- | ----- | ------------------ |
Set
  1:  Sub Band
| C A P1 | P2 ; |     |     |
| ------ | ---- | --- | --- |
P2
  0:  Pauses CW Auto Tune/ Inactive
| 1 2 3  | 4 5 6 | 7 8 9 | 10                                |
| ------ | ----- | ----- | --------------------------------- |
| Read   |       |       |   1:  Starts CW Auto Tune/ Active |
| C A P1 | ;     |       |                                   |
| 1 2 3  | 4 5 6 | 7 8 9 | 10                                |
Answer
| C A P1 | P2 ; |     |     |
| ------ | ---- | --- | --- |
CB
| Operating Band |     |     | Parameters: |
| -------------- | --- | --- | ----------- |
P1
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
  0:  Main Band
| Set    |       |       |   1:  Sub Band |
| ------ | ----- | ----- | -------------- |
| C B P1 | ;     |       |                |
| 1 2 3  | 4 5 6 | 7 8 9 | 10             |
Read
| C B ; |       |       |     |
| ----- | ----- | ----- | --- |
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
Answer
| C B P1 | ;   |     |     |
| ------ | --- | --- | --- |
CG
| CAR Control |     |     | Parameters: |
| ----------- | --- | --- | ----------- |
P1
| 1 2 3 | 4 5 6 | 7 8 9 | 10   000 (minimum) ~ 255 (maximum) |
| ----- | ----- | ----- | ---------------------------------- |
Set
| C G P1 | P1 P1 ; |       |     |
| ------ | ------- | ----- | --- |
| 1 2 3  | 4 5 6   | 7 8 9 | 10  |
Read
| C G ; |       |       |     |
| ----- | ----- | ----- | --- |
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
Answer
| C G P1 | P1 P1 ; |     |             |
| ------ | ------- | --- | ----------- |
| CH     |         |     | Parameters: |
MULTI/CH Control
P1
1 2 3 4 5 6 7 8 9 10   0:  Move the MULTI/CH control up for 1 step
Set
  1:  Move the MULTI/CH control down for 1 step
| C H P1 | ;   |     |     |
| ------ | --- | --- | --- |
– 11 –

PC Control Command referenCe guide
CK0
| Clock (Local Clock Date and Time) |     |     | Parameters: |
| --------------------------------- | --- | --- | ----------- |
P1
| 1 2 | 3 4 5 | 6 7 8 | 9 10   12 ~ 99:  Year |
| --- | ----- | ----- | --------------------- |
P2
| C K 0 | P1 P1 P2 | P2 P3 P3 | P4  |
| ----- | -------- | -------- | --- |
  01 ~ 12:  Month
Set
| 11 12 13 | 14 15 16 | 17 18 19 | 20 P3 |
| -------- | -------- | -------- | ----- |
  01 ~ 31:  Day
| P4 P5 P5 | ;   |     | P4  |
| -------- | --- | --- | --- |
  00 ~ 23:  Hour
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
P5
Read
| C K 0 | ;     |       |   00 ~ 59:  Minute |
| ----- | ----- | ----- | ------------------ |
| 1 2   | 3 4 5 | 6 7 8 | 9 10               |
(You cannot use this command to perform the setting while the
automatic retrival setting by the NTP is ON.)
| C K 0 | P1 P1 P2 | P2 P3 P3 | P4  |
| ----- | -------- | -------- | --- |
Answer
| 11 12 13 | 14 15 16 | 17 18 19 | 20  |
| -------- | -------- | -------- | --- |
| P4 P5 P5 | ;        |          |     |
CK1
| Clock (Setting Situation of the Local Clock Date and Time) |     |     | Parameters: |
| ---------------------------------------------------------- | --- | --- | ----------- |
P1
| 1 2   | 3 4 5 | 6 7 8 | 9 10   0:  Not set |
| ----- | ----- | ----- | ------------------ |
| Read  |       |       |   1:  Set          |
| C K 1 | ;     |       |                    |
| 1 2   | 3 4 5 | 6 7 8 | 9 10               |
Answer
| C K 1 | P1 ; |     |     |
| ----- | ---- | --- | --- |
CK2
| Clock (Local Clock Time Zone) |     |     | Parameters: |
| ----------------------------- | --- | --- | ----------- |
P1
| 1 2 | 3 4 5 | 6 7 8 | 9 10   000 ~ 112 |
| --- | ----- | ----- | ---------------- |
Set (Each step represents 15 minutes, where 000 is –14:00, 056 is
| C K 2 | P1 P1 P1 | ;   |     |
| ----- | -------- | --- | --- |
+00:00 and 112 is +14:00)
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
Read
| C K 2 | ;     |       |      |
| ----- | ----- | ----- | ---- |
| 1 2   | 3 4 5 | 6 7 8 | 9 10 |
Answer
| C K 2 | P1 P1 P1 | ;   |             |
| ----- | -------- | --- | ----------- |
| CK3   |          |     | Parameters: |
Clock (Time Zone of 2nd Clock)
P1
| 1 2 | 3 4 5 | 6 7 8 | 9 10   000 ~ 112 |
| --- | ----- | ----- | ---------------- |
Set (Each step represents 15 minutes, where 000 is –14:00, 056 is
| C K 3 | P1 P1 P1 | ;     | +00:00 and 112 is +14:00) |
| ----- | -------- | ----- | ------------------------- |
| 1 2   | 3 4 5    | 6 7 8 | 9 10                      |
Read
| C K 3 | ;     |       |      |
| ----- | ----- | ----- | ---- |
| 1 2   | 3 4 5 | 6 7 8 | 9 10 |
Answer
| C K 3                                             | P1 P1 P1 | ;   |             |
| ------------------------------------------------- | -------- | --- | ----------- |
| CK4 Clock (Identification Character of 2nd Clock) |          |     | Parameters: |
P1
| 1 2 | 3 4 5 | 6 7 8 | 9 10   1 character |
| --- | ----- | ----- | ------------------ |
Set
| C K 4 | P1 ;  |       |      |
| ----- | ----- | ----- | ---- |
| 1 2   | 3 4 5 | 6 7 8 | 9 10 |
Read
| C K 4 | ;     |       |      |
| ----- | ----- | ----- | ---- |
| 1 2   | 3 4 5 | 6 7 8 | 9 10 |
Answer
| C K 4 | P1 ; |     |     |
| ----- | ---- | --- | --- |
– 12 –

PC Control Command referenCe guide
CK5
| Clock (Date Format) |     |     | Parameters: |
| ------------------- | --- | --- | ----------- |
P1
| 1 2   | 3 4 5 | 6 7 8 9 | 10   0:  MM/DD/YY |
| ----- | ----- | ------- | ----------------- |
| Set   |       |         |   1:  DD/MM/YY    |
| C K 5 | P1 ;  |         |                   |
  2:  YY/MM/DD
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
Read
| C K 5 | ;     |         |     |
| ----- | ----- | ------- | --- |
| 1 2   | 3 4 5 | 6 7 8 9 | 10  |
Answer
| C K 5 | P1 ; |     |     |
| ----- | ---- | --- | --- |
CK6 Parameters:
Clock (Automatic Date/Time Retrieval)
P1
| 1 2 | 3 4 5 | 6 7 8 9 | 10   0:  OFF |
| --- | ----- | ------- | ------------ |
Set
  1:  ON
| C K 6 | P1 ; |     |     |
| ----- | ---- | --- | --- |
(You must first set up an NTP server address in order to turn this
| 1 2   | 3 4 5 | 6 7 8 9 | 10            |
| ----- | ----- | ------- | ------------- |
| Read  |       |         | function ON.) |
| C K 6 | ;     |         |               |
| 1 2   | 3 4 5 | 6 7 8 9 | 10            |
Answer
| C K 6 | P1 ; |     |     |
| ----- | ---- | --- | --- |
CK7
| Clock (NTP Server Address) |     |     | Parameters: |
| -------------------------- | --- | --- | ----------- |
P1
| 1 2   | 3 4 5 ~ 55 | 56 57 58 | 59   Always a space |
| ----- | ---------- | -------- | ------------------- |
| Set   |            |          | P2                  |
| C K 7 | P1 P2      | ;        |                     |
  NTP Server Address (up to 50 characters)
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
Read (When the configuration command is sent with P2 being blank,
| C K 7 | ;   |     |     |
| ----- | --- | --- | --- |
the configuration contents of the NTP server address are deleted
and the automatic date/time retrieval is automatically turned
| 1 2 | 3 4 5 ~ 55 | 56 57 58 | 59  |
| --- | ---------- | -------- | --- |
OFF.)
Answer
| C K 7 | P1 P2 | ;   |     |
| ----- | ----- | --- | --- |
CK8
| Clock |     |     | Parameters: |
| ----- | --- | --- | ----------- |
No parameters are used with this command.
| 1 2   | 3 4 5 | 6 7 8 9 | 10                                                 |
| ----- | ----- | ------- | -------------------------------------------------- |
| Set   |       |         | •  The clock is acquisitioned from the NTP server. |
| C K 8 | ;     |         |                                                    |
CM0
| Registration of CW Message (Paddle Input) |     |     | Parameters: |
| ----------------------------------------- | --- | --- | ----------- |
P1
1 2 3 4 5 6 7 8 9 10   0:  Non-operational/ Operation ended • End of standby
| Set   |      |     |   1:  Storing CH1/ Standby |
| ----- | ---- | --- | -------------------------- |
| C M 0 | P1 ; |     |                            |
  2:  Storing CH2/ Standby
| 1 2 | 3 4 5 | 6 7 8 9 | 10   3:  Storing CH3/ Standby |
| --- | ----- | ------- | ----------------------------- |
  4:  Storing CH4/ Standby
Read
| C M 0 | ;   |     |   5:  Storing CH5/ Standby |
| ----- | --- | --- | -------------------------- |
  6:  Storing CH6/ Standby
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
  7:  Storing CH7/ Standby
Answer 1
  8:  Storing CH8/ Standby
| C M 0 | 0 ; |     |     |
| ----- | --- | --- | --- |
P2
  000 ~ 100:  Progress (%)
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
Answer 2 (While waiting for registration, P2 is 000.)
| C M 0 | P1 P2 P2 | P2 ; |     |
| ----- | -------- | ---- | --- |
•  During inoperation, the first response is output. While
registering or during standby, the second response is output.
•  When the “CW Message Entry” menu is set to “Text String”,
you cannot use this command.
– 13 –

PC Control Command referenCe guide
CM1
| Play/Stop the CW Message |     |     | Parameters: |
| ------------------------ | --- | --- | ----------- |
P1
| 1 2   | 3 4 5 | 6 7 8 | 9 10   0:  Non-operational/ Stop Playback |
| ----- | ----- | ----- | ----------------------------------------- |
| Set   |       |       |   1:  Playing/Start CH1                   |
| C M 1 | P1 ;  |       |                                           |
  2:  Playing/Start CH2
| 1 2   | 3 4 5 | 6 7 8 | 9 10   3:  Playing/Start CH3 |
| ----- | ----- | ----- | ---------------------------- |
| Read  |       |       |   4:  Playing/Start CH4      |
| C M 1 | ;     |       |   5:  Playing/Start CH5      |
  6:  Playing/Start CH6
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
  7:  Playing/Start CH7
Answer
| C M 1 | P1 P2 | ;   |   8:  Playing/Start CH8 |
| ----- | ----- | --- | ----------------------- |
P2 (Repeat Playback)
  0:  Non-operational/ During Playback
  1:  Awaiting Repeat Playback (Repeat interval count)
| CM2 |     |     | Parameters: |
| --- | --- | --- | ----------- |
Register Status of CW Message (Paddle Input)
P1
| 1 2   | 3 4 5 | 6 7 8 | 9 10   1 ~ 8:  CW Message Channel |
| ----- | ----- | ----- | --------------------------------- |
| Read  |       |       | P2                                |
| C M 2 | P1 ;  |       |                                   |
  0:  Not Stored
| 1 2 | 3 4 5 | 6 7 8 | 9 10   1:  Stored |
| --- | ----- | ----- | ----------------- |
Answer
C M 2 P1 P2 ; •  When the “CW Message Entry” menu is set to “Text String”,
you cannot use this command.
| CM3 Clear the CW Message (Paddle Input) |     |     | Parameters: |
| --------------------------------------- | --- | --- | ----------- |
P1
| 1 2 | 3 4 5 | 6 7 8 | 9 10   1 ~ 8:  CW Message Channel |
| --- | ----- | ----- | --------------------------------- |
Set
C M 3 P1 ; •  When the AI function is ON, the CM2 command will notify you
when an entry is deleted.
•  When the “CW Message Entry” menu is set to “Text String”,
you cannot use this command.
CM4
| CW Message Memory Name (Paddle Input) |     |     | Parameters: |
| ------------------------------------- | --- | --- | ----------- |
P1
| 1 2 | 3 4 5 | 6 7 8 | 9 10   1 ~ 8:  CW Message Channel |
| --- | ----- | ----- | --------------------------------- |
P2
| C M 4 | P1 P2 | P3 P3 P3 P3 | P3  |
| ----- | ----- | ----------- | --- |
  Always a space
| 11 12 13 | 14 15 | 16 17 18 19 | 20 P3                        |
| -------- | ----- | ----------- | ---------------------------- |
| Set      |       |             |   Name (up to 20 characters) |
| P3 P3 P3 | P3 P3 | P3 P3 P3 P3 | P3                           |
•  When the “CW Message Entry” menu is set to “Text String”,
| 21 22 23 | 24 25 | 26 27 28 29 | 30  |
| -------- | ----- | ----------- | --- |
you cannot use this command.
| P3 P3 P3 | P3 P3 | ;     |      |
| -------- | ----- | ----- | ---- |
| 1 2      | 3 4 5 | 6 7 8 | 9 10 |
Read
| C M 4    | P1 ;  |             |      |
| -------- | ----- | ----------- | ---- |
| 1 2      | 3 4 5 | 6 7 8       | 9 10 |
| C M 4    | P1 P2 | P3 P3 P3 P3 | P3   |
| 11 12 13 | 14 15 | 16 17 18 19 | 20   |
Answer
| P3 P3 P3 | P3 P3 | P3 P3 P3 P3 | P3  |
| -------- | ----- | ----------- | --- |
| 21 22 23 | 24 25 | 26 27 28 29 | 30  |
| P3 P3 P3 | P3 P3 | ;           |     |
CM5
| Registering the CW Message Memory (Text Input) |     |     | Parameters: |
| ---------------------------------------------- | --- | --- | ----------- |
P1
| 1 2   | 3 4 5 | 6 ~ 55 56 57 | 58   1 ~ 8:  CW Message Channel |
| ----- | ----- | ------------ | ------------------------------- |
| Set   |       |              | P2                              |
| C M 5 | P1 P2 | P3 ;         |                                 |
  Always a space
| 1 2   | 3 4 5 | 6 7 8 | 9 10 P3                         |
| ----- | ----- | ----- | ------------------------------- |
| Read  |       |       |   Message (up to 50 characters) |
| C M 5 | P1 ;  |       |                                 |
•  When the “CW Message Entry” menu is set to “Paddle”, you
| 1 2 | 3 4 5 | 6 ~ 55 56 57 | 58  |
| --- | ----- | ------------ | --- |
cannot use this command.
Answer
| C M 5 | P1 P2 | P3 ; |     |
| ----- | ----- | ---- | --- |
– 14 –

PC Control Command referenCe guide
CM6
|     | CW Message Channel Repeat |     |     | Parameters: |     |     |     |     |
| --- | ------------------------- | --- | --- | ----------- | --- | --- | --- | --- |
P1
|     | 1 2   | 3 4 5 | 6 7 8 9 | 10   1 ~ 8:  CW Message Channel |     |     |     |     |
| --- | ----- | ----- | ------- | ------------------------------- | --- | --- | --- | --- |
| Set |       |       |         | P2                              |     |     |     |     |
|     | C M 6 | P1 P2 | ;       |                                 |     |     |     |     |
  0:  Repeat OFF
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10   1:  Repeat ON |     |     |     |     |
| --- | --- | ----- | ------- | ------------------ | --- | --- | --- | --- |
Read
C M 6 P1 ; •  This setting cannot be configured for channels that have not
been registered.
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10  |     |     |     |     |
| --- | --- | ----- | ------- | --- | --- | --- | --- | --- |
Answer
|     | C M 6 | P1 P2 | ;   |             |     |     |     |     |
| --- | ----- | ----- | --- | ----------- | --- | --- | --- | --- |
| CM7 |       |       |     | Parameters: |     |     |     |     |
Contest Number
P1
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10   0:  Decrementing Numbers |     |     |     |     |
| --- | --- | ----- | ------- | ----------------------------- | --- | --- | --- | --- |
Set
P2
|     | C M 7 | P1 ; |     |     |     |     |     |     |
| --- | ----- | ---- | --- | --- | --- | --- | --- | --- |
  0000 ~ 9999:  Contest Number
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10  |     |     |     |     |
| --- | --- | ----- | ------- | --- | --- | --- | --- | --- |
Read
|     | C M 7 | P1 ;  |         |     |     |     |     |     |
| --- | ----- | ----- | ------- | --- | --- | --- | --- | --- |
|     | 1 2   | 3 4 5 | 6 7 8 9 | 10  |     |     |     |     |
Answer
|     | C M 7 | P2 P2 P2 | P2 ; |     |     |     |     |     |
| --- | ----- | -------- | ---- | --- | --- | --- | --- | --- |
CN
|     | CTCSS frequency |     |     | Parameters: |     |     |     |     |
| --- | --------------- | --- | --- | ----------- | --- | --- | --- | --- |
P1
|     | 1 2    | 3 4 5 | 6 7 8 9 | 10   0:  Main Band |     |     |     |     |
| --- | ------ | ----- | ------- | ------------------ | --- | --- | --- | --- |
| Set |        |       |         |   1:  Sub Band     |     |     |     |     |
|     | C N P1 | P2 P2 | ;       |                    |     |     |     |     |
P2 (CTCSS frequency)
|      | 1 2 | 3 4 5 | 6 7 8 9 | 10  |         |          |          |        |
| ---- | --- | ----- | ------- | --- | ------- | -------- | -------- | ------ |
| Read |     |       |         |     | Freq.   | Freq.    | Freq.    | Freq.  |
|      | C N | ;     |         | P2  | P2      | P2       | P2       |        |
|      |     |       |         |     | (Hz)    | (Hz)     | (Hz)     | (Hz)   |
|      | 1 2 | 3 4 5 | 6 7 8 9 | 10  |         |          |          |        |
|      |     |       |         | 00  | 67.0 13 | 103.5 26 | 159.8 39 | 199.5  |
Answer
|     | C N P1 | P2 P2 | ;   | 01  | 69.3 14  | 107.2 27 | 162.2 40 | 203.5      |
| --- | ------ | ----- | --- | --- | -------- | -------- | -------- | ---------- |
|     |        |       |     | 02  | 71.9 15  | 110.9 28 | 165.5 41 | 206.5      |
|     |        |       |     | 03  | 74.4 16  | 114.8 29 | 167.9 42 | 210.7      |
|     |        |       |     | 04  | 77.0 17  | 118.8 30 | 171.3 43 | 218.1      |
|     |        |       |     | 05  | 79.7 18  | 123.0 31 | 173.8 44 | 225.7      |
|     |        |       |     | 06  | 82.5 19  | 127.3 32 | 177.3 45 | 229.1      |
|     |        |       |     | 07  | 85.4 20  | 131.8 33 | 179.9 46 | 233.6      |
|     |        |       |     | 08  | 88.5 21  | 136.5 34 | 183.5 47 | 241.8      |
|     |        |       |     | 09  | 91.5 22  | 141.3 35 | 186.2 48 | 250.3      |
|     |        |       |     | 10  | 94.8 23  | 146.2 36 | 189.9 49 | 254.1      |
|     |        |       |     | 11  | 97.4 24  | 151.4 37 | 192.8    |            |
|     |        |       |     | 12  | 100.0 25 | 156.7 38 | 196.6 99 | to default |
(Entering a value that does not exist is invalid. 99 is a setting
command only.)
| DD0 | Scope Display Data Output Control (Bandscope Display  |       |         | Parameters:                                  |     |     |     |     |
| --- | ----------------------------------------------------- | ----- | ------- | -------------------------------------------- | --- | --- | --- | --- |
|     | Information Setting)                                  |       |         | P1                                           |     |     |     |     |
|     | 1 2                                                   | 3 4 5 | 6 7 8 9 | 10   0:  No Output                           |     |     |     |     |
| Set |                                                       |       |         |   1:  High-Speed Output (for LAN connection) |     |     |     |     |
|     | D D 0                                                 | P1 ;  |         |   2:  Low-Speed Output (for COM connection)  |     |     |     |     |
(High-speed output and low-speed output cannot be used
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10  |     |     |     |     |
| --- | --- | ----- | ------- | --- | --- | --- | --- | --- |
simultaneously.)
Read
|     | D D 0 | ;     |         |     |     |     |     |     |
| --- | ----- | ----- | ------- | --- | --- | --- | --- | --- |
|     | 1 2   | 3 4 5 | 6 7 8 9 | 10  |     |     |     |     |
Answer
|     | D D 0 | P1 ; |     |     |     |     |     |     |
| --- | ----- | ---- | --- | --- | --- | --- | --- | --- |
– 15 –

PC Control Command referenCe guide
DD1
| Scope Display Data Output Control (Sub-Scope Display  |     |     | Parameters: |
| ----------------------------------------------------- | --- | --- | ----------- |
| Information Setting)                                  |     |     | P1          |
  0:  No Output
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
  1:  High-Speed Output (for LAN connection)
Set
| D D 1 | P1 ; |     |   2:  Low-Speed Output (for COM connection) |
| ----- | ---- | --- | ------------------------------------------- |
(High-speed output and low-speed output cannot be used
| 1 2 | 3 4 5 | 6 7 8 | 9 10 simultaneously.) |
| --- | ----- | ----- | --------------------- |
Read
| D D 1 | ;     |       |      |
| ----- | ----- | ----- | ---- |
| 1 2   | 3 4 5 | 6 7 8 | 9 10 |
Answer
| D D 1                                                           | P1 ; |     |             |
| --------------------------------------------------------------- | ---- | --- | ----------- |
| DD2 Display Data Output Control (Bandscope Display Information) |      |     | Parameters: |
P1
| 1 2 | 3 4 5 | 6 ~ 45 46 47 | 48   00 ~ 31:  Split Number |
| --- | ----- | ------------ | --------------------------- |
Answer
| D D 2 | P1 P1 | P2 ; | P2  |
| ----- | ----- | ---- | --- |
  Bandscope Spectrum Display Information (40 digits)
  20 spectrum information are each expressed as 2 ASCII digits.
  Two digits of the beginning of division No. 00 are spectrum
  information of the left side, and two digits of the end of division
  No. 31 become the spectrum information of the right side.
  The range of value for each spectrum information is from 00h ~
  8Ch (hexadecimal numbering).
  00h shows the state where the spectrum is extended to the
  top (signal strength = 0 dB) and 8Ch shows a state where the
  spectrum is not displayed (signal strength = -100 dB).
  The respective spectrum information is converted to ASCII code
  of the hexadecimal number of from the upper byte digits. For
  8Ch, the order becomes “8”, “C”.
•  When the AI functions sets the speed as low when using
the DD0 command, it is output from division No. 00 to 31,
sequentially.
•  When the transceiver is not displaying the bandscope, it is not
output.
•  This command operates only at a baud rate of 115200 bps.
•  It is possible to perform high-speed control using the ##DD2
command exclusively for a LAN.
DD3 Parameters:
Display Data Output Control (Subscope Display Information)
P1
| 1 2 | 3 4 5 | 6 ~ 44 45 46 | 47   00 ~ 14:  Split Number |
| --- | ----- | ------------ | --------------------------- |
Answer P2
| D D 3 | P1 P1 | P2 ; |     |
| ----- | ----- | ---- | --- |
  Subscope Spectrum Display Information (38 digits)
  19 spectrum information are each expressed as 2 ASCII digits.
  Two digits of the beginning of division No. 00 are spectrum
  information of the left side, and two digits of the end of division
  No. 14 become the spectrum information of the right side.
  The range of value for each spectrum information is from 00h ~
  32h (hexadecimal numbering).
  00h shows the state where the spectrum is extended to the
  top (signal strength = 0 dB) and 32h shows a state where the
  spectrum is not displayed (signal strength = -50 dB).
  The respective spectrum information is converted to ASCII code
  of the hexadecimal number of from the upper byte digits. For
  32h, the order becomes “3”, “2”.
•  When the AI functions sets the speed as low when using
the DD1 command, it is output from division No. 00 to 14,
sequentially.
•  When the transceiver is not displaying the subscope, it is not
output.
•  This command operates only at a baud rate of 115200 bps.
•  It is possible to perform high-speed control using the ##DD3
command exclusively for a LAN.
DF
| ?F Display |     |     | Parameters: |
| ---------- | --- | --- | ----------- |
P1
| 1 2 | 3 4 5 | 6 7 8 | 9 10   0:  No ?F Display Information |
| --- | ----- | ----- | ------------------------------------ |
Read   1:  ?F Display Information (during split mode or split frequency
| D F | ;   |     |     |
| --- | --- | --- | --- |
  operation)
P2
| 1 2 | 3 4 5 | 6 7 8 | 9 10   0:  Plus |
| --- | ----- | ----- | --------------- |
  1:  Minus
| D F P1 | P2 P3 | P3 P3 P3 P3 | P3  |
| ------ | ----- | ----------- | --- |
Answer (When P1 is 0, P2 also becomes 0.)
| 11 12 13 | 14 15 | 16 17 18 19 | 20 P3 |
| -------- | ----- | ----------- | ----- |
  11 digit frequency in Hz (enter unused digits as 0)
P3 P3 P3 P3 P3 P3 P3 ; (When P1 is set to 0, all digits are returned as 0.)
– 16 –

PC Control Command referenCe guide
DM0
| Dimmer |     |     | Parameters: |
| ------ | --- | --- | ----------- |
P1
| 1 2 | 3 4 5 | 6 7 8 | 9 10   1 ~ 4:  Dimmer Preset Number |
| --- | ----- | ----- | ----------------------------------- |
Set
| D M 0 | P1 ;  |       |      |
| ----- | ----- | ----- | ---- |
| 1 2   | 3 4 5 | 6 7 8 | 9 10 |
Read
| D M 0 | ;     |       |      |
| ----- | ----- | ----- | ---- |
| 1 2   | 3 4 5 | 6 7 8 | 9 10 |
Answer
| D M 0 | P1 ; |     |     |
| ----- | ---- | --- | --- |
DM1 Parameters:
Dimmer Adjustment
P1
| 1 2 | 3 4 5 | 6 7 8 | 9 10   1 ~ 4:  Dimmer Preset Number |
| --- | ----- | ----- | ----------------------------------- |
Set
P2
| D M 1 | P1 P2 P3 | P3 P3 | ;   |
| ----- | -------- | ----- | --- |
  0:  Main Display
  1:  Sub Display
| 1 2   | 3 4 5 | 6 7 8 | 9 10      |
| ----- | ----- | ----- | --------- |
| Read  |       |       |   2:  LED |
| D M 1 | P1 P2 | ;     | P3        |
  005 ~ 100:  Dimmer Adjustment Value (In steps of 5. Values that
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
Answer   are not in steps of 5 are rounded down.)
(Entering a value of 999 results in the initial value being entered.)
| D M 1 | P1 P2 P3 | P3 P3 | ;   |
| ----- | -------- | ----- | --- |
DN / UP
| Microphone DWN/UP Switch Operation |     |     | Parameters: |
| ---------------------------------- | --- | --- | ----------- |
P1
| 1 2 | 3 4 5 | 6 7 8 | 9 10   00 ~ 99:  Step Count |
| --- | ----- | ----- | --------------------------- |
Set
| D / U N / P P1 | P1 ; |     |     |
| -------------- | ---- | --- | --- |
•  If the parameter is skipped, the “DN;” and “UP;” commands will
adjust by 1 step.
•  When setting the parameter from 01 to 99, the frequency is
adjusted by the specified step size.
•  In Memory mode and Quick Memory mode, the command with
no P1 parameter specified is treated as a Memory channel
down (DN;) or up (UP;) command.  With parameters, it is
treated as the frequency down or up command.
•  When setting the parameter to 00, the command is accepted,
but no changes occur.
| DP  |     |     | Parameters: |
| --- | --- | --- | ----------- |
Sub-Display
P1
1 2 3 4 5 6 7 8 9 10   0:  Single Frequency Display (enlargement OFF, dial display)
Set   1:  Single Frequency Display (enlargement ON, no dial display)
| D P P1 | ;   |     |     |
| ------ | --- | --- | --- |
  2:  Dual Frequency Display (enlargement OFF, sub-scope)
1 2 3 4 5 6 7 8 9 10   3:  Dual Frequency Display (enlargement OFF, no sub-scope)
  4:  X-Y Scope (only during RTTY communication screen
Read
| D P | ;   |     |   display) |
| --- | --- | --- | ---------- |
  5:  Vector scope (only during PSK communication screen
| 1 2 | 3 4 5 | 6 7 8 | 9 10   display) |
| --- | ----- | ----- | --------------- |
Answer
| D P P1 | ;   |     |     |
| ------ | --- | --- | --- |
DS0 Parameters:
Screen Display State (Basic Screen)
P1
| 1 2 | 3 4 5 | 6 7 8 | 9 10   0:  Standard |
| --- | ----- | ----- | ------------------- |
Set
  1:  SWL Display Mode
| D S 0 | P1 ;  |       |      |
| ----- | ----- | ----- | ---- |
| 1 2   | 3 4 5 | 6 7 8 | 9 10 |
Read
| D S 0 | ;     |       |      |
| ----- | ----- | ----- | ---- |
| 1 2   | 3 4 5 | 6 7 8 | 9 10 |
Answer
| D S 0 | P1 ; |     |     |
| ----- | ---- | --- | --- |
– 17 –

PC Control Command referenCe guide
DS1 Screen Display State (Function Configuration Screen) Parameters:
P1
1 2 3 4 5 6 7 8 9 10 000: No Setting Screen
Read 001 ~ 002: Unused
D S 1 ;
003: Antenna Name Setting Screen
1 2 3 4 5 6 7 8 9 10 004: Preselector Setting Screen
Answer 005: AGC Setting Screen
D S 1 P1 P1 P1 ; 006: Transmission Voice Input Sound Source Setting Screen
007: Transmission Output Limit Setting Screen
008: VOX Level Setting Screen
009: Speech Processor Effect Type Setting Screen
010: Transmission Filter Setting Screen
011 ~ 014: CW Message Screen
015: RTTY Communcation Screen (Normal)
016 ~ 017: RTTY Message Screen
018: PSK Communication Screen (Normal)
019 ~ 020: PSK Message Screen
021: FM Tone Setting Screen
022: Reception Filter Setting Screen
023: Audio System Peak Filter Setting Screen
024: NB1 Level (Sub) Setting Screen
025: NB2 Level (Sub) Setting Screen
026: Auto Notch Tracking Speed Setting Screen
027: Band Eliminator Filter Setting Screen
028: NR1 Level (Sub) Setting Screen
029: NR2 Level (Sub) Setting Screen
030: Memory Channel Screen (Normal)
031: Program Scan Section Setting Screen
032: Program Slow Scan Point Setting Screen
033: Memory Scan Group Setting Screen
034: Voice Message Screen
035 ~ 037: Recording File Screen
038: Timer Setting Screen
039: Program Timer Setting Screen
040: Dimmer Setting Screen
041 ~ 127: Unused
128: Reception Equalizer Screen
129: Reception Equalizer Ajustment Screen
130: Transmission Equalizer Screen
131: Transmission Equzlizer Adjustment Screen
132: RTTY Communication Screen (Enlarged)
133: PSK Communication Screen (Enlarged)
134: Memory Channel List Screen (Enlarged)
135 ~ 159: Menu-Related Screen
160 ~ 163: File Selection Screen
• Various operations via commands may be limited, such as
the panel operation of the main body, due to the state of the
function setting screen.
DS2 Screen Display State (Other) Parameters:
P1
1 2 3 4 5 6 7 8 9 10 0: Various edit screen display OFF
Read 1: Frequency is being entered
D S 2 ;
2: Frequency entry log is being displayed
1 2 3 4 5 6 7 8 9 10 3: Channel number is being entered
Answer 4: Character string is being edited
D S 2 P1 ; 5: Memory Channel is being registered
• During various character string editing, various operations by
the command may be limited, such as panel operation of the
transceiver during frequency entry, channel number entry, and
memory channel registration.
DS3 End the Function Setting Screen Parameters:
No parameters are used with this command.
1 2 3 4 5 6 7 8 9 10
Set • The same transceiver behavior as when transceiver [ESC] is
D S 3 ; pressed.
– 18 –

PC Control Command referenCe guide
DV
| DATA VOX |     |     | Parameters: |
| -------- | --- | --- | ----------- |
P1
| 1 2 3  | 4 5 6 | 7 8 9 | 10   0:  OFF |
| ------ | ----- | ----- | ------------ |
| Set    |       |       |   1:  ACC2   |
| D V P1 | ;     |       |              |
  2:  USB Audio
| 1 2 3 | 4 5 6 | 7 8 9 | 10   3:  Optical |
| ----- | ----- | ----- | ---------------- |
Read
| D V ; |       |       |     |
| ----- | ----- | ----- | --- |
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
Answer
| D V P1 | ;   |     |             |
| ------ | --- | --- | ----------- |
| EC     |     |     | Parameters: |
Main Band and Sub Band Frequency Information Exchange
No parameters are used with this command.
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
Set
| E C ; |     |     |             |
| ----- | --- | --- | ----------- |
| EM    |     |     | Parameters: |
Emergency Communication Frequency Mode
No parameters are used with this command.
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
Set
•  The transceiver switches to the Emergency frequency after
E M ; sending this command.  When using split operation, switching
to Emergency also switches to simplex operation.
•  This command is not available for E market versions (an error
occurs).
EQR0 Parameters:
Reception Equalizer
P1
| 1 2 3 | 4 5 6   | 7 8 9 | 10   0:  Main Band |
| ----- | ------- | ----- | ------------------ |
| Set   |         |       |   1:  Sub Band     |
| E Q R | 0 P1 P2 | ;     |                    |
P2
| 1 2 3 | 4 5 6 | 7 8 9 | 10   0:  Reception Equalizer OFF |
| ----- | ----- | ----- | -------------------------------- |
  1:  Reception Equalizer ON
Read
| E Q R | 0 P1 ; |     |     |
| ----- | ------ | --- | --- |
•  The setting command is effective for the selected receive mode
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
Answer in the target band.
| E Q R | 0 P1 P2 | ;   |     |
| ----- | ------- | --- | --- |
EQR1 Parameters:
Reception Equalizer Effect
P1
| 1 2 3 | 4 5 6 | 7 8 9 | 10   0:  Main Band |
| ----- | ----- | ----- | ------------------ |
Set
  1:  Sub Band
| E Q R | 1 P1 P2 | ;   | P2  |
| ----- | ------- | --- | --- |
  0:  Hight Boost 1
| 1 2 3 | 4 5 6  | 7 8 9 | 10                 |
| ----- | ------ | ----- | ------------------ |
| Read  |        |       |   1:  High Boost 2 |
| E Q R | 1 P1 ; |       |                    |
  2:  Format Pass
| 1 2 3 | 4 5 6 | 7 8 9 | 10   3:  Bass Boost 1 |
| ----- | ----- | ----- | --------------------- |
Answer   4:  Bass Boost 2
| E Q R | 1 P1 P2 | ;   |   5:  Flat |
| ----- | ------- | --- | ---------- |
  6:  User 1
  7:  User 2
  8:  User 3
•  The setting command is effective for the selected receive mode
in the target band.
•  Use the UR command for equalizing of the chosen effect.
| EQR2 Reception Equalizer Copy |     |     | Parameters: |
| ----------------------------- | --- | --- | ----------- |
P1
| 1 2 3 | 4 5 6 | 7 8 9 | 10   0:  Main Band |
| ----- | ----- | ----- | ------------------ |
Set
| E Q R | 2 P1 P2 | ;   |   1:  Sub Band |
| ----- | ------- | --- | -------------- |
P2
  0:  User 1
  1:  User 2
  2:  User 3
•  The adjustment contents in the effect which are currently being
selected are copied first.
– 19 –

PC Control Command referenCe guide
EQT0
| Transmission Equalizer |     |     | Parameters: |
| ---------------------- | --- | --- | ----------- |
P1
| 1 2   | 3 4 5 | 6 7 8 | 9 10   0:  OFF |
| ----- | ----- | ----- | -------------- |
| Set   |       |       |   1:  ON       |
| E Q T | 0 P1  | ;     |                |
1 2 3 4 5 6 7 8 9 10 •  The setting command is effective for the selected transmit
mode.
Read
| E Q T | 0 ;   |       |      |
| ----- | ----- | ----- | ---- |
| 1 2   | 3 4 5 | 6 7 8 | 9 10 |
Answer
| E Q T | 0 P1 | ;   |     |
| ----- | ---- | --- | --- |
EQT1 Parameters:
Transmission Equalizer Effect
P1
| 1 2 | 3 4 5 | 6 7 8 | 9 10   0:  Hight Boost 1 |
| --- | ----- | ----- | ------------------------ |
Set
  1:  High Boost 2
| E Q T | 1 P1 | ;   |     |
| ----- | ---- | --- | --- |
  2:  Format Pass
  3:  Bass Boost 1
| 1 2   | 3 4 5 | 6 7 8 | 9 10               |
| ----- | ----- | ----- | ------------------ |
| Read  |       |       |   4:  Bass Boost 2 |
| E Q T | 1 ;   |       |   5:  Conventional |
  6:  User 1
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
Answer   7:  User 2
| E Q T | 1 P1 | ;   |   8:  User 3 |
| ----- | ---- | --- | ------------ |
•  The setting command is effective for the selected transmit
mode.
•  Use the UT command for equalizing of the chosen effect.
EQT2
| Transmission Equalizer Copy |     |     | Parameters: |
| --------------------------- | --- | --- | ----------- |
P1
| 1 2   | 3 4 5 | 6 7 8 | 9 10   0:  User 1 |
| ----- | ----- | ----- | ----------------- |
| Set   |       |       |   1:  User 2      |
| E Q T | 2 P1  | ;     |                   |
  2:  User 3
•  The adjustment contents in the effect which are currently being
selected are copied first.
| EX  |     |     | Parameters: |
| --- | --- | --- | ----------- |
Set or Read the Menu
P1
| 1 2 | 3 4 5 | 6 7 8 | 9 10   0:  Menu |
| --- | ----- | ----- | --------------- |
  1:  Advanced Menu
| E X P1 | P2 P2 P3 | P3 P4 P5 | P5  |
| ------ | -------- | -------- | --- |
P2
| 11 12 13 | 14 15 16 | 17 18 | 19 20   00 ~ 99:  Category Number |
| -------- | -------- | ----- | --------------------------------- |
(Entering a non-existing number causes an error to occur. Enter
Set
P5 P5 P5 P5 P5 P5 P5 P5 P5 P5 any value when using the Advanced Menu.)
P3
| 21 22 23 | 24 25 26 | 27 28 | 29 30 |
| -------- | -------- | ----- | ----- |
  00 ~ 99:  Entry Number
P5 P5 P5 ; (Entering a non-existing number causes an error to occur.
Entering a number that cannot be set also causes an error to
| 1 2 | 3 4 5 | 6 7 8 | 9 10 occur.) |
| --- | ----- | ----- | ------------ |
Read
P4 (Configuration Classification)
E X P1 P2 P2 P3 P3 ;   Space:  Normal Configuration (Response is always a space.)
  9:  Initializing
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
P5
E X P1 P2 P2 P3 P3 P4 P5 P5   String of alphanumeric characters for the Menu setting
  (Entering a value larger than the size limit causes an error to
| 11 12 13 | 14 15 16 | 17 18 | 19 20   occur.) |
| -------- | -------- | ----- | --------------- |
Answer
  •  Normally a 3-digit number (blank digits must be entered as
| P5 P5 P5 | P5 P5 P5 | P5 P5 P5 | P5     0). |
| -------- | -------- | -------- | ---------- |
  •  PF key settings use 4 digits (refer to the PF key allotment
| 21 22 23 | 24 25 26 | 27 28 | 29 30 |
| -------- | -------- | ----- | ----- |
    ID lists).
| P5 P5 P5 | ;   |     |     |
| -------- | --- | --- | --- |
  •  Frequency settings use 8 digits (blank digits must be entered
    as 0).
  •  A power-on message can vary in length from 0 to 15
    characters.
  •  Screen saver text can vary in length from 0 to 10 characters.
(Refer to the Menu tables below for the EX Command Parameter
lists. Entering a value other than the listed values causes an error
to occur.)
– 20 –

PC Control Command referenCe guide
EX Command Parameter Lists
Menu
P5
| P1 P2 | P3  | Function |     |         |         |           |
| ----- | --- | -------- | --- | ------- | ------- | --------- |
|       |     |          | 000 | 001 002 | 003 004 | 005 006 ~ |
0 00 00 Color Display Pattern (Main screen) Type 1 Type 2 Type 3
Same as
0 00 01 Color Display Pattern (Sub screen) Type 1 Type 2 Type 3
Main
| 0 00 | 02 Font Style (Frequency display) |     | Font 1 | Font 2 Font 3 |     |     |
| ---- | --------------------------------- | --- | ------ | ------------- | --- | --- |
| 0 00 | 03 Dial Color Pattern             |     | Type 1 | Type 2        |     |     |
| 0 00 | 04 Screen Saver                   |     | Off    | Type 1 Type 2 |     |     |
Preview
0 00 05 Screen Saver Wait Time 5 [min] 15 [min] 30 [min] 60 [min]
(5 [sec])
0 00 06 Screen Saver Message Up to 10 alphanumeric characters
| 0 00 | 07 Power-on Message            |     |        | Up to 15 alphanumeric characters |     |     |
| ---- | ------------------------------ | --- | ------ | -------------------------------- | --- | --- |
| 0 00 | 08 FM Mode S-meter Sensitivity |     | Low    | High                             |     |     |
| 0 00 | 09 Meter Response Speed        |     |        | 1 2                              | 3 4 |     |
| 0 00 | 10 Meter Display Pattern       |     | Type 1 | Type 2 Type 3                    |     |     |
| 0 00 | 11 Meter Display Peak Hold     |     | Off    | On                               |     |     |
Up to
2000 [ms]
0 00 12 Long Press Duration of Panel Keys 200 [ms] 300 [ms] 400 [ms] 500 [ms] 600 [ms] 700 [ms] (in steps
of 100)
| 0 00 | 13 Touchscreen Tuning             |     | Off      | On    |     |     |
| ---- | --------------------------------- | --- | -------- | ----- | --- | --- |
|      | Operating Band (High/Low & Shift/ |     | Main     | Main  |     |     |
| 0 00 | 14                                |     | and Sub  | Band  |     |     |
Width Controls)
|     |     |     | Bands | Only |     |     |
| --- | --- | --- | ----- | ---- | --- | --- |
0 00 15 PF A: Key Assignment Refer to the list of function allotment numbers for the PF key
0 00 16 PF B: Key Assignment Refer to the list of function allotment numbers for the PF key
0 00 17 Voice (Main Band): Key Assignment Refer to the list of function allotment numbers for the PF key
0 00 18 Voice (Sub Band): Key Assignment Refer to the list of function allotment numbers for the PF key
0 00 19 External PF 1: Key Assignment Refer to the list of function allotment numbers for the PF key
0 00 20 External PF 2: Key Assignment Refer to the list of function allotment numbers for the PF key
0 00 21 External PF 3: Key Assignment Refer to the list of function allotment numbers for the PF key
0 00 22 External PF 4: Key Assignment Refer to the list of function allotment numbers for the PF key
0 00 23 External PF 5: Key Assignment Refer to the list of function allotment numbers for the PF key
0 00 24 External PF 6: Key Assignment Refer to the list of function allotment numbers for the PF key
0 00 25 External PF 7: Key Assignment Refer to the list of function allotment numbers for the PF key
0 00 26 External PF 8: Key Assignment Refer to the list of function allotment numbers for the PF key
0 00 27 Microphone PF 1: Key Assignment Refer to the list of function allotment numbers for the PF key
0 00 28 Microphone PF 2: Key Assignment Refer to the list of function allotment numbers for the PF key
0 00 29 Microphone PF 3: Key Assignment Refer to the list of function allotment numbers for the PF key
0 00 30 Microphone PF 4: Key Assignment Refer to the list of function allotment numbers for the PF key
0 00 31 Microphone Down: Key Assignment Refer to the list of function allotment numbers for the PF key
0 00 32 Microphone Up: Key Assignment Refer to the list of function allotment numbers for the PF key
| 0 00 | 33 Automatic Power Off |     | Off | 60 [min] 120 [min] | 180 [min] |     |
| ---- | ---------------------- | --- | --- | ------------------ | --------- | --- |
Up to 20
| 0 01 | 00 Beep Volume |     | Off | 1 2 | 3 4 | 5 (in steps  |
| ---- | -------------- | --- | --- | --- | --- | ------------ |
of 1)
Up to 20
| 0 01 | 01 Voice Message Volume (Play) |     | Off | 1 2 | 3 4 | 5 (in steps  |
| ---- | ------------------------------ | --- | --- | --- | --- | ------------ |
of 1)
Linked
|      |                    |     | with  |       |     | Up to 20     |
| ---- | ------------------ | --- | ----- | ----- | --- | ------------ |
| 0 01 | 02 Sidetone Volume |     |       | Off 1 | 2 3 | 4 (in steps  |
monitor
of 1)
control
Up to 20
| 0 01 | 03 Voice Guidance Volume |     | Off | 1 2 | 3 4 | 5 (in steps  |
| ---- | ------------------------ | --- | --- | --- | --- | ------------ |
of 1)
| 0 01 | 04 Voice Guidance Speed |     |     | 1 2 | 3 4 |     |
| ---- | ----------------------- | --- | --- | --- | --- | --- |
User Interface Language (Voice
| 0 01 | 05  |     | English | Japanese |     |     |
| ---- | --- | --- | ------- | -------- | --- | --- |
Guidance & Messages)
– 21 –

PC Control Command referenCe guide
Menu
P5
| P1 P2 | P3                          | Function |         |         |         |       |
| ----- | --------------------------- | -------- | ------- | ------- | ------- | ----- |
|       |                             |          | 000 001 | 002 003 | 004 005 | 006 ~ |
| 0 01  | 06 Automatic Voice Guidance |          | Off On  |         |         |       |
Up to 10
| 0 01 | 07 Headphones Mixing Balance |     | 0 1 | 2 3 | 4 5 | (in steps  |
| ---- | ---------------------------- | --- | --- | --- | --- | ---------- |
of 1)
| 0 01 | 08 Headphones Left/Right Reverse |     | Off On |     |     |     |
| ---- | -------------------------------- | --- | ------ | --- | --- | --- |
Up to 9
0 02 00 FFT Scope Averaging (RTTY Decode) 0 1 2 3 4 5 (in steps
of 1)
| 0 02 | 01 RX UOS       |     | Off On    |     |     |     |
| ---- | --------------- | --- | --------- | --- | --- | --- |
| 0 02 | 02 Newline Code |     | CR+LF All |     |     |     |
Blank  Letters
| 0 02 | 03 Diddle |     | Off |     |     |     |
| ---- | --------- | --- | --- | --- | --- | --- |
Code Code
| 0 02 | 04 TX UOS                      |     | Off On            |                   |     |     |
| ---- | ------------------------------ | --- | ----------------- | ----------------- | --- | --- |
| 0 02 | 05 Automatic Newline Insertion |     | Off On            |                   |     |     |
| 0 02 | 06 FSK Spacing                 |     | 170 [Hz] 200 [Hz] | 425 [Hz] 850 [Hz] |     |     |
| 0 02 | 07 FSK Keying Polarity         |     | Off On            |                   |     |     |
|      |                                |     | 1275  2125        |                   |     |     |
| 0 02 | 08 FSK Tone Frequency          |     | [Hz] [Hz]         |                   |     |     |
Up to 9
0 02 09 FFT Scope Averaging (PSK Decode) 0 1 2 3 4 5 (in steps
of 1)
| 0 02 | 10 PSK AFC Tuning Range     |     | ±8 [Hz] ±15 [Hz]    |           |     |     |
| ---- | --------------------------- | --- | ------------------- | --------- | --- | --- |
| 0 02 | 11 PSK Tone Frequency       |     | 1.0 [kHz] 1.5 [kHz] | 2.0 [kHz] |     |     |
| 0 02 | 12 RTTY/PSK Log File Format |     | html txt            |           |     |     |
Time  Time
| 0 02 | 13 RTTY/PSK Time Stamp |     | Off | Stamp +  |     |     |
| ---- | ---------------------- | --- | --- | -------- | --- | --- |
Stamp
Frequency
| 0 02 | 14 Clock (RTTY/PSK Time Stamp) |     | Local  Secondary  |     |     |     |
| ---- | ------------------------------ | --- | ----------------- | --- | --- | --- |
|      |                                |     | Clock Clock       |     |     |     |
Frequency Rounding Off (Multi/
| 0 03 | 00  |     | Off On |     |     |     |
| ---- | --- | --- | ------ | --- | --- | --- |
Channel Control)
SSB/CW/FSK/PSK Mode Frequency
| 0 03 | 01  |     | 0.5 [kHz] 1 [kHz] | 2.5 [kHz] 5 [kHz] | 10 [kHz] |     |
| ---- | --- | --- | ----------------- | ----------------- | -------- | --- |
Step Size (Multi/Channel Control)
006: 25
|      | AM Mode Frequency Step Size (Multi/ |     | 6.25    | 12.5     |                   | 007: 30 |
| ---- | ----------------------------------- | --- | ------- | -------- | ----------------- | ------- |
| 0 03 | 02                                  |     | 5 [kHz] | 10 [kHz] | 15 [kHz] 20 [kHz] |         |
|      | Channel Control)                    |     | [kHz]   | [kHz]    |                   | 008: 50 |
009: 100
006: 25
|      | FM Mode Frequency Step Size (Multi/ |     | 6.25    | 12.5     |                   | 007: 30 |
| ---- | ----------------------------------- | --- | ------- | -------- | ----------------- | ------- |
| 0 03 | 03                                  |     | 5 [kHz] | 10 [kHz] | 15 [kHz] 20 [kHz] |         |
|      | Channel Control)                    |     | [kHz]   | [kHz]    |                   | 008: 50 |
009: 100
|      |                                       |     | 100  500    | 1000  |     |     |
| ---- | ------------------------------------- | --- | ----------- | ----- | --- | --- |
| 0 03 | 04 Frequency Step Size (Up/Down Keys) |     |             |       |     |     |
|      |                                       |     | [kHz] [kHz] | [kHz] |     |     |
9 kHz Step in AM Broadcast Band
| 0 03 | 05  |     | Off On |     |     |     |
| ---- | --- | --- | ------ | --- | --- | --- |
(Multi/Channel Control)
|      | Tuning Control (Main): Number of       |     | 250  500      | 1000   |     |     |
| ---- | -------------------------------------- | --- | ------------- | ------ | --- | --- |
| 0 03 | 06 Steps per Revolution                |     | [Step] [Step] | [Step] |     |     |
|      | Tuning Control (Sub): Number of Steps  |     | 250  500      | 1000   |     |     |
| 0 03 | 07                                     |     |               |        |     |     |
|      | per Revolution                         |     | [Step] [Step] | [Step] |     |     |
| 0 03 | 08 Number of Band Memories             |     | 1 3           | 5      |     |     |
0 04 00 Number of Quick Memory Channels 3 [ch] 5 [ch] 10 [ch]
Temporary Change (Memory Channel
| 0 04 | 01  |     | Off On |     |     |     |
| ---- | --- | --- | ------ | --- | --- | --- |
Configurations)
| 0 04 | 02 Program Slow Scan |     | Off On |     |     |     |
| ---- | -------------------- | --- | ------ | --- | --- | --- |
0 04 03 Program Slow Scan Range 100 [Hz] 200 [Hz] 300 [Hz] 400 [Hz] 500 [Hz]
| 0 04 | 04 Scan Hold   |     | Off On           |     |     |     |
| ---- | -------------- | --- | ---------------- | --- | --- | --- |
|      |                |     | Time-  Carrier-  |     |     |     |
| 0 04 | 05 Scan Resume |     |                  |     |     |     |
operated operated
Paddle
0 05 00 Paddle Jack Configuration (Front) Key Paddle (Bug key
mode)
– 22 –

PC Control Command referenCe guide
Menu
P5
| P1 P2 | P3  | Function |         |         |         |       |
| ----- | --- | -------- | ------- | ------- | ------- | ----- |
|       |     |          | 000 001 | 002 003 | 004 005 | 006 ~ |
Paddle
| 0 05 | 01 Key Jack Configuration (Rear) |     | Key Paddle | (Bug key  |     |     |
| ---- | -------------------------------- | --- | ---------- | --------- | --- | --- |
mode)
| 0 05 | 02 Electronic Keyer Squeeze Mode    |     | Mode A Mode B |     |     |     |
| ---- | ----------------------------------- | --- | ------------- | --- | --- | --- |
| 0 05 | 03 Dot and Dash Reversed Keying     |     | Off On        |     |     |     |
| 0 05 | 04 Paddle (Microphone Up/Down Keys) |     | Off On        |     |     |     |
Automatic CW TX with Keying in SSB
| 0 05 | 05  |     | Off On |     |     |     |
| ---- | --- | --- | ------ | --- | --- | --- |
Mode
Carrier Frequency Offset (SSB Mode
| 0 05 | 06 to CW Mode) |     | Off On |     |     |     |
| ---- | -------------- | --- | ------ | --- | --- | --- |
Up to
4.0 (in
0 05 07 CW Keying Weight Ratio Automatic 2.5 2.6 2.7 2.8 2.9 steps of
0.1)
| 0 05 | 08 CW Keying Reversed Weight Ratio |     | Off On |     |     |     |
| ---- | ---------------------------------- | --- | ------ | --- | --- | --- |
| 0 05 | 09 Interrupt Keying                |     | Off On |     |     |     |
Text
| 0 05 | 10 CW Message Entry |     | Paddle |     |     |     |
| ---- | ------------------- | --- | ------ | --- | --- | --- |
string
0 05 11 Contest Number 0001 ~ 9999 (Must be a 4-digit number)
0 05 12 Contest Number Format Off 190 to  190 to  90 to  90 to NT
|     |     |     | ANO | ANT NO |     |     |
| --- | --- | --- | --- | ------ | --- | --- |
006: Ch 6
|     |     |     | Channel   | Channel   Channel   | Channel   Channel   |     |
| --- | --- | --- | --------- | ------------------- | ------------------- | --- |
0 05 13 Channel Number (Count-up Message) Off 1 2 3 4 5 007: Ch 7
008: Ch 8
| 0 05 | 14 CW Rise Time |     | 1 [ms] 2 [ms] | 4 [ms] 6 [ms] |     |     |
| ---- | --------------- | --- | ------------- | ------------- | --- | --- |
Up to
|      | CW/ Voice Message Retransmit   |     |             |             |             | 60 [s]     |
| ---- | ------------------------------ | --- | ----------- | ----------- | ----------- | ---------- |
| 0 05 | 15                             |     | 0 [s] 1 [s] | 2 [s] 3 [s] | 4 [s] 5 [s] |            |
|      | Interval Time                  |     |             |             |             | (in steps  |
of 1)
|      |                                         |     | Last   Last   | Last   |     |     |
| ---- | --------------------------------------- | --- | ------------- | ------ | --- | --- |
| 0 06 | 00 Playback Time (Full-time Recording)  |     |               |        |     |     |
|      |                                         |     | 10 [s] 20 [s] | 30 [s] |     |     |
| 0 06 | 01 Recorded Audio File Storage Location |     | Internal USB  |        |     |     |
0 06 02 Time-out Timer Off 3 [min] 5 [min] 10 [min] 20 [min] 30 [min]
| 0 06 | 03 TX Inhibit                         |     | Off On         |     |     |     |
| ---- | ------------------------------------- | --- | -------------- | --- | --- | --- |
| 0 06 | 04 Transmit Power Step Size           |     | 1 [W] 5 [W]    |     |     |     |
| 0 06 | 05 TX Filter Numbers                  |     | 2 3            |     |     |     |
| 0 06 | 06 RX Filter Numbers                  |     | 2 3            |     |     |     |
|      | Filter Control in SSB Mode (High/Low  |     | High  Shift &  |     |     |     |
| 0 06 | 07                                    |     | & Low          |     |     |     |
|      | and Shift/Width)                      |     | Width          |     |     |     |
Cuts
|      | Filter Control in SSB-Data Mode (High/ |     | High  Shift &  |     |     |     |
| ---- | -------------------------------------- | --- | -------------- | --- | --- | --- |
| 0 06 | 08                                     |     | & Low          |     |     |     |
|      | Low and Shift/Width)                   |     | Width          |     |     |     |
Cuts
| 0 06 | 09 VOX Voice Delay (Microphone) |     | Off Short | Medium Long |     |     |
| ---- | ------------------------------- | --- | --------- | ----------- | --- | --- |
0 06 10 VOX Voice Delay (except Microphone) Off Short Medium Long
|      |                         |     | 4800  9600  | 19200  38400  | 57600  115200  |     |
| ---- | ----------------------- | --- | ----------- | ------------- | -------------- | --- |
| 0 07 | 00 Baud Rate (COM Port) |     |             |               |                |     |
|      |                         |     | [bps] [bps] | [bps] [bps]   | [bps] [bps]    |     |
0 07 01 Baud Rate (USB Port) 4800  9600  19200  38400  57600  115200
|      |                                        |     | [bps] [bps]     | [bps] [bps] | [bps] [bps] |     |
| ---- | -------------------------------------- | --- | --------------- | ----------- | ----------- | --- |
| 0 07 | 02 Quick Data Transfer                 |     | Off On          |             |             |     |
|      | Overwrite Location (Quick Data         |     | Quick           |             |             |     |
| 0 07 | 03 Transfer)                           |     | VFO Memory      |             |             |     |
|      | Overwrite Location (DX Packet Cluster  |     | Operating  Sub  |             |             |     |
| 0 07 | 04                                     |     |                 |             |             |     |
|      | Tuned Data)                            |     | Band Band       |             |             |     |
Up to
100 (in
| 0 07 | 05 USB: Audio Input Level |     | 0 1 | 2 3 | 4 5 |     |
| ---- | ------------------------- | --- | --- | --- | --- | --- |
steps
of 1)
Up to
100 (in
| 0 07 | 06 ACC 2: Audio Input Level |     | 0 1 | 2 3 | 4 5 | steps  |
| ---- | --------------------------- | --- | --- | --- | --- | ------ |
of 1)
– 23 –

PC Control Command referenCe guide
Menu
P5
| P1 P2 | P3  | Function |         |         |         |       |
| ----- | --- | -------- | ------- | ------- | ------- | ----- |
|       |     |          | 000 001 | 002 003 | 004 005 | 006 ~ |
Up to
| 0 07 | 07 Optical: Audio Input Level |     | 0 1 | 2 3 | 4 5 | 100 (in  |
| ---- | ----------------------------- | --- | --- | --- | --- | -------- |
steps
of 1)
Up to
100 (in
| 0 07 | 08 USB: Audio Output Level (Main Band) |     | 0 1 | 2 3 | 4 5 |     |
| ---- | -------------------------------------- | --- | --- | --- | --- | --- |
steps
of 1)
Up to
100 (in
0 07 09 USB: Audio Output Level (Sub Band) 0 1 2 3 4 5 steps
of 1)
Up to
|      | ACC 2: Audio Output Level (Main  |     |     |     |     | 100 (in  |
| ---- | -------------------------------- | --- | --- | --- | --- | -------- |
| 0 07 | 10                               |     | 0 1 | 2 3 | 4 5 |          |
|      | Band)                            |     |     |     |     | steps    |
of 1)
Up to
100 (in
| 0 07 | 11 ACC 2: Audio Output Level (Sub Band) |     | 0 1 | 2 3 | 4 5 |     |
| ---- | --------------------------------------- | --- | --- | --- | --- | --- |
steps
of 1)
Up to
0 07 12 Optical: Audio Output Level (Main  0 1 2 3 4 5 100 (in
|     | Band) |     |     |     |     | steps  |
| --- | ----- | --- | --- | --- | --- | ------ |
of 1)
Up to
|      | Optical: Audio Output Level (Sub  |     |     |     |     | 100 (in  |
| ---- | --------------------------------- | --- | --- | --- | --- | -------- |
| 0 07 | 13                                |     | 0 1 | 2 3 | 4 5 |          |
|      | Band)                             |     |     |     |     | steps    |
of 1)
Received
| 0 07 | 14 Audio Output Type (Rear Connectors) |     | All Audio  |     |     |     |
| ---- | -------------------------------------- | --- | ---------- | --- | --- | --- |
Only
| 0 07 | 15 Speaker Output Configuration |     | Normal Reversed | Mixed |     |     |
| ---- | ------------------------------- | --- | --------------- | ----- | --- | --- |
0 07 16 USB: Audio Output Configuration Normal Reversed Mixed
0 07 17 ACC2: Audio Output Configuration Normal Reversed Mixed
0 07 18 Optical: Audio Output Configuration Normal Reversed Mixed
| 0 08 | 00 Bandscope Display During TX      |     | Off On            |     |     |     |
| ---- | ----------------------------------- | --- | ----------------- | --- | --- | --- |
| 0 08 | 01 TX Audio Signal Waveform Display |     | Off On            |     |     |     |
| 0 08 | 02 Bandscope Maximum Hold           |     | 10 [s] Continuous |     |     |     |
006:
800 [Hz]
007:
Off
0 08 03 Marker Offset Frequency (SSB Mode) (Carrier  300 [Hz] 400 [Hz] 500 [Hz] 600 [Hz] 700 [Hz] 1000 [Hz]
008:
Point)
1500 [Hz]
009:
2200 [Hz]
Relative  Absolute
| 0 08 | 04 Frequency Scale (Center Mode) |     | Frequency Frequency |     |     |     |
| ---- | -------------------------------- | --- | ------------------- | --- | --- | --- |
Fixed Mode LF Band Lower Limit (min.
0 08 05 8-digit frequency (in Hz) with unused digits entered as 0 (in steps of 1 kHz)
0.03 MHz)
0 08 06 Fixed Mode LF Band Upper Limit  8-digit frequency (in Hz) with unused digits entered as 0 (in steps of 1 kHz)
(max. 0.300 MHz)
Fixed Mode MF Band 1 Lower Limit
0 08 07 8-digit frequency (in Hz) with unused digits entered as 0 (in steps of 1 kHz)
(min. 0.300 MHz)
Fixed Mode MF Band 1 Upper Limit
0 08 08 8-digit frequency (in Hz) with unused digits entered as 0 (in steps of 1 kHz)
(max. 0.522 MHz)
Fixed Mode MF Band 2 Lower Limit
0 08 09 (min. 0.522 MHz) 8-digit frequency (in Hz) with unused digits entered as 0 (in steps of 1 kHz)
Fixed Mode MF Band 2 Upper Limit
0 08 10 8-digit frequency (in Hz) with unused digits entered as 0 (in steps of 1 kHz)
(max. 1.705 MHz)
0 08 11 Fixed Mode 1.8 MHz Band Lower Limit  8-digit frequency (in Hz) with unused digits entered as 0 (in steps of 1 kHz)
(min. 1.705 MHz)
Fixed Mode 1.8 MHz Band Upper Limit
0 08 12 8-digit frequency (in Hz) with unused digits entered as 0 (in steps of 1 kHz)
(max. 2.0 MHz)
Fixed Mode 3.5 MHz Band Lower Limit
0 08 13 8-digit frequency (in Hz) with unused digits entered as 0 (in steps of 1 kHz)
(min. 2.0 MHz)
Fixed Mode 3.5 MHz Band Upper Limit
0 08 14 (max. 4.0 MHz) 8-digit frequency (in Hz) with unused digits entered as 0 (in steps of 1 kHz)
– 24 –

PC Control Command referenCe guide
Menu
P5
P1 P2 P3 Function
000 001 002 003 004 005 006 ~
Fixed Mode 5 MHz Band Lower Limit
0 08 15 8-digit frequency (in Hz) with unused digits entered as 0 (in steps of 1 kHz)
(min. 4.0 MHz)
Fixed Mode 5 MHz Band Upper Limit
0 08 16 8-digit frequency (in Hz) with unused digits entered as 0 (in steps of 1 kHz)
(max. 6.0 MHz)
Fixed Mode 7 MHz Band Lower Limit
0 08 17 8-digit frequency (in Hz) with unused digits entered as 0 (in steps of 1 kHz)
(min. 6.0 MHz)
Fixed Mode 7 MHz Band Upper Limit
0 08 18 8-digit frequency (in Hz) with unused digits entered as 0 (in steps of 1 kHz)
(max. 8.0 MHz)
Fixed Mode 10 MHz Band Lower Limit
0 08 19 8-digit frequency (in Hz) with unused digits entered as 0 (in steps of 1 kHz)
(min. 8.0 MHz)
Fixed Mode 10 MHz Band Upper Limit
0 08 20 8-digit frequency (in Hz) with unused digits entered as 0 (in steps of 1 kHz)
(max. 11 MHz)
Fixed Mode 14 MHz Band Lower Limit
0 08 21 8-digit frequency (in Hz) with unused digits entered as 0 (in steps of 1 kHz)
(min. 11 MHz)
Fixed Mode 14 MHz Band Upper Limit
0 08 22 8-digit frequency (in Hz) with unused digits entered as 0 (in steps of 1 kHz)
(max. 15 MHz)
Fixed Mode 18 MHz Band Lower Limit
0 08 23 8-digit frequency (in Hz) with unused digits entered as 0 (in steps of 1 kHz)
(min. 15 MHz)
Fixed Mode 18 MHz Band Upper Limit
0 08 24 8-digit frequency (in Hz) with unused digits entered as 0 (in steps of 1 kHz)
(max. 20 MHz)
Fixed Mode 21 MHz Band Lower Limit
0 08 25 8-digit frequency (in Hz) with unused digits entered as 0 (in steps of 1 kHz)
(min. 20 MHz)
Fixed Mode 21 MHz Band Upper Limit
0 08 26 8-digit frequency (in Hz) with unused digits entered as 0 (in steps of 1 kHz)
(max. 22 MHz)
Fixed Mode 24 MHz Band Lower Limit
0 08 27 8-digit frequency (in Hz) with unused digits entered as 0 (in steps of 1 kHz)
(min. 22 MHz)
Fixed Mode 24 MHz Band Upper Limit
0 08 28 8-digit frequency (in Hz) with unused digits entered as 0 (in steps of 1 kHz)
(max. 26 MHz)
Fixed Mode 28 MHz Band Lower Limit
0 08 29 8-digit frequency (in Hz) with unused digits entered as 0 (in steps of 1 kHz)
(min. 26 MHz)
Fixed Mode 28 MHz Band Upper Limit
0 08 30 8-digit frequency (in Hz) with unused digits entered as 0 (in steps of 1 kHz)
(max. 30 MHz)
Fixed Mode 50 MHz Band Lower Limit
0 08 31 8-digit frequency (in Hz) with unused digits entered as 0 (in steps of 1 kHz)
(min. 30 MHz)
Fixed Mode 50 MHz Band Upper Limit
0 08 32 8-digit frequency (in Hz) with unused digits entered as 0 (in steps of 1 kHz)
(max. 60 MHz)
Send Message by Function Keys (USB
0 09 00 Off On
Keyboard)
006:
Portuguese
007:
Portuguese
(Brazilian)
008:
English English French
0 09 01 Keyboard Language (USB Keyboard) Japanese French German Spanish
(US) (UK) (Canadian)
009:
Spanish
(Latin
American)
010:
Italian
0 09 02 Repeat Delay Time (USB Keyboard) 1 2 3 4
Up to 32
0 09 03 Repeat Speed (USB Keyboard) 1 2 3 4 5 (in steps
of 1)
Advanced Menu
P5
P1 P2 P3 Function
000 001 002 003 004 005 006 ~
Com-
Drain
TX pression Current 006:
1 00 00 Indication Signal Type (Main Band) Automatic ALC Voltage
Power Level (Id) SWR
(Vd)
(COMP)
Com-
Drain
TX pression Current
1 00 01 Indication Signal Type (Sub Band) ALC Voltage SWR
Power Level (Id)
(Vd)
(COMP)
– 25 –

PC Control Command referenCe guide
Advanced Menu
P5
| P1 P2 | P3  | Function |     |     |     |     |     |     |       |
| ----- | --- | -------- | --- | --- | --- | --- | --- | --- | ----- |
|       |     |          | 000 | 001 | 002 | 003 | 004 | 005 | 006 ~ |
Up to
1 00 02 Output Level (Main Band) 0 [%] 1 [%] 2 [%] 3 [%] 4 [%] 5 [%] 100 [%]
(in steps
of 1)
Up to
100 [%]
1 00 03 Output Level (Sub Band) 0 [%] 1 [%] 2 [%] 3 [%] 4 [%] 5 [%]
(in steps
of 1)
| 1 00 | 04 REF I/O Connector Configuration |     | Off | Output | Input |     |     |     |     |
| ---- | ---------------------------------- | --- | --- | ------ | ----- | --- | --- | --- | --- |
Parameter value of 000 ~ 510, corresponding to setting values
| 1 00 | 05 Reference Oscillator Calibration |     |     |     |     |     |     |     |     |
| ---- | ----------------------------------- | --- | --- | --- | --- | --- | --- | --- | --- |
of -255 ~ +255 (in steps of 1)
Up to
3500
1 00 06 Bandwidth (Additional Roofing Filter) Off 300 [Hz] 400 [Hz] 500 [Hz] 600 [Hz] 700 [Hz] [Hz] (in
steps of
100)
1 00 07 Attenuation (Additional Roofing Filter) Parameter value of 000 ~ 040, corresponding to setting values
of -20 ~ +20 (in steps of 1)
TX Power Down with Transverter
| 1 00 | 08  |     | Off | On  |     |     |     |     |     |
| ---- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
Enabled
| 1 00 | 09 TX Hold After Antenna Tuning |     | Off | On  |     |     |     |     |     |
| ---- | ------------------------------- | --- | --- | --- | --- | --- | --- | --- | --- |
| 1 00 | 10 Antenna Tuner During RX      |     | Off | On  |     |     |     |     |     |
Active
Active
|      |                                       |     |     |         | Active  | High +  |         | Low    |     |
| ---- | ------------------------------------- | --- | --- | ------- | ------- | ------- | ------- | ------ | --- |
|      |                                       |     |     | Active  | High +  | Relay   | Active  |        |     |
| 1 00 | 11 Linear Amplifier Control (HF Band) |     | Off |         |         |         |         | + TX   |     |
|      |                                       |     |     | High    | Relay   | & TX    | Low     |        |     |
|      |                                       |     |     |         | Control | Delay   |         | Delay  |     |
Control
Ctrl
Active
|     |     |     |     |     | Active  | High +  |     | Active  |     |
| --- | --- | --- | --- | --- | ------- | ------- | --- | ------- | --- |
Low
|      |                                           |     |     | Active  | High +  | Relay  | Active  |        |     |
| ---- | ----------------------------------------- | --- | --- | ------- | ------- | ------ | ------- | ------ | --- |
| 1 00 | 12 Linear Amplifier Control (50 MHz Band) |     | Off |         |         |        |         | + TX   |     |
|      |                                           |     |     | High    | Relay   | & TX   | Low     | Delay  |     |
|      |                                           |     |     |         | Control | Delay  |         |        |     |
Control
Ctrl
Up to
100 (in
| 1 00 | 13 Microphone Gain (FM Mode) |     |     | 1   | 2   | 3   | 4   | 5   |     |
| ---- | ---------------------------- | --- | --- | --- | --- | --- | --- | --- | --- |
steps
of 1)
| 1 00 | 14 PKS Polarity Reverse  |     | Off | On  |     |     |     |     |     |
| ---- | ------------------------ | --- | --- | --- | --- | --- | --- | --- | --- |
| 1 00 | 15 TX Inhibit While Busy |     | Off | On  |     |     |     |     |     |
CTCSS Unmute for Internal Speaker
| 1 00 | 16 (Main Band) |     | Mute | Unmute |     |     |     |     |     |
| ---- | -------------- | --- | ---- | ------ | --- | --- | --- | --- | --- |
CTCSS Unmute for Internal Speaker
| 1 00 | 17  |     | Mute | Unmute |     |     |     |     |     |
| ---- | --- | --- | ---- | ------ | --- | --- | --- | --- | --- |
(Sub Band)
| 1 00 | 18 MSQ Logic State       |     | Low | Open |     |      |       |      |     |
| ---- | ------------------------ | --- | --- | ---- | --- | ---- | ----- | ---- | --- |
| 1 00 | 19 SSQ Logic State       |     | Low | Open |     |      |       |      |     |
|      |                          |     |     |      |     |      | Busy- | Sql- |     |
| 1 00 | 20 MSQ Reverse Condition |     | Off | Busy | Sql | Send |       |      |     |
|      |                          |     |     |      |     |      | Send  | Send |     |
| 1 00 | 21 SSQ Reverse Condition |     | Off | Busy | Sql | Send | Busy- | Sql- |     |
|      |                          |     |     |      |     |      | Send  | Send |     |
Standby State Low Power
| 1 00 | 22  |     | Off | On  |     |     |     |     |     |
| ---- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
Consumption
| 1 00 | 23 Cooling Fan Control After Shutdown |     | Off     | On      |     |     |     |     |     |
| ---- | ------------------------------------- | --- | ------- | ------- | --- | --- | --- | --- | --- |
| 1 00 | 24 MSQ/PKS Pin Assignment             |     | Off     | On      |     |     |     |     |     |
| 1 00 | 25 External Display                   |     | Off     | On      |     |     |     |     |     |
| 1 00 | 26 Resolution (External Display)      |     | 800x600 | 840x480 |     |     |     |     |     |
— — — Touchscreen Calibration Does not correspond to a command
— — – Software License Agreement Does not correspond to a command
Important Notices Concerning Free
| — — | –   |     |     |     | Does not correspond to a command |     |     |     |     |
| --- | --- | --- | --- | --- | -------------------------------- | --- | --- | --- | --- |
Open Source
— – — About Various Software License  Does not correspond to a command
Agreements
– 26 –

PC Control Command referenCe guide
PF Key Allotment Lists
|                                  | Function        |              | ID   | Function                 |                   | ID   |
| -------------------------------- | --------------- | ------------ | ---- | ------------------------ | ----------------- | ---- |
|                                  |                 | Menus        |      | CW T. (Sub Band)         |                   | 1042 |
|                                  | Menu 00-00      |              | 0000 | FIL A/ SEL (Sub Band)    |                   | 1043 |
|                                  | Menu 00-01      |              | 0001 | FIL B/ SEL (Sub Band)    |                   | 1044 |
|                                  | t               |              | t    |                          |                   |      |
|                                  |                 |              |      | FIL C/ SEL (Sub Band)    |                   | 1045 |
|                                  | Menu 09-02      |              | 0902 | AGC SEL (Sub Band)       |                   | 1046 |
|                                  | Menu 09-03      |              | 0903 | AGC Slow (Sub Band)      |                   | 1047 |
|                                  |                 | Panel Switch |      | AGC Mid (Sub Band)       |                   | 1048 |
|                                  | AT/AT Tune      |              | 1000 | AGC Fast (Sub Band)      |                   | 1049 |
|                                  | VOX/ SEL        |              | 1001 | AGC Off (Sub Band)       |                   | 1050 |
|                                  | PROC/ SEL       |              | 1002 | NCH SEL (Sub Band)       |                   | 1051 |
|                                  | ANT1            |              | 1003 | A.NCH SEL (Sub Band)     |                   | 1052 |
|                                  | ANT2            |              | 1004 | BEF SEL (Sub Band)       |                   | 1053 |
|                                  | ANT3            |              | 1005 | NB1 SEL (Sub Band)       |                   | 1054 |
|                                  | ANT4            |              | 1006 | NB2 SEL (Sub Band)       |                   | 1055 |
|                                  | Data1/ SEL      |              | 1007 | NR1 SEL (Sub Band)       |                   | 1056 |
|                                  | Data2/ SEL      |              | 1008 | NR2 SEL (Sub Band)       |                   | 1057 |
|                                  | Data3/ SEL      |              | 1009 | APF SEL (Sub Band)       |                   | 1058 |
|                                  | RX (Main Band)  |              | 1010 | Mute (Sub Band)          |                   | 1059 |
|                                  | TX (Main Band)  |              | 1011 |                          | Special Functions |      |
|                                  | M>S             |              | 1012 | Voice1 (Main Band)       |                   | 1100 |
|                                  | M/S             |              | 1013 | Voice2                   |                   | 1101 |
|                                  | RX (Sub Band)   |              | 1014 | Voice3                   |                   | 1102 |
| TX (Sub Band)/ (Split Frequency) |                 |              | 1015 | Voice1 (Sub Band)        |                   | 1103 |
|                                  | TS-SET          |              | 1016 | DSP Monitor              |                   | 1104 |
|                                  | Main            |              | 1017 | RX Monitor               |                   | 1105 |
|                                  | Sub             |              | 1018 | TX Tune                  |                   | 1106 |
|                                  | M/V (Memory)    |              | 1019 | Data Send                |                   | 1107 |
|                                  | M.IN (Memory)   |              | 1020 | Send                     |                   | 1108 |
|                                  | M>V (Memory)    |              | 1021 | Data VOX/ SEL            |                   | 1109 |
| REC (Recorder)/ Full-time REC    |                 |              | 1022 | Message Memory CH1       |                   | 1110 |
|                                  | Stop (Recorder) |              | 1023 | Message Memory CH2       |                   | 1111 |
|                                  | Play (Recorder) |              | 1024 | Message Memory CH3       |                   | 1112 |
|                                  | S.DISP/ SEL     |              | 1025 | Message Memory CH4       |                   | 1113 |
| MR (Quick Memo)/ SEL             |                 |              | 1026 | Message Memory CH5       |                   | 1114 |
| MIN (Quick Memo)                 |                 |              | 1027 | Message Memory CH6       |                   | 1115 |
| CW T. (Main Band)                |                 |              | 1028 | Message Memory CH7       |                   | 1116 |
| FIL A/ SEL (Main Band)           |                 |              | 1029 | Message Memory CH8       |                   | 1117 |
| FIL B/ SEL (Main Band)           |                 |              | 1030 | Contest Number Decrement |                   | 1118 |
| FIL C/ SEL (Main Band)           |                 |              | 1031 | SWL                      |                   | 1119 |
| AGC SEL (Main Band)              |                 |              | 1032 | RF Scope                 |                   | 1120 |
| AGC Slow (Main Band)             |                 |              | 1033 | AF Scope                 |                   | 1121 |
| AGC Mid (Main Band)              |                 |              | 1034 | Waterfall                |                   | 1122 |
| AGC Fast (Main Band)             |                 |              | 1035 | Extended Memory Channel  |                   | 1123 |
| AGC Off (Main Band)              |                 |              | 1036 | DOWN Key (Microphone)    |                   | 1124 |
| NCH SEL (Main Band)              |                 |              | 1037 | UP Key (Microphone)      |                   | 1125 |
| A.NCH SEL (Main Band)            |                 |              | 1038 | Capture                  |                   | 1126 |
BEF SEL (Main Band) 1039 Safe Removal of USB Flash Drive 1127
| APF SEL (Main Band) |     |     | 1040 | Emergency Frequency |     | 1128 |
| ------------------- | --- | --- | ---- | ------------------- | --- | ---- |
| Mute (Main Band)    |     |     | 1041 | Off                 |     | 9999 |
– 27 –

PC Control Command referenCe guide
FA
| Main Band Frequency |     |     | Parameters: |
| ------------------- | --- | --- | ----------- |
P1
| 1 2 | 3 4 5 | 6 7 8 | 9 10   Frequency (11 digits in Hz) |
| --- | ----- | ----- | ---------------------------------- |
(For example, enter 00014195000 for 14.195 MHz.  (Blank digits
| F A P1 | P1 P1 P1 | P1 P1 P1 | P1  |
| ------ | -------- | -------- | --- |
must be entered as 0.) When calling an unregistered Memory
| Set      |          |          | Channel, the response is all spaces.) |
| -------- | -------- | -------- | ------------------------------------- |
| 11 12 13 | 14 15 16 | 17 18 19 | 20                                    |
P1 P1 P1 ; •  You can set the frequency even while in Memory Channel
mode, except when on an unassigned channel.
1 2 3 4 5 6 7 8 9 10 •  When configuring a standard channel, the frequency is
| Read |     |     | temporarily variable. |
| ---- | --- | --- | --------------------- |
| F A  | ;   |     |                       |
•  Configuration is possible when the frequency is within a section
defined channel.
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
•  The frequency set with this command is the frequency before
| F A P1 | P1 P1 P1 | P1 P1 P1 | P1 RIT/XIT is added. |
| ------ | -------- | -------- | -------------------- |
Answer
| 11 12 13 | 14 15 16 | 17 18 19 | 20          |
| -------- | -------- | -------- | ----------- |
| P1 P1 P1 | ;        |          |             |
| FB       |          |          | Parameters: |
Sub Band Frequency
P1
| 1 2 | 3 4 5 | 6 7 8 | 9 10   Frequency (11 digits in Hz) |
| --- | ----- | ----- | ---------------------------------- |
(For example, enter 00014195000 for 14.195 MHz.  (Blank digits
F B P1 P1 P1 P1 P1 P1 P1 P1 must be entered as 0.) When calling an unregistered Memory
Set
Channel, the response is all spaces.)
| 11 12 13 | 14 15 16 | 17 18 19 | 20  |
| -------- | -------- | -------- | --- |
P1 P1 P1 ; •  You can set the frequency even while in Memory Channel
mode, except when on an unassigned channel.
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
•  When configuring a standard channel, the frequency is
| Read |     |     | temporarily variable. |
| ---- | --- | --- | --------------------- |
| F B  | ;   |     |                       |
•  Configuration is possible when the frequency is within a section
| 1 2 | 3 4 5 | 6 7 8 | 9 10 defined channel. |
| --- | ----- | ----- | --------------------- |
•  The frequency set with this command is the frequency before
| F B P1 | P1 P1 P1 | P1 P1 P1 | P1 RIT/XIT is added. |
| ------ | -------- | -------- | -------------------- |
Answer
| 11 12 13 | 14 15 16 | 17 18 19 | 20  |
| -------- | -------- | -------- | --- |
| P1 P1 P1 | ;        |          |     |
FC
| Change the Frequency (Tuning Control) |     |     | Parameters: |
| ------------------------------------- | --- | --- | ----------- |
P1
| 1 2    | 3 4 5 | 6 7 8 | 9 10   0:  Main Band |
| ------ | ----- | ----- | -------------------- |
| Set    |       |       |   1:  Sub Band       |
| F C P1 | P2 P3 | ;     |                      |
P2
  0:  Up
  1:  Down
P3
  0:  Normal frequency step size
  1:  Double the frequency step size
  2:  5 times the frequency step size
  3:  10 times the frequency step size
  4:  50 times the frequency step size
  5:  100 times the frequency step size
| FL0 |     |     | Parameters: |
| --- | --- | --- | ----------- |
Select the Receive Filter
P1
| 1 2   | 3 4 5 | 6 7 8 | 9 10   0:  Main Band |
| ----- | ----- | ----- | -------------------- |
| Set   |       |       |   1:  Sub Band       |
| F L 0 | P1 P2 | ;     |                      |
P2
| 1 2 | 3 4 5 | 6 7 8 | 9 10   0:  A |
| --- | ----- | ----- | ------------ |
  1:  B
Read
| F L 0 | P1 ;  |       |   2:  C |
| ----- | ----- | ----- | ------- |
| 1 2   | 3 4 5 | 6 7 8 | 9 10    |
Answer
| F L 0 | P1 P2 | ;   |     |
| ----- | ----- | --- | --- |
– 28 –

PC Control Command referenCe guide
FL1
| Roofing Filter |     |     | Parameters: |
| -------------- | --- | --- | ----------- |
P1
| 1 2   | 3 4 5    | 6 7 8 | 9 10   0:  Main Band |
| ----- | -------- | ----- | -------------------- |
| Set   |          |       |   1:  Sub Band       |
| F L 1 | P1 P2 P3 | ;     |                      |
P2 (Receive Filter)
| 1 2   | 3 4 5 | 6 7 8 | 9 10   0:  A |
| ----- | ----- | ----- | ------------ |
| Read  |       |       |   1:  B      |
| F L 1 | P1 P2 | ;     |   2:  C      |
P3 (Roofing Filter)
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
  0:  Auto
| F L 1 | P1 P2 P3 | P4 P4 P4 | P4   1:  270 Hz |
| ----- | -------- | -------- | --------------- |
Answer   2:  500 Hz
| 11 12 13 | 14 15 16 | 17 18 19 | 20  |
| -------- | -------- | -------- | --- |
  3:  2.7 kHz
  4:  6 kHz
;
  5:  15 kHz (You cannot set the filter to a value of over 15 kHz
  while in FM mode.)
  6:  Additional Roofing Filter (You cannot select Additional
  Roofing Filter if “Bandwidth (Additional Roofing Filter)” is set to
  OFF in the Advanced Menu.)
(The P3 setting is invalid on the Sub Band; Auto is always
selected. Entering a value of 9 results in the initial value being
entered.)
P4 (Roofing Filter Bandwidth)
  0027 ~ 1500 (in steps of 10 Hz)
  •  When P3 is set to Auto, this parameter will tell you the
  bandwidth of the chosen roofing filter by the reception circuit.
| FL2 IF Filter Shape |     |     | Parameters: |
| ------------------- | --- | --- | ----------- |
P1
| 1 2 | 3 4 5 | 6 7 8 | 9 10   0:  Main Band |
| --- | ----- | ----- | -------------------- |
Set
| F L 2 | P1 P2 P3 | ;   |   1:  Sub Band |
| ----- | -------- | --- | -------------- |
P2
  0:  A
| 1 2   | 3 4 5 | 6 7 8 | 9 10    |
| ----- | ----- | ----- | ------- |
| Read  |       |       |   1:  B |
| F L 2 | P1 P2 | ;     |         |
  2:  C
| 1 2 | 3 4 5 | 6 7 8 | 9 10 P3 |
| --- | ----- | ----- | ------- |
  0:  Sharp
Answer
| F L 2 | P1 P2 P3 | ;   |   1:  Medium |
| ----- | -------- | --- | ------------ |
  2:  Soft
  3:  None (FM mode only)
(Entering a value of 9 results in the initial value being entered. FM
mode can read only.)
FL3
| AF Filter Type |     |     | Parameters: |
| -------------- | --- | --- | ----------- |
P1
| 1 2   | 3 4 5    | 6 7 8 | 9 10   0:  Main Band |
| ----- | -------- | ----- | -------------------- |
| Set   |          |       |   1:  Sub Band       |
| F L 3 | P1 P2 P3 | ;     |                      |
P2
| 1 2 | 3 4 5 | 6 7 8 | 9 10   0:  A |
| --- | ----- | ----- | ------------ |
  1:  B
Read
| F L 3 | P1 P2 | ;   |   2:  C |
| ----- | ----- | --- | ------- |
P3
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
  0:  Narrow
Answer
| F L 3 | P1 P2 P3 | ;   |   1:  Medium |
| ----- | -------- | --- | ------------ |
  2:  Wide
(Entering a value of 9 results in the initial value being entered.)
FS
| Fine Tuning |     |     | Parameters: |
| ----------- | --- | --- | ----------- |
P1
| 1 2    | 3 4 5 | 6 7 8 | 9 10   0:  Main Band |
| ------ | ----- | ----- | -------------------- |
| Set    |       |       |   1:  Sub Band       |
| F S P1 | P2 ;  |       |                      |
P2
| 1 2    | 3 4 5 | 6 7 8 | 9 10   0:  Fine Tuning OFF |
| ------ | ----- | ----- | -------------------------- |
| Read   |       |       |   1:  Fine Tuning ON       |
| F S P1 | ;     |       |                            |
| 1 2    | 3 4 5 | 6 7 8 | 9 10                       |
Answer
| F S P1 | P2 ; |     |     |
| ------ | ---- | --- | --- |
– 29 –

PC Control Command referenCe guide
FV
| Firmware Version |     |     | Parameters: |
| ---------------- | --- | --- | ----------- |
P1
1 2 3 4 5 6 7 8 9 10   Reads out the character string of the firmware version.
Read
| F V | ;   |     |     |
| --- | --- | --- | --- |
•  For example, for firmware version 1.00, it reads “FV1.00;”.
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
Answer
| F V P1 | P1 P1 P1 | ;   |             |
| ------ | -------- | --- | ----------- |
| FW     |          |     | Parameters: |
FM Normal/Narrow
P1
| 1 2    | 3 4 5 | 6 7 8 9 | 10   0:  Main Band |
| ------ | ----- | ------- | ------------------ |
| Set    |       |         |   1:  Sub Band     |
| F W P1 | P2 ;  |         |                    |
P2
| 1 2    | 3 4 5 | 6 7 8 9 | 10   0:  Normal |
| ------ | ----- | ------- | --------------- |
| Read   |       |         |   1:  Narrow    |
| F W P1 | ;     |         |                 |
•  This command can be used only in FM mode.
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
Answer
| F W P1               | P2 ; |     |             |
| -------------------- | ---- | --- | ----------- |
| GC AGC Time Constant |      |     | Parameters: |
P1
| 1 2 | 3 4 5 | 6 7 8 9 | 10   0:  Main Band |
| --- | ----- | ------- | ------------------ |
Set
  1:  Sub Band
| G C P1 | P2 ; |     | P2  |
| ------ | ---- | --- | --- |
  0:  AGC Off
| 1 2    | 3 4 5 | 6 7 8 9 | 10             |
| ------ | ----- | ------- | -------------- |
| Read   |       |         |   1:  AGC Slow |
| G C P1 | ;     |         |                |
  2:  AGC Mid
| 1 2 | 3 4 5 | 6 7 8 9 | 10   3:  AGC Fast |
| --- | ----- | ------- | ----------------- |
4:  AGC Off ? On (AGC returns to its Slow/Mid/Fast status
Answer
| G C P1 | P2 ; |     |   before turning Off.) |
| ------ | ---- | --- | ---------------------- |
•  This command cannot be performed in FM mode (an error
sounds).
•  Setting the AGC to AGC Off ? On will turn the AGC On and will
set the previous AGC status (Slow/Mid/Fast).
GT
| AGC Time Constant Preset |     |     | Parameters: |
| ------------------------ | --- | --- | ----------- |
P1
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
  0:  Main Band
| Set    |          |          |   1:  Sub Band |
| ------ | -------- | -------- | -------------- |
| G T P1 | P2 P2 P3 | P3 P4 P4 | ;              |
P2 (Slow Preset Value)
| 1 2 | 3 4 5 | 6 7 8 9 | 10   01 ~ 20 (in steps of 1) |
| --- | ----- | ------- | ---------------------------- |
Read (Entering a value of 99 results in the initial value being entered.)
| G T P1 | ;   |     | P3 (Mid Preset Value) |
| ------ | --- | --- | --------------------- |
  01 ~ 20 (in steps of 1)
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
(Entering a value of 99 results in the initial value being entered.)
Answer
| G T P1 | P2 P2 P3 | P3 P4 P4 | ; P4 (Fast Preset Value) |
| ------ | -------- | -------- | ------------------------ |
  01 ~ 20 (in steps of 1)
(Entering a value of 99 results in the initial value being entered.)
•  While the AGC is OFF, the GT command can still be read.
•  While in FM mode, the GT command cannot be set or read.
GT2
| AGC Time Constant Preset Copy |     |     | Parameters: |
| ----------------------------- | --- | --- | ----------- |
P1
| 1 2   | 3 4 5 | 6 7 8 9 | 10   0:  Main Band |
| ----- | ----- | ------- | ------------------ |
| Set   |       |         |   1:  Sub Band     |
| G T 2 | P1 ;  |         |                    |
| ID    |       |         | Parameters:        |
Transceiver ID Number
P1
| 1 2 | 3 4 5 | 6 7 8 9 | 10   022 |
| --- | ----- | ------- | -------- |
Read
| I D | ;     |         |     |
| --- | ----- | ------- | --- |
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
Answer
| I D P1 | P1 P1 | ;   |     |
| ------ | ----- | --- | --- |
– 30 –

PC Control Command referenCe guide
IF
| Read the Transceiver Status |     |     | Parameters: |
| --------------------------- | --- | --- | ----------- |
P1
1 2 3 4 5 6 7 8 9 10   11-digit displayed frequency of the Main band (for example,
| Read |     |     |   00014175000 is 14.175 MHz) |
| ---- | --- | --- | ---------------------------- |
| I F  | ;   |     |                              |
(When calling an unregistered Memory Channel, the response
consists of all spaces.)
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
P2
| I F P1 | P1 P1 P1 | P1 P1 P1 | P1   Spaces (5) |
| ------ | -------- | -------- | --------------- |
P3
| 11 12 | 13 14 15 | 16 17 18 19 | 20  |
| ----- | -------- | ----------- | --- |
  RIT/XIT frequency ±9990 Hz
P4
| P1 P1 P1 | P2 P2 P2 | P2 P2 P3 | P3  |
| -------- | -------- | -------- | --- |
  0:  RIT OFF
Answer
| 21 22 | 23 24 25 | 26 27 28 29 | 30   1:  RIT ON |
| ----- | -------- | ----------- | --------------- |
P5
| P3 P3 P3 | P4 P5 P6 | P7 P7 P8 | P9  |
| -------- | -------- | -------- | --- |
  0:  XIT OFF
  1:  XIT ON
| 31 32 | 33 34 35 | 36 37 38 39 | 40 P6, P7 |
| ----- | -------- | ----------- | --------- |
  Main band Memory Channel number (refer to the MC
| P10 P11 P12 | P13 P14 P14 | P15 ; |     |
| ----------- | ----------- | ----- | --- |
  command)
P8
  0:  Always 0
P9
  Main band operating mode (refer to the MD command)
P10
  Function (refer to the FR/FT commands)
P11
  0:  Always 0
P12
  0:  Simplex operation
  1:  Split operation
P13
  0:  Always 0
P14
  00:  Always 00
P15
  0:  Always 0
•  While the Auto Information (AI) function is ON, a response is
automatically sent when the RIT/XIT frequency is changed.
| IP0 |     |     | Parameters: |
| --- | --- | --- | ----------- |
DHCP
P1
| 1 2 | 3 4 5 | 6 7 8 | 9 10   0:  DHCP OFF |
| --- | ----- | ----- | ------------------- |
Set
  1:  DHCP ON
| I P | 0 P1 ; |     |     |
| --- | ------ | --- | --- |
P2 ~ P5
  001.001.001.001 ~ 223.223.223.223:  IP address (If no IP
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
Read   address is acquired when DHCP is turned ON, the IP address is
| I P | 0 ; |     |   replaced with hyphens: ---.---.---.---) |
| --- | --- | --- | ----------------------------------------- |
1 2 3 4 5 6 7 8 9 10 •  When DHCP is ON, the IP address acquired automatically is
I P 0 P1 P2 P2 P2 P3 P3 P3 output as a response. When DHCP is OFF, the set fixed IP
address is output as a response.
Answer
| 11 12    | 13 14 15 | 16 17 18 19 | 20  |
| -------- | -------- | ----------- | --- |
| P4 P4 P4 | P5 P5 P5 | ;           |     |
– 31 –

PC Control Command referenCe guide
IP1
| IP Address (Manual Configuration) |     |     | Parameters: |
| --------------------------------- | --- | --- | ----------- |
P1 ~ P4 (IP address)
| 1 2 | 3 4 5 | 6 7 8 | 9 10   001.000.000.000 ~ 223.255.255.255 |
| --- | ----- | ----- | ---------------------------------------- |
P5 ~ P8 (Subnet Mask address)
| I P | 1 P1 P1 P1 | P2 P2 P2 | P3  |
| --- | ---------- | -------- | --- |
  000.000.000.000 ~ 255.255.255.255
11 12 13 14 15 16 17 18 19 20 P9 ~ P12 (Default Gateway address)
  001.000.000.000 ~ 223.255.255.255
P3 P3 P4 P4 P4 P5 P5 P5 P6 P6 (If P9 ~ P12 are not set, they will become all blank.)
P13 ~ P16 (Priority DNS Server address)
| 21 22 | 23 24 25 | 26 27 28 | 29 30 |
| ----- | -------- | -------- | ----- |
  001.000.000.000 ~ 223.255.255.255
P6 P7 P7 P7 P8 P8 P8 P9 P9 P9 (If P13 ~ P16 are not set, they will become all blank.)
P17 ~ P20 (Secondary DNS Server address)
| 31 32 | 33 34 35 | 36 37 38 | 39 40 |
| ----- | -------- | -------- | ----- |
  001.000.000.000 ~ 223.255.255.255
| Set         |             |             | (If P17 ~ P20 are not set, they will become all blank.) |
| ----------- | ----------- | ----------- | ------------------------------------------------------- |
| P10 P10 P10 | P11 P11 P11 | P12 P12 P12 | P13                                                     |
| 41 42       | 43 44 45    | 46 47 48    | 49 50                                                   |
| P13 P13 P14 | P14 P14 P15 | P15 P15 P16 | P16                                                     |
| 51 52       | 53 54 55    | 56 57 58    | 59 60                                                   |
| P16 P17 P17 | P17 P18 P18 | P18 P19 P19 | P19                                                     |
| 61 62       | 63 64 65    | 66 67 68    | 69 70                                                   |
| P20 P20 P20 | ;           |             |                                                         |
| 1 2         | 3 4 5       | 6 7 8       | 9 10                                                    |
Read
| I P      | 1 ;        |          |       |
| -------- | ---------- | -------- | ----- |
| 1 2      | 3 4 5      | 6 7 8    | 9 10  |
| I P      | 1 P1 P1 P1 | P2 P2 P2 | P3    |
| 11 12    | 13 14 15   | 16 17 18 | 19 20 |
| P3 P3 P4 | P4 P4 P5   | P5 P5 P6 | P6    |
| 21 22    | 23 24 25   | 26 27 28 | 29 30 |
| P6 P7 P7 | P7 P8 P8   | P8 P9 P9 | P9    |
| 31 32    | 33 34 35   | 36 37 38 | 39 40 |
Answer
| P10 P10 P10 | P11 P11 P11 | P12 P12 P12 | P13         |
| ----------- | ----------- | ----------- | ----------- |
| 41 42       | 43 44 45    | 46 47 48    | 49 50       |
| P13 P13 P14 | P14 P14 P15 | P15 P15 P16 | P16         |
| 51 52       | 53 54 55    | 56 57 58    | 59 60       |
| P16 P17 P17 | P17 P18 P18 | P18 P19 P19 | P19         |
| 61 62       | 63 64 65    | 66 67 68    | 69 70       |
| P20 P20 P20 | ;           |             |             |
| IP2         |             |             | Parameters: |
MAC Address
P1 ~ P6
1 2 3 4 5 6 7 8 9 10   00 ~ FF:  MAC address (A ~ F entries must be capitalized)
Read
| I P | 2 ;        |          |      |
| --- | ---------- | -------- | ---- |
| 1 2 | 3 4 5      | 6 7 8    | 9 10 |
| I P | 2 P1 P1 P2 | P2 P3 P3 | P4   |
Answer
| 11 12    | 13 14 15 | 16 17 18 | 19 20 |
| -------- | -------- | -------- | ----- |
| P4 P5 P5 | P6 P6    | ;        |       |
– 32 –

PC Control Command referenCe guide
IP3
| ID and Password Management |     |     | Parameters: |     |     |     |
| -------------------------- | --- | --- | ----------- | --- | --- | --- |
P1
1 2 3 4 5 6 7 8 9 10   1 ~ 8:  Character string length of current ID
P2
| I P 3 | P1 P2 P3 | P4 P5 P5 | P5  |     |     |     |
| ----- | -------- | -------- | --- | --- | --- | --- |
  1 ~ 8:  Character string length of current password
| 11 12 13 | 14 15 16 | 17 18 19 | 20 P3 |     |     |     |
| -------- | -------- | -------- | ----- | --- | --- | --- |
  1 ~ 8:  Character string length of new ID
| P5 P5 P5 | P5 P5 P6 | P6 P6 P6 | P6 P4                                             |     |     |     |
| -------- | -------- | -------- | ------------------------------------------------- | --- | --- | --- |
| Set      |          |          |   1 ~ 8:  Character string length of new password |     |     |     |
| 21 22 23 | 24 25 26 | 27 28 29 | 30                                                |     |     |     |
P5
| P6 P6 P6 | P7 P7 P7 | P7 P7 P7 | P7   Up to 8 digits:  Current ID |     |     |     |
| -------- | -------- | -------- | -------------------------------- | --- | --- | --- |
P6
| 31 32 33 | 34 35 36 | 37 38 39 | 40  |     |     |     |
| -------- | -------- | -------- | --- | --- | --- | --- |
  Up to 8 digits:  Current password
P7
| P7 P8 P8 | P8 P8 P8 | P8 P8 P8 | ;   |     |     |     |
| -------- | -------- | -------- | --- | --- | --- | --- |
  Up to 8 digits:  New ID
| 1 2 | 3 4 5 | 6 7 8 | 9 10 P8 |     |     |     |
| --- | ----- | ----- | ------- | --- | --- | --- |
Read
  Up to 8 digits:  New password
I P 3 P9 ;
P9
  0:  Update failed
  1:  Update successful
(If the current ID and password do not match, the update fails.)
| KS  |     |     | Parameters: |     |     |     |
| --- | --- | --- | ----------- | --- | --- | --- |
Keying speed
P1
| 1 2 | 3 4 5 | 6 7 8 | 9 10   004 ~ 060 (in steps of 1) |     |     |     |
| --- | ----- | ----- | -------------------------------- | --- | --- | --- |
Set
| K S P1 | P1 P1 | ;     |      |     |     |     |
| ------ | ----- | ----- | ---- | --- | --- | --- |
| 1 2    | 3 4 5 | 6 7 8 | 9 10 |     |     |     |
Read
| K S | ;     |       |      |     |     |     |
| --- | ----- | ----- | ---- | --- | --- | --- |
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |
Answer
| K S P1 | P1 P1 | ;   |     |     |     |     |
| ------ | ----- | --- | --- | --- | --- | --- |
KY
| CW Keying |     |     | Parameters: |     |     |     |
| --------- | --- | --- | ----------- | --- | --- | --- |
P1
| 1 2 | 3 4 5 | 6 7 8 | 9 10    For Setting 1, always enter a space. |     |     |     |
| --- | ----- | ----- | -------------------------------------------- | --- | --- | --- |
   For Setting 2, entering 0 will cause Setting 1 to stop.  An error
| K Y P1 | P2 P2 P2 | P2 P2 P2 | P2  |     |     |     |
| ------ | -------- | -------- | --- | --- | --- | --- |
  will occur if any value other than 0 is entered.
| 11 12 13 | 14 15 16 | 17 18 19 | 20   0:  Character buffer space |     |     |     |
| -------- | -------- | -------- | ------------------------------- | --- | --- | --- |
| Set 1    |          |          |   1:  No character buffer space |     |     |     |
| P2 P2 P2 | P2 P2 P2 | P2 P2 P2 | P2                              |     |     |     |
P2
   Enter a character string for keying.
| 21 22 23 | 24 25 26 | 27 28 29 | 30  |     |     |     |
| -------- | -------- | -------- | --- | --- | --- | --- |
   The characters listed in the following table can be entered.
| P2 P2 P2 | P2 P2 P2 | P2 ;  |      |       |       |     |
| -------- | -------- | ----- | ---- | ----- | ----- | --- |
|          |          |       | A B  | C D E | F G H | I J |
| 1 2      | 3 4 5    | 6 7 8 | 9 10 |       |       |     |
| Set 2    |          |       | K L  | M N O | P Q R | S T |
| K Y P1   | ;        |       |      |       |       |     |
|          |          |       | U V  | W X Y | Z     |     |
| 1 2      | 3 4 5    | 6 7 8 | 9 10 |       |       |     |
| Read     |          |       | a b  | c d e | f g h | i j |
| K Y      | ;        |       |      |       |       |     |
|          |          |       | k l  | m n o | p q r | s t |
| 1 2      | 3 4 5    | 6 7 8 | 9 10 |       |       |     |
|          |          |       | u v  | w x y | z     |     |
Answer
| K Y P1 | ;   |     |         |        |       |     |
| ------ | --- | --- | ------- | ------ | ----- | --- |
|        |     |     | 0 1     | 2 3 4  | 5 6 7 | 8 9 |
|        |     |     | (space) | ' " (  | ) * + | , – |
|        |     |     | . /     | : = ?  | @     |     |
  Using abbreviations, you can enter the following symbols:
|     |     |     | Abbreviation | Symbol | Abbreviation | Symbol |
| --- | --- | --- | ------------ | ------ | ------------ | ------ |
|     |     |     | BT           | [      | SK           | >      |
|     |     |     | AR           | _      | KN           | ]      |
|     |     |     | AS           | <      | BK           | \      |
|     |     |     | HH           | #      | SN           | %      |
•  Parameter P2 has a fixed length of 24 bits.  Characters that
are left blank will be filled with spaces, but these spaces will
not be converted to morse code.  You can, however, prepare
an internal buffer that will allow you to send 25 or more
characters.
•  Although you can use lower-case letters as well as upper-
case letters for the P2 parameter, there is no distinction made
between them when sending the morse code.
•  You cannot enter a semicolon (;) for the P2 parameter.
– 33 –

PC Control Command referenCe guide
LK
| F.Lock |     |     | Parameters: |
| ------ | --- | --- | ----------- |
P1
| 1 2    | 3 4 5 | 6 7 8 9 | 10   0:  Main Band F.Lock OFF |
| ------ | ----- | ------- | ----------------------------- |
| Set    |       |         |   1:  Main Band F.Lock ON     |
| L K P1 | P2 ;  |         |                               |
P2
| 1 2 | 3 4 5 | 6 7 8 9 | 10   0:  Sub Band F.Lock OFF |
| --- | ----- | ------- | ---------------------------- |
Read   1:  Sub Band F.Lock ON
| L K | ;     |         |     |
| --- | ----- | ------- | --- |
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
Answer
| L K P1 | P2 ; |     |             |
| ------ | ---- | --- | ----------- |
| LM     |      |     | Parameters: |
Voice Message Recording
P1
| 1 2 | 3 4 5 | 6 7 8 9 | 10   1:  Channel 1 |
| --- | ----- | ------- | ------------------ |
Set
  2:  Channel 2
| L M P1 | P2 ; |     |     |
| ------ | ---- | --- | --- |
  3:  Channel 3
  4:  Channel 4
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
Read   5:  Channel 5
| L M | ;   |     |   6:  Channel 6 |
| --- | --- | --- | --------------- |
P2
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
Answer   0:  Recording is inactive (recording stops by the setting
  command)
| L M P1 | P2 P3 P3 | P3 ; |     |
| ------ | -------- | ---- | --- |
  1:  Recording is ready
  2:  Start recording (displays while recording by the response
  command)
  3:  Delete
P3
  000 ~ 100 (s):  Elapsed time of the sound recording
•  Invalid when the Voice Message List display is OFF. (Use the
PB0 command to turn the Voice Message List display ON/
OFF.)
•  The start of recording is possible only when recording is ready.
LP0
| Transmission Output Limiter |     |     | Parameters: |
| --------------------------- | --- | --- | ----------- |
P1
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
  005 ~ 200 (W)
Read
| L P 0 | ;   |     |     |
| ----- | --- | --- | --- |
•  The upper power limit level response is given, depending on
1 2 3 4 5 6 7 8 9 10 the current transmission frequency and mode.
Answer
| L P 0 | P1 P1 P1 | ;   |     |
| ----- | -------- | --- | --- |
LP1
| Transmission Output Limiter |     |     | Parameters: |
| --------------------------- | --- | --- | ----------- |
P1
1 2 3 4 5 6 7 8 9 10   0:  Transmission power upper limit setting other than while in
| Set   |          |          |   data mode |
| ----- | -------- | -------- | ----------- |
| L P 1 | P1 P2 P2 | P3 P3 P3 | ;           |
  1:  Transmission power upper limit setting for data mode
1 2 3 4 5 6 7 8 9 10   2:  Transmission power upper limit setting duting TX tuning
P2
Read
| L P 1 | P1 P2 P2 | ;   |   00:  1.8M band |
| ----- | -------- | --- | ---------------- |
  01:  3.5M band
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
  02:  5M band
Answer
| L P 1 | P1 P2 P2 | P3 P3 P3 | ;   03:  7M band |
| ----- | -------- | -------- | ---------------- |
  04:  10M band
  05:  14M band
  06:  18M band
  07:  21M band
  08:  24M band
  09:  28M band
  10:  50M band
P3
  005 ~ 200 (W)
(Entering a value of 99 results in the initial value being entered.)
– 34 –

PC Control Command referenCe guide
MA0
| Memory Channel Configuration |     |     | Parameters: |
| ---------------------------- | --- | --- | ----------- |
P1
1 2 3 4 5 6 7 8 9 10   000 ~ 119:  Channel Number (Channels P0 ~ P9 are
  represented as 100 ~ 109 and channels E0 ~ E9 are
| M A | 0 P1 P1 P1 | P2 P3 P3 | P3   represented as 110 ~ 119) |
| --- | ---------- | -------- | ------------------------------ |
P2
| 11 12 | 13 14 15 16 | 17 18 19 | 20  |
| ----- | ----------- | -------- | --- |
  0:  Simplex Memory channel
| P3 P3 P3 | P3 P3 P3 | P3 P3 P4 | P5   1:  Dual Memory channel |
| -------- | -------- | -------- | ---------------------------- |
  2:  Section defined Memory channel
| 21 22 | 23 24 25 26 | 27 28 29 | 30  |
| ----- | ----------- | -------- | --- |
(The memory channel type is decided while setting the P9 and
P10 values, so this parameter is ignored. Enter a dummy value.)
| P6 P7 P7 | P8 P8 P9 | P9 P9 P9 | P9  |
| -------- | -------- | -------- | --- |
P3
Set
31 32 33 34 35 36 37 38 39 40   Frequency 1 (11 digits in Hz.)
P4
P9 P9 P9 P9 P9 P9 P10 P11 P12 P13   Mode information for frequency 1 (refer to the P2 value of the
  OM command)
| 41 42 | 43 44 45 46 | 47 48 49 | 50  |
| ----- | ----------- | -------- | --- |
P5
P13 P14 P14 P15 P16 P17 P18 P18 P18 P18   0:  FM Wide for frequency 1
  1:  FM Narrow for frequency 1
| 51 52 | 53 54 55 56 | 57 58 59 | 60 P6 |
| ----- | ----------- | -------- | ----- |
  0:  FM Tone function OFF for frequency 1
| P18 P18 P18 | P18 P18 P18 | ;   |     |
| ----------- | ----------- | --- | --- |
  1:  Tone for frequency 1
| 1 2  | 3 4 5      | 6 7 8 | 9 10   2:  CTCSS for frequency 1 |
| ---- | ---------- | ----- | -------------------------------- |
| Read |            |       |   3:  Cross Tone for frequency 1 |
| M A  | 0 P1 P1 P1 | ;     |                                  |
P7
1 2 3 4 5 6 7 8 9 10   Tone frequency for frequency 1 (refer to the P2 value of the TN
  command)
| M A | 0 P1 P1 P1 | P2 P3 P3 | P3  |
| --- | ---------- | -------- | --- |
P8
  CTCSS frequency for frequency 1 (refer to the P2 value of the
| 11 12 | 13 14 15 16 | 17 18 19 | 20  |
| ----- | ----------- | -------- | --- |
  CN command)
| P3 P3 P3 | P3 P3 P3 | P3 P3 P4 | P5 P9 |
| -------- | -------- | -------- | ----- |
  Frequency 2 (11 digits in Hz. Blank digits must be entered
| 21 22 | 23 24 25 26 | 27 28 29 | 30   as 0.) |
| ----- | ----------- | -------- | ----------- |
P10
| P6 P7 P7 | P8 P8 P9 | P9 P9 P9 | P9  |
| -------- | -------- | -------- | --- |
  Mode information for frequency 2 (refer to the P2 value of the
Answer
| 31 32 | 33 34 35 36 | 37 38 39 | 40   OM command) |
| ----- | ----------- | -------- | ---------------- |
P11
P9 P9 P9 P9 P9 P9 P10 P11 P12 P13   0:  FM Wide for frequency 2
  1:  FM Narrow for frequency 2
| 41 42 | 43 44 45 46 | 47 48 49 | 50  |
| ----- | ----------- | -------- | --- |
P12
P13 P14 P14 P15 P16 P17 P18 P18 P18 P18   0:  FM Tone function OFF for frequency 2
  1:  Tone for frequency 2
| 51 52 | 53 54 55 56 | 57 58 59 | 60   2:  CTCSS for frequency 2 |
| ----- | ----------- | -------- | ------------------------------ |
  3:  Cross Tone for frequency 2
| P18 P18 P18 | P18 P18 P18 | ;   |     |
| ----------- | ----------- | --- | --- |
P13
  Tone frequency for frequency 2 (refer to the P2 value of the TN
  command)
P14
  CTCSS frequency for frequency 2 (refer to the P2 value of the
  CN command)
P15
  0:  Simplex
  1:  Split
P16
  0:  Dual reception OFF
  1:  Dual reception ON
P17
  1:  Scan Lockout OFF
  2:  Scan Lockout ON
P18
  Channel Name (Up to 10 digits.)
•  When setting the channel currently being accessed, the new
settings are reflected the next time that channel is accessed.
•  When the section defined memory channel is in the process of
being read, it cannot be set.
•  When reading a blank channel, parameters P2 to P18
becomes blank.
•  When reading a single memory channel, all parameters for
frequency 2 become 0.
– 35 –

PC Control Command referenCe guide
MA1
| Memory Channel Direct Entry |     |     | Parameters: |
| --------------------------- | --- | --- | ----------- |
P1
1 2 3 4 5 6 7 8 9 10   11 digit frequency in Hz. (Blank digits must be entered as 0.)
P2
| M A 1 | P1 P1 P1 | P1 P1 P1 | P1  |
| ----- | -------- | -------- | --- |
  Mode information (refer to the P2 value of the OM command)
Set
| 11 12 13 | 14 15 16 | 17 18 19 | 20 P3 |
| -------- | -------- | -------- | ----- |
  0:  FM Wide
| P1 P1 P1 | P1 P2 P3 | ;   |   1:  FM Narrow |
| -------- | -------- | --- | --------------- |
(In modes other than FM, this parameter is ignored.)
•  The frequency1 information of the memory channel which was
appointed when using this command is updated
•  When registering a new dual memory channel, use the MI
command.
•  The start and end frequencies are registered as the same
frequency when setting it at a section appointment memory
channel.
•  When the AI function is ON, a response can consist of the MA0
command.
| MA2 |     |     | Parameters: |
| --- | --- | --- | ----------- |
Memory Channel Name
P1
1 2 3 4 5 6 7 8 9 10   000 ~ 119:  Channel number (Channel numbers P00 ~ P09 are
  represented by 100 ~ 109.)
| M A 2 | P1 P1 P1 | P2 P3 P3 | P3  |
| ----- | -------- | -------- | --- |
P2
| Set      |          |          |   Space:  Always a space |
| -------- | -------- | -------- | ------------------------ |
| 11 12 13 | 14 15 16 | 17 18 19 | 20                       |
P3
| P3 P3 P3 | P3 P3 P3 | P3 ; |   10 digit channel name |
| -------- | -------- | ---- | ----------------------- |
•  Setting an unassigned channel causes an error.
•  When the AI function is ON, a response is provided by the MA0
command.
| MA3 |     |     | Parameters: |
| --- | --- | --- | ----------- |
Scan Lockout
P1
| 1 2 | 3 4 5 | 6 7 8 | 9 10   000 ~ 119:  Channel number |
| --- | ----- | ----- | --------------------------------- |
Set
P2
| M A 3 | P1 P1 P1 | P2 ; |     |
| ----- | -------- | ---- | --- |
  0:  Scan Lockout OFF
  1:  Scan Lockout ON
•  Setting an unassigned channel causes an error.
•  When the AI function is ON, a response is provided by the MA0
command.
MA4
| Channel Copy |     |     | Parameters: |
| ------------ | --- | --- | ----------- |
P1
| 1 2   | 3 4 5    | 6 7 8    | 9 10   000 ~ 119:  Original channel number |
| ----- | -------- | -------- | ------------------------------------------ |
| Set   |          |          | P2                                         |
| M A 4 | P1 P1 P1 | P2 P2 P2 | ;                                          |
  000 ~ 119:  Target channel number
•  If the original channel number is an unassigned channel, it
cannot be copied.
| MA5 |     |     | Parameters: |
| --- | --- | --- | ----------- |
Channel Deletion
P1
| 1 2 | 3 4 5 | 6 7 8 | 9 10   000 ~ 119:  Channel number |
| --- | ----- | ----- | --------------------------------- |
Set
| M A 5 | P1 P1 P1 | ;   |     |
| ----- | -------- | --- | --- |
MA6
| Section Defined Memory Channel End Frequency |     |     | Parameters: |
| -------------------------------------------- | --- | --- | ----------- |
P1
| 1 2 | 3 4 5 | 6 7 8 | 9 10   000 ~ 109:  Channel number |
| --- | ----- | ----- | --------------------------------- |
P2
| M A 6 | P1 P1 P1 | P2 P2 P2 | P2  |
| ----- | -------- | -------- | --- |
  11 digit frequency in Hz. (Blank digits must be entered as 0.)
Set
| 11 12 13 | 14 15 16 | 17 18 19 | 20  |
| -------- | -------- | -------- | --- |
•  You cannot set an unassigned channel.
| P2 P2 P2 | P2 P2 P2 | P2 ; |     |
| -------- | -------- | ---- | --- |
•  Use the MA1 or MI command to register a new section defined
memory channel (the start and end frequency are the same).
•  When the AI function is ON, a response is provided by the MA0
command.
– 36 –

PC Control Command referenCe guide
ME0 Popup Message 1 Parameters:
P1
1 2 3 4 5 6 7 8 9 10 3-digit message ID (refer to the Message ID table below)
Set P2
M E 0 P1 P1 P1 P2 P3 ;
0: Functions as the [ESC] key
1 2 3 4 5 6 7 8 9 10 1: Functions as the [F1] key
Read 2: Functions as the [F2] key
M E 0 ; 3: Functions as the [F3] key
4: Functions as the [F4] key
1 2 3 4 5 6 7 8 9 10
Answer 5: Functions as the [F5] key
M E 0 P1 P1 P1 ; 6: Functions as the [F6] key
7: Functions as the [F7] key
P3
0: Functions as a key press
1: Functions as a long key press (not used)
2: Functions as a key release (used when releasing [F-REC]
during the voice message recording screen)
• Operation of the F key which is specified with the setting
command for P2 differs every message. [?;] is not returned
even when pressing the F key to which no function is assigned.
Message ID Display
0 No message display
1 Unused
2 Extraordinary communication configuration frequency access display
3 AGC copy verification display (M > S)
4 AGC copy verification display (S > M)
5 AGC Off verification display
6 Equalizer copy verification display
7 Quick Memory all delete verification display
8 CW message (paddle) register queue display
9 CW message registering display
10 Voice message sound recording queue display
11 Voice message sound recording display
12 Voice message playback display
13 Voice message playback transmission display
14 Audio file playback display
15 Audio file playback NG display
16 File deletion verification display
17 Unused
18 Internal memory capacity insufficient display
19 COM connector operational modification display (normal mode)
20 COM connector operational modification display (MSQ/PKS mode)
21 Unused
22 Program timer configuration completion display
23 Clock unestablished display
24 Program timer start time approach display
25 Program timer finish time approach display
26 Sleep timer sleep approach display
27 Program timer recording display
28 Timer sound recording failure display
29 Data loading verification display (REC.FILE)
30 NTP day and time acquisition success display
31 NTP day and time acquisition failure display
32 Data loading verification display (RXEQ)
33 Data loading verification display (TXEQ)
34 Data loading verification display (Configuration Data)
35 Data loading completion display
36 Data loading completion (restart) display
– 37 –

PC Control Command referenCe guide
Message ID Display
37 Loading file NG display
38 Data loading failure display
39 Data retention verification display (RXEQ)
40 Data retention verification display (TXEQ)
41 Data retention verification display (RTTY)
42 ~ 47 Unused
48 Data retention verification display (PSK)
49 Data retention verification display (REC.FILE)
50 Data retention verification display (Configuration Data)
51 Data retention completion display
52 Format verification display
53 Unmount verification display
54 Unmount completion display
55 Reset run verification display (standard)
56 Reset run verification display (full)
57 Reset run verification display (VFO)
58 Reset run verification display (Memory Channel)
59 Reset run verification display (Menu)
60 Running the reset display
61 Processing display (whole)
62 Processing display (while NTP acquisition and configuration data writing out)
63 ~ 66 Unused
67 USB memory detection error display
68 USB bus power error display
69 Memory retention failure display
70 USB memory capacity insufficient/writing inhibited display
71 Temperature protection display
72 Frequency unlocking display
73 ~ 74 Unused
75 Program Timer day not yet specified alert warning
76 Unused
77 Program Timer time excess alert warning
78 Program Timer identical time alert warning
79 High temperature transmission protection display
80 Cooling fan malfunction detection display
81 AC/DC power source operational protection display
82 AC/DC power source high temperature detection shutdown posting display
83 ~ 86 Unused
87 Format failure display
88 Operation environmental data change display
89 File deletion failure display
90 Unused
91 USB memory unmount failure display
92 Unused
93 Firmware version mismatch data loading error display
94 Data damage detection error display
95 Unused
96 ~ 107 DSP error detection display
– 38 –

PC Control Command referenCe guide
ME1
| Popup Message 2 |     |     | Parameters: |
| --------------- | --- | --- | ----------- |
P1
1 2 3 4 5 6 7 8 9 10   3-digit message ID (refer to the Message ID table above)
| Set   |          |         | P2  |
| ----- | -------- | ------- | --- |
| M E 1 | P1 P1 P1 | P2 P3 ; |     |
  0:  Functions as the [ESC] key
| 1 2   | 3 4 5 | 6 7 8 9 | 10   1:  Functions as the [F1] key |
| ----- | ----- | ------- | ---------------------------------- |
| Read  |       |         |   2:  Functions as the [F2] key    |
| M E 1 | ;     |         |   3:  Functions as the [F3] key    |
  4:  Functions as the [F4] key
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
  5:  Functions as the [F5] key
Answer
| M E 1 | P1 P1 P1 | ;   |   6:  Functions as the [F6] key |
| ----- | -------- | --- | ------------------------------- |
  7:  Functions as the [F7] key
P3
  0:  Functions as a key press
  1:  Functions as a long key press
•  Operation of the F key which is specified with the setting
command for P2 differs every message. [?;] is not returned
even when pressing the F key where allocation of the operation
is not done.
•  In some situations, the messaged posted using the ME1
command is simultaneously posted with the message from the
ME0 command. In such a case, the ME1 message has priority.
MF
| Operation Environment Configuration |     |     | Parameters: |
| ----------------------------------- | --- | --- | ----------- |
P1
| 1 2    | 3 4 5 | 6 7 8 9 | 10   0:  Configuration A |
| ------ | ----- | ------- | ------------------------ |
| Set    |       |         |   1:  Configuration B    |
| M F P1 | ;     |         |                          |
1 2 3 4 5 6 7 8 9 10 •  When changing environments, the transceiver reboots, thus
the AI function turns OFF. As such, the MF command does not
Read
| M F | ;     |         | support automatic response. |
| --- | ----- | ------- | --------------------------- |
| 1 2 | 3 4 5 | 6 7 8 9 | 10                          |
Answer
| M F P1 | ;   |     |             |
| ------ | --- | --- | ----------- |
| MG     |     |     | Parameters: |
Microphone Gain
P1
| 1 2 | 3 4 5 | 6 7 8 9 | 10   000 ~ 255 (in steps of 1) |
| --- | ----- | ------- | ------------------------------ |
Set
| M G P1 | P1 P1 | ;   |     |
| ------ | ----- | --- | --- |
•  Configure the FM mode microphone gain using the Advanced
menu. (Refer to the EX command.)
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
Read
| M G | ;     |         |     |
| --- | ----- | ------- | --- |
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
Answer
| M G P1 | P1 P1 | ;   |     |
| ------ | ----- | --- | --- |
MI
| Microphone Gain |     |     | Parameters: |
| --------------- | --- | --- | ----------- |
P1
| 1 2    | 3 4 5    | 6 7 8 9 | 10   0:  Single memory channel |
| ------ | -------- | ------- | ------------------------------ |
| Set    |          |         |   1:  Dual memory channel      |
| M I P1 | P2 P2 P2 | ;       |                                |
(When registering to a section defined Memory channel, it is
registered to the section defined Memory channel regardless of
the setting of this parameter.)
P2
  000 ~ 119:  Channel number (Channel numbers P00 ~ P09
  are represented by 100 ~ 109. Channel numbers E00 ~ E09 are
  represented by 110 ~ 119.)
•  In the case where a blank channel is called, registration of the
memory channel is not possible.
•  When RX and TX of the sub side both turn OFF (in simplex
operation and during single reception state), or when
accessing a blank channel on the sub side, dual memory
channel cannot be registered.
•  With the section defined memory channel, the start and
end frequency are stored as the same frequency. The end
frequency is set using the MA7 command.
– 39 –

PC Control Command referenCe guide
ML
| TX Monitor Level |     |     | Parameters: |
| ---------------- | --- | --- | ----------- |
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10   000 ~ 255 (in steps of 1) |
| --- | ------- | ----- | ------------------------------ |
Set
| M L P1 | P1 P1 ; |       |     |
| ------ | ------- | ----- | --- |
| 1 2    | 3 4 5 6 | 7 8 9 | 10  |
Read
| M L | ;       |       |     |
| --- | ------- | ----- | --- |
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
Answer
| M L P1 | P1 P1 ; |     |             |
| ------ | ------- | --- | ----------- |
| MN     |         |     | Parameters: |
Memory Channel Number
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10   0:  Main Band |
| --- | ------- | ----- | ------------------ |
Set
  1:  Sub Band
| M N P1 | P2 P2 P2 | ;   |     |
| ------ | -------- | --- | --- |
P2
  000 ~ 119:  Channel number (Channel numbers P00 ~ P09 are
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
Read   represented by 100 ~ 109. Channel numbers E00 ~ E09 are
| M N P1 | ;       |       |   represented by 110 ~ 119.) |
| ------ | ------- | ----- | ---------------------------- |
| 1 2    | 3 4 5 6 | 7 8 9 | 10                           |
Answer
| M N P1 | P2 P2 P2 | ;   |     |
| ------ | -------- | --- | --- |
MO0
| TX Monitor |     |     | Parameters: |
| ---------- | --- | --- | ----------- |
P1
| 1 2   | 3 4 5 6 | 7 8 9 | 10   0:  TX Monitor Off |
| ----- | ------- | ----- | ----------------------- |
| Set   |         |       |   1:  TX Monitor On     |
| M O 0 | P1 ;    |       |                         |
| 1 2   | 3 4 5 6 | 7 8 9 | 10                      |
Read
| M O 0 | ;       |       |     |
| ----- | ------- | ----- | --- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10  |
Answer
| M O 0 | P1 ; |     |     |
| ----- | ---- | --- | --- |
MO1
| RX Monitor |     |     | Parameters: |
| ---------- | --- | --- | ----------- |
P1
| 1 2   | 3 4 5 6 | 7 8 9 | 10   0:  RX Monitor Off |
| ----- | ------- | ----- | ----------------------- |
| Set   |         |       |   1:  RX Monitor On     |
| M O 1 | P1 ;    |       |                         |
1 2 3 4 5 6 7 8 9 10 •  This setting command is for the operating band.
Read
| M O 1 | ;       |       |     |
| ----- | ------- | ----- | --- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10  |
Answer
| M O 1 | P1 ; |     |     |
| ----- | ---- | --- | --- |
MO2 Parameters:
DSP Monitor
P1
| 1 2   | 3 4 5 6 | 7 8 9 | 10   0:  DSP Monitor Off |
| ----- | ------- | ----- | ------------------------ |
| Set   |         |       |   1:  DSP Monitor On     |
| M O 2 | P1 ;    |       |                          |
•  This setting command is for the operating band.
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
Read
| M O 2 | ;       |       |     |
| ----- | ------- | ----- | --- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10  |
Answer
| M O 2 | P1 ; |     |     |
| ----- | ---- | --- | --- |
– 40 –

PC Control Command referenCe guide
MS
| Transmission Audio Entry Sound Generator Selection |     |     | Parameters: |
| -------------------------------------------------- | --- | --- | ----------- |
P1
1 2 3 4 5 6 7 8 9 10   0:  SS signal of SEND/PTT/REMOTE, ACC2 connector
| Set    |          |      |   1:  PKS signal of DATA SEND/ACC2 connector |
| ------ | -------- | ---- | -------------------------------------------- |
| M S P1 | P2 P3 P4 | P5 ; |                                              |
P2
| 1 2    | 3 4 5 | 6 7 8 9 | 10   0:  Microphone input transmission OFF |
| ------ | ----- | ------- | ------------------------------------------ |
| Read   |       |         |   1:  Microphone input transmission ON     |
| M S P1 | ;     |         | P3                                         |
  0:  ACC2 input transmission OFF
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
  1:  ACC2 input transmission ON
Answer
| M S P1 | P2 P3 P4 | P5 ; | P4  |
| ------ | -------- | ---- | --- |
  0:  USB-Audio input transmission OFF
  1:  USB-Audio input transmission ON
P5
  0:  Optical input transmission OFF
  1:  Optical input transmission ON
•  ACC2 input (P3) and USB-Audio input (P4) cannot both be ON
at the same time.
•  P2 ~ P5 cannot all be OFF at the same time.
•  The transmission sound source is appointed by P1 if P2 ~ P5
are all set as “9” and they are returned to their initial settings.
MT
| Meter Selection |     |     | Parameters: |
| --------------- | --- | --- | ----------- |
P1 (Meter Display Item)
| 1 2    | 3 4 5 | 6 7 8 9 | 10   0:  PO (Type 2, Type 3 only) |
| ------ | ----- | ------- | --------------------------------- |
| Set    |       |         |   1:  ALC (Type 2, Type 3 only)   |
| M T P1 | ;     |         |                                   |
  2:  SWR
| 1 2  | 3 4 5 | 6 7 8 9 | 10   3:  COMP |
| ---- | ----- | ------- | ------------- |
| Read |       |         |   4:  ID      |
| M T  | ;     |         |   5:  VD      |
  6:  TEMP (Type 1 only)
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
P2 (Meter Display Pattern)
Answer
| M T P1 | P2 ; |     |   0:  Type 1 |
| ------ | ---- | --- | ------------ |
  1:  Type 2
  2:  Type 3
  3:  Same meter as the Sub band (The pattern which is
displayed on the menu screen.)
(Even when setting P2 as Type 1 ~ Type 3, the display may
display the same meter as the Sub band. In this case, parameter
P2 is returned as 3.)
| MU  |     |     | Parameters: |
| --- | --- | --- | ----------- |
Mute
P1
| 1 2 | 3 4 5 | 6 7 8 9 | 10   0:  Main Band |
| --- | ----- | ------- | ------------------ |
Set
  1:  Sub Band
| M U P1 | P2 ; |     | P2  |
| ------ | ---- | --- | --- |
  0:  Mute OFF
| 1 2    | 3 4 5 | 6 7 8 9 | 10            |
| ------ | ----- | ------- | ------------- |
| Read   |       |         |   1:  Mute ON |
| M U P1 | ;     |         |               |
| 1 2    | 3 4 5 | 6 7 8 9 | 10            |
Answer
| M U P1 | P2 ; |     |     |
| ------ | ---- | --- | --- |
MV
| Memory Channel/VFO |     |     | Parameters: |
| ------------------ | --- | --- | ----------- |
P1
| 1 2    | 3 4 5 | 6 7 8 9 | 10   0:  Main Band |
| ------ | ----- | ------- | ------------------ |
| Set    |       |         |   1:  Sub Band     |
| M V P1 | P2 ;  |         |                    |
P2
| 1 2    | 3 4 5 | 6 7 8 9 | 10   0:  VFO Mode                |
| ------ | ----- | ------- | -------------------------------- |
| Read   |       |         |   1:  Single Memory Channel Mode |
| M V P1 | ;     |         |                                  |
  2:  Dual Memory Channel Mode
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
•  You cannot directly switch between Single and Dual Memory
Answer
M V P1 P2 ; Channel mode. Switch after returning to VFO mode.
– 41 –

PC Control Command referenCe guide
NB1
| Noise Blanker 1 |     |     | Parameters: |
| --------------- | --- | --- | ----------- |
P1
| 1 2   | 3 4 5 | 6 7 8 9 | 10   0:  Main Band |
| ----- | ----- | ------- | ------------------ |
| Set   |       |         |   1:  Sub Band     |
| N B 1 | P1 P2 | ;       |                    |
P2
| 1 2   | 3 4 5 | 6 7 8 9 | 10   0:  NB1 OFF |
| ----- | ----- | ------- | ---------------- |
| Read  |       |         |   1:  NB1 ON     |
| N B 1 | P1 ;  |         |                  |
| 1 2   | 3 4 5 | 6 7 8 9 | 10               |
Answer
| N B 1 | P1 P2 | ;   |     |
| ----- | ----- | --- | --- |
NB2 Parameters:
Noise Blanker 2
P1
| 1 2 | 3 4 5 | 6 7 8 9 | 10   0:  Main Band |
| --- | ----- | ------- | ------------------ |
Set
  1:  Sub Band
| N B 2 | P1 P2 | ;   |     |
| ----- | ----- | --- | --- |
P2
  0:  NB2 OFF
| 1 2   | 3 4 5 | 6 7 8 9 | 10           |
| ----- | ----- | ------- | ------------ |
| Read  |       |         |   1:  NB2 ON |
| N B 2 | P1 ;  |         |              |
| 1 2   | 3 4 5 | 6 7 8 9 | 10           |
Answer
| N B 2 | P1 P2 | ;   |     |
| ----- | ----- | --- | --- |
ND
| BEF Attenuation |     |     | Parameters: |
| --------------- | --- | --- | ----------- |
P1
| 1 2    | 3 4 5 | 6 7 8 9 | 10   0:  Main Band |
| ------ | ----- | ------- | ------------------ |
| Set    |       |         |   1:  Sub Band     |
| N D P1 | P2 P2 | ;       |                    |
P2
| 1 2    | 3 4 5 | 6 7 8 9 | 10   00:  20 dB |
| ------ | ----- | ------- | --------------- |
| Read   |       |         |   01:  40 dB    |
| N D P1 | ;     |         |                 |
  02:  60 dB
| 1 2 | 3 4 5 | 6 7 8 9 | 10   03:  80 dB |
| --- | ----- | ------- | --------------- |
(Entering a value of 99 results in the initial value being entered.)
Answer
| N D P1 | P2 P2 | ;   |     |
| ------ | ----- | --- | --- |
NL1
| Noise Blanker 1 Level |     |     | Parameters: |
| --------------------- | --- | --- | ----------- |
P1
| 1 2   | 3 4 5    | 6 7 8 9 | 10   0:  Main Band |
| ----- | -------- | ------- | ------------------ |
| Set   |          |         |   1:  Sub Band     |
| N L 1 | P1 P2 P2 | P2 ;    |                    |
P2
| 1 2  | 3 4 5 | 6 7 8 9 | 10   001 ~ 032 (Main Band) |
| ---- | ----- | ------- | -------------------------- |
| Read |       |         |   001 ~ 010 (Sub Band)     |
N L 1 P1 ; (Entering a value of 99 results in the initial value being entered
(Sub band only).)
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
Answer
| N L 1 | P1 P2 P2 | P2 ; |     |
| ----- | -------- | ---- | --- |
NL2 Parameters:
Noise Blanker 2 Level
P1
| 1 2   | 3 4 5    | 6 7 8 9 | 10   0:  Main Band |
| ----- | -------- | ------- | ------------------ |
| Set   |          |         |   1:  Sub Band     |
| N L 2 | P1 P2 P2 | P2 ;    |                    |
P2
  001 ~ 032 (Main Band)
| 1 2  | 3 4 5 | 6 7 8 9 | 10                     |
| ---- | ----- | ------- | ---------------------- |
| Read |       |         |   001 ~ 010 (Sub Band) |
N L 2 P1 ; (Entering a value of 99 results in the initial value being entered
(Sub band only).)
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
Answer
| N L 2 | P1 P2 P2 | P2 ; |     |
| ----- | -------- | ---- | --- |
NR
| Noise Reduction |     |     | Parameters: |
| --------------- | --- | --- | ----------- |
P1
| 1 2    | 3 4 5 | 6 7 8 9 | 10   0:  Main Band |
| ------ | ----- | ------- | ------------------ |
| Set    |       |         |   1:  Sub Band     |
| N R P1 | P2 ;  |         |                    |
P2
| 1 2    | 3 4 5 | 6 7 8 9 | 10   0:  NR OFF |
| ------ | ----- | ------- | --------------- |
| Read   |       |         |   1:  NR1 ON    |
| N R P1 | ;     |         |                 |
  2:  NR2 ON
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
Answer
| N R P1 | P2 ; |     |     |
| ------ | ---- | --- | --- |
– 42 –

PC Control Command referenCe guide
NS
| Auto Notch Tracking Speed |     |     | Parameters: |
| ------------------------- | --- | --- | ----------- |
P1
| 1 2    | 3 4 5 6 | 7 8 9 | 10   0:  Main Band |
| ------ | ------- | ----- | ------------------ |
| Set    |         |       |   1:  Sub Band     |
| N S P1 | P2 ;    |       |                    |
P2
| 1 2 | 3 4 5 6 | 7 8 9 | 10   0 (Slow) ~ 4 (Fast) |
| --- | ------- | ----- | ------------------------ |
Read (Entering a value of 9 results in the initial value being entered.)
| N S P1 | ;       |       |     |
| ------ | ------- | ----- | --- |
| 1 2    | 3 4 5 6 | 7 8 9 | 10  |
Answer
| N S P1 | P2 ; |     |             |
| ------ | ---- | --- | ----------- |
| NT     |      |     | Parameters: |
Notch, BEF
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10   0:  Main Band |
| --- | ------- | ----- | ------------------ |
Set
  1:  Sub Band
| N T P1 | P2 ; |     |     |
| ------ | ---- | --- | --- |
P2
  0:  Notch OFF
| 1 2    | 3 4 5 6 | 7 8 9 | 10                 |
| ------ | ------- | ----- | ------------------ |
| Read   |         |       |   1:  Auto Notch   |
| N T P1 | ;       |       |   2:  Manual Notch |
  3:  BEF
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
Answer
| N T P1 | P2 ; |     |     |
| ------ | ---- | --- | --- |
NW
| Notch Width, BEF Width |     |     | Parameters: |
| ---------------------- | --- | --- | ----------- |
P1
| 1 2    | 3 4 5 6  | 7 8 9 | 10   0:  Main Band |
| ------ | -------- | ----- | ------------------ |
| Set    |          |       |   1:  Sub Band     |
| N W P1 | P2 P3 P3 | ;     |                    |
P2
| 1 2    | 3 4 5 6 | 7 8 9 | 10   0:  Manual Notch |
| ------ | ------- | ----- | --------------------- |
| Read   |         |       |   1:  BEF             |
| N W P1 | P2 ;    |       |                       |
P3 (Manual Notch)
| 1 2 | 3 4 5 6 | 7 8 9 | 10   00:  Normal |
| --- | ------- | ----- | ---------------- |
  01:  Wide
Answer
| N W P1 | P2 P3 P3 | ;   | P3 (BEF) |
| ------ | -------- | --- | -------- |
  00:  300 Hz
  01:  400 Hz
  02:  500 Hz
  03:  600 Hz
  04:  700 Hz
  05:  800 Hz
  06:  900 Hz
  07:  1000 Hz
  08:  1100 Hz
  09:  1200 Hz
(Entering a value of 99 for the BEF parameter results in the initial
value being entered.)
•  When the function being changed is turned OFF, you cannot
change the bandwidth of the manual notch.
– 43 –

PC Control Command referenCe guide
OM
| Operating Mode |     |     | Parameters: |
| -------------- | --- | --- | ----------- |
P1
| 1 2    | 3 4 5 6 | 7 8 9 | 10   0:  Main Band |
| ------ | ------- | ----- | ------------------ |
| Set    |         |       |   1:  Sub Band     |
| O M P1 | P2 ;    |       |                    |
(This paramter is not used for the setting command. The
1 2 3 4 5 6 7 8 9 10 operating band is always used. Enter any value.)
P2
Read
| O M P1 | ;   |     |   0:  Unused |
| ------ | --- | --- | ------------ |
  1:  LSB
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
  2:  USB
Answer
| O M P1 | P2 ; |     |   3:  CW |
| ------ | ---- | --- | -------- |
  4:  FM
  5:  AM
  6:  FSK
  7:  CW-R
  8:  Unused
  9:  FSK-R
  A:  PSK
  B:  PSK-R
  C:  LSB-D1
  D:  USB-D1
  E:  FM-D1
  F:  AM-D1
  G:  LSB-D2
  H:  USB-D2
  I:  FM-D2
  J:  AM-D2
  K:  LSB-D3
  L:  USB-D3
  M:  FM-D3
  N:  AM-D3
| PA  |     |     | Parameters: |
| --- | --- | --- | ----------- |
Pre-amplifier
P1
| 1 2    | 3 4 5 6 | 7 8 9 | 10   0:  Main Band |
| ------ | ------- | ----- | ------------------ |
| Set    |         |       |   1:  Sub Band     |
| P A P1 | P2 ;    |       |                    |
P2
  0:  Pre-amp OFF
| 1 2  | 3 4 5 6 | 7 8 9 | 10               |
| ---- | ------- | ----- | ---------------- |
| Read |         |       |   1:  Pre-amp ON |
| P A  | ;       |       |                  |
| 1 2  | 3 4 5 6 | 7 8 9 | 10               |
Answer
| P A P1 | P2 ; |     |     |
| ------ | ---- | --- | --- |
PB0
| Voice Message List |     |     | Parameters: |
| ------------------ | --- | --- | ----------- |
P1
| 1 2   | 3 4 5 6 | 7 8 9 | 10   0:  List display OFF |
| ----- | ------- | ----- | ------------------------- |
| Set   |         |       |   1:  List display ON     |
| P B 0 | P1 ;    |       |                           |
| 1 2   | 3 4 5 6 | 7 8 9 | 10                        |
Read
| P B 0 | ;       |       |     |
| ----- | ------- | ----- | --- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10  |
Answer
| P B 0 | P1 ; |     |     |
| ----- | ---- | --- | --- |
– 44 –

PC Control Command referenCe guide
PB1
| Voice Message Playback, etc. |     |     | Parameters: |
| ---------------------------- | --- | --- | ----------- |
P1
| 1 2   | 3 4 5 | 6 7 8 9 | 10   1:  Playback Channel 1 |
| ----- | ----- | ------- | --------------------------- |
| Set   |       |         |   2:  Playback Channel 2    |
| P B 1 | P1 P2 | ;       |                             |
  3:  Playback Channel 3
| 1 2   | 3 4 5 | 6 7 8 9 | 10   4:  Playback Channel 4 |
| ----- | ----- | ------- | --------------------------- |
| Read  |       |         |   5:  Playback Channel 5    |
| P B 1 | ;     |         |   6:  Playback Channel 6    |
 P2 (Operation)
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
  0:  Stop
Answer
| P B 1 | P1 P2 | P3 P3 P3 ; |   1:  Begin Playback |
| ----- | ----- | ---------- | -------------------- |
  2:  Pause/Unpause
  3:  Fast Forward/ End Fast Forward
  4:  Rewind/ End Rewind
  5:  Begin Transmission Playback
  6:  Repeat Wait (response only)
P3
  000 ~ 100:  Playback elapsed time in seconds
(While paused, this parameter is 000.)
•  You cannot use this command while the Voice Message List
display (PB0) is OFF.
•  You cannot set additional operations for the P2 parameter
during the rewind and fast forward operations.
PB2 Parameters:
Voice Message Channel Registration State
P1
| 1 2   | 3 4 5 | 6 7 8 9 | 10   1:  Playback Channel 1 |
| ----- | ----- | ------- | --------------------------- |
| Read  |       |         |   2:  Playback Channel 2    |
| P B 2 | P1 ;  |         |                             |
  3:  Playback Channel 3
  4:  Playback Channel 4
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
Answer   5:  Playback Channel 5
| P B 2 | P1 P2 | P3 P3 P3 ; |   6:  Playback Channel 6 |
| ----- | ----- | ---------- | ------------------------ |
P2
  0:  Unregistered channel
  1:  Registered channel
P3
  000 ~ 100:  Registered time in seconds (while paused, this
  parameter is returned as 000)
•  You cannot use this command while the Voice Message List
display (PB0) is OFF.
•  The P3 parameter becomes 000 for unregistered channels.
| PB3 Voice Message Channel Repeat |     |     | Parameters: |
| -------------------------------- | --- | --- | ----------- |
P1
| 1 2 | 3 4 5 | 6 7 8 9 | 10   1:  Playback Channel 1 |
| --- | ----- | ------- | --------------------------- |
Set
| P B 3 | P1 P2 | ;   |   2:  Playback Channel 2 |
| ----- | ----- | --- | ------------------------ |
  3:  Playback Channel 3
| 1 2   | 3 4 5 | 6 7 8 9 | 10   4:  Playback Channel 4 |
| ----- | ----- | ------- | --------------------------- |
| Read  |       |         |   5:  Playback Channel 5    |
| P B 3 | P1 ;  |         |                             |
  6:  Playback Channel 6
| 1 2 | 3 4 5 | 6 7 8 9 | 10  P2 |
| --- | ----- | ------- | ------ |
  0:  Repeat OFF
Answer
| P B 3 | P1 P2 | ;   |   1:  Repeat ON |
| ----- | ----- | --- | --------------- |
•  You cannot use this command while the Voice Message List
display (PB0) is OFF.
•  You cannot set unregistered channels.
PB4
| Voice Message Channel Name |     |     | Parameters: |
| -------------------------- | --- | --- | ----------- |
P1
| 1 2   | 3 4 5 | 6 ~ 35 36 37 | 38   1:  Playback Channel 1 |
| ----- | ----- | ------------ | --------------------------- |
| Set   |       |              |   2:  Playback Channel 2    |
| P B 4 | P1 P2 | P3 ;         |                             |
  3:  Playback Channel 3
| 1 2   | 3 4 5 | 6 7 8 9 | 10   4:  Playback Channel 4 |
| ----- | ----- | ------- | --------------------------- |
| Read  |       |         |   5:  Playback Channel 5    |
| P B 4 | P1 ;  |         |   6:  Playback Channel 6    |
 P2
| 1 2 | 3 4 5 | 6 ~ 35 36 37 | 38  |
| --- | ----- | ------------ | --- |
  Always a space
Answer
| P B 4 | P1 P2 | P3 ; | P3  |
| ----- | ----- | ---- | --- |
  Up to 30 characters:  Channel name
•  You cannot use this command while the Voice Message List
display (PB0) is OFF.
•  You cannot set unregistered channels.
– 45 –

PC Control Command referenCe guide
PB5
| Voice Message Sound Recording Sound Generator |     |     | Parameters: |
| --------------------------------------------- | --- | --- | ----------- |
P1
| 1 2   | 3 4 5 | 6 7 8 9 | 10   0:  Microphone |
| ----- | ----- | ------- | ------------------- |
| Set   |       |         |   1:  ACC2          |
| P B 5 | P1 ;  |         |                     |
  2:  USB Audio
| 1 2 | 3 4 5 | 6 7 8 9 | 10   3:  Optical |
| --- | ----- | ------- | ---------------- |
Read
P B 5 ; •  You cannot use this command while the Voice Message List
display (PB0) is OFF.
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
Answer
| P B 5 | P1 ; |     |     |
| ----- | ---- | --- | --- |
PB6 Parameters:
Voice Message Sound Recording Total Time
P1
| 1 2 | 3 4 5 | 6 7 8 9 | 10   000 ~ 100:  Duration in seconds |
| --- | ----- | ------- | ------------------------------------ |
Read
| P B 6 | ;   |     |     |
| ----- | --- | --- | --- |
•  You cannot use this command while the Voice Message List
display (PB0) is OFF.
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
Answer
| P B 6           | P1 P1 P1 | ;   |             |
| --------------- | -------- | --- | ----------- |
| PC Output Power |          |     | Parameters: |
P1 (TS-990S)
| 1 2 | 3 4 5 | 6 7 8 9 | 10   005 ~ 200:  SSB/ CW/ FM/ FSK |
| --- | ----- | ------- | --------------------------------- |
Set
  005 ~ 050:  AM
| P C P1 | P1 P1 | ;   |     |
| ------ | ----- | --- | --- |
•  If a transmission output limiter is in use, the retrieved output
| 1 2  | 3 4 5 | 6 7 8 9 | 10                           |
| ---- | ----- | ------- | ---------------------------- |
| Read |       |         | power value will be limited. |
| P C  | ;     |         |                              |
| 1 2  | 3 4 5 | 6 7 8 9 | 10                           |
Answer
| P C P1 | P1 P1 | ;   |     |
| ------ | ----- | --- | --- |
PL
| Speech Processor Input/Output Level |     |     | Parameters: |
| ----------------------------------- | --- | --- | ----------- |
P1 (Input level)
| 1 2    | 3 4 5    | 6 7 8 9 | 10   000 (minimum) ~ 255 (maximum) |
| ------ | -------- | ------- | ---------------------------------- |
| Set    |          |         | P2 (Output level)                  |
| P L P1 | P1 P1 P2 | P2 P2 ; |                                    |
  000 (minimum) ~ 255 (maximum)
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
Read
| P L | ;     |         |     |
| --- | ----- | ------- | --- |
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
Answer
| P L P1 | P1 P1 P2 | P2 P2 ; |     |
| ------ | -------- | ------- | --- |
PR0 Parameters:
Speech Processor
P1
| 1 2   | 3 4 5 | 6 7 8 9 | 10   0:  Speech Processor OFF |
| ----- | ----- | ------- | ----------------------------- |
| Set   |       |         |   1:  Speech Processor ON     |
| P R 0 | P1 ;  |         |                               |
| 1 2   | 3 4 5 | 6 7 8 9 | 10                            |
Read
| P R 0 | ;     |         |     |
| ----- | ----- | ------- | --- |
| 1 2   | 3 4 5 | 6 7 8 9 | 10  |
Answer
| P R 0 | P1 ; |     |     |
| ----- | ---- | --- | --- |
PR1 Parameters:
Speech Processor Effect Type
P1
| 1 2 | 3 4 5 | 6 7 8 9 | 10   0:  Soft |
| --- | ----- | ------- | ------------- |
Set
  1:  Hard
| P R 1 | P1 ;  |         |     |
| ----- | ----- | ------- | --- |
| 1 2   | 3 4 5 | 6 7 8 9 | 10  |
Read
| P R 1 | ;     |         |     |
| ----- | ----- | ------- | --- |
| 1 2   | 3 4 5 | 6 7 8 9 | 10  |
Answer
| P R 1 | P1 ; |     |     |
| ----- | ---- | --- | --- |
– 46 –

PC Control Command referenCe guide
PS
| Power ON/ OFF |     |     | Parameters: |
| ------------- | --- | --- | ----------- |
P1
| 1 2    | 3 4 5 | 6 7 8 | 9 10   0:  Power OFF |
| ------ | ----- | ----- | -------------------- |
| Set    |       |       |   1:  Power ON       |
| P S P1 | ;     |       |                      |
  2:  Power Source OFF (end) during processing (response only)
1 2 3 4 5 6 7 8 9 10   3:  Power Source ON (activate) during processing (response
  only)
Read
P S ;   4:  During timer recording preparations (response only)
  5:  During timer recording operation (response only)
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
  6:  During timer recording cancellation confirmation display
Answer   (response only)
| P S P1 | ;   |     |     |
| ------ | --- | --- | --- |
•  While the transceiver is in economical standby mode, you
cannot use this command to turn the power ON/OFF.
•  When the transceiver is turned ON using this command, the
response command (PS1;) is output. The transceiver cannot
accept commands until activation is completed.
•  During timer recording preparations, you cannot perform
setting commands.
•  During timer recording operation, you cannot perform
commands other than ID, ME and PS.
PT
| Side Tone/Pitch Frequency |     |     | Parameters: |
| ------------------------- | --- | --- | ----------- |
P1
1 2 3 4 5 6 7 8 9 10   000 ~ 080:  300 Hz to 1100 Hz (in steps of 10 Hz)
Set
| P T P1 | P1 P1 | ;     |      |
| ------ | ----- | ----- | ---- |
| 1 2    | 3 4 5 | 6 7 8 | 9 10 |
Read
| P T | ;     |       |      |
| --- | ----- | ----- | ---- |
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
Answer
| P T P1 | P1 P1 | ;   |             |
| ------ | ----- | --- | ----------- |
| QA     |       |     | Parameters: |
Quick Memory Channel Information
P1
| 1 2    | 3 4 5 | 6 7 8 | 9 10   0 ~ 9:  Quick Memory Channel Number |
| ------ | ----- | ----- | ------------------------------------------ |
| Read   |       |       | P2                                         |
| Q A P1 | ;     |       |                                            |
  11-digit Main band frequency (Unused high-end digits will
  become 0.)
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
(When no information is available for a paremeter, it is returned
| Q A P1 | P2 P2 P2 | P2 P2 P2 | P2 as blank.) |
| ------ | -------- | -------- | ------------- |
P3
11 12 13 14 15 16 17 18 19 20   Main band mode (Refer to P2 of the MS command.)
Answer
(When no information is available for a paremeter, it is returned
| P2 P2 P2 | P2 P3 P4 | P4 P4 P4 | P4  |
| -------- | -------- | -------- | --- |
as blank.)
| 21 22 23 | 24 25 26 | 27 28 | 29 30 P4 |
| -------- | -------- | ----- | -------- |
  11-digit Sub band frequency (Unused high-end digits will
| P4 P4 P4 | P4 P4 P4 | P5 P6 P7 | ;   become 0.) |
| -------- | -------- | -------- | -------------- |
(When no information is available for a paremeter, it is returned
as blank.)
P5
  Sub band mode (Refer to P2 of the MS command.)
(When no information is available for a paremeter, it is returned
as blank.)
P6
  0:  Simplex
  1:  Split
(When no information is available for a paremeter, it is returned
as blank.)
P7
  0:  Dual Recpection OFF
  1:  Dual Recpection ON
(When no information is available for a paremeter, it is returned
as blank.)
•  Auto answer is not provided by the AI function.
| QD  |     |     | Parameters: |
| --- | --- | --- | ----------- |
Quick Memory All Delete
No parameters are used with this command.
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
Set
•  When the AI function is ON, a response is output when deleting
| Q D | ;   |     | the Quick Memory. |
| --- | --- | --- | ----------------- |
•  You cannot perform this command when Quick Memory mode
| 1 2  | 3 4 5 | 6 7 8 | 9 10                      |
| ---- | ----- | ----- | ------------------------- |
| Read |       |       | is OFF (an error occurs). |
| Q D  | ;     |       |                           |
– 47 –

PC Control Command referenCe guide
QI
| Writing the Quick Memory |     |     | Parameters: |
| ------------------------ | --- | --- | ----------- |
No parameters are used with this command.
| 1 2 | 3 4 5 6 | 7 8 9 | 10                                                  |
| --- | ------- | ----- | --------------------------------------------------- |
| Set |         |       | •  Performs the same function as pressing [Q-M.IN]. |
| Q I | ;       |       |                                                     |
•  When the AI function is ON, a response is output when writing
| 1 2 | 3 4 5 6 | 7 8 9 | 10 to the Quick Memory. |
| --- | ------- | ----- | ----------------------- |
Read
| Q I | ;   |     |             |
| --- | --- | --- | ----------- |
| QR  |     |     | Parameters: |
Quick Memory
P1
| 1 2    | 3 4 5 6 | 7 8 9 | 10   0:  Quick Memory OFF |
| ------ | ------- | ----- | ------------------------- |
| Set    |         |       |   1:  Quick Memory ON     |
| Q R P1 | P2 ;    |       |                           |
P2
| 1 2 | 3 4 5 6 | 7 8 9 | 10   0 ~ 9:  Quick Memory channel number |
| --- | ------- | ----- | ---------------------------------------- |
Read (If parameter P1=0, set parameter P2 to 0. When selecting Quick
Q R ; Memory ON but not setting a channel number, this setting is
blank.)
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
•  When configuring a value above the number of Quick Memory
Answer
| Q R P1 | P2 ; |     | channels set by the menu, an error occurs. |
| ------ | ---- | --- | ------------------------------------------ |
•  When specifying a blank channel, an error occurs.
RA
| Attenuator |     |     | Parameters: |
| ---------- | --- | --- | ----------- |
P1
| 1 2    | 3 4 5 6 | 7 8 9 | 10   0:  Main Band |
| ------ | ------- | ----- | ------------------ |
| Set    |         |       |   1:  Sub Band     |
| R A P1 | P2 ;    |       |                    |
(This parameter is invalid during the Setting command; the
1 2 3 4 5 6 7 8 9 10 operating band is always selected. Enter any value.)
P2
Read
| R A P1 | ;   |     |   0:  ATT OFF |
| ------ | --- | --- | ------------- |
  1:  -6 dB
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
  2:  -12 dB
Answer
| R A P1 | P2 ; |     |   3:  -18 dB |
| ------ | ---- | --- | ------------ |
| RC     |      |     | Parameters:  |
RIT/XIT Frequency Clear
No parameters are used with this command.
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
Set •  Clears the RIT/XIT frequency regardless if the RIT/XIT function
| R C | ;   |     |     |
| --- | --- | --- | --- |
is ON or OFF.
RD / RU
| RIT/XIT Frequency Up/ Down |     |     | Parameters: |
| -------------------------- | --- | --- | ----------- |
P1 (Set 2 command only)
| 1 2 | 3 4 5 6 | 7 8 9 | 10   00000 ~ 09999:  Frequency (in Hz) |
| --- | ------- | ----- | -------------------------------------- |
Set 1
| R D / U | ;   |     |     |
| ------- | --- | --- | --- |
•  Use setting 1 to adjust the frequency by 1 step.
1 2 3 4 5 6 7 8 9 10 •  The RU command is used to increase the frequency and the
RD command is used to decrease the frequency.
Set 2
R D / U P1 P1 P1 P1 P1 ; •  Use the setting 2 to set a RIT/XIT frequency via the P1
paramter. Use the RU command to enter a positive frequency
and the RD command to enter a negative frequency.
RE
| Recording Function |     |     | Parameters: |
| ------------------ | --- | --- | ----------- |
P1
| 1 2    | 3 4 5 6 | 7 8 9 | 10   0:  Recording/Playback stop                   |
| ------ | ------- | ----- | -------------------------------------------------- |
| Set    |         |       |   1:  Begin normal recording/recording in progress |
| R E P1 | ;       |       |                                                    |
  2:  Recording storage (setting only)
1 2 3 4 5 6 7 8 9 10   3:  Begin quick playback/playback in progress
| Read |     |     |   4:  Pause normal recording/resume recording |
| ---- | --- | --- | --------------------------------------------- |
| R E  | ;   |     |   5:  Pause quick playback/resume playback    |
  6:  Recording failure (response only)
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
  7:  Playback failure (response only)
Answer
R E P1 P2 P2 P2 ; (The AI function will not perform an auto response when a
recording or playback failure occurs due to the operation of the
transceiver.)
P2
  001 ~ 100:  Playback progression (000 when no playback is in
  progress.)
(The AI function performs an auto response every second for the
playback progression.)
– 48 –

PC Control Command referenCe guide
RF
| RIT/XIT Frequency Up/ Down |     |     | Parameters: |
| -------------------------- | --- | --- | ----------- |
P1 (RIT/XIT frequency direction)
| 1 2  | 3 4 5 | 6 7 8 9 | 10   0:  + direction |
| ---- | ----- | ------- | -------------------- |
| Read |       |         |   1:  – direction    |
| R F  | ;     |         |                      |
P2
| 1 2 | 3 4 5 | 6 7 8 9 | 10   0000 ~ 9999:  RIT/XIT frequency in Hz |
| --- | ----- | ------- | ------------------------------------------ |
Answer
| R F P1 | P2 P2 P2 | P2 ; |             |
| ------ | -------- | ---- | ----------- |
| RG     |          |      | Parameters: |
RF Gain
P1
| 1 2    | 3 4 5    | 6 7 8 9 | 10   0:  Main Band |
| ------ | -------- | ------- | ------------------ |
| Set    |          |         |   1:  Sub Band     |
| R G P1 | P2 P2 P2 | ;       |                    |
P1
| 1 2 | 3 4 5 | 6 7 8 9 | 10   000 ~ 255 (in steps of 1) |
| --- | ----- | ------- | ------------------------------ |
Read
| R G P1 | ;     |         |     |
| ------ | ----- | ------- | --- |
| 1 2    | 3 4 5 | 6 7 8 9 | 10  |
Answer
| R G P1                      | P2 P2 P2 | ;   |             |
| --------------------------- | -------- | --- | ----------- |
| RL1 Noise Reduction 1 Level |          |     | Parameters: |
P1
| 1 2 | 3 4 5 | 6 7 8 9 | 10   0:  Main Band |
| --- | ----- | ------- | ------------------ |
Set
  1:  Sub Band
| R L 1 | P1 P2 P2 | ;   | P2 (NR1 level) |
| ----- | -------- | --- | -------------- |
  01 ~ 10
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
Read (Entering a value of 99 results in the initial value being entered
| R L 1 | P1 ; |     |     |
| ----- | ---- | --- | --- |
(Sub band only).)
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
Answer
| R L 1 | P1 P2 P2 | ;   |     |
| ----- | -------- | --- | --- |
RL2
| Noise Reduction 2 Level |     |     | Parameters: |
| ----------------------- | --- | --- | ----------- |
P1
| 1 2   | 3 4 5    | 6 7 8 9 | 10   0:  Main Band |
| ----- | -------- | ------- | ------------------ |
| Set   |          |         |   1:  Sub Band     |
| R L 2 | P1 P2 P2 | ;       |                    |
P2 (NR2 level)
| 1 2 | 3 4 5 | 6 7 8 9 | 10   00 (2 ms) ~ 09 (20 ms) |
| --- | ----- | ------- | --------------------------- |
Read (Entering a value of 99 results in the initial value being entered
| R L 2 | P1 ;  |         | (Sub band only).) |
| ----- | ----- | ------- | ----------------- |
| 1 2   | 3 4 5 | 6 7 8 9 | 10                |
Answer
| R L 2 | P1 P2 P2 | ;   |             |
| ----- | -------- | --- | ----------- |
| RM    |          |     | Parameters: |
Meter
P1
| 1 2    | 3 4 5 | 6 7 8 9 | 10   1:  ALC |
| ------ | ----- | ------- | ------------ |
| Set    |       |         |   2:  SWR    |
| R M P1 | P2 ;  |         |              |
  3:  COMP
| 1 2 | 3 4 5 | 6 7 8 9 | 10   4:  ID |
| --- | ----- | ------- | ----------- |
  5:  VD
Read
| R M | ;   |     |   6:  TEMP |
| --- | --- | --- | ---------- |
P2 (Read Setting)
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
Answer   0:  Do not read
| R M P1 | P3 P3 P3 | P3 ; |   1:  Read |
| ------ | -------- | ---- | ---------- |
(When turning the power ON, all meters are reset to “do not
read”.)
P3 (Meter oscillation)
  0000 ~ 0070:  Meter value in dots
(This value shows the oscillation (number of dots) of the
transceiver digital meter.)
•  The meter value of the meter type (multi data input is possible)
which has been set, is output.
•  You can set the type of meter to be displayed using the MT
command.
•  The ALC meter value is output during VGS recording and
standby.
– 49 –

PC Control Command referenCe guide
RT
| RIT ON/OFF |     |     | Parameters: |
| ---------- | --- | --- | ----------- |
P1
| 1 2    | 3 4 5 6 | 7 8 9 | 10   0:  RIT OFF |
| ------ | ------- | ----- | ---------------- |
| Set    |         |       |   1:  RIT ON     |
| R T P1 | ;       |       |                  |
| 1 2    | 3 4 5 6 | 7 8 9 | 10               |
Read
| R T | ;       |       |     |
| --- | ------- | ----- | --- |
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
Answer
| R T P1 | ;   |     |             |
| ------ | --- | --- | ----------- |
| RX     |     |     | Parameters: |
Receiver Function Status
No parameters are used with this command.
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
Set
•  A response is output only when the AI function is working.
| R X | ;       |       |     |
| --- | ------- | ----- | --- |
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
Answer
| R X                  | ;   |     |             |
| -------------------- | --- | --- | ----------- |
| SB Sub Band Receiver |     |     | Parameters: |
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10   0:  OFF |
| --- | ------- | ----- | ------------ |
Set
  1:  ON
| S B P1 | ;       |       |     |
| ------ | ------- | ----- | --- |
| 1 2    | 3 4 5 6 | 7 8 9 | 10  |
Read
| S B | ;       |       |     |
| --- | ------- | ----- | --- |
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
Answer
| S B P1 | ;   |     |     |
| ------ | --- | --- | --- |
SC0
| Scan |     |     | Parameters: |
| ---- | --- | --- | ----------- |
P1 (Setting only)
| 1 2   | 3 4 5 6 | 7 8 9 | 10   0:  Scan OFF |
| ----- | ------- | ----- | ----------------- |
| Set   |         |       |   1:  Scan ON     |
| S C 0 | P1 ;    |       |                   |
P2 (Scan status)
| 1 2   | 3 4 5 6 | 7 8 9 | 10   0:  Scan OFF         |
| ----- | ------- | ----- | ------------------------- |
| Read  |         |       |   1:  Scan ON (Main Band) |
| S C 0 | ;       |       |                           |
  2:  Scan ON (Sub Band)
P3
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
  0:  Outside the Slow Scan frequency range
Answer
| S C 0 | P2 P3 ; |     |   1:  Inside the Slow Scan frequency range |
| ----- | ------- | --- | ------------------------------------------ |
(Other than Program Scan, it is always 0.)
SC1 Parameters:
Scan Speed
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10   1 ~ 9:  Scan speed |
| --- | ------- | ----- | ----------------------- |
Set
| S C 1 | P1 ;    |       |     |
| ----- | ------- | ----- | --- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10  |
Read
| S C 1 | ;       |       |     |
| ----- | ------- | ----- | --- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10  |
Answer
| S C 1 | P1 ; |     |     |
| ----- | ---- | --- | --- |
– 50 –

PC Control Command referenCe guide
SC2
| Tone Scan/ CTCSS Scan |     |     | Parameters: |
| --------------------- | --- | --- | ----------- |
P1
| 1 2   | 3 4 5 | 6 7 8 9 | 10   0:  Main Band |
| ----- | ----- | ------- | ------------------ |
| Set   |       |         |   1:  Sub Band     |
| S C 2 | P1 P2 | ;       |                    |
P2
| 1 2   | 3 4 5 | 6 7 8 9 | 10   0:  Tone/CTCSS Scan OFF |
| ----- | ----- | ------- | ---------------------------- |
| Read  |       |         |   1:  Tone Scan              |
| S C 2 | P1 ;  |         |   2:  CTCSS Scan             |
| 1 2   | 3 4 5 | 6 7 8 9 | 10                           |
•  You can perform the setting when the scan operating band is in
Answer
| S C 2 | P1 P2 | ;   | FM mode. |
| ----- | ----- | --- | -------- |
•  The Tone function turns ON automatically when performing
Tone Scan with this command.
•  The CTCSS function turns ON automatically when performing
CTCSS Scan with this command.
SD
| Break-in Delay Time |     |     | Parameters: |
| ------------------- | --- | --- | ----------- |
P1
| 1 2 | 3 4 5 | 6 7 8 9 | 10   0050 ~ 1000 (ms) (in steps of 50) |
| --- | ----- | ------- | -------------------------------------- |
Set
| S D P1 | P1 P1 P1 | ;   |     |
| ------ | -------- | --- | --- |
•  An entered value that does not match the 50 ms step value will
1 2 3 4 5 6 7 8 9 10 be rounded down to the nearest 50 ms step.
Read
| S D | ;     |         |     |
| --- | ----- | ------- | --- |
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
Answer
| S D P1 | P1 P1 P1 | ;   |     |
| ------ | -------- | --- | --- |
SE0 Parameters:
Preselector ON/OFF
P1
| 1 2   | 3 4 5 | 6 7 8 9 | 10   0:  Preselector OFF |
| ----- | ----- | ------- | ------------------------ |
| Set   |       |         |   1:  Preselector ON     |
| S E 0 | P1 ;  |         |                          |
| 1 2   | 3 4 5 | 6 7 8 9 | 10                       |
Read
| S E 0 | ;     |         |     |
| ----- | ----- | ------- | --- |
| 1 2   | 3 4 5 | 6 7 8 9 | 10  |
Answer
| S E 0 | P1 ; |     |     |
| ----- | ---- | --- | --- |
SE1
| Preselector Band Shift |     |     | Parameters: |
| ---------------------- | --- | --- | ----------- |
P1 (Band shift)
| 1 2 | 3 4 5 | 6 7 8 9 | 10   00 ~ 40 (in steps of 1) |
| --- | ----- | ------- | ---------------------------- |
Set (The band shift center is 20. When setting the P1 parameter
| S E 1 | P1 P1 | ;   |     |
| ----- | ----- | --- | --- |
to 99, it returns to the initial value (center). Setting cannot be
1 2 3 4 5 6 7 8 9 10 performed when the main band frequency is on a preselector
non-operation band. When reading on a non-operation band, the
Read
| S E 1 | ;   |     | center value is returned.) |
| ----- | --- | --- | -------------------------- |
P2
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
  00:  1.8 MHz Band
Answer   01:  3.5 MHz Band
| S E 1 | P1 P1 P2 | P2 ; |     |
| ----- | -------- | ---- | --- |
  02:  5 MHz Band
  03:  7 MHz Band
  04:  10 MHz Band
  05:  14 MHz Band
  06:  18 MHz Band
  07:  21 MHz Band
  08:  24 MHz Band
  09:  28 MHz Band
  10:  Preselector inoperative band
– 51 –

PC Control Command referenCe guide
SH
| Receive Filter High-cut Frequency/ Shift Frequency |     |     | Parameters: |     |     |
| -------------------------------------------------- | --- | --- | ----------- | --- | --- |
P1
| 1 2    | 3 4 5 6 | 7 8 9 | 10   0:  Main Band |     |     |
| ------ | ------- | ----- | ------------------ | --- | --- |
| Set    |         |       |   1:  Sub Band     |     |     |
| S H P1 | P2 P2 ; |       |                    |     |     |
P2 (High-cut Frequency ID/ Shift Frequency ID)
| 1 2    | 3 4 5 6 | 7 8 9 | 10    |                     |                  |
| ------ | ------- | ----- | ----- | ------------------- | ---------------- |
|        |         |       |       | High-cut Freq. (Hz) | Shift Freq. (Hz) |
| Read   |         |       | P2    |                     |                  |
| S H P1 | ;       |       |       |                     |                  |
|        |         |       |       | AM Other            | SSB CW           |
| 1 2    | 3 4 5 6 | 7 8 9 | 10 00 | 2500 1000           | 1000 -800        |
Answer
| S H P1 | P2 P2 ; |     | 01  | 3000 1200 | 1100 -750 |
| ------ | ------- | --- | --- | --------- | --------- |
|        |         |     | 02  | 4000 1400 | 1200 -700 |
|        |         |     | 03  | 5000 1600 | 1300 -650 |
|        |         |     | 04  | 1800      | 1400 -600 |
|        |         |     | 05  | 2000      | 1500 -550 |
|        |         |     | 06  | 2200      | 1600 -500 |
|        |         |     | 07  | 2400      | 1700 -450 |
|        |         |     | 08  | 2600      | 1800 -400 |
|        |         |     | 09  | 2800      | 1900 -350 |
|        |         |     | 10  | 3000      | 2000 -300 |
|        |         |     | 11  | 3400      | 2100 -250 |
|        |         |     | 12  | 4000      | 2210 -200 |
13 5000 -150
14 -100
15 -50
16 0
17 50
18 100
19 150
20 200
21 250
22 300
23 350
24 400
25 450
26 500
27 550
28 600
29 650
30 700
31 750
32 800
(An error occurs when entering an ID with no assigned frequency
for the setting command. Entering a value of 99 results in the
initial value being entered.)
– 52 –

PC Control Command referenCe guide
SL
| Receive Filter Low-cut Frequency/ Wide Frequency |     |     |     | Parameters: |     |     |     |     |     |     |
| ------------------------------------------------ | --- | --- | --- | ----------- | --- | --- | --- | --- | --- | --- |
P1
| 1 2    | 3 4 5 6 | 7 8 9 | 10  |   0:  Main Band |     |     |     |     |     |     |
| ------ | ------- | ----- | --- | --------------- | --- | --- | --- | --- | --- | --- |
| Set    |         |       |     |   1:  Sub Band  |     |     |     |     |     |     |
| S L P1 | P2 P2 ; |       |     |                 |     |     |     |     |     |     |
P2 (Low-cut Frequency ID/ Wide Frequency ID)
| 1 2    | 3 4 5 6 | 7 8 9 | 10  |     |                    |       |     |                 |     |     |
| ------ | ------- | ----- | --- | --- | ------------------ | ----- | --- | --------------- | --- | --- |
|        |         |       |     |     | Low-cut Freq. (Hz) |       |     | Wide Freq. (Hz) |     |     |
| Read   |         |       |     | P2  |                    |       |     |                 |     |     |
| S L P1 | ;       |       |     |     |                    |       |     |                 |     |     |
|        |         |       |     |     | AM                 | Other | SSB | CW              | FSK | PSK |
| 1 2    | 3 4 5 6 | 7 8 9 | 10  | 00  | 0                  | 0     | 50  | 50              | 250 | 50  |
Answer
| S L P1 | P2 P2 ; |     |     | 01  | 100 | 50   | 80   | 80   | 300  | 80   |
| ------ | ------- | --- | --- | --- | --- | ---- | ---- | ---- | ---- | ---- |
|        |         |     |     | 02  | 200 | 100  | 100  | 100  | 400  | 100  |
|        |         |     |     | 03  | 300 | 200  | 150  | 150  | 500  | 150  |
|        |         |     |     | 04  |     | 300  | 200  | 200  | 1000 | 200  |
|        |         |     |     | 05  |     | 400  | 250  | 250  | 1500 | 250  |
|        |         |     |     | 06  |     | 500  | 300  | 300  |      | 300  |
|        |         |     |     | 07  |     | 600  | 400  | 400  |      | 400  |
|        |         |     |     | 08  |     | 700  | 500  | 500  |      | 500  |
|        |         |     |     | 09  |     | 800  | 600  | 600  |      | 600  |
|        |         |     |     | 10  |     | 900  | 1000 | 1000 |      | 1000 |
|        |         |     |     | 11  |     | 1000 | 1500 | 1500 |      | 1500 |
|        |         |     |     | 12  |     |      | 2000 | 2000 |      |      |
|        |         |     |     | 13  |     |      | 2200 | 2500 |      |      |
|        |         |     |     | 14  |     |      | 2400 |      |      |      |
|        |         |     |     | 15  |     |      | 2600 |      |      |      |
|        |         |     |     | 16  |     |      | 2800 |      |      |      |
|        |         |     |     | 17  |     |      | 3000 |      |      |      |
(An error occurs when entering an ID with no assigned frequency
for the setting command. Entering a value of 99 results in the
initial value being entered.)
SM
| S-Meter/Power Meter |     |     |     | Parameters: |     |     |     |     |     |     |
| ------------------- | --- | --- | --- | ----------- | --- | --- | --- | --- | --- | --- |
P1
| 1 2    | 3 4 5 6 | 7 8 9 | 10  |   0:  Main Band |     |     |     |     |     |     |
| ------ | ------- | ----- | --- | --------------- | --- | --- | --- | --- | --- | --- |
| Read   |         |       |     |   1:  Sub Band  |     |     |     |     |     |     |
| S M P1 | ;       |       |     |                 |     |     |     |     |     |     |
P2 (Meter oscillation)
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |   0000 ~ 0070:  Meter value (in dots) |     |     |     |     |     |     |
| --- | ------- | ----- | --- | ------------------------------------- | --- | --- | --- | --- | --- | --- |
Answer (This value shows the oscillation (number of dots) of the
S M P1 P2 P2 P2 P2 ; transceiver digital meter. The SM command reads the S-meter
during reception and the power meter during transmission. While
receiving, the Sub band value is returned as 0000.)
SP
| Split Operation Frequency Setting |     |     |     | Parameters: |     |     |     |     |     |     |
| --------------------------------- | --- | --- | --- | ----------- | --- | --- | --- | --- | --- | --- |
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |     |     |     |     |     |     |     |
| --- | ------- | ----- | --- | --- | --- | --- | --- | --- | --- | --- |
  0:  During no opertaion/ Complete the setting
| Set 1  |     |     |     |   1:  During the setting/ Start the setting |     |     |     |     |     |     |
| ------ | --- | --- | --- | ------------------------------------------- | --- | --- | --- | --- | --- | --- |
| S P P1 | ;   |     |     |                                             |     |     |     |     |     |     |
  2:  Cancel the setting (Set only)
1 2 3 4 5 6 7 8 9 10 (When using Setting 2, set the P1 parameter to 0. The “SPLIT”
| Set 2  |         |     |     | LED blinks during this setting.) |     |     |     |     |     |     |
| ------ | ------- | --- | --- | -------------------------------- | --- | --- | --- | --- | --- | --- |
| S P P1 | P2 P3 ; |     |     | P2 (Shift direction)             |     |     |     |     |     |     |
  0:  + shift
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |     |     |     |     |     |     |     |
| --- | ------- | ----- | --- | --- | --- | --- | --- | --- | --- | --- |
  1:  – shift
Read
| S P | ;   |     |     | P3 (Shift amount) |     |     |     |     |     |     |
| --- | --- | --- | --- | ----------------- | --- | --- | --- | --- | --- | --- |
  1 ~ 9 (in kHz)
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |     |     |     |     |     |     |     |
| --- | ------- | ----- | --- | --- | --- | --- | --- | --- | --- | --- |
Answer •  When performing setting 2, Split operation activates
| S P P1 | ;   |     |     |     |     |     |     |     |     |     |
| ------ | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
automatically.
| SQ  |     |     |     | Parameters: |     |     |     |     |     |     |
| --- | --- | --- | --- | ----------- | --- | --- | --- | --- | --- | --- |
Squelch Level
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |   0:  Main Band |     |     |     |     |     |     |
| --- | ------- | ----- | --- | --------------- | --- | --- | --- | --- | --- | --- |
Set
  1:  Sub Band
| S Q P1 | P2 P2 P2 | ;   |     | P2  |     |     |     |     |     |     |
| ------ | -------- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
  000 ~ 255 (in steps of 1):  Squelch level
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |     |     |     |     |     |     |     |
| --- | ------- | ----- | --- | --- | --- | --- | --- | --- | --- | --- |
Read
| S Q P1 | ;       |       |     |     |     |     |     |     |     |     |
| ------ | ------- | ----- | --- | --- | --- | --- | --- | --- | --- | --- |
| 1 2    | 3 4 5 6 | 7 8 9 | 10  |     |     |     |     |     |     |     |
Answer
| S Q P1 | P2 P2 P2 | ;   |     |     |     |     |     |     |     |     |
| ------ | -------- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
– 53 –

PC Control Command referenCe guide
SR
| Reset |     |     | Parameters: |     |     |
| ----- | --- | --- | ----------- | --- | --- |
P1
| 1 2    | 3 4 5 | 6 7 8 | 9 10   1:  Menu reset      |     |     |
| ------ | ----- | ----- | -------------------------- | --- | --- |
| Set    |       |       |   2:  Memory channel reset |     |     |
| S R P1 | ;     |       |                            |     |     |
  3:  VFO reset
  4:  Standard reset
  5:  Full reset
SS
| Program Slow Scan Point Frequency |     |     | Parameters: |     |     |
| --------------------------------- | --- | --- | ----------- | --- | --- |
P1
1 2 3 4 5 6 7 8 9 10   0 ~ 9:  Memory channel number for Program Slow Scan
P2
| S S P1 | P2 P3 | P3 P3 P3 P3 | P3  |     |     |
| ------ | ----- | ----------- | --- | --- | --- |
  0 ~ 4:  Slow down frequency spot
Set
| 11 12 | 13 14 15 | 16 17 18 19 | 20 P3 |     |     |
| ----- | -------- | ----------- | ----- | --- | --- |
  Slow down frequency (11 digits in Hz)
| P3 P3 P3 | P3 P3 | ;   |     |     |     |
| -------- | ----- | --- | --- | --- | --- |
•  If no point frequency has been set, parameter P3 is all 0’s.
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |
| --- | ----- | ----- | ---- | --- | --- |
•  If parameter P3 is set to all 0’s, the point frequency set for
Read
| S S P1 | P2 ; |     | parameter P2 is deleted. |     |     |
| ------ | ---- | --- | ------------------------ | --- | --- |
•  Other than when deleting parameter P3, you cannot set a
1 2 3 4 5 6 7 8 9 10 frequency exceeding the section selected channel lower/upper
frequency limits.
| S S P1 | P2 P3 | P3 P3 P3 P3 | P3  |     |     |
| ------ | ----- | ----------- | --- | --- | --- |
•  If the specified P1 parameter is an empty Memory channel, the
Answer SS command becomes invalid.
| 11 12    | 13 14 15 | 16 17 18 19 | 20          |     |     |
| -------- | -------- | ----------- | ----------- | --- | --- |
| P3 P3 P3 | P3 P3    | ;           |             |     |     |
| SU       |          |             | Parameters: |     |     |
Program Scan Section/ Memory Scan Group
P1
1 2 3 4 5 6 7 8 9 10   0:  Program Scan section defined memory setting
  1:  Memory Scan group setting
| S U P1 | P2 P3 | P4 P5 P6 P7 | P8  |     |     |
| ------ | ----- | ----------- | --- | --- | --- |
Set
P2 ~ P13
| 11 12 | 13 14 15 | 16 17 18 19 | 20  |     |     |
| ----- | -------- | ----------- | --- | --- | --- |
When Setting
| P9 P10 P11 | P12 P13 | ;   |           | When Selecting the  |             |
| ---------- | ------- | --- | --------- | ------------------- | ----------- |
|            |         |     | Parameter |                     | the Memory  |
Program Scan Section
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |     | Scan Group |
| --- | ----- | ----- | ---- | --- | ---------- |
Read
| S U P1 | ;     |       | P2      | The section set in Channel 0 | Group 0 |
| ------ | ----- | ----- | ------- | ---------------------------- | ------- |
| 1 2    | 3 4 5 | 6 7 8 | 9 10 P3 | The section set in Channel 1 | Group 1 |
S U P1 P2 P3 P4 P5 P6 P7 P8 P4 The section set in Channel 2 Group 2
Answer
11 12 13 14 15 16 17 18 19 20 P5 The section set in Channel 3 Group 3
The section set in Channel 4
| P9 P10 P11 | P12 P13 | ;   | P6  |                              | Group 4 |
| ---------- | ------- | --- | --- | ---------------------------- | ------- |
|            |         |     | P7  | The section set in Channel 5 | Group 5 |
|            |         |     | P8  | The section set in Channel 6 | Group 6 |
|            |         |     | P9  | The section set in Channel 7 | Group 7 |
|            |         |     | P10 | The section set in Channel 8 | Group 8 |
The section set in Channel 9
|     |     |     | P11 |          | Group 9 |
| --- | --- | --- | --- | -------- | ------- |
|     |     |     | P12 | Always 0 | Group P |
|     |     |     | P13 | Always 0 | Group E |

   0:  Unselected
  1:  Selected
SV
| Memory Transfer Operation |     |     | Parameters: |     |     |
| ------------------------- | --- | --- | ----------- | --- | --- |
No parameters are used with this command.
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |
| --- | ----- | ----- | ---- | --- | --- |
Set •  Performs the same function as the transceiver [M>V] key.
| S V | ;   |     |     |     |     |
| --- | --- | --- | --- | --- | --- |
– 54 –

PC Control Command referenCe guide
TB
| Tone Frequency (Transmit Band/Split) |     |     | Parameters: |
| ------------------------------------ | --- | --- | ----------- |
P1
| 1 2 3  | 4 5 6 | 7 8 9 | 10   0:  Main Band (Split OFF) |
| ------ | ----- | ----- | ------------------------------ |
| Set    |       |       |   1:  Sub Band (Split ON)      |
| T B P1 | ;     |       |                                |
| 1 2 3  | 4 5 6 | 7 8 9 | 10                             |
Read
| T B ; |       |       |     |
| ----- | ----- | ----- | --- |
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
Answer
| T B P1 | ;   |     |     |
| ------ | --- | --- | --- |
TF0 Parameters:
Transmit Filter
P1
| 1 2 3 | 4 5 6 | 7 8 9 | 10   0:  FIL-A |
| ----- | ----- | ----- | -------------- |
Set
  1:  FIL-B
| T F 0 | P1 ; |     |     |
| ----- | ---- | --- | --- |
  2:  FIL-C
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
Read
| T F 0 | ;     |       |     |
| ----- | ----- | ----- | --- |
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
Answer
| T F 0 | P1 ; |     |     |
| ----- | ---- | --- | --- |
TF1
| Transmit Filter Low-cut Frequency |     |     | Parameters: |
| --------------------------------- | --- | --- | ----------- |
P1
| 1 2 3 | 4 5 6 | 7 8 9 | 10   0:  10 Hz |
| ----- | ----- | ----- | -------------- |
| Set   |       |       |   1:  100 Hz   |
| T F 1 | P1 ;  |       |                |
  2:  200 Hz
| 1 2 3 | 4 5 6 | 7 8 9 | 10   3:  300 Hz |
| ----- | ----- | ----- | --------------- |
| Read  |       |       |   4:  400 Hz    |
| T F 1 | ;     |       |                 |
  5:  500 Hz
1 2 3 4 5 6 7 8 9 10 (Entering a value of 9 results in the initial value being entered.)
Answer
| T F 1 | P1 ; |     |     |
| ----- | ---- | --- | --- |
TF2
| Transmit Filter High-cut Frequency |     |     | Parameters: |
| ---------------------------------- | --- | --- | ----------- |
P1
| 1 2 3 | 4 5 6 | 7 8 9 | 10   0:  2500 Hz |
| ----- | ----- | ----- | ---------------- |
| Set   |       |       |   1:  2600 Hz    |
| T F 2 | P1 ;  |       |                  |
  2:  2700 Hz
| 1 2 3 | 4 5 6 | 7 8 9 | 10   3:  2800 Hz |
| ----- | ----- | ----- | ---------------- |
| Read  |       |       |   4:  2900 Hz    |
| T F 2 | ;     |       |   5:  3000 Hz    |
  6:  3500 Hz
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
  7:  4000 Hz
Answer
T F 2 P1 ; (Entering a value of 9 results in the initial value being entered.)
TM0 Parameters:
Timer
P1
| 1 2 3 | 4 5 6 | 7 8 9 | 10   0:  Timer OFF/ pause |
| ----- | ----- | ----- | ------------------------- |
| Set   |       |       |   1:  Timer ON/ unpause   |
| T M 0 | P1 ;  |       |                           |
| 1 2 3 | 4 5 6 | 7 8 9 | 10                        |
Read
| T M 0 | ;     |       |     |
| ----- | ----- | ----- | --- |
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
Answer
| T M 0 | P1 ; |     |     |
| ----- | ---- | --- | --- |
– 55 –

PC Control Command referenCe guide
TM1
| Program Timer |     |     | Parameters: |
| ------------- | --- | --- | ----------- |
P1
| 1 2 | 3 4 5 | 6 7 8 | 9 10   0:  Program Timer OFF |
| --- | ----- | ----- | ---------------------------- |
  1:  Program Timer ON
| T M | 1 P1 P2 | P3 P4 P5 P6 | P7  |
| --- | ------- | ----------- | --- |
P2
| 11 12 | 13 14 15 | 16 17 18 | 19 20   0:  Repeat OFF |
| ----- | -------- | -------- | ---------------------- |
  1:  Repeat ON
| P8 P9 P10 | P11 P11 | P11 P11 P12 P12 | P12 P3 (Sunday) |
| --------- | ------- | --------------- | --------------- |
P4 (Monday)
| 21 22 | 23 24 25 | 26 27 28 | 29 30 |
| ----- | -------- | -------- | ----- |
P5 (Tuesday)
Set
| P12 P13 P13 | P13 P13 | P13 P13 P13 P13 | P13 P6 (Wednesday) |
| ----------- | ------- | --------------- | ------------------ |
P7 (Thursday)
| 31 32 | 33 34 35 | 36 37 38 | 39 40 |
| ----- | -------- | -------- | ----- |
P8 (Friday)
P9 (Saturday)
| P13 P13 P14 | P15 P15 | P15 P15 P15 P15 | P15 |
| ----------- | ------- | --------------- | --- |
  0:  Unselected
| 41 42 | 43 44 45 | 46 47 48 | 49 50   1:  Selected |
| ----- | -------- | -------- | -------------------- |
P10 (Operation classification)
| P15 P15 P15 | P16 P17 | ;   |     |
| ----------- | ------- | --- | --- |
  0:  ON (On Timer)
  1:  OFF (Off Timer)
| 1 2  | 3 4 5 | 6 7 8 | 9 10                          |
| ---- | ----- | ----- | ----------------------------- |
| Read |       |       |   2:  ON & OFF (On/Off Timer) |
| T M  | 1 ;   |       |   3:  REC (Timer Recorder)    |
P11
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
  0000 ~ 2359:  Start time
| T M | 1 P1 P2 | P3 P4 P5 P6 | P7  |
| --- | ------- | ----------- | --- |
(When the P10 parameter is OFF (Off Timer), this configuration is
ignored and the response becomes blank.)
| 11 12 | 13 14 15 | 16 17 18 | 19 20 |
| ----- | -------- | -------- | ----- |
P12
| P8 P9 P10 | P11 P11 | P11 P11 P12 P12 | P12   0000 ~ 2359:  End time |
| --------- | ------- | --------------- | ---------------------------- |
(When the P10 parameter is ON (On Timer), this configuration is
21 22 23 24 25 26 27 28 29 30 ignored and the response becomes blank.)
| Answer      |         |                 | P13 (Main band frequency) |
| ----------- | ------- | --------------- | ------------------------- |
| P12 P13 P13 | P13 P13 | P13 P13 P13 P13 | P13                       |
  11 digit frequency (in Hz). Unused digits are 0.
| 31 32 | 33 34 35 | 36 37 38 | 39 40 P14 (Main band mode) |
| ----- | -------- | -------- | -------------------------- |
  Refer to the OM command P2 parameter.
| P13 P13 P14 | P15 P15 | P15 P15 P15 P15 | P15 P15 (Sub band frequency) |
| ----------- | ------- | --------------- | ---------------------------- |
  11 digit frequency (in Hz). Unused digits are 0.
| 41 42 | 43 44 45 | 46 47 48 | 49 50 |
| ----- | -------- | -------- | ----- |
P16 (Sub band mode)
P15 P15 P15 P16 P17 ;   Refer to the OM command P2 parameter.
P17 (Transmit/Receive state)
  0:  Simplex
  1:  Split
  2:  Dual Reception
  3:  TF-WATCH
| TM2 |     |     | Parameters: |
| --- | --- | --- | ----------- |
Sleep Timer
P1
| 1 2 | 3 4 5 | 6 7 8 | 9 10   0:  OFF |
| --- | ----- | ----- | -------------- |
Set
  1:  5 minutes
| T M | 2 P1 ; |     |   2:  10 minutes |
| --- | ------ | --- | ---------------- |
  3:  15 minutes
| 1 2  | 3 4 5 | 6 7 8 | 9 10             |
| ---- | ----- | ----- | ---------------- |
| Read |       |       |   4:  30 minutes |
| T M  | 2 ;   |       |   5:  60 minutes |
  6:  90 minutes
| 1 2    | 3 4 5   | 6 7 8   | 9 10              |
| ------ | ------- | ------- | ----------------- |
| Answer |         |         |   7:  120 minutes |
| T M    | 2 P1 P2 | P2 P2 ; | P2                |
  000 ~ 120:  Sleep duration (in minutes)
(When the timer is OFF, P2 is returned as 000.)
•  The sleep timer operation starts when any value other than
OFF is set.
– 56 –

PC Control Command referenCe guide
TN
|     | FM Tone Frequency |     |     | Parameters: |     |     |     |     |
| --- | ----------------- | --- | --- | ----------- | --- | --- | --- | --- |
P1
|     | 1 2    | 3 4 5 6 | 7 8 9 | 10   0:  Main Band |     |     |     |     |
| --- | ------ | ------- | ----- | ------------------ | --- | --- | --- | --- |
| Set |        |         |       |   1:  Sub Band     |     |     |     |     |
|     | T N P1 | P2 P2 ; |       |                    |     |     |     |     |
P2 (Tone Frequency)
|      | 1 2    | 3 4 5 6 | 7 8 9 | 10    |         |          |          |        |
| ---- | ------ | ------- | ----- | ----- | ------- | -------- | -------- | ------ |
| Read |        |         |       |       | Freq.   | Freq.    | Freq.    | Freq.  |
|      | T N P1 |         |       | P2    | P2      | P2       | P2       |        |
|      |        |         |       |       | (Hz)    | (Hz)     | (Hz)     | (Hz)   |
|      | 1 2    | 3 4 5 6 | 7 8 9 | 10 00 | 67.0 13 | 103.5 26 | 159.8 39 | 199.5  |
Answer
|     | T N P1 | P2 P2 ; |     | 01  | 69.3 14  | 107.2 27 | 162.2 40 | 203.5   |
| --- | ------ | ------- | --- | --- | -------- | -------- | -------- | ------- |
|     |        |         |     | 02  | 71.9 15  | 110.9 28 | 165.5 41 | 206.5   |
|     |        |         |     | 03  | 74.4 16  | 114.8 29 | 167.9 42 | 210.7   |
|     |        |         |     | 04  | 77.0 17  | 118.8 30 | 171.3 43 | 218.1   |
|     |        |         |     | 05  | 79.7 18  | 123.0 31 | 173.8 44 | 225.7   |
|     |        |         |     | 06  | 82.5 19  | 127.3 32 | 177.3 45 | 229.1   |
|     |        |         |     | 07  | 85.4 20  | 131.8 33 | 179.9 46 | 233.6   |
|     |        |         |     | 08  | 88.5 21  | 136.5 34 | 183.5 47 | 241.8   |
|     |        |         |     | 09  | 91.5 22  | 141.3 35 | 186.2 48 | 250.3   |
|     |        |         |     | 10  | 94.8 23  | 146.2 36 | 189.9 49 | 254.1   |
|     |        |         |     | 11  | 97.4 24  | 151.4 37 | 192.8 50 | 1750    |
|     |        |         |     | 12  | 100.0 25 | 156.7 38 | 196.6 99 | Default |
(Entering a value that does not exist is invalid. 99 is a setting
command only.)
TO
|     | FM Tone/ CTCSS/ Cross-Tone |     |     | Parameters: |     |     |     |     |
| --- | -------------------------- | --- | --- | ----------- | --- | --- | --- | --- |
P1
|     | 1 2    | 3 4 5 6 | 7 8 9 | 10   0:  Main Band |     |     |     |     |
| --- | ------ | ------- | ----- | ------------------ | --- | --- | --- | --- |
| Set |        |         |       |   1:  Sub Band     |     |     |     |     |
|     | T O P1 | P2 ;    |       |                    |     |     |     |     |
P1
|      | 1 2    | 3 4 5 6 | 7 8 9 | 10   0:  OFF  |     |     |     |     |
| ---- | ------ | ------- | ----- | ------------- | --- | --- | --- | --- |
| Read |        |         |       |   1:  Tone ON |     |     |     |     |
|      | T O P1 | ;       |       |   2:  CTCSS   |     |     |     |     |
  3:  Cross-Tone
|     | 1 2 | 3 4 5 6 | 7 8 9 | 10  |     |     |     |     |
| --- | --- | ------- | ----- | --- | --- | --- | --- | --- |
Answer
|     | T O P1 | P2 ; |     |             |     |     |     |     |
| --- | ------ | ---- | --- | ----------- | --- | --- | --- | --- |
| TS  |        |      |     | Parameters: |     |     |     |     |
TF-Set
P1
|     | 1 2    | 3 4 5 6 | 7 8 9 | 10   0:  TF-Set OFF |     |     |     |     |
| --- | ------ | ------- | ----- | ------------------- | --- | --- | --- | --- |
| Set |        |         |       |   1:  TF-Set ON     |     |     |     |     |
|     | T S P1 | ;       |       |                     |     |     |     |     |
|     | 1 2    | 3 4 5 6 | 7 8 9 | 10                  |     |     |     |     |
Read
|     | T S | ;       |       |     |     |     |     |     |
| --- | --- | ------- | ----- | --- | --- | --- | --- | --- |
|     | 1 2 | 3 4 5 6 | 7 8 9 | 10  |     |     |     |     |
Answer
|     | T S P1             | ;   |     |             |     |     |     |     |
| --- | ------------------ | --- | --- | ----------- | --- | --- | --- | --- |
| TR  | Frequency Tracking |     |     | Parameters: |     |     |     |     |
P1
|     | 1 2 | 3 4 5 6 | 7 8 9 | 10   0:  Frequency tracking OFF |     |     |     |     |
| --- | --- | ------- | ----- | ------------------------------- | --- | --- | --- | --- |
Set
|     | T R P1 | ;       |       |   1:  Frequency tracking ON |     |     |     |     |
| --- | ------ | ------- | ----- | --------------------------- | --- | --- | --- | --- |
|     | 1 2    | 3 4 5 6 | 7 8 9 | 10                          |     |     |     |     |
Read
|     | T R | ;       |       |     |     |     |     |     |
| --- | --- | ------- | ----- | --- | --- | --- | --- | --- |
|     | 1 2 | 3 4 5 6 | 7 8 9 | 10  |     |     |     |     |
Answer
|     | T R P1 | ;   |     |     |     |     |     |     |
| --- | ------ | --- | --- | --- | --- | --- | --- | --- |
– 57 –

PC Control Command referenCe guide
TX
| Transmission Mode |     |     | Parameters: |
| ----------------- | --- | --- | ----------- |
P1
1 2 3 4 5 6 7 8 9 10   0:  SEND/PTT (normal transmission using the MIC input)
| Set    |     |     |   1:  DATA SEND/PKS (ACC2/ USB input) |
| ------ | --- | --- | ------------------------------------- |
| T X P1 | ;   |     |                                       |
  2:  TX TUNE
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
Answer •  If no P1 parameter is specified, it is set to 0 (SEND/PTT).
T X P1 ; •  A response is output only when using the AI function.
UR / UT
| RX / TX Equalizer |     |     | Parameters: |
| ----------------- | --- | --- | ----------- |
P1:  0 Hz level
| 1 2 | 3 4 5 | 6 7 8 | 9 10 P2:  300 Hz level |
| --- | ----- | ----- | ---------------------- |
P3:  600 Hz level
| U R / T P1 | P1 P2 P2 | P3 P3 | P4 P4 |
| ---------- | -------- | ----- | ----- |
P4:  900 Hz level
| 11 12 | 13 14 15 | 16 17 18 | 19 20 P5:  1200 Hz level |
| ----- | -------- | -------- | ------------------------ |
P6:  1500 Hz level
| P5 P5 P6 | P6 P7 P7 | P8 P8    | P9 P9 P7:  1800 Hz level |
| -------- | -------- | -------- | ------------------------ |
| Set      |          |          | P8:  2100 Hz level       |
| 21 22    | 23 24 25 | 26 27 28 | 29 30                    |
P9:  2400 Hz level
| P10 P10 P11 | P11 P12 P12 | P13 P13 | P14 P14 P10:  2700 Hz level |
| ----------- | ----------- | ------- | --------------------------- |
P11:  3000 Hz level
| 31 32 | 33 34 35 | 36 37 38 | 39 40 P12:  3300 Hz level |
| ----- | -------- | -------- | ------------------------- |
P13:  3600 Hz level
| P15 P15 P16 | P16 P17 P17 | P18 P18 | ;   |
| ----------- | ----------- | ------- | --- |
P14:  3900 Hz level
| 1 2 | 3 4 5 | 6 7 8 | 9 10 P15:  4200 Hz level |
| --- | ----- | ----- | ------------------------ |
Read
P16:  4500 Hz level
| U R / T | ;   |     |     |
| ------- | --- | --- | --- |
P17:  4800 Hz level
P18:  5100 Hz level
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
  00 ~ 30:  Where 00 is +6 dB, 06 is 0 dB, and 30 is -24 dB.
| U R / T P1 | P1 P2 P2 | P3 P3 | P4 P4 |
| ---------- | -------- | ----- | ----- |
(An entered value of 99 for paramters P1 ~ P18 sets that
| 11 12 | 13 14 15 | 16 17 18 | 19 20 parameter to its initial value.) |
| ----- | -------- | -------- | -------------------------------------- |
P5 P5 P6 P6 P7 P7 P8 P8 P9 P9 •  The levels you select using this command will be stored in the
Answer transceiver memory.
| 21 22       | 23 24 25    | 26 27 28 | 29 30   |
| ----------- | ----------- | -------- | ------- |
| P10 P10 P11 | P11 P12 P12 | P13 P13  | P14 P14 |
| 31 32       | 33 34 35    | 36 37 38 | 39 40   |
| P15 P15 P16 | P16 P17 P17 | P18 P18  | ;       |
VD
| VOX Delay Time |     |     | Parameters: |
| -------------- | --- | --- | ----------- |
P1 (Input type)
| 1 2    | 3 4 5    | 6 7 8 | 9 10   0:  MIC |
| ------ | -------- | ----- | -------------- |
| Set    |          |       |   1:  ACC2     |
| V D P1 | P2 P2 P2 | ;     |                |
  2:  USB-Audio
| 1 2    | 3 4 5 | 6 7 8 | 9 10   3:  Optical                            |
| ------ | ----- | ----- | --------------------------------------------- |
| Read   |       |       | P2                                            |
| V D P1 | ;     |       |   000 ~ 020:  VOX Delay Time (value x 150 ms) |
(An entered value of 999 sets the parameter to its initial value.)
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
Answer
| V D P1 | P2 P2 P2 | ;   |             |
| ------ | -------- | --- | ----------- |
| VG0    |          |     | Parameters: |
VOX Gain
P1 (Input type)
| 1 2 | 3 4 5 | 6 7 8 | 9 10   0:  Microphone |
| --- | ----- | ----- | --------------------- |
Set
  1:  ACC2
| V G | 0 P1 P2 P2 | P2 ; |     |
| --- | ---------- | ---- | --- |
  2:  USB-Audio
  3:  Optical
| 1 2  | 3 4 5 | 6 7 8 | 9 10 |
| ---- | ----- | ----- | ---- |
| Read |       |       | P2   |
V G 0 P1 ;   000 ~ 255:  VOX Gain level for Microphone input (in steps of 1)
  000 ~ 020:  VOX Gain level for an input other than the
| 1 2    | 3 4 5 | 6 7 8 | 9 10         |
| ------ | ----- | ----- | ------------ |
| Answer |       |       |   Microphone |
(An entered value of 999 sets the parameter to its initial value.)
| V G | 0 P1 P2 P2 | P2 ; |     |
| --- | ---------- | ---- | --- |
– 58 –

PC Control Command referenCe guide
VG1
| Anti-VOX Level |     |     | Parameters: |
| -------------- | --- | --- | ----------- |
P1 (Input type)
| 1 2   | 3 4 5    | 6 7 8 | 9 10   0:  MIC |
| ----- | -------- | ----- | -------------- |
| Set   |          |       |   1:  ACC2     |
| V G 1 | P1 P2 P2 | P2 ;  |                |
  2:  USB-Audio
| 1 2   | 3 4 5 | 6 7 8 | 9 10   3:  Optical           |
| ----- | ----- | ----- | ---------------------------- |
| Read  |       |       | P2                           |
| V G 1 | P1 ;  |       |   000 ~ 020:  Anti-VOX level |
(An entered value of 999 sets the parameter to its initial value.)
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
Answer
| V G 0 | P1 P2 P2 | P2 ; |     |
| ----- | -------- | ---- | --- |
VR0 Parameters:
Voice Guide
P1
| 1 2 | 3 4 5 | 6 7 8 | 9 10   1:  Voice 1 (Main Band) |
| --- | ----- | ----- | ------------------------------ |
Set
  2:  Voice 2
| V R | 0 P1 ; |     |     |
| --- | ------ | --- | --- |
  3:  Voice 3
  4:  Voice 1 (Sub Band)
VR1
| Auto Announce Pause |     |     | Parameters: |
| ------------------- | --- | --- | ----------- |
P1
| 1 2 | 3 4 5  | 6 7 8 | 9 10   0:  Resume |
| --- | ------ | ----- | ----------------- |
| Set |        |       |   1:  Pause       |
| V R | 1 P1 ; |       |                   |
(This command will not automatically respond when using the AI
| 1 2 | 3 4 5 | 6 7 8 | 9 10 function.) |
| --- | ----- | ----- | --------------- |
Read
| V R | 1 ;   |       |      |
| --- | ----- | ----- | ---- |
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
Answer
| V R | 1 P1 ; |     |     |
| --- | ------ | --- | --- |
VV
| Main Band to Sub Band Copy ([M>S] key operation) |     |     | Parameters: |
| ------------------------------------------------ | --- | --- | ----------- |
No parameters are used with this command.
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
Set
| V V | ;   |     |     |
| --- | --- | --- | --- |
VX
| VOX Function |     |     | Parameters: |
| ------------ | --- | --- | ----------- |
P1
| 1 2    | 3 4 5 | 6 7 8 | 9 10   0:  VOX OFF |
| ------ | ----- | ----- | ------------------ |
| Set    |       |       |   1:  VOX ON       |
| V X P1 | ;     |       |                    |
1 2 3 4 5 6 7 8 9 10 •  This command cannot be set in modes other than SSB/AM/FM.
•  When reading this command in a mode other than SSB/AM/
Read
| V X | ;     |       | FM, 0 is returned. |
| --- | ----- | ----- | ------------------ |
| 1 2 | 3 4 5 | 6 7 8 | 9 10               |
Answer
| V X P1 | ;   |     |             |
| ------ | --- | --- | ----------- |
| XO     |     |     | Parameters: |
Transverter Offset Direction and Frequency
P1 (For the transceiver frequency, the transverter frequency can
| 1 2 | 3 4 5 | 6 7 8 | 9 10 be set in either direction) |
| --- | ----- | ----- | -------------------------------- |
  0:  + direction
| X O P1 | P2 P2 P2 | P2 P2 P2 | P2   1:  – direction |
| ------ | -------- | -------- | -------------------- |
Set
P2
| 11 12 13 | 14 15 16 | 17 18 19 | 20  |
| -------- | -------- | -------- | --- |
  Offset frequency in Hz (11 digits in Hz)
| P2 P2 P2 | P2 ; |     |     |
| -------- | ---- | --- | --- |
•  The frequency which the difference frequency to the frequency
1 2 3 4 5 6 7 8 9 10 which is acquired by the FA/FB command (subtraction)
Read
| X O | ;   |     | becomes the transverter display frequency. |
| --- | --- | --- | ------------------------------------------ |
•  The settings in which the transverter display frequency
1 2 3 4 5 6 7 8 9 10 becomes 0 or the setting exceeds 4,294,967,295 Hz causes an
error.
| X O P1 | P2 P2 P2 | P2 P2 P2 | P2  |
| ------ | -------- | -------- | --- |
Answer
| 11 12 13 | 14 15 16 | 17 18 19 | 20  |
| -------- | -------- | -------- | --- |
| P2 P2 P2 | P2 ;     |          |     |
– 59 –

PC Control Command referenCe guide
XT
| XIT ON/OFF |     |     | Parameters: |
| ---------- | --- | --- | ----------- |
P1
| 1 2 3  | 4 5 6 | 7 8 9 | 10   0:  XIT OFF |
| ------ | ----- | ----- | ---------------- |
| Set    |       |       |   1:  XIT ON     |
| X T P1 | ;     |       |                  |
| 1 2 3  | 4 5 6 | 7 8 9 | 10               |
Read
| X T ; |       |       |     |
| ----- | ----- | ----- | --- |
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
Answer
| X T P1 | ;   |     |             |
| ------ | --- | --- | ----------- |
| XV     |     |     | Parameters: |
Transverter ON/OFF
P1
| 1 2 3 | 4 5 6 | 7 8 9 | 10   0:  Transverter OFF |
| ----- | ----- | ----- | ------------------------ |
Set
  1:  Transverter ON
| X V P1 | ;     |       |     |
| ------ | ----- | ----- | --- |
| 1 2 3  | 4 5 6 | 7 8 9 | 10  |
Read
| X V ; |       |       |     |
| ----- | ----- | ----- | --- |
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
Answer
| X V P1 | ;   |     |     |
| ------ | --- | --- | --- |
00
| Notification of Restart |     |     | Parameters: |
| ----------------------- | --- | --- | ----------- |
No parameters are used with this command.
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
Read •  When the transceiver is automatically restarted by a function
| 0 0 ; |     |     |     |
| ----- | --- | --- | --- |
such as reset, this command is output.
•  If the AI function is OFF, this command is not output.
– 60 –

PC Control Command referenCe guide
LAN EXCLUSIVE COMMAND TABLES
##CN
| LAN Connection Command |     |     | Parameters: |
| ---------------------- | --- | --- | ----------- |
P1
| 1 2  | 3 4 5 | 6 7 8 | 9 10   0:  Connection Denied |
| ---- | ----- | ----- | ---------------------------- |
| Read |       |       |   1:  Connection Authorized  |
| # #  | C N ; |       |                              |
1 2 3 4 5 6 7 8 9 10 •  If a LAN connection already exists, performing this command
will result in a connection denial.
Answer
| # #                                                               | C N P1 | ;   |             |
| ----------------------------------------------------------------- | ------ | --- | ----------- |
| ##DD2 Display Data Output Control (Bandscope Display Information  |        |     | Parameters: |
| For High-Speed Output)                                            |        |     | P1          |
  Bandscope spectrum display information (1280 digits)
| 1 2 | 3 4 5 | 6 ~ 1285 1286 1287 | 1288 |
| --- | ----- | ------------------ | ---- |
Answer   640 spectrum information are each expressed as 2 ASCII digits.
# # D D 2 P1 ;   Two digits of the beginning of division No. 00 are spectrum
  information of the left side, and two digits of the end of division
  No. 31 become the spectrum information of the right side.
  Two digits at the beginning are spectrum information of the left
  side, and two digits at the end become the spectrum information
  of the right side.
  The range of value for each spectrum information is from 00h ~
  8Ch (hexadecimal numbering).
  00h shows the state where the spectrum is extended to the
  top (signal strength = 0 dB) and 8Ch shows a state where the
  spectrum is not displayed (signal strength = -100 dB).
  The respective spectrum information is converted to ASCII code
  of the hexadecimal number of from the upper byte digits. For
  8Ch, the order becomes “8”, “C”.
•  When the AI function is ON, the data is output at a constant
period by the LAN terminal when the DD0 command is set to
the high-speed output.
•  When the transceiver is not displaying the bandscope, it is not
output.
| ##DD3 Display Data Output Control (Subscope Display Information  |     |     | Parameters: |
| ---------------------------------------------------------------- | --- | --- | ----------- |
For High-Speed Output)
P1
  Subscope Spectrum Display Information (570 digits)
| 1 2 | 3 4 5 | 6 ~ 1285 1286 1287 | 1288 |
| --- | ----- | ------------------ | ---- |
  285 spectrum information are each expressed as 2 ASCII digits.
Answer
# # D D 3 P1 ;   Two digits at the beginning are spectrum information of the left
  side, and two digits at the end become the spectrum information
  of the right side.
  The range of value for each spectrum information is from 00h ~
  32h (hexadecimal numbering).
  00h shows the state where the spectrum is extended to the
  top (signal strength = 0 dB) and 32h shows a state where the
  spectrum is not displayed (signal strength = -50 dB).
  The respective spectrum information is converted to ASCII code
  of the hexadecimal number of from the upper byte digits. For
  32h, the order becomes “3”, “2”.
•  When the AI function is ON, the data is output at a constant
period by the LAN terminal when the DD0 command is set to
the high-speed output.
•  When the transceiver is not displaying the subscope, it is not
output.
| ##ID |     |     | Parameters: |
| ---- | --- | --- | ----------- |
LAN Connection Login Command
P1
| 1 2 | 3 4 5 | 6 7 8 | 9 10   1 ~ 8:  Account length |
| --- | ----- | ----- | ----------------------------- |
P2
| # # | I D P1 P2 | P3 (P3) (P3) | (P3) |
| --- | --------- | ------------ | ---- |
  1 ~ 8:  Password length
P3 (User account)
| 11 12     | 13 14 15            | 16 17 18       | 19 20                                     |
| --------- | ------------------- | -------------- | ----------------------------------------- |
| Read      |                     |                |   User account data entered as ASCII code |
| (P3) (P3) | (P3) (P3) (P4) (P4) | (P4) (P4) (P4) | (P4) P4 (User password)                   |
  User password data entered as ASCII code
| 21 22 | 23 24 25 | 26 27 28 | 29 30 |
| ----- | -------- | -------- | ----- |
P5
| (P4) (P4) | ;   |     |   0:  Authorization Failure |
| --------- | --- | --- | --------------------------- |
  1:  Authorization Successful
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
Answer
# # I D P5 ; •  For example, if the user account name is “kenwood” and the
password is “admin”, enter the following:
  ##ID75kenwoodadmin
– 61 –
