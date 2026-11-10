// This file is AUTO GENERATED, DO NOT EDIT manually

/*
 * Copyright (c) 2025, Texas Instruments Incorporated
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

#ifndef I2C_HAL_REG_H
#define I2C_HAL_REG_H

#ifdef __cplusplus
extern "C" {
#endif

#include "Common_Hal.h"
#include "I2c_Hal.h"

/* ========================================================================== */
/*                      Private Definitions and Macros                        */
/* ========================================================================== */

#define I2C_HAL_TARGET_DEFAULT_ADDRESS (0x55U)

#define I2C_HAL_CONTROLLER_INPUT_CLOCK_FREQ_HZ (100000000U) /* 100 MHz */

/** I2C Device modes */
#define I2C_HAL_DEVICE_MODE_TARGET     (0U) /* Target device mode */
#define I2C_HAL_DEVICE_MODE_CONTROLLER (1U) /* Controller device mode */

/** I2C Operating modes */
#define I2C_HAL_OPERATING_MODE_TRANSMIT_VAL (0U)                       /* I2C Transmit Mode */
#define I2C_HAL_OPERATING_MODE_RECEIVE_VAL  (I2C_IC_DATA_CMD_CMD_MASK) /* I2C Receive Mode */

/** I2C Transfer Settings */
#define I2C_HAL_CONTROLLER_SEND_STOP (I2C_IC_DATA_CMD_STOP_MASK) /* Mask for Controller to send STOP condition */
#define I2C_HAL_CONTROLLER_SEND_RESTART \
    (I2C_IC_DATA_CMD_RESTART_MASK) /* Mask for Controller to send RESTART condition */

/** Mask for all I2C interrupts */
#define I2C_HAL_INTERRUPT_ALL (0xFFFFFFFFU)

/** Mask to clear the combined interrupt, all individual interrupts and transfer terminate sources */
#define I2C_HAL_INTERRUPT_CLEAR_ALL (I2C_IC_INTR_CLR_CLR_INTR_MASK)

/** Maximum value for I2C high-speed controller address code */
#define I2C_HAL_HS_CONTROLLER_CODE_MAX (I2C_IC_HS_CADDR_IC_HS_CAR_MASK)

/** I2C FIFO depth and threshold levels */
#define I2C_HAL_FIFO_DEPTH             (32U)
#define I2C_HAL_FIFO_THRESHOLD_HALF    (I2C_HAL_FIFO_DEPTH / 2U)
#define I2C_HAL_FIFO_THRESHOLD_LEVEL_1 (1U)

/** Minimum SCL Period values */
#define I2C_HAL_STANDARD_MODE_MIN_SCL_HIGH_TIME_NS         (4000U)
#define I2C_HAL_STANDARD_MODE_MIN_SCL_LOW_TIME_NS          (4700U)
#define I2C_HAL_FAST_MODE_MIN_SCL_HIGH_TIME_NS             (600U)
#define I2C_HAL_FAST_MODE_MIN_SCL_LOW_TIME_NS              (1300U)
#define I2C_HAL_FAST_PLUS_MODE_MIN_SCL_HIGH_TIME_NS        (260U)
#define I2C_HAL_FAST_PLUS_MODE_MIN_SCL_LOW_TIME_NS         (500U)
#define I2C_HAL_HIGH_SPEED_MODE_100PF_MIN_SCL_HIGH_TIME_NS (60U)
#define I2C_HAL_HIGH_SPEED_MODE_100PF_MIN_SCL_LOW_TIME_NS  (120U)

/** I2C Interrupt Masks */
#define I2C_HAL_CONTROLLER_TRANSMIT_INTR_MASK \
    (I2C_IC_INTR_MASK_M_TX_EMPTY_MASK | I2C_IC_INTR_MASK_M_STOP_DET_MASK | I2C_HAL_CONTROLLER_INTR_ERROR_MASK)
#define I2C_HAL_CONTROLLER_RECEIVE_INTR_MASK \
    (I2C_IC_INTR_MASK_M_RX_FULL_MASK | I2C_IC_INTR_MASK_M_STOP_DET_MASK | I2C_HAL_CONTROLLER_INTR_ERROR_MASK)
#define I2C_HAL_CONTROLLER_INTR_ERROR_MASK                                             \
    (I2C_IC_INTR_MASK_M_TX_TRMNT_MASK | I2C_IC_INTR_MASK_M_SCL_STUCK_AT_LOW_MASK |     \
     I2C_IC_INTR_MASK_M_SCL_STUCK_AT_LOW_MAX_MASK | I2C_IC_INTR_MASK_M_RX_UNDER_MASK | \
     I2C_IC_INTR_MASK_M_TX_OVER_MASK)
#define I2C_HAL_TARGET_INTR_MASK                                                                           \
    (I2C_IC_INTR_MASK_M_RX_FULL_MASK | I2C_IC_INTR_MASK_M_STOP_DET_MASK | I2C_IC_INTR_MASK_M_RD_REQ_MASK | \
     I2C_HAL_TARGET_INTR_ERROR_MASK)
#define I2C_HAL_TARGET_INTR_ERROR_MASK \
    (I2C_IC_INTR_MASK_M_TX_TRMNT_MASK | I2C_IC_INTR_MASK_M_SCL_STUCK_AT_LOW_MASK | I2C_IC_INTR_MASK_M_RX_OVER_MASK)

/* ========================================================================== */
/*                            Private Typedefs                                */
/* ========================================================================== */

/** I2C Controller Clock Period Configuration parameters */
typedef struct
{
    uint32 SclLowCount;  /**< SCL Low time in ic_clk ticks */
    uint32 SclHighCount; /**< SCL High time in ic_clk ticks */
} I2c_Hal_ControllerClockParamsType;

/** I2C transfer terminate sources */
typedef enum
{
    I2C_HAL_TERMINATE_SOURCE_USER_TERMINATE = 0U,
    I2C_HAL_TERMINATE_SOURCE_CONTROLLER_NACK_7B_ADDR,
    I2C_HAL_TERMINATE_SOURCE_CONTROLLER_NACK_10B_ADDR,
    I2C_HAL_TERMINATE_SOURCE_CONTROLLER_NACK_DATA,
    I2C_HAL_TERMINATE_SOURCE_CONTROLLER_HS_CODE_ACK,
    I2C_HAL_TERMINATE_SOURCE_CONTROLLER_START_BYTE_ACK,
    I2C_HAL_TERMINATE_SOURCE_CONTROLLER_DISABLED,
    I2C_HAL_TERMINATE_SOURCE_ARBITRATION_LOST,
    I2C_HAL_TERMINATE_SOURCE_SDA_LOW_TIMEOUT,
    I2C_HAL_TERMINATE_SOURCE_TARGET_FLUSH_TXFIFO,
    I2C_HAL_TERMINATE_SOURCE_TARGET_READ_INTX
} I2c_Hal_TerminateSourceType;

/** Count of I2C transfer terminate source types */
#define I2C_HAL_TERMINATE_SOURCE_TYPE_COUNT ((uint32)I2C_HAL_TERMINATE_SOURCE_TARGET_READ_INTX + 1U)

/* ========================================================================== */
/*                           Private Variables                                */
/* ========================================================================== */

/** Register Field value mapping for the I2C Speed Modes */
extern const uint32 I2c_Hal_SpeedMap[I2C_HAL_SPEED_TYPE_COUNT];

/* ========================================================================== */
/*                           Private Functions                                */
/* ========================================================================== */

/**
 *  Reset an I2C HW instance
 *
 *  When the soft reset is asserted, following occurs:
 *     - Resets all control registers.
 *     - Resets all status bits in the interrupt status register.
 *     - Resets all FSM and associated control logic.
 *     - The TX FIFO and RX FIFO gets flushed.
 *     - Resets SCL clock generation.
 *     - SCL and SDA line is released.
 */
LOCAL_INLINE void I2c_Hal_Reset(I2C_Regs* hwRegsPtr)
{
    Common_Hal_Reg32SetBits(&hwRegsPtr->IC_RESET_CTRL, I2C_IC_RESET_CTRL_SOFT_RESET_MASK);
}

LOCAL_INLINE void I2c_Hal_Enable(I2C_Regs* hwRegsPtr)
{
    Common_Hal_Reg32SetBits(&hwRegsPtr->IC_ENABLE, I2C_IC_ENABLE_ENABLE_MASK);
}

LOCAL_INLINE void I2c_Hal_Disable(I2C_Regs* hwRegsPtr)
{
    Common_Hal_Reg32ClearBits(&hwRegsPtr->IC_ENABLE, I2C_IC_ENABLE_ENABLE_MASK);
}

LOCAL_INLINE boolean I2c_Hal_IsEnabled(const I2C_Regs* hwRegsPtr)
{
    return ((hwRegsPtr->IC_ENABLE & I2C_IC_ENABLE_ENABLE_MASK) != 0U) ? TRUE : FALSE;
}

LOCAL_INLINE boolean I2c_Hal_IsControllerMode(const I2C_Regs* hwRegsPtr)
{
    uint32 opMode =
        Common_Hal_Reg32FldExtract(&hwRegsPtr->IC_CTRL, I2C_IC_CTRL_IC_OP_MODE_OFS, I2C_IC_CTRL_IC_OP_MODE_MASK);
    return (opMode == I2C_HAL_DEVICE_MODE_CONTROLLER) ? TRUE : FALSE;
}

LOCAL_INLINE void I2c_Hal_BlockTxCmd(I2C_Regs* hwRegsPtr)
{
    Common_Hal_Reg32SetBits(&hwRegsPtr->IC_ENABLE, I2C_IC_ENABLE_TX_CMD_BLOCK_MASK);
}

LOCAL_INLINE void I2c_Hal_UnblockTxCmd(I2C_Regs* hwRegsPtr)
{
    Common_Hal_Reg32ClearBits(&hwRegsPtr->IC_ENABLE, I2C_IC_ENABLE_TX_CMD_BLOCK_MASK);
}

LOCAL_INLINE void I2c_Hal_EnableInterrupt(I2C_Regs* hwRegsPtr, uint32 interruptMask)
{
    Common_Hal_Reg32SetBits(&hwRegsPtr->IC_INTR_MASK, interruptMask);
}

LOCAL_INLINE void I2c_Hal_DisableInterrupt(I2C_Regs* hwRegsPtr, uint32 interruptMask)
{
    Common_Hal_Reg32ClearBits(&hwRegsPtr->IC_INTR_MASK, interruptMask);
}

LOCAL_INLINE void I2c_Hal_SetControllerMode(I2C_Regs* hwRegsPtr)
{
    Common_Hal_Reg32FldInsert(&hwRegsPtr->IC_CTRL, I2C_HAL_DEVICE_MODE_CONTROLLER, I2C_IC_CTRL_IC_OP_MODE_OFS,
                              I2C_IC_CTRL_IC_OP_MODE_MASK);
}

LOCAL_INLINE void I2c_Hal_SetTargetMode(I2C_Regs* hwRegsPtr)
{
    Common_Hal_Reg32FldInsert(&hwRegsPtr->IC_CTRL, I2C_HAL_DEVICE_MODE_TARGET, I2C_IC_CTRL_IC_OP_MODE_OFS,
                              I2C_IC_CTRL_IC_OP_MODE_MASK);
}

LOCAL_INLINE void I2c_Hal_SetSpeed(I2C_Regs* hwRegsPtr, uint32 speed)
{
    Common_Hal_Reg32FldInsert(&hwRegsPtr->IC_CTRL, speed, I2C_IC_CTRL_SPEED_OFS, I2C_IC_CTRL_SPEED_MASK);
}

LOCAL_INLINE void I2c_Hal_SetOwnAddress(I2C_Regs* hwRegsPtr, uint32 address)
{
    Common_Hal_RegWr32(&hwRegsPtr->IC_DAR, address);
}

LOCAL_INLINE void I2c_Hal_SetHSControllerCode(I2C_Regs* hwRegsPtr, uint8 controllerCode)
{
    Common_Hal_RegWr8((volatile uint8*)&hwRegsPtr->IC_HS_CADDR, controllerCode);
}

LOCAL_INLINE void I2c_Hal_SetTxFIFOThreshold(I2C_Regs* hwRegsPtr, uint32 threshold)
{
    Common_Hal_RegWr32(&hwRegsPtr->IC_TX_TL, threshold - 1U);
}

LOCAL_INLINE void I2c_Hal_SetRxFIFOThreshold(I2C_Regs* hwRegsPtr, uint32 threshold)
{
    Common_Hal_RegWr32(&hwRegsPtr->IC_RX_TL, threshold - 1U);
}

LOCAL_INLINE void I2c_Hal_ControllerSetAddressingMode(I2C_Regs* hwRegsPtr, I2c_Hal_AddressingModeType mode)
{
    if (mode == I2C_HAL_ADDRESSING_MODE_10BIT)
    {
        Common_Hal_Reg32SetBits(&hwRegsPtr->IC_TAR, I2C_IC_TAR_IC_10BITADDR_CTRLR_MASK);
    }
    else
    {
        Common_Hal_Reg32ClearBits(&hwRegsPtr->IC_TAR, I2C_IC_TAR_IC_10BITADDR_CTRLR_MASK);
    }
}

LOCAL_INLINE void I2c_Hal_TargetSetAddressingMode(I2C_Regs* hwRegsPtr, I2c_Hal_AddressingModeType mode)
{
    if (mode == I2C_HAL_ADDRESSING_MODE_10BIT)
    {
        Common_Hal_Reg32SetBits(&hwRegsPtr->IC_CTRL, I2C_IC_CTRL_IC_10BITADDR_TGT_MASK);
    }
    else
    {
        Common_Hal_Reg32ClearBits(&hwRegsPtr->IC_CTRL, I2C_IC_CTRL_IC_10BITADDR_TGT_MASK);
    }
}

LOCAL_INLINE void I2c_Hal_SetTargetAddress(I2C_Regs* hwRegsPtr, uint32 address)
{
    Common_Hal_Reg32FldInsert(&hwRegsPtr->IC_TAR, address, I2C_IC_TAR_IC_TAR_OFS, I2C_IC_TAR_IC_TAR_MASK);
}

LOCAL_INLINE uint32 I2c_Hal_GetTargetAddress(const I2C_Regs* hwRegsPtr)
{
    return Common_Hal_Reg32FldExtract(&hwRegsPtr->IC_TAR, I2C_IC_TAR_IC_TAR_OFS, I2C_IC_TAR_IC_TAR_MASK);
}

LOCAL_INLINE uint32 I2c_Hal_GetStatus(const I2C_Regs* hwRegsPtr, uint32 mask)
{
    return Common_Hal_RegRd32(&hwRegsPtr->IC_STATUS) & mask;
}

LOCAL_INLINE uint32 I2c_Hal_GetRawInterruptStatus(const I2C_Regs* hwRegsPtr, uint32 interruptMask)
{
    return Common_Hal_RegRd32(&hwRegsPtr->IC_INTR_RAW_STAT) & interruptMask;
}

LOCAL_INLINE uint32 I2c_Hal_GetInterruptStatus(const I2C_Regs* hwRegsPtr, uint32 interruptMask)
{
    return Common_Hal_RegRd32(&hwRegsPtr->IC_INTR_STAT) & interruptMask;
}

LOCAL_INLINE void I2c_Hal_ClearInterruptStatus(I2C_Regs* hwRegsPtr, uint32 interruptMask)
{
    Common_Hal_RegWr32(&hwRegsPtr->IC_INTR_CLR, interruptMask);
}

LOCAL_INLINE boolean I2c_Hal_IsTxFIFOFull(const I2C_Regs* hwRegsPtr)
{
    return ((Common_Hal_Reg32FldExtract(&hwRegsPtr->IC_STATUS, I2C_IC_STATUS_TFNF_OFS, I2C_IC_STATUS_TFNF_MASK) == 0U)
                ? TRUE
                : FALSE);
}

LOCAL_INLINE boolean I2c_Hal_IsRxFIFOFull(const I2C_Regs* hwRegsPtr)
{
    return ((Common_Hal_Reg32FldExtract(&hwRegsPtr->IC_STATUS, I2C_IC_STATUS_RFF_OFS, I2C_IC_STATUS_RFF_MASK) == 1U)
                ? TRUE
                : FALSE);
}

LOCAL_INLINE boolean I2c_Hal_IsTxFIFOEmpty(const I2C_Regs* hwRegsPtr)
{
    return ((Common_Hal_Reg32FldExtract(&hwRegsPtr->IC_STATUS, I2C_IC_STATUS_TFE_OFS, I2C_IC_STATUS_TFE_MASK) == 1U)
                ? TRUE
                : FALSE);
}

LOCAL_INLINE boolean I2c_Hal_IsRxFIFOEmpty(const I2C_Regs* hwRegsPtr)
{
    return ((Common_Hal_Reg32FldExtract(&hwRegsPtr->IC_STATUS, I2C_IC_STATUS_RFNE_OFS, I2C_IC_STATUS_RFNE_MASK) == 0U)
                ? TRUE
                : FALSE);
}

LOCAL_INLINE void I2c_Hal_WriteDataCmd(I2C_Regs* hwRegsPtr, uint32 dataCmd)
{
    Common_Hal_RegWr32(&hwRegsPtr->IC_DATA_CMD, dataCmd);
}

LOCAL_INLINE uint8 I2c_Hal_ReadData(const I2C_Regs* hwRegsPtr)
{
    return (
        (uint8)Common_Hal_Reg32FldExtract(&hwRegsPtr->IC_DATA_CMD, I2C_IC_DATA_CMD_DAT_OFS, I2C_IC_DATA_CMD_DAT_MASK));
}

LOCAL_INLINE void I2c_Hal_CalculateSclCount(uint32 clockFrequencyHz, I2c_Hal_SpeedType speed,
                                            I2c_Hal_ControllerClockParamsType* clockParamsPtr)
{
    uint32 lowCount      = I2C_HAL_SCL_LOW_PERIOD;
    uint32 highCount     = I2C_HAL_SCL_HIGH_PERIOD;
    uint32 clockPeriodNs = 1000000000U / clockFrequencyHz;

    switch (speed)
    {
        case I2C_HAL_SPEED_STANDARD:
            lowCount = (I2C_HAL_STANDARD_MODE_MIN_SCL_LOW_TIME_NS + clockPeriodNs - 1U) /
                       clockPeriodNs; /* ((n+d-1)/d) to get the ceil of n/d */
            highCount = (I2C_HAL_STANDARD_MODE_MIN_SCL_HIGH_TIME_NS + clockPeriodNs - 1U) / clockPeriodNs;
            break;

        case I2C_HAL_SPEED_FAST:
            lowCount  = (I2C_HAL_FAST_MODE_MIN_SCL_LOW_TIME_NS + clockPeriodNs - 1U) / clockPeriodNs;
            highCount = (I2C_HAL_FAST_MODE_MIN_SCL_HIGH_TIME_NS + clockPeriodNs - 1U) / clockPeriodNs;
            break;

        case I2C_HAL_SPEED_FAST_PLUS:
            lowCount  = (I2C_HAL_FAST_PLUS_MODE_MIN_SCL_LOW_TIME_NS + clockPeriodNs - 1U) / clockPeriodNs;
            highCount = (I2C_HAL_FAST_PLUS_MODE_MIN_SCL_HIGH_TIME_NS + clockPeriodNs - 1U) / clockPeriodNs;
            break;

        case I2C_HAL_SPEED_HIGH_SPEED:
            lowCount  = (I2C_HAL_HIGH_SPEED_MODE_100PF_MIN_SCL_LOW_TIME_NS + clockPeriodNs - 1U) / clockPeriodNs;
            highCount = (I2C_HAL_HIGH_SPEED_MODE_100PF_MIN_SCL_HIGH_TIME_NS + clockPeriodNs - 1U) / clockPeriodNs;
            break;

        default:
            break;
    }

    clockParamsPtr->SclLowCount  = lowCount;
    clockParamsPtr->SclHighCount = highCount;
}

LOCAL_INLINE void I2c_Hal_SetClockPeriod(I2C_Regs* hwRegsPtr, uint32 clockFrequencyHz, I2c_Hal_SpeedType speed,
                                         I2c_Hal_ControllerClockParamsType* clockParamsPtr)
{
    I2c_Hal_CalculateSclCount(clockFrequencyHz, speed, clockParamsPtr);

    if (speed == I2C_HAL_SPEED_HIGH_SPEED)
    {
        Common_Hal_RegWr32(&hwRegsPtr->IC_HS_SCL_LCNT, clockParamsPtr->SclLowCount);
        Common_Hal_RegWr32(&hwRegsPtr->IC_HS_SCL_HCNT, clockParamsPtr->SclHighCount);
    }
    else
    {
        Common_Hal_RegWr32(&hwRegsPtr->IC_SCL_LCNT, clockParamsPtr->SclLowCount);
        Common_Hal_RegWr32(&hwRegsPtr->IC_SCL_HCNT, clockParamsPtr->SclHighCount);
    }
}

LOCAL_INLINE void I2c_Hal_TerminateTransfer(I2C_Regs* hwRegsPtr)
{
    Common_Hal_Reg32SetBits(&hwRegsPtr->IC_ENABLE, I2C_IC_ENABLE_TERMINATE_MASK);
}

LOCAL_INLINE uint32 I2c_Hal_GetTransmitTerminateSource(const I2C_Regs* hwRegsPtr)
{
    return Common_Hal_RegRd32(&hwRegsPtr->IC_TX_TRMNT_SOURCE);
}

LOCAL_INLINE uint32 I2c_Hal_GetTxBytesFlushed(const I2C_Regs* hwRegsPtr)
{
    return Common_Hal_Reg32FldExtract(&hwRegsPtr->IC_TX_TRMNT_SOURCE, I2C_IC_TX_TRMNT_SOURCE_TX_FLUSH_CNT_OFS,
                                      I2C_IC_TX_TRMNT_SOURCE_TX_FLUSH_CNT_MASK);
}

LOCAL_INLINE void I2c_Hal_HoldBusOnRxFIFOFull(I2C_Regs* hwRegsPtr)
{
    Common_Hal_Reg32SetBits(&hwRegsPtr->IC_CTRL, I2C_IC_CTRL_RX_FIFO_FULL_HLD_CTRL_MASK);
}

#ifdef __cplusplus
}
#endif

#endif /* I2C_HAL_REG_H */
