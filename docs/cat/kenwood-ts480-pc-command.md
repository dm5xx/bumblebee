PC CONTROL COMMAND
REFERENCE FOR THE
TS-480HX/ SAT TRANSCEIVER
© 2003/11/28
09 08 07 06 05 04 03 02 01 00

PC CONTROL COMMAND
ABOUT THIS REFERENCE CONTROL OPERATION
All descriptions in this PC CONTROL COMMAND Most computers handle data in the form of “bits” and
reference are for the users convenience only. “bytes”. A bit is the smallest piece of information that
KENWOOD will not support or warrantee this a computer can handle. A byte is composed of eight
documentation in any way. bits. This is the most convenient form for most
computer data. This data may be sent in the form of
HARDWARE DESCRIPTION either serial or parallel data strings. The parallel
method is faster but more complicated, while the
The TS-480 transceiver uses a full-duplex, serial method is slower and requires less complicated
asynchronous, serial interface for communicating equipment. The serial form is, therefore, a less
through the male 9-pin D-sub connector. Each data expensive alternative.
is constructed with 1 start bit, 8 data bits, and 1 stop
Serial data transmission uses time-division methods
bit (4800 bps must be configured as 2 stop bits). No
over a single line. Using a single line also offers the
parity is used. The pinout and the pin functions of the
advantage of reducing the number of errors due to
COM connector on the transceiver are shown below:
line noise.
Front view Only 3 lines are required theoretically for control of
the transceiver via the computer:
1 2 3 4 5 • Transmit data
• Receive data
6 7 8 9
• Ground
COM
From a practical standpoint, it is also necessary to
incorporate some means of controlling when this data
COM COM Pin Name Function transfer will occur. The computer and transceiver
I/O
Pin No.(Ref.: Computer) (Ref.: Transceiver) cannot be allowed to send data at the same time!
The required control is achieved by using the RTS
1 NC — —
and CTS lines. To interface between the TS-480
2 RXD Transmit data Output transceiver and a PC, use a commercially available
cable with a DB-9 female connector at each end.
3 TXD Receive data Input
Each connector pin must be connected to the same
4 NC — — pin number at the other end (a straight cable).
5 GND Signal ground To control the transceiver from a PC, utilize the
general purpose terminal program to send
6 NC — — commands to the tranceiver. The transceiver
7 RTS Receive enable Input responds the command accordingly.
8 CTS Transmit enable Output For example, the transceiver is placed into the
transmit mode whenever the character string “TX;” is
9 NC — — sent from the computer. The character string “TX;” is
called a PC control command.
You can further develop or create a script of the
RXD: Transmit data is serial data transferred from
commands using a macro function of the terminal
the transceiver to the computer.
program. Kenwood also provides the remote control
TXD: Receive data is serial data transferred from program, ARCP-480 at our Web site. You can
the computer to the transceiver. download the program for free and try it out on your
PC. Access http://www.kenwood.com/i/products/info/
GND: Signal ground pin amateur.html and follow the instructions.
RTS: This signal is applied to the transceiver. It is
used to inhibit transmit data from the transceiver
when the computer is not ready to receive data.
Transmit data is inhibited when the level is low.
CTS: This signal is applied from the transceiver. It
is used to inhibit transmit data from the computer
when the transceiver is not ready to receive data.
Transmit data is stopped when the level is low.
1

PC CONTROL COMMAND
COMPUTER CONTROL COMMANDS n Alphabetical Commands
A computer control command is composed of an A command consists of 2 alphabetical characters.
alphabetical command, various parameters, and the You may use either lower or upper case
terminator that signals the end of the control characters. The commands available for this
command. transceiver are listed in the PC Control Command
Tables from page 3.
EXAMPLE: Command to set VFO A to 7 MHz
n Parameters
FA 00007000000 ;
Parameters are used to specify information
necessary to implement the desired command.
The parameters to be used for each command are
Terminator predetermined. The number of digits assigned to
Parameters each parameter is also predetermined. Refer to
the Computer Control Commands and the PC
Alphabetical command
Control Command Tables to configure the
appropriate parameters.
Commands can be classified as shown below:
When configuring parameters, be careful not to
Input Set command make the following mistakes.
command (Sets a (correct parameter: “IS+1000”)
(Input to the particular condition)
transceiver) IS1000; Not enough parameters specified
Computer (No direction given for the IF shift)
Read command
control
commands (Reads an answer) IS+100; Not enough digits
Output (Only three frequency digits given)
Answer command
command
(Transmits a condition) IS + 1000; Unnecessary characters between
(From the
parameters
transceiver)
IS+10000; Too many digits
(Five frequency digits given)
For example, note the following in the case of the FA
command (Frequency of VFO A):
Note: If a particular parameter is not applicable to this
transceiver, the parameter digits should be filled using any
• To set the frequency to 7 MHz, the following
character except the ASCII control codes (00 to 1Fh) and the
command is sent from the computer to the terminator (;).
transceiver:
n Terminator
“FA00007000000;” (Set command)
To signal the end of a command, it is necessary to
• To read the frequency of VFO A, the following
use a semicolon (;). The digit where this special
command is sent from the computer to the
character must appear differs depending on the
transceiver:
command used.
“FA;” (Read command)
n Error Messages
• When the Read command above has been sent,
the following command is returned to the In addition to the Answer command, the
computer: transceiver can send the following error
messages.
“FA00007000000;” (Answer command)
Note: Error
Reason for Error
u Do not use the control characters 00 to 1Fh since they are either Message
ignored or cause a “?” answer.
u Program execution may be delayed while turning the Tuning ?; • Command syntax was incorrect.
control rapidly.
• Command was not executed due to
the current status of the transceiver
(even though the command syntax
was correct).
Note: Occasionally this message may not
appear due to microprocessor transients in the
transceiver.
E; A communication error occurred such
as an overrun or framing error during a
serial data transmission.
O; Receive data was sent but processing
was not completed.
2

PC CONTROL COMMAND
PC CONTROL COMMAND TABLES
| Setsorreadstheinternalantennatunerstatus. |     |     | Parameters: |
| ----------------------------------------- | --- | --- | ----------- |
AC
P1
0:RX-ATTHRU
| 1 2 3 | 4 5 | 6 7 8 9 | 10  |
| ----- | --- | ------- | --- |
1:RX-ATIN
Set
| A C P1 | P2 P3 | ;   | P2  |
| ------ | ----- | --- | --- |
0:TX-ATTHRU
| 1 2 3 | 4 5 | 6 7 8 9 | 10  |
| ----- | --- | ------- | --- |
1:TX-ATIN
Read
| A C | ;   |     | P3  |
| --- | --- | --- | --- |
0:Stoptuning(Set)/Tuningisstopped(Answer)
1 2 3 4 5 6 7 8 9 10 1:Starttuning(Set)/Tuningisactive(Answer)
Answer A C
| P1                       | P2 P3 | ;   |             |
| ------------------------ | ----- | --- | ----------- |
| AG SetsorreadstheAFgain. |       |     | Parameters: |
P1
| 1 2 3 | 4 5 | 6 7 8 9 | 10 0:Always0fortheTS-480. |
| ----- | --- | ------- | ------------------------- |
P2
Set
| A G P1 | P2 P2 | P2 ;    | 000(min.)~255(max.) |
| ------ | ----- | ------- | ------------------- |
| 1 2 3  | 4 5   | 6 7 8 9 | 10                  |
Read
| A G P1 | ;   |         |     |
| ------ | --- | ------- | --- |
| 1 2 3  | 4 5 | 6 7 8 9 | 10  |
Answer
| A G P1                                           | P2 P2 | P2 ; |             |
| ------------------------------------------------ | ----- | ---- | ----------- |
| SetsorreadstheAutoInformation(AI)functionON/OFF. |       |      | Parameters: |
AI
P1
0:AIOFF
| 1 2 3 | 4 5 | 6 7 8 9 | 10  |
| ----- | --- | ------- | --- |
1:OnlyoldAIformatisON
Set
| A I P1 | ;   |     | 2:OnlyextendedAIformatisON |
| ------ | --- | --- | -------------------------- |
3:BothformatsareON
| 1 2 3 | 4 5 | 6 7 8 9 | 10                                               |
| ----- | --- | ------- | ------------------------------------------------ |
| Read  |     |         | WhentheextendedAIformatisselected,thetransceiver |
| A I   | ;   |         | automaticallysendstheparameters.                 |
WhentheoldAIisONandtheIFparameterschange,the
1 2 3 4 5 6 7 8 9 10 transceiversendstheIFcommandevery1.5seconds.
| Answer |     |     | WhenthetransceiveristurnedOFF,theAIparameter |
| ------ | --- | --- | -------------------------------------------- |
| A I P1 | ;   |     |                                              |
becomes0.
| AN SelectstheantennaconnectorANT1/ANT2. |     |     | Parameters: |
| --------------------------------------- | --- | --- | ----------- |
P1
| 1 2 3 | 4 5 | 6 7 8 9 | 10 1:SelectsANT1 |
| ----- | --- | ------- | ---------------- |
2:SelectsANT2
Set
| A N P1 | ;   |         |     |
| ------ | --- | ------- | --- |
| 1 2 3  | 4 5 | 6 7 8 9 | 10  |
Read
| A N   | ;   |         |     |
| ----- | --- | ------- | --- |
| 1 2 3 | 4 5 | 6 7 8 9 | 10  |
Answer
| A N P1                                    | ;   |     |             |
| ----------------------------------------- | --- | --- | ----------- |
| SetsorreadstheAutoModefunctionparameters. |     |     | Parameters: |
AS
P1
0:Always0fortheTS-480.
| 1 2 3 | 4 5 | 6 7 8 9 | 10  |
| ----- | --- | ------- | --- |
P2
| A S P1   | P2 P2 | P3 P3 P3 P3 | P3 00~31:HF~50MHzband(32points) |
| -------- | ----- | ----------- | ------------------------------- |
| Set      |       |             | P3                              |
| 11 12 13 | 14 15 | 16 17 18 19 | 20                              |
FrequencyinHz(11-digit). Unuseddigit(s)mustbe0.
| P3 P3 P3 | P3 P3 | P3 P4 ; | P4  |
| -------- | ----- | ------- | --- |
0:Reserved
| 1 2 3 | 4 5 | 6 7 8 9 | 10 1:LSB |
| ----- | --- | ------- | -------- |
2:USB
Read A S
| P1  | P2 P2 | ;   | 3:CW |
| --- | ----- | --- | ---- |
4:FM
| 1 2 3 | 4 5 | 6 7 8 9 | 10  |
| ----- | --- | ------- | --- |
5:AM
| A S P1   | P2 P2 | P3 P3 P3 P3 | P3 6:FSK         |
| -------- | ----- | ----------- | ---------------- |
| Answer   |       |             | 7:CWR(CWReverse) |
| 11 12 13 | 14 15 | 16 17 18 19 | 20               |
8:Reserved
| P3 P3 P3 | P3 P3 | P3 P4 ; | 9:FSR(FSKReverse) |
| -------- | ----- | ------- | ----------------- |
3

PC CONTROL COMMAND
| SetsorreadstheBeatCancellerfunctionstatus. |     |     | Parameters: |
| ------------------------------------------ | --- | --- | ----------- |
BC
P1
0:BeatCancellerOFF
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
1:BeatCanceller1(BC1)ON
Set
| B C P1 | ;     |       | 2:BeatCanceller2(BC2)ON |
| ------ | ----- | ----- | ----------------------- |
| 1 2 3  | 4 5 6 | 7 8 9 | 10                      |
Read
| B C ; |       |       |     |
| ----- | ----- | ----- | --- |
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
Answer B C
P1 ;
| Movesdownthefrequencyband. |     |     | Parameters: |
| -------------------------- | --- | --- | ----------- |
BD
None
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
Set
| B D ; |       |       |     |
| ----- | ----- | ----- | --- |
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
Read
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
Answer
| Movesupthefrequencyband. |     |     | Parameters: |
| ------------------------ | --- | --- | ----------- |
BU
None
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
Set
| B U ; |       |       |     |
| ----- | ----- | ----- | --- |
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
Read
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
Answer
| BY Readsthebusysignalstatus. |     |     | Parameters: |
| ---------------------------- | --- | --- | ----------- |
P1
Transceiverstatus
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
0:Notbusy
Set
1:Busy
P2
1 2 3 4 5 6 7 8 9 10 Sub-receiverstatus(NotapplicablefortheTS-480)
| Read  |       |       | 0:Always0forTS-480. |
| ----- | ----- | ----- | ------------------- |
| B Y ; |       |       |                     |
| 1 2 3 | 4 5 6 | 7 8 9 | 10                  |
Answer
| B Y P1                                           | P2 ; |     |             |
| ------------------------------------------------ | ---- | --- | ----------- |
| CA SetsandreadstheCWAutoZero-beatfunctionstatus. |      |     | Parameters: |
P1
1 2 3 4 5 6 7 8 9 10 0:CancelsCWAutoZero-beatfunction/Notactive
| Set |     |     | 1:ActivatesCWAutoZero-beatfunction/Active |
| --- | --- | --- | ----------------------------------------- |
C A
P1 ;
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
Read
| C A ; |       |       |     |
| ----- | ----- | ----- | --- |
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
Answer
| C A P1 | ;   |     |     |
| ------ | --- | --- | --- |
4

PC CONTROL COMMAND
| MovethecurrentVFOfrenquency1stepup,usingtheMULTI |     |     | Parameters: |
| ------------------------------------------------ | --- | --- | ----------- |
CH
| control. |     |     | P1  |
| -------- | --- | --- | --- |
0:MovetheMULTIcontrol1stepup
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
1:MovetheMULTIcontrol1stepdown
Set
| C H P1 | ;   |     |     |
| ------ | --- | --- | --- |
InVFOmode,CHcommandoverridestheMHzUp/Down
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
modeoftheTS-480transceiver.
Read
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
Answer
| SetsandreadstheCTCSStonenumber. |     |     | Parameters: |
| ------------------------------- | --- | --- | ----------- |
CN
P1
00~41
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
Set
| C N P1 | P1 ; |     | Refertopage33oftheTS-480instructionmanualforthe |
| ------ | ---- | --- | ----------------------------------------------- |
CTCSStonenumbersandfrequencies.
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
Read
| C N   | ;     |       |     |
| ----- | ----- | ----- | --- |
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
Answer
| C N P1                              | P1 ; |     |             |
| ----------------------------------- | ---- | --- | ----------- |
| SetsandreadstheCTCSSfunctionstatus. |      |     | Parameters: |
CT
P1
0:CTCSSfunctionOFF
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
1:CTCSSfunctionON
Set
| C T P1 | ;     |       |     |
| ------ | ----- | ----- | --- |
| 1 2 3  | 4 5 6 | 7 8 9 | 10  |
Read
C T
;
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
Answer
| C T P1                                                    | ;   |     |             |
| --------------------------------------------------------- | --- | --- | ----------- |
| DL SetsandreadstheDigitalNoiseLimiter(DNL)functionstatus. |     |     | Parameters: |
P1
0:DNLfunctionOFF
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
1:DNLfunctionON
Set
| D L P1 | P2 P2 ; |     | P2  |
| ------ | ------- | --- | --- |
00:DNLLevel1
| 1 2 3 | 4 5 6 | 7 8 9 | 10 01:DNLLevel2 |
| ----- | ----- | ----- | --------------- |
| Read  |       |       | 02:DNLLevel3    |
| D L   | ;     |       |                 |
| 1 2 3 | 4 5 6 | 7 8 9 | 10              |
Answer
| D L P1                          | P2 P2 ; |     |             |
| ------------------------------- | ------- | --- | ----------- |
| DN EmulatesthemicrophoneDWNkey. |         |     | Parameters: |
P1
| 1 2 3 | 4 5 6 | 7 8 9 | 10 00~99 |
| ----- | ----- | ----- | -------- |
Set
| D N |     |     | IfnoP1parameterisspecified,thecommandisinterpreted |
| --- | --- | --- | -------------------------------------------------- |
P1 P1 ;
as1stepdown.
1 2 3 4 5 6 7 8 9 10 InMemorymodeandQuickMemorymode,thecommand
| Read |     |     | withoutaparameteristreatedasaMemorychanneldown |
| ---- | --- | --- | ---------------------------------------------- |
command. Withparameters,itistreatedasthefrequency
| 1 2 3 | 4 5 6 | 7 8 9 | 10 downcommand. |
| ----- | ----- | ----- | --------------- |
Answer
5

PC CONTROL COMMAND
| SetsorreadstheExtensionMenu. |     |     | Parameters: |
| ---------------------------- | --- | --- | ----------- |
EX
P1
000~060:MenuNo.
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
P2
| E X P1   | P1 P1 P2 | P2 P3 P4 | P5 00:Always00fortheTS-480 |
| -------- | -------- | -------- | -------------------------- |
| Set      |          |          | P3                         |
| 11 12 13 | 14 15 16 | 17 18 19 | 20                         |
0:Always0fortheTS-480
| P5 ; |     |     | P4  |
| ---- | --- | --- | --- |
0:Always0fortheTS-480
P5
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
Astringofcharacters(Variablelength)
Read
| E X P1 | P1 P1 P2 | P2 P3 P4 | ; Normally1-digitfortheTS-480. |
| ------ | -------- | -------- | ------------------------------ |
MenuNo.32,35and48~52use2-digitparameters.
| 1 2 3    | 4 5 6    | 7 8 9    | 10                 |
| -------- | -------- | -------- | ------------------ |
| E X P1   | P1 P1 P2 | P2 P3 P4 | P5 Commandexample: |
| Answer   |          |          | Displaybrightness  |
| 11 12 13 | 14 15 16 | 17 18 19 | 20                 |
EX00000000;(DisplayilluminationOFF).
EX00000003;(Displaybrightnesslevel3).
P5 ;
6

PC CONTROL COMMAND
| Menu |     |     | EXcommandparameterP5 |     |     |     |
| ---- | --- | --- | -------------------- | --- | --- | --- |
Function
No.
|                                 | 0 1     | 2 3  | 4 5 | 6 7 | 8 9 | Over |
| ------------------------------- | ------- | ---- | --- | --- | --- | ---- |
| 000 Displaybrightness           | OFF 1   | 2 3  | 4   |     |     |      |
| 001 Keyillumination             | OFF ON  |      |     |     |     |      |
| 002 AutoModeoperation           | OFF ON  |      |     |     |     |      |
| 003 Tuningcontroladjustmentrate | 250 500 | 1000 |     |     |     | (Hz) |
TuningwithTuningcontrolinFM
| 004 | OFF ON |     |     |     |     |     |
| --- | ------ | --- | --- | --- | --- | --- |
mode
RoundsoffVFOfrequencies
| 005 | OFF ON |     |     |     |     |     |
| --- | ------ | --- | --- | --- | --- | --- |
changedbyusingtheMULTIcontrol
9kHzfrequencystepsizeforthe
| 006 MULTIcontrolinAMmodeonthe | OFF ON |     |     |     |     |     |
| ----------------------------- | ------ | --- | --- | --- | --- | --- |
AMbroadcastband
Tunable(ON)orfixed(OFF)memory
| 007 | OFF ON |     |     |     |     |     |
| --- | ------ | --- | --- | --- | --- | --- |
channelfrequencies
| 008 Programscanpartiallyslowed | OFF ON |     |     |     |     |     |
| ------------------------------ | ------ | --- | --- | --- | --- | --- |
Slowdownfrequencyrangeforthe
| 009 | 100 200 | 300 400 | 500 |     |     | (Hz) |
| --- | ------- | ------- | --- | --- | --- | ---- |
Programscan
| 010 Programscanhold              | OFF ON  |        |         |     |     |     |
| -------------------------------- | ------- | ------ | ------- | --- | --- | --- |
| 011 Scanresumemethod             | to co   |        |         |     |     |     |
| 012 Beepoutputlevel              | OFF 1   | 2 3    | 4 5     | 6 7 | 8 9 |     |
| 013 TXsidetonevolume             | OFF 1   | 2 3    | 4 5     | 6 7 | 8 9 |     |
| 014 VGS-1messageplaybackvolume   | OFF 1   | 2 3    | 4 5     | 6 7 | 8 9 |     |
| 015 VGS-1announcementvolume      | OFF 1   | 2 3    | 4 5     | 6 7 |     |     |
| 016 VGS-1announcementspeed       | OFF 1   | 2 3    | 4       |     |     |     |
| 017 UseCWIFfilterforSSBreception | OFF ON  |        |         |     |     |     |
| 018 DSPRXequalizer               | OFF Hb1 | Hb2 FP | bb1 bb2 | c U |     |     |
| 019 DSPTXequalizer               | OFF Hb1 | Hb2 FP | bb1 bb2 | c U |     |     |
DSPTXfilterbandwidthforSSBor
| 020 | 2.0 2.4 |     |     |     |     |     |
| --- | ------- | --- | --- | --- | --- | --- |
AM
| 021 Finetransmissionpowertuning | OFF ON |      |       |     |     |           |
| ------------------------------- | ------ | ---- | ----- | --- | --- | --------- |
| 022 Time-outtimer               | OFF 3  | 5 10 | 20 30 |     |     | (minutes) |
| 023 Transverterfrequencydisplay | OFF ON |      |       |     |     |           |
Outputpoweradjustmentfor
| 024 | OFF ON |     |     |     |     |     |
| --- | ------ | --- | --- | --- | --- | --- |
Transverter
| 025 TXholdwhenATcompletesthe | OFF ON |     |     |     |     |     |
| ---------------------------- | ------ | --- | --- | --- | --- | --- |
tuning
| 026 In-lineATwhilereceiving       | OFF ON  |     |     |     |     |     |
| --------------------------------- | ------- | --- | --- | --- | --- | --- |
| 027 ControlmethodfortheexternalAT | At1 At2 |     |     |     |     |     |
LinearamplifiercontroldelayforHF
| 028 | OFF 1 | 2 3 |     |     |     |     |
| --- | ----- | --- | --- | --- | --- | --- |
band
Linearamplifiercontroldelayfor50
| 029 | OFF 1 | 2 3 |     |     |     |     |
| --- | ----- | --- | --- | --- | --- | --- |
MHzband
| 030 Constantrecording          | OFF ON |     |     |     |     |               |
| ------------------------------ | ------ | --- | --- | --- | --- | ------------- |
| 031 Repeattheplayback          | OFF ON |     |     |     |     |               |
| Intervaltimeforrepeatingthe    |        |     |     |     |     | ~60           |
| 032                            | 0 1    | 2 3 | 4 5 | 6 7 | 8 9 |               |
| playback                       |        |     |     |     |     | (instepsof1s) |
| 033 Keyingpriorityoverplayback | OFF ON |     |     |     |     |               |
~1000
034 CWRXpitch/TXsidetonefrequency 400 450 500 550 600 650 700 750 800 850 (instepsof50)
~4.0
035 CWkeyingdot,dashweightratio AUTO 2.5 2.6 2.7 2.8 2.9 3.0 3.1 3.2 3.3
(instepsof0.1)
| 036 ReverseCWkeyingautoweightratio | OFF ON |     |     |     |     |     |
| ---------------------------------- | ------ | --- | --- | --- | --- | --- |
| 037 Bugkeyfunction                 | OFF ON |     |     |     |     |     |
7

PC CONTROL COMMAND
| Menu |     |     | EXcommandparameterP5 |     |     |     |
| ---- | --- | --- | -------------------- | --- | --- | --- |
Function
No.
|                                  | 0 1    | 2 3 | 4 5 | 6 7 | 8 9 | Over |
| -------------------------------- | ------ | --- | --- | --- | --- | ---- |
| 038 Swapdotanddashpaddleposition | OFF ON |     |     |     |     |      |
| 039 AutoCWTXinSSBmode            | OFF ON |     |     |     |     |      |
Frequencycorrectionforchanging
| 040 | OFF ON |     |     |     |     |     |
| --- | ------ | --- | --- | --- | --- | --- |
SSBtoCW
| 041 FSKshift          | 170 200   | 425 850 |     |     |     | (Hz) |
| --------------------- | --------- | ------- | --- | --- | --- | ---- |
| 042 FSKkeyingpolarity | OFF ON    |         |     |     |     |      |
| 043 FSKtonefrequency  | 1275 2125 |         |     |     |     | (Hz) |
| 044 MicgainforFM      | 1 2       | 3       |     |     |     |      |
FilterbandwidthforData
| 045 | OFF ON |     |     |     |     |     |
| --- | ------ | --- | --- | --- | --- | --- |
communications
AFinputlevelforData
| 046 | 0 1 | 2 3 | 4 5 | 6 7 | 8 9 |     |
| --- | --- | --- | --- | --- | --- | --- |
communications
AFoutputlevelforData
| 047 | 0 1 | 2 3 | 4 5 | 6 7 | 8 9 |     |
| --- | --- | --- | --- | --- | --- | --- |
communications
048 RemoteControlpanelPFkey
049 MicrophonePF1key
00~99(2-digit)
050 MicrophonePF2key
Refertopage64oftheTS-480instructionmanualforthenumbersandfunctions.
051 MicrophonePF3key
052 MicrophonePF4key
Splitfrequencytransferinmaster/
| 053 | OFF ON |     |     |     |     |     |
| --- | ------ | --- | --- | --- | --- | --- |
slaveoperation
PermittowritethetransferredSplit
| 054 | OFF ON |     |     |     |     |     |
| --- | ------ | --- | --- | --- | --- | --- |
frequenciestothetargetVFOs
| 055 TXinhibit | OFF ON |     |     |     |     |     |
| ------------- | ------ | --- | --- | --- | --- | --- |
056 COMportcommunicationspeed 4800 9600 19200 38400 57600 115200 (bps)
| 057 DTSpolarity               | OFF ON |         |     |     |     |           |
| ----------------------------- | ------ | ------- | --- | --- | --- | --------- |
| 058 Busylockout(TX)           | OFF ON |         |     |     |     |           |
| 059 APO(AutoPowerOff)function | OFF 60 | 120 180 |     |     |     | (minutes) |
Transmitwiththeaudioinputonthe
| 060 | OFF ON |     |     |     |     |     |
| --- | ------ | --- | --- | --- | --- | --- |
DATAterminal
8

PC CONTROL COMMAND
| ReadsandsetstheVFOAfrequency. |     |     | Parameters: |
| ----------------------------- | --- | --- | ----------- |
FA
P1
SpecifythefrequencyinHz(11-digit).
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
Forexample,00014195000for14.195MHz. Theblankdigits
| F A P1 | P1 P1 P1 | P1 P1 P1 | P1 mustbe0. |
| ------ | -------- | -------- | ----------- |
Set
| 11 12 13 | 14 15 16 | 17 18 19 | 20  |
| -------- | -------- | -------- | --- |
| P1 P1 P1 | ;        |          |     |
| 1 2 3    | 4 5 6    | 7 8 9    | 10  |
Read
| F A    | ;        |          |     |
| ------ | -------- | -------- | --- |
| 1 2 3  | 4 5 6    | 7 8 9    | 10  |
| F A P1 | P1 P1 P1 | P1 P1 P1 | P1  |
Answer
| 11 12 13                      | 14 15 16 | 17 18 19 | 20          |
| ----------------------------- | -------- | -------- | ----------- |
| P1 P1 P1                      | ;        |          |             |
| ReadsandsetstheVFOBfrequency. |          |          | Parameters: |
FB
P1
SpecifythefrequencyinHz(11-digit).
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
Forexample,00014195000for14.195MHz. Theblankdigits
| F B P1 | P1 P1 P1 | P1 P1 P1 | P1 mustbe0. |
| ------ | -------- | -------- | ----------- |
Set
| 11 12 13 | 14 15 16 | 17 18 19 | 20  |
| -------- | -------- | -------- | --- |
| P1 P1 P1 | ;        |          |     |
| 1 2 3    | 4 5 6    | 7 8 9    | 10  |
Read
| F B    | ;        |          |     |
| ------ | -------- | -------- | --- |
| 1 2 3  | 4 5 6    | 7 8 9    | 10  |
| F B P1 | P1 P1 P1 | P1 P1 P1 | P1  |
Answer
| 11 12 13                                     | 14 15 16 | 17 18 19 | 20          |
| -------------------------------------------- | -------- | -------- | ----------- |
| P1 P1 P1                                     | ;        |          |             |
| SelectsorreadstheVFOorM.CHmodeofthereceiver. |          |          | Parameters: |
FR
P1
0:VFOA
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
1:VFOB
Set
| F R P1 | ;     |       | 2:M.CH |
| ------ | ----- | ----- | ------ |
| 1 2 3  | 4 5 6 | 7 8 9 | 10     |
WhenP1=2,theFTcommandbecomesinvalid.
Read
F R
;
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
Answer
| F R P1                                        | ;   |     |             |
| --------------------------------------------- | --- | --- | ----------- |
| FS SelectsorreadstheFineTuningfunctionstatus. |     |     | Parameters: |
P1
0:FineTuningfunctionOFF
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
1:FineTuningfunctionON
Set
| F S P1 | ;     |       |     |
| ------ | ----- | ----- | --- |
| 1 2 3  | 4 5 6 | 7 8 9 | 10  |
Read
| F S   | ;     |       |     |
| ----- | ----- | ----- | --- |
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
Answer
| F S P1 | ;   |     |     |
| ------ | --- | --- | --- |
9

PC CONTROL COMMAND
| SelectsorreadstheVFOorM.CHmodeofthetransmitter. |     |     | Parameters: |
| ----------------------------------------------- | --- | --- | ----------- |
FT
P1
0:VFOA
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
1:VFOB
Set
| F T P1 | ;     |       | 2:M.CH |
| ------ | ----- | ----- | ------ |
| 1 2 3  | 4 5 6 | 7 8 9 | 10     |
WhenP1=2isselectedfortheFRcommand,theFT
| Read  |       |       | commandbecomesinvalid. |
| ----- | ----- | ----- | ---------------------- |
| F T   | ;     |       |                        |
| 1 2 3 | 4 5 6 | 7 8 9 | 10                     |
Answer F T
P1 ;
| SelectsorreadstheDSPfilteringbandwidth. |     |     | Parameters: |
| --------------------------------------- | --- | --- | ----------- |
FW
P1
0000~9999(inHz)
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
CW:0050,0080,0100,0150,0200,0300,0400,0500,0600,
Set
| F W P1 | P1 P1 P1 | ;   | 1000,2000 |
| ------ | -------- | --- | --------- |
FSK:0250,0500,1000,1500
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
SSB/FM/AM:0000=Normal,0001=NAR,0002=NAR2
Read
| F W | ;   |     |     |
| --- | --- | --- | --- |
UsetheSLorSHcommandtochangetheslopetunefilter
| 1 2 3 | 4 5 6 | 7 8 9 | 10 frequencies. |
| ----- | ----- | ----- | --------------- |
Answer
| F W P1                              | P1 P1 P1 | ;   |             |
| ----------------------------------- | -------- | --- | ----------- |
| SelectsorreadstheAGCconstantstatus. |          |     | Parameters: |
GT
P1
000:OFF
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
001:Fast
Set
| G T P1 | P1 P1 ; |       | 002:Slow |
| ------ | ------- | ----- | -------- |
| 1 2 3  | 4 5 6   | 7 8 9 | 10       |
TheGTcommandcannotbeusedinFMmode. The
Read
| G T |     |     | transceiverrespondswith3spaceswhentheGTcommand |
| --- | --- | --- | ---------------------------------------------- |
;
isusedinFMmode.
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
Answer
| G T P1                          | P1 P1 ; |     |             |
| ------------------------------- | ------- | --- | ----------- |
| ID ReadsthetransceiverIDnumber. |         |     | Parameters: |
P1
020:TS-480
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
Set
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
Read
| I D   | ;     |       |     |
| ----- | ----- | ----- | --- |
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
Answer
| I D P1 | P1 P1 ; |     |     |
| ------ | ------- | --- | --- |
10

PC CONTROL COMMAND
| Retrievesthetransceiverstatus. |     |     | Parameters: |
| ------------------------------ | --- | --- | ----------- |
IF
P1
SpecifythefrequencyinHz(11-digit).
Theblankdigitsmustbe“0”.
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
P2
| Set |     |     | 5spacesfortheTS-480. |
| --- | --- | --- | -------------------- |
P3
RIT/XITfrequency–
9990inHz
P4
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
0:RITOFF,1:RITON
| Read |     |     | P5               |
| ---- | --- | --- | ---------------- |
| I F  | ;   |     | 0:XITOFF,1:XITON |
P6:
1 2 3 4 5 6 7 8 9 10 Always0fortheTS-480(Memorychannelbanknumber).
P7:
Memorychannelnumber(00~99).
| I F P1 | P1 P1 P1 | P1 P1 P1 | P1  |
| ------ | -------- | -------- | --- |
P8
0:RX,1:TX
| 11 12 13 | 14 15 16 | 17 18 19 | 20 P9 |
| -------- | -------- | -------- | ----- |
Operatingmode. RefertotheMDcommandsfordetails.
| P1 P1 P1 | P2 P2 P2 | P2 P2 P3 | P3 P10 |
| -------- | -------- | -------- | ------ |
SeeFRandFTcommands.
| Answer |     |     | P11 |
| ------ | --- | --- | --- |
21 22 23 24 25 26 27 28 29 30 Scanstatus. RefertotheSCcommand.
P12
0:Simplexoperation,1:Splitoperation
| P3 P3 P3 | P4 P5 P6 | P7 P7 P8 | P9  |
| -------- | -------- | -------- | --- |
P13
0:OFF,1:TONE,2:CTCSS
| 31 32 33 | 34 35 36 | 37 38 39 | 40  |
| -------- | -------- | -------- | --- |
P14
Tonenumber(00~42). RefertotheTNandCNcommand.
| P10 P11 P12 | P13 P14 P14 | P15 ; | P15 |
| ----------- | ----------- | ----- | --- |
AspacecharacterfortheTS-480.
| SetsandreadstheIFSHIFTfunctionstatus. |     |     | Parameters: |
| ------------------------------------- | --- | --- | ----------- |
IS
P1
+or“”(aspace):Plusshift
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
–:Minusshift
Set
| I S P1 | P2 P2 P2 | P2 ; | P2  |
| ------ | -------- | ---- | --- |
0000~1100
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
Read
| I S | ;     |         |     |
| --- | ----- | ------- | --- |
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
Answer
| I S P1                                       | P2 P2 P2 | P2 ; |             |
| -------------------------------------------- | -------- | ---- | ----------- |
| SetsandreadstheCWelectrickeyer’skeyingspeed. |          |      | Parameters: |
KS
P1
010(min.)~060(max.)[inWPM]
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
Set
| K S P1 | P1 P1 | ;       |     |
| ------ | ----- | ------- | --- |
| 1 2    | 3 4 5 | 6 7 8 9 | 10  |
Read
K S
;
| 1 2 | 3 4 5 | 6 7 8 9 | 10  |
| --- | ----- | ------- | --- |
Answer
| K S P1 | P1 P1 | ;   |     |
| ------ | ----- | --- | --- |
11

PC CONTROL COMMAND
| ConvertsthecharactersintoMorsecode. |     |     | Parameters: |     |
| ----------------------------------- | --- | --- | ----------- | --- |
KY
P1
0:Characterbufferisavailable
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |     |
| ----- | ----- | ----- | --- | --- |
1:Characterbufferisnotavailable
(Answercommandonly. AspacemustbeusedfortheSet
| K Y P1 | P2 P2 P2 | P2 P2 P2 | P2  |     |
| ------ | -------- | -------- | --- | --- |
command.)
P2
| 11 12 13 | 14 15 16 | 17 18 19 | 20  |     |
| -------- | -------- | -------- | --- | --- |
Entercharactersandnumbers.
| Set |     |     | Availablecharactersare: |     |
| --- | --- | --- | ----------------------- | --- |
P2 P2 P2 P2 P2 P2 P2 P2 P2 P2 ABCDEFGHIJKLMNOPQRSTUVWXYZ“”(space)
0123456789
| 21 22 23 | 24 25 26 | 27 28 29 | 30  |     |
| -------- | -------- | -------- | --- | --- |
"'()*+,–./:=?
Specialcharacters:
| P2 P2 P2 | P2 P2 P2 | P2 ; |     |     |
| -------- | -------- | ---- | --- | --- |
ThefollowingASCIIcharacterscanbeusedinplaceofthe
specialCWcodes.
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |     |
| ----- | ----- | ----- | --- | --- |
BT=[,AR=_,AS=<,HH=#,SK=>,KN=],BK=\,SN=%
Read
K Y
;
Thefixed24-bytelengthisusedfortheP2parameter.
1 2 3 4 5 6 7 8 9 10 “”(space)charactermustbeusedfortheunusedcharacters.
Thesespacecharacterswillnotbeconverted.
Answer
| K Y P1 | ;   |     | IfallP2parametercharactersarespaces,thetransceiver |     |
| ------ | --- | --- | -------------------------------------------------- | --- |
stopssendingthemessage.
| Setsandreadsthekeylockfunctionstatus. |     |     | Parameters: |     |
| ------------------------------------- | --- | --- | ----------- | --- |
LK
P1
0:FrequencylockfunctionOFF
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |     |
| ----- | ----- | ----- | --- | --- |
1:FrequencylockfunctionON
Set
| L K P1 | P2 ; |     | P2  |     |
| ------ | ---- | --- | --- | --- |
0:TuningcontrollockfunctionOFF
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |     |
| ----- | ----- | ----- | --- | --- |
1:TuningcontrollockfunctionON
Read
| L K   | ;     |       |     |     |
| ----- | ----- | ----- | --- | --- |
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |     |
Answer
L K
P1 P2 ;
| SetsandreadstheVGS-1orelectrickeyerrecordingstatus. |     |     | Parameters: |     |
| --------------------------------------------------- | --- | --- | ----------- | --- |
LM
P1
1~3:CH(RecordingChannel)number
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |     |
| ----- | ----- | ----- | --- | --- |
P2
Set
| L M P1 | P2 ; |     | 0:Stoprecording(Setcommandonly) |     |
| ------ | ---- | --- | ------------------------------- | --- |
0:Recordingfunctionisinactive
| 1 2 3 | 4 5 6 | 7 8 9 | 10 1:Readyforrecording                     |     |
| ----- | ----- | ----- | ------------------------------------------ | --- |
| Read  |       |       | 2:Startrecording(Busystatuswhilerecording) |     |
| L M   | ;     |       | P3                                         |     |
000~060:Remainingrecordingtimeinseconds
| 1 2 3  | 4 5 6    | 7 8 9 | 10                                           | (Voicemode) |
| ------ | -------- | ----- | -------------------------------------------- | ----------- |
| Answer |          |       | 000~100:Recordedmessagecapacityasapercentage |             |
| L M P1 | P2 P3 P3 | P3 ;  |                                              |             |
(CW)
| RecallsorreadstheMemorychannel. |     |     | Parameters: |     |
| ------------------------------- | --- | --- | ----------- | --- |
MC
P1
0:Always0fortheTS-480(Memorybanknumber).
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |     |
| ----- | ----- | ----- | --- | --- |
P2
Set
| M C P1 | P2 P2 | ;     | 00~99:Channelnumber |     |
| ------ | ----- | ----- | ------------------- | --- |
| 1 2 3  | 4 5 6 | 7 8 9 | 10                  |     |
Read
M C
;
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |     |
| ----- | ----- | ----- | --- | --- |
Answer
| M C P1                                | P2 P2 | ;   |             |     |
| ------------------------------------- | ----- | --- | ----------- | --- |
| Recallsorreadstheoperatingmodestatus. |       |     | Parameters: |     |
MD
P1
0:Nomode(NotusedfortheTS-480)
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |     |
| ----- | ----- | ----- | --- | --- |
1:LSB
Set
| M D P1 | ;   |     | 2:USB |     |
| ------ | --- | --- | ----- | --- |
3:CW
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |     |
| ----- | ----- | ----- | --- | --- |
4:FM
Read
| M D | ;   |     | 5:AM |     |
| --- | --- | --- | ---- | --- |
6:FSK
| 1 2 3  | 4 5 6 | 7 8 9 | 10 7:CWR(CWReverse)         |     |
| ------ | ----- | ----- | --------------------------- | --- |
| Answer |       |       | 8:Tune(NotusedfortheTS-480) |     |
| M D P1 | ;     |       | 9:FSR(FSKReverse)           |     |
12

PC CONTROL COMMAND
| SetsorreadsMenuAorB. |     |     | Parameters: |
| -------------------- | --- | --- | ----------- |
MF
P1
0:MenuA
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
1:MenuB
Set
| M F P1 | ;     |       |      |
| ------ | ----- | ----- | ---- |
| 1 2    | 3 4 5 | 6 7 8 | 9 10 |
Read
| M F | ;     |       |      |
| --- | ----- | ----- | ---- |
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
Answer M F
P1 ;
| SetsorreadstheMicrophonegainstatus. |     |     | Parameters: |
| ----------------------------------- | --- | --- | ----------- |
MG
P1
000(min.)~100(max.)
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
Set
| M G P1 | P1 P1 | ;     |      |
| ------ | ----- | ----- | ---- |
| 1 2    | 3 4 5 | 6 7 8 | 9 10 |
Read
| M G | ;     |       |      |
| --- | ----- | ----- | ---- |
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
Answer
| M G P1                                      | P1 P1 | ;   |             |
| ------------------------------------------- | ----- | --- | ----------- |
| SetsorreadstheTXMonitorfunctionoutputlevel. |       |     | Parameters: |
ML
P1
000:TXMonitorfunctionOFF
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
001(min.)~009(max.)
Set
| M L P1 | P1 P1 | ;     |      |
| ------ | ----- | ----- | ---- |
| 1 2    | 3 4 5 | 6 7 8 | 9 10 |
Read
M L
;
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
Answer
| M L P1                     | P1 P1 | ;   |             |
| -------------------------- | ----- | --- | ----------- |
| ReadstheMemorychanneldata. |       |     | Parameters: |
MR
P1
0:RXfrequency,1:TXfrequency
P2
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
Always0fortheTS-480.
| Set |     |     | P3  |
| --- | --- | --- | --- |
00~99:Memorychannelnumber
P4
| 1 2 | 3 4 5 | 6 7 8 | 9 10 FrequencyinHz(11-digit). |
| --- | ----- | ----- | ----------------------------- |
P5
Read
Mode. RefertotheMDcommand.
| M R P1 | P2 P3 P3 | ;   |     |
| ------ | -------- | --- | --- |
P6
Lockoutstatus. 0:LockoutOFF,1:LockoutON.
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
P7
0:OFF,1:TONE,2:CTCSS
P8
| M R P1 | P2 P3 P3 | P4 P4 P4 | P4  |
| ------ | -------- | -------- | --- |
ToneNumber. Refertopage35.
P9
| 11 12 13 | 14 15 16 | 17 18 19 | 20  |
| -------- | -------- | -------- | --- |
CTCSStonenumber. RefertotheCNcommand.
P10
| P4 P4 P4 | P4 P4 P4 | P4 P5 P6 | P7 Always000fortheTS-480. |
| -------- | -------- | -------- | ------------------------- |
P11
| 21 22 23 | 24 25 26 | 27 28 29 | 30 Always0fortheTS-480. |
| -------- | -------- | -------- | ----------------------- |
P12
Answer
Always0fortheTS-480.
| P8 P8 P9 | P9 P10 P10 | P10 P11 P12 | P13 |
| -------- | ---------- | ----------- | --- |
P13
Always000000000fortheTS-480.
P14
| 31 32 33 | 34 35 36 | 37 38 39 | 40  |
| -------- | -------- | -------- | --- |
Stepsize. RefertotheSTcommand.
P15
| P13 P13 P13 | P13 P13 P13 | P13 P13 P14 | P14 |
| ----------- | ----------- | ----------- | --- |
Always0fortheTS-480.
P16
41 42 43 44 45 46 47 48 49 50 Memoryname. Amaximumof8characters.
| P15 P16 P16 | P16 P16 P16 | P16 P16 P16 | ; Memorychannel90~99: |
| ----------- | ----------- | ----------- | --------------------- |
P1=0(startfrequency),P1=1(endfrequency)
13

PC CONTROL COMMAND
| StorethedatatotheMemorychannel. |     |     | Parameters: |
| ------------------------------- | --- | --- | ----------- |
MW
P1
0:RXfrequency,1:TXfrequency
P2
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
Always0fortheTS-480.
P3
| M W P1 | P2 P3 P3 | P4 P4 P4 | P4  |
| ------ | -------- | -------- | --- |
00~99:Memorychannelnumber
P4
FrequencyinHz(11-digit).
| 11 12 13 | 14 15 16 | 17 18 19 | 20  |
| -------- | -------- | -------- | --- |
P5
Mode. RefertotheMDcommand.
| P4 P4 P4 | P4 P4 P4 | P4 P5 P6 | P7  |
| -------- | -------- | -------- | --- |
P6
Lockoutstatus. 0:LockoutOFF,1:LockoutON
| 21 22 23 | 24 25 26 | 27 28 29 | 30 P7 |
| -------- | -------- | -------- | ----- |
0:OFF,1:TONE,2:CTCSS
Set
| P8 P8 P9 | P9 P10 P10 | P10 P11 P12 | P13 P8 |
| -------- | ---------- | ----------- | ------ |
ToneNumber. ReferototheTNcommand.
P9
| 31 32 33 | 34 35 36 | 37 38 39 | 40  |
| -------- | -------- | -------- | --- |
CTCSStonenumber. RefertotheCNcommand.
P10
| P13 P13 P13 | P13 P13 P13 | P13 P13 P14 | P14 Always000fortheTS-480. |
| ----------- | ----------- | ----------- | -------------------------- |
P11
Always0fortheTS-480.
| 41 42 43 | 44 45 46 | 47 48 49 | 50  |
| -------- | -------- | -------- | --- |
P12
Always0fortheTS-480.
| P15 P16 P16 | P16 P16 P16 | P16 P16 P16 | ;   |
| ----------- | ----------- | ----------- | --- |
P13
Always000000000fortheTS-480.
| 1 2 | 3 4 5 | 6 7 8 | 9 10 P14 |
| --- | ----- | ----- | -------- |
Stepsize. RefertotheSTcommand.
Read
P15
Always0fortheTS-480.
P16
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
Memoryname. Amaximumof8characters.
Answer
Memorychannel90~99:
P1=0(startfrequency),P1=1(endfrequency)
| SetorreadstheNoiseBlanker(NB)functionstatus. |     |     | Parameters: |
| -------------------------------------------- | --- | --- | ----------- |
NB
P1
0:NoiseBlanker(NB)functionOFF
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
1:NoiseBlanker(NB)functionON
Set
| N B P1 | ;     |       |      |
| ------ | ----- | ----- | ---- |
| 1 2    | 3 4 5 | 6 7 8 | 9 10 |
Read N B
;
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
Answer
| N B P1                                 | ;   |     |             |
| -------------------------------------- | --- | --- | ----------- |
| NL SetorreadstheNB(NoiseBlanker)level. |     |     | Parameters: |
P1
001(min.)~010(max.)
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
Set
| N L P1 | P1 P1 | ;   | 000istreatedas001. |
| ------ | ----- | --- | ------------------ |
010~999aretreatedas010.
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
Read
| N L | ;     |       |      |
| --- | ----- | ----- | ---- |
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
Answer
| N L P1                                             | P1 P1 | ;   |             |
| -------------------------------------------------- | ----- | --- | ----------- |
| NR SetsorreadstheNoiseReduction(NR)functionstatus. |       |     | Parameters: |
P1
| 1 2 | 3 4 5 | 6 7 8 | 9 10 0:NoiseReduction(NR)OFF |
| --- | ----- | ----- | ---------------------------- |
1:NoiseReduction1(NR1)ON
Set N R
| P1  | ;     |       | 2:NoiseReduction2(NR2)ON |
| --- | ----- | ----- | ------------------------ |
| 1 2 | 3 4 5 | 6 7 8 | 9 10                     |
Read
| N R | ;     |       |      |
| --- | ----- | ----- | ---- |
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
Answer
| N R P1 | ;   |     |     |
| ------ | --- | --- | --- |
14

PC CONTROL COMMAND
| ReadstheIFfilteravailability. |     |     | Parameters: |
| ----------------------------- | --- | --- | ----------- |
OP
P1
0:YF-107SN(1.8kHz)isnotinstalled.
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
1:YK-107SN(1.8kHz)isinstalled.
Set
P2
0:YF-107C(500Hz)isnotinstalled.
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
1:YF-107C(500Hz)isinstalled.
| Read |     |     | P3  |
| ---- | --- | --- | --- |
| O P  | ;   |     |     |
0:YF-107CN(270Hz)isnotinstalled.
| 1 2 | 3 4 5 | 6 7 8 | 9 10 1:YF-107CN(270Hz)isinstalled. |
| --- | ----- | ----- | ---------------------------------- |
Answer O P
|                                            | P1 P2 P3 | ;   |             |
| ------------------------------------------ | -------- | --- | ----------- |
| Setsorreadsthepre-amplifierfunctionstatus. |          |     | Parameters: |
PA
P1
0:Pre-amplifierOFF
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
1:Pre-amplifierON
Set
| P A | P1 ; |     | P2(Answeronly) |
| --- | ---- | --- | -------------- |
0:Always0fortheTS-480
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
Read
| P A | ;     |       |      |
| --- | ----- | ----- | ---- |
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
Answer
| P A                                               | P1 P2 | ;   |             |
| ------------------------------------------------- | ----- | --- | ----------- |
| SetsorreadstheVGS-1orelectrickeyerplaybackstatus. |       |     | Parameters: |
PB
P1
0:Stopplayingbackamessage.
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
1:PlaybackCH1
Set
| P B | P1 ; |     | 2:PlaybackCH2 |
| --- | ---- | --- | ------------- |
3:PlaybackCH3
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
P2~P4
Read
P B Playbackqueingbufferstatus.
;
0:Inactive
| 1 2 | 3 4 5 | 6 7 8 | 9 10 1:PlaybackCH1 |
| --- | ----- | ----- | ------------------ |
Answer 2:PlaybackCH2
| P B | P2 P3 P4 | ;   |     |
| --- | -------- | --- | --- |
3:PlaybackCH3
| PC Setsorreadstheoutputpower. |     |     | Parameters: |
| ----------------------------- | --- | --- | ----------- |
TS-480HX
P1
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
005~200(instepsof1)forSSB/CW/FM/FSKmode
Set
| P C | P1 P1 P1 | ;   | 005~050(instepsof1)forAMmode |
| --- | -------- | --- | ---------------------------- |
TS-480SAT
| 1 2 | 3 4 5 | 6 7 8 | 9 10 P1 |
| --- | ----- | ----- | ------- |
Read 005~100(instepsof1)forSSB/CW/FM/FSKmode
| P C | ;   |     |     |
| --- | --- | --- | --- |
005~025(instepsof1)forAMmode
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
| --- | ----- | ----- | ---- |
Answer
| P C                                                 | P1 P1 P1 | ;   |             |
| --------------------------------------------------- | -------- | --- | ----------- |
| PL SetsandreadstheSpeechProcessorinput/outputlevel. |          |     | Parameters: |
P1
| 1 2 | 3 4 5 | 6 7 8 | 9 10 Inputlevel: |
| --- | ----- | ----- | ---------------- |
Set 000(min.)~100(max.)
| P L |          |          | P2  |
| --- | -------- | -------- | --- |
|     | P1 P1 P1 | P2 P2 P2 | ;   |
Outputlevel:
| 1 2 | 3 4 5 | 6 7 8 | 9 10 000(min.)~100(max.) |
| --- | ----- | ----- | ------------------------ |
Read
| P L | ;     |       |      |
| --- | ----- | ----- | ---- |
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |
Answer
| P L | P1 P1 P1 | P2 P2 P2 | ;   |
| --- | -------- | -------- | --- |
15

PC CONTROL COMMAND
| SetsorreadstheSpeechProcessorfunctionON/OFF. |     |     | Parameters: |
| -------------------------------------------- | --- | --- | ----------- |
PR
P1
0:SpeechProcessorOFF
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
1:SpeechProcessorON
Set
| P R P1 | ;     |       |     |
| ------ | ----- | ----- | --- |
| 1 2 3  | 4 5 6 | 7 8 9 | 10  |
Read
| P R   | ;     |       |     |
| ----- | ----- | ----- | --- |
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
Answer P R
P1 ;
| SetsorreadsthePowerON/OFFstatus. |     |     | Parameters: |
| -------------------------------- | --- | --- | ----------- |
PS
P1
0:PowerOFF(Thetransceiver’sCPUisinactivemode.)
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
1:PowerON
Set
| P S P1 | ;     |       | 9:PowerOFF(Thetransceiver’sCPUisinsleepmode.) |
| ------ | ----- | ----- | --------------------------------------------- |
| 1 2 3  | 4 5 6 | 7 8 9 | 10                                            |
WhenthetransceiveristurnedOFFandP1=9,adummy
Read
| P S | ;   |     | datamustbesenttotheTS-480towakeuptheCPU. |
| --- | --- | --- | ---------------------------------------- |
Forexample,sendastringof“;;;;PS1;”toturnthe
1 2 3 4 5 6 7 8 9 10 transceiverON. Ifyouuseahyperterminalprogramthat
comeswithWindowstocontrolthetransceiver,disablethe
Answer
| P S P1                            | ;   |     | flowcontrolintheprogram. |
| --------------------------------- | --- | --- | ------------------------ |
| StorethesettingsintheQuickMemory. |     |     | Parameters:              |
QI
None
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
Set
| Q I   | ;     |       |     |
| ----- | ----- | ----- | --- |
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
Read
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
Answer
| QR SetsorreadstheQuickMemorychanneldata. |     |     | Parameters: |
| ---------------------------------------- | --- | --- | ----------- |
P1
0:QuickMemoryOFF
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
1:QuickMemoryON
Set
| Q R P1 | P2 ; |     | P2  |
| ------ | ---- | --- | --- |
0~9:QuickMemorychannelnumber
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
Read
| Q R   | ;     |       |     |
| ----- | ----- | ----- | --- |
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
Answer
| Q R P1                                     | P2 ; |     |             |
| ------------------------------------------ | ---- | --- | ----------- |
| RA SetsorreadstheAttenuatorfunctionstatus. |      |     | Parameters: |
P1
| 1 2 3 | 4 5 6 | 7 8 9 | 10 00:ATTOFF |
| ----- | ----- | ----- | ------------ |
| Set   |       |       | 01:ATTON     |
| R A   |       |       | P2           |
P1 P1 ;
00:Always00fortheTS-480.
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
Read
| R A   | ;     |       |     |
| ----- | ----- | ----- | --- |
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
Answer
| R A P1 | P1 P2 P2 | ;   |     |
| ------ | -------- | --- | --- |
16

PC CONTROL COMMAND
| ClearstheRIToffsetfrequency. |     |     | Parameters: |
| ---------------------------- | --- | --- | ----------- |
RC
None
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
Set
| R C   | ;     |       |     |
| ----- | ----- | ----- | --- |
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
Read
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
Answer
| MovestheRIToffsetfrequencydown. |     |     | Parameters: |
| ------------------------------- | --- | --- | ----------- |
RD
| SpeedsupthescanspeedinScanmode. |     |     | P1  |
| ------------------------------- | --- | --- | --- |
00000~99999(theoffsetfrequencyinHz)
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
P2
Set
| R D P1 | P1 P1 P1 | P1 ; | 1~9:Scanspeed |
| ------ | -------- | ---- | ------------- |
WhenScanisOFF:
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
Ifnoparameterisspecified,thefrequencygoesdown1step.
Read
| R D | ;   |     | WhenScanisON: |
| --- | --- | --- | ------------- |
RD;toreadthecurrentscanspeed.
1 2 3 4 5 6 7 8 9 10 RDnnnnn;(nnnnn=Anynumber)toincreasethescanspeed
by1step.
Answer
| R D P2                     | ;   |     |             |
| -------------------------- | --- | --- | ----------- |
| SetsorreadtheRFgainstatus. |     |     | Parameters: |
RG
P1
000(min.)~100(max.)
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
Set
| R G P1 | P1 P1 | ;     |     |
| ------ | ----- | ----- | --- |
| 1 2 3  | 4 5 6 | 7 8 9 | 10  |
Read
R G
;
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
Answer
| R G P1                                | P1 P1 | ;   |             |
| ------------------------------------- | ----- | --- | ----------- |
| RL SetsorreadstheNoiseReductionlevel. |       |     | Parameters: |
P1
WhentheNR1isON:00=AUTO,01~09
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
WhentheNR2isON:00(2ms)~09(20ms)instepsof
Set
| R L P1 | P1 ;  |       | 2ms |
| ------ | ----- | ----- | --- |
| 1 2 3  | 4 5 6 | 7 8 9 | 10  |
Read
| R L   | ;     |       |     |
| ----- | ----- | ----- | --- |
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
Answer
| R L P1                          | P1 ; |     |             |
| ------------------------------- | ---- | --- | ----------- |
| RM SetsorreadstheMeterfunction. |      |     | Parameters: |
P1
| 1 2 3 | 4 5 6 | 7 8 9 | 10 Selectsthemeterscale                |
| ----- | ----- | ----- | -------------------------------------- |
| Set   |       |       | 0:Unselected(NotavailablefortheTS-480) |
| R M   |       |       | 1:SWR                                  |
P1 ;
2:COMP
| 1 2 3 | 4 5 6 | 7 8 9 | 10 3:ALC |
| ----- | ----- | ----- | -------- |
| Read  |       |       | P2       |
| R M   | ;     |       |          |
Metervalueindots:0000~0010
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
Answer
| R M P1 | P2 P2 P2 | P2 ; |     |
| ------ | -------- | ---- | --- |
17

PC CONTROL COMMAND
| Readsthetransceiverstatus. |     |     | Parameters: |
| -------------------------- | --- | --- | ----------- |
RS
P1
0:Normal
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
1:Thetransceiverisbusyconfiguringthevarioussettings,
Set
suchasM.SCRmode,Menumode,ordirectfrequency
entrymode.
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
Read
| R S   | ;     |       |     |
| ----- | ----- | ----- | --- |
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
Answer R S
P1 ;
| SetsorreadstheRITfunctionstatus. |     |     | Parameters: |
| -------------------------------- | --- | --- | ----------- |
RT
P1
0:RITfunctionOFF
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
1:RITfunctionON
Set
| R T P1 | ;     |       |     |
| ------ | ----- | ----- | --- |
| 1 2 3  | 4 5 6 | 7 8 9 | 10  |
Read
| R T   | ;     |       |     |
| ----- | ----- | ----- | --- |
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
Answer
| R T P1                           | ;   |     |             |
| -------------------------------- | --- | --- | ----------- |
| RU MovestheRIToffsetfrequencyup. |     |     | Parameters: |
| SlowsdownthescanspeedinScanmode. |     |     | P1          |
00000~99999(theoffsetfrequencyinHz)
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
P2
| Set    |          |      | 1~9:Scanspeed |
| ------ | -------- | ---- | ------------- |
| R U P1 | P1 P1 P1 | P1 ; |               |
WhenScanisOFF:
1 2 3 4 5 6 7 8 9 10 Ifnoparameterisspecified,thefrequencyincreasesby
| Read |     |     | 1stepup. |
| ---- | --- | --- | -------- |
R U
|     | ;   |     | WhenScanisON: |
| --- | --- | --- | ------------- |
RU;toreadthecurrentscanspeed.
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
RUnnnnn;(nnnnn=Anynumber)todecreasethescan
Answer
| R U |     |     | speedby1step. |
| --- | --- | --- | ------------- |
P2 ;
| Setsthereceiverfunctionstatus. |     |     | Parameters: |
| ------------------------------ | --- | --- | ----------- |
RX
P1
0:Always0fortheTS-480
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
Set
| R X   | ;     |       |     |
| ----- | ----- | ----- | --- |
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
Read
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
Answer
| R X P1                               | ;   |     |             |
| ------------------------------------ | --- | --- | ----------- |
| SC SetsorreadstheSCANfunctionstatus. |     |     | Parameters: |
P1/P2
0:ScanOFF
| 1 2 3 | 4 5 6 | 7 8 9 | 10 1:ScanON |
| ----- | ----- | ----- | ----------- |
4:ToneScanON
Set
| S C P1 | ;   |     | 5:CTCSSScanON |
| ------ | --- | --- | ------------- |
P3
| 1 2 3 | 4 5 6 | 7 8 9 | 10 0:NormalScan |
| ----- | ----- | ----- | --------------- |
1:ProgramScan(Slowdown)
Read
| S C | ;   |     |     |
| --- | --- | --- | --- |
WhenP1=1parameterissent,thetransceiverperforms
1 2 3 4 5 6 7 8 9 10 eitherProgramScanorVFOScandependingontheVFO
mode. InMemoryRecallmode,itperformseitherGroup
| Answer |      |     | ScanorAll-ChannelScandependingonthetransceiver |
| ------ | ---- | --- | ---------------------------------------------- |
| S C P2 | P3 ; |     |                                                |
status.
18

PC CONTROL COMMAND
| SetsorreadstheCWBreak-intimedelay. |     |     | Parameters: |
| ---------------------------------- | --- | --- | ----------- |
SD
P1
0000~1000ms(instepsof50ms)
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
0000isFBK(FullBreak-in)
Set
| S D P1 | P1 P1 P1 | ;     |     |
| ------ | -------- | ----- | --- |
| 1 2 3  | 4 5 6    | 7 8 9 | 10  |
Read
| S D   | ;     |       |     |
| ----- | ----- | ----- | --- |
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
Answer S D
| P1                               | P1 P1 P1 | ;   |             |
| -------------------------------- | -------- | --- | ----------- |
| SetsorreadstheDSPfiltersettings. |          |     | Parameters: |
SH
P1
00~13
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
SSB/FM(Hz)
Set
| S H |     |     | 00:1000,01:1200,02:1400,03:1600,04:1800,05:2000, |
| --- | --- | --- | ------------------------------------------------ |
P1 P1 ;
06:2200,07:2400,08:2600,09:2800,10:3000,11:3400
| 1 2 3 | 4 5 6 | 7 8 9 | 10 12:4000,13:5000 |
| ----- | ----- | ----- | ------------------ |
| Read  |       |       | AM(Hz)             |
| S H   | ;     |       |                    |
00:2500,01:3000,02:4000,03:5000
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
WhenMenuNo.45isON,specifythecenterfrequencyfor
Answer
| S H P1 | P1 ; |     | thefilter. |
| ------ | ---- | --- | ---------- |
00:1000Hz,01:1500Hz,02:2210Hz
| SetsorreadstheDSPfiltersettings. |     |     | Parameters: |
| -------------------------------- | --- | --- | ----------- |
SL
P1
00~11
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
SSB/FM(Hz)
Set
| S L P1 | P1 ; |     | 00:0,01:50,02:100,03:200,04:300,05:400,06:500 |
| ------ | ---- | --- | --------------------------------------------- |
07:600,08:700,09:800,10:900,11:1000
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
AM(Hz)
| Read |     |     | 00:0,01:100,02:200,03:500 |
| ---- | --- | --- | ------------------------- |
| S L  | ;   |     |                           |
1 2 3 4 5 6 7 8 9 10 WhenMenuNo.45isON,specifythefilterbandwidth.
| Answer |     |     | 00:50,01:100,02:250,03:500,04:1000,05:1500, |
| ------ | --- | --- | ------------------------------------------- |
S L
| P1                     | P1 ; |     | 06:2400(Hz) |
| ---------------------- | ---- | --- | ----------- |
| ReadstheS-meterstatus. |      |     | Parameters: |
SM
P1
0:Always0fortheTS-480.
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
P2
Set
Meterreadings
0000~0020
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
Read
| S M P1 | ;     |       |     |
| ------ | ----- | ----- | --- |
| 1 2 3  | 4 5 6 | 7 8 9 | 10  |
Answer
| S M P1                       | P2 P2 P2 | P2 ; |             |
| ---------------------------- | -------- | ---- | ----------- |
| Setsandreadsthesquelchlevel. |          |      | Parameters: |
SQ
P1
0:Always0fortheTS-480.
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
P2
Set
| S Q P1 | P2 P2 P2 | ;   | Squelchlevel |
| ------ | -------- | --- | ------------ |
000~255
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
Read
S Q
P1 ;
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
Answer
| S Q P1 | P2 P2 P2 | ;   |     |
| ------ | -------- | --- | --- |
19

PC CONTROL COMMAND
| Resetsthetransceiver. |     |     |     | Parameters: |
| --------------------- | --- | --- | --- | ----------- |
SR
P1
1:VFOreset
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |
| --- | ----- | ----- | ---- | --- |
2:Fullreset
Set
| S R | P1 ;  |       |      |     |
| --- | ----- | ----- | ---- | --- |
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |
Read
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |
| --- | ----- | ----- | ---- | --- |
Answer
| SetsorreadstheProgramScanpausefrequency. |     |     |     | Parameters: |
| ---------------------------------------- | --- | --- | --- | ----------- |
SS
P1
0~9:MemoryChannelnumberfortheProgramScan
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |
| --- | ----- | ----- | ---- | --- |
(0:MemoryChannel90~9:Memorychannel99)
| S S   | P1 P2 P3 | P3 P3 P3 | P3 P3 | P2                                |
| ----- | -------- | -------- | ----- | --------------------------------- |
| Set   |          |          |       | 0~4:Slowdownfrequency(5locations) |
| 11 12 | 13 14 15 | 16 17 18 | 19 20 |                                   |
P3
Slowdownfrequency(11-digit)
| P3 P3 | P3 P3 P3 | ;   |     |     |
| ----- | -------- | --- | --- | --- |
1 2 3 4 5 6 7 8 9 10 IfthespecifiedP1Memorychannelisempty,thecommand
| Read |       |     |     | becomesinvalid. |
| ---- | ----- | --- | --- | --------------- |
| S S  | P1 P2 | ;   |     |                 |
TheP2parametermustbespecifiedsequenciallyfrom0. If
thepreviousparameterisnotspecified,theparametercannot
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |
| --- | ----- | ----- | ---- | --- |
beaccepted.
S S P1 P2 P3 P3 P3 P3 P3 P3 Theslowdownfrequencyparametermustbewithinthe
frequencyrangeofeachMemorychannel.
Answer
| 11 12                                     | 13 14 15 | 16 17 18 | 19 20 |             |
| ----------------------------------------- | -------- | -------- | ----- | ----------- |
| P3 P3                                     | P3 P3 P3 | ;        |       |             |
| SetsorreadstheMULTIcontrolfrequencysteps. |          |          |       | Parameters: |
ST
P1
SSB/CW/FSKmode:00~04
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |
| --- | ----- | ----- | ---- | --- |
00:0.5kHz,01:1kHz,02:2.5kHz,03:5kHz,04:10kHz
Set
| S T | P1 P1 | ;   |     | AM/FMmode:00~09 |
| --- | ----- | --- | --- | --------------- |
00:5kHz,01:6.25kHz,02:10kHz,03:12.5kHz,
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |
| --- | ----- | ----- | ---- | --- |
04:15kHz,05:20kHz,06:25kHz,07:30kHz,
Read
| S T |     |     |     | 08:50kHz,09:100kHz |
| --- | --- | --- | --- | ------------------ |
;
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |
| --- | ----- | ----- | ---- | --- |
Answer
| S T                                           | P1 P1 | ;   |     |             |
| --------------------------------------------- | ----- | --- | --- | ----------- |
| SetsorreadstheProgramScan(VGROUP)/MemoryGroup |       |     |     | Parameters: |
SU
| (MGROUP)selectionstatus. |     |     |     | P1  |
| ------------------------ | --- | --- | --- | --- |
0:ProgramScanGroup(VGROUP)
1:MemoryGroup(MGROUP)
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |
| --- | ----- | ----- | ---- | --- |
P2
| S U |          |          |       | Group0. 0:Unselected,1~9:Selected |
| --- | -------- | -------- | ----- | --------------------------------- |
|     | P1 P2 P3 | P4 P5 P6 | P7 P8 |                                   |
P3
Set
Group1. 0:Unselected,1~9:Selected
| 11 12 | 13 14 15 | 16 17 18 | 19 20 |     |
| ----- | -------- | -------- | ----- | --- |
P4
Group2. 0:Unselected,1~9:Selected
| P9 P10 | P11 ; |     |     |     |
| ------ | ----- | --- | --- | --- |
P5
Group3. 0:Unselected,1~9:Selected
| 1 2 | 3 4 5 | 6 7 8 | 9 10 |     |
| --- | ----- | ----- | ---- | --- |
P6
Read
Group4. 0:Unselected,1~9:Selected
| S U | P1 ; |     |     |     |
| --- | ---- | --- | --- | --- |
P7
Group5. 0:Unselected,1~9:Selected
| 1 2 | 3 4 5 | 6 7 8 | 9 10 | P8  |
| --- | ----- | ----- | ---- | --- |
Group6. 0:Unselected,1~9:Selected
| S U | P1 P2 P3 | P4 P5 P6 | P7 P8 | P9  |
| --- | -------- | -------- | ----- | --- |
Group7. 0:Unselected,1~9:Selected
Answer
| 11 12 | 13 14 15 | 16 17 18 | 19 20 | P10 |
| ----- | -------- | -------- | ----- | --- |
Group8. 0:Unselected,1~9:Selected
| P9 P10 | P11 ; |     |     | P11 |
| ------ | ----- | --- | --- | --- |
Group9. 0:Unselected,1~9:Selected
20

PC CONTROL COMMAND
| ExecutetheMemoryTransferfunction. |     |     | Parameters: |
| --------------------------------- | --- | --- | ----------- |
SV
Noparameter
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
Set
| S V   | ;     |       |     |
| ----- | ----- | ----- | --- |
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
Read
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
Answer
| SetsorreadstheTonefrequencynumber. |     |     | Parameters: |
| ---------------------------------- | --- | --- | ----------- |
TN
P1
00~42
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
Set
| T N P1 | P1 ; |     | Refertopage32oftheTS-480instructionmanualforthe |
| ------ | ---- | --- | ----------------------------------------------- |
Tonenumbersandfrequencies.
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
Read
| T N   | ;     |       |     |
| ----- | ----- | ----- | --- |
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
Answer
| T N P1                            | P1 ; |     |             |
| --------------------------------- | ---- | --- | ----------- |
| SetsorreadstheTonefunctionON/OFF. |      |     | Parameters: |
TO
P1
0:TonefunctionOFF
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
1:TonefunctionON
Set
| T O P1 | ;     |       |     |
| ------ | ----- | ----- | --- |
| 1 2 3  | 4 5 6 | 7 8 9 | 10  |
Read
T O
;
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
Answer
| T O P1                                 | ;   |     |             |
| -------------------------------------- | --- | --- | ----------- |
| TS SetsorreadstheTF-SETfunctionstatus. |     |     | Parameters: |
P1
0:TF-SETfunctionOFF
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
1:TF-SETfunctionON
Set
| T S P1 | ;     |       |     |
| ------ | ----- | ----- | --- |
| 1 2 3  | 4 5 6 | 7 8 9 | 10  |
Read
| T S   | ;     |       |     |
| ----- | ----- | ----- | --- |
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
Answer
| T S P1                         | ;   |     |             |
| ------------------------------ | --- | --- | ----------- |
| TX SetsthetransceiverinTXmode. |     |     | Parameters: |
P1
| 1 2 3 | 4 5 6 | 7 8 9 | 10 0:Normal(SEND)transmissionusingMICinput |
| ----- | ----- | ----- | ------------------------------------------ |
| Set   |       |       | 1:DTStransmissionusingANIinput             |
| T X   |       |       | 2:TXTunetransmission                       |
P1 ;
IfnoP1parameterisspecified,P1=0isused.
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
| Read  |       |       | P2  |
Always0fortheTS-480.
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
Answer
| T X P2 | ;   |     |     |
| ------ | --- | --- | --- |
21

PC CONTROL COMMAND
| Setsorreadsthemicroprocessorfimwaretype. |     |     | Parameters: |
| ---------------------------------------- | --- | --- | ----------- |
TY
P1
Reserved
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
P2
Set
0:TS-480HX(200W)
1:TS-480SAT(100W+AT)
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
2:Japanese50Wtype
| Read  |       |       | 3:Japanese20Wtype |
| ----- | ----- | ----- | ----------------- |
| T Y   | ;     |       |                   |
| 1 2 3 | 4 5 6 | 7 8 9 | 10                |
Answer T Y
| P1                         | P1 P2 ; |     |             |
| -------------------------- | ------- | --- | ----------- |
| DetectsthePLLunlockstatus. |         |     | Parameters: |
UL
P1
0:Lock
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
1:Unlock
Set
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
Read
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
Answer
| U L P1                      | ;   |     |             |
| --------------------------- | --- | --- | ----------- |
| EmulatesthemicrophoneUPkey. |     |     | Parameters: |
UP
P1
00~99
| 1 2 | 3 4 5 6 | 7 8 | 9 10 |
| --- | ------- | --- | ---- |
Set
U P P1 P1 ; IfnoP1parameterisspecified,thecommandisinterpreted
as1stepup.
| 1 2 | 3 4 5 6 | 7 8 | 9 10 |
| --- | ------- | --- | ---- |
InMemorymodeandQuickMemorymode,commands
Read
withoutparametersaretreatedasMemorychannelup
commands. Withparameters,theyaretreatedasfrequency
| 1 2 | 3 4 5 6 | 7 8 | 9 10 upcommands. |
| --- | ------- | --- | ---------------- |
Answer
| VD SetsorreadstheVOXdelaytime. |     |     | Parameters: |
| ------------------------------ | --- | --- | ----------- |
P1
0000~3000ms(instepsof150)
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
| ----- | ----- | ----- | --- |
Set
| V D P1 | P1 P1 P1 | ;     |     |
| ------ | -------- | ----- | --- |
| 1 2 3  | 4 5 6    | 7 8 9 | 10  |
Read
| V D   | ;     |       |     |
| ----- | ----- | ----- | --- |
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
Answer
| V D P1                    | P1 P1 P1 | ;   |             |
| ------------------------- | -------- | --- | ----------- |
| VG SetsorreadstheVOXGAIN. |          |     | Parameters: |
P1
| 1 2 3 | 4 5 6 | 7 8 9 | 10 000~009 |
| ----- | ----- | ----- | ---------- |
Set
V G
| P1    | P1 P1 ; |       |     |
| ----- | ------- | ----- | --- |
| 1 2 3 | 4 5 6   | 7 8 9 | 10  |
Read
| V G   | ;     |       |     |
| ----- | ----- | ----- | --- |
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |
Answer
| V G P1 | P1 P1 ; |     |     |
| ------ | ------- | --- | --- |
22

PC CONTROL COMMAND
| EmulatestheVOICE1orVOICE2key. |     |     | Parameters: |     |
| ----------------------------- | --- | --- | ----------- | --- |
VR
P1
0:Normal
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |     |
| ----- | ----- | ----- | --- | --- |
1:VOICE1
Set
| V R P1 | ;   |     | 2:VOICE2 |     |
| ------ | --- | --- | -------- | --- |
3:DisabletheVoiceGuidefunction
| 1 2 3 | 4 5 6 | 7 8 9 | 10                                               |     |
| ----- | ----- | ----- | ------------------------------------------------ | --- |
| Read  |       |       | AfterP1=3issenttothetransceiver,P1=1and2cannotbe |     |
used. TousetheP1=1and2parameters,firstsendP1=0to
1 2 3 4 5 6 7 8 9 10 resetthestatus. WhenthetransceiveristurnedOFF,it
resetstoP1=0.
Answer
| EqualizesVFOAandVFOBsettings. |     |     | Parameters: |     |
| ----------------------------- | --- | --- | ----------- | --- |
VV
None
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |     |
| ----- | ----- | ----- | --- | --- |
Set
| V V   | ;     |       |     |     |
| ----- | ----- | ----- | --- | --- |
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |     |
Read
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |     |
| ----- | ----- | ----- | --- | --- |
Answer
| SetsorreadstheVOXfunctionstatus. |     |     | Parameters: |     |
| -------------------------------- | --- | --- | ----------- | --- |
VX
P1
0:VOXfunctionOFF
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |     |
| ----- | ----- | ----- | --- | --- |
1:VOXfunctionON
Set
| V X P1 | ;     |       |     |     |
| ------ | ----- | ----- | --- | --- |
| 1 2 3  | 4 5 6 | 7 8 9 | 10  |     |
Read
V X
;
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |     |
| ----- | ----- | ----- | --- | --- |
Answer
| V X P1                                               | ;   |     |             |     |
| ---------------------------------------------------- | --- | --- | ----------- | --- |
| XI Readsthetransmissionfrequency,modeandMULTIcontrol |     |     | Parameters: |     |
| frequencystepsize.                                   |     |     | P1          |     |
1 2 3 4 5 6 7 8 9 10 ThefrequencyinHz(11-digit). Forexample,00014195000
| Set |     |     | for14.195MHz. |     |
| --- | --- | --- | ------------- | --- |
P2
Transmissionmode. RefertotheMDcommandparameters.
| 1 2 3 | 4 5 6 | 7 8 9 | 10 P3                          |              |
| ----- | ----- | ----- | ------------------------------ | ------------ |
| Read  |       |       | MULTIcontrolfrequencystepsize. | RefertotheST |
| X T   | ;     |       |                                |              |
commandparameters.
| 1 2 3  | 4 5 6    | 7 8 9    | 10  |     |
| ------ | -------- | -------- | --- | --- |
| X T P1 | P1 P1 P1 | P1 P1 P1 | P1  |     |
Answer
| 11 12 13 | 14 15 16 | 17 18 19 | 20  |     |
| -------- | -------- | -------- | --- | --- |
| P1 P1 P1 | P2 P3 P3 | ;        |     |     |
23

PC CONTROL COMMAND
| Setsandreadstheoffsetdirectionandfrequencyforthe |     |     | Parameters: |     |
| ------------------------------------------------ | --- | --- | ----------- | --- |
XO
| transvertermode. |     |     | P1  |     |
| ---------------- | --- | --- | --- | --- |
Offsetdirection.
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |     |
| ----- | ----- | ----- | --- | --- |
0:Plusdiretion
| X O P1   | P2 P2 P2 | P2 P2 P2 | P2 1:Minusdirection |     |
| -------- | -------- | -------- | ------------------- | --- |
| Set      |          |          | P2                  |     |
| 11 12 13 | 14 15 16 | 17 18 19 | 20                  |     |
Offsetfrequency(11-digit). Forexample,00094000000for
| P2 P2 P2 | P2 ;  |       | 94.000MHz. | Theblankdigitsmustbe0. |
| -------- | ----- | ----- | ---------- | ---------------------- |
| 1 2 3    | 4 5 6 | 7 8 9 | 10         |                        |
Read
| X O    | ;        |          |     |     |
| ------ | -------- | -------- | --- | --- |
| 1 2 3  | 4 5 6    | 7 8 9    | 10  |     |
| X O P1 | P2 P2 P2 | P2 P2 P2 | P2  |     |
Answer
| 11 12 13                         | 14 15 16 | 17 18 19 | 20          |     |
| -------------------------------- | -------- | -------- | ----------- | --- |
| P2 P2 P2                         | P2 ;     |          |             |     |
| SetsorreadstheXITfunctionstatus. |          |          | Parameters: |     |
XT
P1
0:XITfunctionOFF
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |     |
| ----- | ----- | ----- | --- | --- |
1:XITfunctionON
Set
| X T P1 | ;     |       |     |     |
| ------ | ----- | ----- | --- | --- |
| 1 2 3  | 4 5 6 | 7 8 9 | 10  |     |
Read
| X T   | ;     |       |     |     |
| ----- | ----- | ----- | --- | --- |
| 1 2 3 | 4 5 6 | 7 8 9 | 10  |     |
Answer
| X T P1 | ;   |     |     |     |
| ------ | --- | --- | --- | --- |
24
