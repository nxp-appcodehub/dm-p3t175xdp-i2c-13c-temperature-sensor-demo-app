# NXP Application Code Hub
[<img src="https://mcuxpresso.nxp.com/static/icon/nxp-logo-color.svg" width="100"/>](https://www.nxp.com)

## P3T175XDP: I2C, I3C-Bus, Temperature Sensor with MCXN947 & MCXA153

The P3T1755 is a temperature-to-digital converter from -40 °C to +125 °C range. It uses an on-chip band gap
temperature sensor and A-to-D conversion technique with an overtemperature detection. The device contains a
number of configuration and data registers to store the device settings, such as device operation mode, and a
temperature register (Temp) to store the digital temp reading that can be communicated by a controller via the
2-wire serial I3C (up to 12.5 MHz) and I2C (up to 3.4 MHz) interface.

- The image below shows P3T175XDP Block diagram:

    [<img src="./images/block_diagram.png" width="300"/>](block_diagram.png)

 
**Boards**: FRDM-MCXN947 , FRDM-MXCA153 

**Categories**: Sensor

**Peripherals**: I2C, I3C

**Toolchains**: MCUXpresso IDE

## Table of Contents
1. [Software](#step1)
2. [Hardware](#step2)
3. [Appication examples](#step3)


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

## 3. Applications Examples <a name="step3"></a>
Below are the links for CLI applications README and GUI applications README containing all the steps required to execute the applications:

### 3.1 Command line interface <a name="command-line-interface"></a>

For CMSIS based command line applications, documentation and steps refer README_CLI.md

- [CLI README (CMSIS)](./example_CLI/README.md)


### 3.2 Graphical user interface <a name="graphical-user-interface"></a>

For CMSIS based GUI applications, documentation and steps refer README_GUI_CMSIS.md

- [GUI README (CMSIS)](./example_GUI/README_GUI.md)

## 4. FAQs<a name="step5"></a>
*No FAQs have been identified for this project.*

## 5. Support<a name="step6"></a>
*Provide URLs for help here.*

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
 1.0     |  Initial release on Application Code Hub for both CLI and GUI      | July 30<sup>th</sup> 2025 |  



