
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

#include "I2c_Hal.h"

/* ========================================================================== */
/*                           Private Macros                                   */
/* ========================================================================== */

#define I2C_HAL_TARGET_DEFAULT_ADDRESS (0x50U)
#define I2C_HAL_TARGET_DEFAULT_TX_BYTE (0x00U)
#define I2C_HAL_TARGET_INTR_MASK                                                                    \
    (DL_I2CT_INTERRUPT_RXFIFO_TRIGGER | DL_I2CT_INTERRUPT_TXFIFO_TRIGGER | DL_I2CT_INTERRUPT_STOP | \
     DL_I2CT_INTERRUPT_TIMEOUT_A | DL_I2CT_INTERRUPT_RXFIFO_OVERFLOW | DL_I2CT_INTERRUPT_TXFIFO_UNDERFLOW)
#define I2C_HAL_TARGET_DEFAULT_TCNTA (0x0FU)

/* ========================================================================== */
/*                       Private Function Prototypes                          */
/* ========================================================================== */

static uint32 I2c_Hal_TargetErrorProcessing(DL_UNICOMM_Inst_Regs *unicomm);
static void   I2c_Hal_TargetTxStart(I2c_Hal_TargetInstanceType *targetInstancePtr);
static void   I2c_Hal_TargetTxStop(I2c_Hal_TargetInstanceType *targetInstancePtr);
static void   I2c_Hal_TargetTxData(I2c_Hal_TargetInstanceType *targetInstancePtr);
static void   I2c_Hal_TargetRxStart(I2c_Hal_TargetInstanceType *targetInstancePtr);
static void   I2c_Hal_TargetRxStop(I2c_Hal_TargetInstanceType *targetInstancePtr);
static void   I2c_Hal_TargetRxData(I2c_Hal_TargetInstanceType *targetInstancePtr);

/* ========================================================================== */
/*                           Public Functions                                 */
/* ========================================================================== */

sint32 I2c_Hal_TargetInitParamsSetDefault(I2c_Hal_TargetInitParamsType *paramsPtr)
{
    sint32 status = I2C_HAL_ERROR_NONE;

#if I2C_HAL_CFG_ERROR_CHECK == STD_ON
    if (paramsPtr == NULL_PTR)
    {
        status = I2C_HAL_ERROR_INVALID_PARAMS;
    }
#endif /* I2C_HAL_CFG_ERROR_CHECK == STD_ON */

    if (status == I2C_HAL_ERROR_NONE)
    {
        paramsPtr->HwRegsPtr               = NULL_PTR;
        paramsPtr->ClockConfig.clockSel    = DL_I2CT_CLOCK_BUSCLK;
        paramsPtr->ClockConfig.divideRatio = DL_I2CT_CLOCK_DIVIDE_1;
        paramsPtr->OwnAddress              = I2C_HAL_TARGET_DEFAULT_ADDRESS;
        paramsPtr->AddressingMode          = I2C_HAL_ADDRESSING_MODE_7BIT;
        paramsPtr->UserArgsPtr             = NULL_PTR;
        paramsPtr->TcntA                   = I2C_HAL_TARGET_DEFAULT_TCNTA;
    }
    return status;
}

sint32 I2c_Hal_TargetInit(I2c_Hal_TargetInstanceType *targetInstancePtr, const I2c_Hal_TargetInitParamsType *paramsPtr)
{
    sint32 status = I2C_HAL_ERROR_NONE;

#if I2C_HAL_CFG_ERROR_CHECK == STD_ON
    if ((targetInstancePtr == NULL_PTR) || (paramsPtr == NULL_PTR))
    {
        status = I2C_HAL_ERROR_INVALID_PARAMS;
    }
#endif /* I2C_HAL_CFG_ERROR_CHECK == STD_ON */

    if (status == I2C_HAL_ERROR_NONE)
    {
        targetInstancePtr->HwRegsPtr              = paramsPtr->HwRegsPtr;
        targetInstancePtr->UserArgsPtr            = paramsPtr->UserArgsPtr;
        targetInstancePtr->TcntA                  = paramsPtr->TcntA;
        targetInstancePtr->TxBufferPtr            = NULL_PTR;
        targetInstancePtr->TxSizeInBytes          = 0U;
        targetInstancePtr->TxRemainingSizeInBytes = 0U;
        targetInstancePtr->TxUnderflowNotify      = TRUE;
        targetInstancePtr->RxBufferPtr            = NULL_PTR;
        targetInstancePtr->RxSizeInBytes          = 0U;
        targetInstancePtr->RxRemainingSizeInBytes = 0U;
        targetInstancePtr->RxOverflowNotify       = TRUE;

        DL_I2CT_reset(targetInstancePtr->HwRegsPtr);

        if (DL_I2CT_isPowerEnabled(targetInstancePtr->HwRegsPtr) == FALSE)
        {
            DL_I2CT_enablePower(targetInstancePtr->HwRegsPtr);
        }

        DL_UNICOMM_setIPMode(targetInstancePtr->HwRegsPtr, DL_UNICOMM_I2C_TARGET);
        DL_I2CT_disable(targetInstancePtr->HwRegsPtr);
        DL_I2CT_disableInterrupt(targetInstancePtr->HwRegsPtr, I2C_HAL_TARGET_INTR_MASK);
        DL_I2CT_clearInterruptStatus(targetInstancePtr->HwRegsPtr, I2C_HAL_TARGET_INTR_MASK);
        DL_I2CT_setClockConfig(targetInstancePtr->HwRegsPtr, (DL_I2CT_ClockConfig *)&paramsPtr->ClockConfig);

        /* Note: 10-bit addressing mode is not currently supported in target mode.
         * Only 7-bit addressing is supported. */
        DL_I2CT_setOwnAddress(targetInstancePtr->HwRegsPtr, paramsPtr->OwnAddress);
        DL_I2CT_flushTXFIFO(targetInstancePtr->HwRegsPtr);
        DL_I2CT_flushRXFIFO(targetInstancePtr->HwRegsPtr);
        DL_I2CT_setRXFIFOThreshold(targetInstancePtr->HwRegsPtr, DL_I2CT_RX_FIFO_LEVEL_NOT_EMPTY);
        DL_I2CT_setTXFIFOThreshold(targetInstancePtr->HwRegsPtr, DL_I2CT_TX_FIFO_LEVEL_EMPTY);
        DL_I2CT_setTimeoutACount(targetInstancePtr->HwRegsPtr, targetInstancePtr->TcntA);
        DL_I2CT_enableTimeoutA(targetInstancePtr->HwRegsPtr);
        DL_I2CT_enable(targetInstancePtr->HwRegsPtr);

        targetInstancePtr->CurrentState = I2C_HAL_STATE_READY;
    }
    return status;
}

sint32 I2c_Hal_TargetSubmitTxBuffer(I2c_Hal_TargetInstanceType *targetInstancePtr, const uint8 *bufferPtr,
                                    uint32 sizeInBytes)
{
    sint32 status = I2C_HAL_ERROR_NONE;

#if I2C_HAL_CFG_ERROR_CHECK == STD_ON
    if ((targetInstancePtr == NULL_PTR) || (bufferPtr == NULL_PTR))
    {
        status = I2C_HAL_ERROR_INVALID_PARAMS;
    }
#endif /* I2C_HAL_CFG_ERROR_CHECK == STD_ON */

    if (status == I2C_HAL_ERROR_NONE)
    {
        targetInstancePtr->TxBufferPtr            = bufferPtr;
        targetInstancePtr->TxSizeInBytes          = sizeInBytes;
        targetInstancePtr->TxRemainingSizeInBytes = sizeInBytes;
        targetInstancePtr->TxUnderflowNotify      = TRUE;
    }

    return status;
}

sint32 I2c_Hal_TargetSubmitRxBuffer(I2c_Hal_TargetInstanceType *targetInstancePtr, uint8 *bufferPtr, uint32 sizeInBytes)
{
    sint32 status = I2C_HAL_ERROR_NONE;

#if I2C_HAL_CFG_ERROR_CHECK == STD_ON
    if ((targetInstancePtr == NULL_PTR) || (bufferPtr == NULL_PTR))
    {
        status = I2C_HAL_ERROR_INVALID_PARAMS;
    }
#endif /* I2C_HAL_CFG_ERROR_CHECK == STD_ON */

    if (status == I2C_HAL_ERROR_NONE)
    {
        targetInstancePtr->RxBufferPtr            = bufferPtr;
        targetInstancePtr->RxSizeInBytes          = sizeInBytes;
        targetInstancePtr->RxRemainingSizeInBytes = sizeInBytes;
        targetInstancePtr->RxOverflowNotify       = TRUE;
    }

    return status;
}

sint32 I2c_Hal_TargetTransferStart(I2c_Hal_TargetInstanceType    *targetInstancePtr,
                                   I2c_Hal_TargetTransactionType *targetTransactionPtr)
{
    sint32 status = I2C_HAL_ERROR_NONE;

#if I2C_HAL_CFG_ERROR_CHECK == STD_ON
    if (targetInstancePtr == NULL_PTR)
    {
        status = I2C_HAL_ERROR_INVALID_PARAMS;
    }

    if ((status == I2C_HAL_ERROR_NONE) &&
        (targetTransactionPtr == NULL_PTR || targetTransactionPtr->BufferPtr == NULL_PTR))
    {
        status = I2C_HAL_ERROR_INVALID_PARAMS;
    }
#endif /* I2C_HAL_CFG_ERROR_CHECK == STD_ON */

    if (status == I2C_HAL_ERROR_NONE)
    {
        if (targetInstancePtr->CurrentState == I2C_HAL_STATE_READY)
        {
            DL_I2CT_disableInterrupt(targetInstancePtr->HwRegsPtr, I2C_HAL_TARGET_INTR_MASK);

            /* Flush RX and TX buffer of any prev transaction stale/garbage data */
            DL_I2CT_flushTXFIFO(targetInstancePtr->HwRegsPtr);
            DL_I2CT_flushRXFIFO(targetInstancePtr->HwRegsPtr);

            if ((targetTransactionPtr->TransferOptions & I2C_HAL_TARGET_TRANSFER_OPTION_TX) != 0)
            {
                I2c_Hal_TargetSubmitTxBuffer(targetInstancePtr, targetTransactionPtr->BufferPtr,
                                             targetTransactionPtr->SizeInBytes);
                /*
                    NOTE: this is a workaround. For the case when controller request data and target is to TX,
                    IP expects some data already in the TXFIFO otherwise it does not sends any interrupts.
                */
                I2c_Hal_TargetTxData(targetInstancePtr);
            }
            else if ((targetTransactionPtr->TransferOptions & I2C_HAL_TARGET_TRANSFER_OPTION_RX) != 0)
            {
                I2c_Hal_TargetSubmitRxBuffer(targetInstancePtr, targetTransactionPtr->BufferPtr,
                                             targetTransactionPtr->SizeInBytes);
            }

            DL_I2CT_clearInterruptStatus(targetInstancePtr->HwRegsPtr, I2C_HAL_TARGET_INTR_MASK);
            DL_I2CT_enableInterrupt(targetInstancePtr->HwRegsPtr, I2C_HAL_TARGET_INTR_MASK);
        }
        else
        {
            status = I2C_HAL_ERROR_HW_BUSY;
        }
    }

    return status;
}

sint32 I2c_Hal_TargetTransferStop(I2c_Hal_TargetInstanceType *targetInstancePtr)
{
    sint32 status = I2C_HAL_ERROR_NONE;

#if I2C_HAL_CFG_ERROR_CHECK == STD_ON
    if (targetInstancePtr == NULL_PTR)
    {
        status = I2C_HAL_ERROR_INVALID_PARAMS;
    }
#endif /* I2C_HAL_CFG_ERROR_CHECK == STD_ON */

    if (status == I2C_HAL_ERROR_NONE)
    {
        DL_I2CT_disableInterrupt(targetInstancePtr->HwRegsPtr, I2C_HAL_TARGET_INTR_MASK);
        DL_I2CT_clearInterruptStatus(targetInstancePtr->HwRegsPtr, I2C_HAL_TARGET_INTR_MASK);
        targetInstancePtr->CurrentState = I2C_HAL_STATE_READY;
    }

    return status;
}

sint32 I2c_Hal_GetTargetCurrentState(const I2c_Hal_TargetInstanceType *targetInstancePtr, I2c_Hal_StateType *statePtr)
{
    sint32 status = I2C_HAL_ERROR_NONE;

#if I2C_HAL_CFG_ERROR_CHECK == STD_ON
    if ((targetInstancePtr == NULL_PTR) || (statePtr == NULL_PTR))
    {
        status = I2C_HAL_ERROR_INVALID_PARAMS;
    }
#endif /* I2C_HAL_CFG_ERROR_CHECK == STD_ON */

    if (status == I2C_HAL_ERROR_NONE)
    {
        *statePtr = targetInstancePtr->CurrentState;
    }

    return status;
}

sint32 I2c_Hal_TargetDeInit(I2c_Hal_TargetInstanceType *targetInstancePtr)
{
    sint32 status = I2C_HAL_ERROR_NONE;

#if I2C_HAL_CFG_ERROR_CHECK == STD_ON
    if (targetInstancePtr == NULL_PTR)
    {
        status = I2C_HAL_ERROR_INVALID_PARAMS;
    }
#endif /* I2C_HAL_CFG_ERROR_CHECK == STD_ON */

    if (status == I2C_HAL_ERROR_NONE)
    {
        DL_I2CT_disableInterrupt(targetInstancePtr->HwRegsPtr, I2C_HAL_TARGET_INTR_MASK);
        DL_I2CT_disable(targetInstancePtr->HwRegsPtr);
        DL_UNICOMM_disablePower(targetInstancePtr->HwRegsPtr);
        DL_UNICOMM_reset(targetInstancePtr->HwRegsPtr);
        targetInstancePtr->CurrentState = I2C_HAL_STATE_UNCONFIGURED;
    }
    return status;
}

sint32 I2c_Hal_TargetTransferAbort(I2c_Hal_TargetInstanceType    *targetInstancePtr,
                                   I2c_Hal_TransactionStatusType *transferStatusPtr)
{
    sint32 status = I2C_HAL_ERROR_NONE;

#if I2C_HAL_CFG_ERROR_CHECK == STD_ON
    if (targetInstancePtr == NULL_PTR)
    {
        status = I2C_HAL_ERROR_INVALID_PARAMS;
    }
#endif /* I2C_HAL_CFG_ERROR_CHECK == STD_ON */

    if (status == I2C_HAL_ERROR_NONE)
    {
        DL_I2CT_disableInterrupt(targetInstancePtr->HwRegsPtr, I2C_HAL_TARGET_INTR_MASK);
        DL_I2CT_flushTXFIFO(targetInstancePtr->HwRegsPtr);
        DL_I2CT_flushRXFIFO(targetInstancePtr->HwRegsPtr);

        if (NULL_PTR != transferStatusPtr)
        {
            transferStatusPtr->ErrorCodeMask      = I2C_HAL_TRANSFER_ERROR_ABORT;
            transferStatusPtr->IsTransferComplete = FALSE;
            transferStatusPtr->RemainingSizeInBytes =
                targetInstancePtr->TxRemainingSizeInBytes + targetInstancePtr->RxRemainingSizeInBytes;
        }

        targetInstancePtr->TxBufferPtr            = NULL_PTR;
        targetInstancePtr->TxSizeInBytes          = 0U;
        targetInstancePtr->TxRemainingSizeInBytes = 0U;
        targetInstancePtr->RxBufferPtr            = NULL_PTR;
        targetInstancePtr->RxSizeInBytes          = 0U;
        targetInstancePtr->RxRemainingSizeInBytes = 0U;
        targetInstancePtr->CurrentState           = I2C_HAL_STATE_READY;
    }

    return status;
}

/* ========================================================================== */
/*                          Interrupt Handler                                 */
/* ========================================================================== */

void I2c_Hal_TargetInterruptHandler(I2c_Hal_TargetInstanceType *targetInstancePtr)
{
    if (targetInstancePtr != NULL_PTR)
    {
        DL_UNICOMM_Inst_Regs *unicomm       = targetInstancePtr->HwRegsPtr;
        uint32                errorCodeMask = I2c_Hal_TargetErrorProcessing(unicomm);

        if (errorCodeMask != I2C_HAL_TRANSFER_ERROR_NONE)
        {
            targetInstancePtr->CurrentState = I2C_HAL_STATE_READY;
            I2c_Hal_TargetErrorCallback(targetInstancePtr, errorCodeMask, targetInstancePtr->UserArgsPtr);
        }
        else
        {
            switch (DL_I2CT_getPendingInterrupt(unicomm))
            {
                case DL_I2CT_IIDX_RXFIFO_TRIGGER:
                    I2c_Hal_TargetTxStop(targetInstancePtr);
                    I2c_Hal_TargetRxStart(targetInstancePtr);
                    I2c_Hal_TargetRxData(targetInstancePtr);
                    break;

                case DL_I2CT_IIDX_TXFIFO_TRIGGER:
                    I2c_Hal_TargetRxStop(targetInstancePtr);
                    I2c_Hal_TargetTxStart(targetInstancePtr);
                    I2c_Hal_TargetTxData(targetInstancePtr);
                    break;

                case DL_I2CT_IIDX_STOP:
                    I2c_Hal_TargetRxStop(targetInstancePtr);
                    I2c_Hal_TargetTxStop(targetInstancePtr);
                    break;

                default:
                    break;
            }
        }
    }
}

/* ========================================================================== */
/*                          Private Functions                                 */
/* ========================================================================== */

static uint32 I2c_Hal_TargetErrorProcessing(DL_UNICOMM_Inst_Regs *unicomm)
{
    uint32 errorMask          = I2C_HAL_TRANSFER_ERROR_NONE;
    uint32 rawInterruptStatus = DL_I2CT_getRawInterruptStatus(
        unicomm, DL_I2CT_INTERRUPT_TIMEOUT_A | DL_I2CT_INTERRUPT_RXFIFO_OVERFLOW | DL_I2CT_INTERRUPT_TXFIFO_UNDERFLOW);

    if ((rawInterruptStatus & DL_I2CT_INTERRUPT_TIMEOUT_A) != 0U)
    {
        DL_I2CT_clearInterruptStatus(unicomm, DL_I2CT_INTERRUPT_TIMEOUT_A);
        errorMask |= I2C_HAL_TRANSFER_ERROR_CLOCK_LOW_TIMEOUT;
    }

    if ((rawInterruptStatus & DL_I2CT_INTERRUPT_RXFIFO_OVERFLOW) != 0U)
    {
        DL_I2CT_clearInterruptStatus(unicomm, DL_I2CT_INTERRUPT_RXFIFO_OVERFLOW);
        errorMask |= I2C_HAL_TRANSFER_ERROR_TARGET_RXFIFO_OVERFLOW;
    }

    if ((rawInterruptStatus & DL_I2CT_INTERRUPT_TXFIFO_UNDERFLOW) != 0U)
    {
        DL_I2CT_clearInterruptStatus(unicomm, DL_I2CT_INTERRUPT_TXFIFO_UNDERFLOW);
        errorMask |= I2C_HAL_TRANSFER_ERROR_TARGET_TXFIFO_UNDERFLOW;
    }

    return errorMask;
}

static void I2c_Hal_TargetRxStart(I2c_Hal_TargetInstanceType *targetInstancePtr)
{
    if (targetInstancePtr->CurrentState == I2C_HAL_STATE_READY)
    {
        targetInstancePtr->CurrentState     = I2C_HAL_STATE_RX;
        targetInstancePtr->RxOverflowNotify = TRUE;

        I2c_Hal_TargetRxStartCallback(targetInstancePtr, targetInstancePtr->UserArgsPtr);
    }
}

static void I2c_Hal_TargetRxStop(I2c_Hal_TargetInstanceType *targetInstancePtr)
{
    if (targetInstancePtr->CurrentState == I2C_HAL_STATE_RX)
    {
        uint8 *rxBufferPtr     = targetInstancePtr->RxBufferPtr;
        uint32 rxBytesReceived = (targetInstancePtr->RxSizeInBytes > targetInstancePtr->RxRemainingSizeInBytes)
                                     ? (targetInstancePtr->RxSizeInBytes - targetInstancePtr->RxRemainingSizeInBytes)
                                     : 0U;

        targetInstancePtr->RxBufferPtr            = NULL_PTR;
        targetInstancePtr->RxSizeInBytes          = 0U;
        targetInstancePtr->RxRemainingSizeInBytes = 0U;

        I2c_Hal_TargetRxCompleteCallback(targetInstancePtr, rxBufferPtr, rxBytesReceived,
                                         I2C_HAL_TARGET_COMPLETE_EVENT_STOP, targetInstancePtr->UserArgsPtr);

        targetInstancePtr->CurrentState = I2C_HAL_STATE_READY;
    }
}

static void I2c_Hal_TargetRxData(I2c_Hal_TargetInstanceType *targetInstancePtr)
{
    DL_UNICOMM_Inst_Regs *unicomm = targetInstancePtr->HwRegsPtr;
    uint8                 rxByte  = DL_I2CT_receiveData(unicomm);

    if ((targetInstancePtr->RxBufferPtr != NULL_PTR) && (targetInstancePtr->RxRemainingSizeInBytes > 0U))
    {
        uint32 offset = targetInstancePtr->RxSizeInBytes - targetInstancePtr->RxRemainingSizeInBytes;
        targetInstancePtr->RxBufferPtr[offset] = rxByte;
        targetInstancePtr->RxRemainingSizeInBytes--;

        if (targetInstancePtr->RxRemainingSizeInBytes == 0U)
        {
            uint8 *rxBufferPtr     = targetInstancePtr->RxBufferPtr;
            uint32 rxBytesReceived = targetInstancePtr->RxSizeInBytes;

            targetInstancePtr->RxBufferPtr            = NULL_PTR;
            targetInstancePtr->RxSizeInBytes          = 0U;
            targetInstancePtr->RxRemainingSizeInBytes = 0U;

            I2c_Hal_TargetRxCompleteCallback(targetInstancePtr, rxBufferPtr, rxBytesReceived,
                                             I2C_HAL_TARGET_COMPLETE_EVENT_RX_OVERFLOW, targetInstancePtr->UserArgsPtr);
        }
    }
    else
    {
        if (targetInstancePtr->RxOverflowNotify == TRUE)
        {
            targetInstancePtr->RxOverflowNotify = FALSE;
            uint32 errorMask                    = (targetInstancePtr->RxBufferPtr == NULL_PTR)
                                                      ? I2C_HAL_TRANSFER_ERROR_TARGET_NO_RX_BUFFER
                                                      : I2C_HAL_TRANSFER_ERROR_TARGET_RXFIFO_OVERFLOW;
            I2c_Hal_TargetErrorCallback(targetInstancePtr, errorMask, targetInstancePtr->UserArgsPtr);
        }
    }
}

static void I2c_Hal_TargetTxStart(I2c_Hal_TargetInstanceType *targetInstancePtr)
{
    if (targetInstancePtr->CurrentState == I2C_HAL_STATE_READY)
    {
        targetInstancePtr->CurrentState      = I2C_HAL_STATE_TX;
        targetInstancePtr->TxUnderflowNotify = TRUE;

        I2c_Hal_TargetTxStartCallback(targetInstancePtr, targetInstancePtr->UserArgsPtr);
    }
}

static void I2c_Hal_TargetTxStop(I2c_Hal_TargetInstanceType *targetInstancePtr)
{
    if (targetInstancePtr->CurrentState == I2C_HAL_STATE_TX)
    {
        const uint8 *txBufferPtr        = targetInstancePtr->TxBufferPtr;
        uint32       txBytesTransmitted = (targetInstancePtr->TxSizeInBytes > targetInstancePtr->TxRemainingSizeInBytes)
                                              ? (targetInstancePtr->TxSizeInBytes - targetInstancePtr->TxRemainingSizeInBytes)
                                              : 0U;

        targetInstancePtr->TxBufferPtr            = NULL_PTR;
        targetInstancePtr->TxSizeInBytes          = 0U;
        targetInstancePtr->TxRemainingSizeInBytes = 0U;

        I2c_Hal_TargetTxCompleteCallback(targetInstancePtr, txBufferPtr, txBytesTransmitted,
                                         I2C_HAL_TARGET_COMPLETE_EVENT_STOP, targetInstancePtr->UserArgsPtr);

        targetInstancePtr->CurrentState = I2C_HAL_STATE_READY;
    }
}

static void I2c_Hal_TargetTxData(I2c_Hal_TargetInstanceType *targetInstancePtr)
{
    DL_UNICOMM_Inst_Regs *unicomm = targetInstancePtr->HwRegsPtr;

    if ((targetInstancePtr->TxBufferPtr != NULL_PTR) && (targetInstancePtr->TxRemainingSizeInBytes > 0U))
    {
        uint32 offset = targetInstancePtr->TxSizeInBytes - targetInstancePtr->TxRemainingSizeInBytes;
        uint8  txByte = targetInstancePtr->TxBufferPtr[offset];
        targetInstancePtr->TxRemainingSizeInBytes--;

        DL_I2CT_transmitData(unicomm, txByte);

        if (targetInstancePtr->TxRemainingSizeInBytes == 0U)
        {
            const uint8 *txBuffer           = targetInstancePtr->TxBufferPtr;
            uint32       txBytesTransmitted = targetInstancePtr->TxSizeInBytes;

            targetInstancePtr->TxBufferPtr   = NULL_PTR;
            targetInstancePtr->TxSizeInBytes = 0U;

            I2c_Hal_TargetTxCompleteCallback(targetInstancePtr, txBuffer, txBytesTransmitted,
                                             I2C_HAL_TARGET_COMPLETE_EVENT_TX_UNDERFLOW,
                                             targetInstancePtr->UserArgsPtr);
        }
    }
    else
    {
        uint8 txByte = I2C_HAL_TARGET_DEFAULT_TX_BYTE;
        DL_I2CT_transmitData(unicomm, txByte);

        if (targetInstancePtr->TxUnderflowNotify == TRUE)
        {
            targetInstancePtr->TxUnderflowNotify = FALSE;
            uint32 errorMask                     = (targetInstancePtr->TxBufferPtr == NULL_PTR)
                                                       ? I2C_HAL_TRANSFER_ERROR_TARGET_NO_TX_BUFFER
                                                       : I2C_HAL_TRANSFER_ERROR_TARGET_TXFIFO_UNDERFLOW;
            I2c_Hal_TargetErrorCallback(targetInstancePtr, errorMask, targetInstancePtr->UserArgsPtr);
        }
    }
}

/* ========================================================================== */
/*                       Weak Callback Implementations                        */
/* ========================================================================== */

__WEAK void I2c_Hal_TargetRxStartCallback(I2c_Hal_TargetInstanceType *targetInstancePtr, void *userArgsPtr)
{
    (void)targetInstancePtr;
    (void)userArgsPtr;
}

__WEAK void I2c_Hal_TargetRxCompleteCallback(I2c_Hal_TargetInstanceType *targetInstancePtr, uint8 *rxBufferPtr,
                                             uint32 rxSizeInBytes, I2c_Hal_TargetCompleteEventType event,
                                             void *userArgsPtr)
{
    (void)targetInstancePtr;
    (void)rxBufferPtr;
    (void)rxSizeInBytes;
    (void)event;
    (void)userArgsPtr;
}

__WEAK void I2c_Hal_TargetTxStartCallback(I2c_Hal_TargetInstanceType *targetInstancePtr, void *userArgsPtr)
{
    (void)targetInstancePtr;
    (void)userArgsPtr;
}

__WEAK void I2c_Hal_TargetTxCompleteCallback(I2c_Hal_TargetInstanceType *targetInstancePtr, const uint8 *txBufferPtr,
                                             uint32 txSizeInBytes, I2c_Hal_TargetCompleteEventType event,
                                             void *userArgsPtr)
{
    (void)targetInstancePtr;
    (void)txBufferPtr;
    (void)txSizeInBytes;
    (void)event;
    (void)userArgsPtr;
}

__WEAK void I2c_Hal_TargetErrorCallback(I2c_Hal_TargetInstanceType *targetInstancePtr, uint32 errorCodeMask,
                                        void *userArgsPtr)
{
    (void)targetInstancePtr;
    (void)errorCodeMask;
    (void)userArgsPtr;
}
