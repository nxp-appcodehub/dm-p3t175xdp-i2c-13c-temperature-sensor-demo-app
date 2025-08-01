/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/**
 * @file frdmmcxn947.c
 * @brief The frdmmcxn947.c file defines GPIO pins and I2C CMSIS utilities for frdmmcxn947 board.
 */

#include <frdmmcxa153.h>

// I2C2 Pin Handles
gpioHandleKSDK_t D14 = {.base = GPIO3, .pinNumber = 28, .mask = 1 << (28), .clockName = kCLOCK_GateGPIO3, .portNumber = 3};
gpioHandleKSDK_t D15 = {.base = GPIO3, .pinNumber = 27, .mask = 1 << (27), .clockName = kCLOCK_GateGPIO3, .portNumber = 3};

gpioHandleKSDK_t ALERT = {.base = GPIO3, .pinNumber = 14, .mask = 1 << (14), .clockName = kCLOCK_GateGPIO3, .portNumber = 3};
gpioHandleKSDK_t D3 = {.base = GPIO3, .pinNumber = 0, .mask = 1 << (0), .clockName = kCLOCK_GateGPIO3, .portNumber = 3};

//I2C0/I3C Pin handle

gpioHandleKSDK_t SDA_PIN = {.base = GPIO1, .pinNumber = 8, .mask = 1 << (8), .irq = GPIO1_IRQn , .clockName = kCLOCK_GateGPIO1, .portNumber = 8};
gpioHandleKSDK_t SCL_PIN = {.base = GPIO1, .pinNumber = 9, .mask = 1 << (9), .irq = GPIO1_IRQn , .clockName = kCLOCK_GateGPIO1, .portNumber = 9};

// LPCXpresso55s69 Internal Peripheral Pin Definitions
gpioHandleKSDK_t RED_LED = {
    .base = GPIO3, .pinNumber = 12, .mask = 1 << (12), .clockName = kCLOCK_GateGPIO3, .portNumber = 3};
gpioHandleKSDK_t GREEN_LED = {
    .base = GPIO3, .pinNumber = 13, .mask = 1 << (13), .clockName = kCLOCK_GateGPIO3, .portNumber = 3};
gpioHandleKSDK_t BLUE_LED = {
    .base = GPIO3, .pinNumber = 0, .mask = 1 << (0), .clockName = kCLOCK_GateGPIO3, .portNumber = 3};

/*!
 * @brief Configures the system to WAIT power mode.
 *        API name used from Kinetis family to maintain compatibility.
 *
 * @param Power peripheral base address (dummy).
 * @return Configuration error code.
 */
status_t SMC_SetPowerModeWait(void *arg)
{
    // POWER_EnterSleep();

    return kStatus_Success;
}

/*!
 * @brief Configures the system to VLPR power mode.
 *        API name used from Kinetis family to maintain compatibility.
 *
 * @param Power peripheral base address (dummy).
 * @return Configuration error code.
 */
status_t SMC_SetPowerModeVlpr(void *arg)
{
    // POWER_EnterSleep();

    return kStatus_Success;
}

/*! @brief       Determines the Clock Frequency feature.
 *  @details     The Clock Frequecny computation API required by fsl_i2c_cmsis.c.
 *  @param[in]   void
 *  @Constraints None
 *  @Reentrant   Yes
 *  @return      uint32_t Returns the clock frequency .
 */
uint32_t LPI2C0_GetFreq(void)
{
    /* Attach peripheral clock */
    CLOCK_SetClockDiv(kCLOCK_DivLPI2C0, 1u);
    CLOCK_AttachClk(kFRO12M_to_LPI2C0);

    return CLOCK_GetLpi2cClkFreq();
}

/*! @brief       Determines the Clock Frequency feature.
 *  @details     The Clock Frequecny computation API required by fsl_spi_cmsis.c.
 *  @param[in]   void
 *  @Constraints None
 *  @Reentrant   Yes
 *  @return      uint32_t Returns the clock frequency .
 */
uint32_t LPSPI0_GetFreq(void)
{
    /* Attach peripheral clock */
    CLOCK_SetClockDiv(kCLOCK_DivLPSPI0, 1u);
    CLOCK_AttachClk(kFRO12M_to_LPSPI0);

    return CLOCK_GetLpspiClkFreq(0);
}
