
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

#include "Lin_Hal.h"
#include "dl_common.h"
#include "dl_unicomm.h"
#include "dl_unicommuart.h"
#include "arch_cpu_cfg.h"
#include "core_cm33.h"

/* ========================================================================== */
/*                 Private Definitions and Macros                             */
/* ========================================================================== */
// Kept hardcoded intentionally to serve as the default fallback value when no override is provided.
#define LIN_HAL_DEFAULT_BAUD_RATE_BPS   (19200U)
#define LIN_HAL_DEFAULT_INPUT_CLOCK_HZ  (125000000U)
#define LIN_HAL_DEFAULT_LENGTH_BYTES    (8U)
#define LIN_HAL_DEFAULT_HEADER_FRAME_ID (0U)

#define LIN_HAL_MAX_FRAME_ID           (0x3FU)
#define LIN_HAL_MAX_DATA_LENGTH_BYTES  (8U)
#define LIN_HAL_SYNC_BYTE              (0x55U)
#define LIN_HAL_BREAK_TBIT_COUNT       (13U)
#define LIN_HAL_BREAK_VALID_MIN_TENTHS (95U)
#define LIN_HAL_BREAK_VALID_MAX_TENTHS (200U)
#define LIN_HAL_MAX_BAUD_RATE_BPS      (115200U)
#define LIN_HAL_UART_OVERSAMPLE_RATIO  (16U)

/* Divides the UART functional clock so the 16-bit LINC0/LINC1 edge-capture counters don't
 * overflow across a 20-Tbit break window. */
#define LIN_HAL_CLOCK_DIVIDE_RATIO_VALUE (2U)

/* Named values for Lin_Hal_StartControllerTransfer()'s interruptMode parameter. */
#define LIN_HAL_TRANSFER_POLLING   (FALSE)
#define LIN_HAL_TRANSFER_INTERRUPT (TRUE)

#define LIN_HAL_ERROR_INTERRUPT_MASK                                                                    \
    (DL_UART_INTERRUPT_OVERRUN_ERROR | DL_UART_INTERRUPT_BREAK_ERROR | DL_UART_INTERRUPT_PARITY_ERROR | \
     DL_UART_INTERRUPT_FRAMING_ERROR | DL_UART_INTERRUPT_RX_TIMEOUT_ERROR | DL_UART_INTERRUPT_NOISE_ERROR)

#define LIN_HAL_TRANSFER_INTERRUPT_MASK (DL_UART_INTERRUPT_TX | DL_UART_INTERRUPT_RX | DL_UART_INTERRUPT_EOT_DONE)

#define LIN_HAL_EDGE_INTERRUPT_MASK                                                                            \
    (DL_UART_INTERRUPT_LIN_FALLING_EDGE | DL_UART_INTERRUPT_LIN_RISING_EDGE | DL_UART_INTERRUPT_RXD_NEG_EDGE | \
     DL_UART_INTERRUPT_RXD_POS_EDGE)

#define LIN_HAL_ALL_INTERRUPTS_MASK                                                                 \
    (LIN_HAL_ERROR_INTERRUPT_MASK | LIN_HAL_TRANSFER_INTERRUPT_MASK | LIN_HAL_EDGE_INTERRUPT_MASK | \
     DL_UART_INTERRUPT_LIN_COUNTER_OVERFLOW)

/* ========================================================================== */
/*                 Private Function Prototypes                                */
/* ========================================================================== */

static uint8   Lin_Hal_CalculateProtectedId(uint8 frameId);
static uint8   Lin_Hal_ComputeChecksum(const uint8* dataPtr, uint8 dataLen, uint8 frameId);
static boolean Lin_Hal_AreTransferParamsValid(const Lin_Hal_TransferParamsType* paramsPtr);
static void    Lin_Hal_DrainRxFifo(DL_UNICOMM_Inst_Regs* hwRegsPtr);
static void    Lin_Hal_ServiceTxFifo(Lin_Hal_InstanceType* instancePtr, boolean interruptMode);
static void    Lin_Hal_GenerateBreak(Lin_Hal_InstanceType* instancePtr);
static void    Lin_Hal_RearmForNextHeader(Lin_Hal_InstanceType* instancePtr);
static sint32  Lin_Hal_StartControllerTransfer(Lin_Hal_InstanceType*             instancePtr,
                                               const Lin_Hal_TransferParamsType* paramsPtr, boolean interruptMode);
sint32 Lin_Hal_TargetTransferInterrupt(Lin_Hal_InstanceType* instancePtr, const Lin_Hal_TransferParamsType* paramsPtr);
static void   Lin_Hal_ProcessControllerRxByte(Lin_Hal_InstanceType* instancePtr, uint8 rxByte, boolean invokeCallback);
static void   Lin_Hal_ProcessTargetHeaderByte(Lin_Hal_InstanceType* instancePtr, uint8 rxByte);
static void   Lin_Hal_ProcessResponseByte(Lin_Hal_InstanceType* instancePtr, uint8 rxByte, boolean invokeCallback);
static void   Lin_Hal_CompleteTransfer(Lin_Hal_InstanceType* instancePtr, boolean invokeCallback);
static void   Lin_Hal_AbortTransfer(Lin_Hal_InstanceType* instancePtr, uint32 errorStatus, boolean invokeCallback);
static void   Lin_Hal_HandleTargetEdgeInterrupt(Lin_Hal_InstanceType* instancePtr, DL_UART_IIDX interruptIndex);
static uint32 Lin_Hal_GetInterruptError(DL_UART_IIDX interruptIndex);

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

sint32 Lin_Hal_InitParamsSetDefault(Lin_Hal_InitParamsType* paramsPtr)
{
    sint32 status = LIN_HAL_ERROR_NONE;

    if (paramsPtr == NULL_PTR)
    {
        status = LIN_HAL_ERROR_INVALID_PARAMS;
    }
    else
    {
        paramsPtr->HwRegsPtr     = NULL_PTR;
        paramsPtr->UserArgsPtr   = NULL_PTR;
        paramsPtr->OperatingMode = LIN_HAL_MODE_CONTROLLER;
        paramsPtr->BaudRateBps   = LIN_HAL_DEFAULT_BAUD_RATE_BPS;
        paramsPtr->InputClockHz  = LIN_HAL_DEFAULT_INPUT_CLOCK_HZ;
    }

    return status;
}

sint32 Lin_Hal_TransferParamsSetDefault(Lin_Hal_TransferParamsType* paramsPtr)
{
    sint32 status = LIN_HAL_ERROR_NONE;

    if (paramsPtr == NULL_PTR)
    {
        status = LIN_HAL_ERROR_INVALID_PARAMS;
    }
    else
    {
        paramsPtr->EnableTransmit     = FALSE;
        paramsPtr->DataLenBytes       = LIN_HAL_DEFAULT_LENGTH_BYTES;
        paramsPtr->FrameId            = LIN_HAL_DEFAULT_HEADER_FRAME_ID;
        paramsPtr->DataBufferPtr      = NULL_PTR;
        paramsPtr->ContinueProcessing = FALSE;
    }

    return status;
}

sint32 Lin_Hal_Init(Lin_Hal_InstanceType* instancePtr, const Lin_Hal_InitParamsType* paramsPtr)
{
    sint32 status = LIN_HAL_ERROR_NONE;

    if ((instancePtr == NULL_PTR) || (paramsPtr == NULL_PTR) || (paramsPtr->HwRegsPtr == NULL_PTR))
    {
        status = LIN_HAL_ERROR_INVALID_PARAMS;
    }
    else if (paramsPtr->OperatingMode >= LIN_HAL_MODE_TYPE_COUNT)
    {
        status = LIN_HAL_ERROR_INVALID_PARAMS;
    }
    else if ((paramsPtr->BaudRateBps == 0U) || (paramsPtr->BaudRateBps > LIN_HAL_MAX_BAUD_RATE_BPS))
    {
        status = LIN_HAL_ERROR_INVALID_PARAMS;
    }
    /* Input clock must be at least 16x the baud rate to support the UART's 16x oversampling. */
    else if (paramsPtr->InputClockHz < (paramsPtr->BaudRateBps * LIN_HAL_UART_OVERSAMPLE_RATIO))
    {
        status = LIN_HAL_ERROR_INVALID_PARAMS;
    }
    else
    {
        DL_UART_Config      uartConfig;
        DL_UART_ClockConfig clockConfig;

        instancePtr->HwRegsPtr           = paramsPtr->HwRegsPtr;
        instancePtr->UserArgsPtr         = paramsPtr->UserArgsPtr;
        instancePtr->CurrentState        = LIN_HAL_STATE_UNCONFIGURED;
        instancePtr->OperatingMode       = paramsPtr->OperatingMode;
        instancePtr->EnableTransmit      = FALSE;
        instancePtr->BufferPtr           = NULL_PTR;
        instancePtr->SizeInBytes         = 0U;
        instancePtr->ReceivedFrameId     = 0U;
        instancePtr->TransferErrorStatus = 0U;
        instancePtr->BytesTransferred    = 0U;
        instancePtr->TxPhase             = LIN_HAL_TX_PHASE_DONE;
        instancePtr->HeaderState         = LIN_HAL_HEADER_STATE_WAIT_FOR_BREAK;
        uint32 uartFuncClockHz           = paramsPtr->InputClockHz / LIN_HAL_CLOCK_DIVIDE_RATIO_VALUE;
        instancePtr->TbitWidthCounts     = uartFuncClockHz / paramsPtr->BaudRateBps;
        instancePtr->TbitWidthCpuCycles  = (uint32)ARCH_CPU_CFG_FREQ_HZ / paramsPtr->BaudRateBps;

        DL_UART_reset(instancePtr->HwRegsPtr);

        if (FALSE == DL_UART_isPowerEnabled(instancePtr->HwRegsPtr))
        {
            DL_UNICOMM_enablePower(instancePtr->HwRegsPtr);
        }

        DL_UNICOMM_setIPMode(instancePtr->HwRegsPtr, DL_UNICOMM_UART);
        DL_UART_disable(instancePtr->HwRegsPtr);

        uartConfig.mode        = DL_UART_MODE_NORMAL;
        uartConfig.direction   = DL_UART_DIRECTION_TX_RX;
        uartConfig.flowControl = DL_UART_FLOW_CONTROL_NONE;
        uartConfig.parity      = DL_UART_PARITY_NONE;
        uartConfig.wordLength  = DL_UART_WORD_LENGTH_8_BITS;
        uartConfig.stopBits    = DL_UART_STOP_BITS_ONE;
        DL_UART_init(instancePtr->HwRegsPtr, &uartConfig);

        clockConfig.clockSel    = DL_UART_CLOCK_BUSCLK;
        clockConfig.divideRatio = DL_UART_CLOCK_DIVIDE_RATIO_2;
        DL_UART_setClockConfig(instancePtr->HwRegsPtr, &clockConfig);
        DL_UART_configBaudRate(instancePtr->HwRegsPtr, uartFuncClockHz, paramsPtr->BaudRateBps);
        DL_UART_setTXFIFOThreshold(instancePtr->HwRegsPtr, DL_UART_TX_FIFO_LEVEL_1_2_EMPTY);
        DL_UART_setRXFIFOThreshold(instancePtr->HwRegsPtr, DL_UART_RX_FIFO_LEVEL_NOT_EMPTY);

        DL_UART_enableLINReceptionCountControl(instancePtr->HwRegsPtr);
        DL_UART_enableLINFallingEdgeCapture(instancePtr->HwRegsPtr);
        DL_UART_enable(instancePtr->HwRegsPtr);

        DL_UART_disableInterrupt(instancePtr->HwRegsPtr, LIN_HAL_ALL_INTERRUPTS_MASK);
        DL_UART_clearInterruptStatus(instancePtr->HwRegsPtr, LIN_HAL_ALL_INTERRUPTS_MASK);

        instancePtr->CurrentState = LIN_HAL_STATE_READY;
        if (instancePtr->OperatingMode == LIN_HAL_MODE_TARGET)
        {
            Lin_Hal_RearmForNextHeader(instancePtr);
        }
    }

    return status;
}

sint32 Lin_Hal_ControllerTransferPolling(Lin_Hal_InstanceType* instancePtr, const Lin_Hal_TransferParamsType* paramsPtr)
{
    sint32 status;

    if ((instancePtr == NULL_PTR) || (paramsPtr == NULL_PTR))
    {
        status = LIN_HAL_ERROR_INVALID_PARAMS;
    }
    else if (instancePtr->OperatingMode != LIN_HAL_MODE_CONTROLLER)
    {
        status = LIN_HAL_ERROR_UNSUPPORTED_FEATURE;
    }
    else if (instancePtr->CurrentState != LIN_HAL_STATE_READY)
    {
        status = LIN_HAL_ERROR_HW_BUSY;
    }
    else
    {
        status = Lin_Hal_StartControllerTransfer(instancePtr, paramsPtr, LIN_HAL_TRANSFER_POLLING);
    }

    return status;
}

sint32 Lin_Hal_ControllerContinuePolling(Lin_Hal_InstanceType* instancePtr, Lin_Hal_TransactionStatusType* statusPtr)
{
    sint32 status = LIN_HAL_ERROR_NONE;

    if ((instancePtr == NULL_PTR) || (statusPtr == NULL_PTR))
    {
        status = LIN_HAL_ERROR_INVALID_PARAMS;
    }
    else if (instancePtr->OperatingMode != LIN_HAL_MODE_CONTROLLER)
    {
        status = LIN_HAL_ERROR_UNSUPPORTED_FEATURE;
    }
    else if (instancePtr->CurrentState != LIN_HAL_STATE_TRANSFER)
    {
        status = LIN_HAL_ERROR_HW_BUSY;
    }
    else
    {
        Lin_Hal_ServiceTxFifo(instancePtr, LIN_HAL_TRANSFER_POLLING);

        if (instancePtr->EnableTransmit == TRUE)
        {
            if ((instancePtr->TxPhase == LIN_HAL_TX_PHASE_DONE) && (DL_UART_isBusy(instancePtr->HwRegsPtr) == FALSE))
            {
                Lin_Hal_CompleteTransfer(instancePtr, FALSE);
            }
        }
        else
        {
            while ((DL_UART_isRXFIFOEmpty(instancePtr->HwRegsPtr) == FALSE) &&
                   (instancePtr->CurrentState == LIN_HAL_STATE_TRANSFER))
            {
                Lin_Hal_ProcessControllerRxByte(instancePtr, DL_UART_receiveData(instancePtr->HwRegsPtr), FALSE);
            }
        }

        statusPtr->BufferPtr          = instancePtr->BufferPtr;
        statusPtr->SizeInBytes        = instancePtr->BytesTransferred;
        statusPtr->ErrorCodeMask      = instancePtr->TransferErrorStatus;
        statusPtr->IsTransferComplete = (instancePtr->CurrentState == LIN_HAL_STATE_READY) ? TRUE : FALSE;
    }

    return status;
}

sint32 Lin_Hal_ControllerTransferInterrupt(Lin_Hal_InstanceType*             instancePtr,
                                           const Lin_Hal_TransferParamsType* paramsPtr)
{
    sint32 status;

    if ((instancePtr == NULL_PTR) || (paramsPtr == NULL_PTR))
    {
        status = LIN_HAL_ERROR_INVALID_PARAMS;
    }
    else if (instancePtr->OperatingMode != LIN_HAL_MODE_CONTROLLER)
    {
        status = LIN_HAL_ERROR_UNSUPPORTED_FEATURE;
    }
    else if (instancePtr->CurrentState != LIN_HAL_STATE_READY)
    {
        status = LIN_HAL_ERROR_HW_BUSY;
    }
    else
    {
        status = Lin_Hal_StartControllerTransfer(instancePtr, paramsPtr, LIN_HAL_TRANSFER_INTERRUPT);
    }

    return status;
}

void Lin_Hal_InterruptHandler(Lin_Hal_InstanceType* instancePtr)
{
    DL_UART_IIDX interruptIndex;

    if ((instancePtr == NULL_PTR) || (instancePtr->HwRegsPtr == NULL_PTR))
    {
        return;
    }

    do
    {
        uint32 errorStatus;

        interruptIndex = DL_UART_getPendingInterrupt(instancePtr->HwRegsPtr);
        errorStatus    = Lin_Hal_GetInterruptError(interruptIndex);

        if (errorStatus != 0U)
        {
            if ((interruptIndex == DL_UART_IIDX_BREAK_ERROR) &&
                (((instancePtr->OperatingMode == LIN_HAL_MODE_TARGET) &&
                  ((instancePtr->HeaderState == LIN_HAL_HEADER_STATE_WAIT_FOR_BREAK) ||
                   (instancePtr->HeaderState == LIN_HAL_HEADER_STATE_BREAK_FIELD))) ||
                 ((instancePtr->OperatingMode == LIN_HAL_MODE_CONTROLLER) &&
                  (instancePtr->HeaderState == LIN_HAL_HEADER_STATE_SYNC_FIELD_POS_EDGE))))
            {
                /* LIN break fields trigger a UART break-error interrupt as a normal side-effect of the
                 * protocol framing. Suppress the abort when the state machine is already waiting for or
                 * processing a break: TARGET in WAIT_FOR_BREAK/BREAK_FIELD, CONTROLLER in
                 * SYNC_FIELD_POS_EDGE (break was just transmitted and sync is being processed). */
            }
            else
            {
                Lin_Hal_AbortTransfer(instancePtr, errorStatus, TRUE);
            }
        }
        else
        {
            switch (interruptIndex)
            {
                case DL_UART_IIDX_LIN_FALLING_EDGE:
                case DL_UART_IIDX_LIN_RISING_EDGE:
                case DL_UART_IIDX_RXD_NEG_EDGE:
                case DL_UART_IIDX_RXD_POS_EDGE:
                    if (instancePtr->OperatingMode == LIN_HAL_MODE_TARGET)
                    {
                        Lin_Hal_HandleTargetEdgeInterrupt(instancePtr, interruptIndex);
                    }
                    break;

                case DL_UART_IIDX_RX:
                    while (DL_UART_isRXFIFOEmpty(instancePtr->HwRegsPtr) == FALSE)
                    {
                        uint8 rxByte = DL_UART_receiveData(instancePtr->HwRegsPtr);

                        if ((instancePtr->OperatingMode == LIN_HAL_MODE_TARGET) &&
                            (instancePtr->HeaderState != LIN_HAL_HEADER_STATE_DATA_FIELD))
                        {
                            Lin_Hal_ProcessTargetHeaderByte(instancePtr, rxByte);
                        }
                        else if (instancePtr->OperatingMode == LIN_HAL_MODE_CONTROLLER)
                        {
                            Lin_Hal_ProcessControllerRxByte(instancePtr, rxByte, TRUE);
                        }
                        else
                        {
                            Lin_Hal_ProcessResponseByte(instancePtr, rxByte, TRUE);
                        }
                    }
                    break;

                case DL_UART_IIDX_TX:
                    if (instancePtr->CurrentState == LIN_HAL_STATE_TRANSFER)
                    {
                        Lin_Hal_ServiceTxFifo(instancePtr, LIN_HAL_TRANSFER_INTERRUPT);
                    }
                    else
                    {
                        DL_UART_disableInterrupt(instancePtr->HwRegsPtr, DL_UART_INTERRUPT_TX);
                    }
                    break;

                case DL_UART_IIDX_EOT_DONE:
                    if ((instancePtr->CurrentState == LIN_HAL_STATE_TRANSFER) &&
                        (instancePtr->EnableTransmit == TRUE) && (instancePtr->TxPhase == LIN_HAL_TX_PHASE_DONE))
                    {
                        Lin_Hal_CompleteTransfer(instancePtr, TRUE);
                    }
                    break;

                default:
                    break;
            }
        }
    } while (interruptIndex != DL_UART_IIDX_NO_INTERRUPT);
}

sint32 Lin_Hal_TargetSetStop(Lin_Hal_InstanceType* instancePtr)
{
    sint32 status = LIN_HAL_ERROR_NONE;

    if (instancePtr == NULL_PTR)
    {
        status = LIN_HAL_ERROR_INVALID_PARAMS;
    }
    else if (instancePtr->OperatingMode != LIN_HAL_MODE_TARGET)
    {
        status = LIN_HAL_ERROR_UNSUPPORTED_FEATURE;
    }
    else
    {
        instancePtr->CurrentState = LIN_HAL_STATE_READY;
        instancePtr->TxPhase      = LIN_HAL_TX_PHASE_DONE;
        Lin_Hal_RearmForNextHeader(instancePtr);
    }

    return status;
}

sint32 Lin_Hal_DeInit(Lin_Hal_InstanceType* instancePtr)
{
    sint32 status = LIN_HAL_ERROR_NONE;

    if (instancePtr == NULL_PTR)
    {
        status = LIN_HAL_ERROR_INVALID_PARAMS;
    }
    else
    {
        DL_UART_disableInterrupt(instancePtr->HwRegsPtr, LIN_HAL_ALL_INTERRUPTS_MASK);
        DL_UART_disable(instancePtr->HwRegsPtr);
        DL_UART_clearInterruptStatus(instancePtr->HwRegsPtr, LIN_HAL_ALL_INTERRUPTS_MASK);
        instancePtr->CurrentState = LIN_HAL_STATE_UNCONFIGURED;
        instancePtr->TxPhase      = LIN_HAL_TX_PHASE_DONE;
    }

    return status;
}

/* ========================================================================== */
/*                 Private Functions                                          */
/* ========================================================================== */

static uint8 Lin_Hal_CalculateProtectedId(uint8 frameId)
{
    uint8 id = frameId & LIN_HAL_MAX_FRAME_ID;
    uint8 p0 = ((id >> 0U) & 1U) ^ ((id >> 1U) & 1U) ^ ((id >> 2U) & 1U) ^ ((id >> 4U) & 1U);
    uint8 p1 = (uint8)(~(((id >> 1U) & 1U) ^ ((id >> 3U) & 1U) ^ ((id >> 4U) & 1U) ^ ((id >> 5U) & 1U)) & 1U);

    return (uint8)(id | (p0 << 6U) | (p1 << 7U));
}

static uint8 Lin_Hal_ComputeChecksum(const uint8* dataPtr, uint8 dataLen, uint8 frameId)
{
    uint16 sum = Lin_Hal_CalculateProtectedId(frameId);
    uint8  index;

    for (index = 0U; index < dataLen; index++)
    {
        sum += dataPtr[index];
        if (sum > 0xFFU)
        {
            sum = (sum & 0xFFU) + 1U;
        }
    }

    return (uint8)(0xFFU - (sum & 0xFFU));
}

static boolean Lin_Hal_AreTransferParamsValid(const Lin_Hal_TransferParamsType* paramsPtr)
{
    boolean valid = TRUE;

    if ((paramsPtr == NULL_PTR) || (paramsPtr->FrameId > LIN_HAL_MAX_FRAME_ID))
    {
        valid = FALSE;
    }
    else if ((paramsPtr->DataLenBytes == 0xFFU) || (paramsPtr->DataLenBytes == 0U))
    {
        valid = FALSE;
    }
    else if (paramsPtr->DataLenBytes > LIN_HAL_MAX_DATA_LENGTH_BYTES)
    {
        valid = FALSE;
    }
    else if ((paramsPtr->DataLenBytes > 0U) && (paramsPtr->DataBufferPtr == NULL_PTR))
    {
        valid = FALSE;
    }

    return valid;
}

static void Lin_Hal_DrainRxFifo(DL_UNICOMM_Inst_Regs* hwRegsPtr)
{
    while (DL_UART_isRXFIFOEmpty(hwRegsPtr) == false)
    {
        (void)DL_UART_receiveData(hwRegsPtr);
    }
}

static void Lin_Hal_ServiceTxFifo(Lin_Hal_InstanceType* instancePtr, boolean interruptMode)
{
    while ((instancePtr->CurrentState == LIN_HAL_STATE_TRANSFER) && (instancePtr->TxPhase != LIN_HAL_TX_PHASE_DONE) &&
           (DL_UART_isTXFIFOFull(instancePtr->HwRegsPtr) == FALSE))
    {
        switch (instancePtr->TxPhase)
        {
            case LIN_HAL_TX_PHASE_SYNC:
                DL_UART_transmitData(instancePtr->HwRegsPtr, LIN_HAL_SYNC_BYTE);
                instancePtr->TxPhase = LIN_HAL_TX_PHASE_PID;
                break;

            case LIN_HAL_TX_PHASE_PID:
                DL_UART_transmitData(instancePtr->HwRegsPtr,
                                     Lin_Hal_CalculateProtectedId(instancePtr->ReceivedFrameId));
                instancePtr->TxPhase =
                    (instancePtr->EnableTransmit == TRUE) ? LIN_HAL_TX_PHASE_DATA : LIN_HAL_TX_PHASE_DONE;
                break;

            case LIN_HAL_TX_PHASE_DATA:
                if (instancePtr->BytesTransferred < instancePtr->SizeInBytes)
                {
                    DL_UART_transmitData(instancePtr->HwRegsPtr, instancePtr->BufferPtr[instancePtr->BytesTransferred]);
                    instancePtr->BytesTransferred++;
                }
                if (instancePtr->BytesTransferred == instancePtr->SizeInBytes)
                {
                    instancePtr->TxPhase = LIN_HAL_TX_PHASE_CHECKSUM;
                }
                break;

            case LIN_HAL_TX_PHASE_CHECKSUM:
            {
                uint8 checksum = Lin_Hal_ComputeChecksum(instancePtr->BufferPtr, instancePtr->SizeInBytes,
                                                         instancePtr->ReceivedFrameId);
                DL_UART_clearInterruptStatus(instancePtr->HwRegsPtr, DL_UART_INTERRUPT_EOT_DONE);
                DL_UART_transmitData(instancePtr->HwRegsPtr, checksum);
                instancePtr->TxPhase = LIN_HAL_TX_PHASE_DONE;
                break;
            }

            default:
                instancePtr->TxPhase = LIN_HAL_TX_PHASE_DONE;
                break;
        }
    }

    if ((interruptMode == LIN_HAL_TRANSFER_INTERRUPT) && (instancePtr->CurrentState == LIN_HAL_STATE_TRANSFER))
    {
        if (instancePtr->TxPhase == LIN_HAL_TX_PHASE_DONE)
        {
            DL_UART_disableInterrupt(instancePtr->HwRegsPtr, DL_UART_INTERRUPT_TX);
            if (instancePtr->EnableTransmit == TRUE)
            {
                DL_UART_enableInterrupt(instancePtr->HwRegsPtr, DL_UART_INTERRUPT_EOT_DONE);
            }
        }
        else
        {
            DL_UART_enableInterrupt(instancePtr->HwRegsPtr, DL_UART_INTERRUPT_TX);
        }
    }
}

static void Lin_Hal_GenerateBreak(Lin_Hal_InstanceType* instancePtr)
{
    /* Uses the M33 DWT cycle counter (DWT->CYCCNT) to time the break in CPU clock cycles. */
    uint32 breakCycles = instancePtr->TbitWidthCpuCycles * LIN_HAL_BREAK_TBIT_COUNT;
    uint32 startCycles;

    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    DWT->CTRL        |= DWT_CTRL_CYCCNTENA_Msk;
    startCycles       = DWT->CYCCNT;

    DL_UART_enableLINSendBreak(instancePtr->HwRegsPtr);
    while ((DWT->CYCCNT - startCycles) < breakCycles)
    {
    }
    DL_UART_disableLINSendBreak(instancePtr->HwRegsPtr);
}

static void Lin_Hal_RearmForNextHeader(Lin_Hal_InstanceType* instancePtr)
{
    DL_UNICOMM_Inst_Regs* hwRegsPtr = instancePtr->HwRegsPtr;

    instancePtr->HeaderState = LIN_HAL_HEADER_STATE_WAIT_FOR_BREAK;
    DL_UART_disableInterrupt(hwRegsPtr, LIN_HAL_TRANSFER_INTERRUPT_MASK | LIN_HAL_EDGE_INTERRUPT_MASK);
    Lin_Hal_DrainRxFifo(hwRegsPtr);

    DL_UART_clearInterruptStatus(hwRegsPtr, DL_UART_INTERRUPT_LIN_FALLING_EDGE);
    DL_UART_enableInterrupt(hwRegsPtr, DL_UART_INTERRUPT_LIN_FALLING_EDGE | LIN_HAL_ERROR_INTERRUPT_MASK);
}

static sint32 Lin_Hal_StartControllerTransfer(Lin_Hal_InstanceType*             instancePtr,
                                              const Lin_Hal_TransferParamsType* paramsPtr, boolean interruptMode)
{
    sint32 status = LIN_HAL_ERROR_NONE;

    if (Lin_Hal_AreTransferParamsValid(paramsPtr) == FALSE)
    {
        status = LIN_HAL_ERROR_INVALID_PARAMS;
    }
    else
    {
        instancePtr->BufferPtr           = paramsPtr->DataBufferPtr;
        instancePtr->SizeInBytes         = paramsPtr->DataLenBytes;
        instancePtr->ReceivedFrameId     = paramsPtr->FrameId;
        instancePtr->EnableTransmit      = paramsPtr->EnableTransmit;
        instancePtr->TransferErrorStatus = 0U;
        instancePtr->BytesTransferred    = 0U;
        instancePtr->TxPhase             = LIN_HAL_TX_PHASE_SYNC;
        instancePtr->HeaderState         = LIN_HAL_HEADER_STATE_SYNC_FIELD_POS_EDGE;
        instancePtr->CurrentState        = LIN_HAL_STATE_TRANSFER;

        DL_UART_disableInterrupt(instancePtr->HwRegsPtr, LIN_HAL_ALL_INTERRUPTS_MASK);
        DL_UART_clearInterruptStatus(instancePtr->HwRegsPtr, LIN_HAL_ALL_INTERRUPTS_MASK);
        Lin_Hal_DrainRxFifo(instancePtr->HwRegsPtr);

        Lin_Hal_GenerateBreak(instancePtr);
        if (interruptMode == LIN_HAL_TRANSFER_INTERRUPT)
        {
            uint32 interruptMask = LIN_HAL_ERROR_INTERRUPT_MASK;

            if (paramsPtr->EnableTransmit == FALSE)
            {
                interruptMask |= DL_UART_INTERRUPT_RX;
            }
            DL_UART_enableInterrupt(instancePtr->HwRegsPtr, interruptMask);
        }
        Lin_Hal_ServiceTxFifo(instancePtr, interruptMode);
    }

    return status;
}

sint32 Lin_Hal_TargetTransferInterrupt(Lin_Hal_InstanceType* instancePtr, const Lin_Hal_TransferParamsType* paramsPtr)
{
    sint32 status = LIN_HAL_ERROR_NONE;

    if (paramsPtr->ContinueProcessing == FALSE)
    {
        status = Lin_Hal_TargetSetStop(instancePtr);
    }
    else if (Lin_Hal_AreTransferParamsValid(paramsPtr) == FALSE)
    {
        status = LIN_HAL_ERROR_INVALID_PARAMS;
    }
    else
    {
        instancePtr->BufferPtr           = paramsPtr->DataBufferPtr;
        instancePtr->SizeInBytes         = paramsPtr->DataLenBytes;
        instancePtr->ReceivedFrameId     = paramsPtr->FrameId;
        instancePtr->EnableTransmit      = paramsPtr->EnableTransmit;
        instancePtr->TransferErrorStatus = 0U;
        instancePtr->BytesTransferred    = 0U;
        instancePtr->CurrentState        = LIN_HAL_STATE_TRANSFER;
        instancePtr->HeaderState         = LIN_HAL_HEADER_STATE_DATA_FIELD;

        instancePtr->TxPhase = LIN_HAL_TX_PHASE_DONE;
        DL_UART_disableInterrupt(instancePtr->HwRegsPtr, LIN_HAL_TRANSFER_INTERRUPT_MASK);
        DL_UART_clearInterruptStatus(instancePtr->HwRegsPtr, DL_UART_INTERRUPT_TX | DL_UART_INTERRUPT_EOT_DONE);

        if (paramsPtr->EnableTransmit == TRUE)
        {
            instancePtr->TxPhase = LIN_HAL_TX_PHASE_DATA;
            DL_UART_enableInterrupt(instancePtr->HwRegsPtr, LIN_HAL_ERROR_INTERRUPT_MASK);
            Lin_Hal_ServiceTxFifo(instancePtr, LIN_HAL_TRANSFER_INTERRUPT);
        }
        else
        {
            DL_UART_clearInterruptStatus(instancePtr->HwRegsPtr, DL_UART_INTERRUPT_RX);
            DL_UART_enableInterrupt(instancePtr->HwRegsPtr, DL_UART_INTERRUPT_RX | LIN_HAL_ERROR_INTERRUPT_MASK);
        }
    }

    return status;
}

static void Lin_Hal_ProcessControllerRxByte(Lin_Hal_InstanceType* instancePtr, uint8 rxByte, boolean invokeCallback)
{
    uint8 protectedId = Lin_Hal_CalculateProtectedId(instancePtr->ReceivedFrameId);

    if (instancePtr->HeaderState == LIN_HAL_HEADER_STATE_SYNC_FIELD_POS_EDGE)
    {
        if (rxByte == LIN_HAL_SYNC_BYTE)
        {
            instancePtr->HeaderState = LIN_HAL_HEADER_STATE_PID_FIELD;
        }
    }
    else if (instancePtr->HeaderState == LIN_HAL_HEADER_STATE_PID_FIELD)
    {
        if (rxByte == protectedId)
        {
            instancePtr->HeaderState = LIN_HAL_HEADER_STATE_DATA_FIELD;
        }
        else
        {
            Lin_Hal_AbortTransfer(instancePtr, LIN_HAL_TRANSFER_ERROR_BIT_ERROR, invokeCallback);
        }
    }
    else
    {
        Lin_Hal_ProcessResponseByte(instancePtr, rxByte, invokeCallback);
    }
}

static void Lin_Hal_ProcessTargetHeaderByte(Lin_Hal_InstanceType* instancePtr, uint8 rxByte)
{
    if (instancePtr->HeaderState == LIN_HAL_HEADER_STATE_SYNC_FIELD_POS_EDGE)
    {
        if (rxByte == LIN_HAL_SYNC_BYTE)
        {
            instancePtr->HeaderState = LIN_HAL_HEADER_STATE_PID_FIELD;
        }
        else
        {
            Lin_Hal_AbortTransfer(instancePtr, LIN_HAL_TRANSFER_ERROR_BIT_ERROR, TRUE);
        }
    }
    else if (instancePtr->HeaderState == LIN_HAL_HEADER_STATE_PID_FIELD)
    {
        uint8 frameId = rxByte & LIN_HAL_MAX_FRAME_ID;

        if (rxByte != Lin_Hal_CalculateProtectedId(frameId))
        {
            Lin_Hal_AbortTransfer(instancePtr, LIN_HAL_TRANSFER_ERROR_PARITY_ERROR, TRUE);
        }
        else
        {
            Lin_Hal_TransferParamsType params;
            sint32                     status;

            (void)Lin_Hal_TransferParamsSetDefault(&params);
            params.FrameId               = frameId;
            instancePtr->ReceivedFrameId = frameId;

            Lin_Hal_TargetHeaderReceivedCallback(instancePtr, &params, instancePtr->UserArgsPtr);

            status = Lin_Hal_TargetTransferInterrupt(instancePtr, &params);
            if (status != LIN_HAL_ERROR_NONE)
            {
                Lin_Hal_AbortTransfer(instancePtr, LIN_HAL_TRANSFER_ERROR_INVALID_PARAMS, TRUE);
            }
        }
    }
    else
    {
        Lin_Hal_AbortTransfer(instancePtr, LIN_HAL_TRANSFER_ERROR_BIT_ERROR, TRUE);
    }
}

static void Lin_Hal_ProcessResponseByte(Lin_Hal_InstanceType* instancePtr, uint8 rxByte, boolean invokeCallback)
{
    if ((instancePtr->CurrentState != LIN_HAL_STATE_TRANSFER) || (instancePtr->EnableTransmit == TRUE))
    {
        return;
    }

    if (instancePtr->BytesTransferred < instancePtr->SizeInBytes)
    {
        instancePtr->BufferPtr[instancePtr->BytesTransferred] = rxByte;
        instancePtr->BytesTransferred++;
    }
    else
    {
        uint8 expectedChecksum = Lin_Hal_ComputeChecksum(instancePtr->BufferPtr, (uint8)instancePtr->SizeInBytes,
                                                         instancePtr->ReceivedFrameId);

        if (rxByte != expectedChecksum)
        {
            Lin_Hal_AbortTransfer(instancePtr, LIN_HAL_TRANSFER_ERROR_CHECKSUM_ERROR, invokeCallback);
        }
        else
        {
            Lin_Hal_CompleteTransfer(instancePtr, invokeCallback);
        }
    }
}

static void Lin_Hal_CompleteTransfer(Lin_Hal_InstanceType* instancePtr, boolean invokeCallback)
{
    Lin_Hal_TransactionStatusType transferStatus;
    boolean                       wasTransmit = instancePtr->EnableTransmit;

    DL_UART_disableInterrupt(instancePtr->HwRegsPtr, LIN_HAL_TRANSFER_INTERRUPT_MASK);
    instancePtr->CurrentState         = LIN_HAL_STATE_READY;
    instancePtr->TxPhase              = LIN_HAL_TX_PHASE_DONE;
    transferStatus.BufferPtr          = instancePtr->BufferPtr;
    transferStatus.SizeInBytes        = instancePtr->BytesTransferred;
    transferStatus.ErrorCodeMask      = instancePtr->TransferErrorStatus;
    transferStatus.IsTransferComplete = TRUE;

    if (invokeCallback == TRUE)
    {
        if (wasTransmit == TRUE)
        {
            Lin_Hal_TxCompleteCallback(instancePtr, &transferStatus, instancePtr->UserArgsPtr);
        }
        else
        {
            Lin_Hal_RxCompleteCallback(instancePtr, &transferStatus, instancePtr->UserArgsPtr);
        }
    }

    if (instancePtr->OperatingMode == LIN_HAL_MODE_TARGET)
    {
        Lin_Hal_RearmForNextHeader(instancePtr);
    }
}

static void Lin_Hal_AbortTransfer(Lin_Hal_InstanceType* instancePtr, uint32 errorStatus, boolean invokeCallback)
{
    instancePtr->TransferErrorStatus |= errorStatus;
    instancePtr->CurrentState         = LIN_HAL_STATE_READY;
    instancePtr->TxPhase              = LIN_HAL_TX_PHASE_DONE;
    DL_UART_disableInterrupt(instancePtr->HwRegsPtr, LIN_HAL_TRANSFER_INTERRUPT_MASK);
    if (invokeCallback == TRUE)
    {
        Lin_Hal_ErrorCallback(instancePtr, instancePtr->TransferErrorStatus, instancePtr->UserArgsPtr);
    }

    if (instancePtr->OperatingMode == LIN_HAL_MODE_TARGET)
    {
        Lin_Hal_RearmForNextHeader(instancePtr);
    }
}

static void Lin_Hal_HandleTargetEdgeInterrupt(Lin_Hal_InstanceType* instancePtr, DL_UART_IIDX interruptIndex)
{
    DL_UNICOMM_Inst_Regs* hwRegsPtr = instancePtr->HwRegsPtr;

    if ((interruptIndex == DL_UART_IIDX_LIN_FALLING_EDGE) &&
        (instancePtr->HeaderState == LIN_HAL_HEADER_STATE_WAIT_FOR_BREAK))
    {
        instancePtr->HeaderState = LIN_HAL_HEADER_STATE_BREAK_FIELD;
        DL_UART_disableInterrupt(hwRegsPtr, DL_UART_INTERRUPT_LIN_FALLING_EDGE);
        DL_UART_enableLINRisingEdgeCapture(hwRegsPtr);
        DL_UART_clearInterruptStatus(hwRegsPtr, DL_UART_INTERRUPT_RXD_POS_EDGE);
        DL_UART_enableInterrupt(hwRegsPtr, DL_UART_INTERRUPT_RXD_POS_EDGE);
    }
    else if ((interruptIndex == DL_UART_IIDX_RXD_POS_EDGE) &&
             (instancePtr->HeaderState == LIN_HAL_HEADER_STATE_BREAK_FIELD))
    {
        uint32 counterValue  = DL_UART_getLINRisingEdgeCaptureValue(hwRegsPtr);
        uint32 minimumCounts = (instancePtr->TbitWidthCounts * LIN_HAL_BREAK_VALID_MIN_TENTHS) / 10U;
        uint32 maximumCounts = (instancePtr->TbitWidthCounts * LIN_HAL_BREAK_VALID_MAX_TENTHS) / 10U;

        DL_UART_disableInterrupt(hwRegsPtr, DL_UART_INTERRUPT_RXD_POS_EDGE);
        DL_UART_disableLINRisingEdgeCapture(hwRegsPtr);

        if ((counterValue > minimumCounts) && (counterValue < maximumCounts))
        {
            instancePtr->HeaderState = LIN_HAL_HEADER_STATE_SYNC_FIELD_POS_EDGE;
            DL_UART_clearInterruptStatus(hwRegsPtr, DL_UART_INTERRUPT_RX);
            DL_UART_enableInterrupt(hwRegsPtr, DL_UART_INTERRUPT_RX);
        }
        else
        {
            Lin_Hal_AbortTransfer(instancePtr, LIN_HAL_TRANSFER_ERROR_BIT_ERROR, TRUE);
        }
    }
    else
    {
    }
}

static uint32 Lin_Hal_GetInterruptError(DL_UART_IIDX interruptIndex)
{
    uint32 errorStatus = 0U;

    switch (interruptIndex)
    {
        case DL_UART_IIDX_PARITY_ERROR:
            errorStatus = LIN_HAL_TRANSFER_ERROR_PARITY_ERROR;
            break;

        case DL_UART_IIDX_RX_TIMEOUT_ERROR:
            errorStatus = LIN_HAL_TRANSFER_ERROR_TIMEOUT_ERROR;
            break;

        case DL_UART_IIDX_OVERRUN_ERROR:
        case DL_UART_IIDX_BREAK_ERROR:
        case DL_UART_IIDX_FRAMING_ERROR:
        case DL_UART_IIDX_NOISE_ERROR:
            errorStatus = LIN_HAL_TRANSFER_ERROR_BIT_ERROR;
            break;

        default:
            break;
    }

    return errorStatus;
}
