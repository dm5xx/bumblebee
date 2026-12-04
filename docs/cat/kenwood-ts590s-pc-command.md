PC CONTROL COMMAND
REFERENCE FOR THE
TS-590S TRANSCEIVER
© October/01/2010

PC CONTROL COMMAND REFERENCE GUIDE
ABOUT THIS REFERENCE GUIDE CONTROL OPERATION
All descriptions in this reference guide are for the Most computers handle data in the form of “bits” and
user’s convenience. Kenwood does not support or “bytes”. A bit is the smallest piece of information a
warrantee this documentation in any way. computer can handle. A byte is composed of eight
bits. This is the most convenient form for most
CONNECTING TO A PC computer data. This data may be sent in the form
of either serial or parallel data strings. The parallel
You can connect the TS-590S transceiver to a PC method is faster but more complicated, while the
COM port using a traditional RS-232C connector, or to serial method is slower and requires less complicated
a USB port using a USB 2.0 (AB type) cable. equipment. The serial form is, therefore, a less
expensive alternative.
Through the transceiver menu, select a baud rate for
communications between the PC and the transceiver. Serial data transmission uses time-division methods
over a single line. Using a single line also offers the
? Using a RS-232C Straight Cable advantage of reducing the number of errors due to
line noise.
Directly connect the RS-232C straight cable
between the COM port of the PC and the COM Theoretically, only three lines are required to control
terminal of the transceiver. the transceiver via the computer:
• Transmit data
? Using a USB Cable
• Receive data
When using a USB cable, you must first pre-
• Ground
install a virtual COM port driver on the PC. Then,
connect the USB cable A-connector to the USB From a practical standpoint however, it is also
port of the PC and the B-connector the USB necessary to incorporate some means of controlling
terminal of the transceiver. when this data transfer will occur. The computer and
transceiver cannot be allowed to send data at the
Note: Operation is not guaranteed when connecting through
a USB hub. same time! The required control is achieved by using
the RTS and CTS lines.
For example, the transceiver is placed into the
transmit mode whenever the character string “TX;”
is sent from the computer. The character string
“TX;” is called a computer control command; it tells
the transceiver what to do. There are numerous
commands available for control of the transceiver.
These commands may be incorporated into a
computer program written in any high level language.
Programming methods vary from computer to
computer; refer to the instruction manuals provided
with the terminal program and computer.
–  –

PC CONTROL COMMAND REFERENCE GUIDE
COMPUTER CONTROL COMMANDS ? Command
A computer control command is composed of A command consists of 2 characters. You may
a 2 letter alphabetical command name, a set of use either lower or upper case characters. The
parameters, and the terminator that signals the end of commands available for this transceiver are listed
the command. in the PC Control Command Tables, beginning on
page 3.
Example: Command to set VFO A to 7 MHz
? Parameters
FA 00007000000 ; Parameters are used to specify information
necessary to implement the desired command.
The parameters to be used for each command are
Terminator
predetermined. The number of digits assigned
Parameters
to each parameter is also predetermined. Refer
to the PC Control Command Tables {page 3} to
Alphabetical command
configure the appropriate parameters.
When configuring parameters, be careful not to
Commands can be classified as shown below:
make the following mistakes.
Set command
Correct parameter example: “IS+000;”
(sets a particular
Input command condition) IS000; Not enough parameters specified
(input to the (No direction given for the IF shift)
transceiver)
Read command IS+00; Not enough digits
Computer
(reads an answer) (Only three frequency digits given)
control
IS_+_000; Unnecessary characters (spaces)
commands
Output command Answer command between parameters
(from the (transmits a
IS+0000; Too many digits
transceiver) condition)
(Five frequency digits given)
For example, note the following in the case of the Note: If a particular parameter is not applicable to this
above FA command (Frequency of VFO A): transceiver, the parameter digits should be filled using any
character except the ASCII control codes (00 to Fh) and the
• To set the frequency to 7 MHz, the following terminator (;).
command is sent from the computer to the
transceiver: ? Terminator
“FA00007000000;” (Set command) To signal the end of a command, it is necessary to
use a semicolon (;). The digit where this special
• To read the frequency of VFO A, the following
character must appear differs depending on the
command is sent from the computer to the
command used.
transceiver:
“FA;” (Read command) ? Error Messages
• When the Read command above has been In addition to the Answer command, the
sent, the following command is returned to the transceiver can send the error messages listed
computer: below.
“FA00007000000;” (Answer command)
Note: Error
Reason for Error
? Do not use the control characters 00 to Fh since they are Message
either ignored or cause a “?” answer.
• Command syntax was incorrect.
? Program execution may be delayed while turning the Tuning
control rapidly.
• Command was not executed
? Receive data is not processed if the frequency is entered
due to the current status of the
from the keypad.
transceiver (even though the
?;
command syntax was correct).
Note: Occasionally, this message may not
appear due to microprocessor transients in
the transceiver.
A communication error occurred, such
E; as an overrun or framing error during
a serial data transmission.
Receive data was sent but processing
O;
was not completed.
– 2 –

PC CONTROL COMMAND REFERENCE GUIDE
PC CONTROL COMMAND TABLES
| AC  |     |     | Parameters: |
| --- | --- | --- | ----------- |
Sets or reads the internal antenna tuner status.
P
|  2 | 3 4 5 6 | 7 8 9 | 0   0:  RX-AT THRU |
| --- | ------- | ----- | ------------------- |
Set
  :  RX-AT IN
| A C P | P2 P3 ; |     | P2  |
| ------ | ------- | --- | --- |
  0:  TX-AT THRU
|  2  | 3 4 5 6 | 7 8 9 | 0             |
| ---- | ------- | ----- | -------------- |
| Read |         |       |   :  TX-AT IN |
| A C  | ;       |       | P3             |
  0:  Stop Tuning (Set)/ Tuning is stopped (Answer)
|  2 | 3 4 5 6 | 7 8 9 | 0  |
| --- | ------- | ----- | --- |
Answer   :  Start Tuning (Set)/ Tuning is active (Answer)
| A C P | P2 P3 ; |     |     |
| ------ | ------- | --- | --- |
•  The setting cannot be performed for RX IN/THRU
•  AT Tuning will not begin when using the TX THRU status.
•  To begin tuning, you must use command “AC”.
| AG Sets or reads the AF gain. |     |     | Parameters: |
| ----------------------------- | --- | --- | ----------- |
P
|  2 | 3 4 5 6 | 7 8 9 | 0   0:  Always 0 |
| --- | ------- | ----- | ----------------- |
Set
| A G P | P2 P2 P2 | ;   | P2  |
| ------ | -------- | --- | --- |
  000 (minimum) ~ 255 (maximum)
|  2 | 3 4 5 6 | 7 8 9 | 0  |
| --- | ------- | ----- | --- |
Read
| A G P | ;       |       |     |
| ------ | ------- | ----- | --- |
|  2    | 3 4 5 6 | 7 8 9 | 0  |
Answer
| A G P | P2 P2 P2 | ;   |     |
| ------ | -------- | --- | --- |

| AI Sets or reads the Auto Information (AI) function ON/ OFF. |     |     | Parameters: |
| ------------------------------------------------------------ | --- | --- | ----------- |
P
|  2    | 3 4 5 6 | 7 8 9 | 0   0:  AI OFF |
| ------ | ------- | ----- | --------------- |
| Set    |         |       |   2:  AI ON     |
| A I P | ;       |       |                 |
 2 3 4 5 6 7 8 9 0 •  When AI is ON, the respective response command is output
when the parameter is changed by the command with the
Read
| A I | ;   |     | response command. |
| --- | --- | --- | ----------------- |
•  AI turns OFF when the transceiver power is turned OFF.
|  2 | 3 4 5 6 | 7 8 9 | 0  |
| --- | ------- | ----- | --- |
Answer
| A I P | ;   |     |             |
| ------ | --- | --- | ----------- |
| AN     |     |     | Parameters: |
Selects the antenna connector ANT/ ANT2.
P
|  2    | 3 4 5 6 | 7 8 9 | 0   0:  ANT |
| ------ | ------- | ----- | ------------- |
| Set    |         |       |   :  ANT2    |
| A N P | P2 P3 ; |       |               |
  9:  No change
|  2 | 3 4 5 6 | 7 8 9 | 0 P2  |
| --- | ------- | ----- | ------ |
  0:  RX ANT is not used
Read
| A N | ;   |     |   :  RX ANT is used |
| --- | --- | --- | -------------------- |
  9:  No change
|  2 | 3 4 5 6 | 7 8 9 | 0  |
| --- | ------- | ----- | --- |
Answer P3
| A N P | P2 P3 ; |     |   0:  Drive Out OFF |
| ------ | ------- | --- | ------------------- |
  :  Drive Out ON
  9:  No change
•  When setting the command, enter only the parameters you are
changing.  For parameters you are not changing, enter “9”.
•  For a response command, parameter P, P2, and P3 cannot
be “9”.
– 3 –

PC CONTROL COMMAND REFERENCE GUIDE
| AS  |     |     | Parameters: |
| --- | --- | --- | ----------- |
Sets or reads the Auto Mode function parameters.
P
|  2 | 3 4 5 | 6 7 8 | 9 0   0:  Always 0 |
| --- | ----- | ----- | ------------------- |
P2
| A S P | P2 P2 P3 | P3 P3 P3 | P3                         |
| ------ | -------- | -------- | -------------------------- |
| Set    |          |          |   00 ~ 3:  Channel number |
P3
|  2 3 | 4 5 6 | 7 8 9 | 20  |
| -------- | -------- | -------- | --- |
  -digit Frequency in Hz (unused digits must be 0)
| P3 P3 P3 | P3 P3 P3 | P4 P5 | ; P4 (Mode (refer to the MD command) |
| -------- | -------- | ----- | ------------------------------------ |
  :  LSB
|  2    | 3 4 5 | 6 7 8 | 9 0      |
| ------ | ----- | ----- | --------- |
| Read   |       |       |   2:  USB |
| A S P | P2 P2 | ;     |   3:  CW  |
  4:  FM
|  2    | 3 4 5    | 6 7 8    | 9 0   5:  AM |
| ------ | -------- | -------- | ------------- |
| A S P | P2 P2 P3 | P3 P3 P3 | P3   6:  FSK  |
Answer   7:  CWR (CW Reverse)
|  2 3 | 4 5 6 | 7 8 9 | 20  |
| -------- | -------- | -------- | --- |
  9:  FSKR (FSK Reverse)
P5 (Data mode (refer to the DA command))
| P3 P3 P3 | P3 P3 P3 | P4 P5 | ;   |
| -------- | -------- | ----- | --- |
  0:  No Data mode
  :  Data mode
  (example: USB-DATA:  P4=2 / P5=)
Conditions when configuring:
•  You cannot set the channel to a frequency lower than the
frequency of the previous channel.
•  When the channel is set to a frequency higher than the next
channel, all subsequent channel frequencies that are lower
than the set frequency are changed to the frequency you just
set.
•  To reset all channels to their initial conditions, set them to to
9.5 MHz, LSB mode (DATA-OFF).
| BC  |     |     | Parameters: |
| --- | --- | --- | ----------- |
Sets or reads the Beat Cancel function status.
P
|  2 | 3 4 5 | 6 7 8 | 9 0   0:  Beat Cancel OFF |
| --- | ----- | ----- | -------------------------- |
Set
  :  Beat Cancel  ON
| B C P | ;     |       |   2:  Beat Cancel 2 ON |
| ------ | ----- | ----- | ---------------------- |
|  2    | 3 4 5 | 6 7 8 | 9 0                   |
Read
| B C | ;     |       |      |
| --- | ----- | ----- | ---- |
|  2 | 3 4 5 | 6 7 8 | 9 0 |
Answer
| B C P                         | ;   |     |             |
| ------------------------------ | --- | --- | ----------- |
| BD / BU Sets a frequency band. |     |     | Parameters: |
P (Band number)
|  2        | 3 4 5 | 6 7 8 | 9 0   00:  .8 MHz band |
| ---------- | ----- | ----- | ------------------------ |
| Set        |       |       |   0:  3.5 MHz band      |
| B D / U P | P ;  |       |                          |
  02:  7 MHz band
  03:  0 MHz band
  04:  4 MHz band
  05:  8 MHz band
  06:  2 MHz band
  07:  24 MHz band
  08:  28 MHz band
  09:  50 MHz band
  0:  GENE
•  Unlike previous models, this command no longer functions as
a conventional Band Down/ Band Up.
•  While the section setting Memory Channel is displayed, you
can use BD; to send the start frequency and BU; to send the
end frequency.
| BP  |     |     | Parameters: |
| --- | --- | --- | ----------- |
Adjusts the Notch Frequency of the Manual Notch Filter.
P
|  2 | 3 4 5 | 6 7 8 | 9 0   000 (minimum) ~ 27 (maximum) |
| --- | ----- | ----- | ------------------------------------ |
Set
| B P P | P P | ;     |      |
| ------ | ----- | ----- | ---- |
|  2    | 3 4 5 | 6 7 8 | 9 0 |
Read
| B P | ;     |       |      |
| --- | ----- | ----- | ---- |
|  2 | 3 4 5 | 6 7 8 | 9 0 |
Answer
| B P P | P P | ;   |     |
| ------ | ----- | --- | --- |
– 4 –

PC CONTROL COMMAND REFERENCE GUIDE
| BY  |     |     | Parameters: |     |     |     |     |     |     |
| --- | --- | --- | ----------- | --- | --- | --- | --- | --- | --- |
Reads the busy signal status.
P
|  2 | 3 4 5 6 | 7 8 | 9 0   0:  Not busy |     |     |     |     |     |     |
| --- | ------- | --- | ------------------- | --- | --- | --- | --- | --- | --- |
Read
  :  Busy
| B Y | ;   |     |     |     |     |     |     |     |     |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
P2
  0:  Always 0
|  2 | 3 4 5 6 | 7 8 | 9 0 |     |     |     |     |     |     |
| --- | ------- | --- | ---- | --- | --- | --- | --- | --- | --- |
Answer
| B Y P | P2 ; |     | • This command is used with Sky Command. |     |     |     |     |     |     |
| ------ | ---- | --- | ---------------------------------------- | --- | --- | --- | --- | --- | --- |
| CA     |      |     | Parameters:                              |     |     |     |     |     |     |
Sets and reads the CW TUNE function status.
P
|  2 | 3 4 5 6 | 7 8 9 | 0   0:  Cancels CW TUNE/ Inactive |     |     |     |     |     |     |
| --- | ------- | ----- | ---------------------------------- | --- | --- | --- | --- | --- | --- |
Set
  :  Starts CW TUNE/ Active
| C A P | ;       |       |     |     |     |     |     |     |     |
| ------ | ------- | ----- | --- | --- | --- | --- | --- | --- | --- |
|  2    | 3 4 5 6 | 7 8 9 | 0  |     |     |     |     |     |     |
Read
| C A | ;       |       |     |     |     |     |     |     |     |
| --- | ------- | ----- | --- | --- | --- | --- | --- | --- | --- |
|  2 | 3 4 5 6 | 7 8 9 | 0  |     |     |     |     |     |     |
Answer
| C A P                               | ;   |     |             |     |     |     |     |     |     |
| ------------------------------------ | --- | --- | ----------- | --- | --- | --- | --- | --- | --- |
| CG Sets and reads the Carrier Level. |     |     | Parameters: |     |     |     |     |     |     |
P
|  2 | 3 4 5 6 | 7 8 9 | 0   000 (minimum) ~ 00 (maximum) |     |     |     |     |     |     |
| --- | ------- | ----- | ---------------------------------- | --- | --- | --- | --- | --- | --- |
Set
| C G P | P P ; |       |     |     |     |     |     |     |     |
| ------ | ------- | ----- | --- | --- | --- | --- | --- | --- | --- |
|  2    | 3 4 5 6 | 7 8 9 | 0  |     |     |     |     |     |     |
Read
| C G | ;       |       |     |     |     |     |     |     |     |
| --- | ------- | ----- | --- | --- | --- | --- | --- | --- | --- |
|  2 | 3 4 5 6 | 7 8 9 | 0  |     |     |     |     |     |     |
Answer
| C G P | P P ; |     |     |     |     |     |     |     |     |
| ------ | ------- | --- | --- | --- | --- | --- | --- | --- | --- |
CH
| Operate the MULTI/CH encoder. |     |     | Parameters: |     |     |     |     |     |     |
| ----------------------------- | --- | --- | ----------- | --- | --- | --- | --- | --- | --- |
P
 2 3 4 5 6 7 8 9 0   0:  Move the MULTI/CH encoder  step up
| Set    |     |     |   :  Move the MULTI/CH encoder  step down |     |     |     |     |     |     |
| ------ | --- | --- | ------------------------------------------- | --- | --- | --- | --- | --- | --- |
| C H P | ;   |     |                                             |     |     |     |     |     |     |
CN
| Sets and reads the CTCSS frequency. |     |     | Parameters: |     |     |     |     |     |     |
| ----------------------------------- | --- | --- | ----------- | --- | --- | --- | --- | --- | --- |
P
|  2 | 3 4 5 6 | 7 8 9 | 0   00 ~ 4 |     |     |     |     |     |     |
| --- | ------- | ----- | ------------ | --- | --- | --- | --- | --- | --- |
Set
| C N P | P ;    |       |     |        |     |        |        |     |        |
| ------ | ------- | ----- | --- | ------ | --- | ------ | ------ | --- | ------ |
|        |         |       |     | Freq.  |     | Freq.  | Freq.  |     | Freq.  |
|        |         |       | No. |        | No. |        | No.    | No. |        |
|  2    | 3 4 5 6 | 7 8 9 | 0  | (Hz)   |     | (Hz)   | (Hz)   |     | (Hz)   |
Read
| C N | ;       |       | 00    | 67.0 |   | 97.4  | 22 4.3 | 33  | 206.5 |
| --- | ------- | ----- | ----- | ---- | --- | ----- | -------- | --- | ----- |
|  2 | 3 4 5 6 | 7 8 9 | 0 0 | 69.3 | 2  | 00.0 | 23 46.2 | 34  | 20.7 |
Answer
| C N P | P ; |     | 02  | 7.9 | 3  | 03.5 | 24 5.4 | 35  | 28. |
| ------ | ---- | --- | --- | ---- | --- | ----- | -------- | --- | ----- |
|        |      |     | 03  | 74.4 | 4  | 07.2 | 25 56.7 | 36  | 225.7 |
|        |      |     | 04  | 77.0 | 5  | 0.9 | 26 62.2 | 37  | 229. |
|        |      |     | 05  | 79.7 | 6  | 4.8 | 27 67.9 | 38  | 233.6 |
|        |      |     | 06  | 82.5 | 7  | 8.8 | 28 73.8 | 39  | 24.8 |
|        |      |     | 07  | 85.4 | 8  | 23.0 | 29 79.9 | 40  | 250.3 |
|        |      |     | 08  | 88.5 | 9  | 27.3 | 30 86.2 | 4  | 254. |
|        |      |     | 09  | 9.5 | 20  | 3.8 | 3 92.8 | —   | —     |
|        |      |     | 0  | 94.8 | 2  | 36.5 | 32 203.5 | —   | —     |
– 5 –

PC CONTROL COMMAND REFERENCE GUIDE
| CT  |     |     | Parameters: |     |     |     |
| --- | --- | --- | ----------- | --- | --- | --- |
Sets and reads the CTCSS function status.
P
|  2 | 3 4 5 | 6 7 8 | 9 0   0:  CTCSS OFF |     |     |     |
| --- | ----- | ----- | -------------------- | --- | --- | --- |
Set
  :  CTCSS ON
C T P ;
  2:  Cross Tone ON
|  2 | 3 4 5 | 6 7 8 | 9 0 |     |     |     |
| --- | ----- | ----- | ---- | --- | --- | --- |
Read •  If Tone or CTCSS is ON when Cross Tone is turned ON, they
| C T | ;     |       | will automatically turn OFF. |     |     |     |
| --- | ----- | ----- | ---------------------------- | --- | --- | --- |
|  2 | 3 4 5 | 6 7 8 | 9 0                         |     |     |     |
Answer
C T P ;
| DA Sets and reads the DATA mode. |     |     | Parameters: |     |     |     |
| -------------------------------- | --- | --- | ----------- | --- | --- | --- |
P
|  2 | 3 4 5 | 6 7 8 | 9 0   0:  DATA mode OFF |     |     |     |
| --- | ----- | ----- | ------------------------ | --- | --- | --- |
| Set |       |       |   :  DATA mode ON       |     |     |     |
D A P ;
 2 3 4 5 6 7 8 9 0 •  You can use this command in LSB, USB, and FM mode.  When
| Read |     |     | used in CW, FSK, or AM mode, an error occurs.          |     |     |     |
| ---- | --- | --- | ------------------------------------------------------ | --- | --- | --- |
| D A  | ;   |     | •  When used in any mode other than DATA mode, the P  |     |     |     |
parameter response is always 0.
|  2 | 3 4 5 | 6 7 8 | 9 0 |     |     |     |
| --- | ----- | ----- | ---- | --- | --- | --- |
Answer
D A P ;
DN / UP
| Emulates the microphone DWN and UP keys. |     |     | Parameters: |     |     |     |
| ---------------------------------------- | --- | --- | ----------- | --- | --- | --- |
P
|  2 | 3 4 5 | 6 7 8 | 9 0   00 ~ 99 |     |     |     |
| --- | ----- | ----- | -------------- | --- | --- | --- |
Set
| D / U N / P P | P ; |     |     |     |     |     |
| -------------- | ---- | --- | --- | --- | --- | --- |
•  If no P parameter is specified, the command is interpreted as
 step down (DN;) or  step up (UP;).
•  When setting the parameter from 0 to 99, the frequency is
adjusted by the specified step size.
•  In Memory mode and Quick Memory mode, the command with
no P parameter specified is treated as a Memory channel
down (DN;) or up (UP;) command.  With parameters, it is
treated as the frequency down or up command.
•  When setting the parameter to 00, the command is accepted,
but no changes occur.
| EM  |     |     | •  There are no parameters for this command. |     |     |     |
| --- | --- | --- | -------------------------------------------- | --- | --- | --- |
Sets the Emergency communication frequency mode.
•  The transceiver switches to the Emergency frequency after
|  2 | 3 4 5 | 6 7 8 | 9 0 sending this command. |     |     |     |
| --- | ----- | ----- | -------------------------- | --- | --- | --- |
Set •  This command is not available for E market versions (an error
| E M | ;   |     | occurs).    |     |     |     |
| --- | --- | --- | ----------- | --- | --- | --- |
| EX  |     |     | Parameters: |     |     |     |
Sets or reads the Menu.
P
|  2 | 3 4 5 | 6 7 8 | 9 0   000 ~ 087:  Menu number |     |     |     |
| --- | ----- | ----- | ------------------------------ | --- | --- | --- |
P2
| E X P | P P P2 | P2 P3 P4 | P5   00:  Always 00 |     |     |     |
| ------ | -------- | -------- | ------------------- | --- | --- | --- |
Set
P3
|  2 3 | 4 5 6 | 7 8 9 | 20  |     |     |     |
| -------- | -------- | -------- | --- | --- | --- | --- |
  0:  Always 0
| P5 P5 P5 | P5 P5 P5 | P5 ; | P4  |     |     |     |
| -------- | -------- | ---- | --- | --- | --- | --- |
  0:  Always 0
|  2  | 3 4 5 | 6 7 8 | 9 0 |     |     |     |
| ---- | ----- | ----- | ---- | --- | --- | --- |
| Read |       |       | P5   |     |     |     |
  String of alphanumeric characters for the Menu setting
| E X P | P P P2 | P2 P3 P4 | ;   |     |     |     |
| ------ | -------- | -------- | --- | --- | --- | --- |
  (variable length)
|  2 | 3 4 5 | 6 7 8 | 9 0 |     |     |     |
| --- | ----- | ----- | ---- | --- | --- | --- |
•  Refer to the following table for the menus corresponding to
E X P P P P2 P2 P3 P4 P5 parameter P, and the available settings corresponding to
| Answer   |          |          | parameter P5.          |     |     |     |
| -------- | -------- | -------- | ---------------------- | --- | --- | --- |
|  2 3 | 4 5 6 | 7 8 9 | 20                     |     |     |     |
| P5 P5 P5 | P5 P5 P5 | P5 ;     |                        |     |     |     |
| Menu     |          |          | Command Parameter (P5) |     |     |     |
Function
(P1)
|                        | 0   | 1 2 | 3 4 5 | 6 7 | 8 9 | 10 ~ |
| ---------------------- | --- | --- | ----- | --- | --- | ---- |
| 000 Display brightness | OFF |  2 | 3 4 5 | 6   |     |      |
| 00 Key illumination   |    | 2   |       |     |     |      |
Panel key response for
| 002 |    | 2 3 |     |     |     |     |
| --- | --- | --- | --- | --- | --- | --- |
double function
| 003 Beep volume | OFF |  2 | 3 4 5 | 6 7 | 8 9 |     |
| --------------- | --- | --- | ----- | --- | --- | --- |
– 6 –

PC CONTROL COMMAND REFERENCE GUIDE
Command Parameter (P5)
Menu
(P1) Function
|                             | 0 1     | 2 3 | 4 5 | 6 7 | 8 9 | 10 ~ |
| --------------------------- | ------- | --- | --- | --- | --- | ---- |
| 004 Sidetone volume         | OFF    | 2 3 | 4 5 | 6 7 | 8 9 |      |
| 005 Message playback volume | OFF    | 2 3 | 4 5 | 6 7 | 8 9 |      |
| 006 Voice guide volume      | OFF    | 2 3 | 4 5 | 6 7 |     |      |
| 007 Voice guide speed       | 0      | 2 3 | 4   |     |     |      |
| 008 Voice guide language    | EN JP   |     |     |     |     |      |
| 009 Auto announcement       | OFF ON  |     |     |     |     |      |
| 00 MHz step (MHz)          | 0. 0.5 |    |     |     |     |      |
Tuning control adjustment
| 0 | 250 500 | 000 |     |     |     |     |
| --- | ------- | ---- | --- | --- | --- | --- |
rate (Hz)
MULTI/CH control rounding
| 02 off process | OFF ON |     |     |     |     |     |
| --------------- | ------ | --- | --- | --- | --- | --- |
Dedicated step change inside
| 03 | OFF ON |     |     |     |     |     |
| --- | ------ | --- | --- | --- | --- | --- |
the BC band (AM)
MULTI/CH control step
| 04 change for SSB/CW/FSK  | 0.5  | 2.5 5 | 0  |     |     |     |
| -------------------------- | ----- | ----- | --- | --- | --- | --- |
(kHz)
| 05 MULTI/CH control step  | 5 6.25 | 0 2.5 | 5 20 | 25 30 | 50 00 |     |
| -------------------------- | ------ | ------- | ----- | ----- | ------ | --- |
change for AM (kHz)
MULTI/CH control step
| 06 | 5 6.25 | 0 2.5 | 5 20 | 25 30 | 50 00 |     |
| --- | ------ | ------- | ----- | ----- | ------ | --- |
change for FM (kHz)
Maximum number of Quick
| 07 | 3 5 | 0  |     |     |     |     |
| --- | --- | --- | --- | --- | --- | --- |
Memory channels
Temporary variable of the
| 08 standard memory frequency | OFF ON |     |     |     |     |     |
| ----------------------------- | ------ | --- | --- | --- | --- | --- |
Program Scan slow down
| 09 | OFF ON |     |     |     |     |     |
| --- | ------ | --- | --- | --- | --- | --- |
function
| 020 Program Scan slow down  | 00 200 | 300 400 | 500 |     |     |     |
| --------------------------- | ------- | ------- | --- | --- | --- | --- |
frequency range (Hz)
| 02 Program Scan hold  | OFF ON |     |     |     |     |     |
| ---------------------- | ------ | --- | --- | --- | --- | --- |
| 022 Scan Resume method | TO CO  |     |     |     |     |     |
| 023 Auto mode change   | OFF ON |     |     |     |     |     |
Following speed setting of
| 024 | 0  | 2 3 | 4   |     |     |     |
| --- | --- | --- | --- | --- | --- | --- |
AUTO NOTCH
SSB/AM Low Cut transmit
| 025 filter (Hz) | 0 00 | 200 300 | 400 500 |     |     |     |
| --------------- | ------ | ------- | ------- | --- | --- | --- |
SSB/AM High Cut transmit
| 026 | 2500 2600 | 2700 2800 | 2900 3000 |     |     |     |
| --- | --------- | --------- | --------- | --- | --- | --- |
filter (Hz)
| 027 SSB-DATA Low Cut transmit  | 0 00 | 200 300 | 400 500 |     |     |     |
| ------------------------------ | ------ | ------- | ------- | --- | --- | --- |
filter (Hz)
SSB-DATA High Cut transmit
| 028 | 2500 2600 | 2700 2800 | 2900 3000 |     |     |     |
| --- | --------- | --------- | --------- | --- | --- | --- |
filter (Hz)
Effective change of Speech
| 029 | SOFT HARD |     |     |     |     |     |
| --- | --------- | --- | --- | --- | --- | --- |
Processor
| 030 Transmit equalizer          | OFF HB | HB2 FP | BB BB2 | C U    |     |     |
| ------------------------------- | ------- | ------ | ------- | ------ | --- | --- |
| 03 Receive equalizer           | OFF HB | HB2 FP | BB BB2 | FLAT U |     |     |
| 032 Electronic keyer operation  | A B     |        |         |        |     |     |
mode
| 033 Insert keying ON/OFF    | OFF ON |     |     |     |     |             |
| --------------------------- | ------ | --- | --- | --- | --- | ----------- |
| Side tone/ pitch frequency  |        |     |     |     |     | up to 000  |
034 setting (Hz) 300 350 400 450 500 550 600 650 700 750 (steps of 50)
| 035 CW clipping (ms) |  2 | 4 6 |     |     |     |     |
| -------------------- | --- | --- | --- | --- | --- | --- |
up to 4.0
036 Keying weight ratio AUTO 2.5 2.6 2.7 2.8 2.9 3.0 3. 3.2 3.3
(steps of 0.)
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
| 04 Auto CW TX in SSB mode | OFF ON |     |     |     |     |     |
– 7 –

PC CONTROL COMMAND REFERENCE GUIDE
Command Parameter (P5)
Menu
(P1) Function
|     | 0 1 | 2 3 | 4 5 | 6 7 | 8 9 | 10 ~ |
| --- | --- | --- | --- | --- | --- | ---- |
Frequency correction for
| 042 | OFF ON |     |     |     |     |     |
| --- | ------ | --- | --- | --- | --- | --- |
changing SSB to CW mode
Break-in null configuration
| 043 at time of keying speed  | OFF ON |     |     |     |     |     |
| ---------------------------- | ------ | --- | --- | --- | --- | --- |
configuration
| 044 FSK shift               | 70 200   | 425 850 |       |     |     |     |
| --------------------------- | --------- | ------- | ----- | --- | --- | --- |
| 045 FSK keying polarity     | OFF ON    |         |       |     |     |     |
| 046 FSK tone frequency (Hz) | 275 225 |         |       |     |     |     |
| 047 Mic gain for FM         |  2       | 3       |       |     |     |     |
| 048 Power fine              | OFF ON    |         |       |     |     |     |
| 049 Time-out Timer          | OFF 3     | 5 0    | 20 30 |     |     |     |
Configuring the Transverter
| 050 | OFF  | 2   |     |     |     |     |
| --- | ----- | --- | --- | --- | --- | --- |
function and power down
TX hold when AT completes
| 05 the tuning                  | OFF ON |     |     |     |     |     |
| ------------------------------- | ------ | --- | --- | --- | --- | --- |
| 052 AT operation when receiving | OFF ON |     |     |     |     |     |
| 053 HF linear amplifier control | OFF   | 2 3 |     |     |     |     |
50 MHz linear amplifier
| 054 control            | OFF   | 2 3 |     |     |     |     |
| ---------------------- | ------ | --- | --- | --- | --- | --- |
| 055 Constant recording | OFF ON |     |     |     |     |     |
Voice/ message playback
| 056 | OFF ON |     |     |     |     |     |
| --- | ------ | --- | --- | --- | --- | --- |
repeat
| Voice/ message playback  |     |     |     |     |     | up to 60  |
| ------------------------ | --- | --- | --- | --- | --- | --------- |
057 repeat duratin (seconds) 0  2 3 4 5 6 7 8 9 (steps of )
| 058 Split transfer function | OFF ON |     |     |     |     |     |
| --------------------------- | ------ | --- | --- | --- | --- | --- |
Write split transfer data to
| 059 | OFF ON |     |     |     |     |     |
| --- | ------ | --- | --- | --- | --- | --- |
the VFO
| 060 Transmit inhibit | OFF ON |     |     |     |     |     |
| -------------------- | ------ | --- | --- | --- | --- | --- |
COM port communication
| 06 | 4800 9600 | 9200 38400 | 57600 5200 |     |     |     |
| --- | --------- | ----------- | ------------ | --- | --- | --- |
speed
| 062 USB port communication  | 4800 9600 | 9200 38400 | 57600 5200 |     |     |     |
| --------------------------- | --------- | ----------- | ------------ | --- | --- | --- |
speed
| 063 DATA modulation line         | ACC2 USB |     |     |     |     |     |
| -------------------------------- | -------- | --- | --- | --- | --- | --- |
| 064 USB audio input level        | 0       | 2 3 | 4 5 | 6 7 | 8 9 |     |
| 065 USB audio output level       | 0       | 2 3 | 4 5 | 6 7 | 8 9 |     |
| 066 ACC2 terminal AF input level | 0       | 2 3 | 4 5 | 6 7 | 8 9 |     |
ACC2 terminal AF output
| 067 | 0  | 2 3 | 4 5 | 6 7 | 8 9 |     |
| --- | --- | --- | --- | --- | --- | --- |
level
| 068 External AF output beep mix | OFF ON |     |     |     |     |     |
| ------------------------------- | ------ | --- | --- | --- | --- | --- |
| 069 DATA VOX                    | OFF ON |     |     |     |     |     |
up to 00
| 070 DATA VOX delay | 0 5 | 0 5 | 20 25 | 30 35 | 40 45 |     |
| ------------------ | --- | ----- | ----- | ----- | ----- | --- |
(steps of 5)
| 07 DATA VOX gain for USB  | 0  | 2 3 | 4 5 | 6 7 | 8 9 |     |
| -------------------------- | --- | --- | --- | --- | --- | --- |
audio input
DATA VOX gain for ACC2
| 072 | 0  | 2 3 | 4 5 | 6 7 | 8 9 |     |
| --- | --- | --- | --- | --- | --- | --- |
terminal input
| 073 PKS polarity change   | OFF ON |     |     |     |     |     |
| ------------------------- | ------ | --- | --- | --- | --- | --- |
| 074 Busy transmit inhibit | OFF ON |     |     |     |     |     |
CTCSS mute operation
| 075 |  2 |     |     |     |     |     |
| --- | --- | --- | --- | --- | --- | --- |
change
| 076 PSQ control signal logic  | LO OPEN |     |     |     |     |     |
| ----------------------------- | ------- | --- | --- | --- | --- | --- |
selection
PSQ control signal output
| 077 | OFF BSY | SQL SND | BSY-SND SQL-SND |     |     |     |
| --- | ------- | ------- | --------------- | --- | --- | --- |
condition
| 078 APO function (minutes) | OFF 60 | 20 80 |     |     |     |     |
| -------------------------- | ------ | ------- | --- | --- | --- | --- |
– 8 –

PC CONTROL COMMAND REFERENCE GUIDE
Command Parameter (P5)
Menu
(P1) Function
|     | 0   | 1 2 | 3 4 5 | 6 7 | 8 9 | 10 ~ |
| --- | --- | --- | ----- | --- | --- | ---- |
079 Panel PF A function
080 Panel PF B function
08
Mic PF  function
082 Mic  PF 2 function
00 ~ 99 (2-digit)
083 Mic  PF 3 function Refer to the TS-590S instruction manual for the numbers and functions.
084 Mic  PF 4 function
085 Mic  PF (DWN) function
086 Mic  PF (UP) function
087 Power on message Power on Message (up to 8 ASCII characters)
FA / FB Parameters:
Sets or reads the VFO A/ VFO B frequency.
P
|  2 | 3 4 5 | 6 7 8 | 9 0   Frequency ( digits in Hz) |     |     |     |
| --- | ----- | ----- | ---------------------------------- | --- | --- | --- |
F A / B P P P P P P P P •  For example, enter 000495000 for 4.95 MHz.  Blank digits
Set
must be entered as 0.
|  2 3 | 4 5 6 | 7 8 9 | 20   |     |     |     |
| -------- | -------- | -------- | ---- | --- | --- | --- |
| P P P | ;        |          |      |     |     |     |
|  2      | 3 4 5    | 6 7 8    | 9 0 |     |     |     |
Read
| F A / B    | ;        |          |      |     |     |     |
| ---------- | -------- | -------- | ---- | --- | --- | --- |
|  2        | 3 4 5    | 6 7 8    | 9 0 |     |     |     |
| F A / B P | P P P | P P P | P   |     |     |     |
Answer
|  2 3                         | 4 5 6 | 7 8 9 | 20          |     |     |     |
| -------------------------------- | -------- | -------- | ----------- | --- | --- | --- |
| P P P                         | ;        |          |             |     |     |     |
| FL Sets and reads the IF filter. |          |          | Parameters: |     |     |     |
P
|  2    | 3 4 5 | 6 7 8 | 9 0   :  IF Filter A |     |     |     |
| ------ | ----- | ----- | ---------------------- | --- | --- | --- |
| Set    |       |       |   2:  IF Filter B      |     |     |     |
| F L P | ;     |       |                        |     |     |     |
|  2    | 3 4 5 | 6 7 8 | 9 0                   |     |     |     |
Read
| F L | ;     |       |      |     |     |     |
| --- | ----- | ----- | ---- | --- | --- | --- |
|  2 | 3 4 5 | 6 7 8 | 9 0 |     |     |     |
Answer
| F L P                                              | ;   |     |             |     |     |     |
| --------------------------------------------------- | --- | --- | ----------- | --- | --- | --- |
| FR / FT Selects or reads the VFO or Memory channel. |     |     | Parameters: |     |     |     |
P
|  2        | 3 4 5 | 6 7 8 | 9 0   0:  VFO A |     |     |     |
| ---------- | ----- | ----- | ---------------- | --- | --- | --- |
| Set        |       |       |   :  VFO B      |     |     |     |
| F R / T P | ;     |       |                  |     |     |     |
  2:  Memory Channel
|  2 | 3 4 5 | 6 7 8 | 9 0 |     |     |     |
| --- | ----- | ----- | ---- | --- | --- | --- |
Read •  When using the FR command to select VFO A or VFO B, the
F R / T ; selected VFO changes to the simplex state.  When using the
FT command, the selected VFO changes to the split state.
|  2 | 3 4 5 | 6 7 8 | 9 0 |     |     |     |
| --- | ----- | ----- | ---- | --- | --- | --- |
•  You cannot use the FT command to select Memory Channel
Answer mode.  Use only the FR command.
| F R / T P | ;   |     |             |     |     |     |
| ---------- | --- | --- | ----------- | --- | --- | --- |
| FS         |     |     | Parameters: |     |     |     |
Sets and reads the Fine Tuning function status.
P
|  2 | 3 4 5 | 6 7 8 | 9 0   0:  Fine Tuning function OFF |     |     |     |
| --- | ----- | ----- | ----------------------------------- | --- | --- | --- |
Set
  :  Fine Tuning function ON
| F S P | ;     |       |      |     |     |     |
| ------ | ----- | ----- | ---- | --- | --- | --- |
|  2    | 3 4 5 | 6 7 8 | 9 0 |     |     |     |
Read
| F S | ;     |       |      |     |     |     |
| --- | ----- | ----- | ---- | --- | --- | --- |
|  2 | 3 4 5 | 6 7 8 | 9 0 |     |     |     |
Answer
| F S P | ;   |     |     |     |     |     |
| ------ | --- | --- | --- | --- | --- | --- |
– 9 –

PC CONTROL COMMAND REFERENCE GUIDE
| FV  |     |     | Parameters: |
| --- | --- | --- | ----------- |
Verifies the Firmware version.
P
 2 3 4 5 6 7 8 9 0   Reads out the character string of the firmware version.
Read
| F V | ;   |     |     |
| --- | --- | --- | --- |
•  For example, for firmware version .00, it reads “FV.00;”.
|  2 | 3 4 5 6 | 7 8 9 | 0  |
| --- | ------- | ----- | --- |
Answer
| F V P                                        | P P P | ;   |             |
| --------------------------------------------- | -------- | --- | ----------- |
| FW Sets or reads the DSP filtering bandwidth. |          |     | Parameters: |
P
|  2 | 3 4 5 6 | 7 8 9 | 0   0000 ~ 9999 (in Hz) |
| --- | ------- | ----- | ------------------------ |
Set
| F W P | P P P | ;   |     |
| ------ | -------- | --- | --- |
CW:
•  0050, 0080, 000, 050, 0200, 0250, 0300, 0400, 0500, 0600,
|  2  | 3 4 5 6 | 7 8 9 | 0                     |
| ---- | ------- | ----- | ---------------------- |
| Read |         |       | 000, 500, 2000, 2500 |
| F W  | ;       |       |                        |
•  An entered value of 0049 or lower results in 0050 being
entered.  An entered value of any other number not listed will
|  2 | 3 4 5 6 | 7 8 9 | 0  |
| --- | ------- | ----- | --- |
result in the closest lower value being entered (for example,
Answer 400 will revert to 000). A value of 250 or higher results in
| F W P | P P P | ;   |     |
| ------ | -------- | --- | --- |
2500 being entered.
FSK:
•  0250, 0500, 000, 500
•  An entered value of 0249 or lower results in 0250 being
entered.  An entered value of any other number not listed will
result in the closest lower value being entered (for example,
400 will revert to 000). A value of 50 or higher results in
500 being entered.
FM: (Modulation degree setting)
•  0000 (Normal), 000 (Narrow)
•  Use the SH and SL commands to change the slope tune for
SSB/AM/FM.
•  The FW command cannot be used in SSB or AM mode (an
error tone will sound).
•  When entering an unused number, the closest lower value will
be automatically entered
| GC  |     |     | Parameters: |
| --- | --- | --- | ----------- |
Sets or reads the AGC.
P
|  2    | 3 4 5 6 | 7 8 9 | 0   0:  AGC Off |
| ------ | ------- | ----- | ---------------- |
| Set    |         |       |   :  AGC Slow   |
| G C P | ;       |       |                  |
  2:  AGC Fast
3:  AGC Off ? On (AGC returns to its Slow/Fast status before
|  2  | 3 4 5 6 | 7 8 9 | 0              |
| ---- | ------- | ----- | --------------- |
| Read |         |       |   turning Off.) |
| G C  | ;       |       |                 |
•  This command cannot be performed in FM mode (an error
|  2 | 3 4 5 6 | 7 8 9 | 0 sounds). |
| --- | ------- | ----- | ----------- |
Answer
•  Entering a P parameter value of 4 or higher causes an error
| G C P | ;   |     |     |
| ------ | --- | --- | --- |
tone to sound.
•  A P parameter value of 3 is used only for turning AGC On.
•  While AGC is On, entering a P parameter value of 3 will not
change the AGC status.
| GT  |     |     | Parameters: |
| --- | --- | --- | ----------- |
Sets or reads the AGC time constant.
P
|  2 | 3 4 5 6 | 7 8 9 | 0   0 ~ 20 (in steps of ) |
| --- | ------- | ----- | ---------------------------- |
Set
G T P P ; •  Entering a P parameter value of 00 results in 0 being
entered and entering a P parameter value higher than 20
|  2  | 3 4 5 6 | 7 8 9 | 0                           |
| ---- | ------- | ----- | ---------------------------- |
| Read |         |       | results in 20 being entered. |
G T ; •  If AGC is OFF or while in FM mode, the GT command cannot
be read (an error tone sounds).
|  2 | 3 4 5 6 | 7 8 9 | 0  |
| --- | ------- | ----- | --- |
Answer
| G T P                              | P ; |     |             |
| ----------------------------------- | ---- | --- | ----------- |
| ID Reads the transceiver ID number. |      |     | Parameters: |
P
|  2 | 3 4 5 6 | 7 8 9 | 0  |
| --- | ------- | ----- | --- |
  02:  TS-590S
Read
| I D | ;       |       |     |
| --- | ------- | ----- | --- |
|  2 | 3 4 5 6 | 7 8 9 | 0  |
Answer
| I D P | P P ; |     |     |
| ------ | ------- | --- | --- |
– 0 –

PC CONTROL COMMAND REFERENCE GUIDE
| IF  |     |     | Parameters: |
| --- | --- | --- | ----------- |
Reads the transceiver status.
P
 2 3 4 5 6 7 8 9 0    digit displayed frequency (for example, 000475000 is
| Read |     |     |   4.75 MHz) |
| ---- | --- | --- | ------------- |
| I F  | ;   |     | P2            |
  Spaces (5)
|  2 | 3 4 5 | 6 7 8 | 9 0 |
| --- | ----- | ----- | ---- |
P3
| I F P | P P P | P P P | P   RIT/XIT frequency ±9990 Hz |
| ------ | -------- | -------- | ------------------------------- |
P4
|  2 | 3 4 5 | 6 7 8 9 | 20   0:  RIT OFF |
| ----- | -------- | ----------- | ---------------- |
  :  RIT ON
| P P P | P2 P2 P2 | P2 P2 P3 | P3  |
| -------- | -------- | -------- | --- |
P5
Answer
| 2 22 | 23 24 25 | 26 27 28 29 | 30   0:  XIT OFF |
| ----- | -------- | ----------- | ---------------- |
  :  XIT ON
| P3 P3 P3 | P4 P5 P6 | P7 P7 P8 | P9  |
| -------- | -------- | -------- | --- |
P6, P7
  Memory channel number (refer to the MC command)
| 3 32 | 33 34 35 | 36 37 38 39 | 40  |
| ----- | -------- | ----------- | --- |
P8
| P0 P P2 | P3 P4 P4 | P5 ; |   0:  RX |
| ----------- | ----------- | ----- | -------- |
  :  TX
P9
  Operating mode (refer to the MD command)
P0
  Function (refer to the FR/FT commands)
P
  Scan status (refer to the SC command)
P2
  0:  Simplex operation
  :  Split operation
P3
  0:  OFF
  :  Tone ON
  2:  CTCSS ON
  3:  Cross Tone ON
P4
  00 ~ 42:  Tone/ CTCSS frequency (refer to the TN/CN
  commands)
  When Tone is ON, this number is the Tone frequency.  When
  CTCSS is ON, this number is the CTCSS frequency.  When
  Cross Tone is ON, the transceiver transmits on the Tone
  frequency and receives on the CTCSS frequency.  When OFF,
   it shows the Tone frequency.
P5
  0:  Always 0
•  While the Auto Information (AI) function is ON, a response is
automatically sent when the RIT/XIT frequency is changed or
the Memory channel frequency is changed.
•  The IF command cannot read the transceiver status while it is
in Data mode.
| IS  |     |     | Parameters: |
| --- | --- | --- | ----------- |
Sets and reads the DSP Filter Shift.
P
|  2 | 3 4 5 | 6 7 8 | 9 0   Always a space |
| --- | ----- | ----- | --------------------- |
Set
P2
| I S P | P2 P2 P2 | P2 ; |     |
| ------ | -------- | ---- | --- |
  0000 ~ 9999 (in Hz)
|  2  | 3 4 5 | 6 7 8 | 9 0 |
| ---- | ----- | ----- | ---- |
| Read |       |       | CW:  |
I S ; •  0300, 0350, 0400, 0450, 0500, 0550, 0600, 0650, 0700, 0750,
0800, 0850, 0900, 0950, 000
 2 3 4 5 6 7 8 9 0 •  An entered value of 0299 or lower results in 0300 being
Answer
I S P P2 P2 P2 P2 ; entered.  An entered value of any other number not listed will
result in the closest lower value being entered (for example,
0633 will revert to 0600). A value of 00 or higher results in
000 being entered.
•  Use the SH and SL commands to change the slope tune for
SSB/AM/FM/SSB DATA/FM DATA mode.
•  The IS command cannot be used in any mode other than CW/
CW-R (an error tone will sound).
–  –

PC CONTROL COMMAND REFERENCE GUIDE
| KS  |     |     | Parameters: |     |     |     |
| --- | --- | --- | ----------- | --- | --- | --- |
Sets and reads the Keying speed.
P
|  2 | 3 4 5 | 6 7 8 | 9 0   004 ~ 060 (in steps of ) |     |     |     |
| --- | ----- | ----- | -------------------------------- | --- | --- | --- |
Set
| K S P | P P | ;   |     |     |     |     |
| ------ | ----- | --- | --- | --- | --- | --- |
•  An entered value of 003 or lower results in 004 being
entered.  A value of 06 or higher results in 060 being entered.
|  2 | 3 4 5 | 6 7 8 | 9 0 |     |     |     |
| --- | ----- | ----- | ---- | --- | --- | --- |
Read
K S ;
|  2 | 3 4 5 | 6 7 8 | 9 0 |     |     |     |
| --- | ----- | ----- | ---- | --- | --- | --- |
Answer
| K S P                                                           | P P | ;   |             |     |     |     |
| ---------------------------------------------------------------- | ----- | --- | ----------- | --- | --- | --- |
| KY Converts the entered characters into morse code while keying. |       |     | Parameters: |     |     |     |
P
|  2 | 3 4 5 | 6 7 8 | 9 0    For Setting , always enter a space. |     |     |     |
| --- | ----- | ----- | -------------------------------------------- | --- | --- | --- |
   For Setting 2, entering 0 will cause Setting  to stop.  An error
| K Y P | P2 P2 P2 | P2 P2 P2 | P2  |     |     |     |
| ------ | -------- | -------- | --- | --- | --- | --- |
  will occur if any value other than 0 is entered.
|  2 3 | 4 5 6 | 7 8 9 | 20   0:  Character buffer space |     |     |     |
| -------- | -------- | -------- | ------------------------------- | --- | --- | --- |
| Set     |          |          |   :  No character buffer space |     |     |     |
| P2 P2 P2 | P2 P2 P2 | P2 P2 P2 | P2 P2                           |     |     |     |
   Enter a character string for keying.
| 2 22 23 | 24 25 26 | 27 28 29 | 30  |     |     |     |
| -------- | -------- | -------- | --- | --- | --- | --- |
   The characters listed in the following table can be entered.
| P2 P2 P2 | P2 P2 P2 | P2 ;  |      |       |       |     |
| -------- | -------- | ----- | ---- | ----- | ----- | --- |
|          |          |       | A B  | C D E | F G H | I J |
|  2      | 3 4 5    | 6 7 8 | 9 0 |       |       |     |
| Set 2    |          |       | K L  | M N O | P Q R | S T |
K Y P ;
|      |       |       | U V  | W X Y | Z     |     |
| ---- | ----- | ----- | ---- | ----- | ----- | --- |
|  2  | 3 4 5 | 6 7 8 | 9 0 |       |       |     |
| Read |       |       | a b  | c d e | f g h | i j |
K Y ;
|        |       |       | k l  | m n o | p q r | s t |
| ------ | ----- | ----- | ---- | ----- | ----- | --- |
|  2    | 3 4 5 | 6 7 8 | 9 0 |       |       |     |
| Answer |       |       | u v  | w x y | z     |     |
K Y P ;
|     |     |     | 0      | 2 3 4  | 5 6 7 | 8 9 |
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
•  Parameter P2 has a fixed length of 24 bits.  Characters that
are left blank will be filled with spaces, but these spaces will
not be converted to morse code.  You can, however, prepare
an internal buffer that will allow you to send 25 or more
characters.
•  Although you can use lower-case letters as well as upper-
case letters for the P2 parameter, there is no distinction made
between them when sending the morse code.
| LK  |     |     | Parameters: |     |     |     |
| --- | --- | --- | ----------- | --- | --- | --- |
Sets and reads the Lock status.
P
|  2 | 3 4 5 | 6 7 8 | 9 0   0:  Lock OFF |     |     |     |
| --- | ----- | ----- | ------------------- | --- | --- | --- |
Set
  :  Lock ON
L K P P2 ;
P2
  0:  Always 0
|  2 | 3 4 5 | 6 7 8 | 9 0 |     |     |     |
| --- | ----- | ----- | ---- | --- | --- | --- |
Read
L K ;
|  2 | 3 4 5 | 6 7 8 | 9 0 |     |     |     |
| --- | ----- | ----- | ---- | --- | --- | --- |
Answer
L K P P2 ;
– 2 –

PC CONTROL COMMAND REFERENCE GUIDE
| LM  |     |     | Parameters: |
| --- | --- | --- | ----------- |
Sets and reads the VGS- electric keyer recording status.
P
 2 3 4 5 6 7 8 9 0   0:  Not recording (used only as response)
Set
  :  Channel 
| L M P | P2 ; |     |     |
| ------ | ---- | --- | --- |
  2:  Channel 2
  3:  Channel 3
|  2  | 3 4 5 | 6 7 8 9 | 0                            |
| ---- | ----- | ------- | ----------------------------- |
| Read |       |         |   4:  Channel 4               |
| L M  | ;     |         |   5:  RX (constant recording) |
P2
|  2 | 3 4 5 | 6 7 8 9 | 0  |
| --- | ----- | ------- | --- |
Answer   0:  Recording is inactive (recording stops by the setting
| L M P | P2 P3 P3 | P3 ; |   command) |
| ------ | -------- | ---- | ---------- |
  :  Recording is ready
  2:  Start recording (displays while recording by the response
  command)
P3
  000 ~ 00
When a recording is saved to Channels  and 2:
•  Shows the remaining recording time as 000 ~ 030 (seconds).
When a recording is saved to Channels 3 and 4:
•  Shows the remaining recording time as 000 ~ 05 (seconds).
CW message:
•  Shows the recording progress as 000 ~ 00 (%).
•  Entering a P parameter value other than those listed causes
an error.
•  When parameter P is set to 5, parameter P2 must be set to 2.
| MC Sets and reads the Memory Channel number. |     |     | Parameters: |
| -------------------------------------------- | --- | --- | ----------- |
P
 2 3 4 5 6 7 8 9 0   Sets the 00’s digit for the channel number
Set   When entering a setting command, enter 0 or a space for a
| M C P | P2 P2 | ;   |     |
| ------ | ----- | --- | --- |
  channel number less than 00.
 2 3 4 5 6 7 8 9 0   For a response command, a space is entered for a channel
  number less than 00.
Read
| M C | ;   |     |     |
| --- | --- | --- | --- |
P2
|  2 | 3 4 5 | 6 7 8 9 | 0  |
| --- | ----- | ------- | --- |
  00 ~ 99:  Two digit channel number
Answer
M C P P2 P2 ;   When the channel number is less than 0, both for setting and
  response commands, the first digit is “0”.
•  Channel numbers P00 ~ P09 are represented by 00 ~ 09.
| MD Sets and reads the operating mode status. |     |     | Parameters: |
| -------------------------------------------- | --- | --- | ----------- |
P
|  2    | 3 4 5 | 6 7 8 9 | 0   0:  None (setting failure) |
| ------ | ----- | ------- | ------------------------------- |
| Set    |       |         |   :  LSB                       |
| M D P | ;     |         |                                 |
  2:  USB
  3:  CW
|  2  | 3 4 5 | 6 7 8 9 | 0       |
| ---- | ----- | ------- | -------- |
| Read |       |         |   4:  FM |
| M D  | ;     |         |          |
  5:  AM
|  2 | 3 4 5 | 6 7 8 9 | 0   6:  FSK |
| --- | ----- | ------- | ------------ |
  7:  CW-R
Answer
| M D P | ;   |     |   8:  None (setting failure) |
| ------ | --- | --- | ---------------------------- |
  9:  FSK-R
| MF Sets and reads Menu A or B. |     |     | Parameters: |
| ------------------------------ | --- | --- | ----------- |
P
|  2    | 3 4 5 | 6 7 8 9 | 0   0:  Menu A |
| ------ | ----- | ------- | --------------- |
| Set    |       |         |   :  Menu B    |
| M F P | ;     |         |                 |
|  2    | 3 4 5 | 6 7 8 9 | 0              |
Read
| M F | ;     |         |     |
| --- | ----- | ------- | --- |
|  2 | 3 4 5 | 6 7 8 9 | 0  |
Answer
| M F P | ;   |     |     |
| ------ | --- | --- | --- |
– 3 –

PC CONTROL COMMAND REFERENCE GUIDE
| MG  |     |     | Parameters: |
| --- | --- | --- | ----------- |
Sets and reads the microphone gain.
P
|  2 | 3 4 5 | 6 7 8 | 9 0   000 ~ 00 (in steps of ) |
| --- | ----- | ----- | -------------------------------- |
Set
| M G P | P P | ;   |     |
| ------ | ----- | --- | --- |
•  An entered value of 0 or higher results in 00 being
entered.
|  2 | 3 4 5 | 6 7 8 | 9 0 |
| --- | ----- | ----- | ---- |
Read
| M G | ;     |       |      |
| --- | ----- | ----- | ---- |
|  2 | 3 4 5 | 6 7 8 | 9 0 |
Answer
| M G P                                                  | P P | ;   |             |
| ------------------------------------------------------- | ----- | --- | ----------- |
| ML Sets and reads the TX Monitor function output level. |       |     | Parameters: |
P
|  2    | 3 4 5 | 6 7 8 | 9 0   000:  TX Monitor is OFF  |
| ------ | ----- | ----- | ------------------------------- |
| Set    |       |       |   00 (minimum) ~ 009 (maximum) |
| M L P | P P | ;     |                                 |
 2 3 4 5 6 7 8 9 0 •  An entered value of 00 or higher results in 009 being
| Read |       |       | entered. |
| ---- | ----- | ----- | -------- |
| M L  | ;     |       |          |
|  2  | 3 4 5 | 6 7 8 | 9 0     |
Answer
| M L P | P P | ;   |     |
| ------ | ----- | --- | --- |
MR
| Reads the Memory channel data. |     |     | Parameters: |
| ------------------------------ | --- | --- | ----------- |
P
|  2    | 3 4 5    | 6 7 8 | 9 0   0:  Simplex |
| ------ | -------- | ----- | ------------------ |
| Read   |          |       |   :  Split        |
| M R P | P2 P3 P3 | :     |                    |
P2, P3
 2 3 4 5 6 7 8 9 0   Channel number (refer to the MC command)
P4
M R P P2 P3 P3 P4 P4 P4 P4   Frequency (depending on the P setting, unused high-end
  digits will become 0)
|  2 | 3 4 5 | 6 7 8 | 9 20 |
| ----- | -------- | -------- | ----- |
P5
P4 P4 P4 P4 P4 P4 P4 P5 P6 P7   Mode (depending on the P setting, refer to the MD command)
P6
2 22 23 24 25 26 27 28 29 30   Data mode (depending on the P setting, refer to the DA
Answer
  command)
| P8 P8 P9 | P9 P0 P0 | P0 P P2 | P3 |
| -------- | ---------- | ----------- | --- |
P7
| 3 32 | 33 34 35 | 36 37 38 | 39 40   0:  TONE/CTCSS OFF |
| ----- | -------- | -------- | -------------------------- |
  :  TONE ON
| P3 P3 P3 | P3 P3 P3 | P3 P3 P4 | P4   2:  CTCSS ON |
| ----------- | ----------- | ----------- | ------------------ |
  3:  Cross Tone ON
| 4 42 | 43 44 45 | 46 47 48 | 49 50 |
| ----- | -------- | -------- | ----- |
P8
P5 P6 P6 P6 P6 P6 P6 P6 P6 ;   Tone frequency (refer to the TN command)
P9
  CTCSS frequency (refer to the CN command)
P0
  000:  Always 000
P
  0:  Always 0
P2
  0:  Always 0
P3
  000000000:  Always 000000000
P4
  00:  FM Normal
  0:  FM Narrow
P5
  0:  Channel Lockout OFF
  :  Channel Lockout ON
P6
  Memory name (up to 8 digits)
•  When reading the simplex channel data or the receive
frequency of the split channel in receive mode, enter 0 for
parameter P.  When reading the transmit frequency of the
split channel in transmit mode, enter .
•  When reading the start frequency of a section defined channel,
enter 0 for parameter P.  When reading the end frequency,
enter .
•  If the selected channel is empty, P4 ~ P5 will be 0 and P6
will be blank.
– 4 –

PC CONTROL COMMAND REFERENCE GUIDE
MW Sets the Memory channel data. Parameters:
P
 2 3 4 5 6 7 8 9 0 0: Simplex
: Split
M W P P2 P3 P3 P4 P4 P4 P4
P2, P3
 2 3 4 5 6 7 8 9 20 Channel number (refer to the MC command)
P4
P4 P4 P4 P4 P4 P4 P4 P5 P6 P7 Frequency (depending on the P setting, unused high-end
digits will become 0)
2 22 23 24 25 26 27 28 29 30
P5
Set
P8 P8 P9 P9 P0 P0 P0 P P2 P3 Mode (depending on the P setting, refer to the MD command)
P6
3 32 33 34 35 36 37 38 39 40 Data mode (depending on the P setting, refer to the DA
command)
P3 P3 P3 P3 P3 P3 P3 P3 P4 P4
P7
4 42 43 44 45 46 47 48 49 50 0: TONE/CTCSS OFF
: TONE ON
P5 P6 P6 P6 P6 P6 P6 P6 P6 ; 2: CTCSS ON
3: Cross Tone ON
P8
Tone frequency (refer to the TN command)
P9
CTCSS frequency (refer to the CN command)
P0
000: Always 000
P
0: Always 0
P2
0: Always 0
P3
000000000: Always 000000000
P4
00: FM Normal
0: FM Narrow
P5
0: Channel Lockout OFF
: Channel Lockout ON
P6
Memory name (up to 8 digits)
• When registering a simplex channel, set parameter P to 0.
After setting P to 0, the channel becomes a simplex channel,
even if it was already a split channel.
• When registering a split channel, set parameter P to  (set the
transmission frequency and mode). The reception frequency
and mode are not updated at this time.
• When registering a section defined channel,set parameter P
to 0 to enter the Start frequency, then set P to  to set the End
frequency.
• When you have a blank channel selected, and set parameter
P to , the channel becomes a split channel. However,
the transmit and receive frequencies are the same, and the
transmit and receive modes are the same.
• When registering a section defined channel and parameter P
is set to , the Start and End frequencies are the same.
NB Sets and reads the Noise Blanker function status. Parameters:
P
 2 3 4 5 6 7 8 9 0 0: NB OFF
Set : NB ON
N B P ;
2: NB2 ON
 2 3 4 5 6 7 8 9 0
Read
N B ;
 2 3 4 5 6 7 8 9 0
Answer
N B P ;
– 5 –

PC CONTROL COMMAND REFERENCE GUIDE
| NL  |     |     | Parameters: |
| --- | --- | --- | ----------- |
Sets and reads the Noise Blanker level.
P
|  2 | 3 4 5 6 | 7 8 9 | 0   00 ~ 00 (in steps of ) |
| --- | ------- | ----- | ------------------------------ |
Set
| N L P | P P ; |     |     |
| ------ | ------- | --- | --- |
•  When NB is ON, it sets and reads the NB level.
•  When NB2 is ON, it sets and reads the NB2 level.
|  2 | 3 4 5 6 | 7 8 9 | 0  |
| --- | ------- | ----- | --- |
Read •  Entering a P parameter value of 000 results in 00 being
N L ; entered and entering a P parameter value higher than 00
results in 00 being entered.
 2 3 4 5 6 7 8 9 0 •  When NB is set to OFF, an error occurs.
Answer
| N L P | P P ; |     |             |
| ------ | ------- | --- | ----------- |
| NR     |         |     | Parameters: |
Sets and reads the Noise Reduction function status.
P
|  2 | 3 4 5 6 | 7 8 9 | 0   0:  NR OFF |
| --- | ------- | ----- | --------------- |
Set
  :  NR ON
| N R P | ;       |       |   2:  NR2 ON |
| ------ | ------- | ----- | ------------ |
|  2    | 3 4 5 6 | 7 8 9 | 0           |
Read
| N R | ;       |       |     |
| --- | ------- | ----- | --- |
|  2 | 3 4 5 6 | 7 8 9 | 0  |
Answer
| N R P                                     | ;   |     |             |
| ------------------------------------------ | --- | --- | ----------- |
| NT Sets and reads the Notch Filter status. |     |     | Parameters: |
P
|  2    | 3 4 5 6 | 7 8 9 | 0   0:  Notch OFF |
| ------ | ------- | ----- | ------------------ |
| Set    |         |       |   :  Auto Notch   |
| N T P | P2 ;    |       |                    |
  2:  Manual Notch
|  2  | 3 4 5 6 | 7 8 9 | 0 P2 (bandwidth of Manual Notch) |
| ---- | ------- | ----- | --------------------------------- |
| Read |         |       |   0:  Normal                      |
| N T  | ;       |       |                                   |
  :  Wide
|  2 | 3 4 5 6 | 7 8 9 | 0  |
| --- | ------- | ----- | --- |
•  When setting the command, parameter P2 is ignored unless
Answer
| N T P | P2 ; |     | parameter P is set to 2. |
| ------ | ---- | --- | ------------------------- |
•  When receiving a response, parameter P2 will always be 0
unless parameter P is 2.
| PA  |     |     | Parameters: |
| --- | --- | --- | ----------- |
Sets and reads the Pre-amplifier function status.
P
|  2    | 3 4 5 6 | 7 8 9 | 0   0:  Pre-amp OFF |
| ------ | ------- | ----- | -------------------- |
| Set    |         |       |   :  Pre-amp ON     |
| P A P | ;       |       |                      |
P2
|  2 | 3 4 5 6 | 7 8 9 | 0   0:  Always 0 |
| --- | ------- | ----- | ----------------- |
Read
| P A | ;       |       |     |
| --- | ------- | ----- | --- |
|  2 | 3 4 5 6 | 7 8 9 | 0  |
Answer
| P A P | P2 ; |     |             |
| ------ | ---- | --- | ----------- |
| PB     |      |     | Parameters: |
Sets and reads the voice and CW message playback status.
P
|  2 | 3 4 5 6 | 7 8 9 | 0   0:  Stops playback |
| --- | ------- | ----- | ----------------------- |
Set
  :  Playback Channel 
| P B P | ;   |     |   2:  Playback Channel 2 |
| ------ | --- | --- | ------------------------ |
  3:  Playback Channel 3
|  2  | 3 4 5 6 | 7 8 9 | 0                       |
| ---- | ------- | ----- | ------------------------ |
| Read |         |       |   4:  Playback Channel 4 |
| P B  | ;       |       |                          |
  5:  Playback constant recorded sound
 P2
|  2 | 3 4 5 6 | 7 8 9 | 0  |
| --- | ------- | ----- | --- |
Answer   Playback Channel
| P B P2 | P3 P4 P5 | ;   | P3 ~ P5 (Playback queueing buffer status) |
| ------ | -------- | --- | ----------------------------------------- |
  0:  None
  :  Channel 
  2:  Channel 2
  3:  Channel 3
  4:  Channel 4
  5:  Constant recorded sound
– 6 –

PC CONTROL COMMAND REFERENCE GUIDE
| PC  |     |     | Parameters: |
| --- | --- | --- | ----------- |
Sets and reads the output power.
P
|  2 | 3 4 5 | 6 7 8 9 | 0   005 ~ 00:  SSB/ CW/ FM/ FSK |
| --- | ----- | ------- | --------------------------------- |
Set
  005 ~ 025:  AM
| P C P | P P | ;   |     |
| ------ | ----- | --- | --- |
•  When the Power Fine function is On, the step size is  W.
|  2 | 3 4 5 | 6 7 8 9 | 0  |
| --- | ----- | ------- | --- |
Read •  When the Power Fine function is Off, the step size is 5 W.  In
P C ; this case, if an inappropriate value is entered, the value is
rounded down to the nearest 5’s value.  For example, when
 2 3 4 5 6 7 8 9 0 you enter a value of 093, it is rounded down to 090.
Answer
•  Entering a value lower than the minimum value results in the
P C P P P ; minimum value being entered and entering a value higher than
maximum value results in the maximum value being entered.
| PL  |     |     | Parameters: |
| --- | --- | --- | ----------- |
Sets and reads the Speech Processor input/output level.
P (Input level)
|  2 | 3 4 5 | 6 7 8 9 | 0   000 (minimum) ~ 00 (maximum) |
| --- | ----- | ------- | ---------------------------------- |
Set
P2 (Output level)
| P L P | P P P2 | P2 P2 ; |   000 (minimum) ~ 00 (maximum) |
| ------ | -------- | ------- | ------------------------------- |
|  2    | 3 4 5    | 6 7 8 9 | 0                              |
Read •  Entering a value of 0 or higher results in 00 being entered.
| P L | ;     |         |     |
| --- | ----- | ------- | --- |
|  2 | 3 4 5 | 6 7 8 9 | 0  |
Answer
| P L P                                                   | P P P2 | P2 P2 ; |             |
| -------------------------------------------------------- | -------- | ------- | ----------- |
| PR Sets and reads the Speech Processor function ON/ OFF. |          |         | Parameters: |
P
|  2    | 3 4 5 | 6 7 8 9 | 0   0:  Speech Processor OFF |
| ------ | ----- | ------- | ----------------------------- |
| Set    |       |         |   :  Speech Processor ON     |
| P R P | ;     |         |                               |
|  2    | 3 4 5 | 6 7 8 9 | 0                            |
Read
| P R | ;     |         |     |
| --- | ----- | ------- | --- |
|  2 | 3 4 5 | 6 7 8 9 | 0  |
Answer
| P R P | ;   |     |             |
| ------ | --- | --- | ----------- |
| PS     |     |     | Parameters: |
Sets and reads the Power ON/ OFF status.
P
|  2    | 3 4 5 | 6 7 8 9 | 0   0:  Power OFF |
| ------ | ----- | ------- | ------------------ |
| Set    |       |         |   :  Power ON     |
| P S P | ;     |         |                    |
  9:  Power OFF (low current mode)
|  2 | 3 4 5 | 6 7 8 9 | 0  |
| --- | ----- | ------- | --- |
•  When turning the power Off by setting the P parameter to 0,
Read
P S ; more current is consumed than if you turn the power Off by
operating the transceiver panel power switch.  However, you
 2 3 4 5 6 7 8 9 0 can switch the power back On without any special procedures,
Answer
using the PS command.
| P S P | ;   |     |     |
| ------ | --- | --- | --- |
•  When turning the power Off by setting the P parameter to 9,
the same amount of standby current is consumed as if you
turned the power Off by operating the transceiver panel power
switch.  In this case, to turn the power back On using the PS
command, you must perform the following procedure:
  )  When using hardware flow control, turn the flow control Off.
  2)  Send dummy data (;).
  3)  Wait for more than 200 ms.
  4)  Send “PS;” within 2 seconds of sending the dummy data.
QD
| Deletes the Quick Memory. |     |     | Parameters: |
| ------------------------- | --- | --- | ----------- |
No parameters are used with this command.
|  2 | 3 4 5 | 6 7 8 9 | 0  |
| --- | ----- | ------- | --- |
Set •  You cannot perform this command when Quick Memory mode
| Q D | ;   |     |     |
| --- | --- | --- | --- |
is OFF (an error occurs).
| QI Stores the settings in the Quick Memory. |     |     | Parameters: |
| ------------------------------------------- | --- | --- | ----------- |
No parameters are used with this command.
|  2 | 3 4 5 | 6 7 8 9 | 0  |
| --- | ----- | ------- | --- |
Set
| Q I | ;   |     |     |
| --- | --- | --- | --- |
– 7 –

PC CONTROL COMMAND REFERENCE GUIDE
| QR  |     |     | Parameters: |
| --- | --- | --- | ----------- |
Sets and reads the Quick Memory channel data.
P
|  2 | 3 4 5 | 6 7 8 9 | 0   0:  Quick Memory OFF |
| --- | ----- | ------- | ------------------------- |
Set
  :  Quick Memory ON
| Q R P | P2 ; |     |     |
| ------ | ---- | --- | --- |
P2
  0 ~ 9:  Quick Memory channel number
|  2 | 3 4 5 | 6 7 8 9 | 0  |
| --- | ----- | ------- | --- |
Read
| Q R | ;   |     | •  If parameter P=0, set parameter P2 to 0.  |
| --- | --- | --- | --------------------------------------------- |
•  When configuring a value above the number of Quick Memory
 2 3 4 5 6 7 8 9 0 channels set by the menu, an error occurs.
Answer
Q R P P2 ; •  When specifying a blank channel, an error occurs.
| RA Sets and reads the RF Attenuator status. |     |     | Parameters: |
| ------------------------------------------- | --- | --- | ----------- |
P
|  2    | 3 4 5 | 6 7 8 9 | 0   00:  ATT OFF |
| ------ | ----- | ------- | ----------------- |
| Set    |       |         |   0:  ATT ON     |
| R A P | P ;  |         |                   |
P2
|  2 | 3 4 5 | 6 7 8 9 | 0   00:  Always 00 |
| --- | ----- | ------- | ------------------- |
Read
| R A | ;     |         |     |
| --- | ----- | ------- | --- |
|  2 | 3 4 5 | 6 7 8 9 | 0  |
Answer
| R A P | P P2 P2 | ;   |     |
| ------ | -------- | --- | --- |
RC
| Clears the RIT/XIT frequency. |     |     | Parameters: |
| ----------------------------- | --- | --- | ----------- |
No parameters are used with this command.
|  2 | 3 4 5 | 6 7 8 9 | 0  |
| --- | ----- | ------- | --- |
Set •  When the RIT/XIT function is ON, this command will clear the
| R C | ;   |     |     |
| --- | --- | --- | --- |
RIT/XIT frequency.
•  When the RIT/XIT funtion is OFF, an error occurs.
| Sets and reads the RIT/XIT frequency Up/ Down.  Also sets  |     |     | Parameters: |
| ---------------------------------------------------------- | --- | --- | ----------- |
RD / RU
| and reads the scan speed in Scan mode. |     |     | P  |
| -------------------------------------- | --- | --- | --- |
  00000 ~ 99999:  Frequency (in Hz)
|  2        | 3 4 5    | 6 7 8 9 | 0  |
| ---------- | -------- | ------- | --- |
| Set        |          |         | P2  |
| R D / U P | P P P | P ;    |     |
   ~ 9:  Scan speed
|  2 | 3 4 5 | 6 7 8 9 | 0 When Scan is OFF: |
| --- | ----- | ------- | -------------------- |
Read
R D / U ; •  This command is only used for the RIT/XIT frequency.
•  The RU command is used to increase the frequency and the
 2 3 4 5 6 7 8 9 0 RD command is used to decrease the frequency.
Answer •  When no value for parameter P is entered, the frequency is
| R D / U P2 | ;   |     |     |
| ---------- | --- | --- | --- |
adjusted by  step.
•  The RIT/XIT setting has a frequency range of +9.999 kHz ~
-9.999 kHz
When Scan is ON:
•  This command is used to set or read the scan speed.  When
the scan speed changes, a response is returned.
•  When no value for parameter P is entered, the current scan
speed is retrieved.
•  Enter “RDxxxxx;” to increase the scan speed (where “x” can be
any character).
•  Enter “RUxxxxx;” to increase the scan speed (where “x” can be
any character).
| RG Sets and reads the RF Gain status. |     |     | Parameters: |
| ------------------------------------- | --- | --- | ----------- |
P
|  2 | 3 4 5 | 6 7 8 9 | 0   000 ~ 255 (in steps of ) |
| --- | ----- | ------- | ------------------------------ |
Set
| R G P | P P | ;   |     |
| ------ | ----- | --- | --- |
•  Entering a value of 256 or higher results in 255 being entered.
|  2 | 3 4 5 | 6 7 8 9 | 0  |
| --- | ----- | ------- | --- |
Read
| R G | ;     |         |     |
| --- | ----- | ------- | --- |
|  2 | 3 4 5 | 6 7 8 9 | 0  |
Answer
| R G P | P P | ;   |     |
| ------ | ----- | --- | --- |
– 8 –

PC CONTROL COMMAND REFERENCE GUIDE
| RL  |     |     | Parameters: |
| --- | --- | --- | ----------- |
Sets and reads the Noise Reduction Level.
P (When NR is ON: reads the setting of the NR effective
|  2    | 3 4 5 | 6 7 8 9 | 0 level) |
| ------ | ----- | ------- | --------- |
| Set    |       |         |   0 ~ 0 |
| R L P | P ;  |         |           |
•  Entering a value of 00 results in 0 being entered.  Entering a
|  2  | 3 4 5 | 6 7 8 9 | 0                                                 |
| ---- | ----- | ------- | -------------------------------------------------- |
| Read |       |         | value of  or higher results in 0 being entered. |
| R L  | ;     |         |                                                    |
P (When NR2 is ON: reads the setting of the SPAC following
|  2 | 3 4 5 | 6 7 8 9 | 0 speed) |
| --- | ----- | ------- | --------- |
Answer
| R L P | P ; |     |   00 ~ 09 (2 ms ~ 20 ms, in steps of 2 ms) |
| ------ | ---- | --- | ------------------------------------------ |
•  When the Noise Reduction setting is OFF, an error occurs.
| RM  |     |     | Parameters: |
| --- | --- | --- | ----------- |
Sets and reads the Meter function.
P
 2 3 4 5 6 7 8 9 0   0:  No selection (selection cannot be made)
Set
  :  SWR
| R M P | ;   |     |     |
| ------ | --- | --- | --- |
  2:  COMP
  3:  ALC
|  2  | 3 4 5 | 6 7 8 9 | 0                                  |
| ---- | ----- | ------- | ----------------------------------- |
| Read |       |         | P2                                  |
| R M  | ;     |         |   0000 ~ 0030:  Meter value in dots |
|  2  | 3 4 5 | 6 7 8 9 | 0                                  |
Answer •  There are always three types of responses: SWR, COMP, and
ALC.
| R M P | P2 P2 P2 | P2 ; |     |
| ------ | -------- | ---- | --- |
•  The ALC meter value is output during VGS recording and
standby.
| RT  |     |     | Parameters: |
| --- | --- | --- | ----------- |
Sets and reads the RIT function status.
P
|  2    | 3 4 5 | 6 7 8 9 | 0   0:  RIT OFF |
| ------ | ----- | ------- | ---------------- |
| Set    |       |         |   :  RIT ON     |
| R T P | ;     |         |                  |
|  2    | 3 4 5 | 6 7 8 9 | 0               |
Read
| R T | ;     |         |     |
| --- | ----- | ------- | --- |
|  2 | 3 4 5 | 6 7 8 9 | 0  |
Answer
| R T P | ;   |     |             |
| ------ | --- | --- | ----------- |
| RX     |     |     | Parameters: |
Sets the receiver function status.
No parameters are used with this command.
|  2 | 3 4 5 | 6 7 8 9 | 0  |
| --- | ----- | ------- | --- |
Set
R X ; •  A response is output only when the AI function is working.
|  2 | 3 4 5 | 6 7 8 9 | 0  |
| --- | ----- | ------- | --- |
Answer
| R X                                         | ;   |     |             |
| ------------------------------------------- | --- | --- | ----------- |
| SC Sets and reads the Scan function status. |     |     | Parameters: |
P
|  2    | 3 4 5 | 6 7 8 9 | 0   0:  Scan OFF                                        |
| ------ | ----- | ------- | -------------------------------------------------------- |
| Set    |       |         |   :  Scan ON (VFO Scan, Memory Scan, Quick Memory Scan) |
| S C P | ;     |         |                                                          |
  4:  Tone Scan ON
|  2  | 3 4 5 | 6 7 8 9 | 0   5:  CTCSS Scan ON |
| ---- | ----- | ------- | ---------------------- |
| Read |       |         | P2                     |
| S C  | ;     |         |                        |
  0:  Scan OFF
  :  Scan ON (VFO Scan, Memory Scan, Quick Memory Scan)
|  2 | 3 4 5 | 6 7 8 9 | 0  |
| --- | ----- | ------- | --- |
  4:  Tone Scan ON
Answer
| S C P2 | P3 ; |     |   5:  CTCSS Scan ON |
| ------ | ---- | --- | ------------------- |
  7:  Program Scan ON
P3
  0:  Cancel the Slow Scan frequency point and outside the Slow
  Scan frequency range.
  :  Set the Slow Scan frequency point and inside the Slow Scan
  frequency range.
•  When parameter P= is sent, the transceiver performs either
Program Scan or VFO Scan depending on the VFO mode.  In
Quick Memory mode, it performs Quick Memory scan.
– 9 –

PC CONTROL COMMAND REFERENCE GUIDE
| SD  |     |     | Parameters: |
| --- | --- | --- | ----------- |
Sets and reads the CW break-in time delay.
P
|  2 | 3 4 5 | 6 7 8 9 | 0   0000 (ms):  Full break-in |
| --- | ----- | ------- | ------------------------------ |
Set
  0050 ~ 000 (ms) (in steps of 50)
| S D P | P P P | ;   |     |
| ------ | -------- | --- | --- |
•  An entered value of 00 or higher results in 000 being
|  2  | 3 4 5 | 6 7 8 9 | 0       |
| ---- | ----- | ------- | -------- |
| Read |       |         | entered. |
S D ; •  An entered value that does not match the 50 ms step value will
be rounded down to the nearest 50 ms step.
|  2 | 3 4 5 | 6 7 8 9 | 0  |
| --- | ----- | ------- | --- |
Answer
| S D P                                                    | P P P | ;   |             |
| --------------------------------------------------------- | -------- | --- | ----------- |
| SH / SL Sets and reads the slope tune bandwidth settings. |          |     | Parameters: |
P
|  2 | 3 4 5 | 6 7 8 9 | 0   00 ~ 99 |
| --- | ----- | ------- | ------------ |
Set
| S H / L P | P ; |     |     |
| ---------- | ---- | --- | --- |
•  The SH command is for the high-cut frequency and the SL
|  2 | 3 4 5 | 6 7 8 9 | 0 command is for the low-cut frequency. |
| --- | ----- | ------- | ---------------------------------------- |
Read •  In SSB Data mode, the SH command is used for Width and the
| S H / L | ;   |     | SL command is used for Shift. |
| ------- | --- | --- | ----------------------------- |
•  An entered value higher than the maximum value for each
|  2 | 3 4 5 | 6 7 8 9 | 0  |
| --- | ----- | ------- | --- |
entry type results in the maximum value being entered.
Answer
| S H / L P | P ; |     |     |
| ---------- | ---- | --- | --- |
SSB/FM/FM Data mode High-cut frequency (Hz)
00: 000, 0: 200, 02: 400, 03: 600, 04: 800, 05: 2000,
06: 2200, 07: 2400, 08: 2600, 09: 2800, 0: 3000, : 3400,
2: 4000, 3: 5000
SSB/FM/FM Data mode Low-cut frequency (Hz)
00: 0, 0: 50, 02: 00, 03: 200, 04: 300, 05: 400, 06: 500,
07: 600, 08: 700, 09: 800, 0: 900, : 000
AM mode High-cut frequency (Hz)
00: 2500, 0: 3000, 02: 4000, 03: 5000
AM mode Low-cut frequency (Hz)
00: 0, 0: 00, 02: 200, 03: 300
SSB Data mode band width (Hz)
00: 50, 0: 80, 02: 00, 03: 50, 04: 200, 05: 250, 06: 300,
07: 400, 08: 500, 09: 600, 0: 000, : 500, 2: 2000, 3: 2500
SSB Data mode Shift frequency (Hz)
00: 000, 0: 00, 02: 200, 03: 300, 04: 400, 05: 500,
06: 600, 07: 700, 08: 800, 09: 900, 0: 2000, : 200,
2: 220
| SM  |     |     | Parameters: |
| --- | --- | --- | ----------- |
Reads the S-meter value.
P
|  2 | 3 4 5 | 6 7 8 9 | 0   0:  Always 0 |
| --- | ----- | ------- | ----------------- |
Read
P2
| S M P | ;   |     |     |
| ------ | --- | --- | --- |
  0000 ~ 0030:  S-meter value
|  2 | 3 4 5 | 6 7 8 9 | 0  |
| --- | ----- | ------- | --- |
•  The P2 parameter value is the number of dots displayed on the
Answer meter.
| S M P | P2 P2 P2 | P2 ; |     |
| ------ | -------- | ---- | --- |
•  The SM command reads the S-meter during reception and the
RF (power) meter during transmission.
| SQ  |     |     | Parameters: |
| --- | --- | --- | ----------- |
Sets and reads the squelch value.
P
|  2    | 3 4 5    | 6 7 8 9 | 0   0:  Always 0 |
| ------ | -------- | ------- | ----------------- |
| Set    |          |         | P2                |
| S Q P | P2 P2 P2 | ;       |                   |
  000 ~ 255 (in steps of ):  Squelch level
|  2 | 3 4 5 | 6 7 8 9 | 0  |
| --- | ----- | ------- | --- |
Read •  An entered value of 256 or higher results in 255 being
| S Q P | ;     |         | entered. |
| ------ | ----- | ------- | -------- |
|  2    | 3 4 5 | 6 7 8 9 | 0       |
Answer
| S Q P                     | P2 P2 P2 | ;   |             |
| -------------------------- | -------- | --- | ----------- |
| SR Resets the transceiver. |          |     | Parameters: |
P
|  2 | 3 4 5 | 6 7 8 9 | 0   :  VFO reset |
| --- | ----- | ------- | ------------------ |
Set
| S R P | ;   |     |   2:  Full reset |
| ------ | --- | --- | ---------------- |
•  An entered value other than those listed results in an error.
– 20 –

PC CONTROL COMMAND REFERENCE GUIDE
SS Sets and reads the Program Slow Scan frequency. Parameters:
P
 2 3 4 5 6 7 8 9 0 0 ~ 9: Memory channel number for Program Slow Scan
P2
S S P P2 P3 P3 P3 P3 P3 P3
0 ~ 4: Slow down frequency spot
Set
 2 3 4 5 6 7 8 9 20 P3
Slow down frequency ( digits in Hz)
P3 P3 P3 P3 P3 ;
• If no point frequency has been set, parameter P3 is all 0’s.
 2 3 4 5 6 7 8 9 0
Read • If parameter P3 is set to all 0’s, the point frequency set for
S S P P2 ; parameter P2 is deleted.
• Other than when deleting parameter P3, you cannot set a
 2 3 4 5 6 7 8 9 0 frequency exceeding the section selected channel lower/upper
frequency limits.
S S P P2 P3 P3 P3 P3 P3 P3
• If a P2 parameter is skipped (not entered sequentially from 0 to
Answer
4), the parameter will not be accepted.
 2 3 4 5 6 7 8 9 20
• If the specified P parameter is an empty Memory channel, the
P3 P3 P3 P3 P3 ; SS command becomes invalid.
• When the AI function is ON, all slow scan points of the current
Memory channel are output.
• When the AI function is ON and the status of the slow scan
points changes (newly registered or deleted points), all slow
scan points are output.
• In each section selected channel, when multiple slow scan
point frequencies are set up, if you delete a frequency from
one of the slow scan point numbers, the remaining point
frequencies are renumbered with slow scan point numbers,
starting from 0.
Example:
The following table lists point numbers and their respective
frequency settings, before deleting any frequencies.
Slow Scan Point Number Slow Scan Point Frequency
(P2) (before deletion)
0 4.0 (MHz)
 4. (MHz)
2 4.2 (MHz)
3 4.3 (MHz)
4 4.35 (MHz)
If Slow Scan Point number  is deleted, numbers 2 ~ 4 step up
one spot to fill in spots  ~ 3, leaving spot 4 empty.
Slow Scan Point Number Slow Scan Point Frequency
(P2) (after deletion)
0 4.0 (MHz)
 4.2 (MHz)
2 4.3 (MHz)
3 4.35 (MHz)
4 Empty
The Slow Scan Point frequencies following the deleted point
are read, and the empty point is written as a space (the
frequency is not set).
– 2 –

PC CONTROL COMMAND REFERENCE GUIDE
| SU  |     |     | Parameters: |     |     |     |     |
| --- | --- | --- | ----------- | --- | --- | --- | --- |
Sets and reads the Scan group.
P
 2 3 4 5 6 7 8 9 0   0:  Program Scan section defined memory setting
  :  Memory Scan group setting
| S U P | P2 P3 P4 | P5 P6 P7 | P8  |     |     |     |     |
| ------ | -------- | -------- | --- | --- | --- | --- | --- |
Set
P2 ~ P2
|  2 | 3 4 5 6 | 7 8 9 | 20  |     |     |     |     |
| ----- | ----------- | -------- | --- | --- | --- | --- | --- |
When Setting
| P9 P0 P | P2 ; |     |     |           | When Selecting the  |     |             |
| ---------- | ----- | --- | --- | --------- | ------------------- | --- | ----------- |
|            |       |     |     | Parameter |                     |     | the Memory  |
Program Scan Section
|  2 | 3 4 5 | 6 7 8 | 9 0 |     |     |     | Scan Group |
| --- | ----- | ----- | ---- | --- | --- | --- | ---------- |
Read
| S U P | ;     |       |      | P2  | The section set in Channel P0 |     | Group 0 |
| ------ | ----- | ----- | ---- | --- | ----------------------------- | --- | ------- |
|        |       |       |      | P3  | The section set in Channel P |     | Group  |
|  2    | 3 4 5 | 6 7 8 | 9 0 |     |                               |     |         |
S U P P2 P3 P4 P5 P6 P7 P8 P4 The section set in Channel P2 Group 2
Answer
 2 3 4 5 6 7 8 9 20 P5 The section set in Channel P3 Group 3
The section set in Channel P4
| P9 P0 P | P2 ; |     |     | P6  |                               |     | Group 4 |
| ---------- | ----- | --- | --- | --- | ----------------------------- | --- | ------- |
|            |       |     |     | P7  | The section set in Channel P5 |     | Group 5 |
|            |       |     |     | P8  | The section set in Channel P6 |     | Group 6 |
|            |       |     |     | P9  | The section set in Channel P7 |     | Group 7 |
|            |       |     |     | P0 | The section set in Channel P8 |     | Group 8 |
The section set in Channel P9
|     |     |     |     | P |          |     | Group 9 |
| --- | --- | --- | --- | --- | -------- | --- | ------- |
|     |     |     |     | P2 | Always 0 |     | Group P |

   0:  Unselected
  :  Selected
•  When parameters P2 ~ P2 are selected in the Memory Scan
group, unselecting them will configure All Channel Scan.
| SV  |     |     | Parameters: |     |     |     |     |
| --- | --- | --- | ----------- | --- | --- | --- | --- |
Performs the Memory Transfer function.
No parameters are used with this command.
|  2 | 3 4 5 | 6 7 8 | 9 0 |     |     |     |     |
| --- | ----- | ----- | ---- | --- | --- | --- | --- |
Set
| S V | ;   |     |             |     |     |     |     |
| --- | --- | --- | ----------- | --- | --- | --- | --- |
| TN  |     |     | Parameters: |     |     |     |     |
Sets and reads the Tone frequency.
P
|  2 | 3 4 5 | 6 7 8 | 9 0   00 ~ 42 (refer to the table below) |     |     |     |     |
| --- | ----- | ----- | ----------------------------------------- | --- | --- | --- | --- |
Set
| T N P | P ;  |       |      |        |        |        |        |
| ------ | ----- | ----- | ---- | ------ | ------ | ------ | ------ |
|        |       |       |      | Freq.  | Freq.  | Freq.  | Freq.  |
|        |       |       | No.  |        | No.    | No.    | No.    |
|  2    | 3 4 5 | 6 7 8 | 9 0 | (Hz)   | (Hz)   | (Hz)   | (Hz)   |
Read
|     |       |       | 00   | 67.0 |  97.4  | 22 4.3 | 33 206.5 |
| --- | ----- | ----- | ---- | ---- | -------- | -------- | -------- |
| T N | ;     |       |      |      |          |          |          |
|     |       |       | 0   | 69.3 | 2 00.0 | 23 46.2 | 34 20.7 |
|  2 | 3 4 5 | 6 7 8 | 9 0 |      |          |          |          |
Answer
|        |      |     | 02  | 7.9 | 3 03.5 | 24 5.4 | 35 28. |
| ------ | ---- | --- | --- | ---- | -------- | -------- | -------- |
| T N P | P ; |     |     |      |          |          |          |
|        |      |     | 03  | 74.4 | 4 07.2 | 25 56.7 | 36 225.7 |
|        |      |     | 04  | 77.0 | 5 0.9 | 26 62.2 | 37 229. |
|        |      |     | 05  | 79.7 | 6 4.8 | 27 67.9 | 38 233.6 |
|        |      |     | 06  | 82.5 | 7 8.8 | 28 73.8 | 39 24.8 |
|        |      |     | 07  | 85.4 | 8 23.0 | 29 79.9 | 40 250.3 |
|        |      |     | 08  | 88.5 | 9 27.3 | 30 86.2 | 4 254. |
|        |      |     | 09  | 9.5 | 20 3.8 | 3 92.8 | 42 750  |
|        |      |     | 0  | 94.8 | 2 36.5 | 32 203.5 | — —      |
•  An entered value of 43 or higher results in an error.
TO
| Sets and reads the Tone status. |     |     | Parameters: |     |     |     |     |
| ------------------------------- | --- | --- | ----------- | --- | --- | --- | --- |
P
|  2    | 3 4 5 | 6 7 8 | 9 0   0:  Tone OFF |     |     |     |     |
| ------ | ----- | ----- | ------------------- | --- | --- | --- | --- |
| Set    |       |       |   :  Tone ON       |     |     |     |     |
| T O P | ;     |       |                     |     |     |     |     |
|  2    | 3 4 5 | 6 7 8 | 9 0                |     |     |     |     |
Read
| T O | ;     |       |      |     |     |     |     |
| --- | ----- | ----- | ---- | --- | --- | --- | --- |
|  2 | 3 4 5 | 6 7 8 | 9 0 |     |     |     |     |
Answer
| T O P | ;   |     |     |     |     |     |     |
| ------ | --- | --- | --- | --- | --- | --- | --- |
– 22 –

PC CONTROL COMMAND REFERENCE GUIDE
| TS  |     |     | Parameters: |
| --- | --- | --- | ----------- |
Sets and reads the TF-Set status.
P
|  2 | 3 4 5 6 | 7 8 9 | 0   0:  TF-Set OFF |
| --- | ------- | ----- | ------------------- |
Set
  :  TF-Set ON
| T S P | ;       |       |     |
| ------ | ------- | ----- | --- |
|  2    | 3 4 5 6 | 7 8 9 | 0  |
Read
| T S | ;       |       |     |
| --- | ------- | ----- | --- |
|  2 | 3 4 5 6 | 7 8 9 | 0  |
Answer
| T S P                         | ;   |     |             |
| ------------------------------ | --- | --- | ----------- |
| TX Sets the transmission mode. |     |     | Parameters: |
P
 2 3 4 5 6 7 8 9 0   0:  SEND (normal transmission using the MIC input)
| Set    |     |     |   :  DATA SEND (ACC2/ USB input) |
| ------ | --- | --- | --------------------------------- |
| T X P | ;   |     |                                   |
  2:  TX Tune
|  2 | 3 4 5 6 | 7 8 9 | 0  |
| --- | ------- | ----- | --- |
Answer •  If no P parameter is specified, it is set to 0 (SEND).
| T X P | ;   |     |     |
| ------ | --- | --- | --- |
•  A response is output only when using the AI function.
| VD Sets and reads the VOX Delay time. |     |     | Parameters: |
| ------------------------------------- | --- | --- | ----------- |
P
|  2 | 3 4 5 6 | 7 8 9 | 0   0000 ~ 3000 ms (in steps of 50) |
| --- | ------- | ----- | ------------------------------------- |
Set
| V D P | P P P | ;   |     |
| ------ | -------- | --- | --- |
•  An entered value of 300 or higher results in 3000 being
|  2 | 3 4 5 6 | 7 8 9 | 0 entered. |
| --- | ------- | ----- | ----------- |
Read •  An entered value that does not match the 50 ms step value
| V D | ;       |       | will be rounded down to the nearest 50 ms step. |
| --- | ------- | ----- | ------------------------------------------------ |
|  2 | 3 4 5 6 | 7 8 9 | 0                                               |
Answer
| V D P | P P P | ;   |             |
| ------ | -------- | --- | ----------- |
| VG     |          |     | Parameters: |
Sets and reads the VOX Gain.
P
|  2 | 3 4 5 6 | 7 8 9 | 0   000 ~ 009 (in steps of ) |
| --- | ------- | ----- | ------------------------------ |
Set
| V G P | P P ; |     |     |
| ------ | ------- | --- | --- |
•  An entered value of 00 or higher results in 09 being
entered.
|  2 | 3 4 5 6 | 7 8 9 | 0  |
| --- | ------- | ----- | --- |
Read
| V G | ;       |       |     |
| --- | ------- | ----- | --- |
|  2 | 3 4 5 6 | 7 8 9 | 0  |
Answer
| V G P | P P ; |     |             |
| ------ | ------- | --- | ----------- |
| VR     |         |     | Parameters: |
Sets the Voice synthesis generation function.
P
|  2 | 3 4 5 6 | 7 8 9 | 0   0:  Auto (set P to 4 to cancel) |
| --- | ------- | ----- | ------------------------------------- |
Set
  :  VOICE 
| V R P | ;   |     |   2:  VOICE 2 |
| ------ | --- | --- | ------------- |
  3:  VOICE 3
  4:  Cancel
•  The cancel status is not retained when the transceiver power is
turned OFF.
VV
| Performs the VFO copy (A=B) function. |     |     | Parameters: |
| ------------------------------------- | --- | --- | ----------- |
No parameters are used with this command.
|  2 | 3 4 5 6 | 7 8 9 | 0  |
| --- | ------- | ----- | --- |
Set
| V V | ;   |     |     |
| --- | --- | --- | --- |
– 23 –

PC CONTROL COMMAND REFERENCE GUIDE
| VX  |     |     | Parameters: |
| --- | --- | --- | ----------- |
Sets and reads the VOX and Break-in function status.
P
|  2 | 3 4 5 | 6 7 8 | 9 0   0:  VOX OFF |
| --- | ----- | ----- | ------------------ |
Set
  :  VOX ON
| V X P | ;   |     |     |
| ------ | --- | --- | --- |
•  When transmitting the VX command in CW mode, the Break-in
|  2  | 3 4 5 | 6 7 8 | 9 0                                                    |
| ---- | ----- | ----- | ------------------------------------------------------- |
| Read |       |       | function is set and read, rather than the VOX function. |
| V X  | ;     |       |                                                         |
|  2  | 3 4 5 | 6 7 8 | 9 0                                                    |
Answer
| V X P                                    | ;   |     |             |
| ----------------------------------------- | --- | --- | ----------- |
| XI Reads the transmit frequency and mode. |     |     | Parameters: |
P
|  2  | 3 4 5 | 6 7 8 | 9 0   Frequency ( digits in Hz) |
| ---- | ----- | ----- | ---------------------------------- |
| Read |       |       | P2                                 |
| X I  | ;     |       |                                    |
  Transmission mode (refer to the MD command)
|  2 | 3 4 5 | 6 7 8 | 9 0 P3 |
| --- | ----- | ----- | ------- |
  0:  Data mode OFF
| X I P | P P P | P P P | P  |
| ------ | -------- | -------- | --- |
  :  Data mode ON
Answer P4
|  2 | 3 4 5 | 6 7 8 | 9 0 |
| --- | ----- | ----- | ---- |
  00:  Always 00
| P P P | P2 P3 P4 | P4 ; |     |
| -------- | -------- | ---- | --- |
•  When the transmit frequency changes across the HF zone
and the 50MHz range, the AI function automatically sends a
response when the transmission mode changes.
| Sets and reads the offset direction and frequency for the  |     |     | Parameters: |
| ---------------------------------------------------------- | --- | --- | ----------- |
XO
transverter mode. P (For the transceiver frequency, the transverter frequency can
be set in either direction)
|  2 | 3 4 5 | 6 7 8 | 9 0 |
| --- | ----- | ----- | ---- |
  0:  Plus direction
  :  Minus direction
| X O P | P2 P2 P2 | P2 P2 P2 | P2  |
| ------ | -------- | -------- | --- |
| Set    |          |          | P2  |
 2 3 4 5 6 7 8 9 20   Offset frequency in Hz ( digits in Hz)
| P2 P2 P2 | P2 ; |     |     |
| -------- | ---- | --- | --- |
•  When setting the offset frequency, the  Hz digit is set to 0.
|  2 | 3 4 5 | 6 7 8 | 9 0 |
| --- | ----- | ----- | ---- |
Read
| X O    | ;        |          |      |
| ------ | -------- | -------- | ---- |
|  2    | 3 4 5    | 6 7 8    | 9 0 |
| X O P | P2 P2 P2 | P2 P2 P2 | P2   |
Answer
|  2 3 | 4 5 6 | 7 8 9 | 20  |
| -------- | -------- | -------- | --- |
| P2 P2 P2 | P2 ;     |          |     |
XT
| Sets and reads the XIT function status. |     |     | Parameters: |
| --------------------------------------- | --- | --- | ----------- |
P
|  2    | 3 4 5 | 6 7 8 | 9 0   0:  XIT OFF |
| ------ | ----- | ----- | ------------------ |
| Set    |       |       |   :  XIT ON       |
| X T P | ;     |       |                    |
|  2    | 3 4 5 | 6 7 8 | 9 0               |
Read
| X T | ;     |       |      |
| --- | ----- | ----- | ---- |
|  2 | 3 4 5 | 6 7 8 | 9 0 |
Answer
| X T P | ;   |     |     |
| ------ | --- | --- | --- |
– 24 –

PC CONTROL COMMAND REFERENCE GUIDE
UR / UT Parameters:
Sets and reads the RX / TX equalizer.
P:  0 Hz level
|  2 | 3 4 5 | 6 7 8 | 9 0 P2:  300 Hz level |
| --- | ----- | ----- | ---------------------- |
P3:  600 Hz level
| U R / T P | P P2 P2 | P3 P3 | P4 P4 |
| ---------- | -------- | ----- | ----- |
P4:  900 Hz level
P5:  200 Hz level
|  2 | 3 4 5 | 6 7 8 | 9 20 P6:  500 Hz level |
| ----- | -------- | -------- | ------------------------ |
P7:  800 Hz level
| P5 P5 P6 | P6 P7 P7 | P8 P8 | P9 P9 |
| -------- | -------- | ----- | ----- |
P8:  200 Hz level
| Set   |          |          | P9:  2400 Hz level        |
| ----- | -------- | -------- | ------------------------- |
| 2 22 | 23 24 25 | 26 27 28 | 29 30 P0:  2700 Hz level |
P:  3000 Hz level
| P0 P0 P | P P2 P2 | P3 P3 | P4 P4 |
| ----------- | ----------- | ------- | ------- |
P2:  3300 Hz level
P3:  3600 Hz level
| 3 32 | 33 34 35 | 36 37 38 | 39 40 |
| ----- | -------- | -------- | ----- |
P4:  3900 Hz level
| P5 P5 P6 | P6 P7 P7 | P8 P8 | ; P5:  4200 Hz level |
| ----------- | ----------- | ------- | --------------------- |
P6:  4500 Hz level
P7:  4800 Hz level
|  2 | 3 4 5 | 6 7 8 | 9 0 |
| --- | ----- | ----- | ---- |
P8:  500 Hz level
Read
| U R / T | ;   |     |     |
| ------- | --- | --- | --- |
•  Each parameter has a range from 00 ~ 30 (where 00 is -24 dB
and each value increases the step by  dB, to a maximum of
|  2 | 3 4 5 | 6 7 8 | 9 0 |
| --- | ----- | ----- | ---- |
+6 dB at 30).  An entered value of 3 or higher results in an
| U R / T P | P P2 P2 | P3  | P4 P4 error.                                               |
| ---------- | -------- | --- | ---------------------------------------------------------- |
|            |          | P3  | •  When the equalizer is set to OFF through the Menu, you  |
cannot adjust the level using this command (an error occurs).
|  2 | 3 4 5 | 6 7 8 | 9 20 |
| ----- | -------- | -------- | ----- |
•  When the equalizer is set to anything other than OFF, through
the Menu, you can use this command to adjust the level.
| P5 P5 P6 | P6 P7 P7 | P8  | P9 P9                                                         |
| -------- | -------- | --- | ------------------------------------------------------------- |
|          |          | P8  | •  When the equalizer is set to “USER” through the Menu, the  |
Answer level you select will be stored in the transceiver memory.
| 2 22 | 23 24 25 | 26 27 28 | 29 30 |
| ----- | -------- | -------- | ----- |
•  When the AI function is ON, if any changes are made to the
equalizer settings, a response command is output.
| P0 P0 P | P P2 P2 | P3 P3  | P4 P4 |
| ----------- | ----------- | -------- | ------- |
| 3 32       | 33 34 35    | 36 37 38 | 39 40   |
| P5 P5 P6 | P6 P7 P7 | P8 P8  | ;       |
VS0
| Sets and reads the Visual Scan start/ stop/ pause status. |     |     | Parameters: |
| --------------------------------------------------------- | --- | --- | ----------- |
P
|  2 | 3 4 5  | 6 7 8 | 9 0   0:  Visual Scan OFF            |
| --- | ------ | ----- | ------------------------------------- |
| Set |        |       |   :  Visual Scan ON (while scanning) |
| V S | 0 P ; |       |                                       |
  2:  Visual Scan pause
 2 3 4 5 6 7 8 9 0   3:  Visual Scan restart (when paused) (set command only)
Read
V S 0 ; •  Visual Scan will not start when the AI function is OFF.
•  Visual Scan can only be used in VFO mode.
|  2 | 3 4 5 | 6 7 8 | 9 0 |
| --- | ----- | ----- | ---- |
•  You cannot start Visual Scan while transmitting.
Answer
V S 0 P ; •  During Visual Scan, reception is muted and the S meter will not
display signal strength.  (While paused, reception and the S
meter function normally.)
•  During Visual Scan, you cannot change the band, the VFO A/
B, the Memory Channel mode, or the Quick Memory Channel
mode.  Additionally, you cannot transmit.
•  When the transceiver power is turned OFF, Visual Scan will
also turn OFF.
– 25 –

PC CONTROL COMMAND REFERENCE GUIDE
VS1 Sets the Visual Scan center frequency. Parameters:
P
 2 3 4 5 6 7 8 9 0 Center frequency ( digits in Hz, unused high level digits are
set to 0)
V S  P P P P P P P
Set
• To read the center frequency, use the “VS3;” command.
 2 3 4 5 6 7 8 9 20
• The center frequency is stored in each band, and can be
P P P P ; changed using the Band Direct key.
Band Direct Key Default Value
[.8] .85 MHz
[3.5] 3.55 MHz
[7] 7.05 MHz
[0] 0.5 MHz
[4] 4.05 MHz
[8] 8.8 MHz
[2] 2.05 MHz
[24] 24.94 MHz
[28] 28.05 MHz
[50] 50.05 MHz
[GENE] 5.05 MHz
• Do not enter a frequency outside the reception frequency
range. An error will occur.
VS2 Sets the Visual Scan span. Parameters:
P
 2 3 4 5 6 7 8 9 0 0: 20 kHz (in steps of 00 Hz)
Set : 50 kHz (in steps of 250 Hz)
V S 2 P ;
2: 00 kHz (in steps of 500 Hz)
3: 200 kHz (in steps of  kHz)
4: 500 kHz (in steps of 2.5 kHz)
5:  MHz (in steps of 5 kHz)
6: 2 MHz (in steps of 0 kHz)
• To read the span, use the “VS3;” command.
• The span is stored in each band, and can be changed using
the Band Direct key.
Band Direct Key Default Value
[.8] 00 Hz
[3.5] 00 Hz
[7] 00 Hz
[0] 00 Hz
[4] 00 Hz
[8] 00 Hz
[2] 00 Hz
[24] 00 Hz
[28] 00 Hz
[50] 500 Hz
[GENE] 00 Hz
– 26 –

PC CONTROL COMMAND REFERENCE GUIDE
| VS3 Reads the Visual Scan upper/ lower/ center frequency, and  |     |     | Parameters: |
| -------------------------------------------------------------- | --- | --- | ----------- |
| span.                                                          |     |     | P          |
  Lower frequency ( digits in Hz)
|  2   | 3 4 5 | 6 7 8 | 9 0 |
| ----- | ----- | ----- | ---- |
| Read  |       |       | P2   |
| V S 3 | ;     |       |      |
  Center frequency ( digits in Hz)
P3
|  2   | 3 4 5    | 6 7 8    | 9 0   Upper frequency ( digits in Hz) |
| ----- | -------- | -------- | ---------------------------------------- |
| V S 3 | P P P | P P P | P P4 (span)                             |
  0:  20 kHz ±0 kHz (in steps of 00 Hz)
|  2 3 | 4 5 6 | 7 8 9 | 20  |
| -------- | -------- | -------- | --- |
  :  50 kHz ±25 kHz (in steps of 250 Hz)
  2:  00 kHz ±50 kHz (in steps of 500 Hz)
| P P P | P P2 P2 | P2 P2 P2 | P2  |
| -------- | -------- | -------- | --- |
  3:  200 kHz ±00 kHz (in steps of  kHz)
Answer
2 22 23 24 25 26 27 28 29 30   4:  500 kHz ±250 kHz (in steps of 2.5 kHz)
  5:   MHz ±500 kHz (in steps of 5 kHz)
| P2 P2 P2 | P2 P2 P3 | P3 P3 P3 | P3  |
| -------- | -------- | -------- | --- |
  6:  2 MHz ± MHz (in steps of 0 kHz)
| 3 32 33 | 34 35 36 | 37 38 39 | 40          |
| -------- | -------- | -------- | ----------- |
| P3 P3 P3 | P3 P3 P3 | P4 ;     |             |
| VS4      |          |          | Parameters: |
Reads the Visual Scan sweep frequency and signal level.
P
|  2   | 3 4 5 | 6 7 8 | 9 0   Sweep frequency ( digits in Hz) |
| ----- | ----- | ----- | ---------------------------------------- |
| Read  |       |       | P2 (signal level)                        |
| V S 4 | ;     |       |                                          |
  0000 ~ 0060
|  2   | 3 4 5    | 6 7 8    | 9 0 |
| ----- | -------- | -------- | ---- |
| V S 4 | P P P | P P P | P   |
Answer
|  2 3 | 4 5 6 | 7 8 9 | 20  |
| -------- | -------- | -------- | --- |
| P P P | P P2 P2 | P2 P2    | ;   |
– 27 –
