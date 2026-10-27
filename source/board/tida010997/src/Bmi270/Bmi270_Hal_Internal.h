/*
 * Copyright (c) 2026, Texas Instruments Incorporated
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * *  Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *
 * *  Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * *  Neither the name of Texas Instruments Incorporated nor the names of
 *    its contributors may be used to endorse or promote products derived
 *    from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 * THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR
 * CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS;
 * OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 * WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR
 * OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
 * EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/*!****************************************************************************
 *  \internal
 *  @file       Bmi270_Hal_Internal.h
 *  @brief      BMI270 HAL Internal Definitions
 *
 *  Internal register definitions and private function prototypes for BMI270.
 *
 *  <hr>
 ******************************************************************************/

#ifndef BMI270_HAL_INTERNAL_H
#define BMI270_HAL_INTERNAL_H

#include "Std_Types.h"

#ifdef __cplusplus
extern "C" {
#endif

#include "Bmi270_Hal.h"

/* BMI270 Register Addresses */
#define BMI270_REG_CHIP_ID         (0x00U)
#define BMI270_REG_ERR_REG         (0x02U)
#define BMI270_REG_STATUS          (0x03U)
#define BMI270_REG_DATA_0          (0x04U)
#define BMI270_REG_DATA_8          (0x0CU) /* Accel X LSB */
#define BMI270_REG_DATA_14         (0x12U) /* Gyro X LSB */
#define BMI270_REG_SENSORTIME_0    (0x18U)
#define BMI270_REG_EVENT           (0x1BU)
#define BMI270_REG_INT_STATUS_1    (0x1DU) /* Interrupt status (data-ready, etc.) */
#define BMI270_REG_INTERNAL_STATUS (0x21U)
#define BMI270_REG_FIFO_LENGTH_0   (0x24U) /* FIFO length LSB */
#define BMI270_REG_FIFO_LENGTH_1   (0x25U) /* FIFO length MSB */
#define BMI270_REG_FIFO_DATA       (0x26U) /* FIFO data */
#define BMI270_REG_ACC_CONF        (0x40U)
#define BMI270_REG_ACC_RANGE       (0x41U)
#define BMI270_REG_GYR_CONF        (0x42U)
#define BMI270_REG_GYR_RANGE       (0x43U)
#define BMI270_REG_FIFO_CONFIG_1   (0x49U) /* FIFO configuration */
#define BMI270_REG_INT1_IO_CTRL    (0x53U) /* INT1 pin control */
#define BMI270_REG_INT2_IO_CTRL    (0x54U) /* INT2 pin control */
#define BMI270_REG_INT_LATCH       (0x55U) /* Interrupt latch control */
#define BMI270_REG_INT1_MAP_FEAT   (0x56U) /* INT1 feature interrupt mapping */
#define BMI270_REG_INT2_MAP_FEAT   (0x57U) /* INT2 feature interrupt mapping */
#define BMI270_REG_INT_MAP_DATA    (0x58U) /* Data interrupt mapping */
#define BMI270_REG_INIT_CTRL       (0x59U)
#define BMI270_REG_INIT_DATA       (0x5EU)
#define BMI270_REG_PWR_CONF        (0x7CU)
#define BMI270_REG_PWR_CTRL        (0x7DU)
#define BMI270_REG_CMD             (0x7EU)

/* BMI270 Commands */
#define BMI270_CMD_SOFT_RESET (0xB6U)
#define BMI270_CMD_FIFO_FLUSH (0xB0U)

/* BMI270 Internal Status Register Bits */
#define BMI270_INTERNAL_STATUS_INIT_OK (0x01U)

/* BMI270 Status Register Data-Ready Bits */
#define BMI270_STATUS_DRDY_ACC (0x40U)
#define BMI270_STATUS_DRDY_GYR (0x80U)

/* BMI270 Power Control Register Bits */
#define BMI270_PWR_CTRL_AUX_EN  (0x01U)
#define BMI270_PWR_CTRL_GYR_EN  (0x02U)
#define BMI270_PWR_CTRL_ACC_EN  (0x04U)
#define BMI270_PWR_CTRL_TEMP_EN (0x08U)

/* SPI Read/Write Masks */
#define BMI270_SPI_READ_MASK  (0x80U)
#define BMI270_SPI_WRITE_MASK (0x7FU)

/* INT pin control register bits */
#define BMI270_INT_IO_CTRL_OUTPUT_EN   (0x01U) /* Output enable */
#define BMI270_INT_IO_CTRL_OUTPUT_MODE (0x02U) /* Output mode */
#define BMI270_INT_IO_CTRL_ACTIVE_HIGH (0x04U) /* Active high */

/* INT_MAP_DATA register bits */
#define BMI270_INT_MAP_DATA_DRDY_INT1      (0x04U) /* Data ready to INT1 */
#define BMI270_INT_MAP_DATA_DRDY_INT2      (0x08U) /* Data ready to INT2 */
#define BMI270_INT_MAP_DATA_FIFO_FULL_INT1 (0x10U)
#define BMI270_INT_MAP_DATA_FIFO_FULL_INT2 (0x20U)
#define BMI270_INT_MAP_DATA_FIFO_WM_INT1   (0x40U)
#define BMI270_INT_MAP_DATA_FIFO_WM_INT2   (0x80U)

/* INT_MAP_FEAT register bits */
#define BMI270_INT_MAP_FEAT_NO_MOTION_INT1  (0x01U)
#define BMI270_INT_MAP_FEAT_NO_MOTION_INT2  (0x02U)
#define BMI270_INT_MAP_FEAT_ANY_MOTION_INT1 (0x04U)
#define BMI270_INT_MAP_FEAT_ANY_MOTION_INT2 (0x08U)

/* FIFO_CONFIG_1 register bits */
#define BMI270_FIFO_CONFIG_ACCEL_EN (0x40U)
#define BMI270_FIFO_CONFIG_GYRO_EN  (0x80U)

/* Firmware data size */
#define BMI270_FIRMWARE_SIZE (8192U)

/* Number of dummy bytes in SPI read */
#define BMI270_SPI_DUMMY_BYTES (2U)

#ifdef __cplusplus
}
#endif

#endif /* BMI270_HAL_INTERNAL_H */
