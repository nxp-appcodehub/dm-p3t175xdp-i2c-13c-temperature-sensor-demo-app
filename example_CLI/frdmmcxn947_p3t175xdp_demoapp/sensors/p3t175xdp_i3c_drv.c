/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/**
 * @file P3T175XDP_drv.c
 * @brief The P3T175XDP_drv.c file implements the P3T175XDP sensor driver interfaces.
 */

//-----------------------------------------------------------------------
// ISSDK Includes
//-----------------------------------------------------------------------
#include "issdk_hal.h"
#include "p3t175xdp_i3c_drv.h"
#include "systick_utils.h"
#include "fsl_debug_console_cmsis.h"
#include "stdio.h"

extern GENERIC_DRIVER_GPIO *pGpioDriver;
uint8_t ibi_hit = 0;

static int32_t P3T175XDP_I3C_ConvertTempToRegValue(float fTemp, uint8_t * pBuffer)
{
    int32_t negative = 0;
    uint16_t value = 0;

    if (fTemp < 0){
    	 negative = 1;
    	 fTemp *= -1;
    }

    value = (uint16_t)((fTemp / P3T175XDP_CELCIUS_CONV_VAL) + P3T175XDP_CELCIUS_CONV_VAL);

    value = value & 0x0fff;
    if (negative)
        value = ~(value - 1);
    value = value << P3T175XDP_TEMP_IGNORE_SHIFT;

    pBuffer[1] = (uint8_t)value;
    pBuffer[0] = (uint8_t)(value >> 8);

    return SENSOR_ERROR_NONE;
}

static int32_t P3T175XDP_I3C_ConvertRegToTempValue(uint8_t * pBuffer, float * fTemp)
{
    int32_t negative = 0;
    uint16_t value = 0, temp = 0;

    temp = (uint16_t)((uint16_t)pBuffer[0] << 8) | (uint16_t)pBuffer[1];
    negative = (temp & P3T175XDP_TEMP_NEGPOS_MASK) != 0;

	temp >>= P3T175XDP_TEMP_IGNORE_SHIFT;
	if (negative) {
		value = ~(temp) + 1;
		value = (value & 0x0fff);
		*fTemp = -1 * P3T175XDP_CELCIUS_CONV_VAL * value;
	} else
		*fTemp = P3T175XDP_CELCIUS_CONV_VAL * temp;

    return SENSOR_ERROR_NONE;
}

int32_t P3T175XDP_I3C_Uninitialize(ARM_DRIVER_I3C *pDriverI3C){

	int32_t status;
	/*!< Set the Power mode. */
	status = pDriverI3C->Uninitialize();
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_INIT;
	}

	status = pDriverI3C->Initialize(I3C_S_SIGNAL_EVENT);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_INIT;
	}
	/*! Set the Power mode. */
	status = pDriverI3C->PowerControl(ARM_POWER_FULL);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_INIT;
	}

	status = pDriverI3C->BroadcastRSTDAA();
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_INIT;
	}

	status = pDriverI3C->Uninitialize();
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_INIT;
	}

	status = pDriverI3C->PowerControl(ARM_POWER_OFF);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_INIT;
	}

}

int32_t P3T175XDP_I3C_Initialize(P3T175XDP_i3c_sensorhandle_t *pSensorHandle, ARM_DRIVER_I3C *pBus, uint8_t index, uint8_t sAddress)
{
		int32_t status;

		/*! Check the input parameters. */
		if ((pSensorHandle == NULL) || (pBus == NULL))
		{
			return SENSOR_ERROR_INVALID_PARAM;
		}

		/*! Uninitialize the I3C driver. */
		status = pBus->Uninitialize();
		if (ARM_DRIVER_OK != status)
		{
			return SENSOR_ERROR_INIT;
		}

    /*! Initialize the I3C driver. */
	   status = pBus->Initialize(I3C_S_SIGNAL_EVENT);
	   if (ARM_DRIVER_OK != status)
	   {
		   PRINTF("\r\n I3C Initialization Failed\r\n");
		   return -1;
	   }

	   /*! Set the I3C Power mode. */
	   status = pBus->PowerControl(ARM_POWER_FULL);
	   if (ARM_DRIVER_OK != status)
	   {
		   PRINTF("\r\n I3C Power Mode setting Failed\r\n");
		   return -1;
	   }

	   //Reset
	   status = pBus->BroadcastRSTDAA();
	   if (ARM_DRIVER_OK != status)
	   {
		   PRINTF("\r\n I3C reset failed\r\n");
		   return -1;
	   }

	   //Set dynamic address
	   status = pBus->DirectSetSETDASA(P3T175XDP_I2C_ADDR, sAddress);
	   if (ARM_DRIVER_OK != status)
	   {
		   PRINTF("\r\n I3C Dynamic Address setting Failed\r\n");
		   return -1;
	   }

	   //Enable event
	   status = pBus->DirectENEC(sAddress, IBI_CMD);
		if (ARM_DRIVER_OK != status)
		{
			return SENSOR_ERROR_INIT;
		}

		pSensorHandle->deviceInfo.deviceInstance = index;
		pSensorHandle->deviceInfo.functionParam = NULL;
		pSensorHandle->deviceInfo.idleFunction = NULL;

		/*! Initialize the sensor handle. */
		pSensorHandle->pCommDrv = pBus;
		pSensorHandle->slaveAddress = sAddress;
		pSensorHandle->isInitialized = true;

		return SENSOR_ERROR_NONE;
}

int32_t P3T175XDP_I3C_GetBCR(ARM_DRIVER_I3C *pBus, uint8_t sAddress, uint8_t *BCR){

	int32_t status;

/*! Check the input parameters. */
	if (pBus == NULL)
	{
		return SENSOR_ERROR_INVALID_PARAM;
	}

	/*!Get BCR */
	status = pBus->DirectGetGETBCR(sAddress, BCR);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_INIT;
	}
	return 0;
}

int32_t P3T175XDP_I3C_GetDCR(ARM_DRIVER_I3C *pBus, uint8_t sAddress, uint8_t *DCR){

	int32_t status;

/*! Check the input parameters. */
	if (pBus == NULL)
	{
		return SENSOR_ERROR_INVALID_PARAM;
	}

	/*!Get BCR */
	status = pBus->DirectGetGETDCR(sAddress, DCR);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_INIT;
	}
	return 0;
}

int32_t P3T175XDP_I3C_GetPID(ARM_DRIVER_I3C *pBus, uint8_t sAddress, long long unsigned int *PID){

	int32_t status;

/*! Check the input parameters. */
	if (pBus == NULL)
	{
		return SENSOR_ERROR_INVALID_PARAM;
	}

	/*!Get BCR */
	   status = pBus->DirectGetGETPID(sAddress, PID);
	if (ARM_DRIVER_OK != status)
	{
		return SENSOR_ERROR_INIT;
	}
	return 0;
}

int32_t P3T175XDP_I3C_GetTemp(P3T175XDP_i3c_sensorhandle_t *pSensorHandle, float *pBuffer)
{
    uint8_t reg[P3T175XDP_REG_SIZE_BYTES];
    int32_t status;

    /*! Validate for the correct handle and register write list.*/
    if (pSensorHandle == NULL)
    {
        return SENSOR_ERROR_INVALID_PARAM;
    }

    /*! Check whether sensor handle is initialized before applying configuration.*/
    if (pSensorHandle->isInitialized != true)
    {
	return SENSOR_ERROR_INIT;
    }
    /*!  Read and store the device's Temp register.*/
    status = Register_I3C_Read(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo, pSensorHandle->slaveAddress, P3T175XDP_TEMP, P3T175XDP_REG_SIZE_BYTES, &reg[0], 1);
    if (ARM_DRIVER_OK != status)
    {
	pSensorHandle->isInitialized = false;
	return SENSOR_ERROR_INIT;
    }
    P3T175XDP_I3C_ConvertRegToTempValue(&reg[0], pBuffer);

    return SENSOR_ERROR_NONE;
}

int32_t P3T175XDP_I3C_GetTlow(P3T175XDP_i3c_sensorhandle_t *pSensorHandle, float *pBuffer)
{
    int32_t status;
    uint8_t reg[P3T175XDP_REG_SIZE_BYTES];

    /*! Validate for the correct handle and register write list.*/
    if (pSensorHandle == NULL)
    {
	return SENSOR_ERROR_INVALID_PARAM;
    }

    /*! Check whether sensor handle is initialized before applying configuration.*/
    if (pSensorHandle->isInitialized != true)
    {
	return SENSOR_ERROR_INIT;
    }
    /*!  Read and store the device's Temp register.*/
    status = Register_I3C_Read(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo, pSensorHandle->slaveAddress,  P3T175XDP_Tlow, P3T175XDP_REG_SIZE_BYTES, &reg[0], 1);
    if (ARM_DRIVER_OK != status)
    {
	pSensorHandle->isInitialized = false;
	return SENSOR_ERROR_INIT;
    }

    P3T175XDP_I3C_ConvertRegToTempValue(&reg[0], pBuffer);

    return SENSOR_ERROR_NONE;
}

int32_t P3T175XDP_I3C_SetTlow(P3T175XDP_i3c_sensorhandle_t *pSensorHandle, float fTemp)
{
    int32_t status, negative = 0;
    uint8_t reg[P3T175XDP_REG_SIZE_BYTES];

    /*! Validate for the correct handle and register write list.*/
    if (pSensorHandle == NULL)
    {
        return SENSOR_ERROR_INVALID_PARAM;
    }

    /*! Check whether sensor handle is initialized before applying configuration.*/
    if (pSensorHandle->isInitialized != true)
    {
        return SENSOR_ERROR_INIT;
    }

    P3T175XDP_I3C_ConvertTempToRegValue(fTemp, &reg[0]);

    status = Register_I3C_BlockWrite(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo, pSensorHandle->slaveAddress, P3T175XDP_Tlow, &reg[0], P3T175XDP_REG_SIZE_BYTES, 1);

    if (ARM_DRIVER_OK != status)
    {
        return SENSOR_ERROR_WRITE;
    }

    return SENSOR_ERROR_NONE;
}

int32_t P3T175XDP_I3C_GetTHigh(P3T175XDP_i3c_sensorhandle_t *pSensorHandle, float *pBuffer)
{
    int32_t status;
    uint8_t reg[P3T175XDP_REG_SIZE_BYTES];

    /*! Validate for the correct handle and register write list.*/
    if (pSensorHandle == NULL)
    {
	return SENSOR_ERROR_INVALID_PARAM;
    }

    /*! Check whether sensor handle is initialized before applying configuration.*/
    if (pSensorHandle->isInitialized != true)
    {
	return SENSOR_ERROR_INIT;
    }
    /*!  Read and store the device's Temp register.*/
    status = Register_I3C_Read(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo, pSensorHandle->slaveAddress,  P3T175XDP_Thigh, P3T175XDP_REG_SIZE_BYTES, &reg[0], 1);
    if (ARM_DRIVER_OK != status)
    {
	pSensorHandle->isInitialized = false;
	return SENSOR_ERROR_INIT;
    }

    P3T175XDP_I3C_ConvertRegToTempValue(&reg[0], pBuffer);

    return SENSOR_ERROR_NONE;
}

int32_t P3T175XDP_I3C_SetTHigh(P3T175XDP_i3c_sensorhandle_t *pSensorHandle, float fTemp)
{
    int32_t status, negative = 0;
    uint8_t reg[P3T175XDP_REG_SIZE_BYTES];

    /*! Validate for the correct handle and register write list.*/
    if (pSensorHandle == NULL)
    {
        return SENSOR_ERROR_INVALID_PARAM;
    }

    /*! Check whether sensor handle is initialized before applying configuration.*/
    if (pSensorHandle->isInitialized != true)
    {
        return SENSOR_ERROR_INIT;
    }

    P3T175XDP_I3C_ConvertTempToRegValue(fTemp, &reg[0]);

    status = Register_I3C_BlockWrite(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo, pSensorHandle->slaveAddress, P3T175XDP_Thigh, &reg[0], P3T175XDP_REG_SIZE_BYTES, 1);
    if (ARM_DRIVER_OK != status)
    {
        return SENSOR_ERROR_WRITE;
    }

    return SENSOR_ERROR_NONE;
}

int32_t P3T175XDP_I3C_GetTempOperationalMode(P3T175XDP_i3c_sensorhandle_t *pSensorHandle, enum TempOperationalMode *pBuffer)
{
    uint8_t reg[P3T175XDP_REG_SIZE_BYTE];
    int32_t status;

    /*! Validate for the correct handle and register write list.*/
    if (pSensorHandle == NULL)
    {
        return SENSOR_ERROR_INVALID_PARAM;
    }

    /*! Check whether sensor handle is initialized before applying configuration.*/
    if (pSensorHandle->isInitialized != true)
    {
        return SENSOR_ERROR_INIT;
    }
    status = Register_I3C_Read(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo, pSensorHandle->slaveAddress, P3T175XDP_CONFIG, P3T175XDP_REG_SIZE_BYTE, &reg[0], 1);
    if (ARM_DRIVER_OK != status)
    {
        pSensorHandle->isInitialized = false;
        return SENSOR_ERROR_INIT;
    }

    reg[0] = (reg[0] & P3T175XDP_CONFIG_MODE_MASK) >> P3T175XDP_CONFIG_MODE_SHIFT;

    switch(reg[0])
    {
        case P3T175XDP_NORMAL_MODE:
            *pBuffer = P3T175XDP_NORMAL_MODE;
            break;
        case P3T175XDP_SHUTDOWN_MODE:
            *pBuffer = P3T175XDP_SHUTDOWN_MODE;
            break;
        default:
            *pBuffer = P3T175XDP_NORMAL_MODE;
    }

    return SENSOR_ERROR_NONE;
}

int32_t P3T175XDP_I3C_SetTempOperationalMode(P3T175XDP_i3c_sensorhandle_t *pSensorHandle, enum TempOperationalMode TempMode)
{
    int32_t status;

    /*! Validate for the correct handle and register write list.*/
    if (pSensorHandle == NULL)
    {
        return SENSOR_ERROR_INVALID_PARAM;
    }

    /*! Check whether sensor handle is initialized before applying configuration.*/
    if (pSensorHandle->isInitialized != true)
    {
        return SENSOR_ERROR_INIT;
    }

    status = Register_I3C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo, pSensorHandle->slaveAddress,
    		P3T175XDP_CONFIG, (uint16_t)(TempMode << P3T175XDP_CONFIG_MODE_SHIFT), P3T175XDP_CONFIG_MODE_MASK, 0, 1);

    if (ARM_DRIVER_OK != status)
    {
        return SENSOR_ERROR_WRITE;
    }

    return SENSOR_ERROR_NONE;
}

int32_t P3T175XDP_I3C_GetThermostatMode(P3T175XDP_i3c_sensorhandle_t *pSensorHandle, enum ThermostatMode *pBuffer)
{
    uint8_t reg[P3T175XDP_REG_SIZE_BYTE];
    int32_t status;

    /*! Validate for the correct handle and register write list.*/
    if (pSensorHandle == NULL)
    {
        return SENSOR_ERROR_INVALID_PARAM;
    }

    /*! Check whether sensor handle is initialized before applying configuration.*/
    if (pSensorHandle->isInitialized != true)
    {
        return SENSOR_ERROR_INIT;
    }
    status = Register_I3C_Read(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo, pSensorHandle->slaveAddress, P3T175XDP_CONFIG, P3T175XDP_REG_SIZE_BYTE, &reg[0], 1);
    if (ARM_DRIVER_OK != status)
    {
        pSensorHandle->isInitialized = false;
        return SENSOR_ERROR_INIT;
    }

    reg[0] = (reg[0] & P3T175XDP_CONFIG_TM_MODE_MASK) >> P3T175XDP_CONFIG_TM_MODE_SHIFT;

    switch(reg[0])
    {
        case P3T175XDP_TS_COMP:
            *pBuffer = P3T175XDP_TS_COMP;
            break;
        case P3T175XDP_TS_INT:
            *pBuffer = P3T175XDP_TS_INT;
            break;
        default:
            *pBuffer = P3T175XDP_TS_COMP;
    }

    return SENSOR_ERROR_NONE;
}

int32_t P3T175XDP_I3C_SetThermostatMode(P3T175XDP_i3c_sensorhandle_t *pSensorHandle, enum ThermostatMode OSMode)
{
    int32_t status;

    /*! Validate for the correct handle and register write list.*/
    if (pSensorHandle == NULL)
    {
        return SENSOR_ERROR_INVALID_PARAM;
    }

    /*! Check whether sensor handle is initialized before applying configuration.*/
    if (pSensorHandle->isInitialized != true)
    {
        return SENSOR_ERROR_INIT;
    }

    status = Register_I3C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo, pSensorHandle->slaveAddress,
    		P3T175XDP_CONFIG, (uint16_t)(OSMode << P3T175XDP_CONFIG_TM_MODE_SHIFT), P3T175XDP_CONFIG_TM_MODE_MASK, 0, 1);

    if (ARM_DRIVER_OK != status)
    {
        return SENSOR_ERROR_WRITE;
    }

    return SENSOR_ERROR_NONE;
}

int32_t P3T175XDP_I3C_GetPolarity(P3T175XDP_i3c_sensorhandle_t *pSensorHandle, enum Polarity * pBuffer)
{
    uint8_t reg[P3T175XDP_REG_SIZE_BYTE];
    int32_t status;

    /*! Validate for the correct handle and register write list.*/
    if (pSensorHandle == NULL)
    {
        return SENSOR_ERROR_INVALID_PARAM;
    }

    /*! Check whether sensor handle is initialized before applying configuration.*/
    if (pSensorHandle->isInitialized != true)
    {
        return SENSOR_ERROR_INIT;
    }
    status = Register_I3C_Read(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo, pSensorHandle->slaveAddress, P3T175XDP_CONFIG, P3T175XDP_REG_SIZE_BYTE, &reg[0], 1);
    if (ARM_DRIVER_OK != status)
    {
        pSensorHandle->isInitialized = false;
        return SENSOR_ERROR_INIT;
    }

    reg[0] = (reg[0] & P3T175XDP_CONFIG_POL_MASK ) >> P3T175XDP_CONFIG_POL_SHIFT;

    switch(reg[0])
    {
        case  P3T175XDP_POL_ACTIVE_LOW:
            *pBuffer =  P3T175XDP_POL_ACTIVE_LOW;
            break;
        case P3T175XDP_POL_ACTIVE_HIGH:
            *pBuffer = P3T175XDP_POL_ACTIVE_HIGH;
            break;
        default:
            *pBuffer = P3T175XDP_POL_ACTIVE_LOW;
    }

    return SENSOR_ERROR_NONE;
}

int32_t P3T175XDP_I3C_SetPolarity(P3T175XDP_i3c_sensorhandle_t *pSensorHandle, enum Polarity ePol)
{
    int32_t status;

    /*! Validate for the correct handle and register write list.*/
    if (pSensorHandle == NULL)
    {
        return SENSOR_ERROR_INVALID_PARAM;
    }

    /*! Check whether sensor handle is initialized before applying configuration.*/
    if (pSensorHandle->isInitialized != true)
    {
        return SENSOR_ERROR_INIT;
    }

    status = Register_I3C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo, pSensorHandle->slaveAddress,
    		P3T175XDP_CONFIG, (uint16_t)(ePol << P3T175XDP_CONFIG_POL_SHIFT), P3T175XDP_CONFIG_POL_MASK, 0, 1);

    if (ARM_DRIVER_OK != status)
    {
        return SENSOR_ERROR_WRITE;
    }

    return SENSOR_ERROR_NONE;
}

int32_t P3T175XDP_I3C_GetFaultQueue(P3T175XDP_i3c_sensorhandle_t *pSensorHandle, enum FaultQueue * pBuffer)
{

    uint8_t reg[P3T175XDP_REG_SIZE_BYTE];
    int32_t status;
    uint16_t value = 0;

    /*! Validate for the correct handle and register write list.*/
    if (pSensorHandle == NULL)
    {
        return SENSOR_ERROR_INVALID_PARAM;
    }

    /*! Check whether sensor handle is initialized before applying configuration.*/
    if (pSensorHandle->isInitialized != true)
    {
        return SENSOR_ERROR_INIT;
    }
    status = Register_I3C_Read(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo, pSensorHandle->slaveAddress, P3T175XDP_CONFIG, P3T175XDP_REG_SIZE_BYTES, &reg[0], 1);
    if (ARM_DRIVER_OK != status)
    {
        pSensorHandle->isInitialized = false;
        return SENSOR_ERROR_INIT;
    }

    reg[0] = (reg[0] & P3T175XDP_CONFIG_FQ_MASK) >> P3T175XDP_CONFIG_FQ_SHIFT;

    switch(reg[0])
    {
        case P3T175XDP_FQ_1:
            *pBuffer = P3T175XDP_FQ_1;
            break;
        case P3T175XDP_FQ_2:
            *pBuffer = P3T175XDP_FQ_2;
            break;
        case P3T175XDP_FQ_4:
            *pBuffer = P3T175XDP_FQ_4;
            break;
        case P3T175XDP_FQ_6:
            *pBuffer = P3T175XDP_FQ_6;
            break;
        default:
            *pBuffer = P3T175XDP_FQ_1;
    }

    return SENSOR_ERROR_NONE;
}


int32_t P3T175XDP_I3C_SetFaultQueue(P3T175XDP_i3c_sensorhandle_t *pSensorHandle, enum FaultQueue FQ)
{
    int32_t status;

    /*! Validate for the correct handle and register write list.*/
    if (pSensorHandle == NULL)
    {
        return SENSOR_ERROR_INVALID_PARAM;
    }

    /*! Check whether sensor handle is initialized before applying configuration.*/
    if (pSensorHandle->isInitialized != true)
    {
        return SENSOR_ERROR_INIT;
    }

    status = Register_I3C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo, pSensorHandle->slaveAddress,
    		P3T175XDP_CONFIG, (uint16_t)(FQ << P3T175XDP_CONFIG_FQ_SHIFT), P3T175XDP_CONFIG_FQ_MASK, 0, 1);

    if (ARM_DRIVER_OK != status)
    {
        return SENSOR_ERROR_WRITE;
    }

    return SENSOR_ERROR_NONE;
}

int32_t P3T175XDP_I3C_GetConversionTime(P3T175XDP_i3c_sensorhandle_t *pSensorHandle, enum ConversionTime * pBuffer)
{

    uint8_t reg[P3T175XDP_REG_SIZE_BYTE];
    int32_t status;
    uint16_t value = 0;

    /*! Validate for the correct handle and register write list.*/
    if (pSensorHandle == NULL)
    {
        return SENSOR_ERROR_INVALID_PARAM;
    }

    /*! Check whether sensor handle is initialized before applying configuration.*/
    if (pSensorHandle->isInitialized != true)
    {
        return SENSOR_ERROR_INIT;
    }
    status = Register_I3C_Read(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo, pSensorHandle->slaveAddress, P3T175XDP_CONFIG, P3T175XDP_REG_SIZE_BYTES, &reg[0], 1);
    if (ARM_DRIVER_OK != status)
    {
        pSensorHandle->isInitialized = false;
        return SENSOR_ERROR_INIT;
    }

    reg[0] = (reg[0] & P3T175XDP_CONFIG_CONV_TIME_MASK) >> P3T175XDP_CONFIG_CONV_TIME_SHIFT;

    switch(reg[0])
    {
        case P3T175XDP_CT_27_5:
            *pBuffer = P3T175XDP_CT_27_5;
            break;
        case P3T175XDP_CT_55:
            *pBuffer = P3T175XDP_CT_55;
            break;
        case P3T175XDP_CT_110:
            *pBuffer = P3T175XDP_CT_110;
            break;
        case P3T175XDP_CT_220:
            *pBuffer = P3T175XDP_CT_220;
            break;
        default:
            *pBuffer = P3T175XDP_CT_55;
    }

    return SENSOR_ERROR_NONE;
}

int32_t P3T175XDP_I3C_SetConversionTime(P3T175XDP_i3c_sensorhandle_t *pSensorHandle, enum ConversionTime CT)
{
    int32_t status;

    /*! Validate for the correct handle and register write list.*/
    if (pSensorHandle == NULL)
    {
        return SENSOR_ERROR_INVALID_PARAM;
    }

    /*! Check whether sensor handle is initialized before applying configuration.*/
    if (pSensorHandle->isInitialized != true)
    {
        return SENSOR_ERROR_INIT;
    }

    status = Register_I3C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo, pSensorHandle->slaveAddress,
    		P3T175XDP_CONFIG, (uint16_t)(CT << P3T175XDP_CONFIG_CONV_TIME_SHIFT), P3T175XDP_CONFIG_CONV_TIME_MASK, 0, 1);

    if (ARM_DRIVER_OK != status)
    {
        return SENSOR_ERROR_WRITE;
    }

    return SENSOR_ERROR_NONE;
}

int32_t P3T175XDP_I3C_GetOneShotMode(P3T175XDP_i3c_sensorhandle_t *pSensorHandle, enum TempOsMode * pBuffer)
{

    uint8_t reg[P3T175XDP_REG_SIZE_BYTE];
    int32_t status;
    uint16_t value = 0;
    uint8_t val;

    /*! Validate for the correct handle and register write list.*/
    if (pSensorHandle == NULL)
    {
        return SENSOR_ERROR_INVALID_PARAM;
    }

    /*! Check whether sensor handle is initialized before applying configuration.*/
    if (pSensorHandle->isInitialized != true)
    {
        return SENSOR_ERROR_INIT;
    }
    status = Register_I3C_Read(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo, pSensorHandle->slaveAddress, P3T175XDP_CONFIG, P3T175XDP_REG_SIZE_BYTE, &val, 1);
    if (ARM_DRIVER_OK != status)
    {
        pSensorHandle->isInitialized = false;
        return SENSOR_ERROR_INIT;
    }

    val = (val & P3T175XDP_CONFIG_OS_MASK) >> P3T175XDP_CONFIG_OS_SHIFT;

    switch(val)
    {
        case P3T175XDP_OS_enable:
            *pBuffer = P3T175XDP_OS_enable;
            break;
        case P3T175XDP_OS_disable:
            *pBuffer = P3T175XDP_OS_disable;
            break;
        default:
            *pBuffer = P3T175XDP_OS_disable;
    }

    return SENSOR_ERROR_NONE;
}

int32_t P3T175XDP_I3C_SetOneShotMode(P3T175XDP_i3c_sensorhandle_t *pSensorHandle, enum TempOsMode OS)
{
    int32_t status;
    uint8_t val;

    /*! Validate for the correct handle and register write list.*/
    if (pSensorHandle == NULL)
    {
        return SENSOR_ERROR_INVALID_PARAM;
    }

    /*! Check whether sensor handle is initialized before applying configuration.*/
    if (pSensorHandle->isInitialized != true)
    {
        return SENSOR_ERROR_INIT;
    }

    status = Register_I3C_Write(pSensorHandle->pCommDrv, &pSensorHandle->deviceInfo, pSensorHandle->slaveAddress,
    		P3T175XDP_CONFIG, (uint8_t)(OS << P3T175XDP_CONFIG_OS_SHIFT), P3T175XDP_CONFIG_OS_MASK, 1, 1);

    if (ARM_DRIVER_OK != status)
    {
        return SENSOR_ERROR_WRITE;
    }

    return SENSOR_ERROR_NONE;
}

