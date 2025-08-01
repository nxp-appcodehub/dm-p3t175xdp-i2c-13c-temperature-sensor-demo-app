/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
/**
 * @file P3T175XDP.h
 * @brief This file contains the P3T175XDP Temperature Sensor register definitions, access macros etc
 */
#ifndef P3T175XDP_H_
#define P3T175XDP_H_
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
/**
 * @brief The P3T175XDP Register Definition types
 */
/**
 **
 **  @brief The P3T175XDP Sensor Internal Register Map.
 */

/*! @brief This structure defines the state of your input message*/

typedef enum
{
	STATE_IDLE,
	STATE_HEADER,
	STATE_DATA,
	STATE_FOOTER,
}IOStates_t;

/*! @brief This structure defines the input and output message via UART*/

typedef struct parse_vcom_t
{
	uint32_t isize;
	uint32_t osize;
	uint8_t *imsg;
	uint8_t *omsg;
	uint8_t itype;
	uint8_t otype;
}parse_vcom_t;


typedef struct
{
	uint8_t sensor_mode;
	uint8_t latch_mode;
	uint8_t conversion_rate;
	float tLOW;
	float tHIGH;
}config_params_sensor_t;

enum
{
    P3T175XDP_TEMP = 0x00,
    P3T175XDP_CONFIG = 0x01,
    P3T175XDP_Tlow = 0x02,
    P3T175XDP_Thigh = 0x03,
};

enum ThermostatMode
{
    P3T175XDP_TS_COMP = 0,            /*!< Comparator Mode. */
    P3T175XDP_TS_INT = 1,             /*!< Interrupt Mode. */
};

enum TempOperationalMode
{
    P3T175XDP_NORMAL_MODE = 0,     /*!< Continuous Conversion Mode. */
    P3T175XDP_SHUTDOWN_MODE = 1,      /*!< Shutdown Mode. */
};

enum TempOsMode
{
    P3T175XDP_OS_disable = 0,      /*!< one shot mode disable */
    P3T175XDP_OS_enable = 1,     /*!< One shot mode enable. */
};

enum FaultQueue
{
    P3T175XDP_FQ_1 = 0,
    P3T175XDP_FQ_2 = 1,
	P3T175XDP_FQ_4 = 2,
	P3T175XDP_FQ_6 = 3,
};

enum ConversionTime
{
    P3T175XDP_CT_27_5 = 0,
    P3T175XDP_CT_55  = 1,
	P3T175XDP_CT_110 = 2,
	P3T175XDP_CT_220 = 3,
};

enum Polarity
{
    P3T175XDP_POL_ACTIVE_LOW = 0,       /*!<  ALERT pin is active low */
    P3T175XDP_POL_ACTIVE_HIGH = 1,     /*!<  ALERT pin is active high */
};

#define GENERAL_CALL_ADDRESS			0x0
#define SENSOR_RESET_COMMAND			0x6
#define DUMMY_OFFSET					0xAA
#define MASK_DISABLE					0

#define P3T175XDP_REG_SIZE_BYTE		1
#define P3T175XDP_REG_SIZE_BYTES	2

#define P3T175XDP_CELCIUS_CONV_VAL	   0.0625

#define P3T175XDP_TEMP_MIN_VALUE    -40
#define P3T175XDP_TEMP_MAX_VALUE    125

#define P3T175XDP_TEMP_IGNORE_SHIFT			((uint16_t)4)

#define P3T175XDP_DEVICE_ADDRESS        (0x4C) /*!< Device Address Value. */

#define P3T175XDP_CONFIG_OS_MASK       		((uint16_t)0x80)
#define P3T175XDP_CONFIG_OS_SHIFT       		((uint16_t)7)
#define P3T175XDP_CONFIG_CONV_TIME_MASK       ((uint16_t)0x60)
#define P3T175XDP_CONFIG_CONV_TIME_SHIFT       ((uint16_t)5)
#define P3T175XDP_CONFIG_FQ_MASK       		((uint16_t)0x18)
#define P3T175XDP_CONFIG_FQ_SHIFT       	((uint16_t)3)
#define P3T175XDP_CONFIG_POL_MASK       	((uint16_t)0x04)
#define P3T175XDP_CONFIG_POL_SHIFT      	 ((uint16_t)2)
#define P3T175XDP_CONFIG_TM_MODE_MASK       ((uint16_t)0x02)
#define P3T175XDP_CONFIG_TM_MODE_SHIFT       ((uint16_t)1)
#define P3T175XDP_CONFIG_MODE_MASK       ((uint16_t)0x01)
#define P3T175XDP_CONFIG_MODE_SHIFT       ((uint16_t)0)

#define P3T175XDP_TEMP_NEGPOS_MASK       ((uint16_t)0x8000)
#define P3T175XDP_TEMP_NEGPOS_SHIFT       ((uint16_t)15)

#define P3T175XDP_MAX_THIGH_VALUE_CEL	127.9375
#define P3T175XDP_MIN_TLOW_VALUE_CEL	-75.00


#define FN_MODE_SHUTDWN					0
#define FN_MODE_ONE_SHOT				1
#define FN_MODE_CONTINUOUS				2

#define NON_LATCH_MODE					0
#define LATCH_MODE						1


#endif
