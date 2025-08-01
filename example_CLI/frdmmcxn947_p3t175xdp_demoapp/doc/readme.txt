Hardware requirements
===================
- Mini/micro C USB cable
- FRDM-MCXN947 board
- P3T175XDP board (https://www.nxp.com/part/P3T175XDP#/)
- Personal Computer
- jumper wires

Board settings
============
P3T175XDP			MCXN947- Baseboard
		
J5-  9-SDA			J2- 18-A 12C SDA
						   B I3C SDA
J5 - 10- SCL		J2- 20-A I2C SCL
						   B I3C SCL
J5- 2- ALERT		J2- 4 B
J4- 4- 3V3			J3- 8- 3V3
J4- 6- GND			J3-12- GND

Make sure that the J7, J8 jumper is placed 2-3 position and J9 at 1-2 to set the default device address as "0x4c". User can modify the same as per datasheet. 
Also, make sure to short J3 jumper to enable the over temperature shutdown LED.

Hardware reworks need to be done in MCXN947 for I3C communication to occur. 
Shorting of 2-3 on SJ14 and SJ15 to enable I3C connection and Shorting of 1-2 (default) to enable I2C communication.

Prepare the Demo
===============
1.  Connect a USB cable between the host PC and the OpenSDA USB port on the target board.
2.  Open a serial terminal with the following settings:
    - 115200 baud rate
    - 8 data bits
    - No parity
    - One stop bit
    - No flow control
3.  Download the program to the target board.
4.  Either press the reset button on your board or launch the debugger in your IDE to begin running the demo.

Running the demo
Note : By default I2C controller operates in Interrupt mode. For I2C controller to operate in EDMA mode, Define
RTE_I2C0_DMA_EN 1 in case of FRDM-MCXA153 and RTE_I2C2_DMA_EN 1 in RTE_Device.h file under the board directory in case of FRDM-MCXN947

===============
When the demo runs successfully, you can see the logs printed on the terminal. 

LOGS:
===============
P3T175XDP Temperature sensor: Applications Example

LOGS:
=============
*********** Main Menu ***************

Select Communication Interface
**************************
1.  I2C Mode
2.  I3C Mode

Select the working mode

on choosing I3C, following option will be there

2
In I3C mode, Dynamic address need to be entered

Enter a hexadecimal value(eg. 15, 20 etc.)
 :- 40
New Dynamic Address: 0x40

 I3C Temperature Sensor Initialization completed

 can see the BCR, DCR and PID of the temperature sensor, after exiting, following main menu will be there
Main Menu
**************************

 1.  Read Temperature

 2.  Set Device Configuration

 3.  Set/Get T-High

 4.  Set/Get T-Low

 5.  Software Reset

 6.  Exit

 Enter your choice ->
 ==============================

NOTE: Default Device conditions are given below and can be modified as per user needs using option #2.

Device operational mode: Normal
OS mode: Comparator
Active polarity: Low
Fault Queue: 2
conversion time: 55ms

Press #1 to read tempeature in Normal mode(Default).

Current Temperature will be shown :
Current Temperature(in degree celsius) = 24.500

LOGS:
===============

2) Test over temperature condtion in Comparator(default) mode

  NOTE: For over temperature condition to occur, current temperature should be greater than T-high and T-low should always be less than T-high.
Select option #3 to set the T-High
LOGS:
==============
Enter your choice -> 3
 Set/Get high temperature

 1. Get T-High

 2. Set T-High

 3. Exit

 Enter your choice -> 2

Enter T-High value in degree Celsius between -40 to 125 (default 80)
Set T-High (in degree celsius) = 20.0
**************************
==============
Select option #4 to set the T-low
LOGS:
==============
 Enter your choice -> 4
 Set/Get T-low

 1. Get T-low

 2. Set T-low

 3. Exit

 Enter your choice -> 2

Enter T-low value in  Celsius between -40 to 125 (default 75)
Set T-low (in degree celsius) = 22.0
**************************
==============

Red coloured prompt as shown above and over temperature shutdown LED will glow up
LOGS:
==============
 Alert Output Triggered... Please reset as per the chosen OS mode!  (In I2C mode)
->
==============
To Reset the Alert comparator mode, current temperature should be less than T-low and T-low should always
 be less than T-high, then LED will stop glowing and same above steps can be performed again to activate the comparator mode.

NOTE: In I3C mode, IBI does not support in comparator mode, so no prompt will be triggered in case of comparator mode. 
==============

3) Test Over temperature condition in Interrupt Mode

Select option #2 to set alert operational mode as Interrupt mode.
LOGS:
==============
Enter your choice -> 2
Select any option to set device configurations

 1. Set Device Operation Mode

 2. Set Thermostat Mode

 3. Set Polarity

 4. Set Fault Queue

 5. Set Conversion Time

 6. Trigger One shot mode

 7. Exit

 Enter your choice ->

 Enter your choice -> 2
Currently in Comparator mode

Press 0 to set Comparator mode

Press 1 to set Interrupt mode
-> 1
Currently in Interrupt mode
**************************
==============
NOTE: For over temperature condition to occur, current temperature should be greater than T-high and T-low should always be less than T-high same as comparator mode.

To Reset the alert Interrupt mode, Reading any temperature be it current, T-high or T-low will work and alert LED will stop glowing.

To again activate the Alert Interrupt mode, Current Temperature should be less than T-low and T-low should always be less than T-high. The alert interrupt operation would 
be continued in this sequence: T-low trip, Reset, T-high trip, Reset, T-low trip, Reset, T-high trip, Reset, etc.
==============

4) Enter #2 to change the device operational mode to Shutdown mode

Select #1 to set the shutdown mode.
LOGS:
==============
 Enter your choice -> 2
 Select any option to set device configurations

 1. Set Device Operation Mode

 2. Set Thermostat Mode

 3. Set Polarity

 4. Set Fault Queue

 5. Set Conversion Time

 6. Trigger One shot mode

 7. Exit

 Enter your choice ->

 Enter your choice -> 1
Currently in Normal mode

Press 0 to set Normal mode

Press 1 to set Shutdown mode
-> 1
Currently in Shutdown mode

ser can trigger One-shot mode in shutdown mode to get current temperature value and after that device will again go into shutdown mode. 
==============

5) If user press 5, then user can reset the P3T175XDP board.
LOGS:
==============
 Device Reset Successful !!!

Press Enter to goto Main Menu
==============

6) If user press 6, then user can exit the CLI application.
LOGS:
==============
See you again, BYE!!!!!
==============
