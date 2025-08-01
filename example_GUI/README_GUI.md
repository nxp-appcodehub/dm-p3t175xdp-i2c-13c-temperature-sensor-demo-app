# NXP Application Code Hub
[<img src="https://mcuxpresso.nxp.com/static/icon/nxp-logo-color.svg" width="100"/>](https://www.nxp.com)

## GUI for P3T175XDP: I2C and I3C-Bus based Temperature Sensor 

## Table of Contents
1. [Software](#step1)
2. [Hardware](#step2)
3. [Setup](#step3)
4. [Run Example Projects](#step4)
5. [Run P3T175XDP Demo Example](#step5)

## 1. Software<a name="step1"></a>
<!-- - [IoT Sensing SDK (ISSDK) v1.8](https://nxp.com/iot-sensing-sdk) offered as middleware in MCUXpresso SDK for supported platforms -->
- [MCUXpresso SDK v25.03.00 for FRDM-MCXN947](https://mcuxpresso.nxp.com/en/select)
- [MCUXpresso SDK v25.03.00 for FRDM-MCXA153](https://mcuxpresso.nxp.com/en/select)
- [MCUXpresso IDE v24.12.0](https://www.nxp.com/design/design-center/software/development-software/mcuxpresso-software-and-tools-/mcuxpresso-integrated-development-environment-ide:MCUXpresso-IDE)
<!-- - Git v2.39.0 -->

## 2. Hardware<a name="step2"></a>
- FRDM-MCXN947 MCU board
- FRDM-MCXA153 MCU board
- [P3T175XDP-ARD] 
- Personal Computer
- Mini/micro C USB cable
- Jumper Wires

## 3. Setup<a name="step3"></a>
### 3.1 Step 1: Download and Install required Software(s)
- Install MCUXpresso IDE 24.12.0
- Download and Install [MCUXpresso SDK v25.03.00 for FRDM-MCXN947](https://mcuxpresso.nxp.com/en/builder?hw=FRDM-MCXN947).
- Download and Install [MCUXpresso SDKv25.03.00 for FRDM-MCXA153](https://mcuxpresso.nxp.com/en/builder?hw=FRDM-MCXA153).
- Install Putty/Teraterm for UART.

### 3.2 Step 2: Clone the APP-CODE-HUB/dm-pct2075dp-ard-temperature-sensor
- Clone this repository to get the example projects.
- Change directory to cloned project folder:<br>
    cd *dm-p3t175xdp-i2c-13c-temperature-sensor-demo-app*

**Note:** If using Windows to clone the project, then please configure filename length limit using below command
 
**git config --system core.longpaths true**

### 3.3 Step 3: Build example projects
- Open MCUXpresso IDE and select a directory to create a workspace.
- Install MCXUpresso SDK 25.03.00 for FRDM-MCXN947/FRDM-MCXA153 (drag and drop SDK zip into "Installed SDK" view) into MCUXpresso IDE.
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

- Open GUI application installed on Windows PC and assign COM port and select the sensor from the dropdown as mentioned.

  [<img src="../images/log22.png" width="500"/>](log22.png)

Note : By default I2C controller operates in Interrupt mode. For I2C controller to operate in EDMA mode, Define
RTE_I2C0_DMA_EN 1 in RTE_Device.h file under the board directory in case of FRDM-MCXA153 and FRDM-MCXN947.

- After that "Device Setting tab" will show up as per selected sensor with default configurations.

  [<img src="../images/log23.png" width="500"/>](log23.png)

- Press "Set" and then "connect" button to test the GUI in I2C comparator mode (Default Configs). 

  [<img src="../images/log24.png" width="500"/>](log24.png)

- Select "Temperature + Alert" tab to Read/Write temperature and alert conditions.

  - Select Read button to get current Temperature.

    [<img src="../images/log25.png" width="500"/>](log25.png)

- Set Alert conditions in comparater mode(t-high and t-low to be less than current temp), then "Temperature Alert" and Interrupt LED will turn red. 

  [<img src="../images/log26.png" width="500"/>](log26.png)

- To clear Alert in comparater mode, Set valid Temperature thresholds and select "Clear Alert", then "Temperature Alert" and Interrupt LED will turn Grey. 

- NOTE: To clear Alert in interrupt Mode, only "Clear Alert" button click would work. No need to set the thresholds explicitly as per Interrupt mode functionality. 

  [<img src="../images/log27.png" width="500"/>](log27.png)

- In "Device Setting" Tab, we can change the communication interface to "I3C", and then need to set Valid Dynamic Address. After that, Enter "Set" Button. (First Disconnect and then "connect" button again)

- In case of I3C, same Temperture read/write and IBI LED can be tested like I2C. IBI is not supported in comparater mode as per P3T175XDP Datasheet.

  [<img src="../images/log28.png" width="500"/>](log28.png)

- This Software "Reset" button is enough to reset both software and hardware in case of I2C mode but for I3C, Hard Reset should be followed by Soft "Reset" button.

  [<img src="../images/log29.png" width="500"/>](log29.png)




  





