/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef DIB_H_
#define DIB_H_

#include "p3t175xdp_i2c_drv.h"
#include "p3t175xdp_i3c_drv.h"

void p3t1035xuk_Handling(parse_vcom_t *vcom_msg);

#define p3t175xdp_init 0
#define p3t175xdp_Set_tLow_tHigh 1
#define p3t175xdp_Read_tempreatureLs 2
#define p3t175xdp_Read_tempreatureHs 3
#define p3t175xdp_checkFlag 4
#define p3t175xdp_clearFlag 5
#define p3t175xdp_Reset 6

#endif /* DIB_H_ */
