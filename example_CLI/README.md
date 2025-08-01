# NXP Application Code Hub
[<img src="https://mcuxpresso.nxp.com/static/icon/nxp-logo-color.svg" width="100"/>](https://www.nxp.com)

## P3T175XDP: I2C, I3C-Bus, Temperature Sensor with MCXN947 & MCXA153

The P3T1755 is a temperature-to-digital converter from -40 °C to +125 °C range. It uses an on-chip band gap
temperature sensor and A-to-D conversion technique with an overtemperature detection. The device contains a
number of configuration and data registers to store the device settings, such as device operation mode, and a
temperature register (Temp) to store the digital temp reading that can be communicated by a controller via the
2-wire serial I3C (up to 12.5 MHz) and I2C (up to 3.4 MHz) interface.

- The image below shows P3T175XDP Block diagram:

    [<img src="../images/block_diagram.png" width="300"/>](block_diagram.png)

 
**Boards**: FRDM-MCXN947 , FRDM-MXCA153 

**Categories**: Sensor

**Peripherals**: I2C, I3C

**Toolchains**: MCUXpresso IDE

## Table of Contents
1. [Software](#step1)
2. [Hardware](#step2)
3. [Setup](#step3)
4. [Hardware Configuration](#step4)
5. [Run P3T175XDP Demo Example](#step5)
6. [Release Notes](#step6)

## 1. Software<a name="step1"></a>
<!-- - [IoT Sensing SDK (ISSDK) v1.8](https://nxp.com/iot-sensing-sdk) offered as middleware in MCUXpresso SDK for supported platforms -->
- [MCUXpresso SDK v25.03.00 for FRDM-MCXN947](https://mcuxpresso.nxp.com/en/select)
- [MCUXpresso SDK v25.03.00 for FRDM-MCXA153](https://mcuxpresso.nxp.com/en/select)
- [MCUXpresso IDE v24.12.148](https://www.nxp.com/design/design-center/software/development-software/mcuxpresso-software-and-tools-/mcuxpresso-integrated-development-environment-ide:MCUXpresso-IDE)
<!-- - Git v2.39.0 -->

## 2. Hardware<a name="step2"></a>
- FRDM-MCXN947 MCU board
- FRDM-MCXA153 MCU board
- P3T175XDP-ARD 
- Personal Computer
- Mini/micro C USB cable
- Jumper Wires

## 3. Setup<a name="step3"></a>
### 3.1 Step 1: Download and Install required Software(s)
- Install MCUXpresso IDE v24.12.148
- Download and Install [MCUXpresso SDK vv25.03.00 for FRDM-MCXN947](https://mcuxpresso.nxp.com/en/builder?hw=FRDM-MCXN947).
- Download and Install [MCUXpresso SDK vv25.03.00 for FRDM-MCXA153](https://mcuxpresso.nxp.com/en/builder?hw=FRDM-MCXA153).
- Install Putty/Teraterm for UART.

### 3.2 Step 2: Clone the APP-CODE-HUB/dm-pct2075dp-ard-temperature-sensor
- Clone this repository to get the example projects.
- Change directory to cloned project folder:<br>
    cd *dm-p3t175xdp-i2c-13c-temperature-sensor-demo-app*

**Note:** If using Windows to clone the project, then please configure filename length limit using below command
 
**git config --system core.longpaths true**

### 3.3 Step 3: Build example projects
- Open MCUXpresso IDE and select a directory to create a workspace.
- Install MCXUpresso SDK v24.12.148 for FRDM-MCXN947/FRDM-MCXA153 (drag and drop SDK zip into "Installed SDK" view) into MCUXpresso IDE.
- Go to "Quickstart Panel" and click on "Import Project(s) from file system",
- Select "Project directory (unpacked)" and browse to the cloned project folder.
- Select example projects to open and run.
- Right click on project and select build to start building the project.

## 4. Hardware Configuration <a name="step4"></a>

**Hardware Configuration**
- **P3T175XDP :-**

  [<img src="../images/log14.jpg" width="500"/>](log14.jpg)

- Ensure that jumpers A0 and A1 are set to the 3-5 position and A2 to 1-3 position to configure the default device address to 0x4C. This address can be modified by the user according to the datasheet. Additionally, make sure the J3 jumper is shorted to enable the Over-Temperature LED. 

- P3T175XDP can be stacked over the boards MCXA153 and MCXN947.

- Hardware reworks need to be done in MCXN947 for I3C communication to occur. 
Shorting of 2-3 on SJ14 and SJ15 to enable I3C connection and Shorting of 1-2 (default) to enable I2C communication.

  [<img src="../images/log18.png" width="500"/>](log18.png)

## 5. Run P3T175XDP Demo Example<a name="step5"></a>

- User need to check COM port after connecting USB cable between Host PC and Target Board via device manager.

  [<img src="../images/device_manager.jpg" width="500"/>](device_manager.jpg)

- Open PUTTY/Teraterm application installed on Windows PC with Baudrate 115200 and assigned COM port as mentioned in above step.

  [<img src="../images/tera_term.png" width="500"/>](tera_term.png)

Note : By default I2C controller operates in Interrupt mode. For I2C controller to operate in EDMA mode, Define
RTE_I2C0_DMA_EN 1 in case of FRDM-MCXA153 and RTE_I2C2_DMA_EN 1 in RTE_Device.h file under the board directory in case of FRDM-MCXN947.

- After right-clicking on the project and selecting "Debug As", the demo application will launch in interactive mode. Once the demo runs successfully, the logs will be displayed in the termina

- The application starts by showing a main menu : 

  [<img src="../images/log15.png" width="500"/>](log15.png)

- User needs to select the working mode, On choosing I3C, user further need to enter dynamic address and can check device configurations.

  [<img src="../images/log17.png" width="500"/>](log17.png)

  [<img src="../images/log21.png" width="500"/>](log21.png)

- Then Main menu will look like this:

  [<img src="../images/Log1.png" width="500"/>](log1.png)

NOTE: Default Device conditions are given below:

  1. Device operational mode: **Normal** 
  2. Thermostat mode: **Comparator**
  3. Active polarity: **Low** 
  4. Fault Queue: **2**  
  5. Conversion Time: **55ms**

And it can also be adjusted according to user requirements by selecting Option #2.

- **Press #1 to read tempeature in Normal mode(Default).**

    - Current Temperature will be shown :

      [<img src="../images/log2.png" width="500"/>](log2.png)  

- **Test over temperature condtion in Comparator(default) mode**

  NOTE: For over temperature condition to occur, current temperature should be greater than T-high and T-low should always be less than T-high.

   - Select option #3 to set the T-High

      [<img src="../images/log3.png" width="500" height="200=0"/>](log3.png)

   - Select option #4 to set the T-low

      [<img src="../images/log4.png" width="500" height="200=0"/>](log4.png)

   - Red coloured prompt and over temperature shutdown LED will glow up as shown below!

      [<img src="../images/log20.png" width="700" height="200=0"/>](log20.png)
    
   - To Reset the Alert comparator mode, current temperature should be less than T-low and T-low should always be less than T-high, then LED will stop glowing and same above steps can be performed again to activate the comparator mode. 

    - NOTE: In I3C mode, IBI does not support in comparator mode, so no prompt will be triggered in case of comparator mode. 

- **Test Over temperature condition in Interrupt Mode**
    
    - Select option #2 to set Thermostat operational mode as Interrupt mode.

      [<img src="../images/log7.png" width="500"/>](log7.png)

      NOTE: For over temperature condition to occur, current temperature should be greater than T-high and T-low should always be less than T-high same as comparator mode.

   - To Reset the alert Interrupt mode, Reading any temperature be it current, T-high or T-low will work and alert LED will stop glowing. 
    
      [<img src="../images/log8.png" width="500"/>](LOG8.png)

    - To again activate the Alert Interrupt mode, Current Temperature should be less than T-low and T-low should always be less than T-high. The alert interrupt operation would be continued in this sequence: T-low trip, Reset, T-high trip, Reset, T-low trip, Reset, T-high trip, Reset, etc. 

- **Enter #2 to change the device operational mode to Shutdown mode** 

    - Select #1 to set the shutdown mode. 

      [<img src="../images/log12.png" width="500"/>](log12.png)

    NOTE: Now, device will hold the last temperature value and no further temperature conversions will take place.

    - User can trigger One-shot mode in shutdown mode to get current temperature value and after that device will again go into shutdown mode. 

      [<img src="../images/log19.png" width="500"/>](log19.png)


- **Press #5 for software reset**

    - This will reset your board to default settings and show a message " Device Reset successfull !!!".

      [<img src="../images/log10.png" width="500"/>](log10.png)

**Press #6 to Exit the Application.**

[<img src="../images/log13.png" width="500"/>](log13.png)


#### Project Metadata
<!----- Boards ----->
[![Board badge](https://img.shields.io/badge/Board-FRDM&ndash;MCXN947-blue)](https://github.com/search?q=org%3Anxp-appcodehub+FRDM-MCXN947+in%3Areadme&type=Repositories) [![Board badge](https://img.shields.io/badge/Board-FRDM&ndash;MCXA153-blue)](https://github.com/search?q=org%3Anxp-appcodehub+FRDM-MCXA153+in%3Areadme&type=Repositories)

<!----- Categories ----->
[![Category badge](https://img.shields.io/badge/Category-SENSOR-yellowgreen)](https://mcuxpresso.nxp.com/appcodehub?category=sensor)

<!----- Peripherals ----->
[![Peripheral badge](https://img.shields.io/badge/Peripheral-I2C-yellow)](https://mcuxpresso.nxp.com/appcodehub?peripheral=i2c)
[![Peripheral badge](https://img.shields.io/badge/Peripheral-I3C-yellow)](https://mcuxpresso.nxp.com/appcodehub?peripheral=i3c)

<!----- Toolchains ----->
[![Toolchain badge](https://img.shields.io/badge/Toolchain-MCUXPRESSO%20IDE-orange)](https://github.com/search?q=org%3Anxp-appcodehub+mcux+in%3Areadme&type=Repositories)

Questions regarding the content/correctness of this example can be entered as Issues within this GitHub repository.

>**Warning**: For more general technical questions regarding NXP Microcontrollers and the difference in expected funcionality, enter your questions on the [NXP Community Forum](https://community.nxp.com/)

[![Follow us on Youtube](https://img.shields.io/badge/Youtube-Follow%20us%20on%20Youtube-red.svg)](https://www.youtube.com/@NXP_Semiconductors)
[![Follow us on LinkedIn](https://img.shields.io/badge/LinkedIn-Follow%20us%20on%20LinkedIn-blue.svg)](https://www.linkedin.com/company/nxp-semiconductors)
[![Follow us on Facebook](https://img.shields.io/badge/Facebook-Follow%20us%20on%20Facebook-blue.svg)](https://www.facebook.com/nxpsemi/)
[![Follow us on Twitter](https://img.shields.io/badge/Twitter-Follow%20us%20on%20Twitter-white.svg)](https://twitter.com/NXP)

## 6. Release Notes<a name="step6"></a>
| Version | Description / Update                           | Date                        |
|:-------:|------------------------------------------------|----------------------------:|
 1.0     |  Initial release on Application Code Hub      | June 30<sup>th</sup> 2025 |  


