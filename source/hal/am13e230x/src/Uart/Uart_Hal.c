
/*
 * Copyright (c) 2024, Texas Instruments Incorporated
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

#include "Uart_Hal.h"
#include "dl_unicommuart.h"
#include "dl_dma.h"

/* ========================================================================== */
/*                 Private Definitions and Macros                             */
/* ========================================================================== */

#define UART_HAL_RX_ERROR_INTR_MASK                                                                     \
    (DL_UART_INTERRUPT_OVERRUN_ERROR | DL_UART_INTERRUPT_BREAK_ERROR | DL_UART_INTERRUPT_PARITY_ERROR | \
     DL_UART_INTERRUPT_FRAMING_ERROR | DL_UART_INTERRUPT_NOISE_ERROR)
#define UART_HAL_IP_CLOCK_FREQ       (100000000U)
#define UART_HAL_INVALID_CHANNEL_NUM (0xFFFFFFFFU)

/* ========================================================================== */
/*                 Private Typedefs                                           */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Function Prototype                                 */
/* ========================================================================== */

static void        Uart_Hal_ReceiveTillFifoEmptyOrDataOver(Uart_Hal_InstanceType* instancePtr);
static void        Uart_Hal_TransmitRemainingBytes(Uart_Hal_InstanceType* instancePtr);
static inline void Uart_Hal_RxCompleteHandler(Uart_Hal_InstanceType* instancePtr, Uart_Hal_RxStatusType* rxClptStatus);
static DL_DMA_TRIGGER_SOURCE Uart_Hal_GetDmaTxTriggerSrc(Uart_Hal_InstanceType* instancePtr);
static DL_DMA_TRIGGER_SOURCE Uart_Hal_GetDmaRxTriggerSrc(Uart_Hal_InstanceType* instancePtr);
/* ========================================================================== */
/*                 Private Variable Declaration                               */
/* ========================================================================== */

static const DL_UART_FLOW_CONTROL Uart_Hal_DL_FlowControlMap[UART_HAL_FLOWCONTROL_TYPE_COUNT] = {
    [UART_HAL_FLOWCONTROL_NONE]    = DL_UART_FLOW_CONTROL_NONE,
    [UART_HAL_FLOWCONTROL_RTS]     = DL_UART_FLOW_CONTROL_RTS,
    [UART_HAL_FLOWCONTROL_CTS]     = DL_UART_FLOW_CONTROL_CTS,
    [UART_HAL_FLOWCONTROL_RTS_CTS] = DL_UART_FLOW_CONTROL_RTS_CTS,
};

/* Parity mapping array */
static const DL_UART_PARITY Uart_Hal_DL_ParityMap[UART_HAL_PARITY_TYPE_COUNT] = {
    [UART_HAL_PARITY_NONE]       = DL_UART_PARITY_NONE,
    [UART_HAL_PARITY_EVEN]       = DL_UART_PARITY_EVEN,
    [UART_HAL_PARITY_ODD]        = DL_UART_PARITY_ODD,
    [UART_HAL_PARITY_STICK_ONE]  = DL_UART_PARITY_STICK_ONE,
    [UART_HAL_PARITY_STICK_ZERO] = DL_UART_PARITY_STICK_ZERO,
};

/* Word length mapping array */
static const DL_UART_WORD_LENGTH Uart_Hal_DL_WordLengthMap[UART_HAL_DATASIZE_TYPE_COUNT] = {
    [UART_HAL_DATASIZE_5_BITS] = DL_UART_WORD_LENGTH_5_BITS,
    [UART_HAL_DATASIZE_6_BITS] = DL_UART_WORD_LENGTH_6_BITS,
    [UART_HAL_DATASIZE_7_BITS] = DL_UART_WORD_LENGTH_7_BITS,
    [UART_HAL_DATASIZE_8_BITS] = DL_UART_WORD_LENGTH_8_BITS,
};

/* Stop bits mapping array */
static const DL_UART_STOP_BITS Uart_Hal_DL_StopBitsMap[UART_HAL_STOPBITS_TYPE_COUNT] = {
    [UART_HAL_STOPBITS_ONE] = DL_UART_STOP_BITS_ONE,
    [UART_HAL_STOPBITS_TWO] = DL_UART_STOP_BITS_TWO,
};

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

sint32 Uart_Hal_InitParamsSetDefault(Uart_Hal_InitParamsType* paramsPtr)
{
    sint32 status;

    status = UART_HAL_ERROR_NONE;
#if UART_HAL_CFG_ERROR_CHECK == STD_ON
    if (NULL_PTR == paramsPtr)
    {
        status = UART_HAL_ERROR_INVALID_PARAMS;
    }
#endif /* UART_HAL_CFG_ERROR_CHECK == STD_ON */

    if (UART_HAL_ERROR_NONE == status)
    {
        paramsPtr->HwRegsPtr               = NULL_PTR;
        paramsPtr->UserArgsPtr             = NULL_PTR;
        paramsPtr->FlowControl             = UART_HAL_FLOWCONTROL_NONE;
        paramsPtr->Parity                  = UART_HAL_PARITY_NONE;
        paramsPtr->WordLength              = UART_HAL_DATASIZE_8_BITS;
        paramsPtr->StopBits                = UART_HAL_STOPBITS_ONE;
        paramsPtr->BaudRateBps             = 9600U;
        paramsPtr->DivideRatio             = DL_UART_CLOCK_DIVIDE_RATIO_1;
        paramsPtr->RxDmaInstance           = NULL_PTR;
        paramsPtr->RxDmaChannel            = UART_HAL_INVALID_CHANNEL_NUM;
        paramsPtr->TxDmaInstance           = NULL_PTR;
        paramsPtr->TxDmaChannel            = UART_HAL_INVALID_CHANNEL_NUM;
        paramsPtr->RxInterruptTimeoutTicks = 8U;
        paramsPtr->LoopbackEnable          = FALSE;
        paramsPtr->InputClockHz            = UART_HAL_IP_CLOCK_FREQ;
    }

    return status;
}

sint32 Uart_Hal_Init(Uart_Hal_InstanceType* instancePtr, const Uart_Hal_InitParamsType* paramsPtr)
{
    sint32               status;
    DL_UART_Config       config;
    DL_UART_ClockConfig  clockConfig;
    DL_UART_FLOW_CONTROL flowControl;
    DL_UART_PARITY       parity;
    DL_UART_WORD_LENGTH  wordLength;
    DL_UART_STOP_BITS    stopbits;

    status = UART_HAL_ERROR_NONE;

#if (UART_HAL_CFG_ERROR_CHECK == STD_ON)
    if ((NULL_PTR == instancePtr) || (NULL_PTR == paramsPtr))
    {
        status = UART_HAL_ERROR_INVALID_PARAMS;
    }
    if ((UART_HAL_ERROR_NONE == status) && (NULL_PTR == paramsPtr->HwRegsPtr))
    {
        status = UART_HAL_ERROR_INVALID_INSTANCE;
    }
#endif /* UART_HAL_CFG_ERROR_CHECK == STD_ON */

    if (UART_HAL_ERROR_NONE == status)
    {
        if (paramsPtr->FlowControl < UART_HAL_FLOWCONTROL_TYPE_COUNT)
        {
            flowControl = Uart_Hal_DL_FlowControlMap[paramsPtr->FlowControl];
        }
        else
        {
            status = UART_HAL_ERROR_INVALID_PARAMS;
        }

        if ((status == UART_HAL_ERROR_NONE) && (paramsPtr->Parity < UART_HAL_PARITY_TYPE_COUNT))
        {
            parity = Uart_Hal_DL_ParityMap[paramsPtr->Parity];
        }
        else
        {
            status = UART_HAL_ERROR_INVALID_PARAMS;
        }

        if ((status == UART_HAL_ERROR_NONE) && (paramsPtr->WordLength < UART_HAL_DATASIZE_TYPE_COUNT))
        {
            wordLength = Uart_Hal_DL_WordLengthMap[paramsPtr->WordLength];
        }
        else
        {
            status = UART_HAL_ERROR_INVALID_PARAMS;
        }

        if ((status == UART_HAL_ERROR_NONE) && (paramsPtr->StopBits < UART_HAL_STOPBITS_TYPE_COUNT))
        {
            stopbits = Uart_Hal_DL_StopBitsMap[paramsPtr->StopBits];
        }
        else
        {
            status = UART_HAL_ERROR_INVALID_PARAMS;
        }
    }

    if (UART_HAL_ERROR_NONE == status)
    {
        instancePtr->HwRegsPtr              = paramsPtr->HwRegsPtr;
        instancePtr->UserArgsPtr            = paramsPtr->UserArgsPtr;
        instancePtr->RxDmaInstance          = paramsPtr->RxDmaInstance;
        instancePtr->RxDmaChannel           = paramsPtr->RxDmaChannel;
        instancePtr->TxDmaInstance          = paramsPtr->TxDmaInstance;
        instancePtr->TxDmaChannel           = paramsPtr->TxDmaChannel;
        instancePtr->TxBufferPtr            = NULL_PTR;
        instancePtr->TxSizeInBytes          = 0U;
        instancePtr->TxRemainingSizeInBytes = 0U;
        instancePtr->RxBufferPtr            = NULL_PTR;
        instancePtr->RxSizeInBytes          = 0U;
        instancePtr->RxRemainingSizeInBytes = 0U;

        config.mode        = DL_UART_MODE_NORMAL;
        config.direction   = DL_UART_DIRECTION_TX_RX;
        config.flowControl = flowControl;
        config.parity      = parity;
        config.wordLength  = wordLength;
        config.stopBits    = stopbits;

        DL_UART_reset(instancePtr->HwRegsPtr);

        if (FALSE == DL_UART_isPowerEnabled(instancePtr->HwRegsPtr))
        {
            DL_UNICOMM_enablePower(instancePtr->HwRegsPtr);
        }

        DL_UNICOMM_setIPMode(instancePtr->HwRegsPtr, DL_UNICOMM_UART);

        DL_UART_disable(instancePtr->HwRegsPtr);

        DL_UART_init(instancePtr->HwRegsPtr, &config);
        DL_UART_disableInterrupt(instancePtr->HwRegsPtr,
                                 DL_UART_INTERRUPT_TX | DL_UART_INTERRUPT_RX | DL_UART_INTERRUPT_EOT_DONE);
        DL_UART_clearInterruptStatus(instancePtr->HwRegsPtr,
                                     DL_UART_INTERRUPT_TX | DL_UART_INTERRUPT_RX | DL_UART_INTERRUPT_EOT_DONE);

        clockConfig.clockSel    = DL_UART_CLOCK_BUSCLK;
        clockConfig.divideRatio = paramsPtr->DivideRatio;

        DL_UART_setClockConfig(instancePtr->HwRegsPtr, &clockConfig);

        DL_UART_configBaudRate(instancePtr->HwRegsPtr, paramsPtr->InputClockHz, paramsPtr->BaudRateBps);

        DL_UART_setTXFIFOThreshold(instancePtr->HwRegsPtr, DL_UART_TX_FIFO_LEVEL_1_2_EMPTY);
        /*
         * RX FIFO threshold is set to ONE_ENTRY (1 byte) instead of 1/2 full (8 bytes) to avoid
         * a race condition in interrupt mode. With a higher threshold, the RX interrupt only fires
         * when the FIFO reaches that level. For transfers smaller than the threshold, the driver
         * relies on the line timeout interrupt (LTOUT). However, LTOUT fires after a brief idle
         * period on the RX line, which can occur between bytes during transmission. This causes
         * LTOUT to fire prematurely before all data is received, resulting in incomplete transfers.
         * With threshold = 1, the RX interrupt fires on the first byte, ensuring data is drained
         * promptly without relying on timeout for normal operation.
         */
        DL_UART_setRXFIFOThreshold(instancePtr->HwRegsPtr, DL_UART_RX_FIFO_LEVEL_NOT_EMPTY);

        DL_UART_setRXInterruptTimeout(instancePtr->HwRegsPtr, paramsPtr->RxInterruptTimeoutTicks);

        if (paramsPtr->LoopbackEnable == TRUE)
        {
            DL_UART_enableLoopbackMode(instancePtr->HwRegsPtr);
        }
        else
        {
            DL_UART_disableLoopbackMode(instancePtr->HwRegsPtr);
        }

        DL_UART_enable(instancePtr->HwRegsPtr);

        DL_UART_clearInterruptStatus(instancePtr->HwRegsPtr,
                                     DL_UART_INTERRUPT_TX | DL_UART_INTERRUPT_RX | DL_UART_INTERRUPT_EOT_DONE);

        instancePtr->TxCurrentState = UART_HAL_STATE_READY;
        instancePtr->RxCurrentState = UART_HAL_STATE_READY;
    }

    return status;
}

sint32 Uart_Hal_DeInit(Uart_Hal_InstanceType* instancePtr)
{
    sint32 status;

    status = UART_HAL_ERROR_NONE;

#if UART_HAL_CFG_ERROR_CHECK == STD_ON
    if (NULL_PTR == instancePtr)
    {
        status = UART_HAL_ERROR_INVALID_PARAMS;
    }
#endif /* UART_HAL_CFG_ERROR_CHECK == STD_ON */

    if (UART_HAL_ERROR_NONE == status)
    {
        DL_UART_disableInterrupt(instancePtr->HwRegsPtr,
                                 DL_UART_INTERRUPT_TX | DL_UART_INTERRUPT_RX | DL_UART_INTERRUPT_EOT_DONE);

        DL_UART_clearInterruptStatus(instancePtr->HwRegsPtr,
                                     DL_UART_INTERRUPT_TX | DL_UART_INTERRUPT_RX | DL_UART_INTERRUPT_EOT_DONE);

        DL_UART_clearInterruptStatus(instancePtr->HwRegsPtr,
                                     DL_UART_INTERRUPT_OVERRUN_ERROR | DL_UART_INTERRUPT_BREAK_ERROR |
                                         DL_UART_INTERRUPT_PARITY_ERROR | DL_UART_INTERRUPT_FRAMING_ERROR |
                                         DL_UART_INTERRUPT_RX_TIMEOUT_ERROR | DL_UART_INTERRUPT_NOISE_ERROR);

        DL_UART_disable(instancePtr->HwRegsPtr);

        instancePtr->TxCurrentState = UART_HAL_STATE_UNCONFIGURED;
        instancePtr->RxCurrentState = UART_HAL_STATE_UNCONFIGURED;
    }

    return status;
}

sint32 Uart_Hal_TxPolling(Uart_Hal_InstanceType* instancePtr, const uint8* bufferPtr, uint32 sizeInBytes)
{
    sint32 status;

    status = UART_HAL_ERROR_NONE;

#if UART_HAL_CFG_ERROR_CHECK == STD_ON
    if (NULL_PTR == instancePtr || NULL_PTR == bufferPtr)
    {
        status = UART_HAL_ERROR_INVALID_PARAMS;
    }
#endif /* UART_HAL_CFG_ERROR_CHECK == STD_ON */

    if (UART_HAL_ERROR_NONE == status)
    {
        if (UART_HAL_STATE_READY != instancePtr->TxCurrentState)
        {
            status = UART_HAL_ERROR_HW_BUSY;
        }
        else
        {
            instancePtr->TxBufferPtr            = bufferPtr;
            instancePtr->TxSizeInBytes          = sizeInBytes;
            instancePtr->TxRemainingSizeInBytes = sizeInBytes;

            Uart_Hal_TransmitRemainingBytes(instancePtr);

            instancePtr->TxCurrentState = UART_HAL_STATE_TRANSMIT;
        }
    }

    return status;
}

sint32 Uart_Hal_TxContinuePolling(Uart_Hal_InstanceType* instancePtr, Uart_Hal_TxStatusType* statusPtr)
{
    sint32                status;
    DL_UNICOMM_Inst_Regs* unicomm;
    boolean               isTransferComplete;

    status = UART_HAL_ERROR_NONE;

#if UART_HAL_CFG_ERROR_CHECK == STD_ON
    if (NULL_PTR == instancePtr || NULL_PTR == statusPtr)
    {
        status = UART_HAL_ERROR_INVALID_PARAMS;
    }
#endif /* UART_HAL_CFG_ERROR_CHECK == STD_ON */

    if (UART_HAL_ERROR_NONE == status)
    {
        if (UART_HAL_STATE_TRANSMIT != instancePtr->TxCurrentState)
        {
            status = UART_HAL_ERROR_UNSUPPORTED_FEATURE;
        }
        else
        {
            unicomm = instancePtr->HwRegsPtr;
            Uart_Hal_TransmitRemainingBytes(instancePtr);
            isTransferComplete = (instancePtr->TxRemainingSizeInBytes) == 0U && DL_UART_isTXFIFOEmpty(unicomm);
            if (isTransferComplete)
            {
                instancePtr->TxCurrentState = UART_HAL_STATE_READY;
            }
            statusPtr->BufferPtr            = instancePtr->TxBufferPtr;
            statusPtr->SizeInBytes          = instancePtr->TxSizeInBytes;
            statusPtr->RemainingSizeInBytes = instancePtr->TxRemainingSizeInBytes;
            statusPtr->IsTxComplete         = isTransferComplete;
            statusPtr->ErrorCodeMask        = 0U;
        }
    }

    return status;
}

sint32 Uart_Hal_RxPolling(Uart_Hal_InstanceType* instancePtr, uint8* bufferPtr, uint32 sizeInBytes)
{
    sint32                status;
    DL_UNICOMM_Inst_Regs* unicomm;

    status = UART_HAL_ERROR_NONE;

#if UART_HAL_CFG_ERROR_CHECK == STD_ON
    if (NULL_PTR == instancePtr || NULL_PTR == bufferPtr)
    {
        status = UART_HAL_ERROR_INVALID_PARAMS;
    }
#endif /* UART_HAL_CFG_ERROR_CHECK == STD_ON */

    if (UART_HAL_ERROR_NONE == status)
    {
        if (UART_HAL_STATE_READY != instancePtr->RxCurrentState)
        {
            status = UART_HAL_ERROR_HW_BUSY;
        }
        else
        {
            unicomm                             = instancePtr->HwRegsPtr;
            instancePtr->RxBufferPtr            = bufferPtr;
            instancePtr->RxSizeInBytes          = sizeInBytes;
            instancePtr->RxRemainingSizeInBytes = sizeInBytes;

            DL_UART_clearInterruptStatus(unicomm, DL_UART_INTERRUPT_OVERRUN_ERROR | DL_UART_INTERRUPT_BREAK_ERROR |
                                                      DL_UART_INTERRUPT_PARITY_ERROR | DL_UART_INTERRUPT_FRAMING_ERROR |
                                                      DL_UART_INTERRUPT_RX_TIMEOUT_ERROR |
                                                      DL_UART_INTERRUPT_NOISE_ERROR);

            Uart_Hal_ReceiveTillFifoEmptyOrDataOver(instancePtr);

            instancePtr->RxCurrentState = UART_HAL_STATE_RECEIVE;
        }
    }

    return status;
}

sint32 Uart_Hal_RxContinuePolling(Uart_Hal_InstanceType* instancePtr, Uart_Hal_RxStatusType* statusPtr)
{
    sint32                status;
    boolean               isRecieveComplete;
    DL_UNICOMM_Inst_Regs* unicomm;

    status = UART_HAL_ERROR_NONE;

#if UART_HAL_CFG_ERROR_CHECK == STD_ON
    if (NULL_PTR == instancePtr || NULL_PTR == statusPtr)
    {
        status = UART_HAL_ERROR_INVALID_PARAMS;
    }
#endif /* UART_HAL_CFG_ERROR_CHECK == STD_ON */

    if (UART_HAL_ERROR_NONE == status)
    {
        if (UART_HAL_STATE_RECEIVE != instancePtr->RxCurrentState)
        {
            status = UART_HAL_ERROR_UNSUPPORTED_FEATURE;
        }
        else
        {
            unicomm = instancePtr->HwRegsPtr;

            Uart_Hal_ReceiveTillFifoEmptyOrDataOver(instancePtr);

            isRecieveComplete = (instancePtr->RxRemainingSizeInBytes) == 0U;
            if (isRecieveComplete)
            {
                instancePtr->RxCurrentState = UART_HAL_STATE_READY;
            }
            statusPtr->BufferPtr            = instancePtr->RxBufferPtr;
            statusPtr->SizeInBytes          = instancePtr->RxSizeInBytes;
            statusPtr->IsRxComplete         = isRecieveComplete;
            statusPtr->RemainingSizeInBytes = instancePtr->RxRemainingSizeInBytes;
            statusPtr->ErrorCodeMask        = DL_UART_getRawInterruptStatus(unicomm, UART_HAL_RX_ERROR_INTR_MASK);
            DL_UART_clearInterruptStatus(unicomm, UART_HAL_RX_ERROR_INTR_MASK);
        }
    }

    return status;
}

sint32 Uart_Hal_GetRxStatus(const Uart_Hal_InstanceType* instancePtr, Uart_Hal_RxStatusType* statusPtr)
{
    sint32 status;

    status = UART_HAL_ERROR_NONE;

#if UART_HAL_CFG_ERROR_CHECK == STD_ON
    if (NULL_PTR == instancePtr || NULL_PTR == statusPtr)
    {
        status = UART_HAL_ERROR_INVALID_PARAMS;
    }
#endif /* UART_HAL_CFG_ERROR_CHECK == STD_ON */

    if (UART_HAL_ERROR_NONE == status)
    {
        statusPtr->BufferPtr            = instancePtr->RxBufferPtr;
        statusPtr->SizeInBytes          = instancePtr->RxSizeInBytes;
        statusPtr->IsRxComplete         = instancePtr->RxRemainingSizeInBytes == 0;
        statusPtr->RemainingSizeInBytes = instancePtr->RxRemainingSizeInBytes;
        statusPtr->ErrorCodeMask = DL_UART_getRawInterruptStatus(instancePtr->HwRegsPtr, UART_HAL_RX_ERROR_INTR_MASK);
    }

    return status;
}

sint32 Uart_Hal_GetTxCurrentState(const Uart_Hal_InstanceType* instancePtr, Uart_Hal_StateType* statePtr)
{
    sint32 status;

    status = UART_HAL_ERROR_NONE;

#if UART_HAL_CFG_ERROR_CHECK == STD_ON
    if (NULL_PTR == instancePtr || NULL_PTR == statePtr)
    {
        status = UART_HAL_ERROR_INVALID_PARAMS;
    }
#endif /* UART_HAL_CFG_ERROR_CHECK == STD_ON */

    if (UART_HAL_ERROR_NONE == status)
    {
        *statePtr = instancePtr->TxCurrentState;
    }

    return status;
}

sint32 Uart_Hal_GetRxCurrentState(const Uart_Hal_InstanceType* instancePtr, Uart_Hal_StateType* statePtr)
{
    sint32 status;

    status = UART_HAL_ERROR_NONE;

#if UART_HAL_CFG_ERROR_CHECK == STD_ON
    if (NULL_PTR == instancePtr || NULL_PTR == statePtr)
    {
        status = UART_HAL_ERROR_INVALID_PARAMS;
    }
#endif /* UART_HAL_CFG_ERROR_CHECK == STD_ON */

    if (UART_HAL_ERROR_NONE == status)
    {
        *statePtr = instancePtr->RxCurrentState;
    }

    return status;
}

sint32 Uart_Hal_TxInterrupt(Uart_Hal_InstanceType* instancePtr, const uint8* bufferPtr, uint32 sizeInBytes)
{
    sint32                status;
    uint32                txSentBytes;
    DL_UNICOMM_Inst_Regs* unicomm;

    status = UART_HAL_ERROR_NONE;

#if UART_HAL_CFG_ERROR_CHECK == STD_ON
    if (NULL_PTR == instancePtr || NULL_PTR == bufferPtr)
    {
        status = UART_HAL_ERROR_INVALID_PARAMS;
    }
    if ((UART_HAL_ERROR_NONE == status) && (NULL_PTR == instancePtr->HwRegsPtr))
    {
        status = UART_HAL_ERROR_INVALID_INSTANCE;
    }
#endif /* UART_HAL_CFG_ERROR_CHECK == STD_ON */

    if (UART_HAL_ERROR_NONE == status)
    {
        if (UART_HAL_STATE_READY != instancePtr->TxCurrentState)
        {
            status = UART_HAL_ERROR_HW_BUSY;
        }
        else
        {
            unicomm                             = instancePtr->HwRegsPtr;
            instancePtr->TxBufferPtr            = bufferPtr;
            instancePtr->TxSizeInBytes          = sizeInBytes;
            instancePtr->TxRemainingSizeInBytes = sizeInBytes;

            instancePtr->TxCurrentState = UART_HAL_STATE_TRANSMIT;

            DL_UART_clearInterruptStatus(unicomm, DL_UART_INTERRUPT_TX | DL_UART_INTERRUPT_EOT_DONE);

            txSentBytes = DL_UART_fillTXFIFO(unicomm, instancePtr->TxBufferPtr, instancePtr->TxRemainingSizeInBytes);

            instancePtr->TxRemainingSizeInBytes -= txSentBytes;

            if (instancePtr->TxRemainingSizeInBytes == 0U)
            {
                DL_UART_enableInterrupt(unicomm, DL_UART_INTERRUPT_EOT_DONE);
            }
            else
            {
                DL_UART_enableInterrupt(unicomm, DL_UART_INTERRUPT_TX);
            }
        }
    }

    return status;
}

sint32 Uart_Hal_RxInterrupt(Uart_Hal_InstanceType* instancePtr, uint8* bufferPtr, uint32 sizeInBytes)
{
    sint32                status;
    DL_UNICOMM_Inst_Regs* unicomm;
    Uart_Hal_RxStatusType rxClptStatus;

    status = UART_HAL_ERROR_NONE;

#if UART_HAL_CFG_ERROR_CHECK == STD_ON
    if (NULL_PTR == instancePtr || NULL_PTR == bufferPtr)
    {
        status = UART_HAL_ERROR_INVALID_PARAMS;
    }
    if ((UART_HAL_ERROR_NONE == status) && (NULL_PTR == instancePtr->HwRegsPtr))
    {
        status = UART_HAL_ERROR_INVALID_INSTANCE;
    }
#endif /* UART_HAL_CFG_ERROR_CHECK == STD_ON */

    if (UART_HAL_ERROR_NONE == status)
    {
        if (UART_HAL_STATE_READY != instancePtr->RxCurrentState)
        {
            status = UART_HAL_ERROR_HW_BUSY;
        }
        else
        {
            unicomm                             = instancePtr->HwRegsPtr;
            instancePtr->RxBufferPtr            = bufferPtr;
            instancePtr->RxSizeInBytes          = sizeInBytes;
            instancePtr->RxRemainingSizeInBytes = sizeInBytes;
            instancePtr->RxCurrentState         = UART_HAL_STATE_RECEIVE;

            DL_UART_clearInterruptStatus(unicomm, DL_UART_INTERRUPT_RX);

            Uart_Hal_ReceiveTillFifoEmptyOrDataOver(instancePtr);

            if (instancePtr->RxRemainingSizeInBytes > 0U)
            {
                DL_UART_enableInterrupt(unicomm, DL_UART_INTERRUPT_RX);
            }
            else
            {
                instancePtr->RxCurrentState = UART_HAL_STATE_READY;
                Uart_Hal_RxCompleteHandler(instancePtr, &rxClptStatus);
            }
        }
    }

    return status;
}

sint32 Uart_Hal_TxDma(Uart_Hal_InstanceType* instancePtr, const uint8* bufferPtr, uint32 sizeInBytes)
{
    sint32                status;
    DL_UNICOMM_Inst_Regs* unicomm;

    status = UART_HAL_ERROR_NONE;

#if UART_HAL_CFG_ERROR_CHECK == STD_ON
    if (NULL_PTR == instancePtr || NULL_PTR == bufferPtr)
    {
        status = UART_HAL_ERROR_INVALID_PARAMS;
    }
    else
    {
        if ((NULL_PTR == instancePtr->TxDmaInstance) || (instancePtr->TxDmaChannel >= DL_DMA_CHANNEL_COUNT))
        {
            status = UART_HAL_ERROR_INVALID_PARAMS;
        }
    }
#endif /* UART_HAL_CFG_ERROR_CHECK == STD_ON */

    if (UART_HAL_ERROR_NONE == status)
    {
        if (UART_HAL_STATE_READY == instancePtr->TxCurrentState)
        {
            uint8_t txCh = (uint8_t)instancePtr->TxDmaChannel;

            unicomm                             = instancePtr->HwRegsPtr;
            instancePtr->TxBufferPtr            = bufferPtr;
            instancePtr->TxSizeInBytes          = sizeInBytes;
            instancePtr->TxRemainingSizeInBytes = sizeInBytes;
            instancePtr->TxCurrentState         = UART_HAL_STATE_TRANSMIT;

            /* Disable Tx interrupts explicitly */
            DL_UART_disableInterrupt(unicomm, DL_UART_INTERRUPT_TX | DL_UART_INTERRUPT_EOT_DONE);

            /* DMA config */
            DL_DMA_disableChannel(instancePtr->TxDmaInstance, txCh);
            DL_DMA_configTransfer(instancePtr->TxDmaInstance, txCh, DL_DMA_SINGLE_TRANSFER_MODE, DL_DMA_NORMAL_MODE,
                                  DL_DMA_WIDTH_BYTE, DL_DMA_WIDTH_BYTE, DL_DMA_ADDR_INCREMENT, DL_DMA_ADDR_UNCHANGED);
            DL_DMA_setSrcAddr(instancePtr->TxDmaInstance, txCh, (uint32_t)(instancePtr->TxBufferPtr));
            DL_DMA_setDestAddr(instancePtr->TxDmaInstance, txCh, (uint32_t)&(instancePtr->HwRegsPtr->uart->TXDATA));
            DL_DMA_setTransferSize(instancePtr->TxDmaInstance, txCh, instancePtr->TxSizeInBytes);
            DL_DMA_setTrigger(instancePtr->TxDmaInstance, txCh, Uart_Hal_GetDmaTxTriggerSrc(instancePtr),
                              DL_DMA_TRIGGER_TYPE_EXTERNAL);
            /* enable DMA transfer complete interrupt */
            DL_DMA_disableInterrupt(instancePtr->TxDmaInstance, DL_DMA_FULL_TRANSFER_COMPLETE_INTERRUPT_MASK(txCh));
            DL_DMA_clearInterruptStatus(instancePtr->TxDmaInstance, DL_DMA_FULL_TRANSFER_COMPLETE_INTERRUPT_MASK(txCh));
            DL_DMA_enableInterrupt(instancePtr->TxDmaInstance, DL_DMA_FULL_TRANSFER_COMPLETE_INTERRUPT_MASK(txCh));
            /* enable dma channel */
            DL_DMA_enableChannel(instancePtr->TxDmaInstance, txCh);

            /* additional UART config */
            DL_UART_enableDMATransmitEvent(instancePtr->HwRegsPtr);
        }
        else
        {
            status = UART_HAL_ERROR_HW_BUSY;
        }
    }

    return status;
}

sint32 Uart_Hal_RxDma(Uart_Hal_InstanceType* instancePtr, uint8* bufferPtr, uint32 sizeInBytes)
{
    DL_UNICOMM_Inst_Regs* unicomm;
    sint32                status;

    status = UART_HAL_ERROR_NONE;

#if UART_HAL_CFG_ERROR_CHECK == STD_ON
    if (NULL_PTR == instancePtr || NULL_PTR == bufferPtr)
    {
        status = UART_HAL_ERROR_INVALID_PARAMS;
    }
    else
    {
        if ((NULL_PTR == instancePtr->RxDmaInstance) || (instancePtr->RxDmaChannel >= DL_DMA_CHANNEL_COUNT))
        {
            status = UART_HAL_ERROR_INVALID_PARAMS;
        }
    }
#endif /* UART_HAL_CFG_ERROR_CHECK == STD_ON */

    if (UART_HAL_ERROR_NONE == status)
    {
        if (UART_HAL_STATE_READY == instancePtr->RxCurrentState)
        {
            uint8_t rxCh = (uint8_t)instancePtr->RxDmaChannel;

            unicomm                             = instancePtr->HwRegsPtr;
            instancePtr->RxBufferPtr            = bufferPtr;
            instancePtr->RxSizeInBytes          = sizeInBytes;
            instancePtr->RxRemainingSizeInBytes = sizeInBytes;
            instancePtr->RxCurrentState         = UART_HAL_STATE_RECEIVE;

            /* Disable Rx interrupts explicitly */
            DL_UART_disableInterrupt(unicomm, DL_UART_INTERRUPT_RX);

            /* DMA config */
            DL_DMA_disableChannel(instancePtr->RxDmaInstance, rxCh);
            DL_DMA_configTransfer(instancePtr->RxDmaInstance, rxCh, DL_DMA_SINGLE_TRANSFER_MODE, DL_DMA_NORMAL_MODE,
                                  DL_DMA_WIDTH_BYTE, DL_DMA_WIDTH_BYTE, DL_DMA_ADDR_UNCHANGED, DL_DMA_ADDR_INCREMENT);
            DL_DMA_setSrcAddr(instancePtr->RxDmaInstance, rxCh, (uint32_t)&(instancePtr->HwRegsPtr->uart->RXDATA));
            DL_DMA_setDestAddr(instancePtr->RxDmaInstance, rxCh, (uint32_t)(instancePtr->RxBufferPtr));
            DL_DMA_setTransferSize(instancePtr->RxDmaInstance, rxCh, instancePtr->RxSizeInBytes);
            DL_DMA_setTrigger(instancePtr->RxDmaInstance, rxCh, Uart_Hal_GetDmaRxTriggerSrc(instancePtr),
                              DL_DMA_TRIGGER_TYPE_EXTERNAL);

            /* enable DMA transfer complete interrupt */
            DL_DMA_disableInterrupt(instancePtr->RxDmaInstance, DL_DMA_FULL_TRANSFER_COMPLETE_INTERRUPT_MASK(rxCh));
            DL_DMA_clearInterruptStatus(instancePtr->RxDmaInstance, DL_DMA_FULL_TRANSFER_COMPLETE_INTERRUPT_MASK(rxCh));
            DL_DMA_enableInterrupt(instancePtr->RxDmaInstance, DL_DMA_FULL_TRANSFER_COMPLETE_INTERRUPT_MASK(rxCh));

            /* enable dma channel */
            DL_DMA_enableChannel(instancePtr->RxDmaInstance, rxCh);

            /* additional UART config */
            DL_UART_enableDMAReceiveEvent(instancePtr->HwRegsPtr, DL_UART_DMA_INTERRUPT_RX);
        }
        else
        {
            status = UART_HAL_ERROR_HW_BUSY;
        }
    }

    return status;
}

sint32 Uart_Hal_RxAbort(Uart_Hal_InstanceType* instancePtr)
{
    sint32                status;
    DL_UNICOMM_Inst_Regs* unicomm;

    status = UART_HAL_ERROR_NONE;

#if UART_HAL_CFG_ERROR_CHECK == STD_ON
    if (NULL_PTR == instancePtr)
    {
        status = UART_HAL_ERROR_INVALID_PARAMS;
    }
#endif /* UART_HAL_CFG_ERROR_CHECK == STD_ON */

    if (UART_HAL_ERROR_NONE == status)
    {
        if (UART_HAL_STATE_UNCONFIGURED == instancePtr->RxCurrentState)
        {
            status = UART_HAL_ERROR_UNSUPPORTED_FEATURE;
        }
    }

    if (UART_HAL_ERROR_NONE == status)
    {
        unicomm = instancePtr->HwRegsPtr;

        DL_UART_disableInterrupt(unicomm, DL_UART_INTERRUPT_RX);
        DL_UART_clearInterruptStatus(unicomm, DL_UART_INTERRUPT_RX | UART_HAL_RX_ERROR_INTR_MASK);

        instancePtr->RxCurrentState = UART_HAL_STATE_READY;
    }

    return status;
}

sint32 Uart_Hal_TxAbort(Uart_Hal_InstanceType* instancePtr)
{
    sint32                status;
    DL_UNICOMM_Inst_Regs* unicomm;

    status = UART_HAL_ERROR_NONE;

#if UART_HAL_CFG_ERROR_CHECK == STD_ON
    if (NULL_PTR == instancePtr)
    {
        status = UART_HAL_ERROR_INVALID_PARAMS;
    }
#endif /* UART_HAL_CFG_ERROR_CHECK == STD_ON */

    if (UART_HAL_ERROR_NONE == status)
    {
        if (UART_HAL_STATE_UNCONFIGURED == instancePtr->TxCurrentState)
        {
            status = UART_HAL_ERROR_UNSUPPORTED_FEATURE;
        }
    }

    if (UART_HAL_ERROR_NONE == status)
    {
        unicomm = instancePtr->HwRegsPtr;

        DL_UART_disableInterrupt(unicomm, DL_UART_INTERRUPT_TX | DL_UART_INTERRUPT_EOT_DONE);

        instancePtr->TxCurrentState = UART_HAL_STATE_READY;
    }

    return status;
}

sint32 Uart_Hal_TxAbortDma(Uart_Hal_InstanceType* instancePtr)
{
    sint32 status;

    status = UART_HAL_ERROR_NONE;

#if UART_HAL_CFG_ERROR_CHECK == STD_ON
    if (NULL_PTR == instancePtr)
    {
        status = UART_HAL_ERROR_INVALID_PARAMS;
    }
    else
    {
        if ((NULL_PTR == instancePtr->TxDmaInstance) || (instancePtr->TxDmaChannel >= DL_DMA_CHANNEL_COUNT))
        {
            status = UART_HAL_ERROR_INVALID_PARAMS;
        }
    }
#endif /* UART_HAL_CFG_ERROR_CHECK == STD_ON */

    if (UART_HAL_ERROR_NONE == status)
    {
        if (UART_HAL_STATE_UNCONFIGURED == instancePtr->TxCurrentState)
        {
            status = UART_HAL_ERROR_UNSUPPORTED_FEATURE;
        }
        else if (UART_HAL_STATE_TRANSMIT == instancePtr->TxCurrentState)
        {
            uint8_t  txCh = (uint8_t)instancePtr->TxDmaChannel;
            uint32_t dmaInterruptMask;
            uint32_t remainingSzBytes;

            remainingSzBytes = DL_DMA_getTransferSize(instancePtr->TxDmaInstance, txCh);
            dmaInterruptMask = DL_DMA_FULL_TRANSFER_COMPLETE_INTERRUPT_MASK(txCh) | DL_DMA_INTERRUPT_ADDR_ERROR;

            DL_DMA_disableChannel(instancePtr->TxDmaInstance, txCh);
            DL_DMA_disableInterrupt(instancePtr->TxDmaInstance, dmaInterruptMask);
            DL_DMA_clearInterruptStatus(instancePtr->TxDmaInstance, dmaInterruptMask);
            DL_UART_disableDMATransmitEvent(instancePtr->HwRegsPtr);

            instancePtr->TxRemainingSizeInBytes = remainingSzBytes;
            instancePtr->TxCurrentState         = UART_HAL_STATE_READY;
        }
        else
        {
            /* No action */
        }
    }

    return status;
}

sint32 Uart_Hal_RxAbortDma(Uart_Hal_InstanceType* instancePtr)
{
    sint32 status;

    status = UART_HAL_ERROR_NONE;

#if UART_HAL_CFG_ERROR_CHECK == STD_ON
    if (NULL_PTR == instancePtr)
    {
        status = UART_HAL_ERROR_INVALID_PARAMS;
    }
    else
    {
        if ((NULL_PTR == instancePtr->RxDmaInstance) || (instancePtr->RxDmaChannel >= DL_DMA_CHANNEL_COUNT))
        {
            status = UART_HAL_ERROR_INVALID_PARAMS;
        }
    }
#endif /* UART_HAL_CFG_ERROR_CHECK == STD_ON */

    if (UART_HAL_ERROR_NONE == status)
    {
        if (UART_HAL_STATE_UNCONFIGURED == instancePtr->RxCurrentState)
        {
            status = UART_HAL_ERROR_UNSUPPORTED_FEATURE;
        }
        else if (UART_HAL_STATE_RECEIVE == instancePtr->RxCurrentState)
        {
            uint8_t  rxCh = (uint8_t)instancePtr->RxDmaChannel;
            uint32_t dmaInterruptMask;
            uint32_t remainingSzBytes;

            dmaInterruptMask = DL_DMA_FULL_TRANSFER_COMPLETE_INTERRUPT_MASK(rxCh) | DL_DMA_INTERRUPT_ADDR_ERROR;
            remainingSzBytes = DL_DMA_getTransferSize(instancePtr->RxDmaInstance, rxCh);

            DL_DMA_disableChannel(instancePtr->RxDmaInstance, rxCh);
            DL_DMA_disableInterrupt(instancePtr->RxDmaInstance, dmaInterruptMask);
            DL_DMA_clearInterruptStatus(instancePtr->RxDmaInstance, dmaInterruptMask);
            DL_UART_disableDMAReceiveEvent(instancePtr->HwRegsPtr, DL_UART_DMA_INTERRUPT_RX);

            instancePtr->RxRemainingSizeInBytes = remainingSzBytes;
            instancePtr->RxCurrentState         = UART_HAL_STATE_READY;
        }
        else
        {
            /* No action */
        }
    }

    return status;
}

sint32 Uart_Hal_ClearRxFIFO(const Uart_Hal_InstanceType* instancePtr)
{
    sint32 status;
    uint8  buf[4];

    status = UART_HAL_ERROR_NONE;
#if UART_HAL_CFG_ERROR_CHECK == STD_ON
    if (NULL_PTR == instancePtr)
    {
        status = UART_HAL_ERROR_INVALID_PARAMS;
    }
#endif /* UART_HAL_CFG_ERROR_CHECK == STD_ON */

    if (UART_HAL_ERROR_NONE == status)
    {
        while (DL_UART_drainRXFIFO((DL_UNICOMM_Inst_Regs*)(instancePtr->HwRegsPtr), buf, sizeof(buf)) != 0U)
        {
        }
    }

    return status;
}

void Uart_Hal_InterruptHandler(Uart_Hal_InstanceType* instancePtr)
{
    /*
        1. Each unicomm IP has a separate interrupt, meaning for UC0 has UC0_INT_IRQn
           and UCx has UCx_INT_IRQn.
        2. Application is where UCx is assigned to an Uart_Hal_InstanceType object
        3. Hence, at application level, for each UCx there will be an interrupt handler
           which would call Uart_Hal_InterruptHandler and pass the instancePtr.
    */
    sint32                status;
    uint32                interruptStatus;
    DL_UNICOMM_Inst_Regs* unicomm;
    Uart_Hal_TxStatusType txClptStatus;
    Uart_Hal_RxStatusType rxClptStatus;

    status = UART_HAL_ERROR_NONE;

#if UART_HAL_CFG_ERROR_CHECK == STD_ON
    if (NULL_PTR == instancePtr)
    {
        status = UART_HAL_ERROR_INVALID_PARAMS;
    }
#endif /* UART_HAL_CFG_ERROR_CHECK == STD_ON */

    if (UART_HAL_ERROR_NONE == status)
    {
        unicomm         = instancePtr->HwRegsPtr;
        interruptStatus = DL_UART_getPendingInterrupt(unicomm);

        switch (interruptStatus)
        {
            case DL_UART_IIDX_TX:
                if (instancePtr->TxRemainingSizeInBytes > 0U)
                {
                    const uint8* buff =
                        instancePtr->TxBufferPtr + (instancePtr->TxSizeInBytes - instancePtr->TxRemainingSizeInBytes);
                    uint32 sentBytes = DL_UART_fillTXFIFO(unicomm, buff, instancePtr->TxRemainingSizeInBytes);
                    instancePtr->TxRemainingSizeInBytes -= sentBytes;
                }

                if (instancePtr->TxRemainingSizeInBytes == 0U)
                {
                    DL_UART_disableInterrupt(unicomm, DL_UART_INTERRUPT_TX);
                    DL_UART_enableInterrupt(unicomm, DL_UART_INTERRUPT_EOT_DONE);
                }
                break;

            case DL_UART_IIDX_EOT_DONE:
                txClptStatus.BufferPtr            = instancePtr->TxBufferPtr;
                txClptStatus.SizeInBytes          = instancePtr->TxSizeInBytes;
                txClptStatus.RemainingSizeInBytes = instancePtr->TxRemainingSizeInBytes;
                txClptStatus.ErrorCodeMask        = 0U;
                txClptStatus.IsTxComplete         = TRUE;
                instancePtr->TxCurrentState       = UART_HAL_STATE_READY;
                DL_UART_disableInterrupt(unicomm, DL_UART_INTERRUPT_EOT_DONE);
                Uart_Hal_TxCompleteCallback(instancePtr, &txClptStatus, instancePtr->UserArgsPtr);
                break;

            case DL_UART_IIDX_RX:
                if (UART_HAL_STATE_RECEIVE == instancePtr->RxCurrentState)
                {
                    Uart_Hal_ReceiveTillFifoEmptyOrDataOver(instancePtr);
                }

                rxClptStatus.BufferPtr            = instancePtr->RxBufferPtr;
                rxClptStatus.SizeInBytes          = instancePtr->RxSizeInBytes;
                rxClptStatus.RemainingSizeInBytes = instancePtr->RxRemainingSizeInBytes;
                rxClptStatus.IsRxComplete         = FALSE;
                rxClptStatus.ErrorCodeMask        = DL_UART_getRawInterruptStatus(unicomm, UART_HAL_RX_ERROR_INTR_MASK);

                /* RxRemainingSizeInBytes would have been updated by Uart_Hal_ReceiveTillFifoEmptyOrDataOver */
                if (instancePtr->RxRemainingSizeInBytes == 0U)
                {
                    rxClptStatus.IsRxComplete   = TRUE;
                    instancePtr->RxCurrentState = UART_HAL_STATE_READY;
                    DL_UART_clearInterruptStatus(unicomm, DL_UART_INTERRUPT_RX | UART_HAL_RX_ERROR_INTR_MASK);
                    DL_UART_disableInterrupt(unicomm, DL_UART_INTERRUPT_RX | UART_HAL_RX_ERROR_INTR_MASK);
                    Uart_Hal_RxCompleteCallback(instancePtr, &rxClptStatus, instancePtr->UserArgsPtr);
                }
                break;

            default:
                break;
        }
    }
}

void Uart_Hal_DmaInterruptHandler(Uart_Hal_InstanceType* instancePtr)
{
    sint32                status;
    uint32                remainingSzBytes;
    uint32                uartErrorStatus;
    uint32                rxInterruptMask;
    uint32                txInterruptMask;
    uint32                rxInterruptStatus;
    uint32                txInterruptStatus;
    Uart_Hal_RxStatusType rxClptStatus;
    Uart_Hal_TxStatusType txClptStatus;

    status = UART_HAL_ERROR_NONE;

#if UART_HAL_CFG_ERROR_CHECK == STD_ON
    if (NULL_PTR == instancePtr)
    {
        status = UART_HAL_ERROR_INVALID_PARAMS;
    }
#endif /* UART_HAL_CFG_ERROR_CHECK == STD_ON */

    if (UART_HAL_ERROR_NONE == status)
    {
        /*
         * NOTE: DL_DMA_INTERRUPT_ADDR_ERROR (DMA_IMASK_ADDRERR_SET) is a single
         * instance-level bit in the DMA MIS register — it is NOT per-channel.
         * TX and RX must use different DMA channels, but they may share the same
         * DMA instance (DMA_Regs *).  When RxDmaInstance == TxDmaInstance, an
         * address error on either channel sets this one bit for the whole instance.
         * Because the RX path is checked first and clears the bit via
         * DL_DMA_clearInterruptStatus(), the TX path will never observe it in the
         * same ISR invocation.  As a result, if a DMA address error occurs while
         * only TX DMA is active (RxCurrentState != RECEIVE), the error will NOT be
         * reported.  To avoid this ambiguity, configure TX and RX DMA on separate
         * DMA instances when address-error reporting is required.
         */
        if ((NULL_PTR != instancePtr->RxDmaInstance) && (instancePtr->RxDmaChannel < DL_DMA_CHANNEL_COUNT) &&
            (UART_HAL_STATE_RECEIVE == instancePtr->RxCurrentState))
        {
            uint8_t rxCh = (uint8_t)instancePtr->RxDmaChannel;

            rxInterruptMask   = DL_DMA_FULL_TRANSFER_COMPLETE_INTERRUPT_MASK(rxCh) | DL_DMA_INTERRUPT_ADDR_ERROR;
            rxInterruptStatus = DL_DMA_getEnabledInterruptStatus(instancePtr->RxDmaInstance, rxInterruptMask);

            if (rxInterruptStatus != 0U)
            {
                /* Read RX-specific UART error status */
                uartErrorStatus = DL_UART_getRawInterruptStatus(instancePtr->HwRegsPtr, UART_HAL_RX_ERROR_INTR_MASK);

                /* If a DMA address error occurred, report it via the error mask */
                if ((rxInterruptStatus & DL_DMA_INTERRUPT_ADDR_ERROR) != 0U)
                {
                    uartErrorStatus |= DMA_IMASK_ADDRERR_SET;
                }
                else
                {
                    /* nothing */
                }

                /* Disable DMA channel and interrupts (both transfer complete and error) */
                DL_DMA_disableChannel(instancePtr->RxDmaInstance, rxCh);
                DL_DMA_disableInterrupt(instancePtr->RxDmaInstance, rxInterruptMask);

                /* Clear DMA interrupt status */
                DL_DMA_clearInterruptStatus(instancePtr->RxDmaInstance, rxInterruptMask);

                remainingSzBytes                    = DL_DMA_getTransferSize(instancePtr->RxDmaInstance, rxCh);
                instancePtr->RxRemainingSizeInBytes = remainingSzBytes;
                instancePtr->RxCurrentState         = UART_HAL_STATE_READY;
                rxClptStatus.BufferPtr              = instancePtr->RxBufferPtr;
                rxClptStatus.SizeInBytes            = instancePtr->RxSizeInBytes;
                rxClptStatus.RemainingSizeInBytes   = remainingSzBytes;
                rxClptStatus.ErrorCodeMask          = uartErrorStatus;
                rxClptStatus.IsRxComplete           = TRUE;
                Uart_Hal_RxCompleteCallback(instancePtr, &rxClptStatus, instancePtr->UserArgsPtr);
            }
            else
            {
                /* nothing */
            }
        }
        else
        {
            /* nothing */
        }

        if ((NULL_PTR != instancePtr->TxDmaInstance) && (instancePtr->TxDmaChannel < DL_DMA_CHANNEL_COUNT) &&
            (UART_HAL_STATE_TRANSMIT == instancePtr->TxCurrentState))
        {
            uint8_t txCh = (uint8_t)instancePtr->TxDmaChannel;

            txInterruptMask   = DL_DMA_FULL_TRANSFER_COMPLETE_INTERRUPT_MASK(txCh) | DL_DMA_INTERRUPT_ADDR_ERROR;
            txInterruptStatus = DL_DMA_getEnabledInterruptStatus(instancePtr->TxDmaInstance, txInterruptMask);

            if (txInterruptStatus != 0U)
            {
                /* TX DMA has no UART error bits to read; only report DMA address error if it occurred */
                uartErrorStatus = 0U;

                if ((txInterruptStatus & DL_DMA_INTERRUPT_ADDR_ERROR) != 0U)
                {
                    uartErrorStatus |= DMA_IMASK_ADDRERR_SET;
                }
                else
                {
                    /* nothing */
                }

                /* Disable DMA channel and interrupts (both transfer complete and error) */
                DL_DMA_disableChannel(instancePtr->TxDmaInstance, txCh);
                DL_DMA_disableInterrupt(instancePtr->TxDmaInstance, txInterruptMask);

                /* Clear DMA interrupt status */
                DL_DMA_clearInterruptStatus(instancePtr->TxDmaInstance, txInterruptMask);

                remainingSzBytes                  = DL_DMA_getTransferSize(instancePtr->TxDmaInstance, txCh);
                instancePtr->TxCurrentState       = UART_HAL_STATE_READY;
                txClptStatus.BufferPtr            = instancePtr->TxBufferPtr;
                txClptStatus.SizeInBytes          = instancePtr->TxSizeInBytes;
                txClptStatus.RemainingSizeInBytes = remainingSzBytes;
                txClptStatus.ErrorCodeMask        = uartErrorStatus;
                txClptStatus.IsTxComplete         = TRUE;
                Uart_Hal_TxCompleteCallback(instancePtr, &txClptStatus, instancePtr->UserArgsPtr);
            }
            else
            {
                /* nothing */
            }
        }
        else
        {
            /* nothing */
        }
    }
    else
    {
        /* nothing */
    }
}
/* ========================================================================== */
/*                 Private Functions                                          */
/* ========================================================================== */

static void Uart_Hal_ReceiveTillFifoEmptyOrDataOver(Uart_Hal_InstanceType* instancePtr)
{
    DL_UNICOMM_Inst_Regs* unicomm;
    uint8*                buffPtr;
    uint32                rxReceivedBytes;

    unicomm = instancePtr->HwRegsPtr;

    while ((instancePtr->RxRemainingSizeInBytes) > 0U && !DL_UART_isRXFIFOEmpty(unicomm))
    {
        buffPtr         = instancePtr->RxBufferPtr + (instancePtr->RxSizeInBytes - instancePtr->RxRemainingSizeInBytes);
        rxReceivedBytes = DL_UART_drainRXFIFO(unicomm, buffPtr, instancePtr->RxRemainingSizeInBytes);
        instancePtr->RxRemainingSizeInBytes -= rxReceivedBytes;
    }
}

static void Uart_Hal_TransmitRemainingBytes(Uart_Hal_InstanceType* instancePtr)
{
    DL_UNICOMM_Inst_Regs* unicomm = instancePtr->HwRegsPtr;
    const uint8*          buffPtr;
    while (!DL_UART_isTXFIFOFull(unicomm) && (instancePtr->TxRemainingSizeInBytes) > 0U)
    {
        /* Transmit byte wise */
        buffPtr = instancePtr->TxBufferPtr + (instancePtr->TxSizeInBytes - instancePtr->TxRemainingSizeInBytes);
        DL_UART_transmitData(unicomm, *(buffPtr));
        instancePtr->TxRemainingSizeInBytes -= 1U;
    }
}

static inline void Uart_Hal_RxCompleteHandler(Uart_Hal_InstanceType* instancePtr, Uart_Hal_RxStatusType* rxClptStatus)
{
    DL_UNICOMM_Inst_Regs* unicomm = instancePtr->HwRegsPtr;

    rxClptStatus->BufferPtr            = instancePtr->RxBufferPtr;
    rxClptStatus->SizeInBytes          = instancePtr->RxSizeInBytes;
    rxClptStatus->RemainingSizeInBytes = instancePtr->RxRemainingSizeInBytes;
    rxClptStatus->IsRxComplete         = TRUE;
    rxClptStatus->ErrorCodeMask        = DL_UART_getRawInterruptStatus(unicomm, UART_HAL_RX_ERROR_INTR_MASK);
    DL_UART_clearInterruptStatus(unicomm, UART_HAL_RX_ERROR_INTR_MASK | DL_UART_INTERRUPT_RX);
    DL_UART_disableInterrupt(unicomm, UART_HAL_RX_ERROR_INTR_MASK | DL_UART_INTERRUPT_RX);
    Uart_Hal_RxCompleteCallback(instancePtr, rxClptStatus, instancePtr->UserArgsPtr);
}

static DL_DMA_TRIGGER_SOURCE Uart_Hal_GetDmaTxTriggerSrc(Uart_Hal_InstanceType* instancePtr)
{
    DL_DMA_TRIGGER_SOURCE trgSrc;
    DL_UNICOMM_Inst_Regs* unicomm = instancePtr->HwRegsPtr;

    if (UC0_INST_PTR == unicomm)
    {
        trgSrc = DL_DMA_TRIGGER_SOURCE_UC0_TX;
    }
    else if (UC1_INST_PTR == unicomm)
    {
        trgSrc = DL_DMA_TRIGGER_SOURCE_UC1_TX;
    }
    else if (UC2_INST_PTR == unicomm)
    {
        trgSrc = DL_DMA_TRIGGER_SOURCE_UC2_TX;
    }
    else if (UC3_INST_PTR == unicomm)
    {
        trgSrc = DL_DMA_TRIGGER_SOURCE_UC3_TX;
    }
    else if (UC4_INST_PTR == unicomm)
    {
        trgSrc = DL_DMA_TRIGGER_SOURCE_UC4_TX;
    }
    else if (UC5_INST_PTR == unicomm)
    {
        trgSrc = DL_DMA_TRIGGER_SOURCE_UC5_TX;
    }
    else
    {
        trgSrc = DL_DMA_TRIGGER_SOURCE_DMA_SOFTWARE_TRIGGER;
    }

    return trgSrc;
}

static DL_DMA_TRIGGER_SOURCE Uart_Hal_GetDmaRxTriggerSrc(Uart_Hal_InstanceType* instancePtr)
{
    DL_DMA_TRIGGER_SOURCE trgSrc;
    DL_UNICOMM_Inst_Regs* unicomm = instancePtr->HwRegsPtr;

    if (UC0_INST_PTR == unicomm)
    {
        trgSrc = DL_DMA_TRIGGER_SOURCE_UC0_RX;
    }
    else if (UC1_INST_PTR == unicomm)
    {
        trgSrc = DL_DMA_TRIGGER_SOURCE_UC1_RX;
    }
    else if (UC2_INST_PTR == unicomm)
    {
        trgSrc = DL_DMA_TRIGGER_SOURCE_UC2_RX;
    }
    else if (UC3_INST_PTR == unicomm)
    {
        trgSrc = DL_DMA_TRIGGER_SOURCE_UC3_RX;
    }
    else if (UC4_INST_PTR == unicomm)
    {
        trgSrc = DL_DMA_TRIGGER_SOURCE_UC4_RX;
    }
    else if (UC5_INST_PTR == unicomm)
    {
        trgSrc = DL_DMA_TRIGGER_SOURCE_UC5_RX;
    }
    else
    {
        trgSrc = DL_DMA_TRIGGER_SOURCE_DMA_SOFTWARE_TRIGGER;
    }

    return trgSrc;
}

/* ========================================================================== */
/*                 Private Callback Handlers                                  */
/* ========================================================================== */

/*
 * UART HAL TX complete callback - required by UART HAL but not used
 * in polling mode.
 */
__WEAK void Uart_Hal_TxCompleteCallback(Uart_Hal_InstanceType* instancePtr, Uart_Hal_TxStatusType* statusPtr,
                                        void* userArgsPtr)
{
    (void)instancePtr;
    (void)statusPtr;
    (void)userArgsPtr;
}

/*
 * UART HAL RX complete callback - required by UART HAL but not used
 * in this example.
 */
__WEAK void Uart_Hal_RxCompleteCallback(Uart_Hal_InstanceType* instancePtr, Uart_Hal_RxStatusType* statusPtr,
                                        void* userArgsPtr)
{
    (void)instancePtr;
    (void)statusPtr;
    (void)userArgsPtr;
}
/* ========================================================================== */
/*                 Test/Debug/Other Sections                                  */
/* ========================================================================== */
