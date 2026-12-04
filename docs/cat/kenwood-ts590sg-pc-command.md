TS-590S
TS-590SG
PC CONTROL COMMAND
Reference Guide
© B5A-0316-00 (October/23/2014)

PC CONTROL COMMAND REFERENCE GUIDE
ABOUT THIS REFERENCE GUIDE CONTROL OPERATION
All descriptions in this reference guide are for the Most computers handle data in the form of “bits” and
user’s convenience. KENWOOD does not support or “bytes”. A bit is the smallest piece of information a
warrantee this documentation in any way. computer can handle. A byte is composed of eight
bits. This is the most convenient form for most
CONNECTING TO A PC computer data. This data may be sent in the form
of either serial or parallel data strings. The parallel
You can connect the TS-590S/ TS-590SG transceiver method is faster but more complicated, while the
to a PC COM port using a traditional RS-232C serial method is slower and requires less complicated
connector, or to a USB port using a USB 2.0 (AB type) equipment. The serial form is, therefore, a less
cable. expensive alternative.
Through the transceiver menu, select a baud rate for Serial data transmission uses time-division methods
communications between the PC and the transceiver. over a single line. Using a single line also offers the
advantage of reducing the number of errors due to line
? Using a RS-232C Straight Cable noise.
Directly connect the RS-232C straight cable Theoretically, only three lines are required to control
between the COM port of the PC and the COM the transceiver via the computer:
terminal of the transceiver.
• Transmit data
• Receive data
? Using a USB Cable
• Ground
When using a USB cable, you must first pre-install
a virtual COM port driver on the PC. Then, connect From a practical standpoint however, it is also
the USB cable A-connector to the USB port of the necessary to incorporate some means of controlling
PC and the B-connector the USB terminal of the when this data transfer will occur. The computer and
transceiver. transceiver cannot be allowed to send data at the
same time! The required control is achieved by using
Note: Operation is not guaranteed when connecting through
a USB hub. the RTS and CTS lines.
For example, the transceiver is placed into the transmit
mode whenever the character string “TX;” is sent from
the computer. The character string “TX;” is called a
computer control command; it tells the transceiver
what to do. There are numerous commands available
for control of the transceiver. These commands may
be incorporated into a computer program written in
any high level language. Programming methods vary
from computer to computer; refer to the instruction
manuals provided with the terminal program and
computer.
– 1 –

PC Control Command referenCe guide
| COMPUTER CONTROL COMMANDS |     |     | ?  Command |     |
| ------------------------- | --- | --- | ---------- | --- |
A computer control command is composed of    A command consists of 2 or 3 characters.  You may
a 2 letter alphabetical command name, a set of  use either lower or upper case characters.  The
parameters, and the terminator that signals the end of  commands available for this transceiver are listed
in the PC Control Command Tables, beginning on
the command.
page 3.
Example:  Command to set VFO A to 7 MHz
?  Parameters
FA          00007000000          ;   Parameters are used to specify information
necessary to implement the desired command.
The parameters to be used for each command are
Terminator
predetermined.  The number of digits assigned
|     | Parameters |     | to each parameter is also predetermined.  Refer  |     |
| --- | ---------- | --- | ------------------------------------------------ | --- |
to the PC Control Command Tables {page 3} to
Alphabetical command
configure the appropriate parameters.
  When configuring parameters, be careful not to
Commands can be classified as shown below:
make the following mistakes.
Set command
|     |     | (sets a particular  |   Correct parameter example: “IS+1000;” |     |
| --- | --- | ------------------- | --------------------------------------- | --- |
Input command
|     |                | condition) | IS1000;  | Not enough parameters specified       |
| --- | -------------- | ---------- | -------- | ------------------------------------- |
|     | (input to the  |            |          | (No direction given for the IF shift) |
transceiver)
Read command
| Computer  |     |     | IS+100;  | Not enough digits  |
| --------- | --- | --- | -------- | ------------------ |
(reads an answer)
(Only three frequency digits given)
control
| commands |                |                | IS_+_1000;  | Unnecessary characters (spaces)  |
| -------- | -------------- | -------------- | ----------- | -------------------------------- |
|          | Output command | Answer command |             | between parameters               |
|          | (from the      | (transmits a   |             |                                  |
|          | transceiver)   | condition)     | IS+10000;   | Too many digits                  |
(Five frequency digits given)
For example, note the following in the case of the
Note:  If a particular parameter is not applicable to this
above FA command (Frequency of VFO A): transceiver, the parameter digits should be filled using any
character except the ASCII control codes (00 to 1Fh) and the
•	 To	set	the	frequency	to	7	MHz,	the	following	 terminator (;).
command is sent from the computer to the
| transceiver: |     |     | ?  Terminator |     |
| ------------ | --- | --- | ------------- | --- |
  “FA00007000000;”  (Set command)   To signal the end of a command, it is necessary to
use a semicolon (;).  The digit where this special
•	 To	read	the	frequency	of	VFO	A,	the	following
character must appear differs depending on the
command is sent from the computer to the
command used.
transceiver:
|   “FA;”  |     | (Read command) | ?  Error Messages |     |
| -------- | --- | -------------- | ----------------- | --- |
•	 When	the	Read	command	above	has	been	sent,	   In addition to the Answer command, the transceiver
the following command is returned to the computer: can send the error messages listed below.
|   “FA00007000000;”  |     | (Answer command) |     |     |
| ------------------- | --- | ---------------- | --- | --- |
Error
Note:
Reason for Error
| ?  Do not use the control characters 00 to 1Fh since they are  |     |     | Message |     |
| -------------------------------------------------------------- | --- | --- | ------- | --- |
either ignored or cause a “?” answer. •	 Command	syntax	was	incorrect.
?  Program execution may be delayed while turning the Tuning
•	 Command	was	not	executed	due	to
control rapidly.
the current status of the transceiver
?  Receive data is not processed if the frequency is entered
| from the keypad. |     |     |     | (even though the command syntax  |
| ---------------- | --- | --- | --- | -------------------------------- |
?;
was correct).
Note:  Occasionally, this message may not
appear due to microprocessor transients in
the transceiver.
A communication error occurred, such
|     |     |     | E;  | as an overrun or framing error during a  |
| --- | --- | --- | --- | ---------------------------------------- |
serial data transmission.
Receive data was sent but processing
O;
was not completed.
– 2 –

PC Control Command referenCe guide
PC CONTROL COMMAND TABLES
| AC  |     |     | [TS-590S / TS-590SG common] |
| --- | --- | --- | --------------------------- |
Sets or reads the internal antenna tuner status.
Parameters:
| 1 2    | 3 4 5 6 | 7 8 9 | 10 P1            |
| ------ | ------- | ----- | ---------------- |
| Set    |         |       |   0:  RX-AT THRU |
| A C P1 | P2 P3 ; |       |                  |
  1:  RX-AT IN
| 1 2  | 3 4 5 6 | 7 8 9 | 10 P2            |
| ---- | ------- | ----- | ---------------- |
| Read |         |       |   0:  TX-AT THRU |
| A C  | ;       |       |                  |
  1:  TX-AT IN
P3
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
Answer   0:  Stop Tuning (Set)/ Tuning is stopped (Answer)
A C P1 P2 P3 ;   1:  Start Tuning (Set)/ Tuning is active (Answer)
•	 The	setting	cannot	be	performed	for	RX	IN/THRU
•	 AT	Tuning	will	not	begin	when	using	the	TX	THRU	status.
•	 To	begin	tuning,	you	must	use	command	“AC111”.
| AG  |     |     | [TS-590S / TS-590SG common] |
| --- | --- | --- | --------------------------- |
Sets or reads the AF gain.
Parameters:
P1
| 1 2    | 3 4 5 6  | 7 8 9 | 10             |
| ------ | -------- | ----- | -------------- |
| Set    |          |       |   0:  Always 0 |
| A G P1 | P2 P2 P2 | ;     |                |
P2
| 1 2 | 3 4 5 6 | 7 8 9 | 10   000 (minimum) ~ 255 (maximum) |
| --- | ------- | ----- | ---------------------------------- |
Read
| A G P1 | ;       |       |     |
| ------ | ------- | ----- | --- |
| 1 2    | 3 4 5 6 | 7 8 9 | 10  |
Answer
| A G P1 | P2 P2 P2 | ;   |                             |
| ------ | -------- | --- | --------------------------- |
| AI     |          |     | [TS-590S / TS-590SG common] |
Sets or reads the Auto Information (AI) function ON/ OFF.
Parameters:
| 1 2 | 3 4 5 6 | 7 8 9 | 10 P1 |
| --- | ------- | ----- | ----- |
Set
  0:  AI OFF
| A I P1 | ;       |       |   2:  AI ON (without backup) |
| ------ | ------- | ----- | ---------------------------- |
| 1 2    | 3 4 5 6 | 7 8 9 | 10   4:  AI ON (with backup) |
Read
| A I | ;   |     |     |
| --- | --- | --- | --- |
•	 When	AI	is	ON,	the	respective	response	command	is	output
1 2 3 4 5 6 7 8 9 10 when the parameter is changed by the command with the
Answer response command.
| A I P1 | ;   |     |     |
| ------ | --- | --- | --- |
•	 When	AI	is	ON	by	setting	P1	parameter	to	2	and	the	power	is
turned to OFF, AI is also turned to OFF.
•	 P1	parameter	4	(with	backup)	is	supported	from	the	firmware
version 2.00 in TS-590S
[TS-590S / TS-590SG common]
AN Selects the antenna connector ANT1/ ANT2.
Parameters:
| 1 2 | 3 4 5 6 | 7 8 9 | 10 P1 |
| --- | ------- | ----- | ----- |
Set
  0:  ANT1
| A N P1 | P2 P3 ; |     |     |
| ------ | ------- | --- | --- |
  1:  ANT2
  9:  No change
| 1 2  | 3 4 5 6 | 7 8 9 | 10                       |
| ---- | ------- | ----- | ------------------------ |
| Read |         |       | P2                       |
| A N  | ;       |       |   0:  RX ANT is not used |
| 1 2  | 3 4 5 6 | 7 8 9 | 10   1:  RX ANT is used  |
Answer   9:  No change
| A N P1 | P2 P3 ; |     | P3  |
| ------ | ------- | --- | --- |
  0:  Drive Out OFF
  1:  Drive Out ON
  9:  No change
In TS-590SG, when the drive output (DRV) terminal is used as
the antenna output terminal (by menu setting), P3 parameter
shows the ON/OFF selected status of the antenna output.
  0:  Antenna Out OFF
  1:  Antenna Out ON
  9:  No change
•	 When	setting	the	command,	enter	only	the	parameters	you	are
changing.  For parameters you are not changing, enter “9”.
•	 For	a	response	command,	parameter	P1,	P2,	and	P3	cannot	be
“9”.
– 3 –

PC Control Command referenCe guide
AS Sets or reads the Auto Mode function parameters. [TS-590S / TS-590SG common]
Parameters:
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
P1
  0:  Always 0
| A S P1 | P2 P2 P3 | P3 P3 P3 | P3  |
| ------ | -------- | -------- | --- |
P2
Set
| 11 12 13 | 14 15 16 | 17 18 19 | 20   00 ~ 31:  Channel number |
| -------- | -------- | -------- | ----------------------------- |
| P3 P3 P3 | P3 P3 P3 | P4 P5    | ; P3                          |
  11-digit Frequency in Hz (unused digits must be 0)
| 1 2    | 3 4 5 | 6 7 8 | 9 10 P4 (Mode (refer to the MD command) |
| ------ | ----- | ----- | --------------------------------------- |
| Read   |       |       |   1:  LSB                               |
| A S P1 | P2 P2 | ;     |                                         |
  2:  USB
| 1 2 | 3 4 5 | 6 7 8 | 9 10   3:  CW |
| --- | ----- | ----- | ------------- |
  4:  FM
| A S P1 | P2 P2 P3 | P3 P3 P3 | P3  |
| ------ | -------- | -------- | --- |
  5:  AM
Answer   6:  FSK
| 11 12 13 | 14 15 16 | 17 18 19 | 20  |
| -------- | -------- | -------- | --- |
  7:  CWR (CW Reverse)
| P3 P3 P3 | P3 P3 P3 | P4 P5 | ;   9:  FSKR (FSK Reverse) |
| -------- | -------- | ----- | -------------------------- |
P5 (Data mode (refer to the DA command))
  0:  No Data mode
  1:  Data mode
  (example: USB-DATA:  P4=2 / P5=1)
Conditions when configuring:
•	 You	cannot	set	the	channel	to	a	frequency	lower	than	the
frequency of the previous channel.
•	 When	the	channel	is	set	to	a	frequency	higher	than	the	next
channel, all subsequent channel frequencies that are lower than
the set frequency are changed to the frequency you just set.
•	 To	reset	all	channels	to	their	initial	conditions,	set	them	to	to	9.5
MHz, LSB mode (DATA-OFF).
| BC  |     |     | [TS-590S / TS-590SG common] |
| --- | --- | --- | --------------------------- |
Sets or reads the Beat Cancel function status.
Parameters:
| 1 2 | 3 4 5 | 6 7 8 | 9 10 P1 |
| --- | ----- | ----- | ------- |
Set
  0:  Beat Cancel OFF
| B C P1 | ;   |     |   1:  Beat Cancel 1 ON |
| ------ | --- | --- | ---------------------- |
  2:  Beat Cancel 2 ON
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
Read
| B C | ;     |       |      |
| --- | ----- | ----- | ---- |
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
Answer
| B C P1 | ;   |     |     |
| ------ | --- | --- | --- |
[TS-590S / TS-590SG common]
BD / BU Sets a frequency band.
Parameters:
| 1 2        | 3 4 5 | 6 7 8 | 9 10 P1 (Band number) |
| ---------- | ----- | ----- | --------------------- |
| Set        |       |       |   00:  1.8 MHz band   |
| B D / U P1 | P1 ;  |       |                       |
  01:  3.5 MHz band
  02:  7 MHz band
  03:  10 MHz band
  04:  14 MHz band
  05:  18 MHz band
  06:  21 MHz band
  07:  24 MHz band
  08:  28 MHz band
  09:  50 MHz band
  10:  GENE
•	 Unlike	previous	models,	this	command	no	longer	functions	as	a
conventional Band Down/ Band Up.
•	 While	the	section	setting	Memory	Channel	is	displayed,	you	can
use BD; to send the start frequency and BU; to send the end
frequency.
[TS-590S / TS-590SG common]
BP Adjusts the Notch Frequency of the Manual Notch Filter.
Parameters:
| 1 2    | 3 4 5 | 6 7 8 | 9 10 P1                         |
| ------ | ----- | ----- | ------------------------------- |
| Set    |       |       |   000 (minimum) ~ 127 (maximum) |
| B P P1 | P1 P1 | ;     |                                 |
| 1 2    | 3 4 5 | 6 7 8 | 9 10                            |
Read
| B P | ;     |       |      |
| --- | ----- | ----- | ---- |
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
Answer
| B P P1 | P1 P1 | ;   |     |
| ------ | ----- | --- | --- |
– 4 –

PC Control Command referenCe guide
| BY  |     |     | [TS-590S / TS-590SG common] |
| --- | --- | --- | --------------------------- |
Reads the busy signal status.
Parameters:
| 1 2  | 3 4 5 6 | 7 8 | 9 10 P1        |
| ---- | ------- | --- | -------------- |
| Read |         |     |   0:  Not busy |
| B Y  | ;       |     |                |
  1:  Busy
| 1 2 | 3 4 5 6 | 7 8 | 9 10 P2 |
| --- | ------- | --- | ------- |
  0:  Always 0
Answer
| B Y P1 | P2 ; |     |     |
| ------ | ---- | --- | --- |
•	This	command	is	used	with	Sky	Command.
[TS-590S / TS-590SG common]
CA Sets and reads the CW TUNE function status.
Parameters:
| 1 2    | 3 4 5 6 | 7 8 9 | 10 P1                           |
| ------ | ------- | ----- | ------------------------------- |
| Set    |         |       |   0:  Cancels CW TUNE/ Inactive |
| C A P1 | ;       |       |                                 |
  1:  Starts CW TUNE/ Active
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
Read
| C A | ;       |       |     |
| --- | ------- | ----- | --- |
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
Answer
| C A P1                                                     | ;   |     |                 |
| ---------------------------------------------------------- | --- | --- | --------------- |
| CD0 Sets and reads the Morse code decoder function status. |     |     | [TS-590SG only] |
Parameters:
| 1 2   | 3 4 5 6 | 7 8 9 | 10 P1                        |
| ----- | ------- | ----- | ---------------------------- |
| Set   |         |       |   0:  Morse code decoder OFF |
| C D 0 | P1 ;    |       |                              |
  1:  Morse code decoder ON
| 1 2 | 3 4 5 6 | 7 8 9 | 10   |
| --- | ------- | ----- | ---- |
Read
| C D 0 |         |       |     |
| ----- | ------- | ----- | --- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10  |
Answer
| C G 0 | P1 ; |     |     |
| ----- | ---- | --- | --- |
CD1 [TS-590SG only]
Sets and reads the Morse code decoder threshold level.
Parameters:
| 1 2 | 3 4 5 6 | 7 8 9 | 10 P1 (threshold level) |
| --- | ------- | ----- | ----------------------- |
Set
| C D 1 | P1 P1 P1 | ;   |   001 ~ 030 |
| ----- | -------- | --- | ----------- |

| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
•	 001	or	less	value	of	P1	parameter	is	rectified	by	001,	and	030	or
| Read  |         |       | more value is rectified by 030. |
| ----- | ------- | ----- | ------------------------------- |
| C D 1 |         |       |                                 |
| 1 2   | 3 4 5 6 | 7 8 9 | 10                              |
Answer
| C D 1                                         | P1 P1 P1 | ;   |                 |
| --------------------------------------------- | -------- | --- | --------------- |
| CD2 Outputs the Morse code decoder character. |          |     | [TS-590SG only] |
Parameters:
| 1 2 | 3 4 5 6 | 7 8 9 | 10 P1 |
| --- | ------- | ----- | ----- |
  Decoded character (usually 1 digit, Abbreviation is 2 digits)
| C D 2 | P1 P1 ; |     |     |
| ----- | ------- | --- | --- |
Answer
•	 When	AI	is	ON,	the	character	decoded	by	the	Morse	code
decoder is output as ASCII code.
CG Sets and reads the Carrier Level. [TS-590S / TS-590SG common]
Parameters:
| 1 2    | 3 4 5 6 | 7 8 9 | 10 P1                           |
| ------ | ------- | ----- | ------------------------------- |
| Set    |         |       |   000 (minimum) ~ 100 (maximum) |
| C G P1 | P1 P1 ; |       |                                 |
| 1 2    | 3 4 5 6 | 7 8 9 | 10                              |
Read
| C G | ;       |       |     |
| --- | ------- | ----- | --- |
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
Answer
| C G P1 | P1 P1 ; |     |                             |
| ------ | ------- | --- | --------------------------- |
| CH     |         |     | [TS-590S / TS-590SG common] |
Operate the MULTI/CH encoder.
Parameters:
| 1 2 | 3 4 5 6 | 7 8 9 | 10 P1 |
| --- | ------- | ----- | ----- |
Set
  0:  Move the MULTI/CH encoder 1 step up
| C H P1 | ;   |     |     |
| ------ | --- | --- | --- |
  1:  Move the MULTI/CH encoder 1 step down
– 5 –

PC Control Command referenCe guide
CN Sets and reads the CTCSS frequency. [TS-590S / TS-590SG common]
Parameters:
|     | 1 2 | 3 4 5 6 | 7 8 9 | 10  |     |     |     |     |
| --- | --- | ------- | ----- | --- | --- | --- | --- | --- |
P1
| Set    |        |         |       |   00 ~ 41 |         |          |        |          |
| ------ | ------ | ------- | ----- | --------- | ------- | -------- | ------ | -------- |
|        | C N P1 | P1 ;    |       |           |         |          |        |          |
|        | 1 2    | 3 4 5 6 | 7 8 9 | 10        | Freq.   | Freq.    | Freq.  | Freq.    |
|        |        |         |       | No.       | No.     | No.      |        | No.      |
| Read   |        |         |       |           | (Hz)    | (Hz)     | (Hz)   | (Hz)     |
|        | C N    | ;       |       |           |         |          |        |          |
|        |        |         |       | 00        | 67.0 11 | 97.4 22  | 141.3  | 33 206.5 |
|        | 1 2    | 3 4 5 6 | 7 8 9 | 10 01     | 69.3 12 | 100.0 23 | 146.2  | 34 210.7 |
| Answer |        |         |       | 02        | 71.9 13 | 103.5 24 | 151.4  | 35 218.1 |
|        | C N P1 | P1 ;    |       |           |         |          |        |          |
|        |        |         |       | 03        | 74.4 14 | 107.2 25 | 156.7  | 36 225.7 |
|        |        |         |       | 04        | 77.0 15 | 110.9 26 | 162.2  | 37 229.1 |
|        |        |         |       | 05        | 79.7 16 | 114.8 27 | 167.9  | 38 233.6 |
|        |        |         |       | 06        | 82.5 17 | 118.8 28 | 173.8  | 39 241.8 |
|        |        |         |       | 07        | 85.4 18 | 123.0 29 | 179.9  | 40 250.3 |
|        |        |         |       | 08        | 88.5 19 | 127.3 30 | 186.2  | 41 254.1 |
|        |        |         |       | 09        | 91.5 20 | 131.8 31 | 192.8  | — —      |
|        |        |         |       | 10        | 94.8 21 | 136.5 32 | 203.5  | — —      |
CT Sets and reads the CTCSS function status. [TS-590S / TS-590SG common]
Parameters:
|     | 1 2    | 3 4 5 6 | 7 8 9 | 10 P1           |     |     |     |     |
| --- | ------ | ------- | ----- | --------------- | --- | --- | --- | --- |
| Set |        |         |       |   0:  CTCSS OFF |     |     |     |     |
|     | C T P1 | ;       |       |                 |     |     |     |     |
  1:  CTCSS ON
|     | 1 2 | 3 4 5 6 | 7 8 9 | 10   2:  Cross Tone ON |     |     |     |     |
| --- | --- | ------- | ----- | ---------------------- | --- | --- | --- | --- |
Read
|     | C T | ;   |     |     |     |     |     |     |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
•	 If	Tone	or	CTCSS	is	ON	when	Cross	Tone	is	turned	ON,	they	will
automatically turn OFF.
|     | 1 2 | 3 4 5 6 | 7 8 9 | 10  |     |     |     |     |
| --- | --- | ------- | ----- | --- | --- | --- | --- | --- |
Answer
|     | C T P1 | ;   |     |                             |     |     |     |     |
| --- | ------ | --- | --- | --------------------------- | --- | --- | --- | --- |
| DA  |        |     |     | [TS-590S / TS-590SG common] |     |     |     |     |
Sets and reads the DATA mode.
Parameters:
|     |   2 | 3 4 5 6 | 7 8 9 | 10 P1 |     |     |     |     |
| --- | --- | ------- | ----- | ----- | --- | --- | --- | --- |
Set
|     | D A P1 | ;   |     |   0:  DATA mode OFF |     |     |     |     |
| --- | ------ | --- | --- | ------------------- | --- | --- | --- | --- |
  1:  DATA mode ON
|     | 1 2 | 3 4 5 6 | 7 8 9 | 10  |     |     |     |     |
| --- | --- | ------- | ----- | --- | --- | --- | --- | --- |
Read •	 You	can	use	this	command	in	LSB,	USB,	FM,	and	AM	mode.
|     | D A | ;   |     |     |     |     |     |     |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
When used in CW, FSK, an error occurs.
1 2 3 4 5 6 7 8 9 10 (AM-DATA mode of TS-590S is supported from the firmware
| Answer |        |     |     | version 2.00.) |     |     |     |     |
| ------ | ------ | --- | --- | -------------- | --- | --- | --- | --- |
|        | D A P1 | ;   |     |                |     |     |     |     |
•	 When	used	in	any	mode	other	than	DATA	mode,	the	P1
parameter response is always 0.
| DN / UP |     |     |     | [TS-590S / TS-590SG common] |     |     |     |     |
| ------- | --- | --- | --- | --------------------------- | --- | --- | --- | --- |
Emulates the microphone DWN and UP keys.
Parameters:
|     | 1 2 | 3 4 5 6 | 7 8 9 | 10 P1 |     |     |     |     |
| --- | --- | ------- | ----- | ----- | --- | --- | --- | --- |
Set
|     | D / U N / P P1 | P1 ; |     |   00 ~ 99 |     |     |     |     |
| --- | -------------- | ---- | --- | --------- | --- | --- | --- | --- |
•	 If	no	P1	parameter	is	specified,	the	command	is	interpreted	as	1
step down (DN;) or 1 step up (UP;).
•	 When	setting	the	parameter	from	01	to	99,	the	frequency	is
adjusted by the specified step size.
•	 In	Memory	mode	and	Quick	Memory	mode,	the	command	with
no P1 parameter specified is treated as a Memory channel down
(DN;) or up (UP;) command.  With parameters, it is treated as
the frequency down or up command.
•	 When	setting	the	parameter	to	00,	the	command	is	accepted,
but no changes occur.
| EM  |     |     |     | [TS-590S / TS-590SG common] |     |     |     |     |
| --- | --- | --- | --- | --------------------------- | --- | --- | --- | --- |
Sets the Emergency communication frequency mode.
•	 There	are	no	parameters	for	this	command.
1 2 3 4 5 6 7 8 9 10 •	 The	transceiver	switches	to	the	Emergency	frequency	after
Set
|     | E M | ;   |     | sending this command. |     |     |     |     |
| --- | --- | --- | --- | --------------------- | --- | --- | --- | --- |
•	 This	command	is	not	available	for	E	market	versions	(an	error
occurs).
– 6 –

PC Control Command referenCe guide
EQ Sets or reads the Equalizer. [TS-590S / TS-590SG common] (TS-590S supports from the
firmware version 2.00.)
|    2   | 3 4 5 | 6 7 8 | 9 10 Parameters:    |     |     |     |
| ------ | ----- | ----- | ------------------- | --- | --- | --- |
| Set    |       |       | P1 (Equalizer type) |     |     |     |
| E Q P1 | P2 P3 | ;     |                     |     |     |     |
	 0:		TX	EQ
| 1 2    | 3 4 5 | 6 7 8 | 9 10 	 1:		RX	EQ |     |     |     |
| ------ | ----- | ----- | ---------------- | --- | --- | --- |
| Read   |       |       | P2 (Mode)        |     |     |     |
| E Q P1 | P2 ;  |       |   0:  SSB        |     |     |     |
  1:  SSB-DATA
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |
| --- | ----- | ----- | ---- | --- | --- | --- |
  2:  CW/CW-R
Answer
| E Q P1 | P2 P3 | ;   |   3:  FM |     |     |     |
| ------ | ----- | --- | -------- | --- | --- | --- |
  4:  FM-DATA
  5:  AM
  6:  AM-DATA
  7:  FSK/FSK-R
P3 (Equalizer curve)
  0:  OFF
  1:  HB1
  2:  HB2
  3:  FP
  4:  BB1
  5:  BB2
	 6:		C?TX	EQ?/FLAT?RX	EQ?
  7:  U
•	 TX	EQ	setting	in	CW/CW-R	mode	and	FSK/FSK-R	mode	can
not be changed from OFF.
(An error occurs if the setting command is sent.)
ES Sets or reads the Advanced startup option. [TS-590S only] (supported from the firmware version 1.08)
Parameters:
|   2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |
| --- | ----- | ----- | ---- | --- | --- | --- |
P1 (Select the targeted function for Set and Read)
| Set |     |     |   0:  Shiftable RX Frequency during Split Transmission |     |     |     |
| --- | --- | --- | ------------------------------------------------------ | --- | --- | --- |
E S P1 P2 ;
P2
| 1 2  | 3 4 5 | 6 7 8 | 9 10   0:  Function OFF |     |     |     |
| ---- | ----- | ----- | ----------------------- | --- | --- | --- |
| Read |       |       |   1:  Function ON       |     |     |     |
E S P1 ;

| 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |
| --- | ----- | ----- | ---- | --- | --- | --- |
Answer
E S P1 P2 ;
| EX Sets or reads the Menu. |     |     | [TS-590S / TS-590SG common]  |     |     |     |
| -------------------------- | --- | --- | ---------------------------- | --- | --- | --- |
Parameters:
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |
| --- | ----- | ----- | ---- | --- | --- | --- |
P1
  000 ~ 087:  Menu number (TS-590S)
| E X P1   | P1 P1 P2 | P2 P3 P4 | P5                                   |     |     |     |
| -------- | -------- | -------- | ------------------------------------ | --- | --- | --- |
| Set      |          |          |   000 ~ 099:  Menu number (TS-590SG) |     |     |     |
| 11 12 13 | 14 15 16 | 17 18 19 | 20 P2                                |     |     |     |
| P5 P5 P5 | P5 P5 P5 | P5 ;     |   00:  Always 00                     |     |     |     |
P3
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |
| --- | ----- | ----- | ---- | --- | --- | --- |
  0:  Always 0
| Read   |          |          | P4  |     |     |     |
| ------ | -------- | -------- | --- | --- | --- | --- |
| E X P1 | P1 P1 P2 | P2 P3 P4 | ;   |     |     |     |
  0:  Always 0
P5
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |
| --- | ----- | ----- | ---- | --- | --- | --- |
  String of alphanumeric characters for the Menu setting
  (variable length)
| E X P1 | P1 P1 P2 | P2 P3 P4 | P5  |     |     |     |
| ------ | -------- | -------- | --- | --- | --- | --- |
Answer
11 12 13 14 15 16 17 18 19 20 •	 Refer	to	the	following	table	for	the	menus	corresponding	to
parameter P1, and the available settings corresponding to
| P5 P5 P5 | P5 P5 P5 | P5 ; |     |     |     |     |
| -------- | -------- | ---- | --- | --- | --- | --- |
parameter P5.
EX Command Parameter List (for TS-590S)
| Menu  |     |     | Command Parameter (P5) |     |     |     |
| ----- | --- | --- | ---------------------- | --- | --- | --- |
Function
| (P1)                               | 0   | 1 2 | 3 4 5 | 6 7 | 8 9 | 10 ~ |
| ---------------------------------- | --- | --- | ----- | --- | --- | ---- |
| 000 Display brightness             | OFF | 1 2 | 3 4 5 | 6   |     |      |
| 001 Back light color               | 1   | 2   |       |     |     |      |
| 002 Panel key response for double  | 1   | 2 3 |       |     |     |      |
function
| 003 Beep volume                     | OFF | 1 2      | 3 4 5 | 6 7 | 8 9 |     |
| ----------------------------------- | --- | -------- | ----- | --- | --- | --- |
| 004 Sidetone volume                 | OFF | 1 2      | 3 4 5 | 6 7 | 8 9 |     |
| 005 Message playback volume         | OFF | 1 2      | 3 4 5 | 6 7 | 8 9 |     |
| 006 Voice guide volume              | OFF | 1 2      | 3 4 5 | 6 7 |     |     |
| 007 Voice guide speed               | 0   | 1 2      | 3 4   |     |     |     |
| 008 Voice guide language            | EN  | JP       |       |     |     |     |
| 009 Auto announcement               | OFF | ON       |       |     |     |     |
| 010 MHz step (MHz)                  | 0.1 | 0.5 1    |       |     |     |     |
| 011 Tuning control adjustment rate  | 250 | 500 1000 |       |     |     |     |
(Hz)
– 7 –

PC Control Command referenCe guide
| Menu  |     |     | Command Parameter (P5) |     |     |     |
| ----- | --- | --- | ---------------------- | --- | --- | --- |
Function
| (P1) | 0 1 | 2 3 | 4 5 | 6 7 | 8 9 | 10 ~ |
| ---- | --- | --- | --- | --- | --- | ---- |
MULTI/CH control rounding off
| 012 process | OFF ON |     |     |     |     |     |
| ----------- | ------ | --- | --- | --- | --- | --- |
Dedicated step change inside
| 013 | OFF ON |     |     |     |     |     |
| --- | ------ | --- | --- | --- | --- | --- |
the BC band (AM)
MULTI/CH control step change
| 014 for SSB/CW/FSK (kHz) | 0.5 1 | 2.5 5 | 10  |     |     |     |
| ------------------------ | ----- | ----- | --- | --- | --- | --- |
MULTI/CH control step change
| 015 | 5 6.25 | 10 12.5 | 15 20 | 25 30 | 50 100 |     |
| --- | ------ | ------- | ----- | ----- | ------ | --- |
for AM (kHz)
MULTI/CH control step change
| 016 | 5 6.25 | 10 12.5 | 15 20 | 25 30 | 50 100 |     |
| --- | ------ | ------- | ----- | ----- | ------ | --- |
for FM (kHz)
Maximum	number	of	Quick
| 017 | 3 5 | 10  |     |     |     |     |
| --- | --- | --- | --- | --- | --- | --- |
Memory channels
Temporary variable of the
| 018 | OFF ON |     |     |     |     |     |
| --- | ------ | --- | --- | --- | --- | --- |
standard memory frequency
| 019 Program Scan slow down  | OFF ON |     |     |     |     |     |
| --------------------------- | ------ | --- | --- | --- | --- | --- |
function
Program Scan slow down
| 020 | 100 200 | 300 400 | 500 |     |     |     |
| --- | ------- | ------- | --- | --- | --- | --- |
frequency range (Hz)
| 021 Program Scan hold  | OFF ON |     |     |     |     |     |
| ---------------------- | ------ | --- | --- | --- | --- | --- |
| 022 Scan Resume method | TO CO  |     |     |     |     |     |
| 023 Auto mode change   | OFF ON |     |     |     |     |     |
Following speed setting of
| 024 | 0 1 | 2 3 | 4   |     |     |     |
| --- | --- | --- | --- | --- | --- | --- |
AUTO NOTCH
SSB/AM Low Cut transmit filter
| 025 | 10 100 | 200 300 | 400 500 |     |     |     |
| --- | ------ | ------- | ------- | --- | --- | --- |
(Hz)
| 026 SSB/AM High Cut transmit  | 2500 2600 | 2700 2800 | 2900 3000 |     |     |     |
| ----------------------------- | --------- | --------- | --------- | --- | --- | --- |
filter (Hz)
SSB-DATA Low Cut transmit
| 027 | 10 100 | 200 300 | 400 500 |     |     |     |
| --- | ------ | ------- | ------- | --- | --- | --- |
filter (Hz)
| 028 SSB-DATA High Cut transmit  | 2500 2600 | 2700 2800 | 2900 3000 |     |     |     |
| ------------------------------- | --------- | --------- | --------- | --- | --- | --- |
filter (Hz)
Effective change of Speech
| 029 | SOFT HARD |     |     |     |     |     |
| --- | --------- | --- | --- | --- | --- | --- |
Processor
| 030 Transmit equalizer          | OFF HB1 | HB2 FP | BB1 BB2 | C U    |     |     |
| ------------------------------- | ------- | ------ | ------- | ------ | --- | --- |
| 031 Receive equalizer           | OFF HB1 | HB2 FP | BB1 BB2 | FLAT U |     |     |
| 032 Electronic keyer operation  | A B     |        |         |        |     |     |
mode
| 033 Insert keying ON/OFF    | OFF ON  |         |         |         |         |               |
| --------------------------- | ------- | ------- | ------- | ------- | ------- | ------------- |
| Side tone/ pitch frequency  |         |         |         |         |         | up to 1000    |
| 034                         | 300 350 | 400 450 | 500 550 | 600 650 | 700 750 |               |
| setting (Hz)                |         |         |         |         |         | (steps of 50) |
| 035 CW clipping (ms)        | 1 2     | 4 6     |         |         |         |               |
036 Keying weight ratio AUTO 2.5 2.6 2.7 2.8 2.9 3.0 3.1 3.2 3.3 up to 4.0
(steps of 0.1)
Reverse keying auto weight
| 037 | OFF ON |     |     |     |     |     |
| --- | ------ | --- | --- | --- | --- | --- |
ratio
| 038 Bug key function             | OFF ON |     |     |     |     |     |
| -------------------------------- | ------ | --- | --- | --- | --- | --- |
| 039 Paddle dot/dash replacement  | OFF ON |     |     |     |     |     |
setting
| 040 Mic paddle function    | PF PA  |     |     |     |     |     |
| -------------------------- | ------ | --- | --- | --- | --- | --- |
| 041 Auto CW TX in SSB mode | OFF ON |     |     |     |     |     |
Frequency correction for
| 042 | OFF ON |     |     |     |     |     |
| --- | ------ | --- | --- | --- | --- | --- |
changing SSB to CW mode
Break-in null configuration
| 043 at time of keying speed  | OFF ON |     |     |     |     |     |
| ---------------------------- | ------ | --- | --- | --- | --- | --- |
configuration
| 044 FSK shift               | 170 200   | 425 850 |       |     |     |     |
| --------------------------- | --------- | ------- | ----- | --- | --- | --- |
| 045 FSK keying polarity     | OFF ON    |         |       |     |     |     |
| 046 FSK tone frequency (Hz) | 1275 2125 |         |       |     |     |     |
| 047 Mic gain for FM         | 1 2       | 3       |       |     |     |     |
| 048 Power fine              | OFF ON    |         |       |     |     |     |
| 049 Time-out Timer          | OFF 3     | 5 10    | 20 30 |     |     |     |
Configuring the Transverter
| 050 | OFF 1 | 2   |     |     |     |     |
| --- | ----- | --- | --- | --- | --- | --- |
function and power down
TX hold when AT completes
| 051 | OFF ON |     |     |     |     |     |
| --- | ------ | --- | --- | --- | --- | --- |
the tuning
| 052 AT operation when receiving     | OFF ON |     |     |     |     |     |
| ----------------------------------- | ------ | --- | --- | --- | --- | --- |
| 053 HF linear amplifier control     | OFF 1  | 2 3 |     |     |     |     |
| 054 50 MHz linear amplifier control | OFF 1  | 2 3 |     |     |     |     |
| 055 Constant recording              | OFF ON |     |     |     |     |     |
Voice/ message playback
| 056 | OFF ON |     |     |     |     |     |
| --- | ------ | --- | --- | --- | --- | --- |
repeat
057 Voice/ message playback  0 1 2 3 4 5 6 7 8 9 up to 60 (steps
| repeat duratin (seconds)    |        |     |     |     |     | of 1) |
| --------------------------- | ------ | --- | --- | --- | --- | ----- |
| 058 Split transfer function | OFF ON |     |     |     |     |       |
Write split transfer data to the
| 059 | OFF ON |     |     |     |     |     |
| --- | ------ | --- | --- | --- | --- | --- |
VFO
| 060 Transmit inhibit | OFF ON |     |     |     |     |     |
| -------------------- | ------ | --- | --- | --- | --- | --- |
– 8 –

PC Control Command referenCe guide
| Menu  |     |     | Command Parameter (P5) |     |     |     |
| ----- | --- | --- | ---------------------- | --- | --- | --- |
Function
| (P1) | 0 1 | 2 3 | 4 5 | 6 7 | 8 9 | 10 ~ |
| ---- | --- | --- | --- | --- | --- | ---- |
COM port communication
| 061 speed | 4800 9600 | 19200 38400 | 57600 115200 |     |     |     |
| --------- | --------- | ----------- | ------------ | --- | --- | --- |
USB port communication
| 062 | 4800 9600 | 19200 38400 | 57600 115200 |     |     |     |
| --- | --------- | ----------- | ------------ | --- | --- | --- |
speed
| 063 DATA modulation line          | ACC2 USB |     |     |     |     |     |
| --------------------------------- | -------- | --- | --- | --- | --- | --- |
| 064 USB audio input level         | 0 1      | 2 3 | 4 5 | 6 7 | 8 9 |     |
| 065 USB audio output level        | 0 1      | 2 3 | 4 5 | 6 7 | 8 9 |     |
| 066 ACC2 terminal AF input level  | 0 1      | 2 3 | 4 5 | 6 7 | 8 9 |     |
| 067 ACC2 terminal AF output level | 0 1      | 2 3 | 4 5 | 6 7 | 8 9 |     |
| 068 External AF output beep mix   | OFF ON   |     |     |     |     |     |
| 069 DATA VOX                      | OFF ON   |     |     |     |     |     |
up to 100
| 070 DATA VOX delay | 0 5 | 10 15 | 20 25 | 30 35 | 40 45 |     |
| ------------------ | --- | ----- | ----- | ----- | ----- | --- |
(steps of 5)
DATA VOX gain for USB audio
| 071 | 0 1 | 2 3 | 4 5 | 6 7 | 8 9 |     |
| --- | --- | --- | --- | --- | --- | --- |
input
DATA VOX gain for ACC2
| 072 | 0 1 | 2 3 | 4 5 | 6 7 | 8 9 |     |
| --- | --- | --- | --- | --- | --- | --- |
terminal input
| 073 PKS polarity change   | OFF ON |     |     |     |     |     |
| ------------------------- | ------ | --- | --- | --- | --- | --- |
| 074 Busy transmit inhibit | OFF ON |     |     |     |     |     |
CTCSS mute operation
| 075 | 1 2 |     |     |     |     |     |
| --- | --- | --- | --- | --- | --- | --- |
change
PSQ	control	signal	logic
| 076 | LO OPEN |     |     |     |     |     |
| --- | ------- | --- | --- | --- | --- | --- |
selection
PSQ	control	signal	output
| 077 | OFF BSY | SQL SND | BSY-SND SQL-SND |     |     |     |
| --- | ------- | ------- | --------------- | --- | --- | --- |
condition
| 078 APO function (minutes) | OFF 60 | 120 180 |     |     |     |     |
| -------------------------- | ------ | ------- | --- | --- | --- | --- |
079 Panel PF A function
080 Panel PF B function
081 Mic PF 1 function
| 082 Mic  PF 2 function | 000 ~ 255 (3-digit) |     |     |     |     |     |
| ---------------------- | ------------------- | --- | --- | --- | --- | --- |
Refer to the TS-590S instruction manual for the numbers and functions. (When the function is turned
083 Mic  PF 3 function
OFF, 255 is used.)
084 Mic  PF 4 function
085 Mic  PF (DWN) function
086 Mic  PF (UP) function
| 087 Power on message | Power on Message (up to 8 ASCII characters) |     |     |     |     |     |
| -------------------- | ------------------------------------------- | --- | --- | --- | --- | --- |
EX Command Parameter List (for TS-590SG)
| Menu  |     |     | Command Parameter (P5) |     |     |     |
| ----- | --- | --- | ---------------------- | --- | --- | --- |
Function
| (P1)                               | 0 1                                                | 2 3 | 4 5 | 6 7 | 8 9  | 10 ~ |
| ---------------------------------- | -------------------------------------------------- | --- | --- | --- | ---- | ---- |
| 000 Display brightness             | Version information (4 ASCII characters) read only |     |     |     |      |      |
| 001 Power on message               | Power on Message (up to 8 ASCII characters)        |     |     |     |      |      |
| 002 Display brightness             | OFF 1                                              | 2 3 | 4 5 | 6   |      |      |
| 003 Back light color               | 1 2                                                | 3 4 | 5 6 | 7 8 | 9 10 |      |
| 004 Panel key response for double  | 1 2                                                | 3   |     |     |      |      |
function
~ 20
| 005 Beep volume | OFF 1 | 2 3 | 4 5 | 6 7 | 8 9 |     |
| --------------- | ----- | --- | --- | --- | --- | --- |
(steps of 1)
~ 20
| 006 Sidetone volume | OFF 1 | 2 3 | 4 5 | 6 7 | 8 9 | (steps of 1) |
| ------------------- | ----- | --- | --- | --- | --- | ------------ |
~ 20
| 007 Message playback volume | OFF 1 | 2 3 | 4 5 | 6 7 | 8 9 |     |
| --------------------------- | ----- | --- | --- | --- | --- | --- |
(steps of 1)
~ 20
| 008 Voice guide volume | OFF 1 | 2 3 | 4 5 | 6 7 | 8 9 |     |
| ---------------------- | ----- | --- | --- | --- | --- | --- |
(steps of 1)
| 009 Voice guide speed    | 0 1     | 2 3 | 4   |     |     |     |
| ------------------------ | ------- | --- | --- | --- | --- | --- |
| 010 Voice guide language | EN JP   |     |     |     |     |     |
| 011 Auto announcement    | OFF 1   | 2   |     |     |     |     |
| 012 MHz step (MHz)       | 0.1 0.5 | 1   |     |     |     |     |
Tuning control adjustment rate
| 013 | 250 500 | 1000 |     |     |     |     |
| --- | ------- | ---- | --- | --- | --- | --- |
(Hz)
MULTI/CH control rounding off
| 014 process | OFF ON |     |     |     |     |     |
| ----------- | ------ | --- | --- | --- | --- | --- |
Dedicated step change inside
| 015 | OFF ON |     |     |     |     |     |
| --- | ------ | --- | --- | --- | --- | --- |
the BC band (AM)
MULTI/CH control step change
| 016 for SSB (kHz) | OFF 0.5 | 0.5 1 | 2.5 5 | 10  |     |     |
| ----------------- | ------- | ----- | ----- | --- | --- | --- |
MULTI/CH control step change
| 017 | OFF 0.5 | 0.5 1 | 2.5 5 | 10  |     |     |
| --- | ------- | ----- | ----- | --- | --- | --- |
for CW/ FSK (kHz)
MULTI/CH control step change
| 018 | OFF 5 | 6.25 10 | 12.5 15 | 20 25 | 30 50 | P5=10: 100 |
| --- | ----- | ------- | ------- | ----- | ----- | ---------- |
for AM (kHz)
MULTI/CH control step change
| 019 | OFF 5 | 6.25 10 | 12.5 15 | 20 25 | 30 50 | P5=10: 100 |
| --- | ----- | ------- | ------- | ----- | ----- | ---------- |
for FM (kHz)
Shiftable RX frequency during
| 020 | OFF ON |     |     |     |     |     |
| --- | ------ | --- | --- | --- | --- | --- |
split transmission
| 021 Maximum	number	of	Quick	 | 3 5 | 10  |     |     |     |     |
| ---------------------------- | --- | --- | --- | --- | --- | --- |
Memory channels
Temporary variable of the
| 022 standard/ Extention  memory  | OFF ON |     |     |     |     |     |
| -------------------------------- | ------ | --- | --- | --- | --- | --- |
frequency
– 9 –

PC Control Command referenCe guide
| Menu  |     |     | Command Parameter (P5) |     |     |     |
| ----- | --- | --- | ---------------------- | --- | --- | --- |
Function
| (P1) | 0 1 | 2 3 | 4 5 | 6 7 | 8 9 | 10 ~ |
| ---- | --- | --- | --- | --- | --- | ---- |
Program Scan slow down
| 023 function | OFF ON |     |     |     |     |     |
| ------------ | ------ | --- | --- | --- | --- | --- |
Program Scan slow down
| 024 | 100 200 | 300 400 | 500 |     |     |     |
| --- | ------- | ------- | --- | --- | --- | --- |
frequency range (Hz)
| 025 Program Scan hold        | OFF ON  |     |     |     |     |     |
| ---------------------------- | ------- | --- | --- | --- | --- | --- |
| 026 Scan Resume method       | TO CO   |     |     |     |     |     |
| 027 Auto mode change         | OFF ON  |     |     |     |     |     |
| Low Cut/ Low Cut and Width/  | 1  2    |     |     |     |     |     |
| 028                          | (WIDTH/ |     |     |     |     |     |
| Shift  change (SSB)?         | (HI/LO) |     |     |     |     |     |
SHIFT)
2
| Low Cut/ Low Cut and Width/   | 1  (WIDTH/ |     |     |     |     |     |
| ----------------------------- | ---------- | --- | --- | --- | --- | --- |
| 029 Shift  change (SSB-DATA)? | (HI/LO)    |     |     |     |     |     |
SHIFT)
Following speed setting of
| 030 | 0 1 | 2 3 | 4   |     |     |     |
| --- | --- | --- | --- | --- | --- | --- |
AUTO NOTCH
SSB/AM Low Cut transmit filter
| 031 (Hz) | 10 100 | 200 300 | 400 500 |     |     |     |
| -------- | ------ | ------- | ------- | --- | --- | --- |
SSB/AM High Cut transmit
| 032 | 2500 2600 | 2700 2800 | 2900 3000 |     |     |     |
| --- | --------- | --------- | --------- | --- | --- | --- |
filter (Hz)
SSB-DATA Low Cut transmit
| 033 filter (Hz) | 10 100 | 200 300 | 400 500 |     |     |     |
| --------------- | ------ | ------- | ------- | --- | --- | --- |
SSB-DATA High Cut transmit
| 034 | 2500 2600 | 2700 2800 | 2900 3000 |     |     |     |
| --- | --------- | --------- | --------- | --- | --- | --- |
filter (Hz)
Effective change of Speech
| 035 Processor          | SOFT HARD |        |         |        |     |     |
| ---------------------- | --------- | ------ | ------- | ------ | --- | --- |
| 036 Transmit equalizer | OFF HB1   | HB2 FP | BB1 BB2 | C U    |     |     |
| 037 Receive equalizer  | OFF HB1   | HB2 FP | BB1 BB2 | FLAT U |     |     |
Electronic keyer operation
| 038 | A B |     |     |     |     |     |
| --- | --- | --- | --- | --- | --- | --- |
mode
| 039 Insert keying ON/OFF    | OFF ON |     |     |     |     |             |
| --------------------------- | ------ | --- | --- | --- | --- | ----------- |
| Side tone/ pitch frequency  |        |     |     |     |     | up to 1000  |
040 setting (Hz) 300 350 400 450 500 550 600 650 700 750 (steps of 50)
| 041 CW clipping (ms) | 1 2 | 4 6 |     |     |     |     |
| -------------------- | --- | --- | --- | --- | --- | --- |
up to 4.0
042 Keying weight ratio AUTO 2.5 2.6 2.7 2.8 2.9 3.0 3.1 3.2 3.3
(steps of 0.1)
Reverse keying auto weight
| 043 ratio            | OFF ON |     |     |     |     |     |
| -------------------- | ------ | --- | --- | --- | --- | --- |
| 044 Bug key function | OFF ON |     |     |     |     |     |
Paddle dot/dash replacement
| 045 | OFF ON |     |     |     |     |     |
| --- | ------ | --- | --- | --- | --- | --- |
setting
| 046 Mic paddle function    | PF PA  |     |     |     |     |     |
| -------------------------- | ------ | --- | --- | --- | --- | --- |
| 047 Auto CW TX in SSB mode | OFF ON |     |     |     |     |     |
Frequency correction for
| 048 changing SSB to CW mode | OFF ON |     |     |     |     |     |
| --------------------------- | ------ | --- | --- | --- | --- | --- |
Break-in null configuration
| 049 at time of keying speed  | OFF ON |     |     |     |     |     |
| ---------------------------- | ------ | --- | --- | --- | --- | --- |
configuration
| 050 FSK shift               | 170 200   | 425 850 |       |     |     |     |
| --------------------------- | --------- | ------- | ----- | --- | --- | --- |
| 051 FSK keying polarity     | OFF ON    |         |       |     |     |     |
| 052 FSK tone frequency (Hz) | 1275 2125 |         |       |     |     |     |
| 053 Mic gain for FM         | 1 2       | 3       |       |     |     |     |
| 054 Power fine              | OFF ON    |         |       |     |     |     |
| 055 Time-out Timer          | OFF 3     | 5 10    | 20 30 |     |     |     |
Configuring the Transverter
| 056 | OFF 1 | 2   |     |     |     |     |
| --- | ----- | --- | --- | --- | --- | --- |
function and power down
TX hold when AT completes
| 057 | OFF ON |     |     |     |     |     |
| --- | ------ | --- | --- | --- | --- | --- |
the tuning
| 058 AT operation when receiving     | OFF ON |     |     |     |     |     |
| ----------------------------------- | ------ | --- | --- | --- | --- | --- |
| 059 HF linear amplifier control     | OFF 1  | 2 3 | 4 5 |     |     |     |
| 060 50 MHz linear amplifier control | OFF 1  | 2 3 | 4 5 |     |     |     |
| 061 Constant recording              | OFF ON |     |     |     |     |     |
Voice/ message playback
| 062 repeat                  | OFF ON |     |     |     |     |              |
| --------------------------- | ------ | --- | --- | --- | --- | ------------ |
| Voice/ message playback     |        |     |     |     |     | up to 60     |
| 063                         | 0 1    | 2 3 | 4 5 | 6 7 | 8 9 |              |
| repeat duratin (seconds)    |        |     |     |     |     | (steps of 1) |
| 064 Split transfer function | OFF ON |     |     |     |     |              |
Write split transfer data to the
| 065 VFO              | OFF ON |     |     |     |     |     |
| -------------------- | ------ | --- | --- | --- | --- | --- |
| 066 Transmit inhibit | OFF ON |     |     |     |     |     |
COM port communication
| 067 | 4800 9600 | 19200 38400 | 57600 115200 |     |     |     |
| --- | --------- | ----------- | ------------ | --- | --- | --- |
speed
USB port communication
| 068 speed                | 4800 9600 | 19200 38400 | 57600 115200 |     |     |     |
| ------------------------ | --------- | ----------- | ------------ | --- | --- | --- |
| 069 DATA modulation line | ACC2 USB  |             |              |     |     |     |
Audio source of SEND/PTT
| 070 transmission for data | FRONT REAR |     |     |     |     |     |
| ------------------------- | ---------- | --- | --- | --- | --- | --- |
mode
| 071 USB audio input level | 0 1 | 2 3 | 4 5 | 6 7 | 8 9 |     |
| ------------------------- | --- | --- | --- | --- | --- | --- |
– 10 –

PC Control Command referenCe guide
| Menu  |     |     | Command Parameter (P5) |     |     |     |
| ----- | --- | --- | ---------------------- | --- | --- | --- |
Function
| (P1)                              | 0   | 1 2 | 3 4 5 | 6 7 | 8 9 | 10 ~ |
| --------------------------------- | --- | --- | ----- | --- | --- | ---- |
| 072 USB audio output level        | 0   | 1 2 | 3 4 5 | 6 7 | 8 9 |      |
| 073 ACC2 terminal AF input level  | 0   | 1 2 | 3 4 5 | 6 7 | 8 9 |      |
| 074 ACC2 terminal AF output level | 0   | 1 2 | 3 4 5 | 6 7 | 8 9 |      |
| 075 External AF output beep mix   | OFF | ON  |       |     |     |      |
| 076 DATA VOX                      | OFF | ON  |       |     |     |      |
up to 100
| 077 DATA VOX delay | 0   | 5 10 | 15 20 25 | 30 35 | 40 45 |     |
| ------------------ | --- | ---- | -------- | ----- | ----- | --- |
(steps of 5)
DATA VOX gain for USB audio
| 078 | 0   | 1 2 | 3 4 5 | 6 7 | 8 9 |     |
| --- | --- | --- | ----- | --- | --- | --- |
input
| 079 DATA VOX gain for ACC2  | 0   | 1 2 | 3 4 5 | 6 7 | 8 9 |     |
| --------------------------- | --- | --- | ----- | --- | --- | --- |
terminal input
| 080 PKS polarity change   | OFF | ON  |     |     |     |     |
| ------------------------- | --- | --- | --- | --- | --- | --- |
| 081 Busy transmit inhibit | OFF | ON  |     |     |     |     |
CTCSS mute operation
| 082 | 1   | 2   |     |     |     |     |
| --- | --- | --- | --- | --- | --- | --- |
change
PSQ	control	signal	logic
| 083 | LO  | OPEN |     |     |     |     |
| --- | --- | ---- | --- | --- | --- | --- |
selection
PSQ	control	signal	output
| 084 | OFF | BSY SQL | SND BSY-SND SQL-SND |     |     |     |
| --- | --- | ------- | ------------------- | --- | --- | --- |
condition
| 085 DRV connector output function | DRO | ANT    |     |     |     |     |
| --------------------------------- | --- | ------ | --- | --- | --- | --- |
| 086 APO function (minutes)        | OFF | 60 120 | 180 |     |     |     |
087 Panel PF A function
088 Panel PF B function
089 RIT Key function
090 XIT Key function
091 CL Key function
Front panel MULTI/CH key
092 assignment (exclude CW
| mode) | 000 ~ 255 (3-digit) |     |     |     |     |     |
| ----- | ------------------- | --- | --- | --- | --- | --- |
Front panel MULTI/CH key  Refer to the TS-590SG instruction manual for the numbers and functions. (When the function is turned
| 093 | OFF, 255 is used.) |     |     |     |     |     |
| --- | ------------------ | --- | --- | --- | --- | --- |
assignment (CW mode)
094 Mic PF 1 function
095 Mic  PF 2 function
096 Mic  PF 3 function
097 Mic  PF 4 function
098 Mic  PF (DWN) function
099 Mic  PF (UP) function
[TS-590S / TS-590SG common]
FA / FB Sets or reads the VFO A/ VFO B frequency.
Parameters:
| 1 2 | 3 4 5 | 6 7 8 | 9 10 P1 |     |     |     |
| --- | ----- | ----- | ------- | --- | --- | --- |
  Frequency (11 digits in Hz)
| F A / B P1 | P1 P1 P1 | P1 P1 P1 | P1  |     |     |     |
| ---------- | -------- | -------- | --- | --- | --- | --- |
Set
| 11 12 13 | 14 15 16 | 17 18 19 | 20  |     |     |     |
| -------- | -------- | -------- | --- | --- | --- | --- |
•	 For	example,	enter	00014195000	for	14.195	MHz.		Blank	digits
| P1 P1 P1 | ;     |       | must be entered as 0. |     |     |     |
| -------- | ----- | ----- | --------------------- | --- | --- | --- |
| 1 2      | 3 4 5 | 6 7 8 | 9 10                  |     |     |     |
Read
F A / B ;
| 1 2        | 3 4 5    | 6 7 8    | 9 10 |     |     |     |
| ---------- | -------- | -------- | ---- | --- | --- | --- |
| F A / B P1 | P1 P1 P1 | P1 P1 P1 | P1   |     |     |     |
Answer
| 11 12 13 | 14 15 16 | 17 18 19 | 20  |     |     |     |
| -------- | -------- | -------- | --- | --- | --- | --- |
P1 P1 P1 ;
| FL  |     |     | [TS-590S / TS-590SG common]  |     |     |     |
| --- | --- | --- | ---------------------------- | --- | --- | --- |
Sets and reads the IF filter.
Parameters:
| 1 2 | 3 4 5 | 6 7 8 | 9 10 P1 |     |     |     |
| --- | ----- | ----- | ------- | --- | --- | --- |
Set
| F L P1 | ;   |     |   1:  IF Filter A |     |     |     |
| ------ | --- | --- | ----------------- | --- | --- | --- |
  2:  IF Filter B
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |
| --- | ----- | ----- | ---- | --- | --- | --- |
Read
F L ;
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |
| --- | ----- | ----- | ---- | --- | --- | --- |
Answer
F L P1 ;
– 11 –

PC Control Command referenCe guide
FR / FT Selects or reads the VFO or Memory channel. [TS-590S / TS-590SG common]
Parameters:
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
P1
| Set        |     |     |   0:  VFO A |
| ---------- | --- | --- | ----------- |
| F R / T P1 | ;   |     |             |
  1:  VFO B
| 1 2 | 3 4 5 6 | 7 8 9 | 10   2:  Memory Channel |
| --- | ------- | ----- | ----------------------- |
Read
| F R / T | ;   |     |     |
| ------- | --- | --- | --- |
•	 When	using	the	FR	command	to	select	VFO	A	or	VFO	B,	the
1 2 3 4 5 6 7 8 9 10 selected VFO changes to the simplex state.  When using the FT
Answer command, the selected VFO changes to the split state.
| F R / T P1 | ;   |     |     |
| ---------- | --- | --- | --- |
•	 You	cannot	use	the	FT	command	to	select	Memory	Channel
mode.  Use only the FR command.
FS Sets and reads the Fine Tuning function status. [TS-590S / TS-590SG common]
Parameters:
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
P1
| Set    |     |     |   0:  Fine Tuning function OFF |
| ------ | --- | --- | ------------------------------ |
| F S P1 | ;   |     |                                |
  1:  Fine Tuning function ON
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
Read
| F S | ;       |       |     |
| --- | ------- | ----- | --- |
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
Answer
| F S P1 | ;   |     |     |
| ------ | --- | --- | --- |
FV Verifies the Firmware version. [TS-590S / TS-590SG common]
Parameters:
| 1 2 | 3 4 5 6 | 7 8 9 | 10 P1 |
| --- | ------- | ----- | ----- |
Read
  Reads out the character string of the firmware version.
| F V | ;   |     |     |
| --- | --- | --- | --- |
1 2 3 4 5 6 7 8 9 10 •	 For	example,	for	firmware	version	1.00,	it	reads	“FV1.00;”.
Answer
| F V P1 | P1 P1 P1 | ;   |                              |
| ------ | -------- | --- | ---------------------------- |
| FW     |          |     | [TS-590S / TS-590SG common]  |
Sets or reads the DSP filtering bandwidth.
Parameters:
| 1 2 | 3 4 5 6 | 7 8 9 | 10 P1 |
| --- | ------- | ----- | ----- |
Set
| F W P1 | P1 P1 P1 | ;     |   0000 ~ 9999 (in Hz) |
| ------ | -------- | ----- | --------------------- |
| 1 2    | 3 4 5 6  | 7 8 9 | 10                    |
CW:
Read
F W ; •	 0050,	0080,	0100,	0150,	0200,	0250,	0300,	0400,	0500,	0600,
1000, 1500, 2000, 2500
1 2 3 4 5 6 7 8 9 10 •	 An	entered	value	of	0049	or	lower	results	in	0050	being
Answer entered.  An entered value of any other number not listed will
| F W P1 | P1 P1 P1 | ;   |     |
| ------ | -------- | --- | --- |
result in the closest lower value being entered (for example,
1400 will revert to 1000). A value of 2501 or higher results in
2500 being entered.
FSK:
•	 0250,	0500,	1000,	1500
•	 An	entered	value	of	0249	or	lower	results	in	0250	being
entered.  An entered value of any other number not listed will
result in the closest lower value being entered (for example,
1400 will revert to 1000). A value of 1501 or higher results in
1500 being entered.
FM: (Modulation degree setting)
•	 0000	(Normal),	0001	(Narrow)
•	 Use	the	SH	and	SL	commands	to	change	the	HIGH	cut/LOW	cut
for SSB/AM/FM.
•	 The	FW	command	cannot	be	used	in	SSB	or	AM	mode.
•	 When	entering	an	unused	number,	the	closest	lower	value	will
be automatically entered.
– 12 –

PC Control Command referenCe guide
| GC Sets or reads the AGC. |     |     | [TS-590S / TS-590SG common]  |
| ------------------------- | --- | --- | ---------------------------- |
Parameters:
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
P1
| Set    |     |     |   0:  AGC Off |
| ------ | --- | --- | ------------- |
| G C P1 | ;   |     |               |
  1:  AGC Slow
| 1 2 3 | 4 5 6 | 7 8 9 | 10   2:  AGC Fast |
| ----- | ----- | ----- | ----------------- |
Read   3:  AGC Off ? On (AGC returns to its Slow/Fast status before
| G C ; |       |       |   turning Off.) |
| ----- | ----- | ----- | --------------- |
| 1 2 3 | 4 5 6 | 7 8 9 | 10              |
•	 This	command	cannot	be	performed	in	FM	mode	(an	error
Answer
| G C P1 | ;   |     | sounds). |
| ------ | --- | --- | -------- |
•	 Entering	a	P1	parameter	value	of	4	or	higher	causes	an	error
tone to sound.
•	 A	P1	parameter	value	of	3	is	used	only	for	turning	AGC	On.
•	 While	AGC	is	On,	entering	a	P1	parameter	value	of	3	will	not
change the AGC status.
GT Sets or reads the AGC time constant. [TS-590S / TS-590SG common]
Parameters:
| 1 2 3  | 4 5 6 | 7 8 9 | 10 P1                     |
| ------ | ----- | ----- | ------------------------- |
| Set    |       |       |   01 ~ 20 (in steps of 1) |
| G T P1 | P1 ;  |       |                           |
1 2 3 4 5 6 7 8 9 10 •	 Entering	a	P1	parameter	value	of	00	results	in	01	being	entered
Read
and entering a P1 parameter value higher than 20 results in 20
| G T ; |     |     |     |
| ----- | --- | --- | --- |
being entered.
1 2 3 4 5 6 7 8 9 10 •	 If	AGC	is	OFF	or	while	in	FM	mode,	the	GT	command	cannot	be
Answer read (an error tone sounds).
| G T P1 | P1 ; |     |                              |
| ------ | ---- | --- | ---------------------------- |
| ID     |      |     | [TS-590S / TS-590SG common]  |
Reads the transceiver ID number.
Parameters:
| 1 2 3 | 4 5 6 | 7 8 9 | 10 P1 |
| ----- | ----- | ----- | ----- |
Read
| I D ; |     |     |   021:  TS-590S |
| ----- | --- | --- | --------------- |
  023:  TS-590SG
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
Answer
| I D P1 | P1 P1 ; |     |     |
| ------ | ------- | --- | --- |
– 13 –

PC Control Command referenCe guide
| IF  |     |     | [TS-590S / TS-590SG common]  |
| --- | --- | --- | ---------------------------- |
Reads the transceiver status.
Parameters:
| 1 2 | 3 4 5 | 6 7 8 | 9 10 P1 |
| --- | ----- | ----- | ------- |
Read   11 digit displayed frequency (for example, 00014175000 is
| I F | ;   |     |     |
| --- | --- | --- | --- |
  14.175 MHz)
P2
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
  Spaces (5)
| I F P1 | P1 P1 P1 | P1 P1 P1 | P1 P3 |
| ------ | -------- | -------- | ----- |
  RIT/XIT frequency ±9990 Hz
| 11 12 | 13 14 15 | 16 17 18 19 | 20 P4 |
| ----- | -------- | ----------- | ----- |
  0:  RIT OFF
| P1 P1 P1 | P2 P2 P2 | P2 P2 P3    | P3           |
| -------- | -------- | ----------- | ------------ |
| Answer   |          |             |   1:  RIT ON |
| 21 22    | 23 24 25 | 26 27 28 29 | 30 P5        |
  0:  XIT OFF
| P3 P3 P3 | P4 P5 P6 | P7 P7 P8 | P9   1:  XIT ON |
| -------- | -------- | -------- | --------------- |
P6, P7
| 31 32 | 33 34 35 | 36 37 38 39 | 40  |
| ----- | -------- | ----------- | --- |
  Memory channel number (refer to the MC command)
| P10 P11 P12 | P13 P14 P14 | P15 ; | P8  |
| ----------- | ----------- | ----- | --- |
  0:  RX
  1:  TX
P9
  Operating mode (refer to the MD command)
P10
  Function (refer to the FR/FT commands)
P11
  Scan status (refer to the SC command)
P12
  0:  Simplex operation
  1:  Split operation
P13
  0:  OFF
  1:  Tone ON
  2:  CTCSS ON
  3:  Cross Tone ON
P14
  00 ~ 42:  Tone/ CTCSS frequency (refer to the TN/CN
  commands)
  When Tone is ON, this number is the Tone frequency.  When
  CTCSS is ON, this number is the CTCSS frequency.  When
  Cross Tone is ON, the transceiver transmits on the Tone
  frequency and receives on the CTCSS frequency.  When OFF,
   it shows the Tone frequency.
P15
  0:  Always 0
•	 While	the	Auto	Information	(AI)	function	is	ON,	a	response	is
automatically sent when the RIT/XIT frequency is changed or
the Memory channel frequency is changed.
•	 The	IF	command	cannot	read	the	transceiver	status	while	it	is	in
Data mode.
[TS-590S / TS-590SG common]
IS Sets and reads the DSP Filter Shift.
Parameters:
| 1 2 | 3 4 5 | 6 7 8 | 9 10 P1 |
| --- | ----- | ----- | ------- |
Set
  Always a space
| I S P1 | P2 P2 P2 | P2 ; |     |
| ------ | -------- | ---- | --- |
P2
| 1 2 | 3 4 5 | 6 7 8 | 9 10   0000 ~ 9999 (in Hz) |
| --- | ----- | ----- | -------------------------- |
Read
| I S | ;   |     | CW: |
| --- | --- | --- | --- |
•	 0300,	0350,	0400,	0450,	0500,	0550,	0600,	0650,	0700,	0750,
| 1 2    | 3 4 5    | 6 7 8 | 9 10                         |
| ------ | -------- | ----- | ---------------------------- |
| Answer |          |       | 0800, 0850, 0900, 0950, 1000 |
| I S P1 | P2 P2 P2 | P2 ;  |                              |
•	 An	entered	value	of	0299	or	lower	results	in	0300	being
entered.  An entered value of any other number not listed will
result in the closest lower value being entered (for example,
0633 will revert to 0600). A value of 1001 or higher results in
1000 being entered.
•	 Use	the	SH	and	SL	commands	to	change	the	slope	tune	for
SSB/AM/FM/SSB DATA/FM DATA mode.
•	 The	IS	command	cannot	be	used	in	any	mode	other	than	CW/
CW-R.
– 14 –

PC Control Command referenCe guide
KS Sets and reads the Keying speed. [TS-590S / TS-590SG common]
Parameters:
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |
| --- | ----- | ----- | ---- | --- | --- | --- |
P1
| Set    |       |     |   004 ~ 060 (in steps of 1) |     |     |     |
| ------ | ----- | --- | --------------------------- | --- | --- | --- |
| K S P1 | P1 P1 | ;   |                             |     |     |     |
1 2 3 4 5 6 7 8 9 10 •	 An	entered	value	of	003	or	lower	results	in	004	being
Read entered.  A value of 061 or higher results in 060 being entered.
K S ;
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |
| --- | ----- | ----- | ---- | --- | --- | --- |
Answer
| K S P1 | P1 P1 | ;   |     |     |     |     |
| ------ | ----- | --- | --- | --- | --- | --- |
[TS-590S / TS-590SG common]
KY Converts the entered characters into morse code while keying.
Parameters:
| 1 2 | 3 4 5 | 6 7 8 | 9 10 P1 |     |     |     |
| --- | ----- | ----- | ------- | --- | --- | --- |
   For Setting 1, always enter a space.
| K Y P1 | P2 P2 P2 | P2 P2 P2 | P2  |     |     |     |
| ------ | -------- | -------- | --- | --- | --- | --- |
   For Setting 2, entering 0 will cause Setting 1 to stop.  An error
11 12 13 14 15 16 17 18 19 20   will occur if any value other than 0 is entered.
Set 1
  0:  Character buffer space
| P2 P2 P2 | P2 P2 P2 | P2 P2 P2 | P2  |     |     |     |
| -------- | -------- | -------- | --- | --- | --- | --- |
  1:  No character buffer space
| 21 22 23 | 24 25 26 | 27 28 29 | 30  |     |     |     |
| -------- | -------- | -------- | --- | --- | --- | --- |
P2
P2 P2 P2 P2 P2 P2 P2 ;    Enter a character string for keying.
   The characters listed in the following table can be entered.
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |
| --- | ----- | ----- | ---- | --- | --- | --- |
Set 2
| K Y P1 | ;     |       | A B  | C D E | F G H | I J |
| ------ | ----- | ----- | ---- | ----- | ----- | --- |
|        |       |       | K L  | M N O | P Q R | S T |
| 1 2    | 3 4 5 | 6 7 8 | 9 10 |       |       |     |
| Read   |       |       | U V  | W X Y | Z     |     |
| K Y    | ;     |       | a b  | c d e | f g h | i j |
|        |       |       | k l  | m n o | p q r | s t |
| 1 2    | 3 4 5 | 6 7 8 | 9 10 |       |       |     |
| Answer |       |       | u v  | w x y | z     |     |
K Y P1 ;
|     |     |     | 0 1     | 2 3 4  | 5 6 7 | 8 9 |
| --- | --- | --- | ------- | ------ | ----- | --- |
|     |     |     | (space) | ' " (  | ) * + | , – |
|     |     |     | . /     | : = ?  | @     |     |
  Using abbreviations, you can enter the symbols listed in the
  following table.
|     |     |     | Abbreviation | Symbol | Abbreviation | Symbol |
| --- | --- | --- | ------------ | ------ | ------------ | ------ |
|     |     |     | BT           | [      | SK           | >      |
|     |     |     | AR           | _      | KN           | ]      |
|     |     |     | AS           | <      | BK           | \      |
|     |     |     | HH           | #      | SN           | %      |
•	 Parameter	P2	has	a	fixed	length	of	24	bits.		Characters	that	are
left blank will be filled with spaces, but these spaces will not be
converted to morse code.
•	 When	sending	a	string	of	25	characters	or	more,	they	are	sent
in split. (If there is no space in the buffer of the transceiver, the
result is an error.)
•	 Although	you	can	use	lower-case	letters	as	well	as	upper-
case letters for the P2 parameter, there is no distinction made
between them when sending the morse code.
•	 ";"	(semicolon)	can	not	be	used	for	the	parameter	P2.
[TS-590S / TS-590SG common]
LK Sets and reads the Lock status.
Parameters:
| 1 2 | 3 4 5 | 6 7 8 | 9 10 P1 |     |     |     |
| --- | ----- | ----- | ------- | --- | --- | --- |
Set
  0:  Lock OFF
L K P1 P2 ;
  1:  Lock ON
| 1 2  | 3 4 5 | 6 7 8 | 9 10 P2        |     |     |     |
| ---- | ----- | ----- | -------------- | --- | --- | --- |
| Read |       |       |   0:  Always 0 |     |     |     |
L K ;
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |
| --- | ----- | ----- | ---- | --- | --- | --- |
Answer
L K P1 P2 ;
– 15 –

PC Control Command referenCe guide
LM Sets and reads the VGS-1 electric keyer recording status. [TS-590S / TS-590SG common]
Parameters:
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
P1
| Set    |      |     |   0:  Not recording (used only as response) |
| ------ | ---- | --- | ------------------------------------------- |
| L M P1 | P2 ; |     |                                             |
  1:  Channel 1
| 1 2 3 | 4 5 6 | 7 8 9 | 10   2:  Channel 2 |
| ----- | ----- | ----- | ------------------ |
Read   3:  Channel 3
| L M ; |     |     |     |
| ----- | --- | --- | --- |
  4:  Channel 4
  5:  RX (constant recording)
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
P2
Answer
L M P1 P2 P3 P3 P3 ;   0:  Recording is inactive (recording stops by the setting
  command)
  1:  Recording is ready
  2:  Start recording (displays while recording by the response
  command)
  3:  Recording is ready*
  4:  Start recording* (displays while recording by the response
  5:  Erase (Set commnd only)
* This parameter is used in recording the input voice from the
rear terminal (USB audio or ANI terminal of ACC2 connector).
(Voice message recording only)
P3
  000 ~ 100
When a recording is saved to Channels 1 and 2:
•	 Shows	the	remaining	recording	time	as	000	~	030	(seconds).
When a recording is saved to Channels 3 and 4:
•	 Shows	the	remaining	recording	time	as	000	~	015	(seconds).
CW message:
•	 Shows	the	recording	progress	as	000	~	100	(%).
•	 Entering	a	P1	parameter	value	other	than	those	listed	causes	an
error.
•	 When	parameter	P1	is	set	to	5,	parameter	P2	must	be	set	to	2.
•			3,	4,	and	9	of	parameter	P2	are	supported	from	the	firmware
version 2.00 in TS-590S.
•			The	recording	starts	after	the	recording	standby	status	is	set.
•			Voice	message	is	erased	after	the	recording	start	direction	is
set.
•			CW	message	is	erased	after	the	recording	standby	status	is	set.
MC Sets and reads the Memory Channel number. [TS-590S / TS-590SG common]
Parameters:
| 1 2 3  | 4 5 6   | 7 8 9 | 10 P1                                         |
| ------ | ------- | ----- | --------------------------------------------- |
| Set    |         |       |   Sets the 100’s digit for the channel number |
| M C P1 | P2 P2 ; |       |                                               |
  When entering a setting command, enter 0 or a space for a
| 1 2 3 | 4 5 6 | 7 8 9 | 10   channel number less than 100. |
| ----- | ----- | ----- | ---------------------------------- |
Read   For a response command, a space is entered for a channel
| M C ; |       |       |   number less than 100. |
| ----- | ----- | ----- | ----------------------- |
| 1 2 3 | 4 5 6 | 7 8 9 | 10                      |
Answer P2
  00 ~ 99:  Two digit channel number
| M C P1 | P2 P2 ; |     |     |
| ------ | ------- | --- | --- |
  When the channel number is less than 10, both for setting and
  response commands, the first digit is “0”.
•	 Channel	numbers	P00	~	P09	are	represented	by	100	~	109.
•	 TS-590SG	extention	channel	numbers	E00	~	P09	are
represented by 110 ~ 119.
| MD  |     |     | [TS-590S / TS-590SG common]  |
| --- | --- | --- | ---------------------------- |
Sets and reads the operating mode status.
Parameters:
| 1 2 3 | 4 5 6 | 7 8 9 | 10 P1 |
| ----- | ----- | ----- | ----- |
Set
  0:  None (setting failure)
| M D P1 | ;   |     |     |
| ------ | --- | --- | --- |
  1:  LSB
| 1 2 3 | 4 5 6 | 7 8 9 | 10   2:  USB |
| ----- | ----- | ----- | ------------ |
Read   3:  CW
| M D ; |     |     |     |
| ----- | --- | --- | --- |
  4:  FM
  5:  AM
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
Answer   6:  FSK
| M D P1 | ;   |     |     |
| ------ | --- | --- | --- |
  7:  CW-R
  8:  None (setting failure)
  9:  FSK-R
– 16 –

PC Control Command referenCe guide
| MF Sets and reads Menu A or B. |     |     | [TS-590S / TS-590SG common]  |
| ------------------------------ | --- | --- | ---------------------------- |
Parameters:
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
P1
| Set    |     |     |   0:  Menu A |
| ------ | --- | --- | ------------ |
| M F P1 | ;   |     |              |
  1:  Menu B
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
Read
| M F ; |       |       |     |
| ----- | ----- | ----- | --- |
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
Answer
| M F P1 | ;   |     |     |
| ------ | --- | --- | --- |
[TS-590S / TS-590SG common]
MG Sets and reads the microphone gain.
Parameters:
| 1 2 3 | 4 5 6 | 7 8 9 | 10 P1 |
| ----- | ----- | ----- | ----- |
Set
  000 ~ 100 (in steps of 1)
| M G P1 | P1 P1 ; |     |     |
| ------ | ------- | --- | --- |
1 2 3 4 5 6 7 8 9 10 •	 An	entered	value	of	101	or	higher	results	in	100	being
Read
entered.
| M G ; |       |       |     |
| ----- | ----- | ----- | --- |
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
Answer
| M G P1 | P1 P1 ; |     |                              |
| ------ | ------- | --- | ---------------------------- |
| MK     |         |     | [TS-590S / TS-590SG common]  |
Mode key operation.
Parameters:
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
P1
| Set    |     |     |   0:  LSB/USB key |
| ------ | --- | --- | ----------------- |
| M K P1 | ;   |     |                   |
  1:  CW/FSK key
  2:  FM/AM key
  3:  CW/-R key *
  4:  FSK/-R key *
* These keys do not exist on the operation panel of the
transceiver. These keys are virtual keys for the PC command
control.
•	 This	is	the	command	for	the	operation	by	the	transceiver	when
each mode key is pressed.
•	 When	reading	the	current	mode,	MD	command	is	used.
ML Sets and reads the TX Monitor function output level. [TS-590S / TS-590SG common]
Parameters:
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
P1
| Set    |         |     |   000:  TX Monitor is OFF |
| ------ | ------- | --- | ------------------------- |
| M L P1 | P1 P1 ; |     |                           |
  001 ~ 009 (TS-590S)
| 1 2 3 | 4 5 6 | 7 8 9 | 10   001 ~ 020 (TS-590SG) |
| ----- | ----- | ----- | ------------------------- |
Read
| M L ; |     |     |     |
| ----- | --- | --- | --- |
•	 An	entered	maximum	value	or	higher	results	in	maximum	value
| 1 2 3 | 4 5 6 | 7 8 9 | 10 entered. |
| ----- | ----- | ----- | ----------- |
Answer
| M L P1 | P1 P1 ; |     |     |
| ------ | ------- | --- | --- |
– 17 –

PC Control Command referenCe guide
MR Reads the Memory channel data. [TS-590S / TS-590SG common]
Parameters:
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
P1
| Read   |          |     |   0:  Simplex |
| ------ | -------- | --- | ------------- |
| M R P1 | P2 P3 P3 | :   |               |
  1:  Split
| 1 2 | 3 4 5 | 6 7 8 | 9 10 P2, P3 |
| --- | ----- | ----- | ----------- |
  Channel number (refer to the MC command)
| M R P1 | P2 P3 P3 | P4 P4 P4 | P4  |
| ------ | -------- | -------- | --- |
P4
  Frequency (depending on the P1 setting, unused high-end
| 11 12 | 13 14 15 | 16 17 18 | 19 20 |
| ----- | -------- | -------- | ----- |
  digits will become 0)
| P4 P4 P4 | P4 P4 P4 | P4 P5 P6 | P7  |
| -------- | -------- | -------- | --- |
P5
21 22 23 24 25 26 27 28 29 30   Mode (depending on the P1 setting, refer to the MD command)
Answer
| P8 P8 P9 | P9 P10 P10 | P10 P11 P12 | P13 P6 |
| -------- | ---------- | ----------- | ------ |
  Data mode (depending on the P1 setting, refer to the DA
| 31 32       | 33 34 35    | 36 37 38    | 39 40   command) |
| ----------- | ----------- | ----------- | ---------------- |
| P13 P13 P13 | P13 P13 P13 | P13 P13 P14 | P14 P7           |
  0:  TONE/CTCSS OFF
| 41 42       | 43 44 45    | 46 47 48    | 49 50   1:  TONE ON |
| ----------- | ----------- | ----------- | ------------------- |
| P15 P16 P16 | P16 P16 P16 | P16 P16 P16 | ;   2:  CTCSS ON    |
  3:  Cross Tone ON
P8
  Tone frequency (refer to the TN command)
P9
  CTCSS frequency (refer to the CN command)
P10
  000:  Always 000
P11 (Selected status of FILTER A/B (Status of FILTER A/B in the
        mode indicated by P5 and P6 parameters))
  0:  FILTER A
  1:  FILTER B
   *  In firmware version 1.xx of TS-590S, always "0".
P12
  0:  Always 0
P13
  000000000:  Always 000000000
P14
  00:  FM Normal
  01:  FM Narrow
P15
  0:  Channel Lockout OFF
  1:  Channel Lockout ON
P16
  Memory name (up to 8 digits)
•	 When	reading	the	simplex	channel	data	or	the	receive	frequency
of the split channel in receive mode, enter 0 for parameter P1.
When reading the transmit frequency of the split channel in
transmit mode, enter 1.
•	 When	reading	the	start	frequency	of	a	section	defined	channel,
enter 0 for parameter P1.  When reading the end frequency,
enter 1.
•	 If	the	selected	channel	is	empty,	P4	~	P15	will	be	0	and	P16	will
be blank.
– 18 –

PC Control Command referenCe guide
MW Sets the Memory channel data. [TS-590S / TS-590SG common]
Parameters:
1 2 3 4 5 6 7 8 9 10 P1
0: Simplex
M W P1 P2 P3 P3 P4 P4 P4 P4
1: Split
11 12 13 14 15 16 17 18 19 20 P2, P3
P4 P4 P4 P4 P4 P4 P4 P5 P6 P7 Channel number (refer to the MC command)
P4
21 22 23 24 25 26 27 28 29 30
Set Frequency (depending on the P1 setting, unused high-end
P8 P8 P9 P9 P10 P10 P10 P11 P12 P13 digits will become 0)
P5
31 32 33 34 35 36 37 38 39 40
Mode (depending on the P1 setting, refer to the MD command)
P13 P13 P13 P13 P13 P13 P13 P13 P14 P14 P6
41 42 43 44 45 46 47 48 49 50 Data mode (depending on the P1 setting, refer to the DA
command)
P15 P16 P16 P16 P16 P16 P16 P16 P16 ;
P7
0: TONE/CTCSS OFF
1: TONE ON
2: CTCSS ON
3: Cross Tone ON
P8
Tone frequency (refer to the TN command)
P9
CTCSS frequency (refer to the CN command)
P10
000: Always 000
P11 (Selected status of FILTER A/B (Status of FILTER A/B in the
mode indicated by P5 and P6 parameters))
0: FILTER A
1: FILTER B
This is always set to “0" in the firmware version 1.xx of TS-590S.
P12
0: Always 0
P13
000000000: Always 000000000
P14
00: FM Normal
01: FM Narrow
P15
0: Channel Lockout OFF
1: Channel Lockout ON
P16
Memory name (up to 8 digits)
• When registering a simplex channel, set parameter P1 to 0.
After setting P1 to 0, the channel becomes a simplex channel,
even if it was already a split channel.
• When registering a split channel, set parameter P1 to 1 (set the
transmission frequency and mode). The reception frequency
and mode are not updated at this time.
• When registering a section defined channel,set parameter P1
to 0 to enter the Start frequency, then set P1 to 1 to set the End
frequency.
• When you have a blank channel selected, and set parameter
P1 to 1, the channel becomes a split channel. However, the
transmit and receive frequencies are the same, and the transmit
and receive modes are the same.
• When registering a section defined channel and parameter P1 is
set to 1, the Start and End frequencies are the same.
NB Sets and reads the Noise Blanker function status. [TS-590S / TS-590SG common]
Parameters:
1 2 3 4 5 6 7 8 9 10 P1
Set 0: NB OFF
N B P1 ;
1: NB1 ON
1 2 3 4 5 6 7 8 9 10 2: NB2 ON
Read
N B ;
1 2 3 4 5 6 7 8 9 10
Answer
N B P1 ;
– 19 –

PC Control Command referenCe guide
NL Sets and reads the Noise Blanker level. [TS-590S / TS-590SG common]
Parameters:
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
P1
| Set    |         |     |   001 ~ 010 (in steps of 1) |
| ------ | ------- | --- | --------------------------- |
| N L P1 | P1 P1 ; |     |                             |
1 2 3 4 5 6 7 8 9 10 •	 When	NB1	is	ON,	it	sets	and	reads	the	NB1	level.
| Read |     |     | •	 When	NB2	is	ON,	it	sets	and	reads	the	NB2	level. |
| ---- | --- | --- | --------------------------------------------------- |
| N L  | ;   |     |                                                     |
•	 Entering	a	P1	parameter	value	of	000	results	in	001	being
1 2 3 4 5 6 7 8 9 10 entered and entering a P1 parameter value higher than 010
results in 010 being entered.
Answer
| N L P1 | P1 P1 ; |     | •	 When	NB	is	set	to	OFF,	an	error	occurs. |
| ------ | ------- | --- | ------------------------------------------ |
NR Sets and reads the Noise Reduction function status. [TS-590S / TS-590SG common]
Parameters:
| 1 2    | 3 4 5 6 | 7 8 9 | 10 P1        |
| ------ | ------- | ----- | ------------ |
| Set    |         |       |   0:  NR OFF |
| N R P1 | ;       |       |              |
  1:  NR1 ON
| 1 2 | 3 4 5 6 | 7 8 9 | 10   2:  NR2 ON |
| --- | ------- | ----- | --------------- |
Read
| N R | ;       |       |     |
| --- | ------- | ----- | --- |
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
Answer
| N R P1 | ;   |     |                              |
| ------ | --- | --- | ---------------------------- |
| NT     |     |     | [TS-590S / TS-590SG common]  |
Sets and reads the Notch Filter status.
Parameters:
| 1 2 | 3 4 5 6 | 7 8 9 | 10 P1 |
| --- | ------- | ----- | ----- |
Set
  0:  Notch OFF
| N T P1 | P2 ; |     |     |
| ------ | ---- | --- | --- |
  1:  Auto Notch
  2:  Manual Notch
| 1 2  | 3 4 5 6 | 7 8 9 | 10                             |
| ---- | ------- | ----- | ------------------------------ |
| Read |         |       | P2 (bandwidth of Manual Notch) |
| N T  | ;       |       |                                |
  0:  Normal
  1:  Wide
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
Answer
| N T P1 | P2 ; |     |     |
| ------ | ---- | --- | --- |
•	 When	setting	the	command,	parameter	P2	is	ignored	unless
parameter P1 is set to 2.
•	 When	receiving	a	response,	parameter	P2	will	always	be	0
unless parameter P1 is 2.
| PA  |     |     | [TS-590S / TS-590SG common]  |
| --- | --- | --- | ---------------------------- |
Sets and reads the Pre-amplifier function status.
Parameters:
| 1 2 | 3 4 5 6 | 7 8 9 | 10 P1 |
| --- | ------- | ----- | ----- |
Set
| P A P1 | ;   |     |   0:  Pre-amp OFF |
| ------ | --- | --- | ----------------- |
  1:  Pre-amp ON
P2
| 1 2  | 3 4 5 6 | 7 8 9 | 10             |
| ---- | ------- | ----- | -------------- |
| Read |         |       |   0:  Always 0 |
| P A  | ;       |       |                |
| 1 2  | 3 4 5 6 | 7 8 9 | 10             |
Answer
| P A P1 | P2 ; |     |     |
| ------ | ---- | --- | --- |
PB Sets and reads the voice and CW message playback status. [TS-590S / TS-590SG common]
Parameters:
| 1 2    | 3 4 5 6 | 7 8 9 | 10 P1                |
| ------ | ------- | ----- | -------------------- |
| Set    |         |       |   0:  Stops playback |
| P B P1 | ;       |       |                      |
  1:  Playback Channel 1
| 1 2  | 3 4 5 6 | 7 8 9 | 10   2:  Playback Channel 2 |
| ---- | ------- | ----- | --------------------------- |
| Read |         |       |   3:  Playback Channel 3    |
| P B  | ;       |       |                             |
  4:  Playback Channel 4
  5:  Playback constant recorded sound
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
 P2
Answer
| P B P2 | P3 P4 P5 | ;   |   Playback Channel |
| ------ | -------- | --- | ------------------ |
P3 ~ P5 (Playback queueing buffer status)
  0:  None
  1:  Channel 1
  2:  Channel 2
  3:  Channel 3
  4:  Channel 4
  5:  Constant recorded sound
– 20 –

PC Control Command referenCe guide
PC Sets and reads the output power. [TS-590S / TS-590SG common]
Parameters:
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
P1
| Set    |       |     |   005 ~ 100:  SSB/ CW/ FM/ FSK |
| ------ | ----- | --- | ------------------------------ |
| P C P1 | P1 P1 | ;   |                                |
  005 ~ 025:  AM
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
Read •	 When	the	Power	Fine	function	is	On,	the	step	size	is	1	W.
| P C | ;   |     |     |
| --- | --- | --- | --- |
•	 When	the	Power	Fine	function	is	Off,	the	step	size	is	5	W.		In	this
1 2 3 4 5 6 7 8 9 10 case, if an inappropriate value is entered, the value is rounded
Answer down to the nearest 5’s value.  For example, when you enter a
| P C P1 | P1 P1 | ;   | value of 093, it is rounded down to 090. |
| ------ | ----- | --- | ---------------------------------------- |
•	 Entering	a	value	lower	than	the	minimum	value	results	in	the
minimum value being entered and entering a value higher than
maximum value results in the maximum value being entered.
PL Sets and reads the Speech Processor input/output level. [TS-590S / TS-590SG common]
Parameters:
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
P1 (Input level)
| Set    |          |         |   000 (minimum) ~ 100 (maximum) |
| ------ | -------- | ------- | ------------------------------- |
| P L P1 | P1 P1 P2 | P2 P2 ; |                                 |
P2 (Output level)
| 1 2 | 3 4 5 | 6 7 8 9 | 10   000 (minimum) ~ 100 (maximum) |
| --- | ----- | ------- | ---------------------------------- |
Read
| P L | ;   |     |     |
| --- | --- | --- | --- |
•	 Entering	a	value	of	101	or	higher	results	in	100	being	entered.
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
Answer
| P L P1 | P1 P1 P2 | P2 P2 ; |     |
| ------ | -------- | ------- | --- |
[TS-590S / TS-590SG common]
PR Sets and reads the Speech Processor function ON/ OFF.
Parameters:
| 1 2 | 3 4 5 | 6 7 8 9 | 10 P1 |
| --- | ----- | ------- | ----- |
Set
  0:  Speech Processor OFF
| P R P1 | ;   |     |     |
| ------ | --- | --- | --- |
  1:  Speech Processor ON
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
Read
| P R | ;     |         |     |
| --- | ----- | ------- | --- |
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
Answer
| P R P1 | ;   |     |                              |
| ------ | --- | --- | ---------------------------- |
| PS     |     |     | [TS-590S / TS-590SG common]  |
Sets and reads the Power ON/ OFF status.
Parameters:
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
P1
Set
| P S P1 | ;   |     |   0:  Power OFF |
| ------ | --- | --- | --------------- |
  1:  Power ON
| 1 2 | 3 4 5 | 6 7 8 9 | 10   9:  Power OFF (low current mode) |
| --- | ----- | ------- | ------------------------------------- |
Read
| P S | ;   |     |     |
| --- | --- | --- | --- |
•	 When	turning	the	power	Off	by	setting	the	P1	parameter	to	0,
1 2 3 4 5 6 7 8 9 10 more current is consumed than if you turn the power Off by
Answer operating the transceiver panel power switch.  However, you can
P S P1 ; switch the power back On without any special procedures, using
the PS command.
•	 When	turning	the	power	Off	by	setting	the	P1	parameter	to	9,	the
same amount of standby current is consumed as if you turned
the power Off by operating the transceiver panel power switch.
In this case, to turn the power back On using the PS command,
you must perform the following procedure:
  1)  When using hardware flow control, turn the flow control Off.
  2)  Send dummy data (;).
  3)  Wait for more than 200 ms.
  4)  Send “PS1;” within 2 seconds of sending the dummy data.
[TS-590S / TS-590SG common]
QD Deletes	the	Quick	Memory.
Parameters:
1 2 3 4 5 6 7 8 9 10 No parameters are used with this command.
Set
Q D ; •	 You	cannot	perform	this	command	when	Quick	Memory	mode	is
OFF (an error occurs).
QI Stores	the	settings	in	the	Quick	Memory. [TS-590S / TS-590SG common]
Parameters:
1 2 3 4 5 6 7 8 9 10 No parameters are used with this command.
Set
| Q I | ;   |     |     |
| --- | --- | --- | --- |
– 21 –

PC Control Command referenCe guide
QR Sets	and	reads	the	Quick	Memory	channel	data. [TS-590S / TS-590SG common]
Parameters:
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
P1
| Set    |      |     | 	 0:		Quick	Memory	OFF |
| ------ | ---- | --- | ---------------------- |
| Q R P1 | P2 ; |     |                        |
	 1:		Quick	Memory	ON
| 1 2  | 3 4 5 | 6 7 8 9 | 10 P2                                 |
| ---- | ----- | ------- | ------------------------------------- |
| Read |       |         | 	 0	~	9:		Quick	Memory	channel	number |
| Q R  | ;     |         |                                       |
1 2 3 4 5 6 7 8 9 10 •	 If	parameter	P1=0,	set	parameter	P2	to	0.
•	 When	configuring	a	value	above	the	number	of	Quick	Memory
Answer
| Q R P1 | P2 ; |     | channels set by the menu, an error occurs. |
| ------ | ---- | --- | ------------------------------------------ |
•	 When	specifying	a	blank	channel,	an	error	occurs.
| RA  |     |     | [TS-590S / TS-590SG common]  |
| --- | --- | --- | ---------------------------- |
Sets and reads the RF Attenuator status.
Parameters:
| 1 2 | 3 4 5 | 6 7 8 9 | 10 P1 |
| --- | ----- | ------- | ----- |
Set
  00:  ATT OFF
| R A P1 | P1 ; |     |     |
| ------ | ---- | --- | --- |
  01:  ATT ON
| 1 2  | 3 4 5 | 6 7 8 9 | 10 P2            |
| ---- | ----- | ------- | ---------------- |
| Read |       |         |   00:  Always 00 |
| R A  | ;     |         |                  |
| 1 2  | 3 4 5 | 6 7 8 9 | 10               |
Answer
| R A P1 | P1 P2 P2 | ;   |     |
| ------ | -------- | --- | --- |
RC Clears the RIT/XIT frequency. [TS-590S / TS-590SG common]
Parameters:
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
No parameters are used with this command.
Set
| R C | ;   |     |     |
| --- | --- | --- | --- |
•	 When	the	RIT/XIT	function	is	ON,	this	command	will	clear	the
RIT/XIT frequency.
•	 When	the	RIT/XIT	funtion	is	OFF,	an	error	occurs.
Sets and reads the RIT/XIT frequency Up/ Down.  Also sets  [TS-590S / TS-590SG common]
RD / RU
| and reads the scan speed in Scan mode. |          |         | Parameters:                         |
| -------------------------------------- | -------- | ------- | ----------------------------------- |
| 1 2                                    | 3 4 5    | 6 7 8 9 | 10 P1                               |
| Set                                    |          |         |   00000 ~ 99999:  Frequency (in Hz) |
| R D / U P1                             | P1 P1 P1 | P1 ;    | P2                                  |
  1 ~ 9:  Scan speed
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
Read
| R D / U | ;   |     | When Scan is OFF: |
| ------- | --- | --- | ----------------- |
•	 This	command	is	only	used	for	the	RIT/XIT	frequency.
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
Answer •	 The	RU	command	is	used	to	increase	the	frequency	and	the	RD
| R D / U P2 | ;   |     | command is used to decrease the frequency. |
| ---------- | --- | --- | ------------------------------------------ |
•	 When	no	value	for	parameter	P1	is	entered,	the	frequency	is
adjusted by 1 step.
•	 The	RIT/XIT	setting	has	a	frequency	range	of	+9.999	kHz	~
-9.999 kHz
When Scan is ON:
•	 This	command	is	used	to	set	or	read	the	scan	speed.		When	the
scan speed changes, a response is returned.
•	 When	no	value	for	parameter	P1	is	entered,	the	current	scan
speed is retrieved.
•	 Enter	“RDxxxxx;”	to	increase	the	scan	speed	(where	“x”	can	be
any character).
•	 Enter	“RUxxxxx;”	to	increase	the	scan	speed	(where	“x”	can	be
any character).
RG Sets and reads the RF Gain status. [TS-590S / TS-590SG common]
Parameters:
| 1 2    | 3 4 5 | 6 7 8 9 | 10 P1                       |
| ------ | ----- | ------- | --------------------------- |
| Set    |       |         |   000 ~ 255 (in steps of 1) |
| R G P1 | P1 P1 | ;       |                             |
1 2 3 4 5 6 7 8 9 10 •	 Entering	a	value	of	256	or	higher	results	in	255	being	entered.
Read
| R G | ;     |         |     |
| --- | ----- | ------- | --- |
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
Answer
| R G P1 | P1 P1 | ;   |     |
| ------ | ----- | --- | --- |
– 22 –

PC Control Command referenCe guide
RI Reads the RX frequency and Mode [TS-590S / TS-590SG common] (TS-590S supported from the
firmware version 1.08)
| 1 2  | 3 4 5 | 6 7 8 | 9 10 Parameters: |
| ---- | ----- | ----- | ---------------- |
| Read |       |       | P1               |
| R I  | ;     |       |                  |
  RX frequency
| 1 2 | 3 4 5 | 6 7 8 | 9 10 P2 |
| --- | ----- | ----- | ------- |
  RX Mode (refer to the MD command)
| R I P1 | P1 P1 P1 | P1 P1 P1 | P1 P3 |
| ------ | -------- | -------- | ----- |
Answer   ON/OFF status for DATA mode
| 11 12 13 | 14 15 16 | 17 18 19 | 20  |
| -------- | -------- | -------- | --- |
  00:  DATA mode OFF
| P1 P1 P1 | P2 P3 P4 | P4 ; |   01:  DATA mode ON |
| -------- | -------- | ---- | ------------------- |
P4
  Always "00"
•	 The	AI	function	automatically	send	a	response	only	when	the
receiving frequency changes during transmission by the split
memory channel.
| RL  |     |     | [TS-590S / TS-590SG common]  |
| --- | --- | --- | ---------------------------- |
Sets and reads the Noise Reduction Level.
Parameters:
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
P1 (When NR1 is ON: reads the setting of the NR1 effective level)
Set
| R L P1 | P1 ; |     |   01 ~ 10 |
| ------ | ---- | --- | --------- |
1 2 3 4 5 6 7 8 9 10 •	 Entering	a	value	of	00	results	in	01	being	entered.		Entering	a
| Read |     |     | value of 11 or higher results in 10 being entered. |
| ---- | --- | --- | -------------------------------------------------- |
| R L  | ;   |     |                                                    |
1 2 3 4 5 6 7 8 9 10 P1 (When NR2 is ON: reads the setting of the SPAC following
Answer speed)
| R L P1 | P1 ; |     |   00 ~ 09 (2 ms ~ 20 ms, in steps of 2 ms) |
| ------ | ---- | --- | ------------------------------------------ |
•	 When	the	Noise	Reduction	setting	is	OFF,	an	error	occurs.
| RM  |     |     | [TS-590S / TS-590SG common]  |
| --- | --- | --- | ---------------------------- |
Sets and reads the Meter function.
Parameters:
| 1 2 | 3 4 5 | 6 7 8 | 9 10 P1 |
| --- | ----- | ----- | ------- |
Set
| R M P1 | ;   |     |   0:  No selection (selection cannot be made) |
| ------ | --- | --- | --------------------------------------------- |
  1:  SWR
| 1 2  | 3 4 5 | 6 7 8 | 9 10   2:  COMP |
| ---- | ----- | ----- | --------------- |
| Read |       |       |   3:  ALC       |
| R M  | ;     |       |                 |
P2
| 1 2 | 3 4 5 | 6 7 8 | 9 10   0000 ~ 0030:  Meter value in dots |
| --- | ----- | ----- | ---------------------------------------- |
Answer
| R M P1 | P2 P2 P2 | P2 ; |     |
| ------ | -------- | ---- | --- |
•	 There	are	always	three	types	of	responses:	SWR,	COMP,	and
ALC.
•	 The	ALC	meter	value	is	output	during	VGS	recording	and
standby.
| RT  |     |     | [TS-590S / TS-590SG common]  |
| --- | --- | --- | ---------------------------- |
Sets and reads the RIT function status.
Parameters:
| 1 2 | 3 4 5 | 6 7 8 | 9 10 P1 |
| --- | ----- | ----- | ------- |
Set
| R T P1 | ;   |     |   0:  RIT OFF |
| ------ | --- | --- | ------------- |
  1:  RIT ON
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
Read
| R T | ;     |       |      |
| --- | ----- | ----- | ---- |
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
Answer
| R T P1 | ;   |     |     |
| ------ | --- | --- | --- |
RX Sets the receiver function status. [TS-590S / TS-590SG common]
Parameters:
1 2 3 4 5 6 7 8 9 10 No parameters are used with this command.
Set
| R X | ;   |     |     |
| --- | --- | --- | --- |
•	 A	response	is	output	only	when	the	AI	function	is	working.
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
Answer
| R X | ;   |     |     |
| --- | --- | --- | --- |
– 23 –

PC Control Command referenCe guide
SC Sets and reads the Scan function status. [TS-590S / TS-590SG common]
Parameters:
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
P1
| Set    |     |     |   0:  Scan OFF |
| ------ | --- | --- | -------------- |
| S C P1 | ;   |     |                |
	 1:		Scan	ON	(VFO	Scan,	Memory	Scan,	Quick	Memory	Scan)
| 1 2  | 3 4 5 6 | 7 8 9 | 10   4:  Tone Scan ON |
| ---- | ------- | ----- | --------------------- |
| Read |         |       |   5:  CTCSS Scan ON   |
| S C  | ;       |       |                       |
P2
  0:  Scan OFF
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
	 1:		Scan	ON	(VFO	Scan,	Memory	Scan,	Quick	Memory	Scan)
Answer
| S C P2 | P3 ; |     |   4:  Tone Scan ON |
| ------ | ---- | --- | ------------------ |
  5:  CTCSS Scan ON
  7:  Program Scan ON
P3
  0:  Cancel the Slow Scan frequency point and outside the Slow
  Scan frequency range.
  1:  Set the Slow Scan frequency point and inside the Slow Scan
  frequency range.
•	 When	parameter	P1=1	is	sent,	the	transceiver	performs	either
Program Scan or VFO Scan depending on the VFO mode.  In
Quick	Memory	mode,	it	performs	Quick	Memory	scan.
SD Sets and reads the CW break-in time delay. [TS-590S / TS-590SG common]
Parameters:
| 1 2    | 3 4 5 6  | 7 8 9 | 10 P1                       |
| ------ | -------- | ----- | --------------------------- |
| Set    |          |       |   0000 (ms):  Full break-in |
| S D P1 | P1 P1 P1 | ;     |                             |
  0050 ~ 1000 (ms) (in steps of 50)
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
Read •	 An	entered	value	of	1001	or	higher	results	in	1000	being
| S D | ;   |     |     |
| --- | --- | --- | --- |
entered.
1 2 3 4 5 6 7 8 9 10 •	 An	entered	value	that	does	not	match	the	50	ms	step	value	will
Answer be rounded down to the nearest 50 ms step.
| S D P1 | P1 P1 P1 | ;   |     |
| ------ | -------- | --- | --- |
SH / SL [TS-590S / TS-590SG common]
Sets and reads the receive tune bandwidth settings.
Parameters:
| 1 2 | 3 4 5 6 | 7 8 9 | 10 P1 |
| --- | ------- | ----- | ----- |
Set
  00 ~ 99
| S H / L P1 | P1 ; |     |     |
| ---------- | ---- | --- | --- |
1 2 3 4 5 6 7 8 9 10 •	 The	SH	command	is	for	the	high-cut	frequency	and	the	SL
| Read    |     |     | command is for the low-cut frequency. |
| ------- | --- | --- | ------------------------------------- |
| S H / L | ;   |     |                                       |
•	 In	SSB	Data	mode,	the	SH	command	is	used	for	Shift	and	the
SL command is used for Width.
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
Answer •	 An	entered	value	higher	than	the	maximum	value	for	each	entry
| S H / L P1 | P1 ; |     |     |
| ---------- | ---- | --- | --- |
type results in the maximum value being entered.
SSB/SSB-DATA/FM/FM-DATA mode High-cut frequency (Hz)
00: 1000, 01: 1200, 02: 1400, 03: 1600, 04: 1800, 05: 2000,
06: 2200, 07: 2400, 08: 2600, 09: 2800, 10: 3000, 11: 3400,
12: 4000, 13: 5000
SSB/SSB-DATA/FM/FM mode Low-cut frequency (Hz)
00: 0, 01: 50, 02: 100, 03: 200, 04: 300, 05: 400, 06: 500,
07: 600, 08: 700, 09: 800, 10: 900, 11: 1000
AM/AM-DATA mode High-cut frequency (Hz)
00: 2500, 01: 3000, 02: 4000, 03: 5000
AM/AM-DATA mode Low-cut frequency (Hz)
00: 0, 01: 100, 02: 200, 03: 300
SSB/SSB-DATA mode band width (Hz)
00: 50, 01: 80, 02: 100, 03: 150, 04: 200, 05: 250, 06: 300,
07: 400, 08: 500, 09: 600, 10: 1000, 11: 1500, 12: 2000, 13: 2500
TS-590S
SSB/SSB-DATA mode Shift frequency (Hz)
00: 1000, 01: 1100, 02: 1200, 03: 1300, 04: 1400, 05: 1500,
06: 1600, 07: 1700, 08: 1800, 09: 1900, 10: 2000, 11: 2100,
12: 2210
TS-590SG
SSB/SSB-DATA mode Shift frequency (Hz)
00: 1000, 01: 1100, 02: 1200, 03: 1300, 04: 1400, 05: 1500,
06: 1600, 07: 1700, 08: 1750 09: 1800, 10: 1900, 11: 2000,
12: 2100, 13: 2210
– 24 –

PC Control Command referenCe guide
| SM Reads the S-meter value. |     |     | [TS-590S / TS-590SG common]   |
| --------------------------- | --- | --- | ----------------------------- |
Parameters:
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
P1
| Read   |     |     |   0:  Always 0 |
| ------ | --- | --- | -------------- |
| S M P1 | ;   |     |                |
P2
| 1 2 | 3 4 5 | 6 7 8 9 | 10   0000 ~ 0030:  S-meter value |
| --- | ----- | ------- | -------------------------------- |
•	 The	P2	parameter	value	is	the	number	of	dots	displayed	on	the
Answer
| S M P1 | P2 P2 P2 | P2 ; | meter. |
| ------ | -------- | ---- | ------ |
•	 The	SM	command	reads	the	S-meter	during	reception	and	the
RF (power) meter during transmission.
| SP  |     |     | [TS-590S / TS-590SG common] (TS-590S supports from the  |
| --- | --- | --- | ------------------------------------------------------- |
Sets and reads the split operation frequency
firmware version 2.00.)
| 1 2 | 3 4 5 | 6 7 8 9 | 10 Parameters: |
| --- | ----- | ------- | -------------- |
Set 1
P1 (Sets the split operation frequency)
| S P P1 | ;   |     |   0:  No operation?Setting complete |
| ------ | --- | --- | ----------------------------------- |
  1:  During the setting operation?Setting start
| 1 2    | 3 4 5 | 6 7 8 9 | 10                                  |
| ------ | ----- | ------- | ----------------------------------- |
| Set 2  |       |         |   2:  Cancel (Setting command only) |
| S P P1 | P2 P3 | ;       | *  In Set 2, enter “0”.             |
*  SPLIT LED of the transceiver flashes during setting.
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
Read P2 (Shift direction of the split operation frequency (1 digit)
| S P | ;   |     |   0:  Plus direction |
| --- | --- | --- | -------------------- |
  1:  Minus direction
1 2 3 4 5 6 7 8 9 10 P3 (Shift value of split operation frequency)
Answer
  1 ~ 9 (Unit: kHz)
| S P P1 | ;   |     |     |
| ------ | --- | --- | --- |
•	 When	Set	2	is	executed,	split	operation	frequency	setting	is
automatically confirmed.
SQ Sets and reads the squelch value. [TS-590S / TS-590SG common]
Parameters:
| 1 2    | 3 4 5    | 6 7 8 9 | 10 P1          |
| ------ | -------- | ------- | -------------- |
| Set    |          |         |   0:  Always 0 |
| S Q P1 | P2 P2 P2 | ;       |                |
P2
1 2 3 4 5 6 7 8 9 10   000 ~ 255 (in steps of 1):  Squelch level
Read
| S Q P1 | ;   |     |     |
| ------ | --- | --- | --- |
•	 An	entered	value	of	256	or	higher	results	in	255	being
| 1 2 | 3 4 5 | 6 7 8 9 | 10 entered. |
| --- | ----- | ------- | ----------- |
Answer
| S Q P1 | P2 P2 P2 | ;   |                              |
| ------ | -------- | --- | ---------------------------- |
| SR     |          |     | [TS-590S / TS-590SG common]  |
Resets the transceiver.
Parameters:
| 1 2 | 3 4 5 | 6 7 8 9 | 10 P1 |
| --- | ----- | ------- | ----- |
Set
  1:  VFO reset
| S R P1 | ;   |     |     |
| ------ | --- | --- | --- |
  2:  Full reset
•	 An	entered	value	other	than	those	listed	results	in	an	error.
– 25 –

PC Control Command referenCe guide
SS Sets and reads the Program Slow Scan frequency. [TS-590S / TS-590SG common]
Parameters:
1 2 3 4 5 6 7 8 9 10 P1
0 ~ 9: Memory channel number for Program Slow Scan
S S P1 P2 P3 P3 P3 P3 P3 P3
Set P2
11 12 13 14 15 16 17 18 19 20 0 ~ 4: Slow down frequency spot
P3 P3 P3 P3 P3 ; P3
Slow down frequency (11 digits in Hz)
1 2 3 4 5 6 7 8 9 10
Read
S S P1 P2 ; • If no point frequency has been set, parameter P3 is all 0’s.
• If parameter P3 is set to all 0’s, the point frequency set for
1 2 3 4 5 6 7 8 9 10 parameter P2 is deleted.
S S P1 P2 P3 P3 P3 P3 P3 P3 • Other than when deleting parameter P3, you cannot set a
Answer frequency exceeding the section selected channel lower/upper
11 12 13 14 15 16 17 18 19 20 frequency limits.
P3 P3 P3 P3 P3 ; • If a P2 parameter is skipped (not entered sequentially from 0 to
4), the parameter will not be accepted.
• If the specified P1 parameter is an empty Memory channel, the
SS command becomes invalid.
• When the AI function is ON, all slow scan points of the current
Memory channel are output.
• When the AI function is ON and the status of the slow scan
points changes (newly registered or deleted points), all slow
scan points are output.
• In each section selected channel, when multiple slow scan point
frequencies are set up, if you delete a frequency from one of the
slow scan point numbers, the remaining point frequencies are
renumbered with slow scan point numbers, starting from 0.
Example:
The following table lists point numbers and their respective
frequency settings, before deleting any frequencies.
Slow Scan Point Number Slow Scan Point Frequency
(P2) (before deletion)
0 14.0 (MHz)
1 14.1 (MHz)
2 14.2 (MHz)
3 14.3 (MHz)
4 14.35 (MHz)
If Slow Scan Point number 1 is deleted, numbers 2 ~ 4 step up
one spot to fill in spots 1 ~ 3, leaving spot 4 empty.
Slow Scan Point Number Slow Scan Point Frequency
(P2) (after deletion)
0 14.0 (MHz)
1 14.2 (MHz)
2 14.3 (MHz)
3 14.35 (MHz)
4 Empty
The Slow Scan Point frequencies following the deleted point are
read, and the empty point is written as a space (the frequency is
not set).
– 26 –

PC Control Command referenCe guide
SU Sets and reads the Scan group. [TS-590S / TS-590SG common]
Parameters:
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |     |     |
| --- | --- | ----- | ----- | ---- | --- | --- | --- | --- | --- |
P1
  0:  Program Scan section defined memory setting
|     | S U P1     | P2 P3    | P4 P5 P6 P7 | P8                              |     |     |     |     |     |
| --- | ---------- | -------- | ----------- | ------------------------------- | --- | --- | --- | --- | --- |
| Set |            |          |             |   1:  Memory Scan group setting |     |     |     |     |     |
|     | 11 12      | 13 14 15 | 16 17 18 19 | 20                              |     |     |     |     |     |
|     | P9 P10 P11 | P12 P13  | ;           | P2 ~ P13 (P13: TS-590SG only)   |     |     |     |     |     |
When Setting
|        | 1 2    | 3 4 5 | 6 7 8       | 9 10 |           | When Selecting the Program    |              |     |             |
| ------ | ------ | ----- | ----------- | ---- | --------- | ----------------------------- | ------------ | --- | ----------- |
|        |        |       |             |      | Parameter |                               |              |     | the Memory  |
| Read   |        |       |             |      |           |                               | Scan Section |     |             |
|        | S U P1 | ;     |             |      |           |                               |              |     | Scan Group  |
|        |        |       |             |      | P2        | The section set in Channel P0 |              |     | Group 0     |
|        | 1 2    | 3 4 5 | 6 7 8       | 9 10 |           |                               |              |     |             |
|        |        |       |             |      | P3        | The section set in Channel P1 |              |     | Group 1     |
|        | S U P1 | P2 P3 | P4 P5 P6 P7 | P8   |           |                               |              |     |             |
| Answer |        |       |             |      | P4        | The section set in Channel P2 |              |     | Group 2     |
11 12 13 14 15 16 17 18 19 20 P5 The section set in Channel P3 Group 3
|     | P9 P10 P11 | P12 P13 | ;   |     |     |                               |     |     |         |
| --- | ---------- | ------- | --- | --- | --- | ----------------------------- | --- | --- | ------- |
|     |            |         |     |     | P6  | The section set in Channel P4 |     |     | Group 4 |
|     |            |         |     |     | P7  | The section set in Channel P5 |     |     | Group 5 |
|     |            |         |     |     | P8  | The section set in Channel P6 |     |     | Group 6 |
|     |            |         |     |     | P9  | The section set in Channel P7 |     |     | Group 7 |
|     |            |         |     |     | P10 | The section set in Channel P8 |     |     | Group 8 |
|     |            |         |     |     | P11 | The section set in Channel P9 |     |     | Group 9 |
|     |            |         |     |     | P12 | Always 0                      |     |     | Group P |
|     |            |         |     |     | P13 | Always 0                      |     |     | Group E |

   0:  Unselected
  1:  Selected
•	 P13	is	only	required	for	TS-590SG.	P13	does	not	exist	in	TS-
590S, and the next parameter of P12 is the terminator.
•	 When	parameters	P2	~	P12	are	selected	in	the	Memory	Scan
group, unselecting them will configure All Channel Scan.
SV Performs the Memory Transfer function. [TS-590S / TS-590SG common]
Parameters:
1 2 3 4 5 6 7 8 9 10 No parameters are used with this command.
Set
|     | S V | ;   |     |     |     |     |     |     |     |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
[TS-590S / TS-590SG common]
TN Sets and reads the Tone frequency.
Parameters:
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 P1 |     |     |     |     |     |
| --- | --- | ----- | ----- | ------- | --- | --- | --- | --- | --- |
Set
  00 ~ 42 (refer to the table below)
|     | T N P1 | P1 ; |     |     |     |     |     |     |     |
| --- | ------ | ---- | --- | --- | --- | --- | --- | --- | --- |
1 2 3 4 5 6 7 8 9 10 No. Freq.  No. Freq.  No. Freq.  No. Freq.
| Read   |        |       |       |      | (Hz)    |     | (Hz)  | (Hz)     | (Hz)     |
| ------ | ------ | ----- | ----- | ---- | ------- | --- | ----- | -------- | -------- |
|        | T N    | ;     |       | 00   | 67.0    | 11  | 97.4  | 22 141.3 | 33 206.5 |
|        |        |       |       | 01   | 69.3    | 12  | 100.0 | 23 146.2 | 34 210.7 |
|        | 1 2    | 3 4 5 | 6 7 8 | 9 10 |         |     |       |          |          |
| Answer |        |       |       | 02   | 71.9    | 13  | 103.5 | 24 151.4 | 35 218.1 |
|        | T N P1 | P1 ;  |       |      |         |     |       |          |          |
|        |        |       |       | 03   | 74.4    | 14  | 107.2 | 25 156.7 | 36 225.7 |
|        |        |       |       |      | 04 77.0 | 15  | 110.9 | 26 162.2 | 37 229.1 |
|        |        |       |       |      | 05 79.7 | 16  | 114.8 | 27 167.9 | 38 233.6 |
|        |        |       |       |      | 06 82.5 | 17  | 118.8 | 28 173.8 | 39 241.8 |
|        |        |       |       |      | 07 85.4 | 18  | 123.0 | 29 179.9 | 40 250.3 |
|        |        |       |       |      | 08 88.5 | 19  | 127.3 | 30 186.2 | 41 254.1 |
|        |        |       |       |      | 09 91.5 | 20  | 131.8 | 31 192.8 | 42 1750  |
|        |        |       |       |      | 10 94.8 | 21  | 136.5 | 32 203.5 | — —      |
•	 An	entered	value	of	43	or	higher	results	in	an	error.
TO Sets and reads the Tone status. [TS-590S / TS-590SG common]
Parameters:
|     | 1 2    | 3 4 5 | 6 7 8 | 9 10 P1        |     |     |     |     |     |
| --- | ------ | ----- | ----- | -------------- | --- | --- | --- | --- | --- |
| Set |        |       |       |   0:  Tone OFF |     |     |     |     |     |
|     | T O P1 | ;     |       |                |     |     |     |     |     |
  1:  Tone ON
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |     |     |
| --- | --- | ----- | ----- | ---- | --- | --- | --- | --- | --- |
Read
|     | T O | ;     |       |      |     |     |     |     |     |
| --- | --- | ----- | ----- | ---- | --- | --- | --- | --- | --- |
|     | 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |     |     |     |
Answer
|     | T O P1 | ;   |     |     |     |     |     |     |     |
| --- | ------ | --- | --- | --- | --- | --- | --- | --- | --- |
– 27 –

PC Control Command referenCe guide
| TP Sets and reads the output power for TX Tune. |     |     | [TS-590SG only]  |
| ----------------------------------------------- | --- | --- | ---------------- |
Parameters:
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
P1
| Set    |       |     |   005 ~ 100 |
| ------ | ----- | --- | ----------- |
| T P P1 | P1 P1 | ;   |             |
1 2 3 4 5 6 7 8 9 10 •	 When	the	Power	Fine	function	is	On,	the	step	size	is	1	W.
Read •	 When	the	Power	Fine	function	is	Off,	the	step	size	is	5	W.		In	this
| T P | ;   |     |     |
| --- | --- | --- | --- |
case, if an inappropriate value is entered, the value is rounded
1 2 3 4 5 6 7 8 9 10 down to the nearest 5’s value.  For example, when you enter a
Answer value of 093, it is rounded down to 090.
| T P P1 | P1 P1 | ;   |     |
| ------ | ----- | --- | --- |
•	 Entering	a	value	lower	than	the	minimum	value	results	in	the
minimum value being entered and entering a value higher than
maximum value results in the maximum value being entered.
| TS  |     |     | [TS-590S / TS-590SG common]  |
| --- | --- | --- | ---------------------------- |
Sets and reads the TF-Set status.
Parameters:
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
P1
Set
| T S P1 | ;   |     |   0:  TF-Set OFF |
| ------ | --- | --- | ---------------- |
  1:  TF-Set ON
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
Read
| T S | ;     |       |      |
| --- | ----- | ----- | ---- |
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
Answer
| T S P1                         | ;   |     |                              |
| ------------------------------ | --- | --- | ---------------------------- |
| TX Sets the transmission mode. |     |     | [TS-590S / TS-590SG common]  |
Parameters:
| 1 2    | 3 4 5 | 6 7 8 | 9 10 P1                                              |
| ------ | ----- | ----- | ---------------------------------------------------- |
| Set    |       |       |   0:  SEND (normal transmission using the MIC input) |
| T X P1 | ;     |       |                                                      |
  1:  DATA SEND (ACC2/ USB input)
| 1 2 | 3 4 5 | 6 7 8 | 9 10   2:  TX Tune |
| --- | ----- | ----- | ------------------ |
Answer
| T X P1 | ;   |     |     |
| ------ | --- | --- | --- |
•	 If	no	P1	parameter	is	specified,	it	is	set	to	0	(SEND).
•	 A	response	is	output	only	when	using	the	AI	function.
UR / UT Sets and reads the RX / TX equalizer. [TS-590S / TS-590SG common]
Parameters:
| 1 2 | 3 4 5 | 6 7 8 | 9 10 P1:  0 Hz level |
| --- | ----- | ----- | -------------------- |
P2:  300 Hz level
| U R / T P1 | P1 P2 P2 | P3 P3 | P4 P4 |
| ---------- | -------- | ----- | ----- |
P3:  600 Hz level
| 11 12 | 13 14 15 | 16 17 18 | 19 20 P4:  900 Hz level |
| ----- | -------- | -------- | ----------------------- |
P5:  1200 Hz level
| P5 P5 P6 | P6 P7 P7 | P8 P8 | P9 P9 |
| -------- | -------- | ----- | ----- |
P6:  1500 Hz level
| Set   |          |          | P7:  1800 Hz level |
| ----- | -------- | -------- | ------------------ |
| 21 22 | 23 24 25 | 26 27 28 | 29 30              |
P8:  2100 Hz level
| P10 P10 P11 | P11 P12 P12 | P13 P13 | P14 P14 P9:  2400 Hz level |
| ----------- | ----------- | ------- | -------------------------- |
P10:  2700 Hz level
| 31 32 | 33 34 35 | 36 37 38 | 39 40 |
| ----- | -------- | -------- | ----- |
P11:  3000 Hz level
P12:  3300 Hz level
| P15 P15 P16 | P16 P17 P17 | P18 P18 | ;   |
| ----------- | ----------- | ------- | --- |
P13:  3600 Hz level
P14:  3900 Hz level
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
P15:  4200 Hz level
Read
| U R / T | ;   |     | P16:  4500 Hz level |
| ------- | --- | --- | ------------------- |
P17:  4800 Hz level
P18:  5100 Hz level
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
U R / T P1 P1 P2 P2 P3 P3 P4 P4 •	 Each	parameter	has	a	range	from	00	~	30	(where	00	is	-24	dB,
06 is 0 dB, and 30 is +6 dB; each value decreases the step by 1
| 11 12 | 13 14 15 | 16 17 18 | 19 20 |
| ----- | -------- | -------- | ----- |
dB).  An entered value of 31 or higher results in an error.
P5 P5 P6 P6 P7 P7 P8 P8 P9 P9 •	 When	the	equalizer	is	set	to	OFF	through	the	Menu,	you	cannot
Answer adjust the level using this command (an error occurs).
| 21 22 | 23 24 25 | 26 27 28 | 29 30 |
| ----- | -------- | -------- | ----- |
•	 When	the	equalizer	is	set	to	anything	other	than	OFF,	through
P10 P10 P11 P11 P12 P12 P13 P13 P14 P14 the Menu, you can use this command to adjust the level.
•	 When	the	equalizer	is	set	to	“USER”	through	the	Menu,	the	level
31 32 33 34 35 36 37 38 39 40 you select will be stored in the transceiver memory.
•	 When	the	AI	function	is	ON,	if	any	changes	are	made	to	the
| P15 P15 P16 | P16 P17 P17 | P18 P18 | ;   |
| ----------- | ----------- | ------- | --- |
equalizer settings, a response command is output.
– 28 –

PC Control Command referenCe guide
VD Sets and reads the VOX Delay time. [TS-590S / TS-590SG common]
Parameters:
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
P1
| Set    |          |     |   0000 ~ 3000 ms (in steps of 150) |
| ------ | -------- | --- | ---------------------------------- |
| V D P1 | P1 P1 P1 | ;   |                                    |
1 2 3 4 5 6 7 8 9 10 •	 An	entered	value	of	3001	or	higher	results	in	3000	being
| Read |     |     | entered. |
| ---- | --- | --- | -------- |
| V D  | ;   |     |          |
•	 An	entered	value	that	does	not	match	the	150	ms	step	value	will
1 2 3 4 5 6 7 8 9 10 be rounded down to the nearest 150 ms step.
Answer
| V D P1 | P1 P1 P1 | ;   |     |
| ------ | -------- | --- | --- |
[TS-590S / TS-590SG common]
VG Sets and reads the VOX Gain.
Parameters:
| 1 2 | 3 4 5 6 | 7 8 9 | 10 P1 |
| --- | ------- | ----- | ----- |
Set
  000 ~ 009 (in steps of 1)
| V G P1 | P1 P1 ; |     |     |
| ------ | ------- | --- | --- |
1 2 3 4 5 6 7 8 9 10 •	 An	entered	value	of	010	or	higher	results	in	09	being
Read
entered.
| V G | ;       |       |     |
| --- | ------- | ----- | --- |
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
Answer
| V G P1 | P1 P1 ; |     |                              |
| ------ | ------- | --- | ---------------------------- |
| VR     |         |     | [TS-590S / TS-590SG common]  |
Sets and reads the VOX Gain.
Parameters:
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
P1
| Set    |     |     |   0:  Auto (set P1 to 4 to cancel) |
| ------ | --- | --- | ---------------------------------- |
| V R P1 | ;   |     |                                    |
  1:  VOICE 1
| 1 2  | 3 4 5 6 | 7 8 9 | 10   2:  VOICE 2 |
| ---- | ------- | ----- | ---------------- |
| Read |         |       |   3:  VOICE 3    |
| V R  | ;       |       |                  |
  4:  Cancel
| 1 2 | 3 4 5 6 | 7 8 9 | 10 P2 |
| --- | ------- | ----- | ----- |
  0:  VGS-1 is not installed
Answer
| V R P2 | ;   |     |   1:  VGS-1 is installed |
| ------ | --- | --- | ------------------------ |
•	 The	cancel	status	is	not	retained	when	the	transceiver	power	is
turned OFF.
•	 In	TS-590S,	Read	and	Answer	are	supported	from	the	firmware
version 2.00.
VS0 Sets and reads the Visual Scan start/ stop/ pause status. [TS-590S / TS-590SG common]
Parameters:
| 1 2   | 3 4 5 6 | 7 8 9 | 10 P1                 |
| ----- | ------- | ----- | --------------------- |
| Set   |         |       |   0:  Visual Scan OFF |
| V S 0 | P1 ;    |       |                       |
  1:  Visual Scan ON (while scanning)
| 1 2 | 3 4 5 6 | 7 8 9 | 10   2:  Visual Scan pause |
| --- | ------- | ----- | -------------------------- |
Read
  3:  Visual Scan restart (when paused) (set command only)
| V S 0 | ;   |     |     |
| ----- | --- | --- | --- |
•	 Visual	Scan	will	not	start	when	the	AI	function	is	OFF.
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
Answer •	 Visual	Scan	can	only	be	used	in	VFO	mode.
V S 0 P1 ; •	 You	cannot	start	Visual	Scan	while	transmitting.
•	 During	Visual	Scan,	reception	is	muted	and	the	S	meter	will	not
display signal strength.  (While paused, reception and the S
meter function normally.)
•	 During	Visual	Scan,	you	cannot	change	the	band,	the	VFO	A/B,
the	Memory	Channel	mode,	or	the	Quick	Memory	Channel
mode.  Additionally, you cannot transmit.
•	 When	the	transceiver	power	is	turned	OFF,	Visual	Scan	will	also
turn OFF.
– 29 –

PC Control Command referenCe guide
VS1 Sets the Visual Scan center frequency. [TS-590S / TS-590SG common]
Parameters:
1 2 3 4 5 6 7 8 9 10 P1
Center frequency (11 digits in Hz, unused high level digits are
V S 1 P1 P1 P1 P1 P1 P1 P1
Set set to 0)
11 12 13 14 15 16 17 18 19 20
P1 P1 P1 P1 ; • To read the center frequency, use the “VS3;” command.
• The center frequency is stored in each band, and can be
changed using the Band Direct key.
Band Direct Key Default Value
[1.8] 1.85 MHz
[3.5] 3.55 MHz
[7] 7.05 MHz
[10] 10.15 MHz
[14] 14.05 MHz
[18] 18.118 MHz
[21] 21.05 MHz
[24] 24.94 MHz
[28] 28.05 MHz
[50] 50.05 MHz
[GENE] 5.05 MHz
• Do not enter a frequency outside the reception frequency range.
An error will occur.
VS2 Sets the Visual Scan span. [TS-590S / TS-590SG common]
Parameters:
1 2 3 4 5 6 7 8 9 10 P1
Set 0: 20 kHz (in steps of 100 Hz)
V S 2 P1 ;
1: 50 kHz (in steps of 250 Hz)
2: 100 kHz (in steps of 500 Hz)
3: 200 kHz (in steps of 1 kHz)
4: 500 kHz (in steps of 2.5 kHz)
5: 1 MHz (in steps of 5 kHz)
6: 2 MHz (in steps of 10 kHz)
• To read the span, use the “VS3;” command.
• The span is stored in each band, and can be changed using the
Band Direct key.
Band Direct Key Default Value
[1.8] 100 Hz
[3.5] 100 Hz
[7] 100 Hz
[10] 100 Hz
[14] 100 Hz
[18] 100 Hz
[21] 100 Hz
[24] 100 Hz
[28] 100 Hz
[50] 5100 Hz
[GENE] 100 Hz
VS3 Reads the Visual Scan upper/ lower/ center frequency, and [TS-590S / TS-590SG common]
span. Parameters:
1 2 3 4 5 6 7 8 9 10 P1
Read Lower frequency (11 digits in Hz)
V S 3 ; P2
Center frequency (11 digits in Hz)
1 2 3 4 5 6 7 8 9 10
P3
V S 3 P1 P1 P1 P1 P1 P1 P1 Upper frequency (11 digits in Hz)
P4 (span)
11 12 13 14 15 16 17 18 19 20
0: 20 kHz ±10 kHz (in steps of 100 Hz)
P1 P1 P1 P1 P2 P2 P2 P2 P2 P2 1: 50 kHz ±25 kHz (in steps of 250 Hz)
Answer
21 22 23 24 25 26 27 28 29 30 2: 100 kHz ±50 kHz (in steps of 500 Hz)
3: 200 kHz ±100 kHz (in steps of 1 kHz)
P2 P2 P2 P2 P2 P3 P3 P3 P3 P3
4: 500 kHz ±250 kHz (in steps of 2.5 kHz)
31 32 33 34 35 36 37 38 39 40 5: 1 MHz ±500 kHz (in steps of 5 kHz)
P3 P3 P3 P3 P3 P3 P4 ; 6: 2 MHz ±1 MHz (in steps of 10 kHz)
– 30 –

PC Control Command referenCe guide
VS4 Reads the Visual Scan sweep frequency and signal level. [TS-590S / TS-590SG common]
Parameters:
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
P1
| Read  |     |     |   Sweep frequency (11 digits in Hz) |
| ----- | --- | --- | ----------------------------------- |
| V S 4 | ;   |     |                                     |
P2 (signal level)
| 1 2   | 3 4 5    | 6 7 8    | 9 10   0000 ~ 0060 |
| ----- | -------- | -------- | ------------------ |
| V S 4 | P1 P1 P1 | P1 P1 P1 | P1                 |
Answer
| 11 12 13 | 14 15 16 | 17 18 19 | 20  |
| -------- | -------- | -------- | --- |
| P1 P1 P1 | P1 P2 P2 | P2 P2    | ;   |
VV Performs the VFO copy (A=B) function. [TS-590S / TS-590SG common]
Parameters:
1 2 3 4 5 6 7 8 9 10 No parameters are used with this command.
Set
| V V | ;   |     |                              |
| --- | --- | --- | ---------------------------- |
| VX  |     |     | [TS-590S / TS-590SG common]  |
Sets and reads the VOX and Break-in function status.
Parameters:
| 1 2 | 3 4 5 | 6 7 8 | 9 10 P1 |
| --- | ----- | ----- | ------- |
Set
  0:  VOX OFF
| V X P1 | ;   |     |     |
| ------ | --- | --- | --- |
  1:  VOX ON
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
Read •	 When	transmitting	the	VX	command	in	CW	mode,	the	Break-in
| V X | ;   |     |     |
| --- | --- | --- | --- |
function is set and read, rather than the VOX function.
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
Answer
| V X P1 | ;   |     |     |
| ------ | --- | --- | --- |
XI Reads the transmit frequency and mode. [TS-590S / TS-590SG common]
Parameters:
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
P1
| Read |     |     |   Frequency (11 digits in Hz) |
| ---- | --- | --- | ----------------------------- |
| X I  | ;   |     |                               |
P2
1 2 3 4 5 6 7 8 9 10   Transmission mode (refer to the MD command)
P3
| X I P1 | P1 P1 P1 | P1 P1 P1 | P1  |
| ------ | -------- | -------- | --- |
Answer   0:  Data mode OFF
| 1 2 | 3 4 5 | 6 7 8 | 9 10   1:  Data mode ON |
| --- | ----- | ----- | ----------------------- |
P4
| P1 P1 P1 | P2 P3 P4 | P4 ; |     |
| -------- | -------- | ---- | --- |
  00:  Always 00
•	 When	the	transmit	frequency	changes	across	the	HF	band
and the 50 MHz range, the AI function automatically sends a
response when the transmission mode changes.
Sets and reads the offset direction and frequency for the  [TS-590S / TS-590SG common]
XO
| transverter mode. |     |     | Parameters: |
| ----------------- | --- | --- | ----------- |
1 2 3 4 5 6 7 8 9 10 P1 (For the transceiver frequency, the transverter frequency can be
set in either direction)
| X O P1 | P2 P2 P2 | P2 P2 P2 | P2                   |
| ------ | -------- | -------- | -------------------- |
| Set    |          |          |   0:  Plus direction |
  1:  Minus direction
| 11 12 13 | 14 15 16 | 17 18 19 | 20  |
| -------- | -------- | -------- | --- |
P2
| P2 P2 P2 | P2 ; |     |     |
| -------- | ---- | --- | --- |
  Offset frequency in Hz (11 digits in Hz)
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
Read •	 When	setting	the	offset	frequency,	the	1	Hz	digit	is	set	to	0.
| X O    | ;        |          |      |
| ------ | -------- | -------- | ---- |
| 1 2    | 3 4 5    | 6 7 8    | 9 10 |
| X O P1 | P2 P2 P2 | P2 P2 P2 | P2   |
Answer
| 11 12 13 | 14 15 16 | 17 18 19 | 20  |
| -------- | -------- | -------- | --- |
| P2 P2 P2 | P2 ;     |          |     |
XT Sets and reads the XIT function status. [TS-590S / TS-590SG common]
Parameters:
| 1 2    | 3 4 5 | 6 7 8 | 9 10 P1       |
| ------ | ----- | ----- | ------------- |
| Set    |       |       |   0:  XIT OFF |
| X T P1 | ;     |       |               |
  1:  XIT ON
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
Read
| X T | ;     |       |      |
| --- | ----- | ----- | ---- |
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
Answer
| X T P1 | ;   |     |     |
| ------ | --- | --- | --- |
– 31 –
