TS-890S
PC CONTROL COMMAND
Reference Guide
August/30/2018

PC CONTROL COMMAND REFERENCE GUIDE
ABOUT THIS REFERENCE GUIDE COM/ USB-B (VIRTUAL COM) CONNECTOR
All descriptions in this reference guide are for the Entry Specifications
user’s convenience. JVC KENWOOD Corporation Protocol UART (RS-232C)
does not support nor warrant the applicability of this Selectable from 4800*/ 9600/ 19200/ 38400/
Baud Rate
documentation in any way. 57600/ 115200 bps
Start Bit 1
CONNECTING TO A PC
Data Bit 8
You can connect the TS-890S transceiver to a PC Stop Bit 1 (2 is available only when using 4800 bps)
COM port using a RS-232C connector, to a USB port Parity Bit None
using a USB 2.0 (AB type) cable, or to a LAN port Flow Control Hardware flow control is possible
If using the COM port or USB, through the transceiver
*: 4800 bps cannot be used with the USB-B connector.
menu, select a baud rate for communications between
the PC and the transceiver.
LAN CONNECTOR
? Using a RS-232C Straight Cable
Entry Specifications
Directly connect the RS-232C straight cable
Protocol TCP/IP
between the COM port of the PC and the COM
terminal of the transceiver. Character Encoding Mode UTF-8
? Using a USB Cable CHARACTER CODING
When using a USB cable, you must first pre-install
Character coding is based on the ASCII code.
a virtual COM port driver on the PC. Then, connect
However, the letters assigned to 80h ~ FFh are
the USB cable A connector to the USB port of the
replaced as follows by Menu 9-01 (Keyboard
PC and the B connector the USB terminal of the
Language):
transceiver.
Download the driver from the following URL. Menu 9-01 Setting Character Coding
http://www.kenwood.com/i/products/info/amateur/software_download.html Japanese ISO-2022-JP
Other than Japanese ISO-8859-1
Note: No warranty for the operation is granted when
connecting through a USB hub.
AI (AUTO INFORMATION) FUNCTION
? Using a LAN Cable
When connecting the TS-890S and a PC using The AI (Auto Information) function automatically outputs
a hub, connect them with a straight cable. When contents of commands whenever various states of the
connecting the TS-890S directly to a PC, connect transceiver changes.
them with a cross cable. For example, the frequency information of the VFO A
is automatically output to the PC with the FA command
LAN COMMUNICATION PROCEDURES
when you change the operating frequency of the VFO
1 Through the LAN menu of the transceiver, set A. It is not necessary to first send a read command from
the IP addresses and your administrator ID and the PC. Besides the frequency of the VFO A, almost all
password. changes of state of the transceiver are automatically
2 Set the TCP/IP using the PC. output with each command.
3 Send the ##CN command from the PC to connect Using this function, you can see the state of the
with the transceiver. transceiver on a PC in real time. This is useful when
4 When a connection response comes from the making an application using log management software.
transceiver, send the ##ID command to transmit
Turn this function on using the AI command (the initial
your administrator ID and password.
state is OFF).
5 If the transmitted ID and password are
authenticated with those set up in the transceiver,
the connection is completed.
Note: If there are no communications for 10 seconds, the TCP/IP
connection with the transceiver is terminated.
– 1 –

PC Control Command referenCe guide
PC CONTROL COMMANDS ? Command
Note: PC control commands will not be available when “PSQ/ A command consists of 2 to 4 alphanumeric
PKS Pin Assignment (COM Connector)” from the Advanced Menu characters. You may use either lower or upper
is set to “On”. case characters. The commands available for this
A PC control command is composed of a 2 to 4-letter transceiver are listed in the PC Control Command
alphanumerical command-name, a set of parameters, Tables, beginning on page 3.
and the terminator that signals the end of the
? Parameters
command.
Parameters are used to specify information
Example: Command to set the VFO A to 7 MHz
necessary to implement the desired command.
The parameters to be used for each command are
predetermined. The number of digits assigned
FA 00007000000 ;
to each parameter is also predetermined. Refer
to the PC Control Command Tables {page 3} to
Terminator
configure the appropriate parameters.
Parameters
? Terminator
Alphanumerical command
To signal the end of a command, it is necessary to
use a semicolon (;). The digit where this special
Commands can be classified as shown below: character must appear differs depending on the
command used.
Set command
(sets a particular ? Error Messages
Input command condition)
In addition to the Answer command, the transceiver
(input to the
will send the error messages listed below.
transceiver)
Read command
Error
PC control (reads an answer) Reason for Error
Message
commands
• Command syntax was incorrect.
Output command Answer command
• Command was not executed due to
(from the (transmits a
the current status of the transceiver
transceiver) condition)
(even though the command syntax
?;
was correct).
For example, note the following in the case of the above
FA command (Frequency of the VFO A): Note: Occasionally, this message may not
appear due to microprocessor transients in the
• To set the frequency to 7 MHz, the following
transceiver.
command is sent from the PC to the transceiver:
“FA00007000000;” (Set command)
A communication error occurred, such
• To read the frequency of VFO A, the following E; as an overrun or framing error during
command is sent from the PC to the transceiver: a serial data transmission.
“FA;” (Read command)
A receive buffer overrun error
O;
• When the Read command above has been sent, occurred.?
the following command is returned to the PC:
“FA00007000000;” (Answer command)
– 2 –

PC Control Command referenCe guide
PC CONTROL COMMAND TABLES
| AC  |     |     | Parameters: |
| --- | --- | --- | ----------- |
Antenna Tuner
P1 (RX AT circuit)
| 1 2 | 3 4 5 6 | 7 8 9 | 10   0:  OFF |
| --- | ------- | ----- | ------------ |
Set
| A C P1 | P2 P3 ; |     |   1:  ON |
| ------ | ------- | --- | -------- |
?	This parameter is invalid during the Setting command. Always
| 1 2 | 3 4 5 6 | 7 8 9 | 10 enter 1. |
| --- | ------- | ----- | ----------- |
Read
| A C | ;   |     |     |
| --- | --- | --- | --- |
P2 (TX AT circuit)
  0:  OFF
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
Answer   1:  ON
| A C P1 | P2 P3 ; |     |     |
| ------ | ------- | --- | --- |
P3
  0:  Stop Tuning/ Tuning is inactive
  1:  Start Tuning/ Tuning is active
•	 The	RX	AT	circuit	sets,	use	the	EX	command.
•	 To	start tuning, use command “AC111;”.
| AG AF Level |     |     | Parameters: |
| ----------- | --- | --- | ----------- |
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
  000 ~ 255
Set
| A G P1 | P1 P1 ; |       |     |
| ------ | ------- | ----- | --- |
| 1 2    | 3 4 5 6 | 7 8 9 | 10  |
Read
| A G | ;       |       |     |
| --- | ------- | ----- | --- |
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
Answer
| A G P1              | P1 P1 ; |     |             |
| ------------------- | ------- | --- | ----------- |
| AI Auto Information |         |     | Parameters: |
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10   0:  AI OFF |
| --- | ------- | ----- | --------------- |
Set
| A I P1 | ;       |       |   1:  Not used                            |
| ------ | ------- | ----- | ----------------------------------------- |
| 1 2    | 3 4 5 6 | 7 8 9 | 10   2:  AI ON (Not back up the ON state) |
| Read   |         |       |   3:  Not used                            |
| A I    | ;       |       |                                           |
  4:  AI ON (Back up the ON state)
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
Answer •	 When	AI	is	ON,	the	respective	response	command	is	sent	when
| A I P1 | ;   |     |     |
| ------ | --- | --- | --- |
the parameter is changed by the command with the response
command.
•	 When	AI	is	ON	by	setting	P1	parameter	to	2	and	the	transceiver
is turned to OFF, AI is also turned to OFF.
•	 The	backup	state	is	initialized	(AI	OFF)	by	full	reset,	standard
reset, or VFO reset.
•	 The	AI	function	can	be	set	separately	for	USB	connector,	COM
connector, or LAN connector.

| AM Auto Mode |     |     | Parameters: |
| ------------ | --- | --- | ----------- |
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
  0:  Auto Mode OFF
Set
| A M P1 | ;       |       |   1:  Auto Mode ON |
| ------ | ------- | ----- | ------------------ |
| 1 2    | 3 4 5 6 | 7 8 9 | 10                 |
Read
| A M | ;       |       |     |
| --- | ------- | ----- | --- |
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
Answer
| A M P1 | ;   |     |     |
| ------ | --- | --- | --- |
– 3 –

PC Control Command referenCe guide
| AN  |     |     | Parameters: |
| --- | --- | --- | ----------- |
Antenna Selection
P1 (Antenna selection)
| 1 2 | 3 4 5 6 | 7 8 9 | 10   1:  ANT1 |
| --- | ------- | ----- | ------------- |
Set
| A N P1 | P2 P3 P4 | ;   |   2:  ANT2 |
| ------ | -------- | --- | ---------- |
  9:  No change (setting command only)
| 1 2  | 3 4 5 6 | 7 8 9 | 10                                 |
| ---- | ------- | ----- | ---------------------------------- |
| Read |         |       | P2 (Receiving antenna usage state) |
| A N  | ;       |       |   0:  RX ANT is not used           |
  1:  RX ANT is used
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
Answer   9:  No change (setting command only)
| A N P1 | P2 P3 P4 | ;   |     |
| ------ | -------- | --- | --- |
P3 (Drive out selection)
  0:  Drive out OFF
  1:  Drive out ON
  9:  No change (setting command only)
P4 (Antenna output for external receiver)
  0:  Antenna output OFF
  1:  Antenna output ON
  9:  No change
•	 When	setting	the	command,	enter	only	the	parameters	you	are
changing.  For parameters you are not changing, enter “9”.
•	 For	a	response	command,	parameter	P1~	P4	cannot	be	“9”.
| AP0 Audio Peak Filter ON/OFF |     |     | Parameters: |
| ---------------------------- | --- | --- | ----------- |
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
  1:  APF OFF
Set
| A P 0 | P1 ;    |       |   2:  APF ON |
| ----- | ------- | ----- | ------------ |
| 1 2   | 3 4 5 6 | 7 8 9 | 10           |
Read
| A P 0 | ;       |       |     |
| ----- | ------- | ----- | --- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10  |
Answer
| A P 0                       | P1 ; |     |             |
| --------------------------- | ---- | --- | ----------- |
| AP1 Audio Peak Filter Shift |      |     | Parameters: |
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
  00 ~ 80
Set
A P 1 P1 P1 ; 99:  Initial value setting (center) (setting command only)
?	40 is the center (CW pitch frequency).
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
?	00 represents a –200 Hz shift from center.
Read
| A P 1 | ;   |     |     |
| ----- | --- | --- | --- |
?	80 represents a +200 Hz shift from center.
| 1 2 | 3 4 5 6 | 7 8 9 | 10 ?	Each step represents a 5 Hz shift.  |
| --- | ------- | ----- | ---------------------------------------- |
Answer
| A P 1                                | P1 P1 ; |     |             |
| ------------------------------------ | ------- | --- | ----------- |
| AP2 Audio Peak Filter Pass Bandwidth |         |     | Parameters: |
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10   0:  NAR |
| --- | ------- | ----- | ------------ |
Set
| A P 2 | P1 ; |     |   1:  MID |
| ----- | ---- | --- | --------- |
  2:  WIDE
| 1 2   | 3 4 5 6 | 7 8 9 | 10                                               |
| ----- | ------- | ----- | ------------------------------------------------ |
| Read  |         |       | 9:  Initial value setting (setting command only) |
| A P 2 | ;       |       |                                                  |
| 1 2   | 3 4 5 6 | 7 8 9 | 10                                               |
Answer
| A P 2                      | P1 ; |     |             |
| -------------------------- | ---- | --- | ----------- |
| AP3 Audio Peak Filter Gain |      |     | Parameters: |
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10 0 ~ 6 |
| --- | ------- | ----- | -------- |
Set
| A P 3 | P1 ;    |       | 9:  Initial value setting (setting command only) |
| ----- | ------- | ----- | ------------------------------------------------ |
| 1 2   | 3 4 5 6 | 7 8 9 | 10                                               |
Read
| A P 3 | P1 ;    |       |     |
| ----- | ------- | ----- | --- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10  |
Answer
| A P 3 | P1 ; |     |     |
| ----- | ---- | --- | --- |
– 4 –

PC Control Command referenCe guide
AQ0 Parameters:
AGC Quick Recovery ON/OFF
P1
| 1 2 | 3 4 5 | 6 7 8 | 9 10   1:  OFF |
| --- | ----- | ----- | -------------- |
Set
| A Q 0 | P1 ;  |       |   2:  ON |
| ----- | ----- | ----- | -------- |
| 1 2   | 3 4 5 | 6 7 8 | 9 10     |
Read •	 In	FM	mode,	the	AQ0	command	cannot	be	set	or	read	(causes
| A Q 0 | ;     |       | an error). |
| ----- | ----- | ----- | ---------- |
| 1 2   | 3 4 5 | 6 7 8 | 9 10       |
Answer
| A Q 0 | P1 ; |     |     |
| ----- | ---- | --- | --- |
Parameters:
AQ1 AGC Quick Recovery Threshold Level
P1
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
  01 ~ 10
Set
A Q 1 P1 P1 ; 99:  Initial value setting (setting command only)
| 1 2  | 3 4 5 | 6 7 8 | 9 10                                  |
| ---- | ----- | ----- | ------------------------------------- |
| Read |       |       | •	 You	can	read	even	when	AGC	is	OFF. |
A Q 1 ; •	 In	FM	mode,	the	AQ1	command	cannot	be	set	or	read	(causes
an error).
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
Answer
| A Q 1 | P1 P1 | ;   |     |
| ----- | ----- | --- | --- |
Parameters:
AS0 Auto Mode Frequency Division Registration
P1 (Upper limit frequency of frequency division)
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
11 digit  (for example, 14.175 MHz is displayed as
00014175000)
| A S 0    | P1 P1 P1 | P1 P1 P1 | P1                                |
| -------- | -------- | -------- | --------------------------------- |
| Set      |          |          | P2  (Mode of frequency division)  |
| 11 12 13 | 14 15 16 | 17 18 19 | 20                                |
  Mode (refer to the P2 parameter of the OM command)
| P1 P1 P1 | P1 P2 | ;   |     |
| -------- | ----- | --- | --- |
•	 If	the	total	number	of	frequency	divisions	has	reached	32,	you
cannot be newly registered.
AS1 Parameters:
Number of Auto Mode Frequency Divisions
P1
| 1 2 | 3 4 5 | 6 7 8 | 9 10   00 ~ 32 |
| --- | ----- | ----- | -------------- |
Read
| A S 1 | ;     |       |      |
| ----- | ----- | ----- | ---- |
| 1 2   | 3 4 5 | 6 7 8 | 9 10 |
Answer
| A S 1 | P1 P1 | ;   |     |
| ----- | ----- | --- | --- |
Parameters:
AS2 Auto Mode Frequency Division Readout
P1 (Frequency division number)
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
  00 ~ 31
Read
A S 2 P1 P1 ; P2 (Upper limit frequency of frequency division)
11 digit  (for example, 14.175 MHz is responded as
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
00014175000)
| A S 2 | P1 P1 P2 | P2 P2 P2 | P2 P3 (Mode of frequency division)  |
| ----- | -------- | -------- | ----------------------------------- |
Answer
Refer to the P2 parameter of the OM command
| 11 12 13 | 14 15 16 | 17 18 19 | 20  |
| -------- | -------- | -------- | --- |
P2 P2 P1 P2 P2 P2 P3 ; •	 If	the	selected	frequency	division	has	no	information,	P2	and	P3
are all digits respond to “0”.
•	 While	the	AI	function	is	ON,	this	command	will	not	automatically
respond.
AS3 Parameters:
Deleting an Auto Mode Frequency Division
P1 (Frequency division number to be deleted)
| 1 2 | 3 4 5 | 6 7 8 | 9 10   00 ~ 31   |
| --- | ----- | ----- | ---------------- |
Set
| A S 3 | P1 P1 | ;   |     |
| ----- | ----- | --- | --- |
– 5 –

PC Control Command referenCe guide
| BC  |     |     | Parameters: |
| --- | --- | --- | ----------- |
Beat Cancel
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10   0:  Beat Cancel OFF |
| --- | ------- | ----- | ------------------------ |
Set
| B C P1 | ;   |     |   1:  Beat Cancel 1 ON |
| ------ | --- | --- | ---------------------- |
  2:  Beat Cancel 2 ON
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
Read
| B C | ;       |       |     |
| --- | ------- | ----- | --- |
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
Answer
| B C P1                                   | ;   |     |             |
| ---------------------------------------- | --- | --- | ----------- |
| Frequency Band Selection (Setting 1) /   |     |     | Parameters: |
BD / BU
| [UP]/[DOWN] Operating (Setting 2) |         |       | P1 (Target VFO) |
| --------------------------------- | ------- | ----- | --------------- |
| 1 2                               | 3 4 5 6 | 7 8 9 | 10   0:  VFO A  |
Set 1
| B D / U P1 | P2 P2 ; |     |   1:  VFO B |
| ---------- | ------- | --- | ----------- |
?	This parameter is invalid during the Setting command; the
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
operating VFO is always selected. Enter any value.
Set 2
| B D / U | ;   |     | P2 (Band number) |
| ------- | --- | --- | ---------------- |
  00:  1.8 MHz band
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
  01:  3.5 MHz band
Read
| B D / U P1 | ;   |     |   02:  7 MHz band |
| ---------- | --- | --- | ----------------- |
  03:  10 MHz band
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
Answer   04:  14 MHz band
| B D / U P1 | P3 ; |     |     |
| ---------- | ---- | --- | --- |
  05:  18 MHz band
  06:  21 MHz band
  07:  24 MHz band
  08:  28 MHz band
  09:  50 MHz band
  10:  General coverage
P3 (Band memory number)
  1 ~ 3:
??	0 is returned when the frequency range does not support the
band memory.
•	 When	changing	the	band	memory	of	the	same	frequency
band, appoint the same band direct number for the setting 1
command.
•	 Using	BU;	as	the	setting	2	command	performs	the	same
operation as pressing [UP], and using BD; as the setting 2
command performs the same operation as pressing [DOWN].
•	 When	the	AI	function	automatically	responds,	the	BU;	command
responds.
•	 While	the	section	setting	Memory	Channel	is	displayed,	you	can
use BD; to send the start frequency and BU; to send the end
frequency.
| BI  |     |     | Parameters: |
| --- | --- | --- | ----------- |
Break-in
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10   0:  Break-in OFF |
| --- | ------- | ----- | --------------------- |
Set
  1:  Break-in ON
| B I P1 | ;       |       |                                               |
| ------ | ------- | ----- | --------------------------------------------- |
| 1 2    | 3 4 5 6 | 7 8 9 | 10                                            |
| Read   |         |       | •	 Settings	can	only	be	performed	in	CW	mode. |
| B I    | ;       |       |                                               |
•	 “0”	is	respond	when	reading	in	any	mode	other	than	CW	mode.
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
Answer
| B I P1 | ;   |     |             |
| ------ | --- | --- | ----------- |
| BK     |     |     | Parameters: |
Blanking of Received Signal
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10   0:  Blanking OFF |
| --- | ------- | ----- | --------------------- |
Set
| B K P1 | ;       |       |   1:  Blanking ON                       |
| ------ | ------- | ----- | --------------------------------------- |
| 1 2    | 3 4 5 6 | 7 8 9 | 10                                      |
| Read   |         |       | •	 The	blanking	state	is	not	backed	up. |
B K ; •	 Blanking	by	the	BK	command	also	operates	on	the	received	IF
| 1 2 | 3 4 5 6 | 7 8 9 | 10 signal. |
| --- | ------- | ----- | ---------- |
Answer
| B K P1 | ;   |     |     |
| ------ | --- | --- | --- |
– 6 –

PC Control Command referenCe guide
| BP  |     |     | Parameters: |
| --- | --- | --- | ----------- |
NOTCH frequency
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10   000 ~ 255 |
| --- | ------- | ----- | -------------- |
Set
B P P1 P1 P1 ?	Turning the NOTCH control fully to the left selects 000 and
turning it fully to the right selects 255.
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
Read
| B P | ;       |       |     |
| --- | ------- | ----- | --- |
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
Answer
| B P P1 | P1 P1 ; |     |     |
| ------ | ------- | --- | --- |
BS0 Parameters:
Scope Display ON/OFF
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
  0:  Scope Display OFF
Set
| B S 0 | P1 ;    |       |   1:  Scope Display ON |
| ----- | ------- | ----- | ---------------------- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10                     |
Read •	 In	some	cases,	the	scope	display	may	be	temporarily	displaying
B S 0 ; a different screen. However, the response does not change,
even in that case.
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
Answer
| B S 0 | P1 ; |     |     |
| ----- | ---- | --- | --- |
Parameters:
BS1 Scope Display Type
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
  0:  Standard Bandscope + Waterfall
Set
| B S 1 | P1 ; |     |   1:  Expanded Bandscope + Waterfall |
| ----- | ---- | --- | ------------------------------------ |
  2:  Bandscope
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
  3:  Audio scope
Read
| B S 1 | ;       |       |   4:  Multi-scope  |
| ----- | ------- | ----- | ------------------ |
| 1 2   | 3 4 5 6 | 7 8 9 | 10                 |
Answer
•	 There	are	times	when	the	transceiver	screen	display	cannot
B S 1 P1 ; be changed (corresponding to the operating conditions of the
[SCP] key).
•	 In	some	cases,	the	scope	display	may	be	temporarily	displaying
a different screen. However, the response does not change,
even in that case.
BS3 Parameters:
Bandscope Operation Mode
P1
| 1 2   | 3 4 5 6 | 7 8 9 | 10                |
| ----- | ------- | ----- | ----------------- |
| Set   |         |       |   0:  Center Mode |
| B S 3 | P1 ;    |       |   1:  Fixed Mode  |
  2:  Auto Scroll Mode
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
Read
| B S 3 | ;       |       |     |
| ----- | ------- | ----- | --- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10  |
Answer
| B S 3 | P1 ; |     |     |
| ----- | ---- | --- | --- |
Parameters:
BS4 Bandscope Span
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
0:  5 kHz
Set
| B S 4 | P1 ; |     | 1:  10 kHz |
| ----- | ---- | --- | ---------- |
2:  25 kHz
| 1 2   | 3 4 5 6 | 7 8 9 | 10          |
| ----- | ------- | ----- | ----------- |
| Read  |         |       | 3:  50 kHz  |
| B S 4 | ;       |       | 4:  100 kHz |
5:  200 kHz
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
Answer
6:  500 kHz
| B S 4 | P1 ; |     |     |
| ----- | ---- | --- | --- |
9:  Initial value setting (setting command only)
– 7 –

PC Control Command referenCe guide
BS5 Parameters:
Bandscope Scope Range (Fixed Mode)
P1 (Scope range number)
| 1 2 | 3 4 5 6 | 7 8 9 | 10   0 ~ 3  |
| --- | ------- | ----- | ----------- |
Set
| B S 5 | P1 ;    |       |     |
| ----- | ------- | ----- | --- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10  |
Read
| B S 5 | ;       |       |     |
| ----- | ------- | ----- | --- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10  |
Answer
| B S 5 | P1 ; |     |     |
| ----- | ---- | --- | --- |
BS6 Parameters:
Bandscope Display Pause
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
  0:  Pause OFF
Set
| B S 6 | P1 ;    |       |   1:  Pause ON |
| ----- | ------- | ----- | -------------- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10             |
Read
| B S 6 | ;       |       |     |
| ----- | ------- | ----- | --- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10  |
Answer
| B S 6 | P1 ; |     |     |
| ----- | ---- | --- | --- |
Parameters:
BS7 Bandscope Marker
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
  0:  Receive frequency only
Set
| B S 7 | P1 ;    |       |   1:  Receive and transmit frequency |
| ----- | ------- | ----- | ------------------------------------ |
| 1 2   | 3 4 5 6 | 7 8 9 | 10                                   |
Read
| B S 7 | ;       |       |     |
| ----- | ------- | ----- | --- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10  |
Answer
| B S 7 | P1 ; |     |     |
| ----- | ---- | --- | --- |
Parameters:
BS8 Bandscope Attenuator
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
  0:  OFF
Set
| B S 8 | P1 ; |     |   1:  10 dB |
| ----- | ---- | --- | ----------- |
  2:  20 dB
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
  3:  30 dB
Read
| B S 8 | ;       |       |     |
| ----- | ------- | ----- | --- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10  |
Answer
| B S 8                  | P1 ; |     |             |
| ---------------------- | ---- | --- | ----------- |
| BS9 Bandscope Max Hold |      |     | Parameters: |
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
  0:  Max Hold OFF
Set
| B S 9 | P1 ;    |       |   1:  Max Hold ON |
| ----- | ------- | ----- | ----------------- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10                |
Read
| B S 9 | ;       |       |     |
| ----- | ------- | ----- | --- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10  |
Answer
| B S 9                           | P1 ; |     |             |
| ------------------------------- | ---- | --- | ----------- |
| BSA Bandscope Display Averaging |      |     | Parameters: |
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
  0:  OFF
Set
| B S A | P1 ; |     |   1:  Level 1 |
| ----- | ---- | --- | ------------- |
  2:  Level 2
| 1 2   | 3 4 5 6 | 7 8 9 | 10            |
| ----- | ------- | ----- | ------------- |
| Read  |         |       |   3:  Level 3 |
| B S A | ;       |       |               |
| 1 2   | 3 4 5 6 | 7 8 9 | 10            |
Answer
| B S A | P1 ; |     |     |
| ----- | ---- | --- | --- |
– 8 –

PC Control Command referenCe guide
BSB Parameters:
Bandscope Waterfall Display Speed
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10   1 ~ 4 |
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
BSC Parameters:
Bandscope Reference Level
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
  000 ~ 060
Set
B S C P1 P1 P1 ; ?	000 represents –20 dB, 040 represents 0 dB, and 060
represents +10 dB. (Each step represents 0.5 dB.)
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
Read
| B S C | ;       |       |     |
| ----- | ------- | ----- | --- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10  |
Answer
| B S C | P1 P1 P1 | ;   |     |
| ----- | -------- | --- | --- |
Parameters:
BSD Bandscope Waterfall Display Clear
No parameters are used with this command.
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
Set
B S D ; •	 When	the	AI	function	is	ON,	the	waterfall	display	clear	timing	is
returned as a response.
1 2 3 4 5 6 7 8 9 10 •	 If	the	audio	scope	is	displayed,	the	waterfall	of	audio	scope
Answer display will also be cleared.
| B S D                                      | ;   |     |             |
| ------------------------------------------ | --- | --- | ----------- |
| BSE Bandscope Marker Shift / Marker Center |     |     | Parameters: |
No parameters are used with this command.
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
Set
B S E ; •	 In	the	Auto	Scroll	mode,	operates	the	marker	shift	function.
•	 In	the	Fixed	mode,	operates	the	marker	center	function.
•	 Invalid	in	center	mode.
BSG Parameters:
Audio Scope Attenuator
P1
| 1 2   | 3 4 5 6 | 7 8 9 | 10          |
| ----- | ------- | ----- | ----------- |
| Set   |         |       |   0:  0 dB  |
| B S G | P1 ;    |       |   1:  10 dB |
  2:  20 dB
| 1 2   | 3 4 5 6 | 7 8 9 | 10          |
| ----- | ------- | ----- | ----------- |
| Read  |         |       |   3:  30 dB |
| B S G | ;       |       |             |
| 1 2   | 3 4 5 6 | 7 8 9 | 10          |
Answer
| B S G | P1 ; |     |     |
| ----- | ---- | --- | --- |
Parameters:
BSH Audio Scope Span (Audio Scope)
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
  0:  3 kHz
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
– 9 –

PC Control Command referenCe guide
| BSI |     |     | Parameters: |
| --- | --- | --- | ----------- |
Oscilloscope Level
P1
| 1 2 | 3 4 5 | 6 7 8 | 9 10   0:  0 dB |
| --- | ----- | ----- | --------------- |
Set
| B S | I P1 ; |     |   1:  -10 dB |
| --- | ------ | --- | ------------ |
  2:  -20 dB
| 1 2  | 3 4 5 | 6 7 8 | 9 10         |
| ---- | ----- | ----- | ------------ |
| Read |       |       |   3:  -30 dB |
| B S  | I ;   |       |              |
| 1 2  | 3 4 5 | 6 7 8 | 9 10         |
Answer
| B S | I P1 ; |     |             |
| --- | ------ | --- | ----------- |
| BSJ |        |     | Parameters: |
Oscilloscope Sweep Time
P1
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
  0:  1 ms
Set
| B S | J P1 ; |     |   1:  3 ms |
| --- | ------ | --- | ---------- |
  2:  10 ms
| 1 2  | 3 4 5 | 6 7 8 | 9 10         |
| ---- | ----- | ----- | ------------ |
| Read |       |       |   3:  30 ms  |
| B S  | J ;   |       |   4:  100 ms |
  5:  300 ms
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
Answer
| B S | J P1 ; |     |     |
| --- | ------ | --- | --- |
Parameters:
BSK Bandscope Shift Position
P1
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
  0:  4 grids position to the left from center
Set
| B S K | P1 ; |     |   1:  3 grids position to the left from center |
| ----- | ---- | --- | ---------------------------------------------- |
  2:  2 grids position to the left from center
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
  3:  1 grid position to the left from center
Read
| B S K | ;   |     |   4:  Center |
| ----- | --- | --- | ------------ |
1 2 3 4 5 6 7 8 9 10   5:  1 grid position to the right from center
Answer
  6:  2 grids position to the right from center
| B S K | P1 ; |     |     |
| ----- | ---- | --- | --- |
  7:  3 grids position to the right from center
  8:  4 grids position to the right from center
| BSL Bandscope Receive Circuit State (OVF Display) |     |     | Parameters: |
| ------------------------------------------------- | --- | --- | ----------- |
P1
| 1 2 | 3 4 5 | 6 7 8 | 9 10   0:  Normal (OVF is not displayed) |
| --- | ----- | ----- | ---------------------------------------- |
Read
B S L ;   1:  Overflow due to excessive input (OVF is displayed)
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
Answer
| B S L                                                   | P1 ; |     |             |
| ------------------------------------------------------- | ---- | --- | ----------- |
| Bandscope Scope Range Lower/Upper Frequency Limit (For  |      |     | Parameters: |
BSM
| Fixed Mode/ Auto Scroll Mode) |       |       | P1 (Scope range number) |
| ----------------------------- | ----- | ----- | ----------------------- |
| 1 2                           | 3 4 5 | 6 7 8 | 9 10   0, 1~3           |
B S M P1 P2 P2 P2 P2 P2 P2 ?	In Fixed mode, P1: 0 is used for reading and responding the
lower / upper limit frequencies temporarily changed by the
11 12 13 14 15 16 17 18 19 20 marker center function. In Auto Scroll mode, P1: 0 is used for
reading and responding the lower / upper frequency. Cannot
Set
| P2 P2 P3 | P3 P3 P3 | P3 P3 P3 | P3 be used with setting command. |
| -------- | -------- | -------- | -------------------------------- |
P2 (Lower Limit Frequency (for Fixed Mode))
| 21 22 23 | 24 25 26 | 27 28 29 | 30  |
| -------- | -------- | -------- | --- |
8 digit frequency in Hz
;
?	unused digits must be 0
1 2 3 4 5 6 7 8 9 10 P3 (Upper Limit Frequency (for Fixed Mode))
| Read  |     |     | 8 digit frequency in Hz  |
| ----- | --- | --- | ------------------------ |
| B S M | ;   |     |                          |
?	unused digits must be 0
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
•	 When	P2	and	P3	are	both	99999999	in	the	setting	command,
| B S M | P1 P2 P2 | P2 P2 P2 | P2  |
| ----- | -------- | -------- | --- |
the initial value is set.
| 11 12 13 | 14 15 16 | 17 18 19 | 20  |
| -------- | -------- | -------- | --- |
Answer
| P2 P2 P3 | P3 P3 P3 | P3 P3 P3 | P3  |
| -------- | -------- | -------- | --- |
| 21 22 23 | 24 25 26 | 27 28 29 | 30  |
;
– 10 –

PC Control Command referenCe guide
BSN Parameters:
Audio Scope Display Pause
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10   0:  Pause OFF |
| --- | ------- | ----- | ------------------ |
Set
| B S N | P1 ;    |       |   1:  Pause ON |
| ----- | ------- | ----- | -------------- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10             |
Read
| B S N | ;       |       |     |
| ----- | ------- | ----- | --- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10  |
Answer
| B S N | P1 ; |     |     |
| ----- | ---- | --- | --- |
BSO Parameters:
Expands Spectrum Analysis Range (Switching Expand)
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
  0:  Expand OFF
Set
| B S O | P1 ;    |       |   1:  Expand ON |
| ----- | ------- | ----- | --------------- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10              |
Read ?	Extended switching is possible in Center mode or Auto Scroll
| B S O | ;   |     | mode. |
| ----- | --- | --- | ----- |
?	When the span is 500 kHz, expand is always OFF.
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
Answer
| B S O | P1 ; |     |     |
| ----- | ---- | --- | --- |
Parameters:
BY BUSY LED State
P1
| 1 2 | 3 4 5 6 | 7 8 | 9 10 |
| --- | ------- | --- | ---- |
  0:  BUSY LED OFF
Read
| B Y | ;       |     |   1:  BUSY LED ON |
| --- | ------- | --- | ----------------- |
| 1 2 | 3 4 5 6 | 7 8 | 9 10              |
Answer
| B Y P1          | ;   |     |             |
| --------------- | --- | --- | ----------- |
| CA CW Auto Tune |     |     | Parameters: |
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
  0:  Stop CW Auto Tuning/ Tuning is inactive
Set
| C A P1 | ;       |       |   1:  Start CW Auto Tuning/ Tuning is active |
| ------ | ------- | ----- | -------------------------------------------- |
| 1 2    | 3 4 5 6 | 7 8 9 | 10                                           |
Read
| C A | ;       |       |     |
| --- | ------- | ----- | --- |
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
Answer
| C A P1                              | ;   |     |             |
| ----------------------------------- | --- | --- | ----------- |
| CD0 CW Communication Screen Display |     |     | Parameters: |
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
  0:  CW Communication screen display OFF
Set
| C D 0 | P1 ;    |       |   1:  CW Communication screen display ON |
| ----- | ------- | ----- | ---------------------------------------- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10                                       |
Read
| C D 0 | ;       |       |     |
| ----- | ------- | ----- | --- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10  |
Answer
| C D 0                                 | P1 ; |     |             |
| ------------------------------------- | ---- | --- | ----------- |
| CD1 CW Morse Decoding Threshold Level |      |     | Parameters: |
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10   001 ~ 030 |
| --- | ------- | ----- | -------------- |
Set
| C D 1 | P1 P1 P1 | ;   |     |
| ----- | -------- | --- | --- |
?	001 or less value of P1 parameter is rectified by 001, and 030
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
or more value is rectified by 030.
Read
| C D 1 | ;       |       |     |
| ----- | ------- | ----- | --- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10  |
Answer
| C D 1 | P1 P1 P1 | ;   |     |
| ----- | -------- | --- | --- |
– 11 –

PC Control Command referenCe guide
CD2 Parameters:
Decoded CW Morse Character Output
P1
1 2 3 4 5 6 7 8 9 10 Decoded character (usually 1 character, abbreviation is 2
Answer
characters)
| C D 2 | P1 P1 ; |     |     |
| ----- | ------- | --- | --- |

•	 When	AI	is	ON,	the	character	decoded	by	the	Morse	code
decoder is output.
Parameters:
CD3 CW Communication Screen (Decode Filter)
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
  0:  OFF
Set
| C D 3 | P1 ; |     |   1:  Normal |
| ----- | ---- | --- | ------------ |
  2:  Narrow
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
Read
| C D 3 | ;       |       |     |
| ----- | ------- | ----- | --- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10  |
Answer
| C D 3                                    | P1 ; |     |             |
| ---------------------------------------- | ---- | --- | ----------- |
| CD4 CW Communication Screen (Quick Mode) |      |     | Parameters: |
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
  0:  Quick Mode OFF
Set
| C D 4 | P1 ;    |       |   1:  Quick Mode ON |
| ----- | ------- | ----- | ------------------- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10                  |
Read
| C D 4 | ;       |       |     |
| ----- | ------- | ----- | --- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10  |
Answer
| C D 4         | P1 ; |     |             |
| ------------- | ---- | --- | ----------- |
| CD5 CW Decode |      |     | Parameters: |
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
  0:  CW Decode OFF
Set
| C D 5 | P1 ;    |       |   1:  CW Decode ON |
| ----- | ------- | ----- | ------------------ |
| 1 2   | 3 4 5 6 | 7 8 9 | 10                 |
•	 The	CD5	command	is	same	as	the	operation	of	F5[DEC	OFF]
Read
| C D 5 | ;       |       | or F5[DEC ON] on the CW communication screen. |
| ----- | ------- | ----- | --------------------------------------------- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10                                            |
Answer
| C D 5           | P1 ; |     |             |
| --------------- | ---- | --- | ----------- |
| CG Career Level |      |     | Parameters: |
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10   000 ~ 100  |
| --- | ------- | ----- | --------------- |
Set
| C G P1 | P1 P1 ; |       |     |
| ------ | ------- | ----- | --- |
| 1 2    | 3 4 5 6 | 7 8 9 | 10  |
Read
| C G | ;       |       |     |
| --- | ------- | ----- | --- |
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
Answer
| C G P1 | P1 P1 ; |     |             |
| ------ | ------- | --- | ----------- |
| CH     |         |     | Parameters: |
MULTI/CH Control
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10   0:  Up for 1 step |
| --- | ------- | ----- | ---------------------- |
Set
| C H P1 | ;   |     |   1:  Down for 1 step |
| ------ | --- | --- | --------------------- |
– 12 –

PC Control Command referenCe guide
| CK0 |     |     | Parameters: |
| --- | --- | --- | ----------- |
Clock (Local Clock Date and Time)
P1
| 1 2   | 3 4 5    | 6 7 8    | 9 10   18 ~ 99:  Year |
| ----- | -------- | -------- | --------------------- |
| C K 0 | P1 P1 P2 | P2 P3 P3 | P4 P2                 |
Set
  01 ~ 12:  Month
| 11 12 13 | 14 15 16 | 17 18 19 | 20  |
| -------- | -------- | -------- | --- |
P3
| P4 P5 P5 | P6 P6 | ;   |   01 ~ 31:  Day |
| -------- | ----- | --- | --------------- |
P4
| 1 2   | 3 4 5 | 6 7 8 | 9 10             |
| ----- | ----- | ----- | ---------------- |
| Read  |       |       |   00 ~ 23:  Hour |
| C K 0 | ;     |       |                  |
P5
| 1 2   | 3 4 5    | 6 7 8    | 9 10   00 ~ 59:  Minute |
| ----- | -------- | -------- | ----------------------- |
| C K 0 | P1 P1 P2 | P2 P3 P3 | P4                      |
?	You cannot use this command to perform the setting while
Answer
11 12 13 14 15 16 17 18 19 20 the automatic retrieval setting by the NTP is ON.
| P4 P5 P5 | P6 P6 | ;   |             |
| -------- | ----- | --- | ----------- |
| CK1      |       |     | Parameters: |
Clock (Setting Situation of the Local Clock Date and Time)
P1
| 1 2 | 3 4 5 | 6 7 8 | 9 10   0:  Not set |
| --- | ----- | ----- | ------------------ |
Read
  1:  Set
| C K 1 | ;     |       |      |
| ----- | ----- | ----- | ---- |
| 1 2   | 3 4 5 | 6 7 8 | 9 10 |
Answer
| C K 1 | P1 ; |     |             |
| ----- | ---- | --- | ----------- |
| CK2   |      |     | Parameters: |
Clock (Local Clock Time Zone)
P1
1 2 3 4 5 6 7 8 9 10   000 ~ 112 (Each step represents 15 minutes)
Set
C K 2 P1 P1 P1 ; ?	Where 000 is –14:00, 056 is +00:00 and 112 is +14:00
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
Read
| C K 2 | ;     |       |      |
| ----- | ----- | ----- | ---- |
| 1 2   | 3 4 5 | 6 7 8 | 9 10 |
Answer
| C K 2 | P1 P1 P1 | ;   |     |
| ----- | -------- | --- | --- |
Parameters:
CK3 Clock (Secondary Clock Time Zone)
P1
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
  000 ~ 112 (Each step represents 15 minutes)
Set
C K 3 P1 P1 P1 ; ?	Where 000 is –14:00, 056 is +00:00 and 112 is +14:00
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
Read
| C K 3 | ;     |       |      |
| ----- | ----- | ----- | ---- |
| 1 2   | 3 4 5 | 6 7 8 | 9 10 |
Answer
| C K 3 | P1 P1 P1 | ;   |     |
| ----- | -------- | --- | --- |
Parameters:
CK4 Clock (Identification Character of Secondary Clock)
P1
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
  1 character
Set
| C K 4 | P1 ;  |       | ?	Uppercase alphabet A to Z |
| ----- | ----- | ----- | --------------------------- |
| 1 2   | 3 4 5 | 6 7 8 | 9 10                        |
Read
| C K 4 | ;     |       |      |
| ----- | ----- | ----- | ---- |
| 1 2   | 3 4 5 | 6 7 8 | 9 10 |
Answer
| C K 4 | P1 ; |     |     |
| ----- | ---- | --- | --- |
– 13 –

PC Control Command referenCe guide
CK5 Parameters:
Clock (Date Format)
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10   0:  MM/DD/YY |
| --- | ------- | ----- | ----------------- |
Set
| C K 5 | P1 ; |     |   1:  DD/MM/YY |
| ----- | ---- | --- | -------------- |
  2:  YY/MM/DD
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
Read
| C K 5 | ;       |       |     |
| ----- | ------- | ----- | --- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10  |
Answer
| C K 5 | P1 ; |     |     |
| ----- | ---- | --- | --- |
Parameters:
CK6 Clock (Automatic Date/Time Retrieval)
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
  0:  Automatic Date/Time Retrieval OFF
Set
| C K 6 | P1 ;    |       |   1:  Automatic Date/Time Retrieval ON |
| ----- | ------- | ----- | -------------------------------------- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10                                     |
Read ?	You must first set up an NTP server address in order to turn
| C K 6 | ;       |       | this function ON. |
| ----- | ------- | ----- | ----------------- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10                |
Answer
| C K 6 | P1 ; |     |     |
| ----- | ---- | --- | --- |
Parameters:
CK7 Clock (NTP Server Address)
P1
| 1 2 | 3 4 5 ~  | x   |     |
| --- | -------- | --- | --- |
  Always a space
Set
| C K 7 | P1 P2 | ;   | P2  |
| ----- | ----- | --- | --- |
  NTP Server Address (up to 50 characters)
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
?	When the setting command P2 is set to blank, the setting
Read
| C K 7 | ;        |     | contents of the NTP server address are deleted. |
| ----- | -------- | --- | ----------------------------------------------- |
| 1 2   | 3 4 5 ~  | x   |                                                 |
Answer
| C K 7                                                 | P1 P2 | ;   |             |
| ----------------------------------------------------- | ----- | --- | ----------- |
| CK8 Clock (The clock is obtained from the NTP server) |       |     | Parameters: |
No parameters are used with this command.
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
Set
| C K 8 | ;   |     |     |
| ----- | --- | --- | --- |
CK9 Parameters:
Clock Display
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10   0:  Off (Clock not displayed) |
| --- | ------- | ----- | ---------------------------------- |
Set
| C K 9 | P1 ; |     |   1:  Local Clock |
| ----- | ---- | --- | ----------------- |
  2:  Secondary Clock
| 1 2   | 3 4 5 6 | 7 8 9 | 10                                           |
| ----- | ------- | ----- | -------------------------------------------- |
| Read  |         |       |   3:  Both (Local Clock and Secondary Clock) |
| C K 9 | ;       |       |                                              |
| 1 2   | 3 4 5 6 | 7 8 9 | 10                                           |
Answer
| C K 9 | P1  |     |     |
| ----- | --- | --- | --- |
– 14 –

PC Control Command referenCe guide
CM0 Parameters:
Registration of CW Message (Paddle Input)
P1 (Operation state)
1 2 3 4 5 6 7 8 9 10 	 0:		Non-operation/	Registration	complete	•	End	of	standby
Set
| C M 0 | P1 ; |     |   1:  Storing CH1/ Standby |
| ----- | ---- | --- | -------------------------- |
  2:  Storing CH2/ Standby
| 1 2   | 3 4 5 | 6 7 8 9 | 10                         |
| ----- | ----- | ------- | -------------------------- |
| Read  |       |         |   3:  Storing CH3/ Standby |
| C M 0 | ;     |         |   4:  Storing CH4/ Standby |
  5:  Storing CH5/ Standby
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
  6:  Storing CH6/ Standby
Answer 1
| C M 0 | 0 ; |     |     |
| ----- | --- | --- | --- |
  7:  Storing CH7/ Standby
| 1 2 | 3 4 5 | 6 7 8 9 | 10   8:  Storing CH8/ Standby |
| --- | ----- | ------- | ----------------------------- |
Answer 2 P2 (Progress (%))
| C M 0 | P1 P2 | P2 P2 ; |     |
| ----- | ----- | ------- | --- |
  000 ~ 100
?	While waiting for registration, P2 is “000”.
•	 During	in	non-operation, the first response is output. While
registering or during standby, the second response is output.
•	 When	the	“CW	Message	Entry”	menu	is	set	to	“Text	String”,	you
cannot use this command.
| CM1 Play/Stop the CW Message |     |     | Parameters: |
| ---------------------------- | --- | --- | ----------- |
P1 (Playback/ Stop)
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
  0:  Non-operational/ Stop Playback
Set
| C M 1 | P1 ; |     |   1:  Playing/Start CH1 |
| ----- | ---- | --- | ----------------------- |
  2:  Playing/Start CH2
| 1 2   | 3 4 5 | 6 7 8 9 | 10                      |
| ----- | ----- | ------- | ----------------------- |
| Read  |       |         |   3:  Playing/Start CH3 |
| C M 1 | ;     |         |                         |
  4:  Playing/Start CH4
| 1 2 | 3 4 5 | 6 7 8 9 | 10   5:  Playing/Start CH5 |
| --- | ----- | ------- | -------------------------- |
Answer   6:  Playing/Start CH6
| C M 1 | P1 P2 | ;   |     |
| ----- | ----- | --- | --- |
  7:  Playing/Start CH7
  8:  Playing/Start CH8
P2 (Repeat Playback)
  0:  Non-operational/ During Playback
  1:  Awaiting Repeat Playback (Repeat interval count)
CM2 Parameters:
Register State of CW Message (Paddle Input)
P1 (CW Message channel)
| 1 2   | 3 4 5 | 6 7 8 9 | 10                      |
| ----- | ----- | ------- | ----------------------- |
| Read  |       |         |   1 ~ 8                 |
| C M 2 | P1 ;  |         | P2 (Registration state) |
  0:  Not Stored
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
Answer   1:  Stored
| C M 2 | P1 P2 | ;   |     |
| ----- | ----- | --- | --- |
•	 You	cannot	use	this	command	while	“CW	Message	Entry”	menu
is set to “Text String”.
CM3 Parameters:
Clear the CW Message (Paddle Input)
P1 (CW Message Channel)
| 1 2 | 3 4 5 | 6 7 8 9 | 10   1 ~ 8 |
| --- | ----- | ------- | ---------- |
Set
| C M 3 | P1 ; |     |     |
| ----- | ---- | --- | --- |
•	 When	the	AI	function	is	ON,	the	CM2	command	will	notify	you
when an entry is deleted.
•	 You	cannot	use	this	command	while	“CW	Message	Entry”	menu
is set to “Text String”.
Parameters:
CM4 CW Message Memory Name (Paddle Input)
P1 (CW Message channel)
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
  1 ~ 8
Read
| C M 4 | P1 ; |     | P2  |
| ----- | ---- | --- | --- |
  Always a space
| 1 2 | 3 4 5 | 6 ~ x |     |
| --- | ----- | ----- | --- |
P3 (Name)
| C M 4 | P1 P2 | P3 ; | Up to 20 characters |
| ----- | ----- | ---- | ------------------- |
Answer
•	 You	cannot	use	this	command	while	“CW	Message	Entry”	menu
is set to “Text String”.
– 15 –

PC Control Command referenCe guide
| CM5 |     |     |     | Parameters: |     |     |     |     |
| --- | --- | --- | --- | ----------- | --- | --- | --- | --- |
Registering the CW Message Memory (Text Input)
P1 (CW Message channel)
|     | 1 2 | 3 4 5 | 6 ~ x |   1 ~ 8 |     |     |     |     |
| --- | --- | ----- | ----- | ------- | --- | --- | --- | --- |
Set
|     | C M 5 | P1 P2 | P3 ; | P2  |     |     |     |     |
| --- | ----- | ----- | ---- | --- | --- | --- | --- | --- |
  Always a space
|      | 1 2   | 3 4 5 | 6 7 8 9 | 10                  |     |     |     |     |
| ---- | ----- | ----- | ------- | ------------------- | --- | --- | --- | --- |
| Read |       |       |         | P3 (Message)        |     |     |     |     |
|      | C M 5 | P1 ;  |         | Up to 50 characters |     |     |     |     |
?	For usable characters, refer to the instruction manual.
|     | 1 2 | 3 4 5 | 6 ~ x |     |     |     |     |     |
| --- | --- | ----- | ----- | --- | --- | --- | --- | --- |
Answer
|     | C M 5 | P1 P2 | P3 ; |     |     |     |     |     |
| --- | ----- | ----- | ---- | --- | --- | --- | --- | --- |
•	 You	cannot	use	this	command	while	“CW	Message	Entry”	menu
is set to “Paddle”.
| CM6 | CW Message Channel Repeat |     |     | Parameters: |     |     |     |     |
| --- | ------------------------- | --- | --- | ----------- | --- | --- | --- | --- |
P1 (CW Message channel)
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10  |     |     |     |     |
| --- | --- | ----- | ------- | --- | --- | --- | --- | --- |
  1 ~ 8
Set
|     | C M 6 | P1 P2 | ;   | P2 (Repeat setting state) |     |     |     |     |
| --- | ----- | ----- | --- | ------------------------- | --- | --- | --- | --- |
  0:  Repeat OFF
|      | 1 2   | 3 4 5 | 6 7 8 9 | 10              |     |     |     |     |
| ---- | ----- | ----- | ------- | --------------- | --- | --- | --- | --- |
| Read |       |       |         |   1:  Repeat ON |     |     |     |     |
|      | C M 6 | P1 ;  |         |                 |     |     |     |     |
1 2 3 4 5 6 7 8 9 10 •	 This	setting	cannot	be	configured	for	channels	that	have	not
| Answer |                |       |     | been registered. |     |     |     |     |
| ------ | -------------- | ----- | --- | ---------------- | --- | --- | --- | --- |
|        | C M 6          | P1 P2 | ;   |                  |     |     |     |     |
| CM7    | Contest Number |       |     | Parameters:      |     |     |     |     |
P1 (Operation)
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10   0:  Decrementing Numbers |     |     |     |     |
| --- | --- | ----- | ------- | ----------------------------- | --- | --- | --- | --- |
Set
|     | C M 7 | P1 ;  |         | P2 (Contest Number) |     |     |     |     |
| --- | ----- | ----- | ------- | ------------------- | --- | --- | --- | --- |
|     | 1 2   | 3 4 5 | 6 7 8 9 | 10   0000 ~ 9999    |     |     |     |     |
Read
|     | C M 7 | ;     |         |     |     |     |     |     |
| --- | ----- | ----- | ------- | --- | --- | --- | --- | --- |
|     | 1 2   | 3 4 5 | 6 7 8 9 | 10  |     |     |     |     |
Answer
|     | C M 7 | P2 P2 | P2 P2 ; |             |     |     |     |     |
| --- | ----- | ----- | ------- | ----------- | --- | --- | --- | --- |
| CN  |       |       |         | Parameters: |     |     |     |     |
CTCSS frequency
P1 (CTCSS frequency)
|     | 1 2    | 3 4 5 | 6 7 8 9 | 10  |        |          |          |          |
| --- | ------ | ----- | ------- | --- | ------ | -------- | -------- | -------- |
| Set |        |       |         |     | Freq.  | Freq.    | Freq.    | Freq.    |
|     |        |       |         | P2  |        | P2       | P2       | P2       |
|     | C N P1 | P1 ;  |         |     | (Hz)   | (Hz)     | (Hz)     | (Hz)     |
|     |        |       |         | 00  | 67.0   | 13 103.5 | 26 159.8 | 39 199.5 |
|     | 1 2    | 3 4 5 | 6 7 8 9 | 10  |        |          |          |          |
Read
|        | C N    | ;     |         | 01  | 69.3  | 14 107.2 | 27 162.2 | 40 203.5      |
| ------ | ------ | ----- | ------- | --- | ----- | -------- | -------- | ------------- |
|        |        |       |         | 02  | 71.9  | 15 110.9 | 28 165.5 | 41 206.5      |
|        | 1 2    | 3 4 5 | 6 7 8 9 | 10  |       |          |          |               |
| Answer |        |       |         | 03  | 74.4  | 16 114.8 | 29 167.9 | 42 210.7      |
|        | C N P1 | P1 ;  |         |     |       |          |          |               |
|        |        |       |         | 04  | 77.0  | 17 118.8 | 30 171.3 | 43 218.1      |
|        |        |       |         | 05  | 79.7  | 18 123.0 | 31 173.8 | 44 225.7      |
|        |        |       |         | 06  | 82.5  | 19 127.3 | 32 177.3 | 45 229.1      |
|        |        |       |         | 07  | 85.4  | 20 131.8 | 33 179.9 | 46 233.6      |
|        |        |       |         | 08  | 88.5  | 21 136.5 | 34 183.5 | 47 241.8      |
|        |        |       |         | 09  | 91.5  | 22 141.3 | 35 186.2 | 48 250.3      |
|        |        |       |         | 10  | 94.8  | 23 146.2 | 36 189.9 | 49 254.1      |
|        |        |       |         | 11  | 97.4  | 24 151.4 | 37 192.8 |               |
|        |        |       |         | 12  | 100.0 | 25 156.7 | 38 196.6 | 99 to default |
?	Entering a value that does not exist is invalid.
?	99 is a setting command only.
– 16 –

PC Control Command referenCe guide
| CP  |     |     | Parameters: |
| --- | --- | --- | ----------- |
Internal Memory / USB Flash Drive Remaining
P1 (Memory type)
| 1 2 | 3 4 5 6 | 7 8 9 | 10   0:  Internal Memory |
| --- | ------- | ----- | ------------------------ |
Read
| C P P1 | ;   |     |   1:  USB Flash Drive |
| ------ | --- | --- | --------------------- |
P2 (Remaining)
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
Answer   0:  Sufficient
| C P P1 | P2 ; |     |   1:  Low |
| ------ | ---- | --- | --------- |
  3:  Not mounted (USB Flash Drive only)
| DD0 Bandscope Display Data Output Control |     |     | Parameters: |
| ----------------------------------------- | --- | --- | ----------- |
P1 (Bandscope display data output control)
| 1 2 | 3 4 5 6 | 7 8 9 | 10   0:  No Output |
| --- | ------- | ----- | ------------------ |
Set
| D D 0 | P1 ; |     |   1:  Output to LAN (High cycle) |
| ----- | ---- | --- | -------------------------------- |
  2:  Output to LAN (Medium cycle)
| 1 2   | 3 4 5 6 | 7 8 9 | 10                              |
| ----- | ------- | ----- | ------------------------------- |
| Read  |         |       |   3:  Output to LAN (Low cycle) |
| D D 0 | ;       |       |                                 |
  4:  Output to COM/USB (AI function linked)
1 2 3 4 5 6 7 8 9 10   5:  Output to COM/USB (AI function not linked)
Answer
| D D 0 | P1 ; |     |     |
| ----- | ---- | --- | --- |
•	 When	“output	to	LAN”	is	set,	the	display	information	is	##DD2
command.
•	 When	“Output	to	COM/USB (AI function linked)” is set, the
output information is DD2 command.
•	 When	“Output	to	COM/USB (AI function not linked)” is set, the
output information is DD4 command including scope mode and
scope range information.
•	 “Output	to	COM/USB (AI function not linked)” can be set only
for communication connectors that do not use the AI function. (If
you attempt to set to a communication connector that uses the
AI function, an error occurs.)
•	 The	AI	function	cannot	be	used	with	the	communication
connector that sets “Output to COM/USB (AI function not
linked)”.
| DD1 Filter Scope Display Data Output Control  |     |     | Parameters: |
| --------------------------------------------- | --- | --- | ----------- |
P1 (Filter scope display data output control)
| 1 2 | 3 4 5 6 | 7 8 9 | 10   0:  No Output |
| --- | ------- | ----- | ------------------ |
Set
| D D 1 | P1 ; |     |   1:  Output to LAN (High cycle) |
| ----- | ---- | --- | -------------------------------- |
  2:  Output to COM/USB (Low cycle)
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
Read
| D D 1 | ;       |       |     |
| ----- | ------- | ----- | --- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10  |
Answer
| D D 1 | P1 ; |     |     |
| ----- | ---- | --- | --- |
– 17 –

PC Control Command referenCe guide
DD2 Bandscope Display Information (AI function linked) (COM/USB Parameters:
output only) P1 (Split number)
1 2 3 4 5 6 ~ 45 46 00 ~ 31
Answer
D D 2 P1 P1 P2 ; P2 (Bandscope Spectrum Display Information (40 digits))
20 spectrum information are each expressed as 2 ASCII digits.
Two digits of the beginning of division No. 00 are spectrum
information of the left side, and two digits of the end of division
No. 31 become the spectrum information of the right side.
When EXPAND (spectrum analysis range enlargement) is
ON, display information in the range enlarged than the range
displayed on the transceiver is output.
Example:
• When the display span is 100 kHz, spectral display
information in the range enlarged to 300 kHz is output.
• When the display span is 200 kHz, spectral display
information in the range enlarged to 400 kHz is output.
The range of value for each spectrum information is from 00h ~
8Ch (hexadecimal numbering).
00h shows the state where the spectrum is extended to the
top (signal strength = 0 dB) and 8Ch shows a state where the
spectrum is not displayed (signal strength = -100 dB).
The respective spectrum information is converted to ASCII code
of the hexadecimal number of from the upper byte digits. For
8Ch, the order becomes “8”, “C”.
• When the AI function is ON and the DD0 command is set to
“Output to COM/USB (AI function linked”, division No. 00 to No.
31 are output in order.
• This command operates only at a baud rate of 115200 bps.
DD3 Filter Scope Display Information (COM/USB output only) Parameters:
P1 (Split number)
1 2 3 4 5 6 ~ 43 44
00 ~ 11
Answer
D D 3 P1 P1 P2 ; P2 (Filter scope display information (38 digits))
19 spectrum information are each expressed as 2 ASCII digits.
Two digits of the beginning of division No. 00 are spectrum
information of the left side, and 7th and 8th digits of division No.
11 become the spectrum information of the right side.
The range of value for each spectrum information is from 00h ~
32h (hexadecimal numbering).
00h shows the state where the spectrum is extended to the
top (signal strength = 0 dB) and 32h shows a state where the
spectrum is not displayed (signal strength = -50 dB).
The respective spectrum information is converted to ASCII code
of the hexadecimal number of from the upper byte digits. For
32h, the order becomes “3”, “2”.
• When the AI function is ON and the DD1 command is set to
“Output to COM/USB”, division No. 00 to No. 11 are output in
order.
• When the transceiver is displaying the Audio scope, display
Information is not output.
• This command operates only at a baud rate of 115200 bps.
– 18 –

PC Control Command referenCe guide
| Bandscope Display Information (AI function not linked, with  |     |     | Parameters: |
| ------------------------------------------------------------ | --- | --- | ----------- |
DD4
| Scope mode and Scope range information) |       |        | P1 (Split number)                   |
| --------------------------------------- | ----- | ------ | ----------------------------------- |
| 1 2                                     | 3 4 5 | 6 7~17 | 18~28   0 ~ 32                      |
| D D 4                                   | P1 P1 | P2 P3  | P4 P2 (Operation mode of Bandscope) |
Answer 1   0: Center mode
29 30
  1: Fixed mode
| P5 ; |     |     |   2: Auto scroll mode |
| ---- | --- | --- | --------------------- |
P3 (Scope range information 1)
| 1 2 | 3 4 5 | 6~45 46 |     |
| --- | ----- | ------- | --- |
In Center mode, the span frequency will notify you.
Answer 2
| D D 4 | P1 P1 | P6 ; |     |
| ----- | ----- | ---- | --- |
In Fixed or Auto scroll mode, the Lower limit frequency of the
scope will notify you.
Unit is Hz, blank digits must be entered as “0”.
P4 (Scope range information 2)
In Center mode, the current center frequency will notify you.
In Fixed or Auto scroll mode, the upper limit frequency of the
scope will notify you.
Unit is Hz, blank digits must be entered as “0”.
P5 (Scope display out of range information)
  0: In range
1: Out of range (“Outside of the measuring range” is displayed
on the scope screen)
P6 (Band scope spectrum display information)
20 spectrum information are each expressed as 2 ASCII digits.
2 digits of the beginning of division No. 01 are Spectrum
information of the lower limit frequency of the scope range, and
two digits of the end of division No. 32 are Spectrum information
of the lower upper frequency of the scope range.
The range of value for each spectrum information is from 00h ~
8Ch (hexadecimal numbering).
00h shows the state where the spectrum is extended to the
top (signal strength = 0 dB) and 8Ch shows a state where the
spectrum is not displayed (signal strength = -100 dB).
The respective spectrum information is converted to ASCII code
of the hexadecimal number of from the upper byte digits. For
8Ch, the order becomes “8”, “C”.
•	 When	the	DD0	command	set	to	“Output	to	COM	/	USB
(AI function linked)”, it is output from division No. 00 to 32
sequentially.
•	 In	the	Center	mode	and	Auto	scroll	mode,	this	command	is	not
output when the EXPAND function is ON.
•	 This	command	operates	only	at	a	baud	rate	of	115200	bps.
| DF ?F Display |     |     | Parameters: |
| ------------- | --- | --- | ----------- |
P1 (State)
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
  0:  Simplex mode
Read
| D F | ;   |     |   1:  During split mode or split frequency operation |
| --- | --- | --- | ---------------------------------------------------- |
P2 (Code)
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
  0:  Plus
| D F P1 | P2 P3 | P3 P3 P3 P3 | P3  |
| ------ | ----- | ----------- | --- |
  1:  Minus
Answer
11 12 13 14 15 16 17 18 19 20 ?	When P1 is 0, P2 also becomes 0.
P3
| P3 P3 P3 | P3 P3 | ;   |     |
| -------- | ----- | --- | --- |
  11 digit frequency in Hz
?	Enter unused digits as “0”.
?	When P1 is set to “0”, all digits are returned as “0”.
DM0 Parameters:
Dimmer
P1 (Dimmer preset number)
| 1 2 | 3 4 5 | 6 7 8 | 9 10   1 ~ 4 |
| --- | ----- | ----- | ------------ |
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
– 19 –

PC Control Command referenCe guide
DM1 Parameters:
Dimmer Adjustment
P1 (Dimmer preset number)
| 1 2 | 3 4 5 | 6 7 8 9 | 10   1 ~ 4  |
| --- | ----- | ------- | ----------- |
Set
| D M 1 | P1 P2 P3 | P3 P3 ; | P2 (Adjusted item) |
| ----- | -------- | ------- | ------------------ |
  0:  Display
| 1 2   | 3 4 5 | 6 7 8 9 | 10                                            |
| ----- | ----- | ------- | --------------------------------------------- |
| Read  |       |         |   1:  LED                                     |
| D M 1 | P1 P2 | ;       | P3 (Dimmer adjustment value (In steps of 5.)) |
  005 ~ 100
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
Answer 999:  Initial value setting (setting command only)
| D M 1 | P1 P2 P3 | P3 P3 ; |     |
| ----- | -------- | ------- | --- |
?	Values that are not in steps of 5 are rounded down.
?	Dimmer adjusted value 000 (back light off) for the screen is
supported by dimmer preset number 4 only.
| DN / UP Microphone UP/DOWN Switch Operation |     |     | Parameters: |
| ------------------------------------------- | --- | --- | ----------- |
P1 (Step Count)
| 1 2 | 3 4 5 | 6 7 8 9 | 10   00 ~ 99  |
| --- | ----- | ------- | ------------- |
Set
| D / U N / P P1 | P1 ; |     |     |
| -------------- | ---- | --- | --- |
•	 If	the	parameter	is	skipped,	the	“DN;”	and	“UP;”	commands	will
adjust by 1 step.
•	 When	setting	the	parameter	from	00	to	99,	the	frequency	is
adjusted by the specified step size.
•	 In	the	memory	channel	mode,	if	you	added	a	parameter,	the
frequency becomes variable, and if you not added a parameter,
the memory channel becomes variable.
•	 When	setting	the	parameter	to	00,	the	command	is	accepted,
but no changes occur.
| DS0 Screen Display State (Basic Screen) |     |     | Parameters: |
| --------------------------------------- | --- | --- | ----------- |
P1
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
  0:  Standard
Set
| D S 0 | P1 ;  |         |   1:  SWL Display Mode |
| ----- | ----- | ------- | ---------------------- |
| 1 2   | 3 4 5 | 6 7 8 9 | 10                     |
Read
| D S 0 | ;     |         |     |
| ----- | ----- | ------- | --- |
| 1 2   | 3 4 5 | 6 7 8 9 | 10  |
Answer
| D S 0                                                    | P1 ; |     |             |
| -------------------------------------------------------- | ---- | --- | ----------- |
| DS1 Screen Display State (Function Configuration Screen) |      |     | Parameters: |
P1
1 2 3 4 5 6 7 8 9 10 3-digit Screen ID (refer to the Screen ID table below)
Read
| D S 1 | ;   |     |     |
| ----- | --- | --- | --- |
•	 Various	operations	via	commands	may	be	limited,	such	as
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
the panel operation of the transceiver, due to the state of the
Answer
| D S 1 | P1 P1 P1 | ;   | function setting screen. |
| ----- | -------- | --- | ------------------------ |
– 20 –

PC Control Command referenCe guide
P1 Screen
000 No Setting Screen
001, 002 Unused
003 AGC Setting Screen
004 AGC Quick Recovery Setting Screen
005 Transmission Voice Input Sound Source Setting Screen
006 Transmission Output Limit Setting Screen
007 Carrier Level Setting Screen
008 VOX Level Setting Screen
009 Transmission Monitor Level Setting Screen
010 Speech Processor Setting Screen
011~014 CW Message Screen
015, 016, 132 CW Communication Screen
017, 133 RTTY Communication Screen
018, 019 RTTY Message Screen
020, 134 PSK Communication Screen
021, 022 PSK Message Screen
023 FM Tone Setting Screen
024 FM CTCSS Setting Screen
025 FM Cross Tone Setting Screen
026 Reception Filter Setting Screen
027 Audio Peak Filter Setting Screen
028 NB1 Level Setting Screen
029 NB2 Level Setting Screen
030 NR1 Level Setting Screen
031 NR2 Level Setting Screen
032 Fixed Mode Scope Range Setting Screen
033, 135 Memory Channel List Screen
034 VFO/ Program Scan Section Setting Screen
035 Program Slow Scan Point Setting Screen
036 Memory Scan Group Setting Screen
037 Voice Message Screen
038~040, 041~043,
045~048, 161~164, File Selection Screen
174, 176, 178~183
044, 177 LOG View Screen
049~127 Unused
128 Reception Equalizer Screen
129 Reception Equalizer Adjustment Screen
130 Transmission Equalizer Screen
131 Transmission Adjustment Screen
136~159 Menu Related Screen
165, 166 Timer Setting Screen
167 Dimmer Setting Screen
168 Linear Amplifier Menu Setting Screen
169~172 KNS Related Screen
173 Frequency Marker List Screen
160, 184~186 USB/File Management Menu Related Screen
– 21 –

PC Control Command referenCe guide
DS2 Parameters:
Screen Display State (Other)
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10   0:  Various edit screen display OFF |
| --- | ------- | ----- | ---------------------------------------- |
Read
| D S 2 | ;   |     |   1:  Frequency is being entered |
| ----- | --- | --- | -------------------------------- |
  2:  Frequency entry log is being displayed
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
Answer   3:  Channel number is being entered
| D S 2 | P1 ; |     |   4:  Character string is being edited |
| ----- | ---- | --- | -------------------------------------- |
  5:  Memory Channel is being registered
•	 During	various	character	string	editing,	various	operations	by
the command may be limited, such as panel operation of the
transceiver during frequency entry, channel number entry, and
memory channel registration.
DS3 Parameters:
End the Function Setting Screen
No parameters are used with this command.
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
Set
•	 The	same	transceiver	behavior	as	when	transceiver	[ESC]	is
| D S 3 | ;   |     |     |
| ----- | --- | --- | --- |
pressed.
| DV  |     |     | Parameters: |
| --- | --- | --- | ----------- |
DATA VOX
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10   0:  OFF |
| --- | ------- | ----- | ------------ |
Set
| D V P1 | ;   |     |   1:  ACC 2 |
| ------ | --- | --- | ----------- |
  2:  USB Audio
| 1 2  | 3 4 5 6 | 7 8 9 | 10        |
| ---- | ------- | ----- | --------- |
| Read |         |       |   3:  LAN |
| D V  | ;       |       |           |
| 1 2  | 3 4 5 6 | 7 8 9 | 10        |
Answer
| D V P1 | ;   |     |             |
| ------ | --- | --- | ----------- |
| EC     |     |     | Parameters: |
VFO A and VFO B Frequency Information Exchange
No parameters are used with this command.
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
Set
| E C | ;   |     |     |
| --- | --- | --- | --- |
Parameters:
EM Emergency Communication Frequency Mode
No parameters are used with this command.
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
Set
E M ; •	 The	transceiver	switches	to	the	Emergency	frequency	after
sending this command.  When using split operation, switching to
Emergency also switches to simplex operation.
•	 This	command	is	not	available	for	E	market	versions	(an	error
occurs).
Parameters:
EQR0 Reception Equalizer
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
  0:  Reception Equalizer OFF
Set
| E Q R | 0 P1    |       |   1:  Reception Equalizer ON |
| ----- | ------- | ----- | ---------------------------- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10                           |
•	 The	setting	command	is	valid	for	the	selected	receive	mode.
Read
| E Q R | 0 ;     |       |     |
| ----- | ------- | ----- | --- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10  |
Answer
| E Q R | 0 P1 ; |     |     |
| ----- | ------ | --- | --- |
– 22 –

PC Control Command referenCe guide
EQR1 Parameters:
Reception Equalizer Effect
P1
| 1 2 3 | 4 5 6 | 7 8 9 | 10   0:  High Boost 1 |
| ----- | ----- | ----- | --------------------- |
Set
| E Q R | 1 P1 ; |     |   1:  High Boost 2 |
| ----- | ------ | --- | ------------------ |
  2:  Formant Pass
| 1 2 3 | 4 5 6 | 7 8 9 | 10                 |
| ----- | ----- | ----- | ------------------ |
| Read  |       |       |   3:  Bass Boost 1 |
| E Q R | 1 ;   |       |   4:  Bass Boost 2 |
  5:  Flat
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
Answer   6:  User 1
| E Q R | 1 P1 ; |     |     |
| ----- | ------ | --- | --- |
  7:  User 2
  8:  User 3
•	 The	setting	command	is	valid	for	the	selected	receive	mode.
•	 Use	the	UR	command	for	equalizing	of	the	chosen	effect.
Parameters:
EQR2 Reception Equalizer Copy
P1 (Copy to)
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
  0:  User 1
Set
| E Q R | 2 P1 ; |     |   1:  User 2 |
| ----- | ------ | --- | ------------ |
  2:  User 3
•	 The	adjustment	contents	in	the	effect	which	are	currently	being
selected are copied first.
Parameters:
EQT0 Transmission Equalizer
P1
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
  0:  Transmission Equalizer OFF
Set
| E Q T | 0 P1 ; |       |   1:  Transmission Equalizer ON |
| ----- | ------ | ----- | ------------------------------- |
| 1 2 3 | 4 5 6  | 7 8 9 | 10                              |
•	 You	cannot	setting	and	reading	while	the	transmission	mode	is
Read
| E Q T | 0 ; |     | CW, FSK, and PSK. |
| ----- | --- | --- | ----------------- |
•	 The	setting	command	is	effective	for	the	selected	transmit
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
mode.
Answer
| E Q T                              | 0 P1 ; |     |             |
| ---------------------------------- | ------ | --- | ----------- |
| EQT1 Transmission Equalizer Effect |        |     | Parameters: |
P1
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
  0:  High Boost 1
Set
| E Q T | 1 P1 ; |     |   1:  High Boost 2 |
| ----- | ------ | --- | ------------------ |
  2:  Formant Pass
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
  3:  Bass Boost 1
Read
| E Q T | 1 ; |     |     |
| ----- | --- | --- | --- |
  4:  Bass Boost 2
| 1 2 3 | 4 5 6 | 7 8 9 | 10   5:  Conventional |
| ----- | ----- | ----- | --------------------- |
Answer   6:  User 1
| E Q T | 1 P1 ; |     |     |
| ----- | ------ | --- | --- |
  7:  User 2
  8:  User 3
•	 You	cannot	setting	and	reading	while	the	transmission	mode	is
CW, FSK, and PSK.
•	 The	setting	command	is	effective	for	the	selected	transmit
mode.
•	 Use	the	UT	command	for	equalizing	of	the	chosen	effect.
Parameters:
EQT2 Transmission Equalizer Copy
P1 (Copy to)
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
  0:  User 1
Set
| E Q T | 2 P1 ; |     |   1:  User 2 |
| ----- | ------ | --- | ------------ |
  2:  User 3
•	 The	adjustment	contents	in	the	effect	which	are	currently	being
selected are copied first.
– 23 –

PC Control Command referenCe guide
EX Menu Setting Parameters:
P1 (Menu type number)
1 2 3 4 5 6 7 8 9 ~ 0: Menu
E X P1 P2 P2 P3 P3 P4 P5 1: Advanced Menu
Set P2 (Category number)
x
00 ~ 99
; ? Entering a non-existing number causes an error to occur.
1 2 3 4 5 6 7 8 9 10 ? Enter any value when using the Advanced Menu.
Read P3 (Item number)
E X P1 P2 P2 P3 P3 ;
00 ~ 99
1 2 3 4 5 6 7 8 9 ~ ? Entering a non-existing number causes an error to occur.
E X P1 P2 P2 P3 P3 P4 P5 ? Entering a number that cannot be set also causes an error to
Answer occur.
x P4 (Configuration classification)
; Space: Normal Configuration
9: Initial value setting (setting command only)
? Response is always a space.
P5 (String of alphanumeric characters for the Menu setting)
Normally a 3-digit number (blank digits must be entered as “0”.)
PF key settings use 4 digits (refer to the PF Key assignment ID
lists).
A power-on message can vary in length from 0 to 15 characters.
Screen saver text can vary in length from 0 to 10 characters.
? Refer to the Menu tables below for the EX Command
Parameter lists.
? Entering a value larger than the size limit causes an error to
occur.)
? When the P4 is set to the initial value, omit this parameter.
– 24 –

PC Control Command referenCe guide
EX Command Parameter Lists
Menu
P5
| P1 P2 | P3 Function              |        |               |             |       |
| ----- | ------------------------ | ------ | ------------- | ----------- | ----- |
|       |                          | 000    | 001 002       | 003 004 005 | 006 ~ |
| 0 00  | 00 Color Display Pattern | Type 1 | Type 2 Type 3 |             |       |
| 0 00  | 01 Function Key Style    | Type 1 | Type 2 Type 3 |             |       |
0 00 02 Font Style (Frequency Display) Font 1 Font 2 Font 3 Font 4 Font 5
| 0 00 | 03 Screen Saver | Off | Type 1 Type 2 | Type 3 Display Off |     |
| ---- | --------------- | --- | ------------- | ------------------ | --- |
Preview (5
0 00 04 Screen Saver Wait Time 5 [min] 15 [min] 30 [min] 60 [min]
[sec])
0 00 05 Screen Saver Message Up to 10 alphanumeric characters
| 0 00 | 06 Power-on Message              |        | Up to 15 alphanumeric characters |     |     |
| ---- | -------------------------------- | ------ | -------------------------------- | --- | --- |
| 0 00 | 07 FM Mode S-Meter Sensitivity   | Normal | High                             |     |     |
| 0 00 | 08 Meter Response Speed (Analog) |        | 1 2                              | 3 4 |     |
Analog  Analog
| 0 00 | 09 Meter Display Pattern | Digital |     |     |     |
| ---- | ------------------------ | ------- | --- | --- | --- |
(White) (Black)
| 0 00 | 10 Meter Display Peak Hold | Off    | On     |     |     |
| ---- | -------------------------- | ------ | ------ | --- | --- |
| 0 00 | 11 S-Meter Scale           | Type 1 | Type 2 |     |     |
| 0 00 | 12 TX Digital Meter        | Off    | On     |     |     |
0 00 13 Long Press Duration of Panel Keys 200 [ms] 300 [ms] 400 [ms] 500 [ms] 600 [ms] 700 [ms] Up to 2000 [ms]
(in steps of 100)
| 0 00 | 14 Touchscreen Tuning | Off | On  |     |     |
| ---- | --------------------- | --- | --- | --- | --- |
0 00 15 PF A: Key Assignment Refer to the list of function allotment numbers for the PF key
0 00 16 PF B: Key Assignment Refer to the list of function allotment numbers for the PF key
0 00 17 PF C: Key Assignment Refer to the list of function allotment numbers for the PF key
0 00 18 External PF 1: Key Assignment Refer to the list of function allotment numbers for the PF key
0 00 19 External PF 2: Key Assignment Refer to the list of function allotment numbers for the PF key
0 00 20 External PF 3: Key Assignment Refer to the list of function allotment numbers for the PF key
0 00 21 External PF 4: Key Assignment Refer to the list of function allotment numbers for the PF key
0 00 22 External PF 5: Key Assignment Refer to the list of function allotment numbers for the PF key
0 00 23 External PF 6: Key Assignment Refer to the list of function allotment numbers for the PF key
0 00 24 External PF 7: Key Assignment Refer to the list of function allotment numbers for the PF key
0 00 25 External PF 8: Key Assignment Refer to the list of function allotment numbers for the PF key
0 00 26 Microphone PF 1: Key Assignment Refer to the list of function allotment numbers for the PF key
0 00 27 Microphone PF 2: Key Assignment Refer to the list of function allotment numbers for the PF key
0 00 28 Microphone PF 3: Key Assignment Refer to the list of function allotment numbers for the PF key
0 00 29 Microphone PF 4: Key Assignment Refer to the list of function allotment numbers for the PF key
0 00 30 Microphone DOWN: Key Assignment Refer to the list of function allotment numbers for the PF key
0 00 31 Microphone UP: Key Assignment Refer to the list of function allotment numbers for the PF key
| 0 00 | 32 Automatic Power Off         | Off | 60 [min] 120 [min] | 180 [min] |          |
| ---- | ------------------------------ | --- | ------------------ | --------- | -------- |
| 0 01 | 00 Beep Volume                 | Off | 1 2                | 3 4 5     | Up to 20 |
| 0 01 | 01 Voice Message Volume (Play) | Off | 1 2                | 3 4 5     | Up to 20 |
Linked with
| 0 01 | 02 Sidetone Volume | Monitor  | Off 1 | 2 3 4 | Up to 20 |
| ---- | ------------------ | -------- | ----- | ----- | -------- |
Control
| 0 01 | 03 Voice Guidance Volume | Off | 1 2 | 3 4 5 | Up to 20 |
| ---- | ------------------------ | --- | --- | ----- | -------- |
| 0 01 | 04 Voice Guidance Speed  |     | 1 2 | 3 4   |          |
User Interface Language (Voice
| 0 01 | 05  | English | Japanese |     |     |
| ---- | --- | ------- | -------- | --- | --- |
Guidance & Messages)
| 0 01 | 06 Automatic Voice Guidance | Off | On  |     |     |
| ---- | --------------------------- | --- | --- | --- | --- |
0 02 00 FFT Scope Averaging (RTTY Decode) 0 1 2 3 4 5 Up to 9
| 0 02 | 01 RX UOS       | Off   | On  |     |     |
| ---- | --------------- | ----- | --- | --- | --- |
| 0 02 | 02 Newline Code | CR+LF | All |     |     |
Blank  Letters
| 0 02 | 03 Diddle                      | Off       | Code Code         |          |     |
| ---- | ------------------------------ | --------- | ----------------- | -------- | --- |
| 0 02 | 04 TX UOS                      | Off       | On                |          |     |
| 0 02 | 05 Automatic Newline Insertion | Off       | On                |          |     |
| 0 02 | 06 FSK Spacing                 | 170 [Hz]  | 200 [Hz] 425 [Hz] | 850 [Hz] |     |
| 0 02 | 07 FSK Keying Polarity         | Off       | On                |          |     |
| 0 02 | 08 FSK Tone Frequency          | 1275 [Hz] | 2125 [Hz]         |          |     |
– 25 –

PC Control Command referenCe guide
Menu
P5
| P1 P2 | P3 Function                         |           |           |           |     |     |     |         |
| ----- | ----------------------------------- | --------- | --------- | --------- | --- | --- | --- | ------- |
|       |                                     | 000       | 001       | 002       | 003 | 004 | 005 | 006 ~   |
| 0 02  | 09 RTTY Tuning Scope                | FFT Scope | X-Y Scope |           |     |     |     |         |
| 0 02  | 10 FFT Scope Averaging (PSK Decode) | 0         | 1         | 2         | 3   | 4   | 5   | Up to 9 |
| 0 02  | 11 PSK AFC Tuning Range             | ±8 [Hz]   | ±15 [Hz]  |           |     |     |     |         |
| 0 02  | 12 PSK Tone Frequency               | 1.0 [kHz] | 1.5 [kHz] | 2.0 [kHz] |     |     |     |         |
| 0 02  | 13 PSK Tuning Scope                 | FFT Scope | Vector    |           |     |     |     |         |
Scope
| 0 02 | 14 CW/RTTY/PSK Log File Format | html | txt   |          |     |     |     |     |
| ---- | ------------------------------ | ---- | ----- | -------- | --- | --- | --- | --- |
|      |                                |      | Time  | Stamp +  |     |     |     |     |
| 0 02 | 15 CW/RTTY/PSK Time Stamp      | Off  |       |          |     |     |     |     |
Stamp Frequency
|      |                                   | Local  | Secondary  |     |     |     |     |     |
| ---- | --------------------------------- | ------ | ---------- | --- | --- | --- | --- | --- |
| 0 02 | 16 Clock (CW/RTTY/PSK Time Stamp) |        |            |     |     |     |     |     |
|      |                                   | Clock  | Clock      |     |     |     |     |     |
Waterfall when Tuning (RTTY/PSK
| 0 02 | 17  | Straight | Follow |     |     |     |     |     |
| ---- | --- | -------- | ------ | --- | --- | --- | --- | --- |
Audio Scope)
Frequency Rounding Off (Multi/
| 0 03 | 00  | Off | On  |     |     |     |     |     |
| ---- | --- | --- | --- | --- | --- | --- | --- | --- |
Channel Control)
SSB Mode Frequency Step Size
| 0 03 | 01  | 0.5 [kHz] | 1 [kHz] | 2.5 [kHz] | 5 [kHz] | 10 [kHz] |     |     |
| ---- | --- | --------- | ------- | --------- | ------- | -------- | --- | --- |
(Multi/Channel Control)
0 03 02 CW/FSK/PSK Mode Frequency Step  0.5 [kHz] 1 [kHz] 2.5 [kHz] 5 [kHz] 10 [kHz]
Size (Multi/Channel Control)
006: 25 [kHz]
|     | FM Mode Frequency Step Size (Multi/ |     |     |     |     |     |     | 007: 30 [kHz] |
| --- | ----------------------------------- | --- | --- | --- | --- | --- | --- | ------------- |
0 03 03 5 [kHz] 6.25 [kHz] 10 [kHz] 12.5 [kHz] 15 [kHz] 20 [kHz]
|     | Channel Control) |     |     |     |     |     |     | 008: 50 [kHz] |
| --- | ---------------- | --- | --- | --- | --- | --- | --- | ------------- |
009: 100 [kHz]
006: 25 [kHz]
AM Mode Frequency Step Size (Multi/
0 03 04 5 [kHz] 6.25 [kHz] 10 [kHz] 12.5 [kHz] 15 [kHz] 20 [kHz] 007: 30 [kHz]
|     | Channel Control) |     |     |     |     |     |     | 008: 50 [kHz] |
| --- | ---------------- | --- | --- | --- | --- | --- | --- | ------------- |
009: 100 [kHz]
9 kHz Step in AM Broadcast Band
| 0 03 | 05  | Off | On  |     |     |     |     |     |
| ---- | --- | --- | --- | --- | --- | --- | --- | --- |
(Multi/Channel Control)
| 0 03 | 06 MHz Step                         | 100 [kHz]  | 500 [kHz]  | 1000 [kHz]  |     |     |     |           |
| ---- | ----------------------------------- | ---------- | ---------- | ----------- | --- | --- | --- | --------- |
| 0 03 | 07 Tuning Control :                 | 250 [Step] | 500 [Step] | 1000 [Step] |     |     |     |           |
| 0 03 | 08 Tuning Speed Control             |            | Off        | 2           | 3   | 4   | 5   | Up to 10  |
| 0 03 | 09 Tuning Speed Control Sensitivity |            | 1          | 2           | 3   | 4   | 5   | Up to 10  |
Tuning
Frequency
| 0 03 | 10 Lock Function                   |      | Control       |            |      |     |     |     |
| ---- | ---------------------------------- | ---- | ------------- | ---------- | ---- | --- | --- | --- |
|      |                                    | Lock | Lock          |            |      |     |     |     |
| 0 03 | 11 Number of Band Memories         | 1    | 3             | 5          |      |     |     |     |
|      |                                    |      | TX            | RX         |      |     |     |     |
|      | Split Frequency Offset by RIT/XIT  |      | Frequency     | Frequency  |      |     |     |     |
| 0 03 | 12                                 | Off  |               |            | Both |     |     |     |
|      | Control                            |      | Offset while  | Offset     |      |     |     |     |
RX while TX
|      |                                   |         | RX Band     | RX/TX  |     |     |     |     |
| ---- | --------------------------------- | ------- | ----------- | ------ | --- | --- | --- | --- |
| 0 03 | 13 Band Direct Keys in Split Mode | RX Band | and Cancel  |        |     |     |     |     |
Band
Split Mode
| 0 04 | 00 Number of Quick Memory Channels | 3 [ch] | 5 [ch] | 10 [ch] |     |     |     |     |
| ---- | ---------------------------------- | ------ | ------ | ------- | --- | --- | --- | --- |
Temporary Change (Memory Channel
| 0 04 | 01 Configurations)   | Off | On  |     |     |     |     |     |
| ---- | -------------------- | --- | --- | --- | --- | --- | --- | --- |
| 0 04 | 02 Program Slow Scan | Off | On  |     |     |     |     |     |
0 04 03 Program Slow Scan Range 100 [Hz] 200 [Hz] 300 [Hz] 400 [Hz] 500 [Hz]
| 0 04 | 04 Scan Hold   | Off      | On       |     |     |     |     |     |
| ---- | -------------- | -------- | -------- | --- | --- | --- | --- | --- |
|      |                | Time-    | Carrier- |     |     |     |     |     |
| 0 04 | 05 Scan Resume |          |          |     |     |     |     |     |
|      |                | operated | operated |     |     |     |     |     |
Paddle
| 0 05 | 00 Paddle Jack Configuration (Front) | Key | Paddle | (Bug Key  |     |     |     |     |
| ---- | ------------------------------------ | --- | ------ | --------- | --- | --- | --- | --- |
Mode)
Paddle
| 0 05 | 01 Key Jack Configuration (Rear) | Key | Paddle | (Bug Key  |     |     |     |     |
| ---- | -------------------------------- | --- | ------ | --------- | --- | --- | --- | --- |
Mode)
| 0 05 | 02 Electronic Keyer Squeeze Mode       | Mode A | Mode B |     |     |     |     |     |
| ---- | -------------------------------------- | ------ | ------ | --- | --- | --- | --- | --- |
| 0 05 | 03 Dot and Dash Reversed Keying        | Off    | On     |     |     |     |     |     |
| 0 05 | 04 Paddle (Microphone Up/Down Keys)    | Off    | On     |     |     |     |     |     |
| 0 05 | 05 CW BFO Sideband                     | USB    | LSB    |     |     |     |     |     |
| 0 05 | 06 Automatic CW TX with Keying in SSB  |        |        |     |     |     |     |     |
|      | Mode                                   | Off    | On     |     |     |     |     |     |
| 0 05 | 07 Carrier Frequency Offset            | Off    | On     |     |     |     |     |     |
– 26 –

PC Control Command referenCe guide
Menu
P5
| P1 P2 | P3 Function |     |         |         |           |
| ----- | ----------- | --- | ------- | ------- | --------- |
|       |             | 000 | 001 002 | 003 004 | 005 006 ~ |
0 05 08 CW Keying Weight Ratio Automatic 2.5 2.6 2.7 2.8 2.9 Up to 4.0
(in steps of 0.1)
| 0 05 | 09 CW Keying Reversed Weight Ratio | Off         | On     |     |     |
| ---- | ---------------------------------- | ----------- | ------ | --- | --- |
| 0 05 | 10 Interrupt Keying                | Off         | On     |     |     |
| 0 05 | 11 CW Message Entry                | Text String | Paddle |     |     |
0 05 12 Contest Number 0001 ~ 9999 (Must be a 4-digit number)
0 05 13 Contest Number Format Off 190 to ANO 190 to ANT 90 to NO 90 to NT
006: Channel 6
0 05 14 Channel Number (Countup Message) Off Channel 1 Channel 2 Channel 3 Channel 4 Channel 5 007: Channel 7
008: Channel 8
| 0 05 | 15 CW Rise Time | 1 [ms] | 2 [ms] 4 [ms] | 6 [ms] |     |
| ---- | --------------- | ------ | ------------- | ------ | --- |
CW/ Voice Message Retransmit
| 0 05 | 16  | 0 [s] | 1 [s] 2 [s] | 3 [s] 4 [s] | 5 [s] Up to 60 [s]  |
| ---- | --- | ----- | ----------- | ----------- | ------------------- |
Interval Time
| 0 06 | 00 Playback Time (Fulltime Recording) | Last 10 [s] |  Last 20 [s] Last 30 [s] |     |     |
| ---- | ------------------------------------- | ----------- | ------------------------ | --- | --- |
| 0 06 | 01 Recording with Squelch             | Off         | On                       |     |     |
0 06 02 Time-out Timer Off 3 [min] 5 [min] 10 [min] 20 [min] 30 [min]
| 0 06 | 03 TX Inhibit                 | Off     | On                |                   |          |
| ---- | ----------------------------- | ------- | ----------------- | ----------------- | -------- |
| 0 06 | 04 Transmit Power Step Size   |         |                   |                   |          |
|      |                               | 1 [W]   | 5 [W]             |                   |          |
| 0 06 | 05 ID Beep                    | Off     | 1 [min] 2 [min]   | 3 [min] 4 [min]   | 5 [min]  |
| 0 06 | 06 TX Filter Low Cut (SSB/AM) |         |                   |                   |          |
|      |                               | 10 [Hz] | 100 [Hz] 200 [Hz] | 300 [Hz] 400 [Hz] | 500 [Hz] |
006: 3500 [Hz]
0 06 07 TX Filter High Cut (SSB/AM) 2500 [Hz] 2600 [Hz] 2700 [Hz] 2800 [Hz] 2900 [Hz] 3000 [Hz]
007: 4000 [Hz]
TX Filter Low Cut (SSB-DATA/AM-
| 0 06 | 08  | 10 [Hz] | 100 [Hz] 200 [Hz] | 300 [Hz] 400 [Hz] | 500 [Hz] |
| ---- | --- | ------- | ----------------- | ----------------- | -------- |
DATA)
|     | TX Filter High Cut (SSB-DATA/AM- |     |     |     | 006: 3500 [Hz] |
| --- | -------------------------------- | --- | --- | --- | -------------- |
0 06 09 2500 [Hz] 2600 [Hz] 2700 [Hz] 2800 [Hz] 2900 [Hz] 3000 [Hz]
|      | DATA)                                  |             |              |               | 007: 4000 [Hz] |
| ---- | -------------------------------------- | ----------- | ------------ | ------------- | -------------- |
| 0 06 | 10 RX Filter Numbers                   | 2           | 3            |               |                |
|      | Filter Control in SSB Mode (High/Low   | High & Low  | Shift &      |               |                |
| 0 06 | 11 and Shift/Width)                    | Cut         | Width        |               |                |
|      | Filter Control in SSB-DATA Mode        | High & Low  | Shift &      |               |                |
| 0 06 | 12 (High/Low and Shift/Width)          | Cut         | Width        |               |                |
| 0 06 | 13 VOX Voice Delay (Microphone)        | Off         | Short Middle | Long          |                |
| 0 06 | 14 VOX Voice Delay (Except Microphone) |             |              |               |                |
|      |                                        | Off         | Short Middle | Long          |                |
| 0 06 | 15 Delta Frequency Display             | Off         | On           |               |                |
|      |                                        |             | 19200        | 38400  57600  | 115200         |
| 0 07 | 00 Baud Rate (COM Port)                | 4800 [bps]  | 9600 [bps]   |               |                |
|      |                                        |             | [bps]        | [bps] [bps]   | [bps]          |
0 07 01 Baud Rate (Virtual Standard COM) 9600 [bps] 19200 [bps] 38400  57600  115200
|     |     |     | [bps] | [bps] [bps] |     |
| --- | --- | --- | ----- | ----------- | --- |
0 07 02 Baud Rate (Virtual Enhanced COM) 9600 [bps] 19200 [bps] 38400  57600  115200
|      |                                        |        | [bps]                | [bps] [bps] |              |
| ---- | -------------------------------------- | ------ | -------------------- | ----------- | ------------ |
| 0 07 | 03 Decoded Character Output            | Off    | On                   |             |              |
| 0 07 | 04 Quick Data Transfer                 | Off    | 1 (TX/RX) 1 (Sub RX) | 2           |              |
| 0 07 | 05 Overwrite Location (Quick Data      | VFO    | Quick                |             |              |
|      | Transfer)                              |        | Memory               |             |              |
| 0 07 | 06 USB: Audio Input Level              | 0      | 1 2                  | 3 4         | 5 Up to 100  |
| 0 07 | 07 ACC 2: Audio Input Level            | 0      | 1 2                  | 3 4         | 5 Up to 100  |
| 0 07 | 08 USB: Audio Output Level             | 0      | 1 2                  | 3 4         | 5 Up to 100  |
| 0 07 | 09 ACC 2: Audio Output Level           | 0      | 1 2                  | 3 4         | 5 Up to 100  |
| 0 07 | 10 TX Monitor Level (Rear Connectors)  | Linked | 0                    |             |              |
| 0 07 | 11 Audio Output Type (Rear Connectors) | All    | Received             |             |              |
Audio Only
| 0 08 | 00 Bandscope Display during TX         | Off      | On         |     |            |
| ---- | -------------------------------------- | -------- | ---------- | --- | ---------- |
| 0 08 | 01 TX Audio Waveform Display           | Off      | On         |     |            |
| 0 08 | 02 Bandscope Maximum Hold              | 10 [s]   | Continuous |     |            |
| 0 08 | 03 Waterfall when Tuning (Center Mode) | Straight | Follow     |     |            |
| 0 08 | 04 Waterfall Gradation Level           |          | 1 2        | 3 4 | 5 Up to 10 |
006: 800 [Hz]
0 08 05 Tuning Assist Line (SSB Mode) Off  300 [Hz] 400 [Hz] 500 [Hz] 600 [Hz] 700 [Hz] 007: 1000 [Hz]
008: 1500 [Hz]
009: 2210 [Hz]
|      |                                  | Relative  | Absolute  |     |     |
| ---- | -------------------------------- | --------- | --------- | --- | --- |
| 0 08 | 06 Frequency Scale (Center Mode) |           |           |     |     |
|      |                                  | Frequency | Frequency |     |     |
– 27 –

PC Control Command referenCe guide
Menu
P5
| P1 P2 | P3 Function |         |         |         |       |
| ----- | ----------- | ------- | ------- | ------- | ----- |
|       |             | 000 001 | 002 003 | 004 005 | 006 ~ |
0 08 07 Automatic Correction Step  100 [Hz] 250 [Hz] 500 [Hz] 1000 [Hz]
(Touchscreen Tuning)
Send Message by Function Keys
| 0 09 | 00 (USB Keyboard) | Off On |     |     |     |
| ---- | ----------------- | ------ | --- | --- | --- |
006: Portuguese
007: Portuguese
(Brazilian)
|     |     | English  | English  | French  |     |
| --- | --- | -------- | -------- | ------- | --- |
0 09 01 Keyboard Language (USB Keyboard) Japanese (US) (UK) French (Canadian) German 008: Spanish
009: Spanish
(Latin American)
010: Italian
| 0 09 | 02 Repeat Delay Time (USB Keyboard) | 1   | 2 3 | 4   |          |
| ---- | ----------------------------------- | --- | --- | --- | -------- |
| 0 09 | 03 Repeat Speed (USB Keyboard)      | 1 2 | 3 4 | 5   | Up to 32 |
– 28 –

PC Control Command referenCe guide
Advanced Menu
P5
| P1 P2 | P3 Function |         |         |         |       |
| ----- | ----------- | ------- | ------- | ------- | ----- |
|       |             | 000 001 | 002 003 | 004 005 | 006 ~ |
Drain  Compression
1 00 00 Indication Signal Type (External Meter 1) Automatic TX Power ALC Level  Current (Id) 006: SWR
Voltage (Vd)
(COMP)
Compression
Drain
1 00 01 Indication Signal Type (External Meter 2) Automatic TX Power ALC Level  Current (Id) 006: SWR
Voltage (Vd) (COMP)
Up to 100
1 00 02 Output Level (External Meter 1) 0 [%] 1 [%] 2 [%] 3 [%] 4 [%] 5 [%] [%]
Up to 100
1 00 03 Output Level (External Meter 2) 0 [%] 1 [%] 2 [%] 3 [%] 4 [%] 5 [%] [%]
| 1 00 | 04 Reference Signal Source | Internal External |     |     |     |
| ---- | -------------------------- | ----------------- | --- | --- | --- |
Parameter value of 0000 ~ 1000,
| 1 00 | 05 Reference Oscillator Calibration |     |     |     |     |
| ---- | ----------------------------------- | --- | --- | --- | --- |
corresponding to setting values of -500 ~ +500
| 1 00 | 06 TX Power Down with Transverter Enabled | Off On      |     |     |           |
| ---- | ----------------------------------------- | ----------- | --- | --- | --------- |
| 1 00 | 07 TX Hold After Antenna Tuning           | Off On      |     |     |           |
| 1 00 | 08 Antenna Tuner during RX                | Off On      |     |     |           |
| 1 00 | 09 Antenna Tuner Operation per Band       | Off On      |     |     |           |
| 1 00 | 10 Microphone Gain (FM Mode)              |             |     |     |           |
|      |                                           | 0 1         | 2 3 | 4 5 | Up to 100 |
| 1 00 | 11 PKS Polarity Reverse                   | Off On      |     |     |           |
| 1 00 | 12 TX Inhibit While Busy                  |             |     |     |           |
|      |                                           | Off On      |     |     |           |
| 1 00 | 13 CTCSS Unmute for Internal Speaker      | Mute Unmute |     |     |           |
| 1 00 | 14 PSQ Logic State                        | Low Open    |     |     |           |
1 00 15 PSQ Reverse Condition Off Busy Sql Send Busy-Send Sql-Send
| 1 00 | 16 PSQ/PKS Pin Assignment (COM  | Off On |     |     |     |
| ---- | ------------------------------- | ------ | --- | --- | --- |
Connector)
1 00 17 Virtual Standard COM Port – RTS Flow   CW Keying RTTY  PTT DATA
|     |     | Control | Keying | SEND |     |
| --- | --- | ------- | ------ | ---- | --- |
1 00 18 Virtual Standard COM Port – DTR Off CW Keying RTTY  PTT DATA
|     |     |     | Keying | SEND |     |
| --- | --- | --- | ------ | ---- | --- |
1 00 19 Virtual Enhanced COM Port – RTS Off CW Keying RTTY  PTT DATA
|     |     |     | Keying | SEND |     |
| --- | --- | --- | ------ | ---- | --- |
1 00 20 Virtual Enhanced COM Port - DTR Off CW Keying RTTY  PTT DATA
|      |                                  |                 | Keying | SEND |     |
| ---- | -------------------------------- | --------------- | ------ | ---- | --- |
| 1 00 | 21 External Display              | Off On          |        |      |     |
| 1 00 | 22 Resolution (External Display) | 800x600 848x480 |        |      |     |
1 00 23 Touchscreen Calibration Does not correspond to a command
1 00 24 Software License Agreement Does not correspond to a command
Important Notices concerning Free Open
| 1 00 | 25 Source |     | Does not correspond to a command |     |     |
| ---- | --------- | --- | -------------------------------- | --- | --- |
About Various Software License
| 1 00 | 26 Agreements       |     | Does not correspond to a command |     |     |
| ---- | ------------------- | --- | -------------------------------- | --- | --- |
| 1 —  | 27 Firmware Version |     | Reading command only             |     |     |
?	P2 is any value.
– 29 –

PC Control Command referenCe guide
PF Key Assignment Lists
|                      | Function          | PF Key Allotment ID |      | Function            | PF Key Allotment ID |
| -------------------- | ----------------- | ------------------- | ---- | ------------------- | ------------------- |
|                      |                   | Menus               |      | IF FIL              | 1039                |
|                      | Menu 00-00        |                     | 0000 | LOCK                | 1040                |
|                      | Menu 00-01        |                     | 0001 | LSB/USB             | 1041                |
|                      | t                 |                     | t    | M.IN                | 1042                |
|                      | Menu 09-03        |                     | 0903 | M/V, M>V            | 1043                |
|                      | Advanced Menus    |                     |      | MAX-Po              | 1044                |
| Advanced MENU 0      |                   |                     | 2000 | Message Memory CH 1 | 1045                |
| Advanced MENU 1      |                   |                     | 2001 | Message Memory CH 2 | 1046                |
|                      | t                 |                     | t    | Message Memory CH 3 | 1047                |
| Advanced MENU 27     |                   |                     | 2027 | Message Memory CH 4 | 1048                |
|                      | Various functions |                     |      | Message Memory CH 5 | 1049                |
|                      | A/B, A=B          |                     | 1000 | Message Memory CH 6 | 1050                |
|                      | AGC               |                     | 1001 | Message Memory CH 7 | 1051                |
|                      | AGC OFF           |                     | 1002 | Message Memory CH 8 | 1052                |
|                      | ANT               |                     | 1003 | METER               | 1053                |
|                      | APF               |                     | 1004 | MHz                 | 1054                |
|                      | AT                |                     | 1005 | MONI                | 1055                |
|                      | ATT               |                     | 1006 | Mute (Sub Receiver) | 1056                |
| Band Direct (1.8MHz) |                   |                     | 1007 | NB1                 | 1057                |
| Band Direct (3.5MHz) |                   |                     | 1008 | NB2                 | 1058                |
| Band Direct (7MHz)   |                   |                     | 1009 | NCH                 | 1059                |
| Band Direct (10MHz)  |                   |                     | 1010 | NR                  | 1060                |
| Band Direct (14MHz)  |                   |                     | 1011 | PLAY                | 1061                |
| Band Direct (18MHz)  |                   |                     | 1012 | PRE                 | 1062                |
| Band Direct (21MHz)  |                   |                     | 1013 | PROC                | 1063                |
| Band Direct (24MHz)  |                   |                     | 1014 | Q-M.IN              | 1064                |
| Band Direct (28MHz)  |                   |                     | 1015 | Q-MR                | 1065                |
| Band Direct (50MHz)  |                   |                     | 1016 | REC                 | 1066                |
|                      | BC                |                     | 1017 | RIT                 | 1067                |
|                      | Capture           |                     | 1018 | RX ANT              | 1068                |
|                      | CAR               |                     | 1019 | RX EQ               | 1069                |
|                      | CL                |                     | 1020 | RX Monitor          | 1070                |
Contest Number Decrement 1021 Safe Removal of USB Flash Drive 1071
|                         | CW T.       |     | 1022 | SCAN                | 1072 |
| ----------------------- | ----------- | --- | ---- | ------------------- | ---- |
|                         | CW/CW-R     |     | 1023 | SCP                 | 1073 |
|                         | DATA        |     | 1024 | SEND                | 1074 |
|                         | DATA SEND   |     | 1025 | SPLIT               | 1075 |
|                         | DATA VOX    |     | 1026 | STOP                | 1076 |
|                         | DIMMER      |     | 1027 | SWL                 | 1077 |
| DOWN Key(Microphone)    |             |     | 1028 | TF-SET              | 1078 |
|                         | DRV         |     | 1029 | TX EQ               | 1079 |
|                         | DSP Monitor |     | 1030 | TX TUNE1            | 1080 |
| Emergency Frequency     |             |     | 1031 | TX TUNE2            | 1081 |
|                         | ESC         |     | 1032 | UP Key (Microphone) | 1082 |
| Extended Memory Channel |             |     | 1033 | VOICE1              | 1083 |
|                         | FIL CLR     |     | 1034 | VOICE2              | 1084 |
|                         | FINE        |     | 1035 | VOICE3              | 1085 |
|                         | FM/AM       |     | 1036 | VOX                 | 1086 |
|                         | FSK/PSK     |     | 1037 | XIT                 | 1087 |
|                         | GENE        |     | 1038 | Off                 | 9999 |
– 30 –

PC Control Command referenCe guide
| FA  |     |     | Parameters: |
| --- | --- | --- | ----------- |
VFO A Frequency
P1 (Frequency)
| 1 2 | 3 4 5 | 6 7 8 | 9 10   11 digits in Hz |
| --- | ----- | ----- | ---------------------- |
F A P1 P1 P1 P1 P1 P1 P1 P1 ?	Blank digits must be entered as “0”.
Set
| 11 12 13 | 14 15 16 | 17 18 19 | 20  |
| -------- | -------- | -------- | --- |
•	 The	frequency	set	with	this	command	is	the	frequency	before
| P1 P1 P1 | ;     |       | RIT/XIT is added. |
| -------- | ----- | ----- | ----------------- |
| 1 2      | 3 4 5 | 6 7 8 | 9 10              |
Read
| F A    | ;        |          |      |
| ------ | -------- | -------- | ---- |
| 1 2    | 3 4 5    | 6 7 8    | 9 10 |
| F A P1 | P1 P1 P1 | P1 P1 P1 | P1   |
Answer
| 11 12 13           | 14 15 16 | 17 18 19 | 20          |
| ------------------ | -------- | -------- | ----------- |
| P1 P1 P1           | ;        |          |             |
| FB VFO B Frequency |          |          | Parameters: |
P1 (Frequency)
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
  11 digits in Hz
F B P1 P1 P1 P1 P1 P1 P1 P1 ?	Blank digits must be entered as “0”.
Set
| 11 12 13 | 14 15 16 | 17 18 19 | 20  |
| -------- | -------- | -------- | --- |
•	 The	frequency	set	with	this	command	is	the	frequency	before
| P1 P1 P1 | ;     |       | RIT/XIT is added. |
| -------- | ----- | ----- | ----------------- |
| 1 2      | 3 4 5 | 6 7 8 | 9 10              |
Read
| F B    | ;        |          |      |
| ------ | -------- | -------- | ---- |
| 1 2    | 3 4 5    | 6 7 8    | 9 10 |
| F B P1 | P1 P1 P1 | P1 P1 P1 | P1   |
Answer
| 11 12 13                                 | 14 15 16 | 17 18 19 | 20          |
| ---------------------------------------- | -------- | -------- | ----------- |
| P1 P1 P1                                 | ;        |          |             |
| FC Change the Frequency (Tuning Control) |          |          | Parameters: |
P1 (Direction to change)
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
  0:  Up
Set
| F C P1 | P2 ; |     |   1:  Down |
| ------ | ---- | --- | ---------- |
P2 (Size to change)
  0:  Normal frequency step size
  1:  Double the frequency step size
  2:  5 times the frequency step size
  3:  10 times the frequency step size
  4:  50 times the frequency step size
  5:  100 times the frequency step size
| FL0 Select the Receive Filter |     |     | Parameters: |
| ----------------------------- | --- | --- | ----------- |
P1 (RX filter selection)
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
  0:  A
Set
| F L 0 | P1 ; |     |   1:  B |
| ----- | ---- | --- | ------- |
  2:  C
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
Read ?	You cannot select “C” when the menu [6-10] (RX Filter
| F L 0 | P1 ; |     | Numbers) is set to “2”. |
| ----- | ---- | --- | ----------------------- |
P2 (270 Hz Option)
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
Answer   0:  Not installed
| F L 0 | P1 P2 | ;   |     |
| ----- | ----- | --- | --- |
  1:  Installed
– 31 –

PC Control Command referenCe guide
FL1 Parameters:
Roofing Filter
P1 (RX filter selection)
| 1 2 | 3 4 5 | 6 7 8 9 | 10   0:  A |
| --- | ----- | ------- | ---------- |
Set
| F L 1 | P1 P2 | ;   |   1:  B |
| ----- | ----- | --- | ------- |
  2:  C
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
Read ?	You cannot select “C” when the menu [6-10] (RX Filter
| F L 1 | P1 ; |     | Numbers) is set to “2”. |
| ----- | ---- | --- | ----------------------- |
P2 (Roofing filter selection)
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
Answer   0:  Auto
| F L 1 | P1 P2 P3 | P3 P3 P3 | ;   |
| ----- | -------- | -------- | --- |
  1:  270 Hz
  2:  500 Hz
  3:  2.7 kHz
  4:  6 kHz
  5:  15 kHz
  9:  Initial value setting (setting command only)
?	You cannot set in FM mode (Fixed at 15 kHz).
P3 (Roofing Filter Bandwidth)
  0027 ~ 1500 (in steps of 10 Hz)
?	When P2 is set to Auto, this parameter will tell you the
bandwidth of the chosen roofing filter by the reception circuit.
| FL2 IF Filter Shape |     |     | Parameters: |
| ------------------- | --- | --- | ----------- |
P1 (RX filter selection)
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
  0:  A
Set
| F L 2 | P1 P2 | ;   |   1:  B |
| ----- | ----- | --- | ------- |
  2:  C
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
?	You cannot select “C” when the menu [6-10] (RX Filter
Read
| F L 2 | P1 ; |     | Numbers) is set to “2”. |
| ----- | ---- | --- | ----------------------- |
P2 (IF filter shape selection)
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
  0:  Sharp
Answer
| F L 2 | P1 P2 | ;   |   1:  Medium |
| ----- | ----- | --- | ------------ |
  2:  Soft
  3:  None (FM mode only)
9:  Initial value setting (setting command only)
?	Read only in FM mode.
Parameters:
FL3 AF Filter Type
P1 (RX filter selection)
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
  0:  A
Set
| F L 3 | P1 P2 | ;   |   1:  B |
| ----- | ----- | --- | ------- |
  2:  C
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
Read ?	You cannot selects to “C” when the menu [6-10] (RX Filter
| F L 3 | P1 ; |     | Numbers) is set to “2”. |
| ----- | ---- | --- | ----------------------- |
P2 (AF filter type selection)
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
Answer   0:  Narrow
| F L 3 | P1 P2 | ;   |   1:  Medium |
| ----- | ----- | --- | ------------ |
  2:  Wide
9:  Initial value setting (setting command only)
| FM0 Frequency Marker Function |     |     | Parameters: |
| ----------------------------- | --- | --- | ----------- |
P1
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
  0:  Frequency Marker Display OFF
Set
| F M 0 | P1    |         |   1:  Frequency Marker Display ON |
| ----- | ----- | ------- | --------------------------------- |
| 1 2   | 3 4 5 | 6 7 8 9 | 10                                |
Read
| F M 0 | ;     |         |     |
| ----- | ----- | ------- | --- |
| 1 2   | 3 4 5 | 6 7 8 9 | 10  |
Answer
| F M 0 | P1 ; |     |     |
| ----- | ---- | --- | --- |
– 32 –

PC Control Command referenCe guide
FM1 Parameters:
Frequency Marker List Registration
P1 (Additional frequency to frequency marker list)
| 1 2 | 3 4 5 | 6 7 8 | 9 10   11 digits in Hz |
| --- | ----- | ----- | ---------------------- |
Set 1
| F M 1 | ;     |       | ?	Unused upper digits must be entered as “0”. |
| ----- | ----- | ----- | --------------------------------------------- |
| 1 2   | 3 4 5 | 6 7 8 | 9 10                                          |
•	 Use	the	setting	command	1,	you	can	register	the	current
| F M 1 | P1 P1 P1 | P1 P1 P1 | P1 receiving frequency. |
| ----- | -------- | -------- | ----------------------- |
Set 2
•	 Use	the	setting	command	2,	you	can	register	the	specified
| 11 12 13 | 14 15 16 | 17 18 19 | 20 frequency.  |
| -------- | -------- | -------- | -------------- |
P1 P1 P1 P1 ; •	 You	cannot	be	newly	registered	when	the	total	number	of
registrations has reached 50.
•	 You	cannot	register	already	registered	frequencies.
FM2 Parameters:
Total Number Registered of Frequency Marker List
P1 (Total number)
| 1 2 | 3 4 5 | 6 7 8 | 9 10   00~50 |
| --- | ----- | ----- | ------------ |
Read
| F M 2 | ;     |       |      |
| ----- | ----- | ----- | ---- |
| 1 2   | 3 4 5 | 6 7 8 | 9 10 |
Answer
| F M 2 | P1 P1 | ;   |     |
| ----- | ----- | --- | --- |
Parameters:
FM3 Frequency Marker List Readout
P1 (List number)
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
  01~50
Read
F M 3 P1 P1 ; ?	The list number is not displayed on the transceiver, It is 01,
02, ... in order from the top.
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
P2 (Frequency of the specified list number?
| F M 3 | P1 P1 P2 | P2 P2 P2 | P2   11 digits in Hz |
| ----- | -------- | -------- | -------------------- |
Answer
?	Unused upper digits must be entered as “0”.
| 11 12 13 | 14 15 16 | 17 18 19 | 20  |
| -------- | -------- | -------- | --- |
P2 P2 P2 P2 P2 P2 ; •	 If	the	specified	P1	parameter	is	exceeds	the	total	number
registered, parameter P2 is all 0.
•	 Even	when	the	AI	function	is	ON,	this	command	does	not
automatically respond.
FM4 Parameters:
Frequency Marker List Delete
P1 (List number)
| 1 2 | 3 4 5 | 6 7 8 | 9 10   01~50 |
| --- | ----- | ----- | ------------ |
Set 1
F M 4 ; ?	The list number is not displayed on the transceiver, It is 01,
02, ... in order from the top.
1 2 3 4 5 6 7 8 9 10 P2 (Frequency to be deleted from the list)
Set 2
| F M 4 | P1 P1 | ;   |     |
| ----- | ----- | --- | --- |
  11 digits in Hz
1 2 3 4 5 6 7 8 9 10 ?	Unused upper digits must be entered as “0”.
| F M 4 | P2 P2 P2 | P2 P2 P2 | P2  |
| ----- | -------- | -------- | --- |
•		Use	the	setting	command 1, you can delete all registered
Set 3
| 11 12 13 | 14 15 16 | 17 18 19 | 20 frequencies. |
| -------- | -------- | -------- | --------------- |
•		Use	the	setting	command 2, you can delete a frequency with
| P2 P2 P2 | P2 ; |     |     |
| -------- | ---- | --- | --- |
the specified list number.
•		Use	the	setting	command	3,	you	can	delete only the specified
frequency.  If the specified frequency is not registered in the list,
an error occurs.
| FR Receiver Function (VFO A / VFO B / Memory channel) |     |     | Parameters: |
| ----------------------------------------------------- | --- | --- | ----------- |
P1
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
  0:  VFO A
Set
| F R P1 | ;   |     |   1:  VFO B |
| ------ | --- | --- | ----------- |
  3:  Memory Channel
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
Read
F R ?; •	 When	using	this	command	to	select	VFO	A	or	VFO	B,	the
selected VFO changes to the simplex mode.
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
•	 When	using	this	command	to	select	Memory	Channel,	it
Answer
F R P1 ; switches to simplex mode or split mode depending on the
recalled channel.
– 33 –

PC Control Command referenCe guide
| FS  |     |     | Parameters: |
| --- | --- | --- | ----------- |
FINE Function
P1 (FINE function setting)
| 1 2 | 3 4 5 6 | 7 8 9 | 10   0:  FINE Function OFF |
| --- | ------- | ----- | -------------------------- |
Set
| F S P1 | ;   |     |   1:  FINE Function ON |
| ------ | --- | --- | ---------------------- |
P2 (RX VFO FINE state)
| 1 2  | 3 4 5 6 | 7 8 9 | 10                      |
| ---- | ------- | ----- | ----------------------- |
| Read |         |       |   0:  FINE Function OFF |
| F S  | ;       |       |   1:  FINE Function ON  |
P3 (TX VFO FINE state)
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
Answer   0:  FINE Function OFF
| F S P2 | P3 ; |     |     |
| ------ | ---- | --- | --- |
  1:  FINE Function ON
| FT Transmitter Function (VFO A / VFO B) |     |     | Parameters: |
| --------------------------------------- | --- | --- | ----------- |
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
  0:  VFO A
Set
| F T P1 | ;   |     |   1:  VFO B |
| ------ | --- | --- | ----------- |
  3:  Memory Channel (Answer only)
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
Read
F T ?; •	 If	you	set	a	different	VFO	for	the	transmitter	function	and
receiver function, become in split mode.
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
•	 In	the	memory	channel	mode,	you	cannot	switch	the	transmitter
Answer
| F T P1              | ;   |     | function by this command. |
| ------------------- | --- | --- | ------------------------- |
| FV Firmware Version |     |     | Parameters:               |
P1
1 2 3 4 5 6 7 8 9 10   Character string of the firmware version.
Read
| F V | ;   |     |     |
| --- | --- | --- | --- |
•	 For	example:	“FV1.00;”	(firmware	version	1.00)
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
Answer
| F V P1 | P1 P1 P1 | ;   |             |
| ------ | -------- | --- | ----------- |
| FW     |          |     | Parameters: |
FM Normal/Narrow
P1 (Read / Response target)
| 1 2 | 3 4 5 6 | 7 8 9 | 10 In the case of simplex |
| --- | ------- | ----- | ------------------------- |
Set
F W P1 P2 ; 0:  Normal / narrow setting information of the frequency display
area on the left side.
1 2 3 4 5 6 7 8 9 10 In case of split (including when using TF-SET)
Read
F W P1 ; 0:  Normal / narrow setting information of the frequency display
area on the left side.
1 2 3 4 5 6 7 8 9 10 1:  Normal / narrow setting information of the frequency display
Answer
| F W P1 | P2 ; |     | area on the right side. |
| ------ | ---- | --- | ----------------------- |
?	Invalid with the setting command. Enter any value.
P2 (Normal / Narrow)
  0:  Normal
  1:  Narrow
•	 This	command	can	be	used	only	in	FM	mode.
| GC  |     |     | Parameters: |
| --- | --- | --- | ----------- |
AGC Time Constant
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10   0:  AGC OFF |
| --- | ------- | ----- | ---------------- |
Set
| G C P1 | ;   |     |   1:  AGC SLOW |
| ------ | --- | --- | -------------- |
  2:  AGC MID
| 1 2  | 3 4 5 6 | 7 8 9 | 10                                        |
| ---- | ------- | ----- | ----------------------------------------- |
| Read |         |       |   3:  AGC FAST                            |
| G C  | ;       |       |   4:  AGC OFF ? ON (Setting command only) |
| 1 2  | 3 4 5 6 | 7 8 9 | 10                                        |
Answer •	 This	command	cannot	be	performed	in	FM	mode.
| G C P1 | ;   |     |     |
| ------ | --- | --- | --- |
•	 Setting	the	AGC	to	AGC	Off	? On will turn the AGC On and will
set the previous AGC state (SLOW/MID/FAST).
– 34 –

PC Control Command referenCe guide
| GT  |     |     | Parameters: |
| --- | --- | --- | ----------- |
AGC Time Constant Preset
P1 (Slow preset value)
| 1 2 | 3 4 5 | 6 7 8 | 9 10   01 ~ 20 |
| --- | ----- | ----- | -------------- |
Set
G T P1 P1 P2 P2 P3 P3 ; 99:  Initial value setting (setting command only)
P2 (Mid preset value)
| 1 2  | 3 4 5 | 6 7 8 | 9 10                                              |
| ---- | ----- | ----- | ------------------------------------------------- |
| Read |       |       |   01 ~ 20                                         |
| G T  | ;     |       | 99:  Initial value setting (setting command only) |
P3 (Fast preset value)
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
Answer   01 ~ 20
| G T P1 | P1 P2 P2 | P3 P3 | ;   |
| ------ | -------- | ----- | --- |
99:  Initial value setting (setting command only)
•	 While	the	AGC	is	OFF,	the	GT	command	can	still	be	set	or	read.
•	 While	in	FM	mode,	the	GT	command	cannot	be	set	or	read.
| ID Transceiver ID Number |     |     | Parameters: |
| ------------------------ | --- | --- | ----------- |
P1
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
  024: TS-890S
Read
| I D | ;     |       |      |
| --- | ----- | ----- | ---- |
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
Answer
| I D P1 | P1 P1 | ;   |             |
| ------ | ----- | --- | ----------- |
| IP0    |       |     | Parameters: |
DHCP
P1 (DHCP ON/OFF)
| 1 2 | 3 4 5 | 6 7 8 | 9 10   0:  DHCP OFF |
| --- | ----- | ----- | ------------------- |
Set
  1:  DHCP ON
| I P 0 | P1 ; |     |     |
| ----- | ---- | --- | --- |
P2 ~ P5 (IP address (each 3-digits number))
| 1 2   | 3 4 5 | 6 7 8 | 9 10                              |
| ----- | ----- | ----- | --------------------------------- |
| Read  |       |       |   001.000.000.000?223.255.255.255 |
| I P 0 | ;     |       |                                   |
If no IP address is acquired when DHCP is turned ON, the IP
1 2 3 4 5 6 7 8 9 10 address is replaced with hyphens: ---.---.---.---.
| I P 0 | P1 P2 P2 | P2 P3 P3 | P3  |
| ----- | -------- | -------- | --- |
•	 When	DHCP	is	ON,	the	IP	address	acquired	automatically	is
Answer output as a response. When DHCP is OFF, the set fixed IP
| 11 12 13 | 14 15 16 | 17 18 19 | 20  |
| -------- | -------- | -------- | --- |
address is output as a response.
| P4 P4 P4 | P5 P5 P5 | ;   |     |
| -------- | -------- | --- | --- |
– 35 –

PC Control Command referenCe guide
| IP1 |     |     | Parameters: |
| --- | --- | --- | ----------- |
IP Address (Manual Configuration)
P1 ~ P4 (IP address (each 3-digits number))
| 1 2 | 3 4 5 | 6 7 8 | 9 10   001.000.000.000 ~ 223.255.255.255 |
| --- | ----- | ----- | ---------------------------------------- |
I P 1 P1 P1 P1 P2 P2 P2 P3 P5 ~ P8 (Subnet Mask address (each 3-digits number))
  000.000.000.000 ~ 255.255.255.252
| 11 12 | 13 14 15 | 16 17 18 | 19 20 |
| ----- | -------- | -------- | ----- |
P9 ~ P12 (Default Gateway address (each 3-digits number))
P3 P3 P4 P4 P4 P5 P5 P5 P6 P6   001.000.000.000 ~ 223.255.255.255
?	If P9 ~ P12 are not set, they will become all blank.
| 21 22 | 23 24 25 | 26 27 28 | 29 30 |
| ----- | -------- | -------- | ----- |
P13 ~ P16 (Priority DNS Server address (each 3-digits number))
| P6 P7 P7 | P7 P8 P8 | P8 P9 P9 | P9  |
| -------- | -------- | -------- | --- |
  001.000.000.000 ~ 223.255.255.255
31 32 33 34 35 36 37 38 39 40 ?	If P13 ~ P16 are not set, they will become all blank.
Set
P10 P10 P10 P11 P11 P11 P12 P12 P12 P13 P17 ~ P20 (Secondary DNS Server address (each 3-digits
number))
| 41 42 | 43 44 45 | 46 47 48 | 49 50 |
| ----- | -------- | -------- | ----- |
  001.000.000.000 ~ 223.255.255.255
P13 P13 P14 P14 P14 P15 P15 P15 P16 P16 ?	If P17 ~ P20 are not set, they will become all blank.
| 51 52       | 53 54 55    | 56 57 58    | 59 60 |
| ----------- | ----------- | ----------- | ----- |
| P16 P17 P17 | P17 P18 P18 | P18 P19 P19 | P19   |
| 61 62       | 63 64 65    | 66 67 68    | 69 70 |
| P20 P20 P20 | ;           |             |       |
| 1 2         | 3 4 5       | 6 7 8       | 9 10  |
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
| P10 P10 P10     | P11 P11 P11 | P12 P12 P12 | P13         |
| --------------- | ----------- | ----------- | ----------- |
| 41 42           | 43 44 45    | 46 47 48    | 49 50       |
| P13 P13 P14     | P14 P14 P15 | P15 P15 P16 | P16         |
| 51 52           | 53 54 55    | 56 57 58    | 59 60       |
| P16 P17 P17     | P17 P18 P18 | P18 P19 P19 | P19         |
| 61 62           | 63 64 65    | 66 67 68    | 69 70       |
| P20 P20 P20     | ;           |             |             |
| IP2 MAC Address |             |             | Parameters: |
P1 ~ P6 (MAC address)
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
  00 ~ FF
Read
| I P | 2 ;        |          | ?	A ~ F entries must be capitalized. |
| --- | ---------- | -------- | ------------------------------------ |
| 1 2 | 3 4 5      | 6 7 8    | 9 10                                 |
| I P | 2 P1 P1 P2 | P2 P3 P3 | P4                                   |
Answer
| 11 12    | 13 14 15 | 16 17 18 | 19 20 |
| -------- | -------- | -------- | ----- |
| P4 P5 P5 | P6 P6    | ;        |       |
– 36 –

PC Control Command referenCe guide
| IS  |     |     |     | Parameters: |     |     |     |     |
| --- | --- | --- | --- | ----------- | --- | --- | --- | --- |
Receive Filter Shift Frequency
P1
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10 +: Plus direction |     |     |     |     |
| --- | --- | ----- | ------- | -------------------- | --- | --- | --- | --- |
Set
|     | I S P1 | P2 P2 P2 | P2 ; | –: Minus direction |     |     |     |     |
| --- | ------ | -------- | ---- | ------------------ | --- | --- | --- | --- |
?	If the shift frequency is 0 Hz, You can use either +, –, and
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10  | space. |     |     |     |
| --- | --- | ----- | ------- | --- | ------ | --- | --- | --- |
Read
|     | I S | ;   |     | P2  |     |     |     |     |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
Shift Frequency (4 digits in Hz)
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10  |     |     |     |     |
| --- | --- | ----- | ------- | --- | --- | --- | --- | --- |
Answer ?	For the settable shift frequency, refer to the table below.
|     | I S P1 | P2 P2 P2 | P2 ; |     |     |     |     |     |
| --- | ------ | -------- | ---- | --- | --- | --- | --- | --- |
If other shift frequency is specified, it is corrected to the
settable shift frequency.
?	Entering a value of 9999 results in the initial value being
entered. (P1 can be use either +, –, and space)
|     |     |     |     | Shift frequency range for SSB (Hz) |         |         | Shift frequency range for CW (Hz) |         |
| --- | --- | --- | --- | ---------------------------------- | ------- | ------- | --------------------------------- | ------- |
|     |     |     |     |                                    | 50~2500 | 50 STEP | –800~800                          | 10 STEP |
| KS  |     |     |     | Parameters:                        |         |         |                                   |         |
Keying Speed
P1
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10   004 ~ 060 |     |     |     |     |
| --- | --- | ----- | ------- | -------------- | --- | --- | --- | --- |
Set
|     | K S P1 | P1 P1 | ;       |     |     |     |     |     |
| --- | ------ | ----- | ------- | --- | --- | --- | --- | --- |
|     | 1 2    | 3 4 5 | 6 7 8 9 | 10  |     |     |     |     |
Read
|     | K S | ;     |         |     |     |     |     |     |
| --- | --- | ----- | ------- | --- | --- | --- | --- | --- |
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10  |     |     |     |     |
Answer
|     | K S P1 | P1 P1 | ;   |             |     |     |     |     |
| --- | ------ | ----- | --- | ----------- | --- | --- | --- | --- |
| KY  |        |       |     | Parameters: |     |     |     |     |
CW Keying
P1 (Keying string buffer state)
|     | 1 2 | 3 4 ~ | x   |     |     |     |     |     |
| --- | --- | ----- | --- | --- | --- | --- | --- | --- |
   For Setting 1, always enter a space or “2”.
Set 1
K Y P1 P2 ;    For Setting 2, entering 0 will cause Setting 1 to stop.  An error
  will occur if any value other than 0 is entered.
1 2 3 4 5 6 7 8 9 10    In response command, outputs the following value.
Set 2
|     | K Y P1 | ;   |     |     |     |     |     |     |
| --- | ------ | --- | --- | --- | --- | --- | --- | --- |
  0:  Character buffer space
|     | 1 2 | 3 4 5 | 6 7 8 9 | 10   1:  No character buffer space |     |     |     |     |
| --- | --- | ----- | ------- | ---------------------------------- | --- | --- | --- | --- |
Read P2 (Enter a character string for keying (1 to 24 characters))
|     | K Y | ;   |     |     |     |     |     |     |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
     The characters listed in the following table can be entered.
|        | 1 2    | 3 4 5 | 6 7 8 9 | 10  |         |        |     |       |
| ------ | ------ | ----- | ------- | --- | ------- | ------ | --- | ----- |
| Answer |        |       |         |     | A B     | C D E  | F G | H I J |
|        | K Y P1 | ;     |         |     |         |        |     |       |
|        |        |       |         |     | K L     | M N O  | P Q | R S T |
|        |        |       |         |     | U V     | W X Y  | Z   |       |
|        |        |       |         |     | a b     | c d e  | f g | h i j |
|        |        |       |         |     | k l     | m n o  | p q | r s t |
|        |        |       |         |     | u v     | w x y  | z   |       |
|        |        |       |         |     | 0 1     | 2 3 4  | 5 6 | 7 8 9 |
|        |        |       |         |     | (space) | ' " (  | ) * | + , – |
|        |        |       |         |     | . /     | : = ?  | @   |       |
Using abbreviations, you can enter the following symbols:
|     |     |     |     |     | Abbreviation | Symbol | Abbreviation | Symbol |
| --- | --- | --- | --- | --- | ------------ | ------ | ------------ | ------ |
|     |     |     |     |     | BT           | [      | SK           | >      |
|     |     |     |     |     | AR           | _      | KN           | ]      |
|     |     |     |     |     | AS           | <      | BK           | \      |
|     |     |     |     |     | HH           | #      | SN           | %      |
•	 When	setting	spaces	in	parameter	P1,	the	parameter	P2	has
a fixed length of 24 bytes.  Characters that are left blank will
be filled with spaces, but these spaces will not be converted to
morse code. Continuously set spaces are keying as a single
space.
•	 When	setting	“2”	in	parameter	P1,	the	parameter	P2	has	a
maximum variable length of 24 bytes. Continuously set spaces
are keying as continuous spaces.
•	 Although	you	can	use	lower-case	letters	as	well	as	upper-
case letters for the P2 parameter, there is no distinction made
between them when sending the morse code.
•	 You	cannot	enter	a	semicolon	(;)	for	the	P2	parameter.
– 37 –

PC Control Command referenCe guide
LA0 Parameters:
Target Band of Linear Amplifier Menu
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10   0:  HF |
| --- | ------- | ----- | ----------- |
Set
| L A 0 | P1 ; |     |   1:  50 MHz |
| ----- | ---- | --- | ------------ |
  2:  70 MHz
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
Read
| L A 0 | ;       |       |     |
| ----- | ------- | ----- | --- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10  |
Answer
| L A 0 | P1 ; |     |     |
| ----- | ---- | --- | --- |
Parameters:
LA1 Linear Amplifier ON/OFF
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
  0:  Linear Amplifier OFF
Set
| L A 1 | P1 ; |     |   1:  Linear Amplifier ON |
| ----- | ---- | --- | ------------------------- |
  9:  Setting initial value (setting command only)
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
Read
| L A 1 | ;       |       |     |
| ----- | ------- | ----- | --- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10  |
Answer
| L A 1 | P1 ; |     |     |
| ----- | ---- | --- | --- |
Parameters:
LA2 Linear Amplifier Transmission Control
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
  0:  Active Low
Set
| L A 2 | P1  |     |   1:  Active High |
| ----- | --- | --- | ----------------- |
  9:  Setting initial value (setting command only)
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
Read
| L A 2 |         |       |     |
| ----- | ------- | ----- | --- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10  |
Answer
| L A 2                                          | P1 ;? |     |             |
| ---------------------------------------------- | ----- | --- | ----------- |
| LA3 Linear Amplifier Transmission Delay ON/OFF |       |     | Parameters: |
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
  0:  Transmission Delay OFF
Set
| L A 3 | P1  |     |   1:  Transmission Delay ON |
| ----- | --- | --- | --------------------------- |
  9:  Setting initial value (setting command only)
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
Read
| L A 3 | ;       |       |     |
| ----- | ------- | ----- | --- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10  |
Answer
| L A 3                                        | P1 ;? |     |             |
| -------------------------------------------- | ----- | --- | ----------- |
| LA4 Linear Amplifier Transmission Delay Time |       |     | Parameters: |
P1 (Operation mode)
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
  0:  CW/FSK/PSK
Set
| L A 4 | P1 P2 P2 |     |   1:  SSB/FM/AM |
| ----- | -------- | --- | --------------- |
P2 (TX delay time)
| 1 2   | 3 4 5 6 | 7 8 9 | 10          |
| ----- | ------- | ----- | ----------- |
| Read  |         |       |   00:  5 ms |
| L A 4 | P1 ;    |       |             |
  01:  10 ms
| 1 2 | 3 4 5 6 | 7 8 9 | 10   02:  15 ms |
| --- | ------- | ----- | --------------- |
Answer   03:  20 ms
| L A 4 | P1 P2 P2 | ;   |     |
| ----- | -------- | --- | --- |
  04:  25 ms
  05:  30 ms
  06:  35 ms
  07:  40 ms
  08:  45 ms (When P1 is SSB/FM/AM)
  09:  50 ms (When P1 is SSB/FM/AM)
  99:  Setting initial value (setting command only)
– 38 –

PC Control Command referenCe guide
LA5 Parameters:
Linear Amplifier Relay Control
P1
| 1 2 | 3 4 5 | 6 7 8 9 | 10   0:  Relay Control OFF |
| --- | ----- | ------- | -------------------------- |
Set
| L A 5 | P1 ; |     |   1:  Relay Control ON |
| ----- | ---- | --- | ---------------------- |
  9:  Setting initial value (setting command only)
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
Read
| L A 5 | ;     |         |     |
| ----- | ----- | ------- | --- |
| 1 2   | 3 4 5 | 6 7 8 9 | 10  |
Answer
| L A 5 | P1 ;? |     |     |
| ----- | ----- | --- | --- |
Parameters:
LA6 Linear Amplifier External ALC Voltage
P1
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
  00:  -1 V
Set
| L A 6 | P1 P1 | ;   |   01:  -2 V |
| ----- | ----- | --- | ----------- |
  02:  -3 V
| 1 2   | 3 4 5 | 6 7 8 9 | 10          |
| ----- | ----- | ------- | ----------- |
| Read  |       |         |   03:  -4 V |
| L A 6 | ;     |         |   04:  -5 V |
  05:  -6 V
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
Answer
  06:  -7 V
| L A 6 | P1 P1 | ;   |     |
| ----- | ----- | --- | --- |
  07:  -8 V
  08:  -9 V
  09:  -10 V
  10:  -11 V
  11:  -12 V
  99:  Setting initial value (setting command only)
| LK Lock |     |     | Parameters: |
| ------- | --- | --- | ----------- |
P1
| 1 2 | 3 4 5 | 6 7 8 9 | 10   0:  Lock OFF |
| --- | ----- | ------- | ----------------- |
Set
| L K P1 | ;     |         |   1:  Lock ON |
| ------ | ----- | ------- | ------------- |
| 1 2    | 3 4 5 | 6 7 8 9 | 10            |
Read
| L K | ;     |         |     |
| --- | ----- | ------- | --- |
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
Answer
| L K P1 | ;   |     |             |
| ------ | --- | --- | ----------- |
| LM     |     |     | Parameters: |
Voice Message Recording
P1 (Recording channel)
| 1 2 | 3 4 5 | 6 7 8 9 | 10   1:  CH 1 |
| --- | ----- | ------- | ------------- |
Set
| L M P1 | P2 ; |     |   2:  CH 2 |
| ------ | ---- | --- | ---------- |
  3:  CH 3
| 1 2  | 3 4 5 | 6 7 8 9 | 10         |
| ---- | ----- | ------- | ---------- |
| Read |       |         |   4:  CH 4 |
| L M  | ;     |         |            |
  5:  CH 5
  6:  CH 6
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
Answer P2 (Operation)
| L M P1 | P2 P3 P3 | P3 ; |     |
| ------ | -------- | ---- | --- |
  0:  Recording ends or stops
  1:  Recording is ready
  2:  Recording starts or while recording
  3:  Delete
P3 (Elapsed time of the sound recording)
  000 ~ 100 (s)
•	 Invalid	when	the	Voice	Message	List	display	is	OFF.	(Use	the
PB0 command to turn the Voice Message List display ON/OFF.)
•	 The	start	of	recording	is	possible	only	when	recording	is	ready.
– 39 –

PC Control Command referenCe guide
| Transmission Output Limiter  (Reading the current setting  |     |     | Parameters: |
| ---------------------------------------------------------- | --- | --- | ----------- |
LP0
| value) |       |         | P1 (Transmission Power Upper Limit) |
| ------ | ----- | ------- | ----------------------------------- |
| 1 2    | 3 4 5 | 6 7 8 9 | 10   005 ~ 100 (W)                  |
Read
| L P 0 | ;   |     |     |
| ----- | --- | --- | --- |
•	 The	upper	power	limit	level	response	is	given,	depending	on	the
1 2 3 4 5 6 7 8 9 10 current transmission frequency and mode.
Answer
| L P 0                                         | P1 P1 P1 | ;   |             |
| --------------------------------------------- | -------- | --- | ----------- |
| LP1 Transmission Output Limiter Configuration |          |     | Parameters: |
P1 (Setting type)
1 2 3 4 5 6 7 8 9 10 0:  Transmission power upper limit setting for SSB mode
Set
L P 1 P1 P2 P2 P3 P3 P3 ; 1:  Transmission power upper limit setting for CW  mode
2:  Transmission power upper limit setting for FSK/PSK mode
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
Read 3:  Transmission power upper limit setting for FM/AM mode
| L P 1 | P1 P2 P2 | ;   |     |
| ----- | -------- | --- | --- |
4:  Transmission power upper limit setting for DATA mode
1 2 3 4 5 6 7 8 9 10 5:  Transmission power upper limit setting during TX tuning
Answer P2 (Frequency Band)
| L P 1 | P1 P2 P2 | P3 P3 P3 | ;   |
| ----- | -------- | -------- | --- |
  00:  1.8 MHz band
  01:  3.5 MHz band
  02:  5 MHz band
  03:  7 MHz band
  04:  10 MHz band
  05:  14 MHz band
  06:  18 MHz band
  07:  21 MHz band
  08:  24 MHz band
  09:  28 MHz band
  10:  50 MHz band
  11:  70 MHz band
P3 (Transmission Power Upper Limit)
  005 ~ 100 (W)
999:  Initial value setting (setting command only)
LP2 Parameters:
Transmission Output Limiter ON/OFF
P1
| 1 2 | 3 4 5 | 6 7 8 9 | 10   0:  Transmission Output Limiter OFF |
| --- | ----- | ------- | ---------------------------------------- |
Set
| L P 2 | P1 ;  |         |   1:  Transmission Output Limiter ON |
| ----- | ----- | ------- | ------------------------------------ |
| 1 2   | 3 4 5 | 6 7 8 9 | 10                                   |
Read
| L P 2 | ;     |         |     |
| ----- | ----- | ------- | --- |
| 1 2   | 3 4 5 | 6 7 8 9 | 10  |
Answer
| L P 2 | P1 ; |     |     |
| ----- | ---- | --- | --- |
– 40 –

PC Control Command referenCe guide
MA0 Parameters:
Memory Channel Configuration
P1 (Channel number )
| 1 2 | 3 4 5 | 6 7 8 | 9 10   000 ~ 119  |
| --- | ----- | ----- | ----------------- |
M A 0 P1 P1 P1 P2 P2 P2 P2 ?	Channels P0 ~ P9 are represented as 100 ~ 109 and
channels E0 ~ E9 are represented as 110 ~ 119.
11 12 13 14 15 16 17 18 19 20 P2 (Frequency information (11 digits in Hz.))
P2 P2 P2 P2 P2 P2 P2 P3 P4 P5 ?	Blank digits must be entered as “0”.
P3 (Mode Information)
| 21 22 23 | 24 25    | 26 27 28 | 29 30                                      |
| -------- | -------- | -------- | ------------------------------------------ |
| Set      |          |          | ?	Refer to the P2 value of the OM command. |
| P6 P6 P7 | P7 P8 P8 | P8 P8 P8 | P8                                         |
P4 (FM Normal/ Narrow information)
  0:  Normal
| 31 32 33 | 34 35 | 36 37 38 | 39 40 ~ |
| -------- | ----- | -------- | ------- |
  1:  Narrow
| P8 P8 P8 | P8 P8 P9 | P10 P11 P12 | P13 |
| -------- | -------- | ----------- | --- |
P5 (FM tone type)
x
  0:  OFF
| P13 ; |     |     |   1:  Tone |
| ----- | --- | --- | ---------- |
  2:  CTCSS
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
  3:  Cross Tone
Read
| M A 0 | P1 P1 P1 | ;   | P6 (Tone frequency) |
| ----- | -------- | --- | ------------------- |
1 2 3 4 5 6 7 8 9 10 ?	Refer to the P1 value of the TN command.
P7 (CTCSS frequency)
| M A 0 | P1 P1 P1 | P2 P2 P2 | P2  |
| ----- | -------- | -------- | --- |
?	Refer to the P1 value of the CN command.
11 12 13 14 15 16 17 18 19 20 P8 (Split transmission frequency information (11 digits))
?	Blank digits must be entered as “0”.
| P2 P2 P2 | P2 P2 P2 | P2 P3 P4 | P5  |
| -------- | -------- | -------- | --- |
P9 (Split Transmission mode information )
| 21 22 23 | 24 25 | 26 27 28 | 29 30 |
| -------- | ----- | -------- | ----- |
?	Refer to the P2 value of the OM command.
Answer
P6 P6 P7 P7 P8 P8 P8 P8 P8 P8 P10 (Split Transmission FM Normal/ Narrow information)
  0:  Normal
| 31 32 33 | 34 35 | 36 37 38 | 39 40 ~ |
| -------- | ----- | -------- | ------- |
  1:  Narrow
| P8 P8 P8 | P8 P8 P9 | P10 P11 P12 | P13 P11 (Split information) |
| -------- | -------- | ----------- | --------------------------- |
  0:  Simplex
x
  1:  Split
P13 ;
P12 (Scan lockout)
  0:  Lockout OFF
  1:  Lockout ON
P13 (Channel name)
  Up to 10 characters
•	 When	setting	the	channel	currently	being	accessed,	the	new
settings are reflected the next time that channel is accessed.
•	 When	the	Programmable	VFO	is	in	the	process	of	being	read,	it
cannot be set.
•	 When	reading	a	blank	channel,	parameters	P2	to	P12	becomes
blank.
•	 When	reading	a	single	memory	channel,	all	parameters	for	Split
Transmission become 0.
•	 When	setting	the	split	memory	channel,	set	the	same	setting
on the transmission side and the reception side for FM normal /
narrow information (P4, P10).
| MA1 Memory Channel (Direct Write) |     |     | Parameters: |
| --------------------------------- | --- | --- | ----------- |
P1 (Frequency information (11 digits in Hz.))
| 1 2   | 3 4 5    | 6 7 8    | 9 10 ?	Blank digits must be entered as “0”. |
| ----- | -------- | -------- | ------------------------------------------- |
| M A 1 | P1 P1 P1 | P1 P1 P1 | P1 P2 (Mode information                     |
Set
?	Refer to the P2 value of the OM command.
| 11 12 13 | 14 15 | 16 17 18 | 19 20 |
| -------- | ----- | -------- | ----- |
P3 (FM Normal/ Narrow information)
| P1 P1 P1 | P1 P2 P3 | ;   |     |
| -------- | -------- | --- | --- |
  0:  Normal
  1:  Narrow
?	In modes other than FM, this parameter is ignored.
•	 The	frequency	1	information	of	the	memory	channel	which	was
appointed when using this command is updated
•	 When	writing	to	an	unregistered	section	specification	memory
channel, the start frequency and the end frequency are
registered as the same frequency.
•	 When	writing	to	the	registered	Programmable	VFO,	if	the
specified frequency is within the registered section, this
command is accepted and stored as the current operation
frequency. The start/end frequency is not rewritten.
•	 When	the	AI	function	is	ON,	a	response	can	consist	of	the	MA0
command.
– 41 –

PC Control Command referenCe guide
MA2 Memory Channel (Channel Name) Parameters:
P1 (Channel number)
1 2 3 4 5 6 7 8 ~ x
000 ~ 119
Set
M A 2 P1 P1 P1 P2 P3 ; ? Channels P0 ~ P9 are represented as 100 ~ 109 and
channels E0 ~ E9 are represented as 110 ~ 119.
P2 (Unused (1 digit))
Always a space
P3 (Name)
Up to 10 characters
• Setting an unassigned channel causes an error.
• When the AI function is ON, a response is provided by the MA0
command.
MA3 Memory Channel (Scan Lockout) Parameters:
P1 (Channel number)
1 2 3 4 5 6 7 8 9 10
000 ~ 119
Set
M A 3 P1 P1 P1 P2 ; ? Channels P0 ~ P9 are represented as 100 ~ 109 and
channels E0 ~ E9 are represented as 110 ~ 119.
P2 (Scan lockout state)
0: Scan Lockout OFF
1: Scan Lockout ON
• Setting an unassigned channel causes an error.
• When the AI function is ON, a response is provided by the MA0
command.
MA4 Memory Channel (Channel Copy) Parameters:
P1 (Original channel number)
1 2 3 4 5 6 7 8 9 10
000 ~ 119
Set
M A 4 P1 P1 P1 P2 P2 P2 ; ? Channels P0 ~ P9 are represented as 100 ~ 109 and
channels E0 ~ E9 are represented as 110 ~ 119.
P2 (Target channel number)
000 ~ 119
? Channels P0 ~ P9 are represented as 100 ~ 109 and
channels E0 ~ E9 are represented as 110 ~ 119.
• If the original channel number is an unassigned channel or
Programmable VFO, it cannot be copied.
MA5 Memory Channel (Channel Deletion) Parameters:
P1 (Channel number)
1 2 3 4 5 6 7 8 9 10
000 ~ 119
Set
M A 5 P1 P1 P1 ; ? Channels P0 ~ P9 are represented as 100 ~ 109 and
channels E0 ~ E9 are represented as 110 ~ 119.
MA6 Programmable VFO End Frequency Parameters:
P1 (Programmable VFO number)
1 2 3 4 5 6 7 8 9 10
100 ~ 109
M A 6 P1 P1 P1 P2 P2 P2 P2 ? Channels P0 ~ P9 are represented as 100 ~ 109.
Set P2 (11 digit end frequency in Hz)
11 12 13 14 15 16 17 18 19 20
? Blank digits must be entered as “0”.
P2 P2 P2 P2 P2 P2 P2 ;
• You cannot set an unassigned channel.
• Use the MA1 or MI command to register a new Programmable
VFO (the start and end frequency are the same).
• When the AI function is ON, a response is provided by the MA0
command.
– 42 –

PC Control Command referenCe guide
MA7 Parameters:
Memory Channel (Temporary Change Frequency)
P1 (Target frequency for read and answer (Read / response only))
1 2 3 4 5 6 7 8 9 10   0:  Frequency on the left side frequency display area
M A 7 P2 P2 P2 P2 P2 P2 P2   1:  Frequency on the right side frequency display area (Split
| Set |     |     |         channel only) |
| --- | --- | --- | --------------------- |
11 12 13 14 15 16 17 18 19 20 P2 (11 digit end frequency in Hz)
| P2 P2 P2 | P2 ; |     |     |
| -------- | ---- | --- | --- |
?	Blank digits must be entered as “0”.
1 2 3 4 5 6 7 8 9 10 ?	Response while calling an unregistered memory channel, all
digits are space.
Read
M A 7 P1 ; •	 This	command	is	used	to	temporarily	change	the	frequency	of
the currently calling (displaying) channel and read the displayed
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
frequency in the memory channel mode.
M A 7 P1 P2 P2 P2 P2 P2 P2 •	 The	frequency	of	this	command	is	the	frequency	before	adding
Answer the RIT/XIT frequency.
| 11 12 13 | 14 15 16 | 17 18 19 | 20  |
| -------- | -------- | -------- | --- |
•	 In	the	Programmable	VFO,	it	can	be	set	the	registered
| P2 P2 P2 | P2 P2 | ;   | frequency range. |
| -------- | ----- | --- | ---------------- |
•	 You	cannot	be	set	to	an	empty	channel.
•	 This	command	can	temporarily	change	the	frequency
regardless of the setting state of the menu [4-01] “Temporary
Change (Memory Channel Configurations)”.
•	 When	the	AI	function	is	ON,	the	response	command	is
outputted when switching from the VFO mode to the memory
channel mode or when switching the memory channel.
ME0 Parameters:
Pop-up Message 1
P1 (3-digit message ID)
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
   Refer to the Message ID table below
Set
| M E 0 | P1 P1 P1 | P2 P3 ; | P2 (Operations on Messages) |
| ----- | -------- | ------- | --------------------------- |
  0:  Functions as the [ESC] key
| 1 2   | 3 4 5 | 6 7 8 9 | 10                              |
| ----- | ----- | ------- | ------------------------------- |
| Read  |       |         |   1:  Functions as the [F1] key |
| M E 0 | ;     |         |   2:  Functions as the [F2] key |
  3:  Functions as the [F3] key
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
Answer
  4:  Functions as the [F4] key
| M E 0 | P1 P1 P1 | ;   |     |
| ----- | -------- | --- | --- |
  5:  Functions as the [F5] key
  6:  Functions as the [F6] key
  7:  Functions as the [F7] key
P3 (Key Operation)
  0:  Functions as a key press
  1:  Functions as a long key press (Valid on screens with
       long pressed key only)
  2:  Functions as a key release (used when releasing [F-REC]
       during the voice message recording screen)
•	 Operation	of	the	F	key	which	is	specified	with	the	setting
command for P2 differs every message. [?;] is not responded
even when pressing the F key to which no function is assigned.
– 43 –

PC Control Command referenCe guide
Message ID Screen
000 No message screen (End of display)
001 Extraordinary communication configuration frequency access screen
002 Transmission output limiter OFF verification screen
003 Equalizer copy verification screen
004 Quick Memory all delete verification screen
005 CW message (paddle) register queue screen
006 CW message registering screen
007 Voice message recording queue screen
008 Voice message recording screen
009 Voice message playback screen
010 Voice message playback transmission screen
011 Audio file playback screen
012 Audio file playback NG screen
013 File deletion verification screen
014 Unused
015 COM connector operational modification screen (normal mode)
016 COM connector operational modification screen (PSQ/PKS mode)
017 Program timer configuration completion screen
018 Clock unestablished screen
019 Unused
020 NTP day and time acquisition success screen
021 NTP day and time acquisition failure screen
022~ 024 Unused
025 Data loading completion screen
026 Data loading completion (restart) screen
027 Loading file NG screen
028 Data loading failure screen
029~ 033 Unused
034 USB flash drive preparation request screen
035 Data retention completion screen
036 Format verification screen
037 Unmount verification screen 1
038 Unmount completion screen
039 Reset run verification screen (Standard)
040 Reset run verification screen (Full)
041 Reset run verification screen (VFO)
042 Reset run verification screen (Memory)
043 Reset run verification screen (Menu)
044 Running the reset screen
045 Processing screen (while all data writing out except NTP acquisition and configuration)
046 Processing screen (while NTP acquisition and configuration data writing out)
047 USB flash drive detection error screen
048 USB flash drive retention failure screen
049 USB flash drive capacity insufficient
050 Program Timer day not yet specified alert warning
051 Program Timer time excess alert warning
052 Program Timer identical time alert warning
053 Unused
057 Format failure screen
058 Operation environmental data change screen
059 File deletion failure screen
– 44 –

PC Control Command referenCe guide
Message ID Screen
060 Unmount failure screen
061 Firmware file transferring screen
062 Firmware file detection error screen
063 Firmware version mismatch data loading error screen
064 Firmware rewrite failure screen
065 Firmware update success screen
066 Unused
067 File access failure screen
068 Display restriction notification screen
069 Unused
070 File save destination change error screen (during audio file recording)
071 File save destination change error screen (during CW communication log recording)
072 File save destination change error screen (during RTTY communication log recording)
073 File save destination change error screen (during PSK communication log recording)
074 Copy item unspecified screen
075 Copy preparation screen
076 Copy standby from PC screen
077 Notification screen (cannot be copied during audio file recording)
078 Notification screen (cannot be copied during CW communication log recording)
079 Notification screen (cannot be copied during RTTY communication log recording)
080 Notification screen (cannot be copied during PSK communication log recording)
081 Notification screen (cannot be copied during KNS log recording)
082 Files all delete verification screen
083 Deletion item not yet specified screen
084 Image file read verification screen
085 Notification screen (cannot be deleted during audio file recording)
086 Notification screen (cannot be deleted during CW communication log recording)
087 Notification screen (cannot be deleted during RTTY communication log recording)
088 Notification screen (cannot be deleted PSK communication log recording)
089 Notification screen (cannot be deleted during KNS log recording)
090 Unmount verification screen 2
091 Copy stop screen due to excess number of files
ME1 Pop-up Message 2 Parameters:
P1 (3-digit message ID)
1 2 3 4 5 6 7 8 9 10
Refer to the Message ID table above
Set
M E 1 P1 P1 P1 P2 P3 ; P2 (Operations on Messages)
0: Functions as the [ESC] key
1 2 3 4 5 6 7 8 9 10
Read 1: Functions as the [F1] key
M E 1 ; 2: Functions as the [F2] key
1 2 3 4 5 6 7 8 9 10 3: Functions as the [F3] key
Answer 4: Functions as the [F4] key
M E 1 P1 P1 P1 ;
5: Functions as the [F5] key
6: Functions as the [F6] key
7: Functions as the [F7] key
P3 (Key Operation)
0: Functions as a key press
1: Functions as a long key press
• Operation of the F key which is specified with the setting
command for P2 differs every message. [?;] is not returned even
when pressing the F key where allocation of the operation is not
done.
• In some situations, the messaged posted using the ME1
command is simultaneously posted with the message from the
ME0 command. In such a case, the ME1 message has priority.
– 45 –

PC Control Command referenCe guide
Message ID Screen
000 No message screen (end of display)
001 Program timer start time approaching screen
002 Program timer recording screen
003 USB bus power error screen
004 Temperature protection screen
005 Frequency unlock screen
006 Transmission protection screen due to high temperature
007 Reference signal input error screen
008 Unused
009 Backup data corruption detection screen
010 ~ 021 DSP error detection screen
022 Unused
023 Hardware error detection screen
024 Display color adjustment screen
025 Timer power off screen
| MF  |     |     | Parameters: |
| --- | --- | --- | ----------- |
Operation Environment Configuration
P1
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
  0:  Configuration A
Set
| M F P1 | ;     |       |   1:  Configuration B |
| ------ | ----- | ----- | --------------------- |
| 1 2 3  | 4 5 6 | 7 8 9 | 10                    |
Read •	 When	changing	environments,	the	transceiver	reboots,	thus
M F ; the AI function turns OFF. As such, the MF command does not
support automatic response.
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
Answer
| M F P1 | ;   |     |     |
| ------ | --- | --- | --- |
Parameters:
MG Microphone Gain
P1
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
  000 ~ 100
Set
| M G P1 | P1 P1 ; |     |     |
| ------ | ------- | --- | --- |
•	 Configure	the	FM	mode	microphone	gain	using	the	Advanced
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
menu. (Refer to the EX command.)
Read
| M G ; |       |       |     |
| ----- | ----- | ----- | --- |
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
Answer
| M G P1               | P1 P1 ; |     |             |
| -------------------- | ------- | --- | ----------- |
| MH MHz Step Function |         |     | Parameters: |
P1
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
  0:  MHz Step Function OFF
Set
| M H P1 | ;     |       |   1:  MHz Step Function ON |
| ------ | ----- | ----- | -------------------------- |
| 1 2 3  | 4 5 6 | 7 8 9 | 10                         |
Read
| M H ; |       |       |     |
| ----- | ----- | ----- | --- |
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
Answer
| M H P1                         | ;   |     |             |
| ------------------------------ | --- | --- | ----------- |
| MI Memory Channel Registration |     |     | Parameters: |
P1 (Channel number)
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
  000 ~ 119
Set
M I P1 P1 P1 ; ?	Channel numbers P00 ~ P09 are represented by 100 ~ 109.
Channel numbers E00 ~ E09 are represented by 110 ~ 119.
•	 In	the	case	where	a	blank	channel	is	called,	registration	of	the
memory channel is not possible.
•	 With	the	Programmable	VFO,	the	start	and	end	frequency	are
stored as the same frequency. The end frequency is set using
the MA6 command.
– 46 –

PC Control Command referenCe guide
| MK  |     |     | Parameters: |
| --- | --- | --- | ----------- |
Mode Key Operation
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10   0:  [LSB/USB] key |
| --- | ------- | ----- | ---------------------- |
Set
| M K P1 | ;   |     |   1:  [CW/CW-R] key |
| ------ | --- | --- | ------------------- |
  2:  [FSK/PSK] key
  3:  [FM/AM] key
  4:  [FSK-R] key
  5:  [PSK-R] key
?	The [FSK-R] key and [PSK-R] key are virtual keys for PC
command control.
•	 This	command	is	to	operate	the	transceiver	when	pressing	each
mode key.
•	 To	read	the	current	mode,	use	the	OM	command.
Parameters:
ML TX Monitor Level
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
  000 ~ 020
Set
| M L P1 | P1 P1 ; |       |     |
| ------ | ------- | ----- | --- |
| 1 2    | 3 4 5 6 | 7 8 9 | 10  |
Read
| M L | ;       |       |     |
| --- | ------- | ----- | --- |
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
Answer
| M L P1 | P1 P1 ; |     |     |
| ------ | ------- | --- | --- |
Parameters:
MN Memory Channel Number
P1 (Channel number)
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
  000 ~ 119
Set
M N P1 P1 P1 ; ?	Channel numbers P00 ~ P09 are represented by 100 ~ 109.
Channel numbers E00 ~ E09 are represented by 110 ~ 119.
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
Read
| M N | ;       |       |     |
| --- | ------- | ----- | --- |
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
Answer
| M N P1         | P1 P1 ; |     |             |
| -------------- | ------- | --- | ----------- |
| MO0 TX Monitor |         |     | Parameters: |
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
  0:  TX Monitor OFF
Set
| M O 0 | P1 ;    |       |   1:  TX Monitor ON |
| ----- | ------- | ----- | ------------------- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10                  |
Read
| M O 0 | ;       |       |     |
| ----- | ------- | ----- | --- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10  |
Answer
| M O 0          | P1 ; |     |             |
| -------------- | ---- | --- | ----------- |
| MO1 RX Monitor |      |     | Parameters: |
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10   0:  RX Monitor OFF |
| --- | ------- | ----- | ----------------------- |
Set
| M O 1 | P1 ;    |       |   1:  RX Monitor ON |
| ----- | ------- | ----- | ------------------- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10                  |
Read
| M O 1 | ;       |       |     |
| ----- | ------- | ----- | --- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10  |
Answer
| M O 1 | P1 ; |     |     |
| ----- | ---- | --- | --- |
– 47 –

PC Control Command referenCe guide
MO2 Parameters:
DSP Monitor
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10   0:  DSP Monitor OFF |
| --- | ------- | ----- | ------------------------ |
Set
| M O 2 | P1 ;    |       |   1:  DSP Monitor ON |
| ----- | ------- | ----- | -------------------- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10                   |
Read
| M O 2 | ;       |       |     |
| ----- | ------- | ----- | --- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10  |
Answer
| M O 2 | P1 ; |     |     |
| ----- | ---- | --- | --- |
Parameters:
MS Transmission Audio Entry Sound Generator Selection
P1 (Transmission means)
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
  0:  SEND/PTT
Set
| M S P1 | P2 P3 ;? |     |   1:  DATA SEND (PF) |
| ------ | -------- | --- | -------------------- |
P2 (Front)
| 1 2    | 3 4 5 6 | 7 8 9 | 10               |
| ------ | ------- | ----- | ---------------- |
| Read   |         |       |   0:  OFF        |
| M S P1 | ?;      |       |   1:  Microphone |
P3 (Rear)
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
Answer
  0:  OFF
| M S P1 | P2 P3 ;? |     |     |
| ------ | -------- | --- | --- |
  1:  ACC 2
  2:  USB Audio
  3:  LAN
•	 P2	and	P3	cannot	be	OFF	at	the	same	time.
•	 When	both	P2	and	P3	are	set	to	“9”	with	the	setting	command,
P1 is set to the initial value.
Parameters:
MT Meter Selection
P1 (Transmission meter setting)
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
0:  PO (Meter Display Pattern:?Analog (White), Analog (Black)
| Set    |     |     | only) |
| ------ | --- | --- | ----- |
| M T P1 | ;   |     |       |
1:  ALC (Meter Display Pattern:?Analog (White), Analog (Black)
| 1 2  | 3 4 5 6 | 7 8 9 | 10 only)  |
| ---- | ------- | ----- | --------- |
| Read |         |       |   2:  SWR |
| M T  | ;       |       |           |
  3:  COMP
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
  4:  ID
Answer
| M T P1 | P2 ; |     |   5:  VD |
| ------ | ---- | --- | -------- |
  6:  TEMP (Meter display pattern:?Digital only)
P2 (Meter display pattern)
  0:  Digital
  1:  Analog (White)
  2:  Analog (Black)
  3:  Mini Digital
?	Even when P2 is set to Digital, Analog (White) or Analog
(Black), it may switch to Mini Digital depending on the display
screen. In this case, parameter P2 is answered as 3 (Mini
Digital).
| MU Mute |     |     | Parameters: |
| ------- | --- | --- | ----------- |
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
  0:  Mute OFF
Set
| M U P1 | ;?      |       |   1:  Mute ON |
| ------ | ------- | ----- | ------------- |
| 1 2    | 3 4 5 6 | 7 8 9 | 10            |
•		Mute	state	is	not	backed	up	by	this	command
Read
| M U ;? |         |       | •		This	command	mutes	for	received	voice	only. |
| ------ | ------- | ----- | ---------------------------------------------- |
| 1 2    | 3 4 5 6 | 7 8 9 | 10                                             |
Answer
| M U P1 | ;?  |     |     |
| ------ | --- | --- | --- |
– 48 –

PC Control Command referenCe guide
| MV  |     |     | Parameters: |
| --- | --- | --- | ----------- |
Memory Channel/ VFO
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10   0:  VFO Mode |
| --- | ------- | ----- | ----------------- |
Set
| M V P1 | ?;      |       |   1:  Memory Channel Mode |
| ------ | ------- | ----- | ------------------------- |
| 1 2    | 3 4 5 6 | 7 8 9 | 10                        |
Read
| M V | ?;      |       |     |
| --- | ------- | ----- | --- |
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
Answer
| M V P1 | ?;  |     |     |
| ------ | --- | --- | --- |
Parameters:
NB1 Noise Blanker 1
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
  0:  NB1 OFF
Set
| N B 1 | P1 ;    |       |   1:  NB1 ON |
| ----- | ------- | ----- | ------------ |
| 1 2   | 3 4 5 6 | 7 8 9 | 10           |
Read
| N B 1 | ;?      |       |     |
| ----- | ------- | ----- | --- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10  |
Answer
| N B 1 | P1 ; |     |     |
| ----- | ---- | --- | --- |
Parameters:
NB2 Noise Blanker 2
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
  0:  NB2 OFF
Set
| N B 2 | P1 ;?   |       |   1:  NB2 ON |
| ----- | ------- | ----- | ------------ |
| 1 2   | 3 4 5 6 | 7 8 9 | 10           |
Read
| N B 2 | ;?      |       |     |
| ----- | ------- | ----- | --- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10  |
Answer
| N B 2                              | P1 ; |     |             |
| ---------------------------------- | ---- | --- | ----------- |
| NBD Noise Blanker 2, type B Depth  |      |     | Parameters: |
P1 (Depth)
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
  001 ~ 020
Set
N B D P1 P1 P1 ; 999:  Initial value setting (setting command only)
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
Read
| N B D | ;       |       |     |
| ----- | ------- | ----- | --- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10  |
Answer
| N B D                    | P1 P1 P1 | ;   |             |
| ------------------------ | -------- | --- | ----------- |
| NBT Noise Blanker 2 Type |          |     | Parameters: |
P1 (Type)
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
  0:  Type A
Set
| N B T | P1 ;    |       |   1:  Type B |
| ----- | ------- | ----- | ------------ |
| 1 2   | 3 4 5 6 | 7 8 9 | 10           |
Read
| N B T | ;       |       |     |
| ----- | ------- | ----- | --- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10  |
Answer
| N B T                             | P1 ; |     |             |
| --------------------------------- | ---- | --- | ----------- |
| NBW Noise Blanker 2, type B Width |      |     | Parameters: |
P1 (Width)
| 1 2 | 3 4 5 6 | 7 8 9 | 10   001 ~ 020 |
| --- | ------- | ----- | -------------- |
Set
N B W P1 P1 P1 ; 999:  Initial value setting (setting command only)
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
Read
| N B W | ;       |       |     |
| ----- | ------- | ----- | --- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10  |
Answer
| N B W | P1 P1 P1 | ;   |     |
| ----- | -------- | --- | --- |
– 49 –

PC Control Command referenCe guide
NL1 Parameters:
Noise Blanker 1 Level
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10   001 ~ 020 |
| --- | ------- | ----- | -------------- |
Set
N L 1 P1 P1 P1 ; 999:  Initial value setting (setting command only)
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
Read
| N L 1 | ;       |       |     |
| ----- | ------- | ----- | --- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10  |
Answer
| N L 1 | P1 P1 P1 | ;   |     |
| ----- | -------- | --- | --- |
Parameters:
NL2 Noise Blanker 2 Level
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
  001 ~ 010
Set
N L 2 P1 P1 P1 ; 999:  Initial value setting (setting command only)
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
Read
| N L 2 | ;       |       |     |
| ----- | ------- | ----- | --- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10  |
Answer
| N L 2 | P1 P1 P1 | ;   |     |
| ----- | -------- | --- | --- |
Parameters:
NR Noise Reduction
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
  0:  NR OFF
Set
| N R P1 | ;   |     |   1:  NR1 ON |
| ------ | --- | --- | ------------ |
  2:  NR2 ON (valid except FM mode)
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
Read
| N R | ;       |       |     |
| --- | ------- | ----- | --- |
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
Answer
| N R P1   | ;   |     |             |
| -------- | --- | --- | ----------- |
| NT Notch |     |     | Parameters: |
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
  0:  Notch OFF
Set
| N T P1 | ;       |       |   1:  Notch ON |
| ------ | ------- | ----- | -------------- |
| 1 2    | 3 4 5 6 | 7 8 9 | 10             |
Read
| N T | ;       |       |     |
| --- | ------- | ----- | --- |
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
Answer
| N T P1             | ;   |     |             |
| ------------------ | --- | --- | ----------- |
| NW Notch Bandwidth |     |     | Parameters: |
P1 (Bandwidth)
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
  0:  Normal
Set
| N W P1 | ;   |     |   1:  Middle |
| ------ | --- | --- | ------------ |
  2:  Wide
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
Read
| N W | ;       |       |     |
| --- | ------- | ----- | --- |
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
Answer
| N W P1 | ;   |     |     |
| ------ | --- | --- | --- |
– 50 –

PC Control Command referenCe guide
OM Parameters:
Operating Mode
P1 (Read / Answer item)
| 1 2 3 | 4 5 6 | 7 8 9 | 10 In simplex mode |
| ----- | ----- | ----- | ------------------ |
Set
O M P1 P2 ; 0:  The operation mode displayed in the frequency display area
on the left side.
1 2 3 4 5 6 7 8 9 10 1:  The operation mode displayed in the frequency display area
Read
on the right side.
| O M P1 | ;     |       |                                      |
| ------ | ----- | ----- | ------------------------------------ |
| 1 2 3  | 4 5 6 | 7 8 9 | 10 In split  mode (including TF-SET) |
Answer
| O M P1 | P2 ; |     |     |
| ------ | ---- | --- | --- |
0:  The operation mode displayed in the frequency display area
on the left side.
1:  The operation mode displayed in the frequency display area
on the right side.
?	This parameter is ignored with the setting command. (Enter
any value)
P2
  0:  Unused
  1:  LSB
  2:  USB
  3:  CW
  4:  FM
  5:  AM
  6:  FSK
  7:  CW-R
  8:  Unused
  9:  FSK-R
  A:  PSK
  B:  PSK-R
  C:  LSB-D
  D:  USB-D
  E:  FM-D
  F:  AM-D

•		The	setting	target	during	reception	is	the	reception	mode.	The
setting target during transmission/TF-SET is the transmission
mode.
| PA Pre-amplifier |     |     | Parameters: |
| ---------------- | --- | --- | ----------- |
P1
| 1 2 3 | 4 5 6 | 7 8 9 | 10   0:  Pre-amplifier OFF |
| ----- | ----- | ----- | -------------------------- |
Set
| P A P1 | ;   |     |   1:  PRE 1 |
| ------ | --- | --- | ----------- |
  2:  PRE 2
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
Read
| P A ; |       |       |     |
| ----- | ----- | ----- | --- |
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
Answer
| P A P1 | ;   |     |     |
| ------ | --- | --- | --- |
PB0 Parameters:
Voice Message List Display
P1
| 1 2 3 | 4 5 6 | 7 8 9 | 10   0:  List Display OFF |
| ----- | ----- | ----- | ------------------------- |
Set
  1:  List Display ON
| P B 0 | P1 ;  |       |     |
| ----- | ----- | ----- | --- |
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
Read
| P B 0 | ;     |       |     |
| ----- | ----- | ----- | --- |
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
Answer
| P B 0 | P1 ; |     |     |
| ----- | ---- | --- | --- |
– 51 –

PC Control Command referenCe guide
PB1 Parameters:
Voice Message Playback, etc.
P1 (Message channel)
| 1 2 | 3 4 5 | 6 7 8 9 | 10   1:  CH 1 |
| --- | ----- | ------- | ------------- |
Set
| P B 1 | P1 P2 | ;   |   2:  CH 2 |
| ----- | ----- | --- | ---------- |
  3:  CH 3
| 1 2   | 3 4 5 | 6 7 8 9 | 10         |
| ----- | ----- | ------- | ---------- |
| Read  |       |         |   4:  CH 4 |
| P B 1 | ;     |         |   5:  CH 5 |
  6:  CH 6
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
Answer  P2 (Operation)
| P B 1 | P1 P2 P3 | P3 P3 ; |     |
| ----- | -------- | ------- | --- |
  0:  Stop
  1:  Begin Playback
  2:  Pause/ Unpause
  3:  Fast Forward/ End Fast Forward
  4:  Rewind/ End Rewind
  5:  Begin Transmission Playback
  6:  Repeat Wait (response only)
P3 (Playback elapsed time in seconds)
  000 ~ 100
?	While stopped, this parameter is "000”.
•	 You	cannot	use	this	command	while	the	Voice	Message	List
display (PB0) is OFF.
•	 You	cannot	set	additional	operations	for	the	P2	parameter
during the rewind and fast forward operations.
| PB2 Voice Message Channel Registration State |     |     | Parameters: |
| -------------------------------------------- | --- | --- | ----------- |
P1 (Message channel)
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
  1:  CH 1
Read
| P B 2 | P1 ; |     |   2:  CH 2 |
| ----- | ---- | --- | ---------- |
  3:  CH 3
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
  4:  CH 4
Answer
| P B 2 | P1 P2 P3 | P3 P3 ; |     |
| ----- | -------- | ------- | --- |
  5:  CH 5
  6:  CH 6
P2 (Registration state)
  0:  Unregistered channel
  1:  Registered channel
P3 (Registered time in seconds)
  000 ~ 100
•	 You	cannot	use	this	command	while	the	Voice	Message	List
display (PB0) is OFF.
•	 The	P3	parameter	becomes	000	for	unregistered	channels.
| PB3 Voice Message Channel Repeat |     |     | Parameters: |
| -------------------------------- | --- | --- | ----------- |
P1 (Playback channel )
| 1 2 | 3 4 5 | 6 7 8 9 | 10   1:  CH 1 |
| --- | ----- | ------- | ------------- |
Set
| P B 3 | P1 P2 | ;   |   2:  CH 2 |
| ----- | ----- | --- | ---------- |
  3:  CH 3
| 1 2   | 3 4 5 | 6 7 8 9 | 10         |
| ----- | ----- | ------- | ---------- |
| Read  |       |         |   4:  CH 4 |
| P B 3 | P1 ;  |         |            |
  5:  CH 5
| 1 2 | 3 4 5 | 6 7 8 9 | 10   6:  CH 6 |
| --- | ----- | ------- | ------------- |
Answer  P2 (Repeat setting state)
| P B 3 | P1 P2 | ;   |     |
| ----- | ----- | --- | --- |
  0:  Repeat OFF
  1:  Repeat ON
•	 You	cannot	use	this	command	while	the	Voice	Message	List
display (PB0) is OFF.
•	 You	cannot	set	unregistered	channels.
– 52 –

PC Control Command referenCe guide
PB4 Parameters:
Voice Message Channel Name
P1 (Playback channel )
| 1 2 | 3 4 5 | 6 ~ x | 9 10   1:  CH 1 |
| --- | ----- | ----- | --------------- |
Set
| P B 4 | P1 P2 | P3 ; |   2:  CH 2 |
| ----- | ----- | ---- | ---------- |
  3:  CH 3
| 1 2   | 3 4 5 | 6 7 8 | 9 10       |
| ----- | ----- | ----- | ---------- |
| Read  |       |       |   4:  CH 4 |
| P B 4 | P1 ;  |       |   5:  CH 5 |
  6:  CH 6
| 1 2 | 3 4 5 | 6 ~ x | 9 10 |
| --- | ----- | ----- | ---- |
Answer  P2
| P B 4 | P1 P2 | P3 ; |     |
| ----- | ----- | ---- | --- |
  Always a space
P3 (Channel name)
  Up to 30 characters
•	 You	cannot	use	this	command	while	the	Voice	Message	List
display (PB0) is OFF.
•	 You	cannot	set	unregistered	channels.
Parameters:
PB5 Voice Message Recording Sound Source
P1
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
  0:  Microphone
Set
| P B 5 | P1 ; |     |   1:  ACC 2 |
| ----- | ---- | --- | ----------- |
  2:  USB Audio
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
  3:  LAN
Read
| P B 5 | ;   |     |     |
| ----- | --- | --- | --- |
•	 You	cannot	use	this	command	while	the	Voice	Message	List
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
display (PB0) is OFF.
Answer
| P B 5                                            | P1 ; |     |             |
| ------------------------------------------------ | ---- | --- | ----------- |
| PB6 Voice Message Recording Total Remaining Time |      |     | Parameters: |
P1 (Remaining time)
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
  000 ~ 100 (sec)
Read
| P B 6 | ;   |     |     |
| ----- | --- | --- | --- |
•	 You	cannot	use	this	command	while	the	Voice	Message	List
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
display (PB0) is OFF.
Answer
| P B 6 | P1 P1 | P1 ; |             |
| ----- | ----- | ---- | ----------- |
| PC    |       |      | Parameters: |
Output Power
P1
| 1 2 | 3 4 5 | 6 7 8 | 9 10   HF/ 50 MHz band |
| --- | ----- | ----- | ---------------------- |
Set
  005 ~ 100:  SSB/ CW/ FM/ FSK/ PSK
| P C P1 | P1 P1 | ;   |     |
| ------ | ----- | --- | --- |
  005 ~ 025:  AM
| 1 2  | 3 4 5 | 6 7 8 | 9 10          |
| ---- | ----- | ----- | ------------- |
| Read |       |       |   70 MHz band |
| P C  | ;     |       |               |
  005 ~ 050:  SSB/ CW/ FM/ FSK/ PSK
  005 ~ 013:  AM
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
Answer
| P C P1 | P1 P1 | ;   |     |
| ------ | ----- | --- | --- |
•	 The	change	step	is	1	W	or	5	W	steps	depending	on	the	Menu
[6 - 04] “Transmit Power Step Size” setting.
•	 If	the	transmission	output	limiter	function	is	ON,	P1	cannot	be
set above the limit value.
•	 If	the	Drive	out	function	is	ON,	set	/	read	for	the	Drive	out	level.
•	 To	set	12.5	W	in	AM	mode	of	70	MHz	band,	P1	is	set	to	“013”.
When reading the 12.5 W state in AM mode of 70 MHz band,
P1 is 013. (E type only)
| PL  |     |     | Parameters: |
| --- | --- | --- | ----------- |
Speech Processor Input/Output Level
P1 (Input level)
| 1 2 | 3 4 5 | 6 7 8 | 9 10   000 (minimum) ~ 100 (maximum) |
| --- | ----- | ----- | ------------------------------------ |
Set
| P L P1 | P1 P1 | P2 P2 P2 | ; P2 (Output level) |
| ------ | ----- | -------- | ------------------- |
  000 (minimum) ~ 100 (maximum)
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
Read
| P L | ;     |       |      |
| --- | ----- | ----- | ---- |
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
Answer
| P L P1 | P1 P1 | P2 P2 P2 | ;   |
| ------ | ----- | -------- | --- |
– 53 –

PC Control Command referenCe guide
PR0 Parameters:
Speech Processor ON/ OFF
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10   0:  Speech Processor OFF |
| --- | ------- | ----- | ----------------------------- |
Set
| P R 0 | P1 ;    |       |   1:  Speech Processor ON |
| ----- | ------- | ----- | ------------------------- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10                        |
Read
| P R 0 | ;       |       |     |
| ----- | ------- | ----- | --- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10  |
Answer
| P R 0 | P1 ; |     |     |
| ----- | ---- | --- | --- |
Parameters:
PR1 Speech Processor Effect Type
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
  0:  Soft
Set
| P R 1 | P1 ;    |       |   1:  Hard |
| ----- | ------- | ----- | ---------- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10         |
Read
| P R 1 | ;       |       |     |
| ----- | ------- | ----- | --- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10  |
Answer
| P R 1 | P1 ; |     |     |
| ----- | ---- | --- | --- |
Parameters:
PS Power ON/ OFF
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
  0:  Power OFF
Set
| P S P1 | ;   |     |   1:  Power ON |
| ------ | --- | --- | -------------- |
  2:  Power Source OFF (end) during processing (response only)
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
  3:  Power Source ON (activate) during processing (response
Read
| P S | ;   |     |        only) |
| --- | --- | --- | ------------ |
  4:  During timer recording preparations (response only)
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
  5:  During timer recording operation (response only)
Answer
P S P1 ;   6:  During timer recording cancellation confirmation display
  (response only)
•	 In	PC	control	by	COM	connection,	when	turning	on	the	power
with this command, it is necessary to send dummy data (eg “;”)
first, wait about 100 ms and send “PS1;”.
•	 When	the	transceiver	is	turned	ON	using	this	command,
regardless of ON / OFF of the AI function, the radio firstly
outputs “PS3;” and then outputs a response command “PS1;” at
the time of completion of activation.
•	 During	timer	recording	preparations,	you	cannot	perform	setting
commands.
•	 During	timer	recording	operation,	you	cannot	perform
commands other than ID, ME and PS.
| PT  |     |     | Parameters: |
| --- | --- | --- | ----------- |
Side Tone/Pitch Frequency
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
  000 ~ 160:  300 Hz to 1100 Hz (in steps of 5 Hz)
Set
| P T P1 | P1 P1 ; |       |     |
| ------ | ------- | ----- | --- |
| 1 2    | 3 4 5 6 | 7 8 9 | 10  |
Read
| P T | ;       |       |     |
| --- | ------- | ----- | --- |
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
Answer
| P T P1 | P1 P1 ; |     |     |
| ------ | ------- | --- | --- |
– 54 –

PC Control Command referenCe guide
| QA  |     |     | Parameters: |
| --- | --- | --- | ----------- |
Quick Memory Channel Information
P1 (Quick Memory Channel Number)
| 1 2 | 3 4 5 | 6 7 8 | 9 10   0 ~ 9   |
| --- | ----- | ----- | -------------- |
Read
Q A P1 ; P2 (Frequency Information on left side VFO (11-digit))
  Unused high-end digits will become 0.
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
?	When no information is available for a parameter, it is
| Q A P1 | P2 P2 P2 | P2 P2 P2 | P2 returned as blank. |
| ------ | -------- | -------- | --------------------- |
11 12 13 14 15 16 17 18 19 20 P3 (Mode Information on left side VFO)
Answer Refer to the P2 value of the OM command.
| P2 P2 P2 | P2 P3 P4 | P4 P4 P4 | P4  |
| -------- | -------- | -------- | --- |
?	When no information is available for a parameter, it is
| 21 22 23 | 24 25 26 | 27 28 29 | 30 returned as blank.) |
| -------- | -------- | -------- | ---------------------- |
P4 (Frequency Information on right side VFO (11-digit))
| P4 P4 P4 | P4 P4 P4 | P5 P6 | ;   |
| -------- | -------- | ----- | --- |
  Unused high-end digits will become 0.
?	When no information is available for a parameter, it is
returned as blank.)
P5 (Mode Information on right side VFO)
Refer to the P2 value of the OM command.
?	When no information is available for a parameter, it is
returned as blank.)
P6 (Simplex Information)
  0:  Simplex
  1:  Split
?	When no information is available for a parameter, it is
returned as blank.)
•	 This command will not automatically respond when using the AI
function.
| QD  |     |     | Parameters: |
| --- | --- | --- | ----------- |
Quick Memory Channel All Delete
No parameters are used with this command.
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
Set
Q D ; •	 When	the	AI	function	is	ON,	a	response	is	output	when	all
deleting the Quick Memory Channel.
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
•	 You	cannot	perform	this	command	when	Quick	Memory	Channel
Answer
| Q D | ;   |     | mode is OFF. |
| --- | --- | --- | ------------ |
| QI  |     |     | Parameters:  |
Writing Quick Memory Channel
No parameters are used with this command.
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
Set
•	 Performs	the	same	function	as	pressing	[Q-M.IN].
| Q I | ;   |     |     |
| --- | --- | --- | --- |
•	 When	the	AI	function	is	ON,	a	response	is	output	when	writing
| 1 2 | 3 4 5 | 6 7 8 | 9 10 to the Quick Memory Channel. |
| --- | ----- | ----- | --------------------------------- |
Answer
| Q I | ;   |     |             |
| --- | --- | --- | ----------- |
| QR  |     |     | Parameters: |
Quick Memory Channel ON/OFF
P1 (State)
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
  0:  Quick Memory Channel OFF
Set
| Q R P1 | P2 ; |     |   1:  Quick Memory Channel ON |
| ------ | ---- | --- | ----------------------------- |
P2 (Channel number)
| 1 2  | 3 4 5 | 6 7 8 | 9 10                                         |
| ---- | ----- | ----- | -------------------------------------------- |
| Read |       |       |   0 ~ 9                                      |
| Q R  | ;     |       | ?	If parameter P1=0, set parameter P2 to 0.  |
?	When selecting Quick Memory Channel  ON but not setting a
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
Answer channel number, this setting is space.
| Q R P1 | P2 ; |     |     |
| ------ | ---- | --- | --- |
•	 When	configuring	a	value	above	the	number	of	Quick Memory
Channel channels set by the menu, an error occurs.
•	 When	specifying	a	blank	channel,	an	error	occurs.
– 55 –

PC Control Command referenCe guide
| QS  |     |     | Parameters: |
| --- | --- | --- | ----------- |
Speaker Mute
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10   0:  Speaker Mute OFF |
| --- | ------- | ----- | ------------------------- |
Set
| Q S P1 | ;   |     |   1:  Speaker Mute ON |
| ------ | --- | --- | --------------------- |
?	Speaker mute state is canceled when power OFF.
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
Read ?	Even when the AI function is ON, this command does not
| Q S | ;       |       | automatically respond. |
| --- | ------- | ----- | ---------------------- |
| 1 2 | 3 4 5 6 | 7 8 9 | 10                     |
Answer
| Q S P1 | ;   |     |     |
| ------ | --- | --- | --- |
Parameters:
RA Attenuator
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
  0:  OFF
Set
| R A P1 | ;   |     |   1:  6 dB |
| ------ | --- | --- | ---------- |
  2:  12 dB
| 1 2  | 3 4 5 6 | 7 8 9 | 10          |
| ---- | ------- | ----- | ----------- |
| Read |         |       |   3:  18 dB |
| R A  | ;       |       |             |
| 1 2  | 3 4 5 6 | 7 8 9 | 10          |
Answer
| R A P1 | ;   |     |     |
| ------ | --- | --- | --- |
Parameters:
RC RIT/XIT Frequency Clear
No parameters are used with this command.
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
Set
•	 Clears	the	RIT/XIT	frequency	regardless	if	the	RIT/XIT	function
| R C | ;   |     |     |
| --- | --- | --- | --- |
is ON or OFF.
RD / RU Parameters:
RIT/XIT Frequency Up/ Down
P1 (Frequency (in Hz), Set 2 command only)
| 1 2 | 3 4 5 6 | 7 8 9 | 10   00000 ~ 09999 |
| --- | ------- | ----- | ------------------ |
Set 1
| R D / U | ;   |     |     |
| ------- | --- | --- | --- |
•	 Use	the	setting	command	1	to	adjust	the	RIT/XIT	frequency	by
| 1 2 | 3 4 5 6 | 7 8 9 | 10 1 step. |
| --- | ------- | ----- | ---------- |
Set 2
R D / U P1 P1 P1 P1 P1 ; •	 The	RU	command	is	used	to	increase	the	frequency	and	the
RD command is used to decrease the frequency.
•	 Use	the	setting	command	2	to	set	a	RIT/XIT	frequency	via
the P1 parameter. Use the RU command to enter a positive
frequency and the RD command to enter a negative frequency.
| RE  |     |     | Parameters: |
| --- | --- | --- | ----------- |
Recording Function
P1 (Operation)
| 1 2 | 3 4 5 6 | 7 8 9 | 10   0:  Recording/Playback stop |
| --- | ------- | ----- | -------------------------------- |
Set
| R E P1 | ;   |     |   1:  Begin manual recording/recording in progress |
| ------ | --- | --- | -------------------------------------------------- |
  2:  Full-time recording storage (setting only)
| 1 2  | 3 4 5 6 | 7 8 9 | 10                                              |
| ---- | ------- | ----- | ----------------------------------------------- |
| Read |         |       |   3:  Begin quick playback/playback in progress |
| R E  | ;       |       |   4:  Pause manual recording/resume recording   |
  5:  Pause quick playback/resume playback
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
Answer   6:  Recording failure (response only)
| R E P1 | P2 P2 P2 | ;   |     |
| ------ | -------- | --- | --- |
  7:  Playback failure (response only)
?	The AI function will not perform an auto response when a
recording or playback failure occurs due to the operation of
the transceiver.
P2 (Playback progression)
  001 ~ 100
?	000 when no playback is in progress.
?	The AI function performs an auto response every second
for the playback progression (Automatic response is not
continuous, response will be a discrete value).
– 56 –

PC Control Command referenCe guide
| RF  |     |     | Parameters: |
| --- | --- | --- | ----------- |
RIT/XIT Frequency
P1 (RIT/XIT frequency direction)
| 1 2 | 3 4 5 | 6 7 8 9 | 10   0:  + direction |
| --- | ----- | ------- | -------------------- |
Read
| R F | ;   |     |   1:  – direction |
| --- | --- | --- | ----------------- |
P2 (RIT/XIT frequency in Hz)
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
Answer   0000 ~ 9999
| R F P1 | P2 P2 P2 | P2 ; |     |
| ------ | -------- | ---- | --- |
Parameters:
RG RF Gain
P1
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
  000 ~ 255
Set
| R G P1 | P1 P1 | ;       |     |
| ------ | ----- | ------- | --- |
| 1 2    | 3 4 5 | 6 7 8 9 | 10  |
Read
| R G | ;     |         |     |
| --- | ----- | ------- | --- |
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
Answer
| R G P1                      | P1 P1 | ;   |             |
| --------------------------- | ----- | --- | ----------- |
| RL1 Noise Reduction 1 Level |       |     | Parameters: |
P1
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
  01 ~ 10
Set
R L 1 P1 P1 ; 99:  Initial value setting (setting command only)
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
Read
| R L 1 | ;     |         |     |
| ----- | ----- | ------- | --- |
| 1 2   | 3 4 5 | 6 7 8 9 | 10  |
Answer
| R L 1                               | P1 P1 ;? |     |             |
| ----------------------------------- | -------- | --- | ----------- |
| RL2 Noise Reduction 2 Time Constant |          |     | Parameters: |
P1
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
  00 (2 ms) ~ 09 (20 ms)
Set
R L 2 P1 P1 ; 99:  Initial value setting (setting command only)
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
Read
| R L 2 | ;     |         |     |
| ----- | ----- | ------- | --- |
| 1 2   | 3 4 5 | 6 7 8 9 | 10  |
Answer
| R L 2    | P1 P1 | ;   |             |
| -------- | ----- | --- | ----------- |
| RM Meter |       |     | Parameters: |
P1 (Meter type)
| 1 2 | 3 4 5 | 6 7 8 9 | 10   1:  ALC |
| --- | ----- | ------- | ------------ |
Set
| R M P1 | P2 ;  |         |   2:  SWR     |
| ------ | ----- | ------- | ------------- |
| 1 2    | 3 4 5 | 6 7 8 9 | 10   3:  COMP |
| Read   |       |         |   4:  ID      |
| R M    | ;     |         |               |
  5:  VD
| 1 2 | 3 4 5 | 6 7 8 9 | 10   6:  TEMP |
| --- | ----- | ------- | ------------- |
Answer P2 (Read setting)
| R M P1 | P3 P3 P3 | P3 ; |     |
| ------ | -------- | ---- | --- |
  0:  Do not read
  1:  Read
?	When turning the power ON, all meters are reset to “do not
read”.
P3 (Meter oscillation)
  0000 ~ 0070
?	This value shows the oscillation (number of dots) of the
transceiver digital meter.
•	 The	meter	value	of	the	meter	type	(multiple	settings	are
possible at the same time) set for read is output with response
command.
•	 You	can	set	the	type	of	meter	to	be	displayed	using	the	MT
command.
•	 The	ALC	meter	value	is	output	during	recording	and	standby
(Even when P2 set to “do not read”).
– 57 –

PC Control Command referenCe guide
| RT  |     |     | Parameters: |
| --- | --- | --- | ----------- |
RIT Function State, RIT Shift
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10   0:  RIT OFF |
| --- | ------- | ----- | ---------------- |
Set
| R T P1 | ;   |     |   1:  RIT ON |
| ------ | --- | --- | ------------ |
  2:  RIT shift (setting command only)
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
Read
| R T | ;       |       |     |
| --- | ------- | ----- | --- |
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
Answer
| R T P1 | ;   |     |     |
| ------ | --- | --- | --- |
Parameters:
RX Receiver Function State
No parameters are used with this command.
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
Set
R X ; •	 A	response	is	output	only	when	the	AI	function	is	ON.
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
Answer
| R X      | ;   |     |             |
| -------- | --- | --- | ----------- |
| SC0 Scan |     |     | Parameters: |
P1 (Scan Operation/ State)
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
  0:  Scan OFF
Set
| S C 0 | P1 ; |     |   1:  Scan ON |
| ----- | ---- | --- | ------------- |
P2 (Slow Scan State)
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
  0:  Outside the Slow Scan frequency range
Read
| S C 0 | ;   |     |     |
| ----- | --- | --- | --- |
  1:  Inside the Slow Scan frequency range
1 2 3 4 5 6 7 8 9 10 ?	Other than Program Scan, it is always “0”.
Answer
| S C 0          | P1 P2 ; |     |             |
| -------------- | ------- | --- | ----------- |
| SC1 Scan Speed |         |     | Parameters: |
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
  1 ~ 9
Set
| S C 1 | P1 ;    |       |     |
| ----- | ------- | ----- | --- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10  |
Read
| S C 1 | ;       |       |     |
| ----- | ------- | ----- | --- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10  |
Answer
| S C 1                     | P1 ; |     |             |
| ------------------------- | ---- | --- | ----------- |
| SC2 Tone Scan/ CTCSS Scan |      |     | Parameters: |
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10   0:  Tone/CTCSS Scan OFF |
| --- | ------- | ----- | ---------------------------- |
Set
| S C 2 | P1 ;    |       |   1:  Tone Scan     |
| ----- | ------- | ----- | ------------------- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10   2:  CTCSS Scan |
Read
| S C 2 | ;   |     |     |
| ----- | --- | --- | --- |
•	 You	can	set	in	FM	mode.
1 2 3 4 5 6 7 8 9 10 •	 The	Tone	function	turns	ON	automatically	when	performing
Tone Scan with this command.
Answer
S C 2 P1 ; •	 The	CTCSS	function	turns	ON	automatically	when	performing
CTCSS Scan with this command.
| SC3  Program Scan/ VFO Scan Selection |     |     | Parameters: |
| ------------------------------------- | --- | --- | ----------- |
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10   0:  Program Scan |
| --- | ------- | ----- | --------------------- |
Set
| S C 3 | P1 ;    |       |   1:  VFO Scan |
| ----- | ------- | ----- | -------------- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10             |
Read
| S C 3 | ;       |       |     |
| ----- | ------- | ----- | --- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10  |
Answer
| S C 3 | P1 ; |     |     |
| ----- | ---- | --- | --- |
– 58 –

PC Control Command referenCe guide
| SD  |     |     | Parameters: |
| --- | --- | --- | ----------- |
Break-in Delay Time
P1
| 1 2 | 3 4 5 | 6 7 8 | 9 10   0000 ~ 1000 (ms) (in steps of 50) |
| --- | ----- | ----- | ---------------------------------------- |
Set
| S D P1 | P1 P1 P1 | ;   |     |
| ------ | -------- | --- | --- |
•	 Enters other than 50 step units are corrected to values in
| 1 2 | 3 4 5 | 6 7 8 | 9 10 increments of 50 steps. |
| --- | ----- | ----- | ---------------------------- |
Read
| S D | ;     |       |      |
| --- | ----- | ----- | ---- |
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
Answer
| S D P1 | P1 P1 P1 | ;   |     |
| ------ | -------- | --- | --- |
Parameters:
SF Set or Read the VFO (Frequency and Mode)
P1 (Target VFO)
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
  0:  VFO A
| S F P1   | P2 P2 P2 | P2 P2 P2 | P2   1:  VFO B |
| -------- | -------- | -------- | -------------- |
| Set      |          |          | P2 (Frequency) |
| 11 12 13 | 14 15 16 | 17 18 19 | 20             |
  11 digits in Hz
?	Enter unused digits as “0”.
| P2 P2 P2 | P2 P3 | ;   |     |
| -------- | ----- | --- | --- |
P2 (Operation mode)
| 1 2    | 3 4 5 | 6 7 8 | 9 10                             |
| ------ | ----- | ----- | -------------------------------- |
| Read   |       |       |   Refer to P2 of the OM command. |
| S F P1 | ;     |       |                                  |
•		The	frequency	handled	by	this	command	is	the	frequency
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
before adding the RIT / XIT frequency.
| S F P1 | P2 P2 P2 | P2 P2 P2 | P2  |
| ------ | -------- | -------- | --- |
•		Transmission	VFO	cannot	be	set	during	transmission.
Answer •		Setting	command	is	not	accepted	during	TF-SET.
| 11 12 13 | 14 15 16 | 17 18 19 | 20  |
| -------- | -------- | -------- | --- |
•		While	the	AI	function	is	ON,	this	command	will	not	automatically
| P2 P2 P2 | P2 P3 | ;   | respond. |
| -------- | ----- | --- | -------- |
– 59 –

PC Control Command referenCe guide
| SH  |     |     | Parameters: |     |     |     |
| --- | --- | --- | ----------- | --- | --- | --- |
Receive Filter High-cut Frequency/ Shift Frequency
P1 (Type)
| 1 2 | 3 4 5 6 | 7 8 9 | 10   0:  Setting value |     |     |     |
| --- | ------- | ----- | ---------------------- | --- | --- | --- |
Set
| S H P1 | P2 P2 P2 | ;   |   1:  Presetting value |     |     |     |
| ------ | -------- | --- | ---------------------- | --- | --- | --- |
P2 (High-cut Frequency ID/ Shift Frequency ID)
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |     |     |     |
| --- | ------- | ----- | --- | --- | --- | --- |
Read
|        |     |     |     | High-cut Freq. (Hz) |     | Shift Freq. (Hz) |
| ------ | --- | --- | --- | ------------------- | --- | ---------------- |
| S H P1 | ;   |     |     |                     |     |                  |
P2
|     |         |       |     | SSB/  AM | FM  | SSB/SSB- CW |
| --- | ------- | ----- | --- | -------- | --- | ----------- |
| 1 2 | 3 4 5 6 | 7 8 9 | 10  | SSB-DATA |     | DATA        |
Answer
| S H P1 | P2 P2 P2 | ;   | 000 | 600 2.0k  | 1000 | 50 -800 |
| ------ | -------- | --- | --- | --------- | ---- | ------- |
|        |          |     | 001 | 700 2.1k  | 1100 |         |
|        |          |     | 002 | 800 2.2k  | 1200 |         |
|        |          |     | 003 | 900 2.3k  | 1300 |         |
|        |          |     | 004 | 1000 2.4k | 1400 |         |
|        |          |     | 005 | 1100 2.5k | 1500 |         |
|        |          |     | 006 | 1200 2.6k | 1600 |         |
|        |          |     | 007 | 1300 2.7k | 1700 |         |
|        |          |     | 008 | 1400 2.8k | 1800 |         |
|        |          |     | 009 | 1500 2.9k | 1900 |         |
|        |          |     | 010 | 1600 3.0k | 2000 |         |
|        |          |     | 011 | 1700 3.5k | 2100 |         |
|        |          |     | 012 | 1800 4.0k | 2200 |         |
|        |          |     | 013 | 1900 5.0k | 2300 |         |
|        |          |     | 014 | 2000      | 2400 |         |
Every 50
step
|     |     |     | 015 | 2100 | 2500 | Every 10  |
| --- | --- | --- | --- | ---- | ---- | --------- |
|     |     |     | 016 | 2200 | 2600 | step      |
|     |     |     | 017 | 2300 | 2700 |           |
|     |     |     | 018 | 2400 | 2800 |           |
|     |     |     | 019 | 2500 | 2900 |           |
|     |     |     | 020 | 2600 | 3000 |           |
|     |     |     | 021 | 2700 | 3400 |           |
|     |     |     | 022 | 2800 | 4000 |           |
|     |     |     | 023 | 2900 | 5000 |           |
|     |     |     | 024 | 3000 |      |           |
|     |     |     | 025 | 3400 |      |           |
|     |     |     | 026 | 4000 |      |           |
|     |     |     | 027 | 5000 |      |           |
|     |     |     | 049 |      |      | 2500      |
160 800
?	An error occurs when entering an ID with no assigned
frequency for the setting command.
?	Entering a value of 999 results in the initial value being
entered.
?	You can set and read the shift frequency even using the IS
command.
– 60 –

PC Control Command referenCe guide
| SL  |     |     |     | Parameters: |     |     |     |     |
| --- | --- | --- | --- | ----------- | --- | --- | --- | --- |
Receive Filter Low-cut Frequency/ Passband Width
P1 (Type)
|     | 1 2 | 3 4 5 6 | 7 8 9 | 10   0:  Setting value |     |     |     |     |
| --- | --- | ------- | ----- | ---------------------- | --- | --- | --- | --- |
Set
|     | S L P1 | P2 P2 ; |     |   1:  Preset value |     |     |     |     |
| --- | ------ | ------- | --- | ------------------ | --- | --- | --- | --- |
P2 (Low-cut Frequency ID/ Passband Width ID)
|     | 1 2 | 3 4 5 6 | 7 8 9 | 10  |     |     |     |     |
| --- | --- | ------- | ----- | --- | --- | --- | --- | --- |
Read
|     |        |     |     |     | Low-cut Frequency (Hz) | Passband Width (Hz) |     |     |
| --- | ------ | --- | --- | --- | ---------------------- | ------------------- | --- | --- |
|     | S L P1 | ;   |     |     |                        |                     |     |     |
|     |        |     |     |     | SSB/                   | SSB/                |     |     |
P2
|        | 1 2    | 3 4 5 6 | 7 8 9 | 10  | SSB- AM | FM SSB-  | CW FSK   | PSK  |
| ------ | ------ | ------- | ----- | --- | ------- | -------- | -------- | ---- |
| Answer |        |         |       |     | DATA    | DATA     |          |      |
|        | S L P1 | P2 P2 ; |       |     |         |          |          |      |
|        |        |         |       | 00  | 0       | 0 0 50   | 50 250   | 50   |
|        |        |         |       | 01  | 50 100  | 50 80    | 80 300   | 80   |
|        |        |         |       | 02  | 100 200 | 100 100  | 100 350  | 100  |
|        |        |         |       | 03  | 200 300 | 200 150  | 150 400  | 150  |
|        |        |         |       | 04  | 300     | 300 200  | 200 450  | 200  |
|        |        |         |       | 05  | 400     | 400 250  | 250 500  | 250  |
|        |        |         |       | 06  | 500     | 500 300  | 300 1000 | 300  |
|        |        |         |       | 07  | 600     | 600 350  | 350 1500 | 350  |
|        |        |         |       | 08  | 700     | 700 400  | 400      | 400  |
|        |        |         |       | 09  | 800     | 800 450  | 450      | 450  |
|        |        |         |       | 10  | 900     | 900 500  | 500      | 500  |
|        |        |         |       | 11  | 1000    | 1000 600 | 600      | 600  |
|        |        |         |       | 12  | 1100    | 700      | 700      | 700  |
|        |        |         |       | 13  | 1200    | 800      | 800      | 800  |
|        |        |         |       | 14  | 1300    | 900      | 900      | 900  |
|        |        |         |       | 15  | 1400    | 1000     | 1000     | 1000 |
|        |        |         |       | 16  | 1500    | 1100     | 1500     | 1200 |
|        |        |         |       | 17  | 1600    | 1200     | 2000     | 1400 |
|        |        |         |       | 18  | 1700    | 1300     | 2500     | 1500 |
|        |        |         |       | 19  | 1800    | 1400     |          | 1600 |
|        |        |         |       | 20  | 1900    | 1500     |          | 1800 |
|        |        |         |       | 21  | 2000    | 1600     |          | 2000 |
|        |        |         |       | 22  |         | 1700     |          | 2200 |
|        |        |         |       | 23  |         | 1800     |          | 2400 |
|        |        |         |       | 24  |         | 1900     |          | 2600 |
|        |        |         |       | 25  |         | 2000     |          | 2800 |
|        |        |         |       | 26  |         | 2100     |          | 3000 |
|        |        |         |       | 27  |         | 2200     |          |      |
|        |        |         |       | 28  |         | 2300     |          |      |
|        |        |         |       | 29  |         | 2400     |          |      |
|        |        |         |       | 30  |         | 2500     |          |      |
|        |        |         |       | 31  |         | 2600     |          |      |
|        |        |         |       | 32  |         | 2700     |          |      |
|        |        |         |       | 33  |         | 2800     |          |      |
|        |        |         |       | 34  |         | 2900     |          |      |
|        |        |         |       | 35  |         | 3000     |          |      |
?	An error occurs when entering an ID with no assigned
frequency for the setting command.
?	Entering a value of 99 results in the initial value being
entered.
Parameters:
SM S-Meter/ Power Meter
P1 (Meter oscillation)
|     | 1 2 | 3 4 5 6 | 7 8 9 | 10  |     |     |     |     |
| --- | --- | ------- | ----- | --- | --- | --- | --- | --- |
  0000 ~ 0070
Read
S M ; ?	This value shows the oscillation (number of dots) of the
transceiver digital meter.
|     | 1 2 | 3 4 5 6 | 7 8 9 | 10  |     |     |     |     |
| --- | --- | ------- | ----- | --- | --- | --- | --- | --- |
?	The SM command reads the S-meter during reception and
| Answer |        |          |     |     | the power meter during transmission.  |     |     |     |
| ------ | ------ | -------- | --- | --- | ------------------------------------- | --- | --- | --- |
|        | S M P1 | P1 P1 P1 | ;   |     |                                       |     |     |     |
– 61 –

PC Control Command referenCe guide
| SP  |     |     | Parameters: |
| --- | --- | --- | ----------- |
Split Operation Frequency Setting
P1 (Split operation frequency setting)
1 2 3 4 5 6 7 8 9 10   0:  Complete the setting/ During no operation
Set 1
| S P P1 | ;   |     |   1:  Start the setting/ During the setting |
| ------ | --- | --- | ------------------------------------------- |
  2:  Cancel the setting (setting command only)
| 1 2    | 3 4 5 | 6 7 8 | 9 10                                                  |
| ------ | ----- | ----- | ----------------------------------------------------- |
| Set 2  |       |       | ?	When using setting 2, set the P1 parameter to “0”.  |
| S P P1 | P2 P3 | ;     |                                                       |
?	The “SPLIT” blinks during this setting.
| 1 2  | 3 4 5 | 6 7 8 | 9 10 P2 (Shift direction) |
| ---- | ----- | ----- | ------------------------- |
| Read |       |       |   0:  + shift             |
| S P  | ;     |       |                           |
  1:  – shift
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
P3 (Shift amount (in kHz))
Answer
| S P P1 | ;   |     |   1 ~ 9 |
| ------ | --- | --- | ------- |
•	 When	performing	setting	2,	split	operating	frequency	sets
automatically.
| SQ  |     |     | Parameters: |
| --- | --- | --- | ----------- |
Squelch Level
P1
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
  000 ~ 255
Set
| S Q P1 | P1 P1 | ;     |      |
| ------ | ----- | ----- | ---- |
| 1 2    | 3 4 5 | 6 7 8 | 9 10 |
Read
| S Q | ;     |       |      |
| --- | ----- | ----- | ---- |
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
Answer
| S Q P1 | P1 P1 | ;   |     |
| ------ | ----- | --- | --- |
Parameters:
SR Reset
P1
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
  1:  Menu reset
Set
| S R P1 | ;   |     |   2:  Memory channel reset |
| ------ | --- | --- | -------------------------- |
  3:  VFO reset
  4:  Standard reset
  5:  Full reset
| SS Program Slow Scan Point Frequency |     |     | Parameters: |
| ------------------------------------ | --- | --- | ----------- |
P1 (Memory channel number for Program Slow Scan)
| 1 2      | 3 4 5    | 6 7 8    | 9 10   0 ~ 9                     |
| -------- | -------- | -------- | -------------------------------- |
| S S P1   | P2 P3 P3 | P3 P3 P3 | P3 P2 (Slow down frequency spot) |
| Set      |          |          |   0 ~ 4                          |
| 11 12 13 | 14 15 16 | 17 18 19 | 20                               |
P3 (Slow down frequency (11 digits in Hz))
| P3 P3 P3 | P3 P3 | ;   |     |
| -------- | ----- | --- | --- |
1 2 3 4 5 6 7 8 9 10 •	 In	the	response	command,	if	no	point	frequency	has	been	set,
| Read   |      |     | parameter P3 is all 0’s. |
| ------ | ---- | --- | ------------------------ |
| S S P1 | P2 ; |     |                          |
•	 In	the	setting	command,	if	parameter	P3	is	set	to	all	0’s,	the
point frequency set for parameter P2 is deleted.
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
•	 Other	than	when	deleting	parameter	P3,	you	cannot	set	a
S S P1 P2 P3 P3 P3 P3 P3 P3 frequency exceeding the section selected channel lower/upper
Answer frequency limits.
| 11 12 13 | 14 15 16 | 17 18 19 | 20  |
| -------- | -------- | -------- | --- |
•	 If	the	specified	P1	parameter	is	an	empty	Memory	channel,	the
| P3 P3 P3 | P3 P3 | ;   | SS command becomes invalid. |
| -------- | ----- | --- | --------------------------- |
– 62 –

PC Control Command referenCe guide
| SU  |     |     | Parameters: |     |     |
| --- | --- | --- | ----------- | --- | --- |
Program Scan Section/ Memory Scan Group
P1 (Selection information type)
| 1 2    | 3 4 5 | 6 7 8       | 9 10   0:  Program Scan section    |     |     |
| ------ | ----- | ----------- | ---------------------------------- | --- | --- |
| S U P1 | P2 P3 | P4 P5 P6 P7 | P8   1:  Memory Scan group section |     |     |
Set
P2 ~ P13 (Selection setting / situation)
| 11 12 | 13 14 15 | 16 17 18 19 | 20  |     |     |
| ----- | -------- | ----------- | --- | --- | --- |
  0:  Unselected
| P9 P10 P11 | P12 P13 | ;   |   1:  Selected |     |     |
| ---------- | ------- | --- | -------------- | --- | --- |
1 2 3 4 5 6 7 8 9 10 When Selecting the Program  When Setting
| Read   |     |     | Parameter |              | the Memory  |
| ------ | --- | --- | --------- | ------------ | ----------- |
| S U P1 | ;   |     |           | Scan Section |             |
Scan Group
|     |       |       | P2 The section set in Channel 0 |     | Group 0 |
| --- | ----- | ----- | ------------------------------- | --- | ------- |
| 1 2 | 3 4 5 | 6 7 8 | 9 10                            |     |         |
S U P1 P2 P3 P4 P5 P6 P7 P8 P3 The section set in Channel 1 Group 1
| Answer     |          |             | P4 The section set in Channel 2  |     | Group 2 |
| ---------- | -------- | ----------- | -------------------------------- | --- | ------- |
| 11 12      | 13 14 15 | 16 17 18 19 | 20                               |     |         |
|            |          |             | P5 The section set in Channel 3  |     | Group 3 |
| P9 P10 P11 | P12 P13  | ;           |                                  |     |         |
|            |          |             | P6 The section set in Channel 4  |     | Group 4 |
|            |          |             | P7 The section set in Channel 5  |     | Group 5 |
|            |          |             | P8 The section set in Channel 6  |     | Group 6 |
|            |          |             | P9 The section set in Channel 7  |     | Group 7 |
|            |          |             | P10 The section set in Channel 8 |     | Group 8 |
|            |          |             | P11 The section set in Channel 9 |     | Group 9 |
N/A (Answer is always “0”,
P12 Group P
Setting is “0” or “1”)
N/A (Answer is always “0,
P13 Group E
Setting is “0” or “1”)
Parameters:
SV Memory Transfer Operation
No parameters are used with this command.
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |
| --- | ----- | ----- | ---- | --- | --- |
Set
S V ; •	 Performs	the	same	function	as	the	transceiver	[M>V]	key.
| TB Split |     |     | Parameters: |     |     |
| -------- | --- | --- | ----------- | --- | --- |
P1
| 1 2 | 3 4 5 | 6 7 8 | 9 10   0:  Split OFF |     |     |
| --- | ----- | ----- | -------------------- | --- | --- |
Set
| T B P1 | ;     |       |   1:  Split ON |     |     |
| ------ | ----- | ----- | -------------- | --- | --- |
| 1 2    | 3 4 5 | 6 7 8 | 9 10           |     |     |
Read
T B ;
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |     |
| --- | ----- | ----- | ---- | --- | --- |
Answer
T B P1 ;
| TF1 |     |     | Parameters: |     |     |
| --- | --- | --- | ----------- | --- | --- |
Transmit Filter Low-cut Frequency
P1
| 1 2 | 3 4 5 | 6 7 8 | 9 10   0:  10 Hz |     |     |
| --- | ----- | ----- | ---------------- | --- | --- |
Read
  1:  100 Hz
T F 1 ;
  2:  200 Hz
| 1 2    | 3 4 5 | 6 7 8 | 9 10         |     |     |
| ------ | ----- | ----- | ------------ | --- | --- |
| Answer |       |       |   3:  300 Hz |     |     |
T F 1 P1 ;
  4:  400 Hz
  5:  500 Hz
?	Use the EX command for setting.
•	 No	transmission	filter	setting	transmission	mode	(FM/CW/PSK/
FSK) cannot be read. an error occurs.)
•	 When	the	AI	function	is	ON,	automatically	responds	when
the transmission mode is switched from the mode without
transmission filter setting (FM/CW/PSK/FSK) to the mode with
transmission filter setting (SSB/AM).
– 63 –

PC Control Command referenCe guide
TF2 Parameters:
Transmit Filter High-cut Frequency
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10   0:  2500 Hz |
| --- | ------- | ----- | ---------------- |
Read
| T F 2 | ;   |     |   1:  2600 Hz |
| ----- | --- | --- | ------------- |
  2:  2700 Hz
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
Answer   3:  2800 Hz
| T F 2 | P1 ; |     |   4:  2900 Hz |
| ----- | ---- | --- | ------------- |
  5:  3000 Hz
  6:  3500 Hz
  7:  4000 Hz
?	Use the EX command for setting.
•	 No	transmission	filter	setting	transmission	mode	(FM/CW/PSK/
FSK) cannot be read. an error occurs.)
•	 When	the	AI	function	is	ON,	automatically	responds	when
the transmission mode is switched from the mode without
transmission filter setting (FM/CW/PSK/FSK) to the mode with
transmission filter setting (SSB/AM).
Parameters:
TI Temporary TX Inhibit
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
  0:  TX permission
Set
| T I P1 | ;   |     |   1:  Temporary TX Inhibit |
| ------ | --- | --- | -------------------------- |
?	Not backed up by this command.
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
?	While the AI function is ON, this command will not
Read
| T I | ;       |       | automatically respond. |
| --- | ------- | ----- | ---------------------- |
| 1 2 | 3 4 5 6 | 7 8 9 | 10                     |
Answer
| T I P1    | ;   |     |             |
| --------- | --- | --- | ----------- |
| TM0 Timer |     |     | Parameters: |
P1
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
  0:  Timer function OFF or temporary release
Set
T M 0 P1 ;   1:  Timer function ON (restart from temporary release)
| 1 2 | 3 4 5 6 | 7 8 9 | 10  |
| --- | ------- | ----- | --- |
Read
| T M 0 | ;       |       |     |
| ----- | ------- | ----- | --- |
| 1 2   | 3 4 5 6 | 7 8 9 | 10  |
Answer
| T M 0 | P1 ; |     |     |
| ----- | ---- | --- | --- |
– 64 –

PC Control Command referenCe guide
| TM1 |     |     | Parameters: |
| --- | --- | --- | ----------- |
Program Timer
P1 (Timer mode)
| 1 2 | 3 4 5 | 6 7 8 | 9 10   0:  OFF |
| --- | ----- | ----- | -------------- |
Set 1
| T M | 1 P1 ; |     |   1:  Power-on (On Timer) |
| --- | ------ | --- | ------------------------- |
  2:  Power-off (Off Timer)
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
  3:  Power-on/off (On/Off Timer)
| T M | 1 P1 P2 P3 | P4 P5 P6 | P7   4:  Record (Timer Recorder) |
| --- | ---------- | -------- | -------------------------------- |
P2 (Sunday)
| 11 12 | 13 14 15 | 16 17 18 | 19 20 |
| ----- | -------- | -------- | ----- |
P3 (Monday)
| P8 P9   | P10 P10 P10 P10 | P11 P11 P11 | P11                  |
| ------- | --------------- | ----------- | -------------------- |
| Set 2   |                 |             | P4 (Tuesday)         |
| 21 22   | 23 24 25        | 26 27 28    | 29 30 P5 (Wednesday) |
| P12 P12 | P12 P12 P12 P12 | P12 P12 P12 | P12 P6 (Thursday)    |
P7 (Friday)
| 31 32 | 33 34 35 | 36 37 38 | 39 40 |
| ----- | -------- | -------- | ----- |
P8 (Saturday)
| P12 P13 | ;     |       |   0:  Unselected    |
| ------- | ----- | ----- | ------------------- |
| 1 2     | 3 4 5 | 6 7 8 | 9 10   1:  Selected |
| Read    |       |       | P9 (Repeat)         |
| T M     | 1 ;   |       |                     |
  0:  OFF
| 1 2 | 3 4 5 | 6 7 8 | 9 10   1:  ON |
| --- | ----- | ----- | ------------- |
P10 (Power-on time)
| T M | 1 P1 P2 P3 | P4 P5 P6 | P7  |
| --- | ---------- | -------- | --- |
  0000 ~ 2359
| 11 12 | 13 14 15 | 16 17 18 | 19 20 |
| ----- | -------- | -------- | ----- |
?	When the P1 parameter is Power-off (Off Timer), this
configuration is ignored and the response becomes blank.
| P8 P9 | P10 P10 P10 P10 | P11 P11 P11 | P11 |
| ----- | --------------- | ----------- | --- |
P11 (Power-off time)
Answer
| 21 22 | 23 24 25 | 26 27 28 | 29 30 |
| ----- | -------- | -------- | ----- |
  0000 ~ 2359
P12 P12 P12 P12 P12 P12 P12 P12 P12 P12 ?	When the P1 parameter is Power-on (On Timer), this
configuration is ignored and the response becomes blank.
| 31 32 | 33 34 35 | 36 37 38 | 39 40 |
| ----- | -------- | -------- | ----- |
P12 (Reservation contents of receive frequency)
P12 P13 ;   11 digit frequency (in Hz). Set the unused upper digits to “0”.
P13 (Reservation contents of receive frequency mode)
  Refer to the OM command P2 parameter.
Parameters:
TM2 Sleep Timer
P1 (Sleep timer setting)
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
  0:  OFF
Set
| T M | 2 P1 ; |     |   1:  5 minutes |
| --- | ------ | --- | --------------- |
  2:  10 minutes
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
  3:  15 minutes
Read
| T M | 2 ;   |       |   4:  30 minutes      |
| --- | ----- | ----- | --------------------- |
| 1 2 | 3 4 5 | 6 7 8 | 9 10   5:  60 minutes |
Answer
  6:  90 minutes
| T M | 2 P1 P2 P2 | P2 ; |     |
| --- | ---------- | ---- | --- |
  7:  120 minutes
P2 (Time to sleep (in minutes))
  000 ~ 120
?	When the timer is OFF, P2 is returned as “000”.
•	 The	sleep	timer	operation	starts	when	any	value	other	than
OFF is set.
– 65 –

PC Control Command referenCe guide
| TN  |     |     |     | Parameters: |     |     |     |
| --- | --- | --- | --- | ----------- | --- | --- | --- |
FM Tone Frequency
P1 (Tone Frequency)
|     | 1 2 | 3 4 5 6 | 7 8 9 | 10  |     |     |     |
| --- | --- | ------- | ----- | --- | --- | --- | --- |
Set
|     |        |         |       |       | Freq.   | Freq.    | Freq.          |
| --- | ------ | ------- | ----- | ----- | ------- | -------- | -------------- |
|     | T N P1 | P1 ;    |       | P1    | P1      | P1       | P1 Freq. (Hz)  |
|     |        |         |       |       | (Hz)    | (Hz)     | (Hz)           |
|     | 1 2    | 3 4 5 6 | 7 8 9 | 10 00 | 67.0 13 | 103.5 26 | 159.8 39 199.5 |
Read
|        |        |         |       | 01  | 69.3 14  | 107.2 27 | 162.2 40 203.5      |
| ------ | ------ | ------- | ----- | --- | -------- | -------- | ------------------- |
|        | T N    | ;       |       |     |          |          |                     |
|        |        |         |       | 02  | 71.9 15  | 110.9 28 | 165.5 41 206.5      |
|        | 1 2    | 3 4 5 6 | 7 8 9 | 10  |          |          |                     |
| Answer |        |         |       | 03  | 74.4 16  | 114.8 29 | 167.9 42 210.7      |
|        | T N P1 | P1 ;    |       |     |          |          |                     |
|        |        |         |       | 04  | 77.0 17  | 118.8 30 | 171.3 43 218.1      |
|        |        |         |       | 05  | 79.7 18  | 123.0 31 | 173.8 44 225.7      |
|        |        |         |       | 06  | 82.5 19  | 127.3 32 | 177.3 45 229.1      |
|        |        |         |       | 07  | 85.4 20  | 131.8 33 | 179.9 46 233.6      |
|        |        |         |       | 08  | 88.5 21  | 136.5 34 | 183.5 47 241.8      |
|        |        |         |       | 09  | 91.5 22  | 141.3 35 | 186.2 48 250.3      |
|        |        |         |       | 10  | 94.8 23  | 146.2 36 | 189.9 49 254.1      |
|        |        |         |       | 11  | 97.4 24  | 151.4 37 | 192.8 50 1750.0     |
|        |        |         |       | 12  | 100.0 25 | 156.7 38 | 196.6 99 To default |
?	Entering a value that does not exist is invalid.
?	99 is a setting command only.
| TO  | Tone/ CTCSS/ Cross Tone |     |     | Parameters: |     |     |     |
| --- | ----------------------- | --- | --- | ----------- | --- | --- | --- |
P1 (Tone function type)
|     | 1 2 | 3 4 5 6 | 7 8 9 | 10   0:  OFF |     |     |     |
| --- | --- | ------- | ----- | ------------ | --- | --- | --- |
Set
|     | T O P1 | ;   |     |   1:  Tone |     |     |     |
| --- | ------ | --- | --- | ---------- | --- | --- | --- |
  2:  CTCSS
|      | 1 2 | 3 4 5 6 | 7 8 9 | 10               |     |     |     |
| ---- | --- | ------- | ----- | ---------------- | --- | --- | --- |
| Read |     |         |       |   3:  Cross Tone |     |     |     |
|      | T O | ;       |       |                  |     |     |     |
|      | 1 2 | 3 4 5 6 | 7 8 9 | 10               |     |     |     |
Answer
|     | T O P1 | ;   |     |             |     |     |     |
| --- | ------ | --- | --- | ----------- | --- | --- | --- |
| TS  |        |     |     | Parameters: |     |     |     |
TF-SET
P1
|     | 1 2 | 3 4 5 6 | 7 8 9 | 10   0:  TF-SET OFF |     |     |     |
| --- | --- | ------- | ----- | ------------------- | --- | --- | --- |
Set
|     | T S P1 | ;       |       |   1:  TF-SET ON |     |     |     |
| --- | ------ | ------- | ----- | --------------- | --- | --- | --- |
|     | 1 2    | 3 4 5 6 | 7 8 9 | 10              |     |     |     |
Read
|     | T S | ;       |       |     |     |     |     |
| --- | --- | ------- | ----- | --- | --- | --- | --- |
|     | 1 2 | 3 4 5 6 | 7 8 9 | 10  |     |     |     |
Answer
|     | T S P1 | ;   |     |             |     |     |     |
| --- | ------ | --- | --- | ----------- | --- | --- | --- |
| TX  |        |     |     | Parameters: |     |     |     |
Transmission Mode
P1
|     | 1 2    | 3 4 5 6 | 7 8 9 | 10                                  |     |     |     |
| --- | ------ | ------- | ----- | ----------------------------------- | --- | --- | --- |
| Set |        |         |       |   0:  Transmission by SEND/PTT      |     |     |     |
|     | T X P1 | ;       |       |   1:  Transmission by DATA SEND/PKS |     |     |     |
  2:  TX TUNE
|     | 1 2 | 3 4 5 6 | 7 8 9 | 10  |     |     |     |
| --- | --- | ------- | ----- | --- | --- | --- | --- |
Answer
T X P1 ; •	 If	no	P1	parameter	is	specified,	it	is	set	to	“0”	(SEND/PTT).
•	 A	response	is	output	only	when	AI	function	is	ON.
– 66 –

PC Control Command referenCe guide
| UD  |     |     | Parameters: |
| --- | --- | --- | ----------- |
VFO Frequency UP/DOWN
P1 (Target VFO)
| 1 2 | 3 4 5 | 6 7 8 | 9 10   0:  VFO A |
| --- | ----- | ----- | ---------------- |
Set 1
| U D P1 | P2 P3 P3 | ;   |   1:  VFO B |
| ------ | -------- | --- | ----------- |
P2 (Frequency change direction)
| 1 2    | 3 4 5 | 6 7 8 | 9 10                 |
| ------ | ----- | ----- | -------------------- |
| Set 2  |       |       |   0:  Direction Up   |
| U D P1 | P2 ;  |       |   1:  Direction Down |
P3 (Change the step number (Set 1 command only))
  00~99
•	 The	frequency	change	amount	per	step	is	same	as	the	change
step by the Tuning control.
•	 In	simplex	mode,	it	is	also	valid	for	the	VFO	on	the	unused	side.
•	 If	you	send	a	command	in	the	format	of	setting	2	omitting
specification of the number of changing steps of parameter P3,
it will be changed in 1 step.
•	 You	cannot	be	set	in	memory	channel	mode.
•	 You	cannot	be	set	during	TF-SET
Parameters:
UR / UT RX / TX Equalizer
P1:  0 Hz level
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
P2:  300 Hz level
| U R / T P1 | P1 P2 P2 | P3 P3 | P4 P4 P3:  600 Hz level |
| ---------- | -------- | ----- | ----------------------- |
P4:  900 Hz level
| 11 12 | 13 14 15 | 16 17 18 | 19 20 |
| ----- | -------- | -------- | ----- |
P5:  1200 Hz level
| P5 P5 P6 | P6 P7 P7 | P8 P8 | P9 P9 P6:  1500 Hz level |
| -------- | -------- | ----- | ------------------------ |
Set
| 21 22 | 23 24 25 | 26 27 28 | 29 30 P7:  1800 Hz level |
| ----- | -------- | -------- | ------------------------ |
P8:  2100 Hz level
| P10 P10 P11 | P11 P12 P12 | P13 P13 | P14 P14 |
| ----------- | ----------- | ------- | ------- |
P9:  2400 Hz level
| 31 32 | 33 34 35 | 36 37 38 | 39 40 P10:  2700 Hz level |
| ----- | -------- | -------- | ------------------------- |
P11:  3000 Hz level
| P15 P15 P16 | P16 P17 P17 | P18 P18 | ;   |
| ----------- | ----------- | ------- | --- |
P12:  3300 Hz level
| 1 2     | 3 4 5 | 6 7 8 | 9 10                |
| ------- | ----- | ----- | ------------------- |
| Read    |       |       | P13:  3600 Hz level |
| U R / T | ;     |       | P14:  3900 Hz level |
P15:  4200 Hz level
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
P16:  4500 Hz level
| U R / T P1 | P1 P2 P2 | P3 P3 | P4 P4 |
| ---------- | -------- | ----- | ----- |
P17:  4800 Hz level
P18:  5100 Hz level
| 11 12 | 13 14 15 | 16 17 18 | 19 20 |
| ----- | -------- | -------- | ----- |
P5 P5 P6 P6 P7 P7 P8 P8 P9 P9   00 ~ 30:  Where 00 is +6 dB, 06 is 0 dB, and 30 is -24 dB.
Answer ?	The value is outside range will result in an error.
| 21 22 | 23 24 25 | 26 27 28 | 29 30 |
| ----- | -------- | -------- | ----- |
?	An entered value of 99 for parameters P1 ~ P18 sets that
P10 P10 P11 P11 P12 P12 P13 P13 P14 P14 parameter to its initial value.
| 31 32 | 33 34 35 | 36 37 38 | 39 40 |
| ----- | -------- | -------- | ----- |
•	 With	all	the	effects,	the	equalized	contents	are	backed	up	using
this setting command.
| P15 P15 P16       | P16 P17 P17 | P18 P18 | ;           |
| ----------------- | ----------- | ------- | ----------- |
| VD VOX Delay Time |             |         | Parameters: |
P1 (Input type)
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
  0:  Microphone
Set
| V D P1 | P2 P2 P2 | ;   |   1:  ACC 2 |
| ------ | -------- | --- | ----------- |
  2:  USB-Audio
| 1 2    | 3 4 5 | 6 7 8 | 9 10      |
| ------ | ----- | ----- | --------- |
| Read   |       |       |   3:  LAN |
| V D P1 | ;     |       |           |
P2 (VOX Delay Time (value x 150 ms))
| 1 2    | 3 4 5    | 6 7 8 | 9 10   000 ~ 020                                     |
| ------ | -------- | ----- | ---------------------------------------------------- |
| Answer |          |       |   999: Initial value setting (setting command only)  |
| V D P1 | P2 P2 P2 | ;     |                                                      |
– 67 –

PC Control Command referenCe guide
VG0 Parameters:
VOX Gain
P1 (Input type)
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
  0:  Microphone
Set
| V G 0 | P1 P2 P2 | P2 ; |   1:  ACC 2 |
| ----- | -------- | ---- | ----------- |
  2:  USB-Audio
| 1 2   | 3 4 5 | 6 7 8 9 | 10            |
| ----- | ----- | ------- | ------------- |
| Read  |       |         |   3:  LAN     |
| V G 0 | P1 ;  |         | P2 (VOX Gain) |
  000 ~ 020
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
Answer
  999: Initial value setting (setting command only)
| V G 0 | P1 P2 P2 | P2 ; |     |
| ----- | -------- | ---- | --- |
Parameters:
VG1 Anti-VOX Level
P1 (Input type)
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
  0:  Microphone
Set
| V G 1 | P1 P2 P2 | P2 ; |   1:  ACC 2 |
| ----- | -------- | ---- | ----------- |
  2:  USB-Audio
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
  3:  LAN
Read
| V G 1 | P1 ;  |         | P2 (Level)     |
| ----- | ----- | ------- | -------------- |
| 1 2   | 3 4 5 | 6 7 8 9 | 10   000 ~ 020 |
Answer
  999: Initial value setting (setting command only)
| V G 1           | P1 P2 P2 | P2 ; |             |
| --------------- | -------- | ---- | ----------- |
| VR0 Voice Guide |          |      | Parameters: |
P1
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
  1:  Voice 1
Set
| V R 0 | P1 ; |     |   2:  Voice 2 |
| ----- | ---- | --- | ------------- |
  3:  Voice 3
VR1 Parameters:
Auto Announce Pause
P1
| 1 2   | 3 4 5 | 6 7 8 9 | 10           |
| ----- | ----- | ------- | ------------ |
| Set   |       |         |   0:  Resume |
| V R 1 | P1 ;  |         |   1:  Pause  |
?	This command will not automatically respond when using the
| 1 2 | 3 4 5 | 6 7 8 9 | 10 AI function. |
| --- | ----- | ------- | --------------- |
Read
| V R 1 | ;     |         |     |
| ----- | ----- | ------- | --- |
| 1 2   | 3 4 5 | 6 7 8 9 | 10  |
Answer
| V R 1 | P1 ; |     |     |
| ----- | ---- | --- | --- |
Parameters:
VV VFO A to VFO B Copy ([A=B] operation)
No parameters are used with this command.
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
Set
| V V             | ;   |     |             |
| --------------- | --- | --- | ----------- |
| VX VOX Function |     |     | Parameters: |
P1
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
  0:  VOX OFF
Set
| V X P1 | ;     |         |   1:  VOX ON |
| ------ | ----- | ------- | ------------ |
| 1 2    | 3 4 5 | 6 7 8 9 | 10           |
•	 This	command	cannot	be	set	in	modes	other	than	SSB/FM/AM.
Read
V X ; •	 When	reading	this	command	in	a	mode	other	than	SSB/FM/AM,
0 is returned.
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
Answer
| V X P1 | ;   |     |     |
| ------ | --- | --- | --- |
– 68 –

PC Control Command referenCe guide
| XO  |     |     | Parameters: |
| --- | --- | --- | ----------- |
Transverter Oscillating Frequency
P1 (For the transceiver frequency, the transverter frequency can
| 1 2 | 3 4 5 | 6 7 8 | 9 10 be set in either direction) |
| --- | ----- | ----- | -------------------------------- |
  0:  + direction
| X O P1 | P2 P2 P2 | P2 P2 P2 | P2                |
| ------ | -------- | -------- | ----------------- |
| Set    |          |          |   1:  – direction |
11 12 13 14 15 16 17 18 19 20 P2 (Offset frequency in Hz (11 digits in Hz))
| P2 P2 P2 | P2 ;  |       | ?	Enter unused digits as “0”. |
| -------- | ----- | ----- | ----------------------------- |
| 1 2      | 3 4 5 | 6 7 8 | 9 10                          |
Read •	 The	frequency	which	the	difference	frequency	to	the	frequency
| X O | ;   |     | which is acquired by the FA/FB command (subtraction)  |
| --- | --- | --- | ----------------------------------------------------- |
becomes the transverter display frequency.
1 2 3 4 5 6 7 8 9 10 •	 The	settings	in	which	the	transverter	display	frequency
X O P1 P2 P2 P2 P2 P2 P2 P2 becomes minus or the setting exceeds 4,294,967,295 Hz
Answer causes an error.
| 11 12 13 | 14 15 16 | 17 18 19 | 20          |
| -------- | -------- | -------- | ----------- |
| P2 P2 P2 | P2 ;     |          |             |
| XT       |          |          | Parameters: |
XIT Function State, XIT Shift
P1
| 1 2 | 3 4 5 | 6 7 8 | 9 10   0:  XIT OFF |
| --- | ----- | ----- | ------------------ |
Set
| X T P1 | ;   |     |   1:  XIT ON |
| ------ | --- | --- | ------------ |
  2:  XIT shift (setting command only)
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
Read
| X T | ;     |       |      |
| --- | ----- | ----- | ---- |
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
Answer
| X T P1 | ;   |     |             |
| ------ | --- | --- | ----------- |
| XV     |     |     | Parameters: |
Transverter Function
P1
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
  0:  Transverter Function OFF
Set
| X V P1 | ;     |       |   1:  Transverter Function ON |
| ------ | ----- | ----- | ----------------------------- |
| 1 2    | 3 4 5 | 6 7 8 | 9 10                          |
Read
| X V | ;     |       |      |
| --- | ----- | ----- | ---- |
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
Answer
| X V P1 | ;   |     |     |
| ------ | --- | --- | --- |
Parameters:
00 Notification of Restart
No parameters are used with this command.
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
Read
0 0 ; •	 When	the	transceiver	is	automatically	restarted	by	a	function
such as reset, this command is output.
•	 If	the	AI	function	is	OFF,	this	command	is	not	output.
– 69 –

PC Control Command referenCe guide
LAN EXCLUSIVE COMMAND TABLES
##CN LAN Connection Request Parameters:
P1
1 2 3 4 5 6 7 8 9 10
0: Connection Denied
Read
# # C N ; 1: Connection Authorized
1 2 3 4 5 6 7 8 9 10
Answer • If a LAN connection already exists, performing this command
# # C N P1 ; will result in a connection denial.
##DD2 Bandscope Display Information (LAN Output Only) Parameters:
P1 (Bandscope spectrum display information (1280 digits))
1 2 3 4 5 6 ~ 1285 1286
640 spectrum information are each expressed as 2 ASCII digits.
Answer
# # D D 2 P1 ; Two digits at the beginning are spectrum information of the left
side, and two digits at the end become the spectrum information
of the right side.
When EXPAND (spectrum analysis range enlargement) is
ON, display information in the range enlarged than the range
displayed on the transceiver is output.
Example:
• When the display span is 100 kHz, spectral display
information in the range enlarged to 300 kHz is output.
• When the display span is 200 kHz, spectral display
information in the range enlarged to 400 kHz is output.
The range of value for each spectrum information is from 00h ~
8Ch (hexadecimal numbering).
00h shows the state where the spectrum is extended to the
top (signal strength = 0 dB) and 8Ch shows a state where the
spectrum is not displayed (signal strength = -100 dB).
The respective spectrum information is converted to ASCII code
of the hexadecimal number of from the upper byte digits. For
8Ch, the order becomes “8”, “C”.
• When the AI function is ON, the data is output at a constant
period by the LAN terminal when the DD0 command is set to
“Output to LAN (high frequency)”, “Output to LAN (medium
frequency)”, or “Output to LAN (low frequency)”.
##DD3 Filter Scope Display Information (LAN Output Only) Parameters:
P1 (Spectrum Display Information (426 digits))
1 2 3 4 5 6 ~ 431 432
213 spectrum information are each expressed as 2 ASCII digits.
Answer
# # D D 3 P1 ; Two digits at the beginning are spectrum information of the left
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
• When the AI function is ON, the data is output at a constant
period by the LAN terminal when the DD1 command is set to
“Output to LAN”.
• When the transceiver is displaying the audio scope, it is not
output.
– 70 –

PC Control Command referenCe guide
##ID Parameters:
LAN Connection Login
P1 (Account type)
| 1 2 3 | 4 5     | 6 7 | 8     | 9 10 ~   0:  Administrator ID |
| ----- | ------- | --- | ----- | ----------------------------- |
| # # I | D P1 P2 | P2  | P3 P3 | P4   1:  User ID              |
Read
P2 (Character string length of account)
| x   | x   |     |     |     |
| --- | --- | --- | --- | --- |
  01 ~ 32
| P4 P5 | ;   |     |     | P3 (Character string length of password) |
| ----- | --- | --- | --- | ---------------------------------------- |
  01 ~ 32
| 1 2 3 | 4 5 | 6 7 | 8   | 9 10 |
| ----- | --- | --- | --- | ---- |
Answer P4 (Account for Administrator ID or User ID)
| # # I | D P6 | ;   |     |     |
| ----- | ---- | --- | --- | --- |
  Account
P5 (Password for Administrator ID or User ID)
  Password
  (Example)
Administrator ID, account: kenwood, password: admin
“##ID00705kenwoodadmin;”
P6 (Authentication result)
  0:  Authorization Failure
  1:  Authorization Successful
| ##KN0 KNS operation (LAN connector) |     |     |     | Parameters: |
| ----------------------------------- | --- | --- | --- | ----------- |
P1
| 1 2 3 | 4 5 | 6 7 | 8   | 9 10 |
| ----- | --- | --- | --- | ---- |
  0:  OFF
Set
| # # K | N 0 P1 | ;   |     |   1:  ON (LAN) |
| ----- | ------ | --- | --- | -------------- |
  2:  ON (Internet)
| 1 2 3 | 4 5 | 6 7 | 8   | 9 10                                               |
| ----- | --- | --- | --- | -------------------------------------------------- |
| Read  |     |     |     |   9:  Initial value setting (setting command only) |
| # # K | N 0 | ;   |     |                                                    |
1 2 3 4 5 6 7 8 9 10 •	 The	setting	command	can	be	used	only	when	logged	in	with
administrator ID.
Answer
| # # K                            | N 0 P1 | ;   |     |             |
| -------------------------------- | ------ | --- | --- | ----------- |
| ##KN1 Administrator ID, Password |        |     |     | Parameters: |
P1 (Character string length of current administrator ID)
| 1 2 3 | 4 5 | 6 7 | 8   | 9 10 01~32 |
| ----- | --- | --- | --- | ---------- |
# # K N 1 P1 P1 P2 P2 P3 P2 (Character string length of current administrator password)
| 11 12 13 | 14 ~  | x   | x   | x 01~32                                              |
| -------- | ----- | --- | --- | ---------------------------------------------------- |
| Set      |       |     |     | P3 (Character string length of new administrator ID) |
| P3 P4 P4 | P5    | P6  | P7  | P8                                                   |
01~32
x x P4 (Character string length of new administrator password)
01~32
P8 ;
P5 (Current administrator ID)
| 1 2 3 | 4 5 | 6 7 | 8   | 9 10~? |
| ----- | --- | --- | --- | ------ |
   Up to 32 characters
| # # K | N 1 P3 | P3  | P4 P4 | P7 P6 (Current administrator password) |
| ----- | ------ | --- | ----- | -------------------------------------- |
Answer 1    Up to 32 characters
| x x | x   |     |     |     |
| --- | --- | --- | --- | --- |
P7 (New administrator ID)
| P7 P8 | ;   |     |     |    Up to 32 characters |
| ----- | --- | --- | --- | ---------------------- |
P8 (New administrator password)
| 1 2 3 | 4 5 | 6 7 | 8   | 9 10 |
| ----- | --- | --- | --- | ---- |
Answer 2    Up to 32 characters
| # # K | N 1 0 | ;   |     |     |
| ----- | ----- | --- | --- | --- |
•	 The	registration	success	is	the	Answer	1	command,	the
registration failure is the Answer 2 command is output as the
Answer command.
?	If the current administrator ID and administrator password are
different the transceiver settings, the update will fail.
•	 The	setting	command	can	be	used	only	when	logged	in	with
administrator ID.
– 71 –

PC Control Command referenCe guide
##KN2 Parameters:
Built-in VoIP Function
P1
| 1 2 3 | 4 5 | 6 7 8 9 | 10   0:  Built-in VoIP Function OFF |
| ----- | --- | ------- | ----------------------------------- |
Set
| # # K | N 2 P1 | ;   |   1:  Built-in VoIP Function ON |
| ----- | ------ | --- | ------------------------------- |
  9:  Initial value setting (setting command only)
| 1 2 3 | 4 5 | 6 7 8 9 | 10  |
| ----- | --- | ------- | --- |
Read
# # K N 2 ; •	 The	setting	command	can	be	used	only	when	logged	in	with
administrator ID.
| 1 2 3 | 4 5 | 6 7 8 9 | 10  |
| ----- | --- | ------- | --- |
Answer
| # # K | N 2 P1 | ;   |     |
| ----- | ------ | --- | --- |
Parameters:
##KN3 VoIP Audio Input/Output Level
P1 (Type)
| 1 2 3 | 4 5 | 6 7 8 9 | 10  |
| ----- | --- | ------- | --- |
  0:  Audio Input Level (VoIP)
Set
| # # K | N 3 P1 | P2 P2 P2 | ;   1:  Audio Output Level (VoIP) |
| ----- | ------ | -------- | --------------------------------- |
P2 (Level)
| 1 2 3 | 4 5 | 6 7 8 9 | 10      |
| ----- | --- | ------- | ------- |
| Read  |     |         | 000~100 |
# # K N 3 P1 ;   999:  Initial value setting (setting command only)
| 1 2 3 | 4 5 | 6 7 8 9 | 10  |
| ----- | --- | ------- | --- |
Answer •	 The	setting	command	can	be	used	only	when	logged	in	with
| # # K                    | N 3 P1 | P2 P2 P2 | ; administrator ID. |
| ------------------------ | ------ | -------- | ------------------- |
| ##KN4 VoIP Jitter Buffer |        |          | Parameters:         |
P1 (x20ms)
| 1 2 3 | 4 5 | 6 7 8 9 | 10  |
| ----- | --- | ------- | --- |
  04: 80 ms
Set
| # # K | N 4 P1 | P1 ; |   10: 200 ms |
| ----- | ------ | ---- | ------------ |
  25: 500 ms
| 1 2 3 | 4 5 | 6 7 8 9 | 10  |
| ----- | --- | ------- | --- |
  40: 800 ms
Read
| # # K | N 4 | ;   |     |
| ----- | --- | --- | --- |
  99:  Initial value setting (setting command only)
| 1 2 3 | 4 5 | 6 7 8 9 | 10  |
| ----- | --- | ------- | --- |
Answer •	 The	setting	command	can	be	used	only	when	logged	in	with
| # # K                                      | N 4 P1 | P1 ; | administrator ID. |
| ------------------------------------------ | ------ | ---- | ----------------- |
| ##KN5 Speaker Mute During Remote Operation |        |      | Parameters:       |
P1
| 1 2 3 | 4 5 | 6 7 8 9 | 10  |
| ----- | --- | ------- | --- |
  0:  Speaker Mute OFF
Set
| # # K | N 5 P1 | ;   |   1:  Speaker Mute ON |
| ----- | ------ | --- | --------------------- |
  9:  Initial value setting (setting command only)
| 1 2 3 | 4 5 | 6 7 8 9 | 10  |
| ----- | --- | ------- | --- |
Read
# # K N 5 ; •	 The	setting	command	can	be	used	only	when	logged	in	with
administrator ID.
| 1 2 3 | 4 5 | 6 7 8 9 | 10  |
| ----- | --- | ------- | --- |
Answer
| # # K                          | N 5 P1 | ;   |             |
| ------------------------------ | ------ | --- | ----------- |
| ##KN6 KNS Operation Access Log |        |     | Parameters: |
P1
| 1 2 3 | 4 5 | 6 7 8 9 | 10   0:  Access Log OFF |
| ----- | --- | ------- | ----------------------- |
Set
| # # K | N 6 P1 | ;   |   1:  Access Log ON |
| ----- | ------ | --- | ------------------- |
  9:  Initial value setting (setting command only)
| 1 2 3 | 4 5 | 6 7 8 9 | 10  |
| ----- | --- | ------- | --- |
Read
| # # K | N 6 | ;   |     |
| ----- | --- | --- | --- |
•	 The	setting	command	can	be	used	only	when	logged	in	with
administrator ID.
| 1 2 3 | 4 5 | 6 7 8 9 | 10  |
| ----- | --- | ------- | --- |
Answer
| # # K | N 6 P1 | ;   |     |
| ----- | ------ | --- | --- |
##KN7 Parameters:
Registered User Remote Operation
P1
| 1 2 3 | 4 5 | 6 7 8 9 | 10   0:  Remote Operation OFF |
| ----- | --- | ------- | ----------------------------- |
Set
| # # K | N 7 P1 | ;   |   1:  Remote Operation ON |
| ----- | ------ | --- | ------------------------- |
  9:  Initial value setting (setting command only)
| 1 2 3 | 4 5 | 6 7 8 9 | 10  |
| ----- | --- | ------- | --- |
Read
# # K N 7 ; •	 The	setting	command	can	be	used	only	when	logged	in	with
administrator ID.
| 1 2 3 | 4 5 | 6 7 8 9 | 10  |
| ----- | --- | ------- | --- |
Answer
| # # K | N 7 P1 | ;   |     |
| ----- | ------ | --- | --- |
– 72 –

PC Control Command referenCe guide
##KN8 Parameters:
KNS Registered User List Number Readout
P1
| 1 2 | 3 4 5 | 6 7 8 | 9 10   000~100 |
| --- | ----- | ----- | -------------- |
Read
| # # | K N 8 | ;     |      |
| --- | ----- | ----- | ---- |
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
Answer •	 This	command	can	be	use	either	log	in	of	administrator	ID	or
user ID.
| # # | K N 8 | P1 P1 P1 | ;   |
| --- | ----- | -------- | --- |
Parameters:
##KN9 Registration of KNS User List
P1 (List Number)
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
000~099
# # K N 9 P2 P2 P3 P3 P4 ?	000 for the first addition, 099 for the 100th addition.
P2 (Character string length of user ID)
| 11 12 | 13~ | x x | x x |
| ----- | --- | --- | --- |
01~32
Set
P4 P4 P5 P6 P7 P8 P9 P3 (Character string length of password))
| x   |     |     | 01~32 |
| --- | --- | --- | ----- |
P4 (Character string length of description)
;
000~128
| 1 2 | 3 4 5 | 6 7 8 | 9 10 P5 (User ID) |
| --- | ----- | ----- | ----------------- |
   Up to 32 characters
| # # | K N 9 | P1 P1 P1 P2 | P2  |
| --- | ----- | ----------- | --- |
P6 (Password)
| 11 12 | 13 14 15 | 16~ x | x   |
| ----- | -------- | ----- | --- |
Answer 1    Up to 32 characters
| P3 P3 | P4 P4 P4 | P5 P6 | P7 P7 (Description) |
| ----- | -------- | ----- | ------------------- |
   Up to 128 characters
| x x | x x |     |     |
| --- | --- | --- | --- |
P8 (Restriction selection)
| P7 P8 | P9 ; |     |     |
| ----- | ---- | --- | --- |
  0:  TX/RX
  1:  RX only
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
Answer 2
| # # | K N 9 | 0 ; | P9 (Enabled/Temporarily disabled selection) |
| --- | ----- | --- | ------------------------------------------- |
  0:  Enabled
  1:  Temporarily disabled
•	 When	the	registration	is	successful,	answer 2 command is
outputted, and when the registration is fails, answer 1 command
is outputted.
•	 The	setting	command	can	be	used	only	when	logged	in	with
administrator ID.
| ##KNA Edit User Information of KNS User List |     |     | Parameters: |
| -------------------------------------------- | --- | --- | ----------- |
P1 (Number to edit or read)
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
000~099
# # K N A P1 P1 P1 P2 P2 ?	000 for the first addition, 099 for the 100th addition.
P2 (Character string length of user ID)
| 11 12 | 13 14 15 | 16~ x | x     |
| ----- | -------- | ----- | ----- |
| Set   |          |       | 01~32 |
| P3 P3 | P4 P4 P4 | P5 P6 | P7    |
P3 (Character string length of password))
| x x | x x |     | 01~32 |
| --- | --- | --- | ----- |
P4 (Character string length of description)
| P7 P8 | P9 ; |     |     |
| ----- | ---- | --- | --- |
000~128
| 1 2 | 3 4 5 | 6 7 8 | 9 10 P5 (User ID) |
| --- | ----- | ----- | ----------------- |
Read
| # # | K N A | P1 P1 P1 | ;    Up to 32 digits |
| --- | ----- | -------- | -------------------- |
P6 (Password)
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
   Up to 32 digits
| # # | K N A | P1 P1 P1 P2 | P2 P7 (Description) |
| --- | ----- | ----------- | ------------------- |
   Up to 128 digits
| 11 12 | 13 14 15 | 16~ x | x   |
| ----- | -------- | ----- | --- |
P8 (Restriction selection)
Answer
| P3 P3 | P4 P4 P4 | P5 P6 | P7  |
| ----- | -------- | ----- | --- |
  0:  TX/RX
| x x | x x |     |   1:  RX only |
| --- | --- | --- | ------------- |
P9 (Enabled/Temporarily disabled selection)
| P7 P8 | P9 ; |     |     |
| ----- | ---- | --- | --- |
  0:  Enabled
  1:  Temporarily disabled
•	 This	command	can	be	use	either	login	of	administrator	ID	or
user ID.
– 73 –

PC Control Command referenCe guide
##KNB Parameters:
Delete User from KNS User List
P1 (Number to delete)
| 1 2 | 3 4 5 | 6 7 8 | 9 10   000~099  |
| --- | ----- | ----- | --------------- |
Set
| # # K | N B | P1 P1 P1 | ;   |
| ----- | --- | -------- | --- |
•	 The	setting	command	can	be	used	only	when	logged	in	with
administrator ID.
| ##KNC KNS Welcome Message |     |     | Parameters: |
| ------------------------- | --- | --- | ----------- |
P1
| 1 2 | 3 4 5 | 6 7 ~ | x   |
| --- | ----- | ----- | --- |
  Always a space
Set
| # # K | N C | P1 P2 | ; P2 (KNS Welcome message) |
| ----- | --- | ----- | -------------------------- |
Up to 128 characters
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
?	If P2 is set to blank and a setting command is sent, the
Read
| # # K | N C   | ;     | setting contents are deleted. |
| ----- | ----- | ----- | ----------------------------- |
| 1 2   | 3 4 5 | 6 7 ~ | x 10                          |
•	 This	command	can	be	use	either	login	of	administrator	ID	or
Answer
| # # K                            | N C | P1 P2 | ; user ID.  |
| -------------------------------- | --- | ----- | ----------- |
| ##KND KNS Operation Session Time |     |       | Parameters: |
P1
| 1 2 | 3 4 5 | 6 7 8 | 9 10 00:  1 min |
| --- | ----- | ----- | --------------- |
Set
| # # K | N D | P1 P1 ; | 01:  2 min |
| ----- | --- | ------- | ---------- |
02:  3 min
| 1 2   | 3 4 5 | 6 7 8 | 9 10       |
| ----- | ----- | ----- | ---------- |
| Read  |       |       | 03:  5 min |
| # # K | N D   | ;     |            |
04:  10 min
| 1 2 | 3 4 5 | 6 7 8 | 9 10 05:  15 min |
| --- | ----- | ----- | ---------------- |
Answer 06:  20 min
| # # K | N D | P1 P1 ; |     |
| ----- | --- | ------- | --- |
07:  30 min
08:  40 min
09:  50 min
10:  60 min
11:  90 min
12:  120 min
13:  Unlimited
14:  Initial value setting (setting command only)
•	 The	setting	command	can	be	used	only	when	logged	in	with
administrator ID.
| ##KNE Changing Password (Logged in Currently Administrator / |     |     | Parameters: |
| ------------------------------------------------------------ | --- | --- | ----------- |
Registered User)
P1 (New password)
| 1 2   | 3 4 5 | 6 ~ x |   Up to 32 characters |
| ----- | ----- | ----- | --------------------- |
| Read  |       |       | P2 (Result)           |
| # # K | N E   | P1 ;  |                       |
0:  NG
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
Answer 1:  OK
| # # K | N E | P2 ; |     |
| ----- | --- | ---- | --- |
•	 This	command	can	be	use	either	login	of	administrator	ID	or
user ID.
| ##ST Elapsed Session Time  |     |     | Parameters: |
| -------------------------- | --- | --- | ----------- |
P1
| 1 2   | 3 4 5 | 6 7 8       | 9 10   Elapsed time (hour) |
| ----- | ----- | ----------- | -------------------------- |
| # # S | T P1  | P1 P2 P2 P3 | P3 P2                      |
Answer
  Elapsed time (minutes)
| 11 12 13 | 14 15 | 16 17 18 19 | 20  |
| -------- | ----- | ----------- | --- |
P3
| P4 P4 P5 | P5 P6 | P6 ; |     |
| -------- | ----- | ---- | --- |
  Elapsed time (sec)
P4
  Setting time (hour)
P5
  Setting time (minutes)
P6
  Setting time (seconds)
?	Unused digits will respond with “0”.
– 74 –

PC Control Command referenCe guide
##TI Parameters:
TX Inhibited/ Authorized (Login User of Built-in KNS Server)
P2 (Result)
| 1 2 3 | 4 5 6 | 7 8 9 | 10 0:  TX Inhibited |
| ----- | ----- | ----- | ------------------- |
Answer
| # # T | I P1 ; |     | 1:  TX Authorized |
| ----- | ------ | --- | ----------------- |
Parameters:
##UE Enable / Disable (Login User of Built-in KNS Server)
P2
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
0:  Disabled
Answer
| # # U                            | E P1 ; |     | 1:  Enabled |
| -------------------------------- | ------ | --- | ----------- |
| ##VP Voice Communication by VoIP |        |     | Parameters: |
P1 (Voice communication state by VoIP)
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
0:  Stop
Set
| # # V | P P1 ; |     | 1:  Start (high quality sound) |
| ----- | ------ | --- | ------------------------------ |
2:  Start (low quality sound)
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
Read
# # V P ; •	 You	cannot	switch	sound	quality	after	starting	voice
communication. If you sets different sound quality after starting,
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
the LAN connection will be disconnected.
Answer
| # # V | P P1 ; |     |     |
| ----- | ------ | --- | --- |
– 75 –

© 2018 B5A-2944-00
