/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/*! File: frdm_stbi_P3T175XDP_shield.h
* @brief The frdm_stbi_P3T175XDP_shield.h file declares arduino pin mapping for frdm_stbi_P3T175XDP_shield expansion board.
*/

#ifndef _FRDM_STBI_P3T175XDP_SHIELD_H_
#define _FRDM_STBI_P3T175XDP_SHIELD_H_

/* The shield name */
#define SHIELD_NAME "FRDM-P3T175XDP"

// P3T175XDP Sensor Information
#define P3T175XDP_I2C_ADDR   0x4C

#define P3T175XDP_INT_IRQ      GPIO3_IRQn
#define P3T175XDP_INT_ISR      GPIO3_IRQHandler

#define EXAMPLE_LPI2C_DMA_BASEADDR DMA0
#define EXAMPLE_LPI2C_DMA_CLOCK    kCLOCK_GateDMA

#endif /* _FRDM_STBI_P3T175XDP_SHIELD_H_ */
