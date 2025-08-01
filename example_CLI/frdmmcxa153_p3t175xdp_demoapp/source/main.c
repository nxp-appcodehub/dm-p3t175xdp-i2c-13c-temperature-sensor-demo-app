/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/*  Standard C Included Files */
#include <string.h>
#include "board.h"
#include "pin_mux.h"
#include "clock_config.h"
#include "board.h"
#include "RTE_Device.h"
#include "stdio.h"
#include "frdmmcxa153.h"
#include "systick_utils.h"
#include "hardware_init.h"

/*  SDK Included Files */
#include "fsl_debug_console_cmsis.h"
#include "fsl_i3c.h"
#include "app.h"
#include "issdk_hal.h"
#include "gpio_driver.h"

#include "p3t175xdp_i2c_drv.h"
#include "p3t175xdp_i3c_drv.h"

#include "Driver_I2C.h"
#include "Driver_GPIO.h"
#include "Driver_I3C.h"
float temperature = 0;

ARM_DRIVER_I2C *I2Cdrv = &I2C_S_DRIVER;
ARM_DRIVER_I3C *I3Cdrv = &I3C_S_DRIVER;

GENERIC_DRIVER_GPIO *pGpioDriver = &Driver_GPIO_KSDK;

P3T175XDP_i2c_sensorhandle_t P3T175XDP_I2Cdriver;
P3T175XDP_i2c_sensorhandle_t P3T175XDP_SoftwareReset;
P3T175XDP_i3c_sensorhandle_t P3T175XDP_I3Cdriver;

enum FaultQueue faultQueueBuffer;
enum TempOperationalMode  TempModeBuffer;
enum ThermostatMode OsModeBuffer;
enum Polarity ePolarity;
enum ConversionTime ConversionTimeBuffer;
enum TempOsMode OSmode;
volatile bool gP3T175XDPIntFlag = false;
bool is_I3C = false;

registerwritelist_t struct_Software_Reset[] = {{.writeTo = DUMMY_OFFSET , .value = SENSOR_RESET_COMMAND , .mask = MASK_DISABLE}, __END_WRITE_DATA__};
//-----------------------------------------------------------------------
// Functions
//-----------------------------------------------------------------------

void P3T175XDP_INT_ISR(void)
{
	P3T175XDP_ISRhandler();
	PRINTF("\r\n \033[1;31m Alert Output Triggered... Please reset as per the chosen working mode!\033[0m\r\n");
	PRINTF("-> ");
}

int32_t SetTMmode(){

	uint32_t OSmode;

	if(is_I3C)
		P3T175XDP_I3C_GetThermostatMode(&P3T175XDP_I3Cdriver, &OsModeBuffer);
	else
		P3T175XDP_I2C_GetThermostatMode(&P3T175XDP_I2Cdriver, &OsModeBuffer);

		switch(OsModeBuffer)
		{
		case P3T175XDP_TS_COMP:
			PRINTF("\r\n\033[1;33mCurrently in Comparator mode\033[0m\r\n");
			break;
		case P3T175XDP_TS_INT:
			PRINTF("\r\n\033[1;33mCurrently in Interrupt mode\033[0m\r\n");
			break;
		default:
			PRINTF("\r\nError in getting OS mode\r\n");
		}

		PRINTF("\r\nPress 0 to set Comparator mode\r\n");
		PRINTF("\r\nPress 1 to set Interrupt mode\r\n");
		PRINTF("-> ");
		SCANF("%u", &OSmode);
		if (OSmode >= 0 || OSmode <= 1)
		{
			if(is_I3C)
				P3T175XDP_I3C_SetThermostatMode(&P3T175XDP_I3Cdriver, OSmode);
			else
				P3T175XDP_I2C_SetThermostatMode(&P3T175XDP_I2Cdriver, OSmode);

			if(is_I3C)
				P3T175XDP_I3C_GetThermostatMode(&P3T175XDP_I3Cdriver, &OsModeBuffer);
			else
				P3T175XDP_I2C_GetThermostatMode(&P3T175XDP_I2Cdriver, &OsModeBuffer);

			switch(OsModeBuffer)
			{
			case P3T175XDP_TS_COMP:
				PRINTF("\r\n\033[1;33mCurrently in Comparator mode\033[0m\r\n");
				break;
			case P3T175XDP_TS_INT:
				PRINTF("\r\n\033[1;33mCurrently in Interrupt mode\033[0m\r\n");
				break;
			default:
				PRINTF("\r\nError in getting OS mode\r\n");
			}
		}
		else
			PRINTF("Invalid Input, try next time\r\n");

		return 0;
}

int32_t SetTempMode(){

	uint32_t Tempmode;

	if(is_I3C){
		P3T175XDP_I3C_GetTempOperationalMode(&P3T175XDP_I3Cdriver, &TempModeBuffer);
	}else{
		P3T175XDP_I2C_GetTempOperationalMode(&P3T175XDP_I2Cdriver, &TempModeBuffer);
	}

		switch(TempModeBuffer)
		{
		case P3T175XDP_NORMAL_MODE:
			PRINTF("\r\n\033[1;33mCurrently in Normal mode\033[0m\r\n");
			break;
		case P3T175XDP_SHUTDOWN_MODE:
			PRINTF("\r\n\033[1;33mCurrently in Shutdown mode\033[0m\r\n");
			break;
		default:
			PRINTF("\r\nError in getting Temp mode\r\n");
		}

		PRINTF("\r\nPress 0 to set Normal mode\r\n");
		PRINTF("\r\nPress 1 to set Shutdown mode\r\n");
		PRINTF("-> ");

		SCANF("%d", &Tempmode);
		if (Tempmode == 0 || Tempmode == 1)
		{
			if(is_I3C){
				P3T175XDP_I3C_SetTempOperationalMode(&P3T175XDP_I3Cdriver, Tempmode);
			}else
				P3T175XDP_I2C_SetTempOperationalMode(&P3T175XDP_I2Cdriver, Tempmode);

			if(is_I3C){
				P3T175XDP_I3C_GetTempOperationalMode(&P3T175XDP_I3Cdriver, &TempModeBuffer);
			}else{
				P3T175XDP_I2C_GetTempOperationalMode(&P3T175XDP_I2Cdriver, &TempModeBuffer);
			}

			switch(TempModeBuffer)
			{
			case P3T175XDP_NORMAL_MODE:
				PRINTF("\r\n\033[1;33mCurrently in Normal mode\033[0m\r\n");
				break;
			case P3T175XDP_SHUTDOWN_MODE:
				PRINTF("\r\n\033[1;33mCurrently in Shutdown mode\033[0m\r\n");
				break;
			default:
				PRINTF("\r\nError in getting Temp mode\r\n");
			}
		}
		else
			PRINTF("Invalid Input, try next time\r\n");

		return 0;
}

int32_t SetTlow(){

	float ftemp, fTempThys;
	uint32_t status, option;
	uint32_t check =1;

	do{
		PRINTF("\r\n\033[1;32m Set/Get T-Low \033[0m\r\n");

		PRINTF("\r\n 1. Get T-Low\r\n");
		PRINTF("\r\n 2. Set T-Low\r\n");
		PRINTF("\r\n 3. Exit\r\n");
		PRINTF("\r\n Enter your choice -> ");

		SCANF("%u", &option);
		if(option < 1 || option >3){
			PRINTF("\r\n Invalid Input \r\n");
			return -1;
		}

		switch(option){

		case 1: //Get T-low
			if(is_I3C)
				P3T175XDP_I3C_GetTlow(&P3T175XDP_I3Cdriver, &ftemp);
			else
				P3T175XDP_I2C_GetTlow(&P3T175XDP_I2Cdriver, &ftemp);

			PRINTF("\r\n\033[1;33mCurrent T-low (in degree celsius) = %.4f\033[0m\r\n", ftemp);
			break;

		case 2: //Set T-low

			PRINTF("\r\n\r\nEnter T-low value in  Celsius between -40 to 125 (default 75)\r\n->");
			SCANF("%f", &ftemp);

			if(is_I3C)
				P3T175XDP_I3C_GetTHigh(&P3T175XDP_I3Cdriver, &fTempThys);
			else
				P3T175XDP_I2C_GetTHigh(&P3T175XDP_I2Cdriver, &fTempThys);

			if (ftemp > fTempThys)
			{
				PRINTF("\r\nT-low should be less than T-high\r\n");
				return -1;

			}

			if (ftemp < P3T175XDP_TEMP_MIN_VALUE || ftemp > P3T175XDP_TEMP_MAX_VALUE)
			{
				PRINTF("\r\nOut of range value!\r\n");
				return -1;
			}

			if(is_I3C)
				status = P3T175XDP_I3C_SetTlow(&P3T175XDP_I3Cdriver, ftemp);
			else
				status = P3T175XDP_I2C_SetTlow(&P3T175XDP_I2Cdriver, ftemp);

			if (SENSOR_ERROR_NONE != status)
			{
				PRINTF("\r\n Error in getting low temperature.\r\n");
				return -1;
			}

			if(is_I3C)
				P3T175XDP_I3C_GetTlow(&P3T175XDP_I3Cdriver, &ftemp);
			else
				P3T175XDP_I2C_GetTlow(&P3T175XDP_I2Cdriver, &ftemp);

			if(ftemp < 0.0)
				PRINTF("\033[1;33mSet T-low (in degree celsius) = -%.4f\033[0m\r\n", ftemp);
			else
				PRINTF("\033[1;33mSet T-low (in degree celsius) = %.4f\033[0m\r\n", ftemp);

			break;

		 case 3: //exit
			 check = 0;
			 PRINTF("\r\n\033[1;31m EXIT!\033[0m \r\n");
			 break;
		}
		}while(check);

	return 0;
}

int32_t SetThigh(){

	float ftemp, fTempTOS;
	uint32_t status, option;
	uint32_t check = 1;

	do{
		PRINTF("\r\n \033[1;32mSet/Get High temperature\033[0m \r\n");

		PRINTF("\r\n 1. Get T-High\r\n");
		PRINTF("\r\n 2. Set T-High\r\n");
		PRINTF("\r\n 3. Exit\r\n");
		PRINTF("\r\n Enter your choice -> ");

		SCANF("%u", &option);
		if(option < 1 || option >3){
			PRINTF("\r\n Invalid Input \r\n");
			return -1;
		}

		switch(option){

		case 1: //Get T-Hys

			if(is_I3C)
				P3T175XDP_I3C_GetTHigh(&P3T175XDP_I3Cdriver, &ftemp);
			else
				P3T175XDP_I2C_GetTHigh(&P3T175XDP_I2Cdriver, &ftemp);

			PRINTF("\r\n\033[1;33mCurrent T-High (in degree celsius) = %.4f \033[0m\r\n", ftemp);
			break;

		case 2: //Set T-Hys

			PRINTF("\r\n\r\nEnter T-High value in degree Celsius between -40 to 125 (default 80)\r\n->");

			SCANF("%f", &ftemp);

			if(is_I3C)
				P3T175XDP_I3C_GetTlow(&P3T175XDP_I3Cdriver, &fTempTOS);
			else
				P3T175XDP_I2C_GetTlow(&P3T175XDP_I2Cdriver, &fTempTOS);

			if (ftemp < fTempTOS)
			{
				PRINTF("\r\nT-High should be more than T-low\r\n");
				return -1;

			}
			if (ftemp < P3T175XDP_TEMP_MIN_VALUE || ftemp > P3T175XDP_TEMP_MAX_VALUE)
			{
				PRINTF("\r\nOut of range value!\r\n");
				return -1;

			}

			if(is_I3C)
				status = P3T175XDP_I3C_SetTHigh(&P3T175XDP_I3Cdriver, ftemp);
			else
				status = P3T175XDP_I2C_SetTHigh(&P3T175XDP_I2Cdriver, ftemp);

			if (SENSOR_ERROR_NONE != status)
			{
				PRINTF("\r\n Error in getting T-High temperature.\r\n");
				return -1;
			}

			if(is_I3C)
				P3T175XDP_I3C_GetTHigh(&P3T175XDP_I3Cdriver, &ftemp);
			else
				P3T175XDP_I2C_GetTHigh(&P3T175XDP_I2Cdriver, &ftemp);

			if(ftemp < 0.0)
				PRINTF("\033[1;33mSet T-High (in degree celsius) = -%.4f\033[0m\r\n", ftemp);
			else
				PRINTF("\033[1;33mSet T-High (in degree celsius) = %.4f\033[0m\r\n", ftemp);

			break;

		 case 3: //exit
			 check = 0;
			 PRINTF("\r\n\033[1;31m EXIT!\033[0m \r\n");
			 break;
		}
	}while(check);

	return 0;
}

static int32_t SetPol()
{
	uint32_t pol;

	if(is_I3C)
		P3T175XDP_I3C_GetPolarity(&P3T175XDP_I3Cdriver, &ePolarity);
	else
		P3T175XDP_I2C_GetPolarity(&P3T175XDP_I2Cdriver, &ePolarity);

	switch(ePolarity)
	{
	case P3T175XDP_POL_ACTIVE_LOW:
		PRINTF("\r\n \033[1;33mOS output is active low\033[0m\r\n");
		break;
	case P3T175XDP_POL_ACTIVE_HIGH:
		PRINTF("\r\n\033[1;33mOS output is active high\033[0m\r\n");
		break;
	default:
		PRINTF("\r\nError in getting Polarity value\r\n");
	}

	PRINTF("\r\nPress 0 to Active Low Polarity\r\n");
	PRINTF("\r\nPress 1 to Active High Polarity\r\n");
	PRINTF("-> ");
	SCANF("%u", &pol);

	if (pol >= 0 || pol <= 1)
	{
		if(is_I3C)
			P3T175XDP_I3C_SetPolarity(&P3T175XDP_I3Cdriver, pol);
		else
			P3T175XDP_I2C_SetPolarity(&P3T175XDP_I2Cdriver, pol);

		if(is_I3C)
			P3T175XDP_I3C_GetPolarity(&P3T175XDP_I3Cdriver,  &ePolarity);
		else
			P3T175XDP_I2C_GetPolarity(&P3T175XDP_I2Cdriver,  &ePolarity);

		switch(ePolarity)
		{
		case P3T175XDP_POL_ACTIVE_LOW:
			PRINTF("\r\n\033[1;33m OS output is active low\033[0m\r\n");
			break;
		case P3T175XDP_POL_ACTIVE_HIGH:
			PRINTF("\r\n\033[1;33mOS output is active high\033[0m\r\n");
			break;
		default:
			PRINTF("\r\nError in getting Polarity value\r\n");
		}
	}
	else
		PRINTF("Invalid Input, try next time\r\n");

	return 0;
}

static int32_t SetFQ()
{
	uint32_t fq;

	if(is_I3C)
		P3T175XDP_I3C_GetFaultQueue(&P3T175XDP_I3Cdriver, &faultQueueBuffer);
	else
		P3T175XDP_I2C_GetFaultQueue(&P3T175XDP_I2Cdriver, &faultQueueBuffer);

	switch(faultQueueBuffer)
	{
	case P3T175XDP_FQ_1:
		PRINTF("\r\n\033[1;33mCurrent FQ = 1\033[0m\r\n");
		break;
	case P3T175XDP_FQ_2:
		PRINTF("\r\n\033[1;33mCurrent FQ = 2\033[0m\r\n");
		break;
	case P3T175XDP_FQ_4:
		PRINTF("\r\n\033[1;33mCurrent FQ = 4\033[0m\r\n");
		break;
	case P3T175XDP_FQ_6:
		PRINTF("\r\n\033[1;33mCurrent FQ = 6\033[0m\r\n");
		break;
	default:
		PRINTF("\r\nError in getting fault queue\r\n");
	}

	PRINTF("\r\nPress 0 to set 1 fault queue value\r\n");
	PRINTF("\r\nPress 1 to set 2 fault queue Value\r\n");
	PRINTF("\r\nPress 2 to set 4 fault queue Value\r\n");
	PRINTF("\r\nPress 3 to set 6 fault queue Value\r\n");
	PRINTF("-> ");
	SCANF("%u", &fq);

	if (fq >= 0 || fq<= 3)
	{
		if(is_I3C)
			P3T175XDP_I3C_SetFaultQueue(&P3T175XDP_I3Cdriver, fq);
		else
			P3T175XDP_I2C_SetFaultQueue(&P3T175XDP_I2Cdriver, fq);

		if(is_I3C)
			P3T175XDP_I3C_GetFaultQueue(&P3T175XDP_I3Cdriver, &faultQueueBuffer);
		else
			P3T175XDP_I2C_GetFaultQueue(&P3T175XDP_I2Cdriver, &faultQueueBuffer);

		switch(faultQueueBuffer)
		{
		case P3T175XDP_FQ_1:
			PRINTF("\r\n\033[1;33mSet FQ = 1\033[0m\r\n");
			break;
		case P3T175XDP_FQ_2:
			PRINTF("\r\n\033[1;33mSet FQ = 2\033[0m\r\n");
			break;
		case P3T175XDP_FQ_4:
			PRINTF("\r\n\033[1;33mSet FQ = 4\033[0m\r\n");
			break;
		case P3T175XDP_FQ_6:
			PRINTF("\r\n\033[1;33mSet FQ = 6\033[0m\r\n");
			break;
		default:
			PRINTF("Error in Setting fault queue\r\n");
		}

	}
	else
		PRINTF("Invalid Input, try next time\r\n");

	return 0;
}

static int32_t SetCT(){

	uint32_t status;
	int option;
	uint32_t CT;

	if(is_I3C)
		P3T175XDP_I3C_GetConversionTime(&P3T175XDP_I3Cdriver, &ConversionTimeBuffer);
	else
		P3T175XDP_I2C_GetConversionTime(&P3T175XDP_I2Cdriver, &ConversionTimeBuffer);

	switch(ConversionTimeBuffer)
	{
	case P3T175XDP_CT_27_5:
		PRINTF("\r\n\033[1;33mCurrent CT = 27.5ms\033[0m\r\n");
		break;
	case P3T175XDP_CT_55:
		PRINTF("\r\n\033[1;33mCurrent CT = 55ms\033[0m\r\n");
		break;
	case P3T175XDP_CT_110:
		PRINTF("\r\n\033[1;33mCurrent CT = 110ms\033[0m\r\n");
		break;
	case P3T175XDP_CT_220:
		PRINTF("\r\n\033[1;33mCurrent CT = 220ms\033[0m\r\n");
		break;
	default:
		PRINTF("\r\nError in getting conversion time\r\n");
	}

	PRINTF("\r\nPress 0 to set 27.5 ms conversion time \r\n");
	PRINTF("\r\nPress 1 to set 55 ms conversion time\r\n");
	PRINTF("\r\nPress 2 to set 110 ms conversion time\r\n");
	PRINTF("\r\nPress 3 to set 220 ms conversion time\r\n");
	PRINTF("-> ");
	SCANF("%u", &CT);

	if (CT >= 0 || CT<= 3)
	{
		if(is_I3C)
			P3T175XDP_I3C_SetConversionTime(&P3T175XDP_I3Cdriver, CT);
		else
			P3T175XDP_I2C_SetConversionTime(&P3T175XDP_I2Cdriver, CT);

		if(is_I3C)
			P3T175XDP_I3C_GetConversionTime(&P3T175XDP_I3Cdriver, &ConversionTimeBuffer);
		else
			P3T175XDP_I2C_GetConversionTime(&P3T175XDP_I2Cdriver, &ConversionTimeBuffer);

		switch(ConversionTimeBuffer)
		{
		case P3T175XDP_CT_27_5:
			PRINTF("\r\n\033[1;33m Set CT = 27.5 ms\033[0m\r\n");
			break;
		case P3T175XDP_CT_55:
			PRINTF("\r\n\033[1;33m Set CT = 55 ms\033[0m\r\n");
			break;
		case P3T175XDP_CT_110:
			PRINTF("\r\n\033[1;33m Set CT = 110 ms\033[0m\r\n");
			break;
		case P3T175XDP_CT_220:
			PRINTF("\r\n\033[1;33m Set CT = 220 ms\033[0m\r\n");
			break;
		default:
			PRINTF("Error in Setting Conversion Time\r\n");
		}
	}
	else
		PRINTF("Invalid Input, try next time\r\n");

	return 0;
}

static int32_t SetOSmode(){

	uint32_t OS;

	PRINTF("\r\n\033[1;33m Impact of One shot mode can be seen in Shutdown Mode!\033[0m\r\n");

	PRINTF("\r\n Enter '1' to Trigger one shot mode\r\n");
	PRINTF("-> ");
	SCANF("%u", &OS);

	if(is_I3C){
		P3T175XDP_I3C_SetOneShotMode(&P3T175XDP_I3Cdriver, OS);
		P3T175XDP_I3C_GetOneShotMode(&P3T175XDP_I3Cdriver, &OSmode);
	}
	else{
		P3T175XDP_I2C_SetOneShotMode(&P3T175XDP_I2Cdriver, OS);
		P3T175XDP_I2C_GetOneShotMode(&P3T175XDP_I2Cdriver, &OSmode);
	}

	if(OS == 1){
		PRINTF("\r\n\033[1;33mOne shot mode is triggered\033[0m\r\n");
	}
	else{
		PRINTF("Invalid Input, try next time\r\n");
	}

	return 0;
}

int32_t SetConfigReg(void){

	uint32_t status;
	int option;
	uint32_t check = 1;

	do{
		PRINTF("\r\n\033[1;32m Select any option to set device configurations\033[0m\r\n");
		PRINTF("\r\n 1. Set Device Operation Mode \r\n ");
		PRINTF("\r\n 2. Set Thermostat Mode \r\n ");
		PRINTF("\r\n 3. Set Polarity \r\n ");
		PRINTF("\r\n 4. Set Fault Queue \r\n ");
		PRINTF("\r\n 5. Set Conversion Time \r\n ");
		PRINTF("\r\n 6. Trigger One shot mode \r\n ");
		PRINTF("\r\n 7. Exit \r\n ");
		PRINTF("\r\n Enter your choice -> ");

		SCANF("%d", &option);

		if(option < 1 || option > 7){
			PRINTF("Wrong input selected \r\n");
			return -1;
		}
		switch(option){

		case 1: //Set temperature reading mode
			status = SetTempMode();
			if (SENSOR_ERROR_NONE != status)
			{
				PRINTF("\r\n Error in getting device temperature mode.\r\n");
				return -1;
			}
			break;

		case 2:
			//Set overtemperature shutdown mode
			status = SetTMmode();
			if (SENSOR_ERROR_NONE != status)
			{
				PRINTF("\r\n Error in getting OS mode.\r\n");
				return -1;
			}
			break;

		case 3: //set polarity
			status = SetPol();
			if (SENSOR_ERROR_NONE != status)
			{
				PRINTF("\r\n Error in setting polarity.\r\n");
				return -1;
			}
			break;

		case 4: //set fault queue
			status = SetFQ();
			if (SENSOR_ERROR_NONE != status)
			{
				PRINTF("\r\n Error in setting fault queue\r\n");
				return -1;
			}
			break;

		case 5: //set conversion mode
			status = SetCT();
			if (SENSOR_ERROR_NONE != status)
			{
				PRINTF("\r\n Error in setting conversion time\r\n");
				return -1;
			}
			break;

		case 6: //set One shot mode
			status = SetOSmode();
			if (SENSOR_ERROR_NONE != status)
			{
				PRINTF("\r\n Error in setting one shot mode\r\n");
				return -1;
			}
			break;

		case 7: //exit
			check = 0;
			PRINTF("\r\n\033[1;31m EXIT!\033[0m \r\n");
			break;

		default:
			PRINTF("\r\n Invalid Input selected");
			break;
		}
	} while(check);

	return 0;
}

int32_t SetDefaultConfig(){

	uint32_t status;

	//set normal device operation mode
	if(is_I3C)
		status = P3T175XDP_I3C_SetTempOperationalMode(&P3T175XDP_I3Cdriver, 0);
	else
		status = P3T175XDP_I2C_SetTempOperationalMode(&P3T175XDP_I2Cdriver, 0);

	if (SENSOR_ERROR_NONE != status)
	{
		PRINTF("\r\n Error in setting normal mode\r\n");
		return -1;
	}

	//set comparator OS mode
	if(is_I3C)
		status = P3T175XDP_I3C_SetThermostatMode(&P3T175XDP_I3Cdriver, 0);
	else
		status = P3T175XDP_I2C_SetThermostatMode(&P3T175XDP_I2Cdriver, 0);

	if (SENSOR_ERROR_NONE != status)
	{
		PRINTF("\r\n Error in setting Comparator mode\r\n");
		return -1;
	}

	//set T-HIGH as 80 degree celcius
	if(is_I3C)
		status = P3T175XDP_I3C_SetTHigh(&P3T175XDP_I3Cdriver, 80);
	else
		status = P3T175XDP_I2C_SetTHigh(&P3T175XDP_I2Cdriver, 80);

	if (SENSOR_ERROR_NONE != status)
	{
		PRINTF("\r\n Error in setting default T-high\r\n");
		return -1;
	}

	//set t-low as 75 degree celcius
	if(is_I3C)
		status = P3T175XDP_I3C_SetTlow(&P3T175XDP_I3Cdriver, 75);
	else
		status = P3T175XDP_I2C_SetTlow(&P3T175XDP_I2Cdriver, 75);

	if (SENSOR_ERROR_NONE != status)
	{
		PRINTF("\r\n Error in setting default T-low\r\n");
		return -1;
	}

	//set polarity as active low
	if(is_I3C)
		status = P3T175XDP_I3C_SetPolarity(&P3T175XDP_I3Cdriver, 0);
	else
		status = P3T175XDP_I2C_SetPolarity(&P3T175XDP_I2Cdriver, 0);
	if (SENSOR_ERROR_NONE != status)
	{
		PRINTF("\r\n Error in setting polarity as active low\r\n");
		return -1;
	}

	//set fault queue as 1
	if(is_I3C)
		status = P3T175XDP_I3C_SetFaultQueue(&P3T175XDP_I3Cdriver, 0);
	else
		status = P3T175XDP_I2C_SetFaultQueue(&P3T175XDP_I2Cdriver, 0);
	if (SENSOR_ERROR_NONE != status)
	{
		PRINTF("\r\n Error in setting fault queue as 1\r\n");
		return -1;
	}

	//set conversion time as 55ms
	if(is_I3C)
		status = P3T175XDP_I3C_SetConversionTime(&P3T175XDP_I3Cdriver, 1);
	else
		status = P3T175XDP_I2C_SetConversionTime(&P3T175XDP_I2Cdriver, 1);
	if (SENSOR_ERROR_NONE != status)
	{
		PRINTF("\r\n Error in setting conversion time.\r\n");
		return -1;
	}

	//Disable one shot mode
	if(is_I3C)
		status = P3T175XDP_I3C_SetOneShotMode(&P3T175XDP_I3Cdriver, 0);
	else
		status = P3T175XDP_I2C_SetOneShotMode(&P3T175XDP_I2Cdriver, 0);
	if (SENSOR_ERROR_NONE != status)
	{
		PRINTF("\r\n Error in disabling one shot mode.\r\n");
		return -1;
	}

	PRINTF("\r\n\033[1;31m Device Reset Successful!!! \033[0m\r\n");
	return 0;
}

static void P3T175XDP_Reset( void )
{
	uint32_t status;

	status = P3T175XDP_I2C_Initialize(&P3T175XDP_SoftwareReset, &I2C_S_DRIVER, I2C_S_DEVICE_INDEX, 0x00);
	status = P3T175XDP_I2C_Reset(&P3T175XDP_SoftwareReset, struct_Software_Reset);

	if( status != SENSOR_ERROR_NONE )return;
	PRINTF("\r\n\033[1;31m Device Reset Successful!!! \033[0m\r\n");
}

/*! -----------------------------------------------------------------------
 *  @brief       This is the The main function implementation.
 *  @details     This function invokes board initializes routines, then then brings up the sensor and
 *               finally enters an endless loop to continuously read available samples.
 *  @param[in]   void This is no input parameter.
 *  @return      void  There is no return value.
 *  @constraints None
 *  @reeentrant  No
 *  -----------------------------------------------------------------------*/
int main(void)
{
    int32_t status;
    uint32_t input;
    uint32_t end = 1;
    uint32_t mode, i3cMode;
    uint8_t hexValue;
    uint8_t bcr, dcr;
    long long unsigned int pid;
    char dummy;

#if RTE_I2C0_DMA_EN
/*  Enable DMA clock. */
    CLOCK_EnableClock(EXAMPLE_LPI2C_DMA_CLOCK);
    edma_config_t edmaConfig = {0};
    EDMA_GetDefaultConfig(&edmaConfig);
    EDMA_Init(EXAMPLE_LPI2C_DMA_BASEADDR, &edmaConfig);
#endif

    RESET_PeripheralReset(kDMA_RST_SHIFT_RSTn);

    CLOCK_SetClockDiv(kCLOCK_DivI3C0_FCLK, 4U);
    CLOCK_AttachClk(kFRO_HF_DIV_to_I3C0FCLK);

    /*! Initialize the MCU hardware. */
	BOARD_InitHardware();
	BOARD_SystickEnable();

    PRINTF("\r\nISSDK P3T175XDP sensor driver example demonstration\r\n");

reinitialise:

    /*! Initialize P3T175XDP sensor driver, I2C/I3C Driver, Interrupt */
	while(1){
		/*! Set the I2C/I3C. */
		PRINTF("\r\n\033[1;32mSelect Communication Interface\033[0m\r\n");
		PRINTF("**************************\r\n");
		PRINTF("1.  I2C Mode\r\n");
		PRINTF("2.  I3C Mode\r\n");

		PRINTF("\r\n Enter your choice -> ");
		SCANF("%d", &mode);

		if(mode < 1 || mode > 2){
			PRINTF("\r\n\033[1;31mIncorrect Input! Please enter correct value\033[0m\r\n");
			continue;
		}
		break;
	}

	if(mode==1){
		status = P3T175XDP_I2C_Initialize(&P3T175XDP_I2Cdriver, &I2C_S_DRIVER, I2C_S_DEVICE_INDEX, P3T175XDP_I2C_ADDR);

		if (SENSOR_ERROR_NONE != status)
		{
			PRINTF("\r\n I2C Temperature Sensor Initialization Failed\r\n");
			return -1;
		}
	    else
	    	PRINTF("\r\n I2C Temperature Sensor Initialization completed\r\n");

		is_I3C = false;

	}else{

		PRINTF("\r\nIn I3C mode, Dynamic address need to be entered\r\n");
		PRINTF("\r\nEnter a hexadecimal value(eg. 15, 20 etc.)\r\n :- ");
		SCANF("%x\r\n",&hexValue);
		PRINTF("\r\nNew Dynamic Address: 0x%x\r\n",hexValue);

		uint8_t P3T175XDP_I3C_ADDR = hexValue;

		status = P3T175XDP_I3C_Initialize(&P3T175XDP_I3Cdriver, &I3C_S_DRIVER, I3C_S_DEVICE_INDEX, P3T175XDP_I3C_ADDR);

		if (SENSOR_ERROR_NONE != status)
		{
			PRINTF("\r\n I3C Temperature Sensor Initialization Failed\r\n");
			return -1;
		}
	    else
	    	PRINTF("\r\n I3C Temperature Sensor Initialization completed\r\n");


		do{
			PRINTF("\r\n\033[1;32m Get Device Configurations\033[0m\r\n");
			PRINTF("1.  Get BCR\r\n");
			PRINTF("2.  Get DCR\r\n");
			PRINTF("3.  Get PID\r\n");
			PRINTF("4.  Exit\r\n");

			PRINTF("\r\n Enter your choice -> ");
			SCANF("%d", &i3cMode);

			if(i3cMode < 0 || i3cMode > 4){
				PRINTF("\r\n\033[1;31mIncorrect Input! Please enter correct value\033[0m\r\n");
				return -1;
			}

			switch(i3cMode){

			case 1: //BCR
				P3T175XDP_I3C_GetBCR(&I3C_S_DRIVER, P3T175XDP_I3C_ADDR, &bcr);
				PRINTF("\r\n\033[1;33m BCR: 0x%x\033[0m\r\n", bcr);
				break;

			case 2: //DCR
				P3T175XDP_I3C_GetDCR(&I3C_S_DRIVER, P3T175XDP_I3C_ADDR, &dcr);
				PRINTF("\r\n\033[1;33m DCR: 0x%x\033[0m\r\n", dcr);
				break;

			case 3: //PID
				P3T175XDP_I3C_GetPID(&I3C_S_DRIVER, P3T175XDP_I3C_ADDR, &pid);
				PRINTF("\r\n\033[1;33m PID: 0x%x\033[0m\r\n", pid);
				break;

			case 4: //exit
				PRINTF("\r\n\033[1;31m EXIT\033[0m \r\n");
				end = 0;
				break;
			}
		}while(end == 1);

		is_I3C = true;
	}

    do{

    	PRINTF("\r\n\033[1;32mMain Menu\033[0m\r\n");
		PRINTF("**************************\r\n");
		PRINTF("\r\n 1.  Read Temperature\r\n");
		PRINTF("\r\n 2.  Set Device Configuration\r\n");
		PRINTF("\r\n 3.  Set/Get T-High\r\n");
		PRINTF("\r\n 4.  Set/Get T-Low\r\n");
		PRINTF("\r\n 5.  Software Reset\r\n");
		PRINTF("\r\n 6.  Exit\r\n");

		PRINTF("\r\n Enter your choice -> ");
		SCANF("%d", &input);

		if(input<1 || input>6){
			PRINTF("\r\n Invalid Input selected \r\n");
		}

		switch(input){

		case 1: //read continuous temperature
			if(is_I3C){
				P3T175XDP_I3C_GetTemp(&P3T175XDP_I3Cdriver, &temperature);
			}else{
				P3T175XDP_I2C_GetTemp(&P3T175XDP_I2Cdriver, &temperature);
			}

			PRINTF("\r\n\033[1;33mCurrent Temperature(in degree celsius) = %.3f\033[0m\r\n", temperature);
			break;

		case 2: // Set config register
			SetConfigReg();
			break;

		case 3: //Set T high
			SetThigh();
			break;

		case 4: //set T- low
			SetTlow();
			break;

		case 5: //reset
			if(mode)
				P3T175XDP_Reset();
			else{
			   //Set default config in i3c mode
				SetDefaultConfig();
			}
			goto reinitialise;
			break;

		case 6: //exit
			PRINTF("\r\n\033[1;31m See you again! Bye!!\033[0m \r\n");
			exit(0);
			break;
		}
		if( ibi_hit == 1 )
		{
			PRINTF( "\r\n\033[1;31mIn-band-interrupt received from sensor, please reset in interrupt mode\033[0m\r\n" );
			ibi_hit = 0;
		}
    }while(1);
}
