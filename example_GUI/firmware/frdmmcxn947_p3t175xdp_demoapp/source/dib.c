/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
#include "dib.h"
#include <stdlib.h>
#include <string.h>
#include <Driver_I2C.h>
#include <frdmmcxn947.h>
#include <issdk_hal.h>
#include "RTE_Device.h"


#include "hardware_init.h"

char buf_read_write[256];
uint32_t Communication_Interface;
uint8_t r_status;
extern P3T175XDP_i2c_sensorhandle_t P3T175XDP_I2Cdriver;
extern P3T175XDP_i3c_sensorhandle_t P3T175XDP_I3Cdriver;
extern P3T175XDP_i2c_sensorhandle_t P3T175XDP_SoftwareReset;
extern uint8_t _latestFlag;

registerwritelist_t struct_Software_Reset[] = {{.writeTo = DUMMY_OFFSET , .value = SENSOR_RESET_COMMAND , .mask = MASK_DISABLE}, __END_WRITE_DATA__};

void p3t1035xuk_Handling(parse_vcom_t *vcom_msg){
	uint8_t action = vcom_msg->imsg[0];

	switch(action){

	case(p3t175xdp_init):
		uint32_t Mode_Of_Operation = vcom_msg->imsg[1];
		uint32_t OneShotMode = vcom_msg->imsg[2];
		uint32_t themost_mode = vcom_msg->imsg[3];
		Communication_Interface = vcom_msg->imsg[4];
		uint32_t conversion_time = vcom_msg->imsg[5];
		uint32_t fault_queue = vcom_msg->imsg[6];
		uint32_t polarity = vcom_msg->imsg[7];
		uint32_t i3c_addrs = vcom_msg->imsg[8];

		if(Communication_Interface == 0){
			P3T175XDP_I2C_Initialize(&P3T175XDP_I2Cdriver, &I2C_S_DRIVER, I2C_S_DEVICE_INDEX, P3T175XDP_I2C_ADDR); //initialse the driver
			P3T175XDP_I2C_SetThermostatMode(&P3T175XDP_I2Cdriver, themost_mode); // set themostat mode: interrupt/comparator
			P3T175XDP_I2C_SetTempOperationalMode(&P3T175XDP_I2Cdriver, Mode_Of_Operation); // device operational mode: normal/shutdown
			P3T175XDP_I2C_SetOneShotMode(&P3T175XDP_I2Cdriver,OneShotMode); // enable/disable one-shot mode
			P3T175XDP_I2C_SetPolarity(&P3T175XDP_I2Cdriver, polarity ); // set polarity
			P3T175XDP_I2C_SetFaultQueue(&P3T175XDP_I2Cdriver,fault_queue); // set fault queue
			P3T175XDP_I2C_SetConversionTime(&P3T175XDP_I2Cdriver, conversion_time); //set conversion time

			if(polarity){
				P3T175XDP_EnableRisingInt();
			}
			else
				P3T175XDP_EnableFallingInt();


		}else{
			P3T175XDP_I3C_Initialize(&P3T175XDP_I3Cdriver, &I3C_S_DRIVER, I3C_S_DEVICE_INDEX, i3c_addrs);
			P3T175XDP_I3C_SetThermostatMode(&P3T175XDP_I3Cdriver, themost_mode);
			P3T175XDP_I3C_SetTempOperationalMode(&P3T175XDP_I3Cdriver, Mode_Of_Operation);
			P3T175XDP_I3C_SetOneShotMode(&P3T175XDP_I3Cdriver,OneShotMode);
			P3T175XDP_I3C_SetPolarity(&P3T175XDP_I3Cdriver, polarity ); // set polarity
			P3T175XDP_I3C_SetFaultQueue(&P3T175XDP_I3Cdriver,fault_queue); // set fault queue
			P3T175XDP_I3C_SetConversionTime(&P3T175XDP_I3Cdriver, conversion_time); //set conversion time
		}

		break;

	case(p3t175xdp_Set_tLow_tHigh):
		uint8_t byte_array[4] = { vcom_msg->imsg[1], vcom_msg->imsg[2], vcom_msg->imsg[3], vcom_msg->imsg[4] };
		uint8_t byte_array1[4] = { vcom_msg->imsg[5], vcom_msg->imsg[6], vcom_msg->imsg[7], vcom_msg->imsg[8] };
		float tLow;
		float tHigh;
		float Get_tLow;
		float Get_tHigh;
		memcpy(&tLow, byte_array, sizeof(float));
		memcpy(&tHigh, byte_array1, sizeof(float));

		if(Communication_Interface == 0){

			//set t low and t high in I2C mode
			P3T175XDP_I2C_SetTHigh(&P3T175XDP_I2Cdriver, tHigh);
			P3T175XDP_I2C_SetTlow(&P3T175XDP_I2Cdriver, tLow);

			//get t-low and t-high in I2C mode
			P3T175XDP_I2C_GetTlow(&P3T175XDP_I2Cdriver, &Get_tLow);
			P3T175XDP_I2C_GetTHigh(&P3T175XDP_I2Cdriver, &Get_tHigh);
		}
		else{
			//set t-low and t-high in I3C mode
			P3T175XDP_I3C_SetTHigh(&P3T175XDP_I3Cdriver, tHigh);
			P3T175XDP_I3C_SetTlow(&P3T175XDP_I3Cdriver, tLow);

			//get t-low and t-high in I3C mode
			P3T175XDP_I3C_GetTlow(&P3T175XDP_I3Cdriver, &Get_tLow);
			P3T175XDP_I3C_GetTHigh(&P3T175XDP_I3Cdriver, &Get_tHigh);
		}

		vcom_msg->omsg = (uint8_t*)malloc(2*(sizeof(float)));
		memcpy(vcom_msg->omsg, &Get_tLow, sizeof(float));
		memcpy(vcom_msg->omsg + 4, &Get_tHigh, sizeof(float));
		vcom_msg->osize = 8;
		vcom_msg->otype = 1;

		buf_read_write[0] = vcom_msg->osize;
		buf_read_write[1] = vcom_msg->otype;
		buf_read_write[2] = vcom_msg->omsg[0];
		buf_read_write[3] = vcom_msg->omsg[1];
		buf_read_write[4] = vcom_msg->omsg[2];
		buf_read_write[5] = vcom_msg->omsg[3];
		buf_read_write[6] = vcom_msg->omsg[4];
		buf_read_write[7] = vcom_msg->omsg[5];
		buf_read_write[8] = vcom_msg->omsg[6];
		buf_read_write[9] = vcom_msg->omsg[7];


		break;

	case(p3t175xdp_Read_tempreatureLs):
		break;

	case(p3t175xdp_Read_tempreatureHs):
			float temperature_hr;

			if(Communication_Interface == 0)
				P3T175XDP_I2C_GetTemp(&P3T175XDP_I2Cdriver, &temperature_hr);
			else
				P3T175XDP_I3C_GetTemp(&P3T175XDP_I3Cdriver, &temperature_hr);

			vcom_msg->omsg = (uint8_t*)malloc(sizeof(float));
			memcpy(vcom_msg->omsg, &temperature_hr, sizeof(float));
			vcom_msg->osize = 4;
			vcom_msg->otype = 1;

			buf_read_write[0] = vcom_msg->osize;
			buf_read_write[1] = vcom_msg->otype;
			buf_read_write[2] = vcom_msg->omsg[0];
			buf_read_write[3] = vcom_msg->omsg[1];
			buf_read_write[4] = vcom_msg->omsg[2];
			buf_read_write[5] = vcom_msg->omsg[3];


			free(vcom_msg->omsg);
			break;

	case(p3t175xdp_checkFlag):

				vcom_msg->omsg = (uint8_t*)malloc(2*sizeof(uint8_t));
				vcom_msg->omsg[0] = _latestFlag;
				vcom_msg->omsg[1] = ibi_hit;
				vcom_msg->osize = 2;
				vcom_msg->otype = 1;

				buf_read_write[0] = vcom_msg->osize;
				buf_read_write[1] = vcom_msg->otype;
				buf_read_write[2] = vcom_msg->omsg[0];
				buf_read_write[3] = vcom_msg->omsg[1];

				free(vcom_msg->omsg);
				break;

		case(p3t175xdp_clearFlag):

				vcom_msg->omsg = (uint8_t*)malloc(2*sizeof(uint8_t));
				_latestFlag = 0;
				ibi_hit = 0;
				vcom_msg->omsg[0] = _latestFlag;
				vcom_msg->omsg[1] = ibi_hit;
				vcom_msg->osize = 1;
				vcom_msg->otype = 1;

				buf_read_write[0] = vcom_msg->osize;
				buf_read_write[1] = vcom_msg->otype;
				buf_read_write[2] = vcom_msg->omsg[0];
				buf_read_write[3] = vcom_msg->omsg[1];

				free(vcom_msg->omsg);
				break;

	case(p3t175xdp_Reset):

			float Get_tLowReset;
			float Get_tHighReset;

			if(Communication_Interface == 0){
				P3T175XDP_I2C_Reset(&P3T175XDP_SoftwareReset, struct_Software_Reset);

			}
			else{
				P3T175XDP_I3C_SetTempOperationalMode(&P3T175XDP_I3Cdriver, 0);
				P3T175XDP_I3C_SetThermostatMode(&P3T175XDP_I3Cdriver, 0);
				P3T175XDP_I3C_SetTHigh(&P3T175XDP_I3Cdriver, 80);
				P3T175XDP_I3C_SetTlow(&P3T175XDP_I3Cdriver, 75);
				P3T175XDP_I3C_SetPolarity(&P3T175XDP_I3Cdriver, 0);
				P3T175XDP_I3C_SetFaultQueue(&P3T175XDP_I3Cdriver, 0);
				P3T175XDP_I3C_SetConversionTime(&P3T175XDP_I3Cdriver, 1);
				P3T175XDP_I3C_SetOneShotMode(&P3T175XDP_I3Cdriver, 0);

			}

			break;
	}

}
