/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/**
 * @file P3T175XDP_drv.h
 * @brief The P3T175XDP_drv.h file describes the P3T175XDP (Chiron S&C) driver interface and structures.
 */

#ifndef P3T175XDP_H
#define P3T175XDP_H

/* Standard C Includes */
#include <p3t175xdp.h>
#include <stdint.h>

/* ISSDK Includes */
#include "register_io_I3C.h"

extern uint8_t ibi_hit;
#define IBI_CMD						0X01
/*******************************************************************************
 * Definitions
 ******************************************************************************/

/*!
 * @brief This defines the sensor specific information for I3C.
 */
typedef struct
{
    registerDeviceInfo_t deviceInfo; /*!< I3C device context. */
    ARM_DRIVER_I3C *pCommDrv;        /*!< Pointer to the I3C driver. */
    bool isInitialized;              /*!< whether sensor is intialized or not.*/
    uint16_t slaveAddress;           /*!< slave address.*/
} P3T175XDP_i3c_sensorhandle_t;


/*******************************************************************************
 * APIs
 ******************************************************************************/

/*! @brief       The interface function to initialize the sensor.
 *  @details     This function initialize the sensor and sensor handle.
 *  @param[in]   pSensorHandle  handle to the sensor.
 *  @param[in]   pBus           pointer to the CMSIS API compatible I3C bus object.
 *  @param[in]   index          the I3C device number.
 *  @param[in]   sAddress       slave address of the device on the bus.
 *  @constraints This should be the first API to be called.
 *               Application has to ensure that previous instances of these APIs have exited before invocation.
 *  @reeentrant  No
 *  @return      ::P3T175XDP_I3C_Initialize() returns the status .
 */
int32_t P3T175XDP_I3C_Initialize(P3T175XDP_i3c_sensorhandle_t *pSensorHandle, ARM_DRIVER_I3C *pBus, uint8_t index, uint16_t sAddress);

/*! @brief       The interface function to uninitialise the I3C sensor.
 *  @details     This function uninitialise the senser handle.
 *  @return      ::P3T175XDP_I3C_Uninitialize() returns value .
 */
int32_t P3T175XDP_I3C_Uninitialize(ARM_DRIVER_I3C *pDriverI3C);

/*! @brief       The interface function to initialize the interrupt.
 *  @details     This function initialize the 0S line.
 *  @return      ::P3T175XDP_EnableInt() returns nothing .
 */
void P3T175XDP_EnableInt(void);

/*! @brief       The interface function to Trigger the ISR.
 *  @details     This function enable ISR.
 *  @return      ::P3T175XDP_ISRhandler() returns nothing .
 */
void P3T175XDP_ISRhandler(void);

/*! @brief       The interface function to get the current temperature.
 *  @param[in]   pBus  handle to the i3c driver.
 *  @param[in]   sAddress holds the dynamic address
 *  @param[in]   BCR holds the bcr value
 *  @return      ::P3T175XDP_I3C_GetBCR() returns the status .
 */
int32_t P3T175XDP_I3C_GetBCR(ARM_DRIVER_I3C *pBus, uint8_t sAddress, uint8_t *BCR);

/*! @brief       The interface function to get the current temperature.
 *  @param[in]   pBus  handle to the i3c driver.
 *  @param[in]   sAddress holds the dynamic address
 *  @param[in]   DCR holds the Dcr value
 *  @return      ::P3T175XDP_I3C_GetDCR() returns the status .
 */
int32_t P3T175XDP_I3C_GetDCR(ARM_DRIVER_I3C *pBus, uint8_t sAddress, uint8_t *DCR);

/*! @brief       The interface function to get the current temperature.
 *  @param[in]   pBus  handle to the i3c driver.
 *  @param[in]   sAddress holds the dynamic address
 *  @param[in]   PID holds the pid value
 *  @return      ::P3T175XDP_I3C_GetPID() returns the status .
 */
int32_t P3T175XDP_I3C_GetPID(ARM_DRIVER_I3C *pBus, uint8_t sAddress, long long unsigned int *PID);
/*! @brief       The interface function to get the current temperature.
 *  @param[in]   pSensorHandle  handle to the sensor.
 *  @param[in]   pbuffer holds the temperature value
 *  @return      ::P3T175XDP_I3C_GetTemp() returns the status .
 */
int32_t P3T175XDP_I3C_GetTemp(P3T175XDP_i3c_sensorhandle_t *pSensorHandle, float *pBuffer);

/*! @brief       The interface function to get the OS threshold value.
 *  @param[in]   pSensorHandle  handle to the sensor.
 *  @param[in]   pbuffer holds the value
 *  @return      ::P3T175XDP_I3C_GetTOS() returns the status .
 */
int32_t P3T175XDP_I3C_GetTlow(P3T175XDP_i3c_sensorhandle_t *pSensorHandle, float *pBuffer);

/*! @brief       The interface function to set OS threshold temperature.
 *  @param[in]   pSensorHandle  handle to the sensor.
 *  @param[in]   ftemp holds the value
 *  @return      ::P3T175XDP_I3C_SetTOS() returns the status .
 */
int32_t P3T175XDP_I3C_SetTlow(P3T175XDP_i3c_sensorhandle_t *pSensorHandle, float fTemp);

/*! @brief       The interface function to get the hysteresis value.
 *  @param[in]   pSensorHandle  handle to the sensor.
 *  @param[in]   pbuffer holds the value
 *  @return      ::P3T175XDP_I3C_GetTHys() returns the status .
 */
int32_t P3T175XDP_I3C_GetTHigh(P3T175XDP_i3c_sensorhandle_t *pSensorHandle, float *pBuffer);

/*! @brief       The interface function to set hysteresis value.
 *  @param[in]   pSensorHandle  handle to the sensor.
 *  @param[in]   ftemp holds the value
 *  @return      ::P3T175XDP_I3C_SetTHys() returns the status .
 */
int32_t P3T175XDP_I3C_SetTHigh(P3T175XDP_i3c_sensorhandle_t *pSensorHandle, float fTemp);

/*! @brief       The interface function to get the temp mode between normal and shutdown mode.
 *  @param[in]   pSensorHandle  handle to the sensor.
 *  @param[in]   pbuffer holds the value
 *  @return      ::P3T175XDP_I3C_GetTempOperationalMode() returns the status .
 */
int32_t P3T175XDP_I3C_GetTempOperationalMode(P3T175XDP_i3c_sensorhandle_t *pSensorHandle, enum TempOperationalMode *pBuffer);

/*! @brief       The interface function to set the temp mode (normal and shutdown).
 *  @param[in]   pSensorHandle  handle to the sensor.
 *  @param[in]   tempmode holds the enum value.
 *  @return      ::P3T175XDP_I3C_SetTempOperationalMode() returns the status .
 */
int32_t P3T175XDP_I3C_SetTempOperationalMode(P3T175XDP_i3c_sensorhandle_t *pSensorHandle, enum TempOperationalMode TempMode);

/*! @brief       The interface function to get the OS mode between comparator and interrupt .
 *  @param[in]   pSensorHandle  handle to the sensor.
 *  @param[in]   pbuffer holds the value
 *  @return      ::P3T175XDP_I3C_GetThermostatMode() returns the status .
 */
int32_t P3T175XDP_I3C_GetThermostatMode(P3T175XDP_i3c_sensorhandle_t *pSensorHandle, enum ThermostatMode *pBuffer);

/*! @brief       The interface function to set the OS operational mode (comparator and interrupt).
 *  @param[in]   pSensorHandle  handle to the sensor.
 *  @param[in]   osmode holds enum value
 *  @return      ::P3T175XDP_I3C_SetThermostatMode() returns the status .
 */
int32_t P3T175XDP_I3C_SetThermostatMode(P3T175XDP_i3c_sensorhandle_t *pSensorHandle, enum ThermostatMode OSMode);

/*! @brief       The interface function to get the polarity.
 *  @param[in]   pSensorHandle  handle to the sensor.
 *  @param[in]   pbuffer holds the value
 *  @return      ::P3T175XDP_I3C_GetPolarity() returns the status .
 */
int32_t P3T175XDP_I3C_GetPolarity(P3T175XDP_i3c_sensorhandle_t *pSensorHandle, enum Polarity * pBuffer);

/*! @brief       The interface function to set the polarity.
 *  @param[in]   pSensorHandle  handle to the sensor.
 *  @param[in]   epol holds the enum value
 *  @return      ::P3T175XDP_I3C_SetPolarity() returns the status .
 */
int32_t P3T175XDP_I3C_SetPolarity(P3T175XDP_i3c_sensorhandle_t *pSensorHandle, enum Polarity ePol);

/*! @brief       The interface function to get the fault queue value.
 *  @param[in]   pSensorHandle  handle to the sensor.
 *  @param[in]   pbuffer holds the value
 *  @return      ::P3T175XDP_I3C_GetFaultQueue() returns the status .
 */
int32_t P3T175XDP_I3C_GetFaultQueue(P3T175XDP_i3c_sensorhandle_t *pSensorHandle, enum FaultQueue * pBuffer);

/*! @brief       The interface function to set the fault queue.
 *  @param[in]   pSensorHandle  handle to the sensor.
 *  @param[in]   FQ holds the value
 *  @return      ::P3T175XDP_I3C_SetFaultQueue() returns the status .
 */
int32_t P3T175XDP_I3C_SetFaultQueue(P3T175XDP_i3c_sensorhandle_t *pSensorHandle, enum FaultQueue FQ);

/*! @brief       The interface function to set the conversion time.
 *  @param[in]   pSensorHandle  handle to the sensor.
 *  @param[in]   CT holds the value
 *  @return      ::P3T175XDP_I2C_SetConversionTime() returns the status .
 */
int32_t P3T175XDP_I3C_SetConversionTime(P3T175XDP_i3c_sensorhandle_t *pSensorHandle, enum ConversionTime CT);

/*! @brief       The interface function to get the conversion time.
 *  @param[in]   pSensorHandle  handle to the sensor.
 *  @param[in]   CT holds the value
 *  @return      ::P3T175XDP_I3C_GetConversionTime() returns the status .
 */
int32_t P3T175XDP_I3C_GetConversionTime(P3T175XDP_i3c_sensorhandle_t *pSensorHandle, enum ConversionTime * pBuffer);

/*! @brief       The interface function to set the one shot mode.
 *  @param[in]   pSensorHandle  handle to the sensor.
 *  @param[in]   buffer holds the value
 *  @return      ::P3T175XDP_I3C_GetOneShotMode() returns the status .
 */
int32_t P3T175XDP_I3C_GetOneShotMode(P3T175XDP_i3c_sensorhandle_t *pSensorHandle, enum TempOsMode * pBuffer);

/*! @brief       The interface function to set the OS.
 *  @param[in]   pSensorHandle  handle to the sensor.
 *  @param[in]   OS holds the value
 *  @return      ::P3T175XDP_I3C_SetOneShotMode() returns the status .
 */
int32_t P3T175XDP_I3C_SetOneShotMode(P3T175XDP_i3c_sensorhandle_t *pSensorHandle, enum TempOsMode OS);

#endif // P3T175XDP_H
