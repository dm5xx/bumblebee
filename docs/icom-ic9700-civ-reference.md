CI-V REFERENCE GUIDE
VHF/UHF ALL MODE TRANSCEIVER
|9700

Table of contents
| Remote control                       | ———————————————— |        | 2   |
| ------------------------------------ | ---------------- | ------ | --- |
| ? Remote control (CI-V) information  |                  | ……………… | 2   |
| D CI-V connection                    | ……………………………………   |        | 2   |
| D Preparing ……………………………………………        |                  |        | 3   |
| D About the data format ……………………………… |                  |        | 3   |
D Command table
|                    | …………………………………… |     | 4   |
| ------------------ | -------------- | --- | --- |
| D Command formats  | ………………………………   |     | 13  |
11

Remote control
?
Remote control (CI-V) information
D CI-V connection
The transceiver’s operating frequency, mode, VFO and memory selection, can be remotely controlled using a PC.
The Icom Communications Interface V (CI-V) controls the transceiver.
Select your connection method from the following:
• A USB cable (A-B type, user supplied)
The required USB driver and driver installation guide can
• Connection example
be downloaded from the Icom web site.
Go to “ http://www.icom.co.jp/world/Support ,” and then
A/B USB cable
click “Firmware Updates / Software downloads.”
L The download procedure on the web page may be changed
To the [USB] port
without notice.
L Make the connection as short as possible. The transceiver
To a USB port
may not be recognized by the controller, depending on the PC
USB cable length.
• The optional OPC-2350LU (DATA CABLE)
NOTE: Before you start sending data, be sure to set the
following items. • Connection example
• Set “DATA Function” to “CI-V.”
(SET > Connectors > USB (B)/DATA Function)
To the [DATA] jack
To a USB port
OPC-2350LU
PC
• The optional CT-17 (CI-V LEVEL CONVERTER)
Connects to a PC with an RS-232C port.
• Connection example
DC 9 V?15 V
RS-232C
cable
PC
ct-17
mini-plug cable
IC-9700
To the [REMOTE] jack
2

Remote control
?  Remote control (CI-V) information(Continued)
D Preparing
The Icom Communications Interface V (CI-V) is used for remote control.
To control the transceiver, first set its address, data communication speed, and transceive function.
These settings are set in the Set mode (Refer to the IC-9700 instruction manual).
D About the data format
The CI-V system can be written using the following data formats. Data formats differ according to command
numbers. A data area or sub command is added for some commands.
| Controller to IC-9700 |       |              |     | OK message to controller |       |     |
| --------------------- | ----- | ------------ | --- | ------------------------ | ----- | --- |
| q w                   | e r   | t y          | u   |                          |       |     |
| FE FE A2              | E0 Cn | Sc Data area | FD  | FE FE E0                 | A2 FB | FD  |
edoc KO )dexif(
|     |                | )elbat dnammoc eht ees( rebmun dnammoc buS )elbat dnammoc eht ees( yromem ro ycneuqerf |     |     |     |     |
| --- | -------------- | -------------------------------------------------------------------------------------- | --- | --- | --- | --- |
|     | rebmun dnammoC | rof atad edoc DCB                                                                      |     |     |     |     |
sserdda tluafed sserdda tluafed egassem fo dnE sserdda tluafed sserdda tluafed egassem fo dnE
| s’reviecsnarT |     | yrtne rebmun |     |     | s’reviecsnarT |     |
| ------------- | --- | ------------ | --- | --- | ------------- | --- |
elbmaerP )dexif( edoc s’rellortnoC )dexif( edoc elbmaerP )dexif( edoc s’rellortnoC )dexif( edoc
edoc GN
)dexif(
| FE FE E0              | A2 Cn | Sc Data area | FD  | FE FE E0                 | A2 FA | FD  |
| --------------------- | ----- | ------------ | --- | ------------------------ | ----- | --- |
| q w                   | e r   | t y          | u   |                          |       |     |
| IC-9700 to controller |       |              |     | NG message to controller |       |     |
3

Remote control
NOTE: Operation of some control dials overrides CI-V commands. If a control dial, such as the AF Volume dial that  has
a mark on it, is rotated after sending a CI-V command, the command will be overwritten by the operation.
D Command table
Cmd. Sub cmd. Data Description Cmd. Sub cmd. Data Description
00 See p. 13 Send the frequency data (transceive) 0F 10*2 Set the simplex operation
01 See p. 13 Send the mode data (transceive) 11*2 Set DUP– operation
02*1 See p. 13 Read the band edge frequencies 12*2 Set DUP+ operation
03*1 See p. 13 Read the operating frequency 13*2 Set DD Repeater Simplex mode (RPS)
| 04*1 See p. 13 | Read the operating mode |              |                           |
| -------------- | ----------------------- | ------------ | ------------------------- |
|                |                         | 10* 00 to 11 | Send/read the tuning step |
05*2 See p. 13 Set the operating frequency ( 00=OFF (10 Hz or 1 Hz),
06*2 See p. 13 Set the operating mode  01=100 Hz, 02=500 Hz, 03=1 kHz,
 04=5 kHz, 05=6.25 kHz, 06=10 kHz,
| 07  | Select the VFO mode |     |     |
| --- | ------------------- | --- | --- |
 07=12.5 kHz, 08=20 kHz, 09=25 kHz,
| 00  | Select VFO A |     |     |
| --- | ------------ | --- | --- |
 10=50 kHz, 11=100 kHz)
( In the satellite mode, selects the VFO  11* 00 Send/read attenuator OFF setting
|     | mode.)       | 10    | Send/read 10 dB attenuator setting     |
| --- | ------------ | ----- | -------------------------------------- |
| 01  | Select VFO B |       |                                        |
|     |              | 13 00 | Speech all data with voice synthesizer |
(In the satellite mode, “FA” (NG) is returned.)
(S meter level, frequency and mode)
| A0  | Equalize VFO A and VFO B    |     |                                             |
| --- | --------------------------- | --- | ------------------------------------------- |
|     |                             | 01  | Speech the operating frequency and S meter  |
| B0  | Exchange MAIN and SUB Bands |     | level by voice synthesizer                  |
D0 Select the main band 02 Speech the operating mode by voice synthesizer
| D1  | Select the sub band |     |     |
| --- | ------------------- | --- | --- |
L The mode is announced after the ongoing
| D2* 00 | Send/read main band selection |     | speech. |
| ------ | ----------------------------- | --- | ------- |
01 Send/read sub band selection 14* 01 0000 ~ 0255 Send/read the AF level
(0000=Minimum to 0255=Maximum)
| 08*2 | Select the Memory mode |                |                             |
| ---- | ---------------------- | -------------- | --------------------------- |
|      |                        | 02 0000 ~ 0255 | Send/read the RF gain level |
0001 to 0099 Select the Memory channel (Including the
(0000=Minimum to 0255=Maximum)
satellite mode)
(0001=M-CH01, 0099=M-CH99) 03 0000 ~ 0255 Send/read the squelch level
(0000=Minimum to 0255=Maximum)
0100 to 0105 Select program scan edge channel
|     |     | 06 0000 ~ 0255 | Send/read the NR level |
| --- | --- | -------------- | ---------------------- |
1A/1B to 3A/3B
|     | ( 0100/0101 (1A ch/1B ch),   |     | (0000=0%, 0255=100%) |
| --- | ---------------------------- | --- | -------------------- |
0104/0105 (3A ch/3B ch)) 07 0000 ~ 0255 Send/read [TWIN PBT] (PBT1) position
( 0000=max. Counter Clockwise, 0128=center,
0106, 0107 Select call channel C1/C2
0255=max. Clockwise)
(0106 (C1 ch), 0107 (C2 ch))
09 Memory write 08 0000 ~ 0255 Send/read [TWIN PBT] (PBT2) position
0A Memory copy to VFO ( 0000=max. Counter Clockwise, 0128=center,
0255=max. Clockwise)
| 0B               | Memory clear          |                |                                 |
| ---------------- | --------------------- | -------------- | ------------------------------- |
|                  |                       | 09 0000 ~ 0255 | Send/read CW pitch (5 Hz steps) |
|   0C*1 See p. 13 | Read frequency offset |                |                                 |
( 0000=300 Hz, 0128=600 Hz, 0255=900 Hz)
  0D*2 See p. 13 Send frequency offset 0A 0000 ~ 0255 Send/read RF power
| 0E 00 | Cancel the scan  |     | ( 0000=Minimum to 0255=Maximum) |
| ----- | ---------------- | --- | ------------------------------- |
01 Start a Programmed/memory scan  0B 0000 ~ 0255 Send/read MIC gain
| 02  | Start a Programmed scan  |                | (0000=Minimum to 0255=Maximum) |
| --- | ------------------------ | -------------- | ------------------------------ |
| 03  | Start a ?F scan          | 0C 0000 ~ 0255 | Send/read keying speed         |
(0000=6 WPM to 0255=48 WPM)
| 12  | Start a Fine programmed scan  |     |     |
| --- | ----------------------------- | --- | --- |
13 Start a Fine ?F scan 0D 0000 ~ 0255 Send/read Notch filter setting
22 Start a Memory scan ( 0000=max. Counter Clockwise, 0128=center,
0255=max. Clockwise)
| 23  | Start a Select memory scan |                |                          |
| --- | -------------------------- | -------------- | ------------------------ |
|     |                            | 0E 0000 ~ 0255 | Send/read the COMP level |
| 24  | Start a Mode Select scan   |                |                          |
(0000=0 to 0255=10)
| Ax*2 | Select ?F scan span |     |     |
| ---- | ------------------- | --- | --- |
(x=1 to 7) ( x=1 (±5 kHz), x=2 (±10 kHz), 0F 0000 ~ 0255 Send/read the Break-IN Delay setting
|     |  x=3 (±20 kHz), x=4 (±50 kHz),   |                | (0000=2.0 d to 0255=13.0 d) |
| --- | -------------------------------- | -------------- | --------------------------- |
|     |  x=5 (±100 kHz), x=6 (±500 kHz), | 12 0000 ~ 0255 | Send/read NB level          |
|     |  x=7 (±1 MHz))                   |                | (0000=0% to 0255=100%)      |
B0*2 Clear the Select channel setting 15 0000 ~ 0255 Send/read Monitor audio [MONI] level
(0000=0% to 0255=100%)
| B1*2 | Set as select channel                       |                |                        |
| ---- | ------------------------------------------- | -------------- | ---------------------- |
|      | ( The previously set number by CI-V is set  | 16 0000 ~ 0255 | Send/read the VOX gain |
(0000=0% to 0255=100%)
after turning power ON, or “1” is selected if
no selection is performed.) 17 0000 ~ 0255 Send/read the Anti VOX gain
(0000=0% to 0255=100%)
01 to 03 Set the channel as a Select channel
(01=SEL1, 02=SEL2, 03=SEL3) 19 0000 ~ 0255 Send/read LCD backlight brightness
(0000=0% to 0255=100%)
| B2*2 00 to 03 | Set the Select memory scan channel |                  |                                      |
| ------------- | ---------------------------------- | ---------------- | ------------------------------------ |
|               |                                    | 15*1 01 00 or 01 | Read noise or S-meter squelch status |
(00=ALL, 01=SEL1, 02=SEL2, 03=SEL3)
(00=Close, 01=Open)
| D0*2 | Set Scan resume OFF |                 |                    |
| ---- | ------------------- | --------------- | ------------------ |
|      |                     | 02 0000 to 0255 | Read S-meter level |
D3*2 Set Scan resume ON (Close&Delay) (0000=S0, 0120=S9, 0241=S9+60 dB)
0F *1 00 Read Split OFF setting 05 00 or 01 Read various squelch (tone squelch, and so
| 01  | Read Split ON setting |             | on) status          |
| --- | --------------------- | ----------- | ------------------- |
| 11  | Read DUP– operation   |             | (00=Close, 01=Open) |
|     |                       | 07 00 or 01 | Read the OVF status |
12 Read DUP+ operation
13 Read DD Repeater Simplex mode (RPS) (0 0=OVF indicator is OFF, 01=OVF indicator is ON)
00*2 Set Split function OFF 11 0000 ~ 0255 Read the PO meter level
(0000=0% to 0143=50% to 0213=100%)
| 01*2 | Set Split function ON |     |     |
| ---- | --------------------- | --- | --- |
4

Remote control
D Command table (Continued)
Cmd. Sub cmd. Data Description Cmd. Sub cmd. Data Description
17*3
15*1 12 0000 ~ 0255 Read SWR meter level See p. 10 Send CW messages
| (   0000=SWR1.0, 0048=SWR1.5, | 18 00 | Turn OFF the transceiver |
| ----------------------------- | ----- | ------------------------ |
|  0080=SWR2.0, 0120=SWR3.0)    | 01*4  | Turn ON the transceiver  |
13 0000 ~ 0255 Read ALC meter level 19*1 00 Read the transceiver ID
(0000=Minimum to 0120=Maximum)
|     | 1A* 00 See pp. 14, 15 | Send/read memory contents |
| --- | --------------------- | ------------------------- |
14 0000 ~ 0255 Read COMP meter level
|     | 01 See p. 15 | Send/read band stacking register contents |
| --- | ------------ | ----------------------------------------- |
(0000=0 dB, 0130=15 dB, 0210=25.5 dB)
|     | 02*5 See pp. 15, 16 | Send/read memory keyer contents |
| --- | ------------------- | ------------------------------- |
15 0000 ~ 0255 Read Vd meter level
(0000=0 V, 0013=10 V, 0241=16 V) 03 See p. 16 Send/read the selected IF filter width
16 0000 ~ 0255 Read Id meter level 04 See p. 16 Send/read the selected AGC time constant
( 0000=0 A, 0121=10 A, 0241=20 A) 05 0001 See p. 16 SET > Tone Control/TBW > RX >
16* 02 00 to 03 Send/read the Preamp/External Preamp Send/read SSB RX HPF/LPF settings
(00=P.AMP (OFF)/EXT-P.AMP (OFF),
|     | 0002 00 to 10 | SET > Tone Control/TBW > RX >  |
| --- | ------------- | ------------------------------ |
 01=P.AMP (ON)/EXT-P.AMP (OFF),  Send/read SSB RX Tone (Bass) level
 02=P.AMP (OFF)/EXT-P.AMP (ON),
(00=–5 to 10=+5)
 03=P.AMP (ON)/EXT-P.AMP (ON))
|     | 0003 00 to 10 | SET > Tone Control/TBW > RX >  |
| --- | ------------- | ------------------------------ |
12 01 to 03 Send/read the AGC time constant Send/read SSB RX Tone (Treble) level
(01=FAST, 02=MID, 03=SLOW)
(00=–5 to 10=+5)
22 00 or 01 Send/read the Noise blanker
|                 | 0004 See p. 16 | SET > Tone Control/TBW > RX >    |
| --------------- | -------------- | -------------------------------- |
| (00=OFF, 01=ON) |                | Send/read AM RX HPF/LPF settings |
40 00 or 01 Send/read the Noise reduction 0005 00 to 10 SET > Tone Control/TBW > RX >
| (00=OFF, 01=ON) |     | Send/read AM RX Tone (Bass) level |
| --------------- | --- | --------------------------------- |
41 00 or 01 Send/read the Auto Notch function
(00=–5 to 10=+5)
| (00=OFF, 01=ON) | 0006 00 to 10 | SET > Tone Control/TBW > RX >  |
| --------------- | ------------- | ------------------------------ |
42 00 or 01 Send/read the Repeater tone Send/read AM RX Tone (Treble) level
| (00=OFF, 01=ON) |                | (00=–5 to 10=+5)               |
| --------------- | -------------- | ------------------------------ |
|                 | 0007 See p. 16 | SET > Tone Control/TBW > RX >  |
43 00 or 01 Send/read the Tone squelch
| (00=OFF, 01=ON) |     | Send/read FM RX HPF/LPF settings |
| --------------- | --- | -------------------------------- |
44 00 or 01 Send/read the Speech compressor 0008 00 to 10 SET > Tone Control/TBW > RX >
| (00=OFF, 01=ON) |     | Send/read FM RX Tone (Bass) level |
| --------------- | --- | --------------------------------- |
(00=–5 to 10=+5)
45 00 or 01 Send/read the Monitor [MONI] function
| (00=OFF, 01=ON) | 0009 00 to 10 | SET > Tone Control/TBW > RX >  |
| --------------- | ------------- | ------------------------------ |
46 00 or 01 Send/read the VOX function Send/read FM RX Tone (Treble) level
| (00=OFF, 01=ON) |     | (00=–5 to 10=+5) |
| --------------- | --- | ---------------- |
47 00 to 02 Send/read the BK-IN function 0010 See p. 16 SET > Tone Control/TBW > RX >
( 00=BK-IN OFF, 01=Semi BK-IN ON,   Send/read DV RX HPF/LPF settings
02=Full BK-IN ON) 0011 00 to 10 SET > Tone Control/TBW > RX >
48 00 or 01 Send/read the Manual Notch function Send/read DV RX Tone (Bass) level
| (00=OFF, 01=ON) |     | (00=–5 to 10=+5) |
| --------------- | --- | ---------------- |
4A 00 or 01 Send/read the AFC function 0012 00 to 10 SET > Tone Control/TBW > RX >
| (00=OFF, 01=ON) |     | Send/read Auto DV RX Tone (Treble) level |
| --------------- | --- | ---------------------------------------- |
(00=–5 to 10=+5)
4B 00 or 01 Send/read the DTCS function
(00=OFF, 01=ON) 0013 See p. 16 SET > Tone Control/TBW > RX >
4F 00 or 01 Send/read the Twin peak filter Send/read CW RX HPF/LPF settings
(00=OFF, 01=ON) 0014 See p. 16 SET > Tone Control/TBW > RX >
( Can be turned ON only when Mark and Shift  Send/read RTTY RX HPF/LPF settings
are set to 2125 Hz and 170 Hz, respectively) 0015 00 to 10 SET > Tone Control/TBW > TX >
50 00 or 01 Send/read the Dial lock function Send/read SSB TX Tone (Bass) level
(00=–5 to 10=+5)
(00=OFF, 01=ON)
|     | 0016 00 to 10 | SET > Tone Control/TBW > TX >  |
| --- | ------------- | ------------------------------ |
56 00 or 01 Send/read the DSP IF filter type
| (00=SHARP, 01=SOFT) |     | Send/read SSB TX Tone (Treble) level  |
| ------------------- | --- | ------------------------------------- |
57 00 to 02 Send/read the Manual Notch width (00=–5 to 10=+5)
|     | 0017 See p. 16 | SET > Tone Control/TBW > TX >  |
| --- | -------------- | ------------------------------ |
(00=WIDE, 01=MID, 02=NAR)
Send/read SSB TX bandwidth for wide
58 00 to 02 Send/read SSB transmit bandwidth
(00=WIDE, 01=MID, 02=NAR) 0018 See p. 16 SET > Tone Control/TBW > TX >
Send/read SSB TX bandwidth for mid
( One of following values is applied, depending
|     | 0019 See p. 16 | SET > Tone Control/TBW > TX >  |
| --- | -------------- | ------------------------------ |
on the “COMP” status (ON or OFF):
 WIDE (Command: 1A 05 0017),   Send/read SSB TX bandwidth for narrow
 MID (Command: 1A 05 0018) or  0020 See p. 16 SET > Tone Control/TBW > TX >
 NAR (Command: 1A 05 0019))
SSB-D TX passband width
59 00 or 01 Send/read the sub band (the Dualwatch  0021 00 to 10 SET > Tone Control/TBW > TX >
| function) |     | Send/read AM TX Tone (Bass) level |
| --------- | --- | --------------------------------- |
(00=OFF, 01=ON)
(00=–5 to 10=+5)
5A 00 or 01 Send/read the satellite mode 0022 00 to 10 SET > Tone Control/TBW > TX >
| (00=OFF, 01=ON) |     | Send/read AM TX Tone (Treble) level  |
| --------------- | --- | ------------------------------------ |
5B 00 to 02 Send/read the DSQL (Digital Call Sign  (00=–5 to 10=+5)
squelch)/CSQL (Digital Code squelch) setting
|                            | 0023 00 to 10 | SET > Tone Control/TBW > TX >     |
| -------------------------- | ------------- | --------------------------------- |
| (DV mode only)             |               | Send/read FM TX Tone (Bass) level |
| ( 00=OFF, 01=DSQL,02=CSQL) |               | (00=–5 to 10=+5)                  |
5C 00 to 02 Set the GPS TX mode 0024 00 to 10 SET > Tone Control/TBW > TX >
(00= OFF, 01= D-PRS, 02= NMEA) Send/read FM TX Tone (Treble) level
| 00 to 03,   Set the Tone squelch function |     | (00=–5 to 10=+5) |
| ----------------------------------------- | --- | ---------------- |
06 to 09 ( 00=OFF, 01=TONE, 02=TSQL, 03=DTCS,   0025 00 to 10 SET > Tone Control/TBW > TX >
06=DTCS (T), 07=TONE (T)/DTCS (R),   Send/read DV TX Tone (Bass) level
| 08=DTCS (T)/TSQL (R),   |     | (00=–5 to 10=+5) |
| ----------------------- | --- | ---------------- |
09=TONE (T)/TSQL (R))
|     | 0026 00 to 10 | SET > Tone Control/TBW > TX >  |
| --- | ------------- | ------------------------------ |
65 00 or 01 Set the IP Plus function Send/read DV TX Tone (Treble) level
| (00=OFF, 01=ON) |     | (00=–5 to 10=+5) |
| --------------- | --- | ---------------- |
5

Remote control
D Command table (Continued)
Cmd. Sub cmd. Data Description Cmd. Sub cmd. Data Description
1A* 05 0027 0000 ~ 0255 SET > Function > Beep Level 1A* 05 0056 00 or 01 SET > Function > SPEECH >
|     | (0000=Minimum to 0255=Maximum) |     | MODE SPEECH |
| --- | ------------------------------ | --- | ----------- |
0028 00 or 01 SET > Function > Beep Level Limit (00=OFF, 01=ON)
(00=OFF, 01=ON) 0057 0000 ~ 0255 SET > Function > SPEECH > SPEECH Level
(0000=0% to 0255=100%)
| 0029 00 or 01 | SET > Function > Beep (Confirmation) |     |     |
| ------------- | ------------------------------------ | --- | --- |
(00=OFF, 01=ON) 0058 00 or 01 SET > Function > [SPEECH/LOCK] Switch
0030 00 or 01 SET > Function > Band Edge Beep (00=SPEECH/LOCK, 01=LOCK/SPEECH)
|     | (00=OFF, 01=ON) | 0059 00 or 01 | SET > Function > Lock Function |
| --- | --------------- | ------------- | ------------------------------ |
( ON = Beep sounds with a default amateur
(00=MAIN DIAL, 01=PANEL)
|     | band)                           | 0060 00 or 01 | SET > Function > Memo Pad Quantity |
| --- | ------------------------------- | ------------- | ---------------------------------- |
| 02  | SET > Function > Band Edge Beep |               | (00=5 ch, 01=10 ch)                |
(02=ON (User)) 0061 00 to 02 SET > Function > MAIN DIAL Auto TS
| 03  | SET > Function > Band Edge Beep |     |     |
| --- | ------------------------------- | --- | --- |
(00=OFF, 01=Low, 02=High)
(03=ON (User) & TX Limit)
|     |     | 0062 00 or 01 | SET > Function > MIC Up/Down Speed |
| --- | --- | ------------- | ---------------------------------- |
0031 0050 ~ 0200 SET > Function > Beep Sound (MAIN) (00=Slow, 01=Fast)
(0050=500 Hz to 0200=2000 Hz)
|     |     | 0063 00 or 01 | SET > Function > AFC Limit |
| --- | --- | ------------- | -------------------------- |
0032 0050 ~ 0200 SET > Function > Beep Sound (SUB) (00=OFF, 01=ON)
(0050=500 Hz to 0200=2000 Hz)
|     |     | 0064 00 to 02 | SET > Function > [NOTCH] Switch (SSB) |
| --- | --- | ------------- | ------------------------------------- |
0033 00 or 01 SET > Function > Sub Band Mute (TX) >   (00=Auto, 01=Manual, 02=Auto/Manual)
Speaker/Phones
(00=OFF, 01=ON) 0065 00 to 02 SET > Function > [NOTCH] Switch (AM)
(00=Auto, 01=Manual, 02=Auto/Manual)
| 0034 00 or 01 | SET > Function > Sub Band Mute (TX) > USB |               |                    |
| ------------- | ----------------------------------------- | ------------- | ------------------ |
|               |                                           | 0066 00 or 01 | SET > Function >   |
(00=OFF, 01=ON)
SSB/CW Synchronous Tuning
| 0035 00 or 01 | SET > Function > Sub Band Mute (TX) > LAN |               |                                 |
| ------------- | ----------------------------------------- | ------------- | ------------------------------- |
|               | (00=OFF, 01=ON)                           |               | (00=OFF, 01=ON)                 |
|               |                                           | 0067 00 or 01 | SET > Function > CW Normal Side |
| 0036 00 to 02 | SET > Function > RF/SQL Control           |               |                                 |
(00=LSB, 01=USB)
(00=Auto, 01=SQL, 02=RF+SQL)
|               |                             | 0068 00 or 01 | SET > Function > Screen Keyboard Type |
| ------------- | --------------------------- | ------------- | ------------------------------------- |
| 0037 00 or 01 | SET > Function >            |               |                                       |
|               | FM/DV Center Error function |               | (00=Ten-key, 01=Full Keyboard)        |
|               | (00=OFF, 01=ON)             | 0069 00 to 02 | SET > Function >                      |
Screen Full Keyboard Layout
| 0038 00 to 05 | SET > Function > TX Delay > 144M |     |     |
| ------------- | -------------------------------- | --- | --- |
(00=English, 01=German, 02=French)
(00=OFF, 01=10 ms, 02=15 ms,
|     |  03=20 ms, 04=25 ms, 05=30 ms) | 0070 00 or 01 | SET > Function >   |
| --- | ------------------------------ | ------------- | ------------------ |
Screen Capture [POWER] Switch
| 0039 00 to 05 | SET > Function > TX Delay > 430M |     |     |
| ------------- | -------------------------------- | --- | --- |
(00=OFF, 01=ON)
(00=OFF, 01=10 ms, 02=15 ms,
|     |                                | 0071 00 or 01 | SET > Function > Screen Capture File Type |
| --- | ------------------------------ | ------------- | ----------------------------------------- |
|     |  03=20 ms, 04=25 ms, 05=30 ms) |               | (00=PNG, 01=BMP)                          |
0040 00 to 05 SET > Function > TX Delay > 1200M 0072 0000 ~ 0255 SET > Function > REF Adjust
(00=OFF, 01=10 ms, 02=15 ms,
(0000=0%, 0255=100%)
 03=20 ms, 04=25 ms, 05=30 ms)
|               |                                 | 0073 0000 ~ 0255 | SET > Function > REF Adjust (FINE) |
| ------------- | ------------------------------- | ---------------- | ---------------------------------- |
| 0041 00 to 05 | SET > Function > Time-Out Timer |                  |                                    |
(0000=0%, 0255=100%)
( 00=OFF, 01=3 min., 02=5 min., 03=10 min.,  0074 00 to 03 SET > DV/DD Set > Standby Beep
04=20 min., 05=30 min.)
( 00=OFF, 01=ON, 02=ON (to me: High Tone),
| 0042 00 or 01 | SET > Function > PTT Lock |     |     |
| ------------- | ------------------------- | --- | --- |
03=ON (to me: Alarm/High Tone))
|     | (00=OFF, 01=ON) | 0075 00 to 02 | SET > DV/DD Set > Auto Reply |
| --- | --------------- | ------------- | ---------------------------- |
0043 00 or 01 SET > Function > SPLIT > Quick SPLIT (00=OFF, 01=ON, 02=Voice)
(00=OFF, 01=ON)
|     |     | 0076 00 or 01 | SET > DV/DD Set > DV Data TX |
| --- | --- | ------------- | ---------------------------- |
( Setting the [SPLIT] key operation when it is
( 00=PTT 01=Auto)
held down for 1 second.)
0044 See p. 16 SET > Function > SPLIT > FM SPLIT Offset 0077 00 or 01 SET > DV/DD Set > DV Fast Data > Fast Data
(00=OFF, 01=ON)
0045 00 or 01 SET > Function > SPLIT > SPLIT LOCK 0078 00 or 01 SET > DV/DD Set > DV Fast Data >
(00=OFF, 01=ON)
GPS Data Speed
0046 00 or 01 SET > Function > Auto Repeater (00=Slow, 01=Fast)
|     | ( 00=OFF,                         | 0079 00 to 10 | SET > DV/DD Set > DV Fast Data >   |
| --- | --------------------------------- | ------------- | ---------------------------------- |
|     | 01=ON (DUP,TONE) for USA version) |               | TX Delay (PTT)                     |
0047 00 to 02 SET > Function > RTTY Mark Frequency (00=OFF, 01=1 sec. to 10=10 sec.)
(00=1275 Hz, 01=1615 Hz, 02=2125 Hz) 0080 00 to 02 SET > DV/DD Set > Digital Monitor
0048 00 to 02 SET > Function > RTTY Shift Width (00=Auto, 01=Digital, 02=Analog)
(00=170 Hz, 01=200 Hz, 02=425 Hz) 0081 00 or 01 SET > DV/DD Set > Digital Repeater Set
(00=OFF, 01=ON)
| 0049 00 or 01 | SET > Function > RTTY Keying Polarity |     |     |
| ------------- | ------------------------------------- | --- | --- |
(00=Normal, 01=Reverse) 0082 00 or 01 SET > DV/DD Set > DV Auto Detect
| 0050 00 or 01 | SET > Function > SPEECH >   |     | (00=OFF, 01=ON) |
| ------------- | --------------------------- | --- | --------------- |
SPEECH Language 0083 00 or 01 SET > DV/DD Set > RX Record (RPT)
|     | (00=English, 01=Japanese) |     | (00=ALL, 01=Latest Only) |
| --- | ------------------------- | --- | ------------------------ |
0051 00 or 01 SET > Function > SPEECH > Alphabet 0084 00 or 01 SET > DV/DD Set > BK
|     | (00=Normal, 01=Phonetic Code) |     | (00=OFF, 01=ON) |
| --- | ----------------------------- | --- | --------------- |
0052 00 or 01 SET > Function > SPEECH >   0085 00 or 01 SET > DV/DD Set > EMR
|     | SPEECH Speed |     | (00=OFF, 01=ON) |
| --- | ------------ | --- | --------------- |
(00=Slow, 01=Fast) 0086 0000 ~ 0255 SET > DV/DD Set > EMR AF Level
0053 00 to 02 SET > Function > SPEECH >   (0000=0%, 0255=100%)
RX Call Sign SPEECH
|     |     | 0087 00 or 01 | SET > DV/DD Set >   |
| --- | --- | ------------- | ------------------- |
(00=OFF, 01=ON (Kerchunk), 02=ON (All))
DD TX Inhibit (Power ON)
| 0054 00 or 01 | SET > Function > SPEECH >   |     | (00=OFF, 01=ON) |
| ------------- | --------------------------- | --- | --------------- |
RX>CS SPEECH
|     |     | 0088 00 or 01 | SET > DV/DD Set > DD Packet Output |
| --- | --- | ------------- | ---------------------------------- |
(00=OFF, 01=ON)
(00=Normal, 01=All)
| 0055 00 or 01 | SET > Function > SPEECH >   |               |                            |
| ------------- | --------------------------- | ------------- | -------------------------- |
|               | S-Level SPEECH              | 0089 00 or 01 | SET > QSO/RX Log > QSO Log |
(00=OFF, 01=ON)
(00=OFF, 01=ON)
6

Remote control
D Command table (Continued)
Cmd. Sub cmd. Data Description Cmd. Sub cmd. Data Description
1A* 05 0090 00 or 01 SET > QSO/RX Log > RX History Log 1A* 05 0117 00 or 01 SET > Connectors >
| (00=OFF, 01=ON) |     | ACC SEND Output > 144M |
| --------------- | --- | ---------------------- |
0091 00 to 02 SET > QSO/RX Log > CSV Format >   (00=OFF, 01=ON)
| Separator/Decimal | 0118 00 or 01 | SET > Connectors >   |
| ----------------- | ------------- | -------------------- |
( 00=Separator is “ , ” and Decimal is “ . ,”  ACC SEND Output > 430M
| 01=Separator is “ ; ” and Decimal is “ . ,”  |     | (00=OFF, 01=ON) |
| -------------------------------------------- | --- | --------------- |
02=Separator is “ ; ” and Decimal is “ , ”)
|     | 0119 00 or 01 | SET > Connectors >   |
| --- | ------------- | -------------------- |
0092 00 to 02 SET > QSO/RX Log > CSV Format > Date ACC SEND Output > 1200M
| ( 00=“yyyy/mm/dd,” 01=“mm/dd/yyyy,”   |     | (00=OFF, 01=ON) |
| ------------------------------------- | --- | --------------- |
02=“dd/mm/yyyy”) 0120 00 to 04 SET > Connectors > USB SEND/Keying >
0093 00 or 01 SET > Connectors > External P.AMP > 144M USB SEND
| (00=OFF, 01=ON) |     | ( 00=OFF, 01=USB(A) DTR, 02=USB(A) RTS,  |
| --------------- | --- | ---------------------------------------- |
0094 00 or 01 SET > Connectors > External P.AMP > 430M 03=USB(B) DTR, 04=USB(B) RTS)
( You cannot select the same setting for USB
(00=OFF, 01=ON)
0095 00 or 01 SET > Connectors > External P.AMP > 1200M keying (CW) or USB keying (RTTY).)
(00=OFF, 01=ON) 0121 00 to 04 SET > Connectors > USB SEND/Keying >
USB Keying (CW)
0096 00 or 01 SET > Connectors >
( 00=OFF, 01=USB(A) DTR, 02=USB(A) RTS,
| External Speaker Separate |     | 03=USB(B) DTR, 04=USB(B) RTS) |
| ------------------------- | --- | ----------------------------- |
(00=Separate, 01=Mix)
( You cannot select the same setting for USB
0097 00 to 30 SET > Connectors > Phones > Level
SEND.)
(00=–15 dB to 30=+15 dB) 0122 00 to 04 SET > Connectors > USB SEND/Keying >
0098 00 to 02 SET > Connectors > Phones > L/R Mix USB Keying (RTTY)
(00=Separate, 01=Mix, 02=Auto)
( 00=OFF, 01=USB(A) DTR, 02=USB(A) RTS,
0099 00 or 01 SET > Connectors > ACC AF/IF Output >  03=USB(B) DTR, 04=USB(B) RTS)
AF/SQL Output Select ( You cannot select the same setting for USB
| (00=MAIN, 01=SUB) |               | SEND.)                                 |
| ----------------- | ------------- | -------------------------------------- |
|                   | 0123 00 or 01 | SET > Connectors > USB SEND/Keying >   |
0100 00 or 01 SET > Connectors > ACC AF/IF Output >
| Output Select  |               | Inhibit Timer at USB connection        |
| -------------- | ------------- | -------------------------------------- |
| (00=AF, 01=IF) |               | (00=OFF, 01=ON)                        |
|                | 0124 00 or 01 | SET > Connectors > External Keypad >   |
0101 0000 ~ 0255 SET > Connectors > ACC AF/IF Output >
| AF Output Level        |               | VOICE                                  |
| ---------------------- | ------------- | -------------------------------------- |
| (0000=0% to 0255=100%) |               | (00=OFF, 01=ON)                        |
|                        | 0125 00 or 01 | SET > Connectors > External Keypad >   |
0102 00 or 01 SET > Connectors > ACC AF/IF Output >
KEYER
AF SQL
| (00=OFF (Open), 01=ON) |     | (00=OFF, 01=ON) |
| ---------------------- | --- | --------------- |
0103 00 or 01 SET > Connectors > ACC AF/IF Output >   0126 00 or 01 SET > Connectors > External Keypad >
RTTY
AF Beep/Speech... Output
| (00=OFF, 01=ON) |               | (00=OFF, 01=ON)                           |
| --------------- | ------------- | ----------------------------------------- |
|                 | 0127 00 or 01 | SET > Connectors > CI-V > CI-V Transceive |
0104 0000 ~ 0255 SET > Connectors > ACC AF/IF Output >   (00=OFF, 01=ON)
ACC IF Output Level
0128 0000 ~ 0223                      SET > Connectors > CI-V > CI-V USB/
(0000=0% to 0255=100%)
LAN?REMOTE Transceive Address
0105 00 or 01 SET > Connectors > USB AF/IF Output >   (0000=00h to 0223=DFh in Hexadecimal)
Output Select
|                | 00 or 01 | SET > Connectors > CI-V > CI-V USB Port       |
| -------------- | -------- | --------------------------------------------- |
| (00=AF, 01=IF) | 0129     |                                               |
|                | *1       | (0 0=Link to [REMOTE], 01=Unlink to [REMOTE]) |
0106 0000 ~ 0255 SET > Connectors > USB AF/IF Output >
|     | 0130 00 or 01 | SET > Connectors > CI-V >   |
| --- | ------------- | --------------------------- |
AF Output Level
| (0000=0%, 0255=100%) |     | CI-V USB Echo Back |
| -------------------- | --- | ------------------ |
(00=OFF, 01=ON)
0107 00 or 01 SET > Connectors > USB AF/IF Output >
|     | 0131 00 or 01 | SET > Connectors > CI-V >   |
| --- | ------------- | --------------------------- |
AF SQL
CI-V DATA Echo Back
| (00=OFF (Open), 01=ON) |     | (00=OFF, 01=ON) |
| ---------------------- | --- | --------------- |
0108 00 or 01 SET > Connectors > USB AF/IF Output >
|     | 0132 00 to 02 | SET > Connectors > CI-V >   |
| --- | ------------- | --------------------------- |
AF Beep/Speech... Output
USB (B)/DATA Function > USB (B) Function
| (00=OFF, 01=ON) |     | (00=OFF, 01=RTTY Decode, 02=DV Data) |
| --------------- | --- | ------------------------------------ |
0109 0000 ~ 0255 SET > Connectors > USB AF/IF Output >   0133 00 to 04 SET > Connectors > CI-V >
IF Output Level
USB (B)/DATA Function > DATA Function
| (0000=0%, 0255=100%) |     | ( 00=OFF, 01=RTTY Decode, 02=DV Data,  |
| -------------------- | --- | -------------------------------------- |
0110 00 or 01 SET > Connectors > LAN AF/IF Output >   03= GPS/Weather, 04= CI-V)
Output Select
|                | 0134 00 or 01 | SET > Connectors > CI-V >       |
| -------------- | ------------- | ------------------------------- |
| (00=AF, 01=IF) |               | USB (B)/DATA Function > GPS Out |
0111 00 or 01 SET > Connectors > LAN AF/IF Output >   (00=OFF, 01=DATA?USB (B))
AF SQL
|                        | 0135 00 or 01 | SET > Connectors > CI-V >   |
| ---------------------- | ------------- | --------------------------- |
| (00=OFF (Open), 01=ON) |               | USB (B)/DATA Function >     |
0112 0000 ~ 0255 SET > Connectors > MOD Input > ACC MOD  DV Data/GPS Out Baud Rate
| Level |     | ( 00=4800bps, 01=9600bps) |
| ----- | --- | ------------------------- |
(0000=0% to 0255=100%)
|     | 0136 00 to 03 | SET > Connectors > CI-V >   |
| --- | ------------- | --------------------------- |
0113 0000 ~ 0255 SET > Connectors > MOD Input > USB MOD  USB (B)/DATA Function >
| Level                  |     | RTTY Decode Baud Rate       |
| ---------------------- | --- | --------------------------- |
| (0000=0% to 0255=100%) |     | ( 00=4800bps, 01=9600bps,   |
0114 0000 ~ 0255 SET > Connectors > MOD Input > LAN MOD  02=19200bps, 03=38400bps)
Level 0137 00 or 01 SET > Network > DHCP (Valid after Restart)
| (0000=0% to 0255=100%) |     | (00=OFF, 01=ON) |
| ---------------------- | --- | --------------- |
0115 00 ~ 05 SET > Connectors > MOD Input >   0138  0000000000  SET > Network > IP Address (Valid after
| DATA OFF MOD | 000001 ~   | Restart) |
| ------------ | ---------- | -------- |
( 00=MIC, 01=ACC, 02=MIC,ACC, 03=USB,
|                     | 0255025502  | ( 0000000000000001=0.0.0.1 to 0255025502 |
| ------------------- | ----------- | ---------------------------------------- |
| 04=MIC,USB, 05=LAN) | 550254      | 550254=255.255.255.254)                  |
0116 00 ~ 05 SET > Connectors > MOD Input >   ( Valid when the DHCP (Valid after Restart) is
| DATA MOD |     | set to OFF.) |
| -------- | --- | ------------ |
( 00=MIC, 01=ACC, 02=MIC,ACC, 03=USB,
04=MIC,USB, 05=LAN)
7

Remote control
D Command table (Continued)
Cmd. Sub cmd. Data Description Cmd. Sub cmd. Data Description
1A* 05 0139 0000000000 SET > Network > DHCP (Valid after Restart) 1A* 05 0163 00 to 04 SET > Display > RX Position Display Timer
*1 000001 ~  Read the IP address set by the DHCP server ( 00=5 sec, 01=10 sec, 02=15 sec,
0255025502 ( 0000000000000001=0.0.0.1 to 0255025502 03=30 sec, 04=Hold)
| 550254 | 550254=255.255.255.254)                        |               |                                        |
| ------ | ---------------------------------------------- | ------------- | -------------------------------------- |
|        |                                                | 0164 00 or 01 | SET > Display > Reply Position Display |
|        | ( When the DHCP setting (Valid after Restart)  |               | (00=OFF, 01=ON)                        |
is set to OFF, the manually set IP address  0165 00 to 02 SET > Display > TX Call Sign Display
(static IP address) is returned.)
( 00=OFF, 01=Your Call Sign,
| 0140 01 ~ 30 | SET > Network >   |     | 02=My Call Sign) |
| ------------ | ----------------- | --- | ---------------- |
Subnet Mask (Valid after Restart) 0166 00 or 01 SET > Display > Scroll Speed
|     | (01=128.0.0.0 (1 bit) to 30=255.255.255.252  |     | (00=Slow, 01=Fast) |
| --- | -------------------------------------------- | --- | ------------------ |
(30 bit))
|     |                                              | 0167 00 to 03 | SET > Display > Screen Saver |
| --- | -------------------------------------------- | ------------- | ---------------------------- |
|     | ( Valid when the DHCP (Valid after Restart)  |               | ( 00=OFF, 01=15 min.,        |
setting is set to OFF.)
02=30 min., 03=60 min.)
| 0141 0000000000 | SET > Network >   |               |                                 |
| --------------- | ----------------- | ------------- | ------------------------------- |
|                 |                   | 0168 00 or 01 | SET > Display > Opening Message |
000001 ~  Default Gateway (Valid after Restart) (00=OFF, 01=ON)
0255025502 ( 0000000000000001=0.0.0.1 to 0255025502 0169 00 or 01 SET > Display > Power ON Check
| 550254, FF | 550254=255.255.255.254, FF=Blank) |     |     |
| ---------- | --------------------------------- | --- | --- |
(00=OFF, 01=ON)
( Valid when the DHCP (Valid after Restart)
setting is set to OFF.) 0170 00 or 01 SET > Display > Display Unit >
Latitude/Longitude
| 0142 0000000000 | SET > Network >   |     |     |
| --------------- | ----------------- | --- | --- |
(00=ddd°mm.mm', 01=ddd°mm'ss")
| 000001 ~  | Primary DNS Server (Valid after Restart) |     |     |
| --------- | ---------------------------------------- | --- | --- |
0255025502 ( 0000000000000001=0.0.0.1 to 0255025502 0171 00 or 01 SET > Display > Display Unit >
Altitude/Distance
| 550254, FF | 550254=255.255.255.254, FF=Blank) |     |     |
| ---------- | --------------------------------- | --- | --- |
(00=m, 01=ft/mi)
( Valid when the DHCP (Valid after Restart)
setting is set to OFF.) 0172 00 to 02 SET > Display > Display Unit > Speed
(00=km/h, 01=mph, 02=knots)
| 0143 0000000000 | SET > Network >                      |               |                                            |
| --------------- | ------------------------------------ | ------------- | ------------------------------------------ |
|                 |                                      | 0173 00 or 01 | SET > Display > Display Unit > Temperature |
| 000001 ~        | 2nd DNS Server (Valid after Restart) |               |                                            |
0255025502 ( 0000000000000001=0.0.0.1 to 0255025502 (00=ºC, 01=ºF)
550254, FF 550254=255.255.255.254, FF=Blank) 0174 00 to 03 SET > Display > Display Unit > Barometric
( Valid when the DHCP (Valid after Restart)
(00=hPa, 01=mb, 02=mmHg, 03=inHg)
setting is set to OFF.)
|                |                              | 0175 00 or 01 | SET > Display > Display Unit > Rainfall |
| -------------- | ---------------------------- | ------------- | --------------------------------------- |
| 0144 See p. 15 | SET > Network > Network Name |               | (00=mm, 01=inch)                        |
(Up to 15 characters) 0176 00 to 03 SET > Display > Display Unit > Wind Speed
| 0145 00 or 01 | SET > Network >   |     |     |
| ------------- | ----------------- | --- | --- |
(00=m/s, 01=km/h, 02=mph, 03=knots)
Network Control (Valid after Restart)
|     |                 | 0177 00 or 01 | SET > Display > Display Language |
| --- | --------------- | ------------- | -------------------------------- |
|     | (00=OFF, 01=ON) |               | (00=English, 01=Japanese)        |
0146 00 or 01 SET > Network >   0178 00 or 01 SET > Display > System Language
Power OFF Setting (for Remote Control)
(00=English, 01=Japanese)
(00=Shutdown only, 01=Standby/Shutdown)
0179 20000101 ~  SET > Time Set > Date/Time > Date
0147 000001 ~   SET > Network >   20991231 (20000101=2000/01/01 to 20991231=2099/12/31)
065535 Control Port (UDP) (Valid after Restart) 0180 0000 ~ 2359 SET > Time Set > Date/Time > Time
(000001=1 to 065535=65535)
(0000=00:00 to 2359=23:59)
| 0148 000001 ~   | SET > Network >   |               |                                           |
| --------------- | ----------------- | ------------- | ----------------------------------------- |
|                 |                   | 0181 00 or 01 | SET > Time Set > Date/Time > NTP Function |
065535 Serial Port (UDP) (Valid after Restart) (00=OFF, 01=ON)
(000001=1 to 065535=65535)
|                 |                   | 0182 See p. 15 | SET > Time Set > Date/Time >   |
| --------------- | ----------------- | -------------- | ------------------------------ |
| 0149 000001 ~   | SET > Network >   |                |                                |
NTP Server Address
| 065535 | Audio Port (UDP) (Valid after Restart) |     |     |
| ------ | -------------------------------------- | --- | --- |
(000001=1 to 065535=65535) 0183 00 or 01 SET > Time Set > Date/Time >
GPS Time Correct
| 0150 00 or 01 | SET > Network >   |     |     |
| ------------- | ----------------- | --- | --- |
(00=OFF, 01=Auto)
Internet Access Line (Valid after Restart)
( 00=FTTH (Fiber To The Home), 01=ADSL/ 0184 See p. 16 SET > Time Set > UTC Offset
|     | CATV) | 0185 00 to 02 | SET > SD Card > Import/Export >   |
| --- | ----- | ------------- | --------------------------------- |
CSV Format > Separator/Decimal
| 0151 See p. 15 | SET > Network > Network Radio Name |     |     |
| -------------- | ---------------------------------- | --- | --- |
( 00=Separator is “ , ” and Decimal is “ . ,”
(Up to 16 characters) 01=Separator is “ ; ” and Decimal is “ . ,”
| 0152 0000 ~ 0255 | SET > Display > LCD Backlight |     |     |
| ---------------- | ----------------------------- | --- | --- |
02=Separator is “ ; ” and Decimal is “ , ”)
(0000=0% to 0255=100%)
|               |                              | 0186 00 to 02 | SET > SD Card > Import/Export >   |
| ------------- | ---------------------------- | ------------- | --------------------------------- |
| 0153 00 or 01 | SET > Display > Display Type |               |                                   |
CSV Format > Date
|               | (00=A, 01=B)                 |     | ( 00=““yyyy/mm/dd,” 01=“mm/dd/yyyy,”   |
| ------------- | ---------------------------- | --- | -------------------------------------- |
| 0154 00 or 01 | SET > Display > Display Font |     | 02=“dd/mm/yyyy”)                       |
(00=Basic, 01=Round)
|     |     | 0187 00 or 01 | SCOPE > Scope during Tx (CENTER TYPE) |
| --- | --- | ------------- | ------------------------------------- |
0155 00 or 01 SET > Display > Meter Peak Hold (Bar) (00=OFF, 01=ON)
|     | (00=OFF, 01=ON) | 0188 00 to 02 | SCOPE > Max Hold |
| --- | --------------- | ------------- | ---------------- |
0156 00 or 01 SET > Display > Memory Name (00=OFF, 01=10s Hold, 02=ON)
(00=OFF, 01=ON)
|     |     | 0189 00 ~ 02 | SCOPE > CENTER Type Display |
| --- | --- | ------------ | --------------------------- |
0157 00 or 01 SET > Display >   ( 00=Filter center, 01=Carrier point center,
|     | MN-Q Popup (MN OFF?ON) |     | 02=Carrier point center (Abs. Freq.)) |
| --- | ---------------------- | --- | ------------------------------------- |
(00=OFF, 01=ON)
|     |     | 0190 00 or 01 | SCOPE > Marker Position (Fix Type) |
| --- | --- | ------------- | ---------------------------------- |
0158 00 or 01 SET > Display > BW Popup (PBT) (00=Filter center, 01 Carrier point)
|     | (00=OFF, 01=ON) | 0191 See p. 16 | SCOPE > VBW |
| --- | --------------- | -------------- | ----------- |
0159 00 or 01 SET > Display > BW Popup (FIL) 0192 00 to 03 SCOPE > Averaging
(00=OFF, 01=ON)
(00=OFF, 01=2, 02=3, 03=4)
| 0160 00 to 03 | SET > Display > RX Call Sign Display     |               |                         |
| ------------- | ---------------------------------------- | ------------- | ----------------------- |
|               |                                          | 0193 00 or 01 | SCOPE > Waveform Type   |
|               | (00=OFF, 01=Normal, 02=RX Hold, 03=Hold) |               | (00=Fill, 01=Fill+Line) |
0161 00 or 01 SET > Display > RX Position Indicator 0194 See p. 16 SCOPE > Waveform Color (Current)
(00=OFF, 01=ON)
|               |                                     | 0195 See p. 16 | SCOPE > Waveform Color (Line)     |
| ------------- | ----------------------------------- | -------------- | --------------------------------- |
| 0162 00 to 02 | SET > Display > RX Position Display |                |                                   |
|               |                                     | 0196 See p. 16 | SCOPE > Waveform Color (Max Hold) |
( 00=OFF, 01=ON (Main/Sub),
|     | 02=ON (Main Only)) | 0197 00 or 01 | SCOPE > Waterfall Display |
| --- | ------------------ | ------------- | ------------------------- |
(00=OFF, 01=ON)
8

Remote control
D Command table (Continued)
Cmd. Sub cmd. Data Description Cmd. Sub cmd. Data Description
1A* 05 0198 00 to 02 SCOPE > Waterfall Speed 1A* 05 0239 00 or 01 RTTY DECODE SET > Log Set >
|     | (00=Slow, 01=Mid, 02=Fast) |     | Time Stamp |
| --- | -------------------------- | --- | ---------- |
0199 00 to 02 SCOPE > Waterfall Size (Expand Screen) (00=OFF, 01=ON)
(00=Small, 01=Mid, 02=Large) 0240 00 or 01 RTTY DECODE SET > Log Set >
0200 00 to 07 SCOPE > Waterfall Peak Color Level Time Stamp (Time)
|     | (00=Grid 1 to 07=Grid 8) |     | (00=Local, 01=UTC) |
| --- | ------------------------ | --- | ------------------ |
0201 00 or 01 SCOPE > Waterfall Marker Auto-hide 0241 00 or 01 RTTY DECODE SET > Log Set >
Time Stamp (Frequency)
(00=OFF, 01=ON)
0202 See p. 17 SCOPE > Fixed Edges > 144M > No.1: (00=OFF, 01=ON)
0203 See p. 17 SCOPE > Fixed Edges > 144M > No.2: 0242 00 or 01 QSO RECORDER > Recorder Set >
TX REC Audio
| 0204 See p. 17 | SCOPE > Fixed Edges > 144M > No.3: |     |     |
| -------------- | ---------------------------------- | --- | --- |
(00=Direct, 01=Monitor)
| 0205 See p. 17 | SCOPE > Fixed Edges > 430M > No.1: |               |                                 |
| -------------- | ---------------------------------- | ------------- | ------------------------------- |
|                |                                    | 0243 00 or 01 | QSO RECORDER > Recorder Set >   |
0206 See p. 17 SCOPE > Fixed Edges > 430M > No.2: RX REC Condition
0207 See p. 17 SCOPE > Fixed Edges > 430M > No.3: (00=Always, 01=Squelch Auto)
0208 See p. 17 SCOPE > Fixed Edges > 1200M > No.1: 0244 00 or 01 QSO RECORDER > Recorder Set >
0209 See p. 17 SCOPE > Fixed Edges > 1200M > No.2: File Split
0210 See p. 17 SCOPE > Fixed Edges > 1200M > No.3: (00=OFF, 01=ON)
0211 00 or 01 AUDIO SCOPE SET >   0245 00 or 01 QSO RECORDER > Recorder Set >
|                | FFT Scope Waveform Type |     | REC Operation             |
| -------------- | ----------------------- | --- | ------------------------- |
|                | (00=Line, 01=Fill)      |     | ( 00=MAIN/SUB Separate,   |
| 0212 See p. 16 | AUDIO SCOPE SET >       |     | 01=MAIN/SUB Link)         |
FFT Scope Waveform Color 0246 00 or 01 QSO RECORDER > Recorder Set >
PTT Auto REC
| 0213 00 or 01 | AUDIO SCOPE SET >           |     |                 |
| ------------- | --------------------------- | --- | --------------- |
|               | FFT Scope Waterfall Display |     | (00=OFF, 01=ON) |
(00=OFF, 01=ON) 0247 00 to 03 QSO RECORDER > Recorder Set >
PRE-REC for PTT Auto REC
| 0214 See p. 16 | AUDIO SCOPE SET >  |     |     |
| -------------- | ------------------ | --- | --- |
Oscilloscope Waveform Color (00=OFF, 01=5 sec., 02=10 sec., 03=15 sec.)
0215 0000 ~ 0255 VOICE TX > TX LEVEL 0248 00 to 03 QSO RECORDER > Player Set > Skip Time
(00=3 sec., 01=5 sec., 02=10 sec., 03=30 sec.)
(0000=0%, 0255=100%)
|               |                             | 0249 00 or 01 | SCAN SET > SCAN Speed |
| ------------- | --------------------------- | ------------- | --------------------- |
| 0216 00 or 01 | VOICE TX SET > Auto Monitor |               |                       |
|               | (00=OFF, 01=ON)             |               | (00=Slow, 01=Fast)    |
0217 01 to 15 VOICE TX SET > Repeat Time 0250 00 or 01 SCAN SET > SCAN Resume
(00=OFF, 01=ON)
(01=1 sec. to 15=15 sec.)
|               |                          | 0251 00 to 10 | SCAN SET > Pause Timer |
| ------------- | ------------------------ | ------------- | ---------------------- |
| 0218 00 to 04 | KEYER 001 > Number Style |               |                        |
( 00=Normal, 01=190?ANO, 02=190?ANT,  ( 00=2 sec. to 09=20 sec.; 2 sec. steps,
|               | 03=90?NO, 04=90?NT)          |               | 10=HOLD)                          |
| ------------- | ---------------------------- | ------------- | --------------------------------- |
|               |                              | 0252 00 to 06 | SCAN SET > Resume Timer           |
| 0219 01 to 08 | KEYER 001 > Count Up Trigger |               |                                   |
|               | (01=M1 to 08=M8)             |               | (00=0 sec. to 05=5 sec., 06=HOLD) |
0220 0001 to 9999 KEYER 001 > Present Number 0253 00 to 04 SCAN SET > Temporary Skip Timer
|     | (0001=1 to 9999=9999) |     | ( 00=5 min., 01=10 min., 02=15 min.,   |
| --- | --------------------- | --- | -------------------------------------- |
03=While Scanning, 04=While Powered ON)
| 0221 0000 ~ 0255 | CW-KEY SET > Side Tone Level |     |     |
| ---------------- | ---------------------------- | --- | --- |
(0000=0% to 0255=100%) 0254 00 or 01 SCAN SET > MAIN DIAL Operation (SCAN)
0222 00 or 01 CW-KEY SET > Side Tone Level Limit (00=OFF, 01=Up/Down)
|     | (00=OFF, 01=ON) | 0255 00 to 02 | GPS > GPS Set > GPS Select |
| --- | --------------- | ------------- | -------------------------- |
(00=OFF, 01=External GPS, 02=Manual)
| 0223 01 to 60 | CW-KEY SET > Keyer Repeat time |     |     |
| ------------- | ------------------------------ | --- | --- |
(01=1 sec. to 60=60 sec.) 0256 00 or 01 GPS > GPS Set > GPS Receiver Baud Rate
0224 28 to 45 CW-KEY SET > Dot/Dash Ratio ( 00=4800bps, 01=9600bps)
(28=1:1:2.8 to 45=1:1:4.5; 0.1 steps) 0257 See p. 17 GPS > GPS Set > Manual Position
|               |                        | 0258 00 to 02 | GPS > GPS TX Mode |
| ------------- | ---------------------- | ------------- | ----------------- |
| 0225 00 to 03 | CW-KEY SET > Rise Time |               |                   |
(00=OFF, 01=D-PRS, 02=NMEA)
(00=2 msec., 01=4 msec., 02=6 msec.,
|     |  03=8 msec.) | 0259 See p. 17 | GPS > GPS TX Mode > D-PRS >   |
| --- | ------------ | -------------- | ----------------------------- |
0226 00 or 01 CW-KEY SET > Paddle Polarity Unproto Address (Up to 56 characters)
(00=Normal, 01=Reverse) 0260 00 to 03 GPS > GPS TX Mode > D-PRS > TX Format
( 00=Position, 01=Object,
| 0227 00 to 02 | CW-KEY SET > Key Type            |     |                      |
| ------------- | -------------------------------- | --- | -------------------- |
|               | (00=Straight, 01=Bug, 02=Paddle) |     | 02=Item, 03=Weather) |
0228 00 or 01 CW-KEY SET > MIC Up/Down Keyer 0261 00 to 04 GPS > GPS TX Mode > D-PRS > TX Format >
Position > Symbol
(00=OFF, 01=ON)
(00=No.1, 01=No.2, 02=No.3, 03=No.4)
| 0229 00 to 03 | RTTY DECODE SET > FFT Scope Averaging |     |     |
| ------------- | ------------------------------------- | --- | --- |
(00=OFF, 01=2, 02=3, 03=4) 0262 See p. 17 GPS > GPS TX Mode > D-PRS >
TX Format > Position >
| 0230 See p. 16 | RTTY DECODE SET >  |     |     |
| -------------- | ------------------ | --- | --- |
the GPS-A Symbol No.1 setting (2 characters)
FFT Scope Waveform Color
|     |     | 0263 See p. 17 | GPS > GPS TX Mode > D-PRS >   |
| --- | --- | -------------- | ----------------------------- |
0231 00 or 01 RTTY DECODE SET > Decode USOS TX Format > Position >
(00=OFF, 01=ON)
the GPS-A Symbol No.2 setting (2 characters)
| 0232 00 or 01 | RTTY DECODE SET > Decode New Line Code |                |                               |
| ------------- | -------------------------------------- | -------------- | ----------------------------- |
|               |                                        | 0264 See p. 17 | GPS > GPS TX Mode > D-PRS >   |
|               | (00=CR, LF, CR+LF, 01=CR+LF)           |                | TX Format > Position >        |
0233 00 or 01 RTTY DECODE SET > TX USOS the GPS-A Symbol No.3 setting (2 characters)
(00=OFF, 01=ON)
|               |                     | 0265 See p. 17 | GPS > GPS TX Mode > D-PRS >   |
| ------------- | ------------------- | -------------- | ----------------------------- |
| 0234 00 or 01 | RTTY DECODE SET >   |                | TX Format > Position >        |
Displayed Characters during Tx (Satellite) the GPS-A Symbol No.4 setting (2 characters)
( 00=Displayed Characters during RX,
|     |     | 0266 00 to 42 | GPS > GPS TX Mode > D-PRS > TX Format >  |
| --- | --- | ------------- | ---------------------------------------- |
01=Displayed Characters during TX)
Position > SSID
0235 See p. 16 RTTY DECODE SET > Font Color (Receive) ( 00=---, 01=(-0), 02=-1 to 16=-15,
0236 See p. 16 RTTY DECODE SET > Font Color (Transmit)  17=-A to 42=-Z)
0237 00 or 01 RTTY DECODE LOG > Decode Log 0267 00 to 03 GPS > GPS TX Mode > D-PRS > TX Format >
|     | (00=OFF, 01=ON) |     | Position > Comment |
| --- | --------------- | --- | ------------------ |
0238 00 or 01 RTTY DECODE LOG > Log Set > File Type ( 00=1 to 03=4)
(00=Text, 01=HTML)
9

Remote control
D Command table (Continued)
Cmd. Sub cmd. Data Description Cmd. Sub cmd. Data Description
1A* 05 0268 See p. 17 GPS > GPS TX Mode > D-PRS > TX Format >   1A* 05 0291 00 to 42 GPS > GPS TX Mode > D-PRS > TX Format >
| Position > Comment 1 (Up to 43 characters) |     | Object > SSID |
| ------------------------------------------ | --- | ------------- |
0269 See p. 17 GPS > GPS TX Mode > D-PRS > TX Format >   ( 00=---, 01=(-0), 02=-1 to 16=-15,
17=-A to 42=-Z)
Position > Comment 2 (Up to 43 characters)
|     | 0292 00 or 01 | GPS > GPS TX Mode > D-PRS > TX Format >   |
| --- | ------------- | ----------------------------------------- |
0270 See p. 17 GPS > GPS TX Mode > D-PRS > TX Format >
| Position > Comment 3 (Up to 43 characters) |     | Object > Time Stamp |
| ------------------------------------------ | --- | ------------------- |
(00=DHM, 01=HMS)
0271 See p. 17 GPS > GPS TX Mode > D-PRS > TX Format >
|     | 0293 See p. 17 | GPS > GPS TX Mode > D-PRS > TX Format >   |
| --- | -------------- | ----------------------------------------- |
Position >  Comment 4 (Up to 43 characters)
Item > Item Name (Up to 9 characters)
0272 00 to 02 GPS > GPS TX Mode > D-PRS > TX Format >
Position > Time Stamp 0294 00 or 01 GPS > GPS TX Mode > D-PRS > TX Format >
Item > Data Type
(00=OFF, 01=DHM, 02=HMS)
(00=Live Item, 01=Killed Item)
0273 00 or 01 GPS > GPS TX Mode > D-PRS > TX Format >
Position > Altitude 0295 See p. 17 GPS > GPS TX Mode > D-PRS > TX Format >
Item > Symbol (2 characters)
(00=OFF, 01=ON)
|     | 0296 See p. 17 | GPS > GPS TX Mode > D-PRS > TX Format >   |
| --- | -------------- | ----------------------------------------- |
0274 00 to 02 GPS > GPS TX Mode > D-PRS > TX Format >
Position > Data Extension Item > Comment (Up to 43 characters)
( 00=OFF, 01=Course/Speed,   0297 See p. 17 GPS > GPS TX Mode > D-PRS > TX Format >
Item > Position
02=Power/Height/Gain/Directivity)
0275 00 to 09 GPS > GPS TX Mode > D-PRS > TX Format >   0298 00 to 02 GPS > GPS TX Mode > D-PRS > TX Format >
| Position > Power                |     | Item > Data Extension        |
| ------------------------------- | --- | ---------------------------- |
| ( 00=0W, 01=1W, 02=4W, 03=9W,   |     | ( 00=OFF, 01=Course/Speed,   |
04=16W, 05=25W, 06=36W, 07=49W,   02=Power/Height/Gain/Directivity)
08=64W, 09=81W) 0299 000 to 360 GPS > GPS TX Mode > D-PRS > TX Format >
0276 00 to 09 GPS > GPS TX Mode > D-PRS > TX Format >   Item > Course (0º to 360º; 1 degree steps)
Position > Height
|     | 0300 00 to 1850 | GPS > GPS TX Mode > D-PRS > TX Format >   |
| --- | --------------- | ----------------------------------------- |
( 00=3 m (10 ft), 01=6 m (20 ft),   Item > Speed (0 km/h to 1850 km/h)
02=12 m (40 ft), 03=24 m (80 ft),
|     | 0301 00 to 09 | GPS > GPS TX Mode > D-PRS > TX Format >   |
| --- | ------------- | ----------------------------------------- |
04=49 m (160 ft), 05=98 m (320 ft),
Item > Power
06=195 m (640 ft), 07=390 m (1280 ft),   ( 00=0W, 01=1W, 02=4W, 03=9W,
08=780 m (2560 ft), 09=1561 m (5120 ft))
04=16W, 05=25W, 06=36W, 07=49W,
0277 00 to 09 GPS > GPS TX Mode > D-PRS > TX Format >   08=64W, 09=81W)
Position > Gain 0302 00 to 09 GPS > GPS TX Mode > D-PRS > TX Format >
(00=0 dB to 09=9 dB)
Item > Height
0278 00 to 08 GPS > GPS TX Mode > D-PRS > TX Format >
( 00=3 m (10 ft), 01=6 m (20 ft),
| Position > Directivity |     | 02=12 m (40 ft), 03=24 m (80 ft),   |
| ---------------------- | --- | ----------------------------------- |
( 00=Omni, 01=45ºNE, 02=90ºE, 03=135ºSE,
04=49 m (160 ft), 05=98 m (320 ft),
04=180ºS, 05=225ºSW, 06=270ºW,   06=195 m (640 ft), 07=390 m (1280 ft),
07=315ºNW, 08=360ºN) 08=780 m (2560 ft), 09=1561 m (5120 ft))
0279 See p. 17 GPS > GPS TX Mode > D-PRS > TX Format >
|                                           | 0303 00 to 09 | GPS > GPS TX Mode > D-PRS > TX Format >   |
| ----------------------------------------- | ------------- | ----------------------------------------- |
| Object > Object Name (Up to 9 characters) |               | Item > Gain                               |
0280 00 or 01 GPS > GPS TX Mode > D-PRS > TX Format >   (00=0 dB to 09=9 dB)
Object > Data Type 0304 00 to 08 GPS > GPS TX Mode > D-PRS > TX Format >
| (00=Live Object, 01=Kill Object) |     | Item > Directivity |
| -------------------------------- | --- | ------------------ |
0281 See p. 17 GPS > GPS TX Mode > D-PRS > TX Format >   ( 00=Omni, 01=45ºNE, 02=90ºE, 03=135ºSE,
Object > Symbol (2 characters) 04=180ºS, 05=225ºSW, 06=270ºW,
07=315ºNW, 08=360ºN)
0282 See p. 17 GPS > GPS TX Mode > D-PRS > TX Format >
Object > Comment (Up to 43 characters) 0305 00 to 42 GPS > GPS TX Mode > D-PRS > TX Format >
0283 See p. 17 GPS > GPS TX Mode > D-PRS > TX Format >   Item > SSID
( 00=---, 01=(-0), 02=-1 to 16=-15,
Object > Position
17=-A to 42=-Z)
0284 00 to 02 GPS > GPS TX Mode > D-PRS > TX Format >
Object > Data Extension 0306 See p. 17 GPS > GPS TX Mode > D-PRS > TX Format >
Weather > Symbol (2 characters)
( 00=OFF, 01=Course/Speed,
02=Power/Height/Gain/Directivity) 0307 00 to 42 GPS > GPS TX Mode > D-PRS > TX Format >
0285 000 to 360 GPS > GPS TX Mode > D-PRS > TX Format >   Weather > SSID
Object > Course (0º to 360º; 1 degree steps) ( 00=---, 01=(-0), 02=-1 to 16=-15,
17=-A to 42=-Z)
0286 00 to 1850 GPS > GPS TX Mode > D-PRS > TX Format >
Object > Speed (0 km/h to 1850 km/h) 0308 See p. 17 GPS > GPS TX Mode > D-PRS > TX Format >
0287 00 to 09 GPS > GPS TX Mode > D-PRS > TX Format >   Weather > Comment (Up to 43 characters)
Object > Power 0309 00 to 02 GPS > GPS TX Mode > D-PRS > TX Format >
| ( 00=0W, 01=1W, 02=4W, 03=9W,     |               | Weather > Time Stamp         |
| --------------------------------- | ------------- | ---------------------------- |
| 04=16W, 05=25W, 06=36W, 07=49W,   |               | (00=OFF, 01=DHM, 02=HMS)     |
| 08=64W, 09=81W)                   | 0310 00 or 01 | GPS > GPS TX Mode > NMEA >   |
|                                   | *6            | GPS Sentence (RMC)           |
0288 00 to 09 GPS > GPS TX Mode > D-PRS > TX Format >
| Object > Height |     | (00=OFF, 01=ON) |
| --------------- | --- | --------------- |
( 00=3 m (10 ft), 01=6 m (20 ft),   0311 00 or 01 GPS > GPS TX Mode > NMEA >
| 02=12 m (40 ft), 03=24 m (80 ft),     | *6  | GPS Sentence (CGA) |
| ------------------------------------- | --- | ------------------ |
| 04=49 m (160 ft), 05=98 m (320 ft),   |     | (00=OFF, 01=ON)    |
06=195 m (640 ft), 07=390 m (1280 ft),   0312 00 or 01 GPS > GPS TX Mode > NMEA >
| 08=780 m (2560 ft), 09=1561 m (5120 ft)) | *6  | GPS Sentence (GLL) |
| ---------------------------------------- | --- | ------------------ |
0289 00 to 09 GPS > GPS TX Mode > D-PRS > TX Format >   (00=OFF, 01=ON)
| Object > Gain        | 0313 00 or 01 | GPS > GPS TX Mode > NMEA >   |
| -------------------- | ------------- | ---------------------------- |
| (00=0 dB to 09=9 dB) | *6            | GPS Sentence (GSA)           |
0290 00 to 08 GPS > GPS TX Mode > D-PRS > TX Format >   (00=OFF, 01=ON)
Object > Directivity 0314 00 or 01 GPS > GPS TX Mode > NMEA >
| ( 00=Omni, 01=45ºNE, 02=90ºE, 03=135ºSE,   | *6  | GPS Sentence (VTG) |
| ------------------------------------------ | --- | ------------------ |
| 04=180ºS, 05=225ºSW, 06=270ºW,             |     | (00=OFF, 01=ON)    |
07=315ºNW, 08=360ºN)
|     | 0315 00 or 01 | GPS > GPS TX Mode > NMEA >   |
| --- | ------------- | ---------------------------- |
*6
GPS Sentence (GSV)
(00=OFF, 01=ON)
10

Remote control
D Command table (Continued)
Cmd. Sub cmd. Data Description Cmd. Sub cmd. Data Description
1A* 05 0316 See p. 17 GPS > GPS TX Mode > NMEA >   1B* 00 See p. 19 Send/read the Repeater tone frequency
GPS Message (Up to 20 characters) 01 See p. 19 Send/read the TSQL tone frequency
0317 See p. 17 GPS > GPS Alarm> Alarm Area (Group) 02 See p. 19 Send/read the DTCS code and polarity
0318 00 to 03 GPS > GPS Alarm> Alarm Area (RX/Memory) 07 See p. 19 Send/read the CSQL code (DV mode)
(00=Limited, 01=Extended, 02=Both) 1C 00* 00 or 01 Send/read the transceiver’s status
| 0319 00 to 08 | GPS > GPS Auto TX |     |     |
| ------------- | ----------------- | --- | --- |
(00=RX, 01=TX)
( 00=OFF, 01**=5 sec., 02=10 sec., 03=30
|     |                                         | 02* 00 or 01 | Send/read the Transmit frequency monitor  |
| --- | --------------------------------------- | ------------ | ----------------------------------------- |
|     | sec., 04=1 min., 05=3 min., 06=5 min.,  |              | (XFC)                                     |
07=10 min., 08=30 min.)
(00=OFF, 01=ON)
** When 4 kinds of GPS sentences are
selected, you cannot select “01.” 03*1 See p. 13 Read the transmit frequency
0320 00 to 03 DTMF SET > DTMF Speed 1E 00*1 Read number of available TX frequency band
( 00=100ms, 01=200ms, 02=300ms,   01*1 See p. 13 Read TX band edge frequencies
|     | 03=500 ms) | 02*1 | Read number of user-set TX frequency band |
| --- | ---------- | ---- | ----------------------------------------- |
0321 0000 to 0255 Set the NB LEVEL (144 MHz) 03* See p. 13 Set the user-set TX band edge frequencies
(0000=0% to 0255=100%) 1F* 00 See p. 19 SET > My Station > My Call Sign (DV)
0322 00 to 09 Set the NB DEPTH (144 MHz) 01 See p. 19 SET > Display > TX Call Sign Display
(00=1 to 09=10)
|                   |                            | 02 See p. 19         | SET > My Station > TX Message (DV)         |
| ----------------- | -------------------------- | -------------------- | ------------------------------------------ |
| 0323 0000 to 0255 | Set the NB WIDTH (144 MHz) |                      |                                            |
|                   |                            | 20 00 00* 00 or 01*7 | Send/read the Auto DV RX Call signs output |
|                   | (0000=1 to 0255=100)       |                      | (00=OFF, 01=ON)                            |
0324 0000 to 0255 Set the NB LEVEL (430 MHz) 01 See p. 20 Output DV RX Call signs for transceive
(0000=0% to 0255=100%) 02*1 See p. 20 Read Auto DV RX Call signs
| 0325 00 to 09 | Set the NB DEPTH (430 MHz) |                   |                                         |
| ------------- | -------------------------- | ----------------- | --------------------------------------- |
|               |                            | 01 00* 00 or 01*7 | Send/read the Auto DV RX message output |
(00=1 to 09=10)
(00=OFF, 01=ON)
| 0326 0000 to 0255 | Set the NB WIDTH (430 MHz) |              |                                     |
| ----------------- | -------------------------- | ------------ | ----------------------------------- |
|                   |                            | 01 See p. 20 | Output DV RX message for transceive |
(0000=1 to 0255=100)
|                   |                             | 02*1 See p. 20 | Read Auto DV RX message |
| ----------------- | --------------------------- | -------------- | ----------------------- |
| 0327 0000 to 0255 | Set the NB LEVEL (1200 MHz) |                |                         |
(0000=0% to 0255=100%) 02 00* 00 or 01*7 Send/read the Auto DV RX status output
| 0328 00 to 09 | Set the NB DEPTH (1200 MHz) |              | (00=OFF, 01=ON)                    |
| ------------- | --------------------------- | ------------ | ---------------------------------- |
|               |                             | 01 See p. 20 | Output DV RX status for transceive |
(00=1 to 09=10)
|                   |                             | 02*1 See p. 20 | Read Auto DV RX status |
| ----------------- | --------------------------- | -------------- | ---------------------- |
| 0329 0000 to 0255 | Set the NB WIDTH (1200 MHz) |                |                        |
(0000=1 to 0255=100)
|               |                                             | 03 00* 00 or 01*7 | Send/read the Auto DV RX GPS/D-PRS data  |
| ------------- | ------------------------------------------- | ----------------- | ---------------------------------------- |
| 0330 00 to 20 | Set the VOX DELAY                           |                   | output                                   |
|               | (00=0.0 sec. to 20=2.0 sec.; 0.1 sec steps) |                   | (00=OFF, 01=ON)                          |
0331 00 to 03 Set the VOX voice delay 0100 See p. 21 Output DV RX GPS/D-PRS Position for
|     | (00=OFF, 01=Short, 02=Mid, 03=Long) |     | transceive |
| --- | ----------------------------------- | --- | ---------- |
0332 00 or 01 Set the TX PWR LIMIT (144M) function 0101 See p. 21 Output DV RX D-PRS Object status for
|     | (00=OFF, 01=ON) |     | transceive |
| --- | --------------- | --- | ---------- |
0333 0000 to 0255 Set the TX PWR LIMIT (144M) 0102 See p. 21 Output DV RX D-PRS Item status for
transceive
(0000=1 to 0255=100)
|               |                                      | 0103 See p. 21 | Output DV RX D-PRS Weather  status for  |
| ------------- | ------------------------------------ | -------------- | --------------------------------------- |
| 0334 00 or 01 | Set the TX PWR LIMIT (430M) function |                |                                         |
|               | (00=OFF, 01=ON)                      |                | transceive                              |
0200*1
0335 0000 to 0255 Set the TX PWR LIMIT (430M) See p. 21 Read Auto DV RX GPS/D-PRS Position status
|     |     | 0201*1 See p. 21 | Read Auto DV RX D-PRS Object status |
| --- | --- | ---------------- | ----------------------------------- |
(0000=1 to 0255=100)
|               |                                       | 0202*1 See p. 21 | Read Auto DV RX D-PRS Item status |
| ------------- | ------------------------------------- | ---------------- | --------------------------------- |
| 0336 00 or 01 | Set the TX PWR LIMIT (1200M) function |                  |                                   |
(00=OFF, 01=ON) 0203*1 See p. 21 Read Auto DV RX D-PRS Weather status
0337 0000 to 0255 Set the TX PWR LIMIT (1200M) 04 00* 00 or 01*7 Send/read Auto DV RX
|     | (0000=1 to 0255=100) |     | GPS/D-PRS message output |
| --- | -------------------- | --- | ------------------------ |
(00=OFF, 01=ON)
| 0338 00 or 01 | Set the Received Call sign Display (“Name”  |     |     |
| ------------- | ------------------------------------------- | --- | --- |
or “Call Sign”) 01 See p. 22 Output DV RX D-PRS message for transceive
(00=Call Sign, 01=Name) 02*1 See p. 22 Read Auto DV RX D-PRS message status
0339 00 to 02 Set the Compass Direction 21* 00 See p. 23 RIT frequency
( 00=Heading Up, 01=North Up,
|     |     | 01 00 or 01 | RIT setting  |
| --- | --- | ----------- | ------------ |
02=South Up)
(00=OFF, 01=ON)
| 0340 00 or 01 | SET > Function > Home CH Beep |     |     |
| ------------- | ----------------------------- | --- | --- |
(00=OFF, 01=ON) 22 00 See p. 23 Set the DV TX data (Up to 30 byte)
|               |                                      | 01 00* 00 or 01 | Set the Auto DV RX data output      |
| ------------- | ------------------------------------ | --------------- | ----------------------------------- |
| 0341 00 or 01 | SET > Connectors > PTT Port Function |                 |                                     |
|               |                                      | 01 See p. 23    | Set the DV RX data for transceive   |
( 00=PTT Input,
|     | 01=PTT Input + SEND Output) |     | (Up to 30 byte) |
| --- | --------------------------- | --- | --------------- |
0342 00 or 01 SET > Display > RX Picture Indicator 02* 00 or 01 SET > DV/DD Set > DV Data TX
(00=PTT, 01=Auto)
(00=OFF, 01=ON)
|              |                           | 03* 00 or 01 | SET > DV/DD Set > DV Fast Data > Fast Data  |
| ------------ | ------------------------- | ------------ | ------------------------------------------- |
| 06 See p. 17 | DATA mode with filter set |              |                                             |
(00=OFF, 01=ON)
| 07 See p. 18 | Set the Satellite memory contents |              |                                    |
| ------------ | --------------------------------- | ------------ | ---------------------------------- |
|              |                                   | 04* 00 or 01 | SET > DV/DD Set > DV Fast Data >   |
| 08 00 or 01  | NTP server access                 |              | GPS Data Speed                     |
(00=Terminate, 01=Initiate)
(00=Slow, 01=Fast)
| 09*1 00 to 02 | Read NTP server access result          |              |                                    |
| ------------- | -------------------------------------- | ------------ | ---------------------------------- |
|               |                                        | 05* 00 to 10 | SET > DV/DD Set > DV Fast Data >   |
|               | (00= Accessing, or have not accessed   |              | TX Delay (PTT)                     |
after Power ON,
(00=OFF, 01=1 sec. to 10=10 sec.)
 01=Succeeded, 02=Failed)
|               |                               | 23 00*1 See p. 23 | Read the position status   |
| ------------- | ----------------------------- | ----------------- | -------------------------- |
| 0A*1 00 or 01 | Read the OVF indicator status |                   |                            |
|               | (00=OFF, 01=ON)               | 01* 00, 02, 03    | GPS > GPS Set > GPS Select |
0B 00 to 02 Picture TX (PICT TX) (00=OFF, 02=External GPS, 03=Manual)
(00=OFF, 01=ON, 02=Repeat ON) 02* See p. 17 GPS > GPS Set > Manual Position
|     |     | 24 00 00* 00 or 01 | Send/read TX output power setting |
| --- | --- | ------------------ | --------------------------------- |
( Returns ON even if the setting is OFF during
|     | batch transmission of images.) |             | (00=OFF, 01=ON)                        |
| --- | ------------------------------ | ----------- | -------------------------------------- |
|     |                                | 01 00 or 01 | Set the TX output power for transceive |
(00=OFF, 01=ON)
11

Remote control
D Command table (Continued)
| Cmd. Sub cmd. | Data                                                    | Description | *(Asterisk) Send/read data |     |     |     |
| ------------- | ------------------------------------------------------- | ----------- | -------------------------- | --- | --- | --- |
| 25*           | See p. 23 Set the selected or unselected VFO frequency  |             | *1  Read only data         |     |     |     |
(Only MAIN band)
*2 Send only data
| 26* | See p. 23 Set the selected or unselected VFO’s  |     |     |     |     |     |
| --- | ----------------------------------------------- | --- | --- | --- | --- | --- |
*3  In the CW mode, if the [TRANSMIT] or an external TX
operating mode and filter (Only MAIN band)
27 00 See p. 24 Read the Scope waveform data switch is ON, or the Break-in function is ON, a message
( Only when “Scope ON/OFF status”
will be transmitted as CW code when you send it from your
(Command: 27 10) and “Scope data output”
|     | (Command: 27 11) are set to “ON,” outputs  |     | PC. |     |     |     |
| --- | ------------------------------------------ | --- | --- | --- | --- | --- |
the waveform data to the controller.) *4  When sending the power ON command (18 01), you need
10* 00 or 01 Send/read the Scope ON/OFF status to repeatedly send “FE” before the standard format. The
(00=OFF, 01=ON)
following is the approximate number of needed repetitions.
| 11*, *8 | 00 or 01 Send/read the Scope wave data output    |     |                           |     |     |     |
| ------- | ------------------------------------------------ | --- | ------------------------- | --- | --- | --- |
|         | (00=OFF, 01=ON)                                  |     |   • 115200 bps: 119 “FE”s |     |     |     |
| 12*     | 00 or 01 Send/read the Main or Sub scope setting |     |   • 57600 bps: 59 “FE”s   |     |     |     |
(00=Main, 01=Sub)
  • 38400 bps: 40 “FE”s
| 14* | See p. 24 Send/read the Scope Center mode or Fixed  |     |     |     |     |     |
| --- | --------------------------------------------------- | --- | --- | --- | --- | --- |
  • 19200 bps: 20 “FE”s
mode setting
  • 9600 bps: 9 “FE”s
| 15* | See p. 24 Send/read the Span setting in the Center  |     |                       |     |     |     |
| --- | --------------------------------------------------- | --- | --------------------- | --- | --- | --- |
|     | mode Scope                                          |     |   • 4800 bps: 5 “FE”s |     |     |     |
| 16* | See p. 24 Send/read the Edge number setting in the  |     |                       |     |     |     |
  Example: When using 4800 bps
Fixed mode Scope
|     |                                                     |     |     | Preamble 9700’s | Controller’sCommand | Sub Post      |
| --- | --------------------------------------------------- | --- | --- | --------------- | ------------------- | ------------- |
| 17* | See p. 24 Send/read the Scope hold function ON/OFF  |     |     |                 |                     |               |
|     | status                                              |     |     | address         | address             | command amble |
19* See p. 24 Send/read the Scope Reference level setting F E F E F E A 2 E 0 1 8 0 1 F D
| 1A* | See p. 25 Send/read the Sweep speed setting |     |     |     |     |     |
| --- | ------------------------------------------- | --- | --- | --- | --- | --- |
×5
| 1B* | 00 or 01 SCOPE > Scope during Tx (CENTER TYPE) |     |     |     |     |     |
| --- | ---------------------------------------------- | --- | --- | --- | --- | --- |
*5  To insert a counter, first clear the other channel’s counter.
(00=OFF, 01=ON)
*6  S  et at least 1 GPS sentence to ON.
| 1C* | 00 to 02 SCOPE > CENTER Type Display |     |     |     |     |     |
| --- | ------------------------------------ | --- | --- | --- | --- | --- |
(00=Filter center, 01=Carrier point center, Up to 4 GPS sentences can be set to ON at the same time.
 02=Carrier point center (Abs. Freq.)) *7  Output setting is automatically set to OFF after turning
| 1D* | See p. 16 Send/read the Scope VBW setting |     | OFF the transceiver. |     |     |     |
| --- | ----------------------------------------- | --- | -------------------- | --- | --- | --- |
*8  W  hen you use the [USB] port, select “Unlink from
| 1E* | See p. 25 Send/read the Scope Fixed edge frequencies |     |     |     |     |     |
| --- | ---------------------------------------------------- | --- | --- | --- | --- | --- |
[REMOTE]” in the “CI-V USB port” item, and select
| 28 00 | 00 to 08 Voice TX Memory |     |     |     |     |     |
| ----- | ------------------------ | --- | --- | --- | --- | --- |
“115200” in the “CI-V Baud Rate” item.
(00=Stop, 01=T1 to 08=T8)

|     |     |     | MENU » | SET > Connectors > CI-V |     |     |
| --- | --- | --- | ------ | ----------------------- | --- | --- |
  You can use the [LAN] port, regardless of those settings.
  Y ou cannot use the [REMOTE] terminal, regardless of
those settings.
12

Remote control
D Command formats
| • Operating frequency      |                    |                     |                      |                     |                    |                      | • Duplex Offset frequency setting |                      |                     |                    |     |
| -------------------------- | ------------------ | ------------------- | -------------------- | ------------------- | ------------------ | -------------------- | --------------------------------- | -------------------- | ------------------- | ------------------ | --- |
| Command: 00, 03, 05, 1C 03 |                    |                     |                      |                     |                    |                      | Command: 0C, 0D                   |                      |                     |                    |     |
| 1                          | 2                  |                     | 3                    |                     | 4                  | 5                    | q                                 | w                    | e                   |                    |     |
| X X                        | X                  | X                   | X X                  | X                   | X                  | X X                  |                                   |                      |                     |                    |     |
|                            |                    |                     |                      |                     |                    |                      | X X                               | X X                  | X                   | X                  |     |
|                            |                    |                     | 9 ~ 0 :tigid zHk 001 |                     |                    | 4 ~ 0 :tigid zHM 001 |                                   | 9 ~ 0 :tigid zHk 001 | 9 ~ 0 :tigid zHM 01 |                    |     |
|                            |                    | 9 ~ 0 :tigid zH 001 | 9 ~ 0 :tigid zHk 01  | 9 ~ 0 :tigid zHM 01 |                    |                      | 9 ~ 0 :tigid zH 001               | 9 ~ 0 :tigid zHk 01  |                     | 9 ~ 0 :tigid zHM 1 |     |
| 9 ~ 0 :tigid zH 01         | 9 ~ 0 :tigid zHk 1 |                     |                      |                     | 9 ~ 0 :tigid zHM 1 | 1 ~ 0 :tigid zHG 1   | 9 ~ 0 :tigid zHk 1                |                      |                     |                    |     |
9 ~ 0 :tigid zH 1
LOnly the 1200 MHz band can input 10 MHz digits.
• Operating mode
Command: 01, 04, 06
• Codes for CW message contents
|     |     | q   | w   |     |     |     |              |                     |     |     |     |
| --- | --- | --- | --- | --- | --- | --- | ------------ | ------------------- | --- | --- | --- |
|     |     |     |     |     |     |     | Command: 17  | Up to 30 characters |     |     |     |
 To send CW messages, use the following character
|     |     | X X | X   | X   |     |     |     |     |     |     |     |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
codes.
| qOperating mode |            |     |     | wFilter setting |         |     |           |            |     |           |            |
| --------------- | ---------- | --- | --- | --------------- | ------- | --- | --------- | ---------- | --- | --------- | ---------- |
|                 |            |     |     |                 |         |     | Character | ASCII code |     | Character | ASCII code |
| 00:LSB          | 05 :FM     |     |     |                 | 01:FIL1 |     |           |            |     |           |            |
|                 |            |     |     |                 |         |     | 0 ~ 9     | 30 ~ 39    |     | ’         | 27         |
| 01:USB          | 07 :CW-R   |     |     |                 | 02:FIL2 |     |           |            |     |           |            |
|                 |            |     |     |                 |         |     | A ~ Z     | 41 ~ 5A    |     | (         | 28         |
| 02:AM           | 08 :RTTY-R |     |     |                 | 03:FIL3 |     |           |            |     |           |            |
|                 |            |     |     |                 |         |     | a ~ z     | 61 ~ 7A    |     | )         | 29         |
| 03:CW           | 17 :DV     |     |     |                 | —       |     |           |            |     |           |            |
|                 |            |     |     |                 |         |     | /         | 2F         |     | =         | 3D         |
| 04:RTTY         | 22 :DD*    |     |     |                 | —       |     |           |            |     |           |            |
|                 |            |     |     |                 |         |     | ?         | 3F         |     | +         | 2B         |
*  22 Command (DD) can be selected when setting the  . 2E ” 22
| 1200 MHz band to other than the satellite mode. |     |     |     |     |     |     | ?   | 2D  |     | @   | 40  |
| ----------------------------------------------- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
L Filter setting, (w) can be skipped with command 01  , 2C Space 20
| and 06. In that case, “FIL1” is selected with command  |     |     |     |     |     |     | :   | 3A  |     |     |     |
| ------------------------------------------------------ | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
01 and the default filter setting of the operating mode is  L“FF” stops sending CW messages.
automatically selected with command 06. L “^” is used to transmit a string of characters with no
inter-character space.
• Band edge frequency settings
Command: 02*, 1E 01, 1E 03
| q w     | e r   | t     | y u   | i     | o !0  | !1 !2     |     |     |     |     |     |
| ------- | ----- | ----- | ----- | ----- | ----- | --------- | --- | --- | --- | --- | --- |
| X X X X | X X X | X X X | X X 2 | D X X | X X X | X X X X X |     |     |     |     |     |
03 ~ 10 :*rebmun egdE
 4 ~ 0 :tigid zHM 001
|                    |                                          |                                        | 4 ~ 0 :tigid zHM 001                 |                    | 9 ~ 0 :tigid zHk 001 |                                                             |     |     |     |     |     |
| ------------------ | ---------------------------------------- | -------------------------------------- | ------------------------------------ | ------------------ | -------------------- | ----------------------------------------------------------- | --- | --- | --- | --- | --- |
|                    | 9 ~ 0 :tigid zH 001 9 ~ 0 :tigid zHk 001 | 9 ~ 0 :tigid zHM 01                    |                                      |                    | 9 ~ 0 :tigid zH 001  | 9 ~ 0 :tigid zHk 01 9 ~ 0 :tigid zHM 01  1 ~ 0 :tigid zHG 1 |     |     |     |     |     |
| 9 ~ 0 :tigid zH 01 |                                          | 9 ~ 0 :tigid zHk 01 9 ~ 0 :tigid zHM 1 | 1 ~ 0 :tigid zHG 1 )dexif( rotarapeS | 9 ~ 0 :tigid zH 01 | 9 ~ 0 :tigid zHk 1   | 9 ~ 0 :tigid zHM 1                                          |     |     |     |     |     |
| 9 ~ 0 :tigid zH 1  | 9 ~ 0 :tigid zHk 1                       |                                        |                                      | 9 ~ 0 :tigid zH 1  |                      |                                                             |     |     |     |     |     |
|                    | Lower edge                               |                                        |                                      |                    | Higher edge          |                                                             |     |     |     |     |     |
*  When obtaining the edge number (by command “02”),
the edge number (q) is not returned.
13

D Command formats (Continued)
• Memory content
Command: 1A 00
13 14
X X X X X X 0 X X X ?????? X X X X X X X X X X X 0 X X X X X X X X
X X X X X X
Remote control
1 2, 3 4 5 ~ 9 10, 11 12 15 ~ 17 18 ~ 20 21 ~ 23 24
X X X X X X X X X X X X
25 ~ 27 28 ~ 35 36 ~ 43 44 ~ 51 5 ~ 51 52 ~ 67
X X ?????? X X X X ?????? X X X X ?????? X X ???????????????????? X X ?????? X X
q Frequency band setting !4 Digital squelch setting
01 : 144 MHz frequency band !4
02 : 430 MHz frequency band
X 0
03 : 1.2 GHz frequency band
Fixed
w, e Memory channel number 0=Digital squelch function OFF
1=Digital call sign squelch function ON (DSQL)
0001 ~ 0099: Memory channel 1 to 99
2=Digital code squelch function ON (CSQL)
0100, 0101: Program Scan Edge channel 1A, 1B
0102, 0103: Program Scan Edge channel 2A, 2B !5 ~ !7 Repeater tone frequency setting
0104, 0105: Program Scan Edge channel 3A, 3B !8 ~ @0 Tone squelch frequency setting
0106, 0107: Call channel C1, C2 See “R epeater tone/tone squelch frequency
setting.” (p. 19)
r Select memory setting
e @1 ~ @3 DTCS code setting
See “D TCS code and polarity setting.” (p. 19)
0 X
0=OFF* @4 DV Digital code squelch setting
1=?1
Fixed 2=?2 See “DV Digital code squelch setting.” (p. 19)
3=?3
@5 ~ @7 Duplex offset frequency setting
* For program scan edge channel, call channel, See “Duplex Offset frequency setting.” (p. 13)
set to “0.”
@8 ~ #5 U R (Destination) call sign setting
t ~ o Operating frequency setting
(8 characters; fixed)
See “Operating frequency.” (p. 13) #6 ~ $3 R 1 (Access repeater) call sign setting
!0, !1 Operating mode setting
(8 characters; fixed)
See “Operating mode.” (p. 13) $4 ~ %1 R 2 (Gateway/Link repeater) call sign setting
(8 characters; fixed)
!2 Data mode setting
See “DV TX call signs setting.” (p. 19)
1 byte data (XX)
00: Data mode OFF %2 ~ ^7 M emory name setting
01: Data mode ON
(16 characters; fixed)
See “Codes for character entries.” (p. 15)
!3 Duplex and Tone settings
13 To clear the memory channel contents on 1A 00:
w, e :Memory channel (0001~0099)
X X
0=OFF r : “FF,” t ~ :None
1=TONE
2=TSQL
NOTE:
0=Duplex OFF 3=DTCS
• The same data as t ~ %1 are stored in t ~ %1.
1=Duplex?
• When the Split function is ON, the data of t ~ %1 is
2=Duplex+
3=RPS* used for transmit.
• Even if the Split function is OFF, enter the data into t ~
* RPS can be set when DD mode is selected, and %1 to match your transceiver. We recommend that you
DUP (+, -) can be set when other than DD mode is set the same data as t ~ %1.
selected.
14

Remote control
D Command formats (Continued)
| • Codes for character entries |     |     |     | • Band stacking register |     |     |     |
| ----------------------------- | --- | --- | --- | ------------------------ | --- | --- | --- |
| Command: 1 A 00,              |     |     |     | Command: 1A 01           |     |     |     |
|                               |     |     |     |                          |     | q   | w   |
1A 05  0144, 0151, 0182, 0259,
0279, 0281, 0293, 0316
|     |     |     |     |     | X   | X   | X X |
| --- | --- | --- | --- | --- | --- | --- | --- |
 1A 05 0262 ~ 1A 05 0265,
1A 05 0268 ~ 1A 05 0271
NOTE:
- Character codes— Letters and Numbers When sending the contents, the codes, such as operating
frequency and operating mode*, should be added after
| Character | ASCII code | Character | ASCII code |     |     |     |     |
| --------- | ---------- | --------- | ---------- | --- | --- | --- | --- |
the frequency band code and the register code, as shown
| A ~ Z | 41 ~ 5A | a ~ z | 61 ~ 7A |     |     |     |     |
| ----- | ------- | ----- | ------- | --- | --- | --- | --- |
below.
0 ~ 9 30 ~ 39 *  See t to %1 on ‘Memory content setting.’ (p. 14)
- Character codes— Symbols
q Frequency band codes
| Character | ASCII code | Character | ASCII code |      |            |                              |     |
| --------- | ---------- | --------- | ---------- | ---- | ---------- | ---------------------------- | --- |
| !         | 21         | #         | 23         | Code | Freq. band | Frequency range (unit: MHz)  |     |
| $         | 24         | %         | 25         | 01   | VHF        |    144.000000 ~   148.000000 |     |
|           |            |           |            | 02   | UHF        |    430.000000 ~   450.000000 |     |
| &         | 26         | \         | 5C         |      |            |                              |     |
|           |            |           |            | 03   | 1.2GHz     | 1240.000000 ~ 1300.000000    |     |
| ?         | 3F         | ”         | 22         |      |            |                              |     |
w Register codes
| ’   | 27  | `   | 60  |                                                    |                           |     |     |
| --- | --- | --- | --- | -------------------------------------------------- | ------------------------- | --- | --- |
| ^   | 5E  | +   | 2B  | Code                                               | Registered number         |     |     |
| ?   | 2D  | *   | 2A  | 01                                                 | 1 (Display on left side)  |     |     |
| /   | 2F  | .   | 2E  | 02                                                 | 2 (Display in center)     |     |     |
|     |     |     |     | 03                                                 | 3 (Display on Right side) |     |     |
| ,   | 2C  | :   | 3A  |                                                    |                           |     |     |
| ;   | 3B  | =   | 3D  | To read the contents, the register code should be  |                           |     |     |
| <   | 3C  | >   | 3E  | added after the frequency band code, as shown      |                           |     |     |
| (   |     | )   |     | below.                                             |                           |     |     |
|     | 28  |     | 29  |                                                    |                           |     |     |
| [   | 5B  | ]   | 5D  | Example: When reading the frequency displayed in   |                           |     |     |
the center of the display in the VHF band, use code
| {   | 7B  | }   | 7D  |     |     |     |     |
| --- | --- | --- | --- | --- | --- | --- | --- |
“0202.”
| |   |     | _   |     |     |     |     |     |
| --- | --- | --- | --- | --- | --- | --- | --- |
|     | 7C  |     | 5F  |     |     |     |     |
| ?   | 7E  | @   | 40  |     |     |     |     |
• Memory keyer character entries
Command: 1A 02
| Command | Set item/selectable characters |     |     |     |     |     |     |
| ------- | ------------------------------ | --- | --- | --- | --- | --- | --- |
- Character codes
| 1A 00 | Memory name |     |     |     |     |     |     |
| ----- | ----------- | --- | --- | --- | --- | --- | --- |
ASCII
All characters are usable.
|            |                              |     |     | Character |         |     | Description |
| ---------- | ---------------------------- | --- | --- | --------- | ------- | --- | ----------- |
| 1A 05 0144 | SET > Network > Network Name |     |     |           | code    |     |             |
|            |                              |     |     | 0 ~ 9     | 30 ~ 39 |     | Numbers     |
(up to 15 characters)
0151 SET > Network > Network Radio Name A ~ Z 41 ~ 5A Letters
|      | (up to 16 characters)         |     |     | space | 20  |     | Word space |
| ---- | ----------------------------- | --- | --- | ----- | --- | --- | ---------- |
| 0182 | SET > Time Set > Date/Time >  |     |     | /     | 2F  |     | Symbol     |
|      | NTP Server Address            |     |     | ?     | 3F  |     | Symbol     |
|      |                               |     |     | ,     | 2C  |     | Symbol     |
|      |                               |     |     | .     | 2E  |     | Symbol     |
|      |                               |     |     | @     | 40  |     | Symbol     |
??
|     |     |     |     | ^   | 5E  | Example:  to send BT,   |     |
| --- | --- | --- | --- | --- | --- | ----------------------- | --- |
enter ^4254
|     |     |     |     | *   | 2A  | Inserts contest number   |     |
| --- | --- | --- | --- | --- | --- | ------------------------ | --- |
(can be used for 1 channel only)
15

Remote control
D Command formats (Continued)
• Memory keyer content •  SSB/SSB-DATA transmission passband width
| Command: 1A 02 |     |     |     | settings |     |     |     |     |     |     |
| -------------- | --- | --- | --- | -------- | --- | --- | --- | --- | --- | --- |
Command: 1A 05 0017 ~ 1A 05 0020
| X X X X | …… X X |     |     |     |     |     |            |     |             |     |
| ------- | ------ | --- | --- | --- | --- | --- | ---------- | --- | ----------- | --- |
|         |        |     |     |     |     |     | Lower edge |     | Higher edge |     |
X X
|     |     |     |     |     |     |     | 0= 100 Hz  |     | 0= 2500 Hz  |     |
| --- | --- | --- | --- | --- | --- | --- | ---------- | --- | ----------- | --- |
w ~ &1: Text data
|     |     |     |     |     |     |     | 1= 200 Hz  |     | 1= 2700 Hz  |     |
| --- | --- | --- | --- | --- | --- | --- | ---------- | --- | ----------- | --- |
Lower edge
|     | q: Channel data |       |     |                                  |     |             | 2= 300 Hz  |     | 2= 2800 Hz  |     |
| --- | --------------- | ----- | --- | -------------------------------- | --- | ----------- | ---------- | --- | ----------- | --- |
|     | 01=M1           | 05=M5 |     |                                  |     | Higher edge | 3= 500 Hz  |     | 3= 2900 Hz  |     |
|     | 02=M2           | 06=M6 |     |                                  |     |             |            |     |             |     |
|     | 03=M3           | 07=M7 |     |                                  |     |             |            |     |             |     |
|     | 04=M4           | 08=M8 |     | • Split offset frequency setting |     |             |            |     |             |     |
Command: 1A 05 0044
|     |     |     |     |     | q   | w   |     | e   |     | r   |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
• IF filter width settings
|     |     |     |     | X   | 0   | X   | X   | 0   | X   | X X |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
Command: 1A 03
| Mode | Data |     | Steps |     |     |     |     |     |     |     |
| ---- | ---- | --- | ----- | --- | --- | --- | --- | --- | --- | --- |
9 ~ 0 :tigid zHk 001
9 ~ 0 :tigid zHk 01
SSB/CW/RTTY 0 to 9 50 ~ 500 Hz (50 Hz) 9 ~ 0 :tigid zHk 1 9 ~ 0 :tigid zHM 1 Direction:
|        |          |                           |     |     |  0 :tigid zH 001 |     |     | 0 :tigid zHM 01 | 00=+ direction |     |
| ------ | -------- | ------------------------- | --- | --- | ---------------- | --- | --- | --------------- | -------------- | --- |
| SSB/CW | 10 to 40 | 600 Hz ~ 3.6 kHz (100 Hz) |     |     |                  |     |     |                 |                |     |
01=– direction
| RTTY | 10 to 31 | 600 ~ 2.7 kHz (100 Hz)     |     |     |     |         |     |         |     |     |
| ---- | -------- | -------------------------- | --- | --- | --- | ------- | --- | ------- | --- | --- |
| AM   | 0 to 49  | 200 Hz ~ 10.0 kHz (200 Hz) |     |     |     | )dexif( |     | )dexif( |     |     |
• AGC time constant settings
| Command: 1A 04 |     |     |     | • UTC Offset setting |     |     |     |     |     |     |
| -------------- | --- | --- | --- | -------------------- | --- | --- | --- | --- | --- | --- |
Command: 1A 05 0184
AGC time constant (sec.)
Data
|             |     |     |     | X   | X   | X   | X   | X   | X   |     |
| ----------- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| SSB/CW/RTTY |     | AM  |     |     |     |     |     |     |     |     |
0
|     | OFF | OFF |     |     |             |     |     |                 |     |     |
| --- | --- | --- | --- | --- | ----------- | --- | --- | --------------- | --- | --- |
| 1   | 0.1 | 0.3 |     |     | Offset time |     |     | Shift direction |     |     |
|     |     |     |     |     | 0000 ~ 1400 |     |     | 00=+ (plus)     |     |     |
| 2   | 0.2 | 0.5 |     |     |             |     |     |                 |     |     |
01=? (minus)
| 3   | 0.3 | 0.8 |     |     |     |     |     |     |     |     |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 4   | 0.5 | 1.2 |     |     |     |     |     |     |     |     |
• Scope VBW (Video Band Width) settings
| 5   | 0.8 | 1.6 |     |     |     |     |     |     |     |     |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
Command: 1A 05 0191, 27 1D
| 6   | 1.2 | 2.0 |     |                  |     |           |     |     |     |     |
| --- | --- | --- | --- | ---------------- | --- | --------- | --- | --- | --- | --- |
|     |     |     |     | X                | X   | X         | X   |     |     |     |
| 7   | 1.6 | 2.5 |     |                  |     |           |     |     |     |     |
| 8   | 2.0 | 3.0 |     | 00=MAIN          |     | 00=Narrow |     |     |     |     |
| 9   | 2.5 | 4.0 |     | 01=SUB           |     | 01=Wide   |     |     |     |     |
| 10  | 3.0 | 5.0 |     |                  |     |           |     |     |     |     |
| 11  | 4.0 | 6.0 |     | • Color settings |     |           |     |     |     |     |
Command: 1A 05 0 194, 0195, 0196, 0212, 0214,
| 12  | 5.0 | 7.0 |     |     |     |     |     |     |     |     |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
0230, 0235, 0236
| 13  | 6.0 | 8.0 |     |     |     |     |     |     |     |     |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
|     |     |     |     | q   | w   | e   | r   | t   | y   |     |
• RX HPF/LPF setting for each operating mode 0 X X X 0 X X X 0 X X X
Command: 1A 05 0 001, 0004, 0007,
|     |     |     |     | R (Red) |     | G (Green) |     | B (Blue) |     |     |
| --- | --- | --- | --- | ------- | --- | --------- | --- | -------- | --- | --- |
0010, 0013, 0014
|                       |       |                     |     | 0000 ~ 0255 |     | 0000 ~ 0255 |     | 0000 ~ 0255 |     |     |
| --------------------- | ----- | ------------------- | --- | ----------- | --- | ----------- | --- | ----------- | --- | --- |
|                       | X X X | X                   |     |             |     |             |     |             |     |     |
| HPF (Lower edge)      |       | LPF(Upper edge)     |     |             |     |             |     |             |     |     |
| 00=Through            |       | 05 ~ 24=500~2400 Hz |     |             |     |             |     |             |     |     |
| 01 ~ 20=100 ~ 2000 Hz |       | 25=Through          |     |             |     |             |     |             |     |     |
*The value of the HPF should be smaller than the LPF.
16

Remote control
D Command formats (Continued)
| • Bandscope edge frequency settings |     |     |     |     |     |     | • D-PRS Symbol setting |     |
| ----------------------------------- | --- | --- | --- | --- | --- | --- | ---------------------- | --- |
Command: 1A 05 0202 ~ 1A 05 0210 Command:  1A 05 0262 ~ 1A 05 0265,
| q                 | w             | e   | r                 | t             | y   |     |             | 1A 05 0281, 0295, 0306 |
| ----------------- | ------------- | --- | ----------------- | ------------- | --- | --- | ----------- | ---------------------- |
| X 0 X             | X X           | X X | 0 X               | X X           | X   |     | X           | X X X                  |
|                   |               |     |                   |               |     |     | First digit | Second digit           |
| )dexif( 0 :zH 001 |               |     | )dexif( 0 :zH 001 |               |     |     |             |                        |
| 9 ~ 0 :zHk 001    | 9 ~ 0 :zHM 01 |     | 9 ~ 0 :zHk 001    | 9 ~ 0 :zHM 01 |     |     |             |                        |
9 ~ 0 :zHk 01 9 ~ 0 :zHM 1 9 ~ 0 :zHk 01 9 ~ 0 :zHM 1  ?, \, 0 to 9, A to Z can be used for the first digit
| 9 ~ 0 :zHk 1 |     | 9 ~ 0 :zHk 1 |     |     |     |     |     |     |
| ------------ | --- | ------------ | --- | --- | --- | --- | --- | --- |
character.
See “Codes for character entries” for the second
digit character. (p.15)
| Lower edge |     |     | Higher edge |     |     |     |     |     |
| ---------- | --- | --- | ----------- | --- | --- | --- | --- | --- |
• D-PRS Comment setting
Command:  1A 05 0268 ~ 1A 05 0271
| • Manually entered position data |     |     |     |     |     |     |     | 1A 05 0282, 0296, 0308 |
| -------------------------------- | --- | --- | --- | --- | --- | --- | --- | ---------------------- |
Set a comment of up to 43 characters.
Command: 1A 05 0257, 0283, 0297, 23 02
See “Codes for character entries.” (p. 15)
| q ~ t       |     | y ~ !1      |     | !2 ~ !5     |     |     |     |     |
| ----------- | --- | ----------- | --- | ----------- | --- | --- | --- | --- |
| X X ??????? | X X | X X ??????? | X X | X X ??????? | X X |     |     |     |
• GPS message setting
| 1 2 3 | 4   | 5 6 | 7 8 9 | 10 11 | 12* 13* | 14* 15* |     |     |
| ----- | --- | --- | ----- | ----- | ------- | ------- | --- | --- |
Command: 1A 05 0316
| XXXXXXX0 | 0X0XXXXXXXX0 |     |     | 0XXXXXXX0X |     |     |     |     |
| -------- | ------------ | --- | --- | ---------- | --- | --- | --- | --- |
Set a GPS message of up to 20 characters.
See “Codes for character entries.” (p. 15)
|     |     | 1=edutital htroN/0=edutital htuoS |     |     | 1=edutignol tsaE/0=edutignol tseW |     |     |     |
| --- | --- | --------------------------------- | --- | --- | --------------------------------- | --- | --- | --- |
:
9 ~ 0 :tigid etunim 10.0 9 ~ 0 :tigid etunim 100.0 9 ~ 0 :tigid etunim 10.0 9 ~ 0 :tigid etunim 100.0 1 ~ 0 :tigid retem 00001 • Alarm area (Group) setting
| 9 ~ 0 :tigid eerged 01 5 ~ 0 :tigid etunim 01 9 ~ 0 :tigid etunim 1.0 |     | 1 ~ 0 :tigid eerged 001 9 ~ 0 :tigid eerged 01 | 5 ~ 0 :tigid etunim 01 9 ~ 0 :tigid etunim 1.0 |     | 9 ~ 0 :tigid retem 0001 9 ~ 0 :tigid retem 001 |     |     |     |
| --------------------------------------------------------------------- | --- | ---------------------------------------------- | ---------------------------------------------- | --- | ---------------------------------------------- | --- | --- | --- |
9 ~ 0 :tigid eerged 1 9 ~ 0 :tigid etunim 1 9 ~ 0 :tigid eerged 1 9 ~ 0 :tigid etunim 1 9 ~ 0 :tigid retem 01 9 ~ 0 :tigid retem 1.0 Command: 1A 05 0317
9 ~ 0 :tigid retem 1
|     |                     |           |     |                     |     |           | q   | w e     |
| --- | ------------------- | --------- | --- | ------------------- | --- | --------- | --- | ------- |
|     |                     |           |     |                     |     |           | X X | X X X 0 |
|     | )dexiF( 0 )dexiF( 0 | )dexiF( 0 |     | )dexiF( 0 )dexiF( 0 |     | )dexiF( 0 |     |         |
1=–/0=+
9 ~ 0 :tigid .nim 100.0
9 ~ 0 :tigid .nim 10.0
|          |     |     |           |     |          |     | 5 ~ 0 :tigid .nim 01 | 9 ~ 0 :tigid .nim 1.0 |
| -------- | --- | --- | --------- | --- | -------- | --- | -------------------- | --------------------- |
| Latitude |     |     | Longitude |     | Altitude |     | 9 ~ 0 :tigid .nim 1  |                       |
q ~ t:
Latitude (ddºmm.mmm format)
y ~ !1:  Longitude (dddºmm.mmm format) )dexif( 0
!2 ~ !5:
Altitude (0.1 meter steps)
* W  hen reading the contents with no altitude, sends
!2, !3, !4 and !5 as “FF.”
* W  hen sending the contents with no altitude, set
!2, !3, !4 and !5 to “FF.” • Data mode with filter width settings
Command: 1A 06
q w
• Unproto Address setting
X X X X
Command: 1A 05 0259
Set an unproto address of up to 56 characters.
00=Data mode OFF* 01=FIL1
See “Codes for character entries.” (p. 15)
01=Data mode ON 02=FIL2
03=FIL3
*When 00 is set, also set 00 to w.
• Entering Object name or Item name
Command: 1A 05 0279, 0293
Enter an Object or Item name of up to 9 characters.
See “Codes for character entries.” (p. 15)
17

Remote control
D Command formats (Continued)
• Satellite memory content setting
Command: 1A 07
1, 2 3 ~ 7 8, 9 10 11 12 13 ~ 15 16 ~ 18 19 ~ 21 22 23 ~ 30
X X X X X X ?????? X X X X X X X X 0 X X 0 X X X X X X X X X X X X X X X X X X X X X X ?????? X X
31 ~ 38 39 ~ 46 3 ~ 46 47 ~ 55
????????????
X X ?????? X X X X ?????? X X ???????????????????????? X X ?????? X X
q, w Satellite memory channel number !9 ~ @1 DTCS code setting
0001 ~ 0099: Satellite memory channel 1 to 99 See “D TCS code and polarity setting.” (p. 19)
e ~ u Operating frequency setting @2 DV Digital code squelch setting
See “Operating frequency.” (p. 13) See “DV Digital code squelch setting.” (p. 19)
i, o Operating mode setting @3 ~ #0 U R (Destination) call sign setting
See “Operating mode.” (p. 13) (8 characters; fixed)
#1 ~ #8 R 1 (Access repeater) call sign setting
!0 Data mode setting (8 characters; fixed)
1 byte data (XX) #9 ~ $6 R 2 (Gateway/Link repeater) call sign setting
00: Data mode OFF (8 characters; fixed)
01: Data mode ON See “DV TX call signs setting.” (p. 19)
!1 Tone settings $7 ~ ^7 M emory name setting
11 (16 characters; fixed)
See “Codes for character entries.” (p. 15)
0 X
0=OFF
1=TONE
Fixed 2=TSQL NOTE:
3=DTCS • The same data as e ~ $6 are stored in e ~ $6.
• e ~ $6 is used for the uplink frequency (transmit).
• e ~ $6 is used for the downlink frequency (receive).
!2 Digital squelch setting
!2
X 0
Fixed
0=Digital squelch function OFF
1=Digital call sign squelch function ON (DSQL)
2=Digital code squelch function ON (CSQL)
!3 ~ !5 Repeater tone frequency setting
!6 ~ !8 Tone squelch frequency setting
See “ Repeater tone/tone squelch frequency
setting.” (p. 19)
18

Remote control
D Command formats (Continued)
• Repeater tone/tone squelch frequency settings • DV TX call signs setting (24 characters)
| Command: 1B 00, 1B 01 |     |     |     |     |     | Command: 1F 01                                      |     |     |     |     |     |     |
| --------------------- | --- | --- | --- | --- | --- | --------------------------------------------------- | --- | --- | --- | --- | --- | --- |
|                       | q*  |     | w   |     | e   | Set “UR,” “R1” and “R2” call signs of 8 characters  |     |     |     |     |     |     |
(fixed).
|     | 0   | 0   | X   | X   | X X |     |     |     |     |     |     |     |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
See “Character’s code of the call sign.”
|     |     |     |                    |                    |                     |     | q ~ i |     | o ~ !6 |     | !7 ~ @4 |     |
| --- | --- | --- | ------------------ | ------------------ | ------------------- | --- | ----- | --- | ------ | --- | ------- | --- |
|     |     |     | 2 ~ 0 :tigid zH001 | 9 ~ 0 :tigid zH 01 | 9 ~ 0 :tigid zH 1.0 |     |       |     |        |     |         |     |
9 ~ 0 :tigid zH 1
*0 :tigid dexiF *0 :tigid dexiF X X ???????? X X X X ???????? X X X X ???????? X X
|     |     |     |     |     |     | q ~ i: U  |     | R (Destination) call sign setting   |     |     |     |     |
| --- | --- | --- | --- | --- | --- | --------- | --- | ----------------------------------- | --- | --- | --- | --- |
(8 characters)
|     |     |     |     |     |     | o ~ !6: R  |     | 1 (Access/Area repeater) call sign setting   |     |     |     |     |
| --- | --- | --- | --- | --- | --- | ---------- | --- | -------------------------------------------- | --- | --- | --- | --- |
(8 characters)
|     | *Not necessary when setting a frequency. |     |     |     |     | !7 ~ @4: R  |     |     |     |     |     |     |
| --- | ---------------------------------------- | --- | --- | --- | --- | ----------- | --- | --- | --- | --- | --- | --- |
2 (Link/Gateway repeater) call sign setting
(8 characters)
•  DTCS code and polarity setting
Character’s code of the call sign
Command: 1B 02
|     | q   |     | w   |     | e   |     | Character |         |     |     | ASCII code |         |
| --- | --- | --- | --- | --- | --- | --- | --------- | ------- | --- | --- | ---------- | ------- |
|     |     |     |     |     |     |     |           | 0 ~ 9   |     |     |            | 30 ~ 39 |
|     | X   | X   | 0   | X   | X X |     |           |         |     |     |            |         |
|     |     |     |     |     |     |     |           | A ~ Z   |     |     |            | 41 ~ 5A |
|     |     |     |     |     |     |     |           | (Space) |     |     |            | 20      |
7 ~ 0 :tigid dnoceS
|     |     |     |     | 7 ~ 0 :tigid tsriF | 7 ~ 0 :tigid drihT |     |     | /   |     |     |     | 2F  |
| --- | --- | --- | --- | ------------------ | ------------------ | --- | --- | --- | --- | --- | --- | --- |
)dexif( 0
• DV TX message setting
Command: 1F 02
Receive polarity: 0=Normal Set the transmit message of up to 20 characters.
|     |     |     |     | 1=Reverse |     | “FF” stops sending or reading messages. |     |     |     |     |     |     |
| --- | --- | --- | --- | --------- | --- | --------------------------------------- | --- | --- | --- | --- | --- | --- |
Transmit polarity: 0=Normal
|     |     |     |     |  1=Reverse |     |           |       |            |         |           |       |            |
| --- | --- | --- | --- | ---------- | --- | --------- | ----- | ---------- | ------- | --------- | ----- | ---------- |
|     |     |     |     |            |     | Character |       | ASCII code |         | Character |       | ASCII code |
|     |     |     |     |            |     |           | A ~ Z |            | 41 ~ 5A |           | a ~ z | 61 ~ 7A    |
|     |     |     |     |            |     |           | 0 ~ 9 |            | 30 ~ 39 |           | Space | 20         |
•  DV Digital code squelch setting
|     |     |     |     |     |     |     | !   |     | 21  |     | #   | 23  |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
Command: 1B 07
|     |     |     |     |     |     |     | $   |     | 24  |     | %   | 25  |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
q
|     |     |     |     |     |     |     | &   |     | 26  |     | \   | 5C  |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
X X
|     |     |     |     |     |     |     | ?   |     | 3F  |     | "   | 22  |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
|     |     |     |     |     |     |     | ’   |     | 27  |     | `   | 60  |
9 ~ 0 :tigid dnoceS
|     |     |     |     |     |     |     | ^   |     | 5E  |     | +   | 2B  |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
9 ~ 0 :tigid tsriF
|                           |     |     |     |     |     |     | –   |     | 2D  |     | *   | 2A  |
| ------------------------- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
|                           |     |     |     |     |     |     | /   |     | 2F  |     | .   | 2E  |
|                           |     |     |     |     |     |     | ,   |     | 2C  |     | :   | 3A  |
|                           |     |     |     |     |     |     | ;   |     | 3B  |     | =   | 3D  |
|                           |     |     |     |     |     |     | <   |     | 3C  |     | >   | 3E  |
| • DV MY call sign setting |     |     |     |     |     |     | (   |     | 28  |     | )   | 29  |
Command: 1F 00
|     |     |     |     |     |     |     | [   |     | 5B  |     | ]   | 5D  |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
Set your own call sign and note of up to 12 characters.
|     |     |     |     |     |     |     | {   |     | 7B  |     | }   | 7D  |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
See “Character’s code of the call sign.”
|     |            |     |       |        |       |     | ¦   |     | 7C  |     | _   | 5F  |
| --- | ---------- | --- | ----- | ------ | ----- | --- | --- | --- | --- | --- | --- | --- |
|     | q ~ i      |     |       | o ~ !2 |       |     |     |     |     |     |     |     |
|     |            |     |       |        |       |     | ¯   |     | 7E  |     | @   | 40  |
| X   | X ???????? | X X | X X X | X X    | X X X |     |     |     |     |     |     |     |
q ~ i: Your own call sign setting (8 characters)
o ~ !2: Note setting (4 characters)
19

Remote control
D Command formats (Continued)
| • DV RX call sign data    |     |         |     |          |     |          | • DV RX message           |         |          |     |          |     |
| ------------------------- | --- | ------- | --- | -------- | --- | -------- | ------------------------- | ------- | -------- | --- | -------- | --- |
| Command: 20 0001, 20 0002 |     |         |     |          |     |          | Command: 20 0101, 20 0102 |         |          |     |          |     |
| 1, 2                      |     | 3 ~  10 |     | 11 ~  14 |     | 15 ~  22 |                           | 1 ~  20 | 21 ~  28 |     | 29 ~  32 |     |
X X X X X X ?????? X X X X X X X X ?????? X X X X ?????? X X X X ?????? X X X X X X
q ~ @0: Message (20 characters)
|     |     | 23 ~  30 |     | 31 ~  38 |     |     |     |     |     |     |     |     |
| --- | --- | -------- | --- | -------- | --- | --- | --- | --- | --- | --- | --- | --- |
@1 ~ @8: Call sign of the caller station (8 characters)
@9 ~ #2: Note of the caller station (4 characters)
|     | X X | ?????? | X X | X X ?????? | X   | X   |     |     |     |     |     |     |
| --- | --- | ------ | --- | ---------- | --- | --- | --- | --- | --- | --- | --- | --- |
See “Codes for character entries.” (p. 15)
q Header flag data (First byte)
LFF: W  hen no call sign is received since the transceiver
|      | Data       |     |     |     | Description |     |                                          | power was turned ON. |     |     |     |     |
| ---- | ---------- | --- | --- | --- | ----------- | --- | ---------------------------------------- | -------------------- | --- | --- | --- | --- |
| bit7 | (0: Fixed) |     |     |     |             | —   |                                          |                      |     |     |     |     |
|      | (0: Fixed) |     |     |     |             | —   | Example: When a Gateway call is received |                      |     |     |     |     |
bit6
| b i | t 5 (0:  | F i xed) |               |     |     | —   |     | J G                        |     |     |     | J G 3 L U K   ca l l i n g   to  |
| --- | -------- | -------- | ------------- | --- | --- | --- | --- | -------------------------- | --- | --- | --- | -------------------------------- |
|     |          |          |               |     |     |     |     | 3 L U K   c a ll i n       |     |     |     | J M 1 Z LK   o n                 |
|     |          |          |               |     |     |     |     | t o   J M 1 Z L K   o g    |     |     |     | J P3 Y H H   p o r t   A .. .    |
| b i | t 4      | 0 / 1    | 0=Voice, 1=Da |     |     | ta  |     | J P 3 Y H H   p n   RXRPT2 |     |     |     |                                  |
o r t   A . ..
| bit3 |     | 0/1 | 0=Direct, 1=Through repeater |     |     |     |     |     | GW  |     |     |     |
| ---- | --- | --- | ---------------------------- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
RXRPT1
| bit2 |     | 0/1 | 0=No Break-in, 1=Break-in |     |     |     |     |     |     | IINNTTEERRNNEETT |     |     |
| ---- | --- | --- | ------------------------- | --- | --- | --- | --- | --- | --- | ---------------- | --- | --- |
n g   t o
| b i | t 1 | 0 / 1 | 0   | = D a t a | ,  1 = C o | n tro l | CALLED | K  c a l li                 |     |     |     |        |
| --- | --- | ----- | --- | --------- | ---------- | ------- | ------ | --------------------------- | --- | --- | --- | ------ |
|     |     |       |     |           |            |         |        | JG 3 L U K   o n   rt   A . | ..  |     |     | CALLER |
| b i | t 0 | 0 / 1 | 0   | = N o r m | a l,  1 =  | E M R   |        | JM 1 Z L H H   p o          |     |     |     |        |
|     |     |       |     |           |            |         |        | J P 3 Y                     |     |     |     |        |
YOUR STATION
w Header flag data (Second byte)
CALLER: Caller’s call sign
Data
|      |      |      |                    |     | Description |     | CALLED: Called station call sign |                                    |     |     |     |     |
| ---- | ---- | ---- | ------------------ | --- | ----------- | --- | -------------------------------- | ---------------------------------- | --- | --- | --- | --- |
| bit2 | bit1 | bit0 |                    |     |             |     |                                  |                                    |     |     |     |     |
|      |      |      |                    |     |             |     | RXRPT1: C                        | all sign of the repeater that was  |     |     |     |     |
| 1    |      | 1    | 1 Repeater control |     |             |     |                                  |                                    |     |     |     |     |
accessed by the caller station
| 1   |     | 1   | 0 Send auto acknowledge |     |     |     |     |     |     |     |     |     |
| --- | --- | --- | ----------------------- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
L If it was a call through a gateway and the
| 1   |     | 0   | 1 (Not used) |     |     |     |     |     |     |     |     |     |
| --- | --- | --- | ------------ | --- | --- | --- | --- | --- | --- | --- | --- | --- |
internet, this item displays the gateway call
1 0 0 Request to re-transmit sign of the repeater you received the call from.
0 1 1 Send acknowledge RXRPT2: C  all sign of the repeater you received the
| 0   |     | 1   | 0 Receive no reply  |     |     |     |     | call from |     |     |     |     |
| --- | --- | --- | ------------------- | --- | --- | --- | --- | --------- | --- | --- | --- | --- |
| 0   |     | 0   | 1 Repeater disabled |     |     |     |     |           |     |     |     |     |
| 0   |     | 0   | 0 NULL              |     |     |     |     |           |     |     |     |     |
• DV RX Status setting
| e ~ !0: C  |     |     |     |     |     |     | Command: 20 0201, 20 0202 |     |     |     |     |     |
| ---------- | --- | --- | --- | --- | --- | --- | ------------------------- | --- | --- | --- | --- | --- |
all sign of the caller station
(8 characters, fixed)
|     |     |     |     |     |     |     | Data | Function |     |     | Description |     |
| --- | --- | --- | --- | --- | --- | --- | ---- | -------- | --- | --- | ----------- | --- |
!1 ~ !4: N
|     |     | ote of the caller station   |     |     |     |     | bit7 | 0 (Fixed) |     |     |     | —   |
| --- | --- | --------------------------- | --- | --- | --- | --- | ---- | --------- | --- | --- | --- | --- |
(4 characters, fixed)
While receiving a digital
!5 ~ @2: C  all sign of the called station
|     |                       |     |     |     |     |     |      | Receiving a  |     | voice signal, select “1.”  |     |     |
| --- | --------------------- | --- | --- | --- | --- | --- | ---- | ------------ | --- | -------------------------- | --- | --- |
|     | (8 characters, fixed) |     |     |     |     |     | bit6 | 0/1          |     |                            |     |     |
|     |                       |     |     |     |     |     |      | voice call   |     | (Regardless of DSQL and    |     |     |
@3 ~ #0: C  all sign of the access/area repeater (R1)
CSQL setting)
(8 characters, fixed)
|             |     |                                             |     |     |     |     |      | Last call  |     | When the last call was       |     |     |
| ----------- | --- | ------------------------------------------- | --- | --- | --- | --- | ---- | ---------- | --- | ---------------------------- | --- | --- |
| #1 ~ #8: C  |     | all sign of the link/gateway repeater (R2)  |     |     |     |     |      | 0/1        |     |                              |     |     |
|             |     |                                             |     |     |     |     | bit5 | finisher   |     | finished by you, select “1.” |     |     |
(8 characters, fixed)
|     |     |     |     |     |     |     |     | Receiving a  |     | When the audio tone can  |     |     |
| --- | --- | --- | --- | --- | --- | --- | --- | ------------ | --- | ------------------------ | --- | --- |
LFF: W  hen no call sign is received since the transceiver
bit4 0/1
|     |     |     |     |     |     |     |     | signal |     | be heard, select “1.” |     |     |
| --- | --- | --- | --- | --- | --- | --- | --- | ------ | --- | --------------------- | --- | --- |
power was turned ON.
|     |     |     |     |     |     |     |     | Receiving a  |     | While receiving a BK call,  |     |     |
| --- | --- | --- | --- | --- | --- | --- | --- | ------------ | --- | --------------------------- | --- | --- |
bit3 0/1
|     |     |     |     |     |     |     |     | BK call      |     | select “1.”                  |     |     |
| --- | --- | --- | --- | --- | --- | --- | --- | ------------ | --- | ---------------------------- | --- | --- |
|     |     |     |     |     |     |     |     | Receiving a  |     | While receiving a EMR call,  |     |     |
bit2 0/1
|     |     |     |     |     |     |     |     | EMR call |     | select “1.” |     |     |
| --- | --- | --- | --- | --- | --- | --- | --- | -------- | --- | ----------- | --- | --- |
Receiving a
When “DV” and “FM” are
|     |     |     |     |     |     |     | bit1 | 0/1 signal other  |     |     |     |     |
| --- | --- | --- | --- | --- | --- | --- | ---- | ----------------- | --- | --- | --- | --- |
blinking, select “1.”
than DV
|     |     |     |     |     |     |     |     | Packet loss  |     | While displaying packet  |     |     |
| --- | --- | --- | --- | --- | --- | --- | --- | ------------ | --- | ------------------------ | --- | --- |
bit0 0/1
|     |     |     |     |     |     |     |     | status |     | loss, “1” is returned. |     |     |
| --- | --- | --- | --- | --- | --- | --- | --- | ------ | --- | ---------------------- | --- | --- |
20

Remote control
D Command formats (Continued)
• GPS/D-PRS data
Command: 20 03  0100, 0200, 0101, 0201, 0102, 0202, 0103, 0203
| Data number and description |     |     |     |     |     | Object |     |     |     |     |     |     |
| --------------------------- | --- | --- | --- | --- | --- | ------ | --- | --- | --- | --- | --- | --- |
Command: 20 03 0101, 0201
| Data number |     | Description     |     |     |     |     |              |          |          |          |          |       |
| ----------- | --- | --------------- | --- | --- | --- | --- | ------------ | -------- | -------- | -------- | -------- | ----- |
|             | 00  | D-PRS— Position |     |     |     |     | 1 ~  9       |          | 10    11 |          | 12 ~  16 |       |
|             | 01  | D-PRS— Object   |     |     |     | 0   | 1 X X ?????? | X X      | X X X    | X X X    | ??????   | X X   |
|             | 02  | D-PRS— Item     |     |     |     |     | Data number  |          |          |          |          |       |
|             | 03  | D-PRS— Weather  |     |     |     |     | 17 ~  22     |          | 23 ~  26 |          | 27       | 28    |
|             |     |                 |     |     |     |     | X X          | ?????? X | X X X    | ?????? X | X X      | X X X |
Position
Command: 20 03 0100, 0200
|     |              |       |          |              |     |     | 29 ~  31   |     | 32 ~  38   |     | 39  | 40 41   |
| --- | ------------ | ----- | -------- | ------------ | --- | --- | ---------- | --- | ---------- | --- | --- | ------- |
|     | 1 ~  9       |       | 10    11 | 12 ~  16     |     |     |            |     |            |     |     |         |
|     |              |       |          |              |     |     | X X ?????? | X X | X X ?????? | X X | X X | X X X X |
| 0   | 0 X X ?????? | X X X | X X      | X X X ?????? | X X |     |            |     |            |     |     |         |
Data number
|     |          |            |            |     |          |     | 42    | 43 ~  51 |     | 52  |     |     |
| --- | -------- | ---------- | ---------- | --- | -------- | --- | ----- | -------- | --- | --- | --- | --- |
|     | 17 ~  22 |            | 23 ~  26   |     | 27    28 |     |       |          |     |     |     |     |
|     |          |            |            |     |          |     | X X X | X ?????? | X X | X X |     |     |
|     | X X      | ?????? X X | X X ?????? | X X | X X X X  |     |       |          |     |     |     |     |
q ~ o: Call sign/SSID
29 ~  31 32 ~  38 39 40 41 42       (9 ASCII characters (A ~ Z, 0 ~ 9, /, -, space))
!0, !1:  Symbol
|     | X X ?????? | X X X | X ?????? | X X X | X X X X X X X |     |     |     |     |     |     |     |
| --- | ---------- | ----- | -------- | ----- | ------------- | --- | --- | --- | --- | --- | --- | --- |
      (2 ASCII characters (00h ~ EFh))
| q ~ o: Call sign/SSID |     |     |     |     |     | !2 ~ !6: Latitude (ddºmm.mmm format) |     |     |     |     |     |     |
| --------------------- | --- | --- | --- | --- | --- | ------------------------------------ | --- | --- | --- | --- | --- | --- |
      (9 ASCII characters (A ~ Z, 0 ~ 9, /, -, space)) !7 ~ @2: Longitude (dddºmm.mmm format)
| !0, !1:  | Symbol                               |     |     |     |     | @3 ~ @6: Altitude (0.1 meter steps) |     |     |     |     |     |     |
| -------- | ------------------------------------ | --- | --- | --- | --- | ----------------------------------- | --- | --- | --- | --- | --- | --- |
|          |     (2 ASCII characters (00h ~ EFh)) |     |     |     |     | @7, @8:                             |     |     |     |     |     |     |
Course (1 degree steps)
!2 ~ !6: Latitude (ddºmm.mmm format) @9 ~ #1: Speed (0.1 km/h steps)
! 7~ @2: Longitude (dddºmm.mmm format) #2 ~ #8: Date (UTC: yyyymmddHHMMSS)
@ 3~ @6: Altitude (0.1 meter steps)
      ( y: Year, m: Month, d: Day, H: Hour, M: Minute,
| @7, @8:  | Course (1 degree steps) |     |     |     |     |     | S: Second) |     |     |     |     |     |
| -------- | ----------------------- | --- | --- | --- | --- | --- | ---------- | --- | --- | --- | --- | --- |
@ 9~ #1: Speed (0.1 km/h steps) #9:    Power (see the table below)
$0:
# 2~ #8: Date (UTC: yyyymmddHHMMSS)   Height (see the table below)
      ( y: Year, m: Month, d: Day, H: Hour, M: Minute,   $1:    Gain (see the table below)
|     | S: Second) |     |     |     |     | $2:  |   Directivity (see the table below) |     |     |     |     |     |
| --- | ---------- | --- | --- | --- | --- | ---- | ----------------------------------- | --- | --- | --- | --- | --- |
#9:
  Power (see the table below)
|     |     |     |     |     |     |     | Power |     | Height | Gain |     | Directivity |
| --- | --- | --- | --- | --- | --- | --- | ----- | --- | ------ | ---- | --- | ----------- |
$0:    Height (see the table below)
|     |     |     |     |     |     | Data | (W) |     | (m/ft) | (dB) |     | (deg) |
| --- | --- | --- | --- | --- | --- | ---- | --- | --- | ------ | ---- | --- | ----- |
$1:    Gain (see the table below)
|     |     |     |     |     |     |     | 0 0 |     | 3/10 |     | 0 Omni-direction |     |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | ---- | --- | ---------------- | --- |
$2:    Directivity (see the table below)
|      |       |         |     |      |                |     | 1 1  |           | 6/20    |     | 1   | 45º NE  |
| ---- | ----- | ------- | --- | ---- | -------------- | --- | ---- | --------- | ------- | --- | --- | ------- |
|      | Power | Height  |     | Gain | Directivity    |     | 2 4  |           | 12/40   |     | 2   | 90º E   |
|      |       |         |     |      |                |     | 3 9  |           | 24/80   |     | 3   | 135º SE |
| Data | (W)   | (m/ft)  |     | (dB) | (deg)          |     |      |           |         |     |     |         |
|      | 0 0   | 3/10    |     | 0    | Omni-direction |     | 4 16 |           | 49/160  |     | 4   | 180º S  |
|      | 1 1   | 6/20    |     | 1    | 45º NE         |     | 5 25 |           | 98/320  |     | 5   | 225º SW |
|      | 2 4   | 12/40   |     | 2    | 90º E          |     | 6 36 |           | 195/640 |     | 6   | 270º W  |
|      |       |         |     |      |                |     | 7 49 | 390/1280  |         |     | 7   | 315º NW |
|      | 3 9   | 24/80   |     | 3    | 135º SE        |     |      |           |         |     |     |         |
|      |       |         |     |      |                |     | 8 64 | 780/2560  |         |     | 8   | 360º N  |
|      | 4 16  | 49/160  |     | 4    | 180º S         |     |      |           |         |     |     |         |
|      | 5 25  | 98/320  |     | 5    | 225º SW        |     | 9 81 | 1561/5120 |         |     | 9   | —       |
|      | 6 36  | 195/640 |     | 6    | 270º W         |     |      |           |         |     |     |         |
$3 ~ %1:  Name
7 49 390/1280 7 315º NW       (9 ASCII characters (00h ~ EFh))
|     | 8 64 | 780/2560  |     | 8   | 360º N | %2:  |   Type (1= Live, 0= Killed) |     |     |     |     |     |
| --- | ---- | --------- | --- | --- | ------ | ---- | --------------------------- | --- | --- | --- | --- | --- |
|     | 9 81 | 1561/5120 |     | 9   | —      |      |                             |     |     |     |     |     |
L The item, that is not contained the received data, is  L The item, that is not contained the received data, is
filled with “FF.”
filled with “FF.”
LFF: N
o signal has been received since the power was  LFF: N  o signal has been received since the power was
|     | turned ON. |     |     |     |     |     | turned ON. |     |     |     |     |     |
| --- | ---------- | --- | --- | --- | --- | --- | ---------- | --- | --- | --- | --- | --- |
21

Remote control
D Command formats
• GPS/D-PRS data (Continued)
| Item                      |        |     |          |          |     | Weather                   |        |     |          |          |     |
| ------------------------- | ------ | --- | -------- | -------- | --- | ------------------------- | ------ | --- | -------- | -------- | --- |
| Command: 20 03 0102, 0202 |        |     |          |          |     | Command: 20 03 0103, 0203 |        |     |          |          |     |
|                           | 1 ~  9 |     | 10    11 | 12 ~  16 |     |                           | 1 ~  9 |     | 10    11 | 12 ~  16 |     |
0 2 X X ?????? X X X X X X X X ?????? X X 0 3 X X ?????? X X X X X X X X ?????? X X
|     | Data number |     |            |       |       |     | Data number |     |          |       |           |
| --- | ----------- | --- | ---------- | ----- | ----- | --- | ----------- | --- | -------- | ----- | --------- |
|     | 17 ~  22    |     | 23 ~  26   | 27    | 28    |     | 17 ~  22    |     | 23 ~  29 | 30    | 31 32     |
|     |             |     |            |       |       |     | X X         | X X | X X      | X X X | X X X X X |
|     | X X ??????  | X X | X X ?????? | X X X | X X X |     | ??????      |     | ??????   |       |           |
|     | 29 ~  31    | 32  | 33         | 34 35 |       |     | 33 34       | 35  | 36 ~  38 | 39 40 | 41        |
X X ?????? X X X X X X X X X X X X X X X X X X ?????? X X X X X X X X
42
|                       | 36 ~  44   |     | 45  |     |     |                       | 43    | 44      | 45 46 | 47 ~  49   |     |
| --------------------- | ---------- | --- | --- | --- | --- | --------------------- | ----- | ------- | ----- | ---------- | --- |
|                       | X X ?????? | X X | X X |     |     |                       | X X X | X X X X | X X X | X X ?????? | X X |
| q ~ o: Call sign/SSID |            |     |     |     |     | q ~ o: Call sign/SSID |       |         |       |            |     |
      (9 ASCII characters (A ~ Z, 0 ~ 9, /, -, space))        (9 ASCII characters (A ~ Z, 0 ~ 9, /, -, space))
| !0, !1:  | Symbol |     |     |     |     | !0, !1:  | Symbol |     |     |     |     |
| -------- | ------ | --- | --- | --- | --- | -------- | ------ | --- | --- | --- | --- |
      (2 ASCII characters (00h ~ EFh))         (2 ASCII characters (00h ~ EFh))
!2 ~ !6: Latitude (ddºmm.mmm format) !2 ~ !6: Latitude (ddºmm.mmm format)
! 7~ @2: Longitude (dddºmm.mmm format) !7 ~ @2: Longitude (dddºmm.mmm format)
@ 3~ @6: Altitude (0.1 meter steps) @3 ~ @9: Date (UTC: yyyymmddHHMMSS)
@7, @8:
Course (1 degree steps)        ( y: Year, m: Month, d: Day, H: Hour, M: Minute,
| @ 9~ #1: Speed (0.1 km/h steps) |     |     |     |     |     |     | S: Second) |     |     |     |     |
| ------------------------------- | --- | --- | --- | --- | --- | --- | ---------- | --- | --- | --- | --- |
#2:    Power (see the table below) #0, #1:  Wind direction (1 degree steps)
#2, #3:  Wind speed (0.1 m/s steps)
#3:    Height (see the table below)
#4:    Gain (see the table below) #4, #5:  Gust speed (0.1 m/s steps)
| #5:  |     |     |     |     |     | #6 ~ #7: Temperature (0.1ç steps) |     |     |     |     |     |
| ---- | --- | --- | --- | --- | --- | --------------------------------- | --- | --- | --- | --- | --- |
  Directivity (see the table below)
#8
:  Temperature  (0= + degree, 1= – degree)
Power Height Gain Directivity #9, $0:  Rainfall (0.1 mm steps)
$1, $2:  Rainfall (24 hours) (0.1 mm steps)
| Data | (W) | (m/ft) |     | (dB) | (deg) |     |     |     |     |     |     |
| ---- | --- | ------ | --- | ---- | ----- | --- | --- | --- | --- | --- | --- |
0 0 3/10 0 Omni-direction $3, $4:  Rainfall (Midnight) (0.1 mm steps)
|     | 1 1 | 6/20 |     | 1   | 45º NE | $5, $6:  | Humidity (1% steps) |     |     |     |     |
| --- | --- | ---- | --- | --- | ------ | -------- | ------------------- | --- | --- | --- | --- |
$7 ~ $9: Barometric pressure (0.1 hPa steps)
|     | 2 4  | 12/40  |     | 2   | 90º E   |     |     |     |     |     |     |
| --- | ---- | ------ | --- | --- | ------- | --- | --- | --- | --- | --- | --- |
|     | 3 9  | 24/80  |     | 3   | 135º SE |     |     |     |     |     |     |
|     | 4 16 | 49/160 |     | 4   | 180º S  |     |     |     |     |     |     |
L The item, that is not contained the received data, is
|     | 5 25 | 98/320 |     | 5   | 225º SW |     |     |     |     |     |     |
| --- | ---- | ------ | --- | --- | ------- | --- | --- | --- | --- | --- | --- |
filled with “FF.”
|     | 6 36 | 195/640 |     | 6   | 270º W |     |     |     |     |     |     |
| --- | ---- | ------- | --- | --- | ------ | --- | --- | --- | --- | --- | --- |
LFF: N  o signal has been received since the power was
|     | 7 49 | 390/1280 |     | 7   | 315º NW |     |     |     |     |     |     |
| --- | ---- | -------- | --- | --- | ------- | --- | --- | --- | --- | --- | --- |
turned ON
|               | 8 64 | 780/2560  |     | 8   | 360º N |                      |     |     |     |     |     |
| ------------- | ---- | --------- | --- | --- | ------ | -------------------- | --- | --- | --- | --- | --- |
|               | 9 81 | 1561/5120 |     | 9   | —      |                      |     |     |     |     |     |
| #6 ~ $4: Name |      |           |     |     |        | • GPS/D-PRS message  |     |     |     |     |     |
      (9 ASCII characters (00h ~ EFh)) Command: 20 0401, 0402
| $5:  |   Type (1= Live, 0= Killed) |     |     |     |     |     | q ~ o | !0 ~ %2 |     |     |     |
| ---- | --------------------------- | --- | --- | --- | --- | --- | ----- | ------- | --- | --- | --- |
L The item, that is not contained the received data, is  X X • • • X X X X • • • X X
(Variable length)
filled with “FF.”
LFF: N  o signal has been received since the power was  q ~ o: Call sign/SSID
turned ON.       (9 ASCII characters (A ~ Z, 0 ~ 9, /, -, space))
!0 ~ %2: Message
      (Up to 43 ASCII characters (00h ~ EFh))
LFF: W  hen no call sign is received since the transceiver
power was turned ON.
22

Remote control
D Command formats (Continued)
• RIT frequency settings •  Selected or unselected VFO frequency settings
| Command: 21 00 |     |     |     |     |     |     | (Only MAIN band) |     |     |     |     |
| -------------- | --- | --- | --- | --- | --- | --- | ---------------- | --- | --- | --- | --- |
Command: 25
|     | X   | X   | X   | X   | X X |     |             |     |         |     |     |
| --- | --- | --- | --- | --- | --- | --- | ----------- | --- | ------- | --- | --- |
|     |     |     |     |     |     |     | X X X X X X | X X | X X X X |     |     |
9 ~ 0 :zH 001
|     | 9 ~ 0 :zH 01 |             | 9 ~ 0 :zHk 1 |     |     |     |                    |                                    |                     |     |     |
| --- | ------------ | ----------- | ------------ | --- | --- | --- | ------------------ | ---------------------------------- | ------------------- | --- | --- |
|     |              | 9 ~ 0 :zH 1 |              |     |     |     | *00=Selected VFO   |                                    | Operating frequency |     |     |
|     |              |             |              |     |     |     |  01=Unselected VFO | See “Operating frequency.” (p. 13) |                     |     |     |
00: + (plus)
LYou cannot set the SUB band frequency.
01: – (minus)
* 00/01 can be set in the VFO mode. (In the satellite
mode, “FA” (NG) is returned.)
In the memory channel mode, call channel mode,
• DV TX data
Command: 22 00 or DR function, the transceiver returns “FA” (NG)
|     |     |     | 1 ~  30 |     |     |     | because these cannot be set to 01. |     |     |     |     |
| --- | --- | --- | ------- | --- | --- | --- | ---------------------------------- | --- | --- | --- | --- |
X X ???????????????????????????????????????????????????????????????? X X •When VFO A is selected
|     |     |     | (Variable length) |     |     |     | 00=frequency of VFO A changes |     |     |     |     |
| --- | --- | --- | ----------------- | --- | --- | --- | ----------------------------- | --- | --- | --- | --- |
01=frequency of VFO B changes
q ~ #0: Tx, data (Up to 30 Byte)
•When VFO B is selected
      (“ FA” to “FF” are entered after converted to
00=frequency of VFO B changes
“FF 0A” to “FF 0F” automatically. Up to 60 Byte
data can be entered in this case.) 01=frequency of VFO A changes
•  Selected or unselected VFO’s operating mode
• DV RX data (transceive) and filter settings (Only MAIN band)
Command: 26
Command: 22 0101
1 ~  30 LYou cannot set the SUB band operating mode and filter settings.
Both data and filter settings can be skipped. In that
| X   | X ???????????????????????????????????????????????????????????????? |     |     |     |     | X X |     |     |     |     |     |
| --- | ------------------------------------------------------------------ | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
case, “DATA OFF” and the default filter setting of
(Variable length)
the operating mode is automatically selected.
| q ~ #0: Rx, data (Up to 30 Byte) |     |     |     |     |     |     |     | 2Data mode setting |     |     |     |
| -------------------------------- | --- | --- | --- | --- | --- | --- | --- | ------------------ | --- | --- | --- |
      (“ FA” to “FF” are entered after converted to
“FF 0A” to “FF 0F” automatically. Up to 60 Byte
|     |     |     |     |     |     |     | X X X | X   | X   | X X X |     |
| --- | --- | --- | --- | --- | --- | --- | ----- | --- | --- | ----- | --- |
data can be entered in this case.)
|     |     |     |     |     |     |     | 1Operating mode setting |     |     | 3Filter setting |     |
| --- | --- | --- | --- | --- | --- | --- | ----------------------- | --- | --- | --------------- | --- |
• MY position data
*00=Selected VFO
Command: 23 00
 01=Unselected VFO
|     | 1 ~  5 |     | 6 ~  11 |     | 12 ~  15 |     |     |     |     |     |     |
| --- | ------ | --- | ------- | --- | -------- | --- | --- | --- | --- | --- | --- |
* 00/01 can be set in the VFO mode. (In the satellite
| X   | X ??????? | X X | X X ??????? | X X | X X ??????? | X X |     |     |     |     |     |
| --- | --------- | --- | ----------- | --- | ----------- | --- | --- | --- | --- | --- | --- |
mode, “FA” (NG) is returned.)
In the memory channel mode, call channel mode,
or DR function, the transceiver returns “FA” (NG)
|     | 16  | 17  | 18 ~  20 |     | 21 ~  27 |     |     |     |     |     |     |
| --- | --- | --- | -------- | --- | -------- | --- | --- | --- | --- | --- | --- |
because these cannot be set to 01.
|     | X   | X X X | X X ??????? | X X | X X ??????? | X X |     |     |     |     |     |
| --- | --- | ----- | ----------- | --- | ----------- | --- | --- | --- | --- | --- | --- |
•When VFO A is selected
q ~ t: Latitude (ddºmm.mmm format) 00=operating mode of VFO A changes
01=operating mode of VFO A changes of VFO B changes
y ~ !1: Longitude (dddºmm.mmm format)
| !2 ~ !5: Altitude (0.1 meter steps) |     |     |     |     |     |     | •When VFO B is selected                             |     |     |     |     |
| ----------------------------------- | --- | --- | --- | --- | --- | --- | --------------------------------------------------- | --- | --- | --- | --- |
| !6, !7:                             |     |     |     |     |     |     | 00=operating mode of VFO A changes of VFO B changes |     |     |     |     |
Course (1 degree steps)
!8 ~ @0: Speed (0.1 km/h steps) 01=operating mode of VFO A changes of VFO A changes
@1 ~ @7: Date (UTC: yyyymmddHHMMSS) q Operating mode   w Data mode  e Filter
      ( y: Year, m: Month, d: Day, H: Hour, M: Minute,   setting setting setting
|     |     | S: Second) |     |     |     |     | 00:LSB 05:FM    |     | 00: Data mode OFF*2 |     | 01:FIL1 |
| --- | --- | ---------- | --- | --- | --- | --- | --------------- | --- | ------------------- | --- | ------- |
|     |     |            |     |     |     |     | 01:USB 07:CW-R  |     | 01: Data mode ON    |     | 02:FIL2 |
|     |     |            |     |     |     |     | 02:AM 08:RTTY-R |     |                     | —   | 03:FIL3 |
|     |     |            |     |     |     |     | 03:CW 17:DV     |     |                     | —   | —       |
|     |     |            |     |     |     |     | 04:RTTY 22:DD*1 |     |                     | —   | —       |
*1  22 Command (DD) can be selected when setting the
1200 MHz band to other than the satellite mode.
*2  When 00 is set, also set 00 to e.
23

Remote control
D Command formats (Continued)
| • Scope waveform data |     |     |     |     | • Center/Fixed mode settings |     |     |     |
| --------------------- | --- | --- | --- | --- | ---------------------------- | --- | --- | --- |
| Command: 27 00        |     |     |     |     | Command: 27 14               |     |     |     |
Outputs the waveform data to the controller.
|       |         |         |        |     | X X     | X X            |     |     |
| ----- | ------- | ------- | ------ | --- | ------- | -------------- | --- | --- |
| q w   | e       | r t y   | u      |     |         |                |     |     |
|       |         |         | ...... |     | 00=MAIN | 00=Center mode |     |     |
| X X X | X X X X | X X X X | X X X  | X X |         |                |     |     |
|       |         |         |        |     | 01=SUB  | 01=Fixed mode  |     |     |
q Main or Sub scope data
  • 00=Main scope, 01=Sub scope
• Scope span settings
w Order of division data (Current): 01~11
Command: 27 15
e Division number (Maximum): 01(LAN), 11(USB)
|     |     |     |     |     | q   | w e | r t | y   |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
Span (kHz)
   When data is sent to the controller through the
LAN port, all data is sent together. However,  X X 0 0 X X X X 0 0 0 0 2500 2.5
5000 5
when the data is sent through the USB port, the
)dexiF( 0 :tigid zHM 001
data is divided by 11 and sent in sequential order. 5 ,2 ,1 ,0 :tigid zHk 001  5 ,2 ,1 ,0 :tigid zHk 01 )dexiF( 0 :tigid zHM 01 10000 10
|     |     |     |     |     |         | )dexiF( 0 :tigid zH 01 | )dexiF( 0 :tigid zHM 1 )dexiF( 0 :tigid zHG 1 |     |
| --- | --- | --- | --- | --- | ------- | ---------------------- | --------------------------------------------- | --- |
|     |     |     |     |     | 00=MAIN | )dexiF( 0 :tigid zH 1  |                                               |     |
25000 25
|     |     |     |     |     | 01=SUB | 5 ,2 ,0 :tigid zHk 1 |     |     |
| --- | --- | --- | --- | --- | ------ | -------------------- | --- | --- |
   The 1st data sends only the wave information (q ~  5 ,0 :tigid zH 001 50000 50
y) without the waveform data (u).
100000 100
   The 2nd or later data sends the minimum wave
250000 250
information (q ~ e) with waveform data (u).
500000 500
r Center or Fixed mode data
  • 00 = Center mode scope,
    01 = Fixed mode scope
• Scope Edge number settings
Command: 27 16
t Waveform information
|     |     |     |     |     | X X | X X |     |     |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
   The waveform information is different between
the Center mode and the Fixed mode.
|                            |     |                               |     |     | 00=MAIN | 01=Edge 1 |     |     |
| -------------------------- | --- | ----------------------------- | --- | --- | ------- | --------- | --- | --- |
|   • In the Center mode: C  |     | enter frequency and span are  |     |     |         |           |     |     |
|                            |     |                               |     |     | 01=SUB  | 02=Edge 2 |     |     |
sent
03=Edge 3
     See page 13 for Operating frequency data, and the
Scope span settings to the right.
• Scope Hold settings
  • In the Fixed mode: L ower edge and higher edge
Command: 27 17
frequencies are sent
     See page 25 for Scope Fixed edge frequency
|     |     |     |     |     | X X | X X |     |     |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
settings e ~ !2.
|     |     |     |     |     | 00=MAIN | 00=Hold OFF |     |     |
| --- | --- | --- | --- | --- | ------- | ----------- | --- | --- |
y Out of range information
|     |     |     |     |     | 01=SUB | 01=Hold ON |     |     |
| --- | --- | --- | --- | --- | ------ | ---------- | --- | --- |
  • 00 = In range, 01 = Out of range
     If the scope data is out of range, the waveform data
(u) is omitted.
• Scope Reference level settings
Command: 27 19
u Waveform data
Common settings for the Main and Sub scopes.
   The transceiver outputs the drawn waveform data.
|     |     |     |     |     |     | X X X X | X 0 X X |     |
| --- | --- | --- | --- | --- | --- | ------- | ------- | --- |
   The data range or data length of the waveform data is
judged by the controller. (The data range is basically
| the same as the display size of the scope on the  |             |         |     |     |               | 2 ,1 ,0 :tigid Bd 01 |                                 |     |
| ------------------------------------------------- | ----------- | ------- | --- | --- | ------------- | -------------------- | ------------------------------- | --- |
|                                                   |             |         |     |     | 00=Main scope |                      | 5 ,0 :tigid Bd 1.0 00= + (plus) |     |
|                                                   |             |         |     |     |               | 9 ~ 0 :tigid Bd 1    | 0 :tigid Bd 10.0                |     |
| controller.)                                      |             |         |     |     | 01=Sub scope  |                      | 01= – (minus)                   |     |
|                                                   | Data range  | 0 ~ 160 |     |     |               |                      |                                 |     |
|                                                   | Data length | 475     |     |     |               |                      |                                 |     |
)dexiF(
L Adjustable range: –20.0 dB ~ +20.0 dB in 0.5 dB steps.
24

Remote control
D Command formats (Continued)
• Scope Sweep speed settings
Command: 27 1A
| X X     | X X     |     |     |
| ------- | ------- | --- | --- |
| 00=MAIN | 00=FAST |     |     |
| 01=SUB  | 01=MID  |     |     |
02=SLOW
• Scope Fixed edge frequency settings
Command: 27 1E
| q w     | e r t       | y u i       | o !0 !1 !2      |
| ------- | ----------- | ----------- | --------------- |
| X X 0 X | X X X X X X | X X X X X X | X X X X X X X X |
30 ~ 10 :rebmun egdE
4 ~ 0 :tigid zHM 001 4 ~ 0 :tigid zHM 001
|                    | 9 ~ 0 :tigid zHk 001 9 ~ 0 :tigid zHM 01 |                                       | 9 ~ 0 :tigid zHk 001 9 ~ 0 :tigid zHM 01                                      |
| ------------------ | ---------------------------------------- | ------------------------------------- | ----------------------------------------------------------------------------- |
| egnar ycneuqerF    | 9 ~ 0 :tigid zH 001 9 ~ 0 :tigid zHk 01  | 9 ~ 0 :tigid zHM 1 1 ~ 0 :tigid zHG 1 | 9 ~ 0 :tigid zH 001 9 ~ 0 :tigid zHk 01 9 ~ 0 :tigid zHM 1 1 ~ 0 :tigid zHG 1 |
| 9 ~ 0 :tigid zH 01 | 9 ~ 0 :tigid zHk 1                       | 9 ~ 0 :tigid zH 01                    | 9 ~ 0 :tigid zHk 1                                                            |
|                    | 9 ~ 0 :tigid zH 1                        | 9 ~ 0 :tigid zH 1                     |                                                                               |
|                    | Lower edge                               |                                       | Higher edge                                                                   |
L Entry of 100 Hz less than digits are ignored.
q Selectable Frequency ranges
| Data | Frequency range (Hz)  |     |     |
| ---- | --------------------- | --- | --- |
| 01   |    144.000 ~  148.000 |     |     |
| 02   |   430.000 ~  450.000  |     |     |
| 03   |   1240.000 ~ 1300.000 |     |     |
w Selectable Edge number: 01=1, 02=2, 03=3
25

A7508-3EX-2
© 2019 Icom Inc. Oct. 2019 1-1-32 Kamiminami, Hirano-ku, Osaka 547-0003, Japan
