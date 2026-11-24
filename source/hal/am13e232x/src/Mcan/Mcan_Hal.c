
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

#include "Mcan_Hal.h"
#include "Mcan_Hal_MH.h"
#include "dl_mcan.h"

/* ========================================================================== */
/*                 Private Definitions and Macros                             */
/* ========================================================================== */

#define MCAN_HAL_INIT_TIMEOUT_COUNT (1000U)

/* ========================================================================== */
/*                 Private Function Prototypes                                */
/* ========================================================================== */

#if (MCAN_HAL_CFG_ERROR_CHECK == STD_ON)
static sint32 Mcan_Hal_ValidateInitParams(const Mcan_Hal_InitParamsType *paramsPtr);
static sint32 Mcan_Hal_ValidateTxConfig(const Mcan_Hal_TxConfigType *txConfigPtr, Mcan_Hal_MsgFormatType maxMsgFormat);
static sint32 Mcan_Hal_ValidateRxConfig(const Mcan_Hal_RxConfigType *rxConfigPtr, Mcan_Hal_MsgFormatType maxMsgFormat);
static sint32 Mcan_Hal_ValidateMsgRamBoundary(const Mcan_Hal_InitParamsType *paramsPtr);
static sint32 Mcan_Hal_ValidateNominalTiming(const Mcan_Hal_NominalPhaseTimingType *timingPtr);
static sint32 Mcan_Hal_ValidateDataTiming(const Mcan_Hal_DataPhaseTimingType *timingPtr);
#endif /* MCAN_HAL_CFG_ERROR_CHECK == STD_ON */

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

sint32 Mcan_Hal_InitParamsSetDefault(Mcan_Hal_InitParamsType *paramsPtr)
{
    sint32 retVal = MCAN_HAL_ERROR_NONE;

#if (MCAN_HAL_CFG_ERROR_CHECK == STD_ON)
    if (NULL_PTR == paramsPtr)
    {
        retVal = MCAN_HAL_ERROR_INVALID_PARAM_POINTER;
    }
    else
#endif
    {
        paramsPtr->HwRegsPtr                        = NULL_PTR;
        paramsPtr->UserArgsPtr                      = NULL_PTR;
        paramsPtr->MaxMsgFormat                     = MCAN_HAL_MSG_FORMAT_CLASSIC;
        paramsPtr->ErrorCb                          = NULL_PTR;
        paramsPtr->ErrorProcessingMode              = MCAN_HAL_PROCESSING_MODE_POLLING;
        paramsPtr->ErrorIntrMask                    = 0U;
        paramsPtr->TimestampPrescaler               = 0U;
        paramsPtr->TimeoutEnable                    = FALSE;
        paramsPtr->TimeoutPreload                   = 0xFFFFU;
        paramsPtr->EmulationEnable                  = FALSE;
        paramsPtr->EdgeFilteringEnable              = FALSE;
        paramsPtr->ProtocolExceptionHandlingDisable = FALSE;
        paramsPtr->WakeupRequestEnable              = FALSE;
        paramsPtr->AutoWakeupEnable                 = FALSE;
        paramsPtr->WatchdogCounterPreload           = 0U;

        paramsPtr->TxConfig.TxBufNum                  = 0U;
        paramsPtr->TxConfig.TxFifoSize                = 4U;
        paramsPtr->TxConfig.TxQueueMode               = FALSE;
        paramsPtr->TxConfig.TxBufElemSize             = MCAN_HAL_MSG_LEN_MAX_CLASSIC_BYTES;
        paramsPtr->TxConfig.TxEventFifoSize           = 4U;
        paramsPtr->TxConfig.TxEventFifoWatermark      = 0U;
        paramsPtr->TxConfig.TxProcessingMode          = MCAN_HAL_PROCESSING_MODE_POLLING;
        paramsPtr->TxConfig.TxConfirmationCb          = NULL_PTR;
        paramsPtr->TxConfig.TxIntrMask                = 0U;
        paramsPtr->TxConfig.DisableAutoRetransmission = FALSE;
        paramsPtr->TxConfig.EnableTransmitPause       = FALSE;

        paramsPtr->RxConfig.StdFilterCount            = 0U;
        paramsPtr->RxConfig.ExtFilterCount            = 0U;
        paramsPtr->RxConfig.RxFifo0Size               = 4U;
        paramsPtr->RxConfig.RxFifo0ElemSize           = MCAN_HAL_MSG_LEN_MAX_CLASSIC_BYTES;
        paramsPtr->RxConfig.RxFifo0Mode               = MCAN_HAL_RX_FIFO_MODE_BLOCKING;
        paramsPtr->RxConfig.RxFifo0Watermark          = 0U;
        paramsPtr->RxConfig.RxFifo1Size               = 0U;
        paramsPtr->RxConfig.RxFifo1ElemSize           = MCAN_HAL_MSG_LEN_MAX_CLASSIC_BYTES;
        paramsPtr->RxConfig.RxFifo1Mode               = MCAN_HAL_RX_FIFO_MODE_BLOCKING;
        paramsPtr->RxConfig.RxFifo1Watermark          = 0U;
        paramsPtr->RxConfig.RxBufCount                = 0U;
        paramsPtr->RxConfig.RxBufElemSize             = MCAN_HAL_MSG_LEN_MAX_CLASSIC_BYTES;
        paramsPtr->RxConfig.AcceptNonMatchingStandard = MCAN_HAL_NON_MATCHING_ACCEPT_FIFO0;
        paramsPtr->RxConfig.AcceptNonMatchingExtended = MCAN_HAL_NON_MATCHING_ACCEPT_FIFO0;
        paramsPtr->RxConfig.RejectRemoteStandard      = TRUE;
        paramsPtr->RxConfig.RejectRemoteExtended      = TRUE;
        paramsPtr->RxConfig.ExtendedIdMask            = 0x1FFFFFFFU;
        paramsPtr->RxConfig.RxProcessingMode          = MCAN_HAL_PROCESSING_MODE_POLLING;
        paramsPtr->RxConfig.RxIndicationCb            = NULL_PTR;
        paramsPtr->RxConfig.RxDedicatedBufCb          = NULL_PTR;
        paramsPtr->RxConfig.RxIntrMask                = 0U;
    }

    return retVal;
}

sint32 Mcan_Hal_Init(Mcan_Hal_InstanceType *instancePtr, const Mcan_Hal_InitParamsType *paramsPtr)
{
    sint32             retVal = MCAN_HAL_ERROR_NONE;
    MCAN_Regs         *mcanPtr;
    DL_MCAN_InitParams dlInitParams;

#if (MCAN_HAL_CFG_ERROR_CHECK == STD_ON)
    if (NULL_PTR == instancePtr)
    {
        retVal = MCAN_HAL_ERROR_INVALID_INSTANCE;
    }
    else if ((NULL_PTR == paramsPtr) || (NULL_PTR == paramsPtr->HwRegsPtr))
    {
        retVal = MCAN_HAL_ERROR_INVALID_PARAM_POINTER;
    }
    else
    {
        retVal = Mcan_Hal_ValidateInitParams(paramsPtr);
    }

    if (MCAN_HAL_ERROR_NONE == retVal)
#endif
    {
        mcanPtr = (MCAN_Regs *)paramsPtr->HwRegsPtr;

        DL_MCAN_enablePower(mcanPtr);
        DL_MCAN_enableModuleClock(mcanPtr);

        /* Reset all MCAN configuration registers to hardware reset values before writing new
         * configuration. DL_MCAN_reset() asserts a full peripheral reset via the GPRCM reset
         * controller, which clears ALL MCAN registers */
        instancePtr->HwRegsPtr = paramsPtr->HwRegsPtr;
        Mcan_Hal_MH_Reset(instancePtr);

        /* Re-enable power and clock after the peripheral reset, then wait for
         * the RAM to be re-initialised before accessing any MCAN registers. */
        DL_MCAN_enablePower(mcanPtr);
        DL_MCAN_enableModuleClock(mcanPtr);

        instancePtr->HwRegsPtr           = paramsPtr->HwRegsPtr;
        instancePtr->UserArgsPtr         = paramsPtr->UserArgsPtr;
        instancePtr->MaxMsgFormat        = paramsPtr->MaxMsgFormat;
        instancePtr->TxProcessingMode    = paramsPtr->TxConfig.TxProcessingMode;
        instancePtr->RxProcessingMode    = paramsPtr->RxConfig.RxProcessingMode;
        instancePtr->TxConfirmationCb    = paramsPtr->TxConfig.TxConfirmationCb;
        instancePtr->RxIndicationCb      = paramsPtr->RxConfig.RxIndicationCb;
        instancePtr->RxDedicatedBufCb    = paramsPtr->RxConfig.RxDedicatedBufCb;
        instancePtr->ErrorProcessingMode = paramsPtr->ErrorProcessingMode;
        instancePtr->ErrorCb             = paramsPtr->ErrorCb;
        instancePtr->TxIntrMask          = paramsPtr->TxConfig.TxIntrMask;
        instancePtr->RxIntrMask          = paramsPtr->RxConfig.RxIntrMask;
        instancePtr->ErrorIntrMask       = paramsPtr->ErrorIntrMask;
        instancePtr->TxBufNum            = paramsPtr->TxConfig.TxBufNum;
        instancePtr->TxFifoSize          = paramsPtr->TxConfig.TxFifoSize;
        instancePtr->StdFilterCount      = paramsPtr->RxConfig.StdFilterCount;
        instancePtr->ExtFilterCount      = paramsPtr->RxConfig.ExtFilterCount;

        dlInitParams.fdMode          = (paramsPtr->MaxMsgFormat == MCAN_HAL_MSG_FORMAT_FD) ? 1U : 0U;
        dlInitParams.brsEnable       = (paramsPtr->MaxMsgFormat == MCAN_HAL_MSG_FORMAT_FD) ? 1U : 0U;
        dlInitParams.txpEnable       = (uint32_t)paramsPtr->TxConfig.EnableTransmitPause;
        dlInitParams.efbi            = (uint32_t)paramsPtr->EdgeFilteringEnable;
        dlInitParams.pxhddisable     = (uint32_t)paramsPtr->ProtocolExceptionHandlingDisable;
        dlInitParams.darEnable       = (uint32_t)paramsPtr->TxConfig.DisableAutoRetransmission;
        dlInitParams.wkupReqEnable   = (uint32_t)paramsPtr->WakeupRequestEnable;
        dlInitParams.autoWkupEnable  = (uint32_t)paramsPtr->AutoWakeupEnable;
        dlInitParams.emulationEnable = (uint32_t)paramsPtr->EmulationEnable;
        dlInitParams.wdcPreload      = (uint32_t)paramsPtr->WatchdogCounterPreload;
        dlInitParams.tdcEnable       = 0U;
        dlInitParams.tdcConfig.tdcf  = 0U;
        dlInitParams.tdcConfig.tdco  = 0U;

        (void)DL_MCAN_init(mcanPtr, &dlInitParams);

        Mcan_Hal_MH_Init(instancePtr, paramsPtr);

        Mcan_Hal_MH_InitGlobalFilter(instancePtr, paramsPtr);

        instancePtr->CurrentState = MCAN_HAL_STATE_INITIALIZED;

        /* Enable interrupts for all processing modes configured as INTERRUPT */
        (void)Mcan_Hal_EnableInterrupts(instancePtr);
    }

    return retVal;
}

sint32 Mcan_Hal_DeInit(Mcan_Hal_InstanceType *instancePtr)
{
    sint32     retVal = MCAN_HAL_ERROR_NONE;
    MCAN_Regs *mcanPtr;

#if (MCAN_HAL_CFG_ERROR_CHECK == STD_ON)
    if (NULL_PTR == instancePtr)
    {
        retVal = MCAN_HAL_ERROR_INVALID_INSTANCE;
    }
    else if (!((MCAN_HAL_STATE_INITIALIZED == instancePtr->CurrentState) ||
               (MCAN_HAL_STATE_STOP == instancePtr->CurrentState)))
    {
        retVal = MCAN_HAL_ERROR_INVALID_STATE;
    }
    else
#endif
    {
        mcanPtr = (MCAN_Regs *)instancePtr->HwRegsPtr;

        DL_MCAN_enableIntrLine(mcanPtr, (uint32_t)DL_MCAN_INTR_LINE_NUM_0, false);

        DL_MCAN_setOpMode(mcanPtr, (uint32_t)DL_MCAN_OPERATION_MODE_SW_INIT);

        DL_MCAN_clearIntrStatus(mcanPtr, DL_MCAN_INTR_MASK_ALL, DL_MCAN_INTR_SRC_MCAN_LINE_0);
        DL_MCAN_enableIntr(mcanPtr, DL_MCAN_INTR_MASK_ALL, false);

        instancePtr->HwRegsPtr           = NULL_PTR;
        instancePtr->UserArgsPtr         = NULL_PTR;
        instancePtr->TxConfirmationCb    = NULL_PTR;
        instancePtr->RxIndicationCb      = NULL_PTR;
        instancePtr->RxDedicatedBufCb    = NULL_PTR;
        instancePtr->ErrorCb             = NULL_PTR;
        instancePtr->TxIntrMask          = 0U;
        instancePtr->RxIntrMask          = 0U;
        instancePtr->ErrorIntrMask       = 0U;
        instancePtr->TxProcessingMode    = MCAN_HAL_PROCESSING_MODE_POLLING;
        instancePtr->RxProcessingMode    = MCAN_HAL_PROCESSING_MODE_POLLING;
        instancePtr->ErrorProcessingMode = MCAN_HAL_PROCESSING_MODE_POLLING;
        instancePtr->TxBufNum            = 0U;
        instancePtr->TxFifoSize          = 0U;
        instancePtr->StdFilterCount      = 0U;
        instancePtr->ExtFilterCount      = 0U;
        instancePtr->CurrentState        = MCAN_HAL_STATE_UNCONFIGURED;
    }

    return retVal;
}

sint32 Mcan_Hal_SetBaudrate(Mcan_Hal_InstanceType *instancePtr, const Mcan_Hal_BaudParamsType *baudParamsPtr)
{
    sint32                  retVal = MCAN_HAL_ERROR_NONE;
    MCAN_Regs              *mcanPtr;
    DL_MCAN_BitTimingParams dlBitTiming;

#if (MCAN_HAL_CFG_ERROR_CHECK == STD_ON)
    if (NULL_PTR == instancePtr)
    {
        retVal = MCAN_HAL_ERROR_INVALID_INSTANCE;
    }
    else if (NULL_PTR == baudParamsPtr)
    {
        retVal = MCAN_HAL_ERROR_INVALID_PARAM_POINTER;
    }
    else
    {
        retVal = Mcan_Hal_ValidateNominalTiming(&baudParamsPtr->NominalTiming);

        if ((MCAN_HAL_ERROR_NONE == retVal) && (instancePtr->MaxMsgFormat == MCAN_HAL_MSG_FORMAT_FD))
        {
            retVal = Mcan_Hal_ValidateDataTiming(&baudParamsPtr->DataTiming);
        }
    }

    if (MCAN_HAL_ERROR_NONE == retVal)
#endif
    {
        if (!((MCAN_HAL_STATE_INITIALIZED == instancePtr->CurrentState) ||
              (MCAN_HAL_STATE_STOP == instancePtr->CurrentState)))
        {
            retVal = MCAN_HAL_ERROR_INVALID_STATE;
        }
        else
        {
            mcanPtr = (MCAN_Regs *)instancePtr->HwRegsPtr;

            /* Driverlib stores (value - 1) in the register fields. */
            dlBitTiming.nomRatePrescalar  = (uint32_t)baudParamsPtr->NominalTiming.Prescaler - 1U;
            dlBitTiming.nomTimeSeg1       = (uint32_t)baudParamsPtr->NominalTiming.TimeSegment1 - 1U;
            dlBitTiming.nomTimeSeg2       = (uint32_t)baudParamsPtr->NominalTiming.TimeSegment2 - 1U;
            dlBitTiming.nomSynchJumpWidth = (uint32_t)baudParamsPtr->NominalTiming.SyncJumpWidth - 1U;

            if (instancePtr->MaxMsgFormat == MCAN_HAL_MSG_FORMAT_FD)
            {
                dlBitTiming.dataRatePrescalar  = (uint32_t)baudParamsPtr->DataTiming.Prescaler - 1U;
                dlBitTiming.dataTimeSeg1       = (uint32_t)baudParamsPtr->DataTiming.TimeSegment1 - 1U;
                dlBitTiming.dataTimeSeg2       = (uint32_t)baudParamsPtr->DataTiming.TimeSegment2 - 1U;
                dlBitTiming.dataSynchJumpWidth = (uint32_t)baudParamsPtr->DataTiming.SyncJumpWidth - 1U;

                (void)DL_MCAN_setTDC(mcanPtr, (baudParamsPtr->DataTiming.TdcEnable == TRUE) ? true : false,
                                     (uint32_t)baudParamsPtr->DataTiming.TdcOffset,
                                     (uint32_t)baudParamsPtr->DataTiming.TdcFilterWindowLength);
            }
            else
            {
                dlBitTiming.dataRatePrescalar  = 0U;
                dlBitTiming.dataTimeSeg1       = 0U;
                dlBitTiming.dataTimeSeg2       = 0U;
                dlBitTiming.dataSynchJumpWidth = 0U;
            }

            (void)DL_MCAN_setBitTime(mcanPtr, &dlBitTiming);

            instancePtr->CurrentState = MCAN_HAL_STATE_STOP;
        }
    }

    return retVal;
}

sint32 Mcan_Hal_Start(Mcan_Hal_InstanceType *instancePtr)
{
    sint32     retVal = MCAN_HAL_ERROR_NONE;
    MCAN_Regs *mcanPtr;

#if (MCAN_HAL_CFG_ERROR_CHECK == STD_ON)
    if (NULL_PTR == instancePtr)
    {
        retVal = MCAN_HAL_ERROR_INVALID_INSTANCE;
    }
    else
#endif
    {
        if (MCAN_HAL_STATE_STOP != instancePtr->CurrentState)
        {
            retVal = MCAN_HAL_ERROR_INVALID_STATE;
        }
        else
        {
            mcanPtr = (MCAN_Regs *)instancePtr->HwRegsPtr;

            DL_MCAN_setOpMode(mcanPtr, (uint32_t)DL_MCAN_OPERATION_MODE_NORMAL);

            instancePtr->CurrentState = MCAN_HAL_STATE_START;
        }
    }

    return retVal;
}

sint32 Mcan_Hal_Stop(Mcan_Hal_InstanceType *instancePtr)
{
    sint32     retVal = MCAN_HAL_ERROR_NONE;
    MCAN_Regs *mcanPtr;

#if (MCAN_HAL_CFG_ERROR_CHECK == STD_ON)
    if (NULL_PTR == instancePtr)
    {
        retVal = MCAN_HAL_ERROR_INVALID_INSTANCE;
    }
    else if (MCAN_HAL_STATE_UNCONFIGURED == instancePtr->CurrentState)
    {
        retVal = MCAN_HAL_ERROR_INVALID_STATE;
    }
    else
#endif
    {
        mcanPtr = (MCAN_Regs *)instancePtr->HwRegsPtr;

        /* Put in SW_INIT mode
         * MCAN has no separate graceful-stop bit, so call Mcan_Hal_GetStopStatus() before this function if bus-idle
         * verification is required before stopping. */
        DL_MCAN_setOpMode(mcanPtr, (uint32_t)DL_MCAN_OPERATION_MODE_SW_INIT);
        instancePtr->CurrentState = MCAN_HAL_STATE_STOP;
    }

    return retVal;
}

sint32 Mcan_Hal_GetStopStatus(const Mcan_Hal_InstanceType *instancePtr, boolean *isStopPtr)
{
    sint32     retVal = MCAN_HAL_ERROR_NONE;
    MCAN_Regs *mcanPtr;

#if (MCAN_HAL_CFG_ERROR_CHECK == STD_ON)
    if (NULL_PTR == instancePtr)
    {
        retVal = MCAN_HAL_ERROR_INVALID_INSTANCE;
    }
    else if (NULL_PTR == isStopPtr)
    {
        retVal = MCAN_HAL_ERROR_INVALID_PARAM_POINTER;
    }
    else if (MCAN_HAL_STATE_UNCONFIGURED == instancePtr->CurrentState)
    {
        retVal = MCAN_HAL_ERROR_INVALID_STATE;
    }
    else
#endif
    {
        mcanPtr    = (MCAN_Regs *)instancePtr->HwRegsPtr;
        *isStopPtr = FALSE;

        /* Stopped when MCAN_CCCR.INIT == 1 (SW_INIT mode).
         * This is set immediately by Mcan_Hal_Stop() (immediate stop), or
         * set by hardware after graceful stop via MCAN_CCCR.CSR (clock stop request). */
        if (DL_MCAN_getOpMode(mcanPtr) == (uint32_t)DL_MCAN_OPERATION_MODE_SW_INIT)
        {
            *isStopPtr = TRUE;
        }
    }

    return retVal;
}

sint32 Mcan_Hal_Reset(const Mcan_Hal_InstanceType *instancePtr)
{
    sint32     retVal = MCAN_HAL_ERROR_NONE;
    MCAN_Regs *mcanPtr;

#if (MCAN_HAL_CFG_ERROR_CHECK == STD_ON)
    if (NULL_PTR == instancePtr)
    {
        retVal = MCAN_HAL_ERROR_INVALID_INSTANCE;
    }
    else
#endif
    {
        if (!((MCAN_HAL_STATE_INITIALIZED == instancePtr->CurrentState) ||
              (MCAN_HAL_STATE_STOP == instancePtr->CurrentState)))
        {
            retVal = MCAN_HAL_ERROR_INVALID_STATE;
        }
        else
        {
            mcanPtr = (MCAN_Regs *)instancePtr->HwRegsPtr;
            DL_MCAN_setOpMode(mcanPtr, (uint32_t)DL_MCAN_OPERATION_MODE_SW_INIT);
            DL_MCAN_setOpMode(mcanPtr, (uint32_t)DL_MCAN_OPERATION_MODE_NORMAL);
        }
    }

    return retVal;
}

sint32 Mcan_Hal_ConfigureLoopbackMode(const Mcan_Hal_InstanceType *instancePtr, Mcan_Hal_LoopbackModeType mode)
{
    sint32     retVal = MCAN_HAL_ERROR_NONE;
    MCAN_Regs *mcanPtr;

#if (MCAN_HAL_CFG_ERROR_CHECK == STD_ON)
    if (NULL_PTR == instancePtr)
    {
        retVal = MCAN_HAL_ERROR_INVALID_INSTANCE;
    }
    else
#endif
    {
        if (MCAN_HAL_STATE_START == instancePtr->CurrentState)
        {
            retVal = MCAN_HAL_ERROR_INVALID_STATE;
        }
        else
        {
            mcanPtr = (MCAN_Regs *)instancePtr->HwRegsPtr;

            if (mode == MCAN_HAL_LOOPBACK_NONE)
            {
                DL_MCAN_lpbkModeEnable(mcanPtr, (uint32_t)DL_MCAN_LPBK_MODE_INTERNAL, false);
            }
            else if (mode == MCAN_HAL_LOOPBACK_INTERNAL)
            {
                DL_MCAN_lpbkModeEnable(mcanPtr, (uint32_t)DL_MCAN_LPBK_MODE_INTERNAL, true);
            }
            else
            {
                DL_MCAN_lpbkModeEnable(mcanPtr, (uint32_t)DL_MCAN_LPBK_MODE_EXTERNAL, true);
            }
        }
    }

    return retVal;
}

sint32 Mcan_Hal_MessageParamsSetDefault(Mcan_Hal_MessageParamsType *msgParamsPtr)
{
    sint32 retVal = MCAN_HAL_ERROR_NONE;

#if (MCAN_HAL_CFG_ERROR_CHECK == STD_ON)
    if (NULL_PTR == msgParamsPtr)
    {
        retVal = MCAN_HAL_ERROR_INVALID_PARAM_POINTER;
    }
    else
#endif
    {
        msgParamsPtr->MsgFormat                = MCAN_HAL_MSG_FORMAT_CLASSIC;
        msgParamsPtr->Direction                = MCAN_HAL_MSG_DIRECTION_TX;
        msgParamsPtr->MsgLength                = 0U;
        msgParamsPtr->StandardMessageID        = 0U;
        msgParamsPtr->ExtendedMessageID        = 0U;
        msgParamsPtr->UseExtendedID            = FALSE;
        msgParamsPtr->RTR                      = FALSE;
        msgParamsPtr->BRS                      = FALSE;
        msgParamsPtr->ESI                      = FALSE;
        msgParamsPtr->EFC                      = FALSE;
        msgParamsPtr->MessageMarker            = 0U;
        msgParamsPtr->TxBufferIndex            = 0U;
        msgParamsPtr->TxBufferType             = MCAN_HAL_TX_BUFFER_FIFO;
        msgParamsPtr->RxSource                 = MCAN_HAL_RX_FIFO_0;
        msgParamsPtr->AcceptedNonMatchingFrame = TRUE;
        msgParamsPtr->FilterIndex              = 0U;
        msgParamsPtr->RxTimestamp              = 0U;
    }

    return retVal;
}

sint32 Mcan_Hal_Tx(Mcan_Hal_InstanceType *instancePtr, const Mcan_Hal_MessageParamsType *msgParamsPtr,
                   const Mcan_Hal_TransferParamsType *transferParamsPtr)
{
    sint32     retVal = MCAN_HAL_ERROR_NONE;
    MCAN_Regs *mcanPtr;
    uint8      bufferIndex = 0U;

#if (MCAN_HAL_CFG_ERROR_CHECK == STD_ON)
    if (NULL_PTR == instancePtr)
    {
        retVal = MCAN_HAL_ERROR_INVALID_INSTANCE;
    }
    else if ((NULL_PTR == msgParamsPtr) || (NULL_PTR == transferParamsPtr) ||
             (NULL_PTR == transferParamsPtr->DataBufferPtr))
    {
        retVal = MCAN_HAL_ERROR_INVALID_PARAM_POINTER;
    }
    else if (MCAN_HAL_STATE_START != instancePtr->CurrentState)
    {
        retVal = MCAN_HAL_ERROR_INVALID_STATE;
    }
    else if (transferParamsPtr->DataLenBytes > Mcan_Hal_GetMaxMsgLength(msgParamsPtr->MsgFormat))
    {
        retVal = MCAN_HAL_ERROR_INVALID_PARAMS;
    }
    else
    {
        /* Valid parameters */
    }

    if (MCAN_HAL_ERROR_NONE == retVal)
#endif
    {
        mcanPtr = (MCAN_Regs *)instancePtr->HwRegsPtr;

        if (msgParamsPtr->TxBufferType == MCAN_HAL_TX_BUFFER_DEDICATED)
        {
            bufferIndex = msgParamsPtr->TxBufferIndex;

            /* Check if no pending request on the buffer */
            retVal = Mcan_Hal_MH_CheckTxDedicatedBufPending(instancePtr, bufferIndex);
        }
        else
        {
            /* FIFO or Queue: check full and get put index */
            retVal = Mcan_Hal_MH_CheckTxFifoFull(instancePtr);

            if (MCAN_HAL_ERROR_NONE == retVal)
            {
                bufferIndex = Mcan_Hal_MH_GetTxPutIndex(instancePtr);
            }
        }

        if (MCAN_HAL_ERROR_NONE == retVal)
        {
            Mcan_Hal_MH_WriteTxElem(instancePtr, bufferIndex, msgParamsPtr, transferParamsPtr);
            (void)DL_MCAN_TXBufAddReq(mcanPtr, (uint32_t)bufferIndex);
        }
    }

    return retVal;
}

sint32 Mcan_Hal_CancelTxBuffer(Mcan_Hal_InstanceType *instancePtr, uint8 bufferIndex)
{
    sint32     retVal = MCAN_HAL_ERROR_NONE;
    MCAN_Regs *mcanPtr;

#if (MCAN_HAL_CFG_ERROR_CHECK == STD_ON)
    if (NULL_PTR == instancePtr)
    {
        retVal = MCAN_HAL_ERROR_INVALID_INSTANCE;
    }
    else if (bufferIndex >= MCAN_HAL_TX_BUFFER_MAX)
    {
        retVal = MCAN_HAL_ERROR_INVALID_PARAMS;
    }
    else if ((instancePtr->TxBufNum == 0U) || (bufferIndex >= instancePtr->TxBufNum))
    {
        retVal = MCAN_HAL_ERROR_INVALID_PARAMS;
    }
    else
#endif
    {
        mcanPtr = (MCAN_Regs *)instancePtr->HwRegsPtr;
        (void)DL_MCAN_txBufCancellationReq(mcanPtr, (uint32_t)bufferIndex);
    }

    return retVal;
}

sint32 Mcan_Hal_GetTxBufTransmissionStatus(const Mcan_Hal_InstanceType *instancePtr, uint32 *txBtoMaskPtr)
{
    sint32 retVal = MCAN_HAL_ERROR_NONE;

#if (MCAN_HAL_CFG_ERROR_CHECK == STD_ON)
    if (NULL_PTR == instancePtr)
    {
        retVal = MCAN_HAL_ERROR_INVALID_INSTANCE;
    }
    else if (NULL_PTR == txBtoMaskPtr)
    {
        retVal = MCAN_HAL_ERROR_INVALID_PARAM_POINTER;
    }
    else
#endif
    {
        *txBtoMaskPtr = DL_MCAN_getTxBufTransmissionStatus((MCAN_Regs *)instancePtr->HwRegsPtr);
    }

    return retVal;
}

sint32 Mcan_Hal_CheckTxConfirmationPoll(const Mcan_Hal_InstanceType *instancePtr, boolean *isTransferCompletePtr)
{
    sint32     retVal = MCAN_HAL_ERROR_NONE;
    MCAN_Regs *mcanPtr;
    uint32     irStatus;

#if (MCAN_HAL_CFG_ERROR_CHECK == STD_ON)
    if (NULL_PTR == instancePtr)
    {
        retVal = MCAN_HAL_ERROR_INVALID_INSTANCE;
    }
    else if (NULL_PTR == isTransferCompletePtr)
    {
        retVal = MCAN_HAL_ERROR_INVALID_PARAM_POINTER;
    }
    else
#endif
    {
        mcanPtr                = (MCAN_Regs *)instancePtr->HwRegsPtr;
        *isTransferCompletePtr = FALSE;

        irStatus = DL_MCAN_getIntrStatus(mcanPtr);

        /* TX FIFO/Queue mode: check TX Event FIFO new entry flag */
        if (0U != (irStatus & DL_MCAN_INTR_SRC_TX_EVT_FIFO_NEW_ENTRY))
        {
            *isTransferCompletePtr = TRUE;
        }
        /* Dedicated TX buffer mode: check MCAN_TXBTO (Transmission Occurred) register */
        else if (0U != DL_MCAN_getTxBufTransmissionStatus(mcanPtr))
        {
            *isTransferCompletePtr = TRUE;
        }
        else
        {
            retVal = MCAN_HAL_FIFO_EMPTY;
        }
    }

    return retVal;
}

sint32 Mcan_Hal_TxEventFifoDequeue(Mcan_Hal_InstanceType *instancePtr, Mcan_Hal_TxEventFifoElementType *txEventElemPtr)
{
    sint32     retVal = MCAN_HAL_ERROR_NONE;
    MCAN_Regs *mcanPtr;
    uint8      getIndex = 0U;

#if (MCAN_HAL_CFG_ERROR_CHECK == STD_ON)
    if (NULL_PTR == instancePtr)
    {
        retVal = MCAN_HAL_ERROR_INVALID_INSTANCE;
    }
    else if (NULL_PTR == txEventElemPtr)
    {
        retVal = MCAN_HAL_ERROR_INVALID_PARAM_POINTER;
    }
    else
#endif
    {
        retVal = Mcan_Hal_MH_CheckTxEventFifoEmpty(instancePtr);

        if (MCAN_HAL_ERROR_NONE == retVal)
        {
            mcanPtr  = (MCAN_Regs *)instancePtr->HwRegsPtr;
            getIndex = Mcan_Hal_MH_GetTxEventGetIndex(instancePtr);

            Mcan_Hal_MH_ReadTxEventElem(instancePtr, txEventElemPtr);
            (void)DL_MCAN_writeTxEventFIFOAck(mcanPtr, (uint32_t)getIndex);
        }
    }

    return retVal;
}

sint32 Mcan_Hal_RxFifoPoll(Mcan_Hal_InstanceType *instancePtr)
{
    sint32     retVal = MCAN_HAL_ERROR_NONE;
    MCAN_Regs *mcanPtr;
    uint32     irStatus;
    boolean    anyActive = FALSE;

#if (MCAN_HAL_CFG_ERROR_CHECK == STD_ON)
    if (NULL_PTR == instancePtr)
    {
        retVal = MCAN_HAL_ERROR_INVALID_INSTANCE;
    }
    else if (MCAN_HAL_STATE_UNCONFIGURED == instancePtr->CurrentState)
    {
        retVal = MCAN_HAL_ERROR_INVALID_STATE;
    }
    else
#endif
    {
        mcanPtr  = (MCAN_Regs *)instancePtr->HwRegsPtr;
        irStatus = DL_MCAN_getIntrStatus(mcanPtr);

        /* RX FIFO 0 — new message */
        if (0U != (irStatus & DL_MCAN_INTR_SRC_RX_FIFO0_NEW_MSG))
        {
            anyActive = TRUE;
            DL_MCAN_clearIntrStatus(mcanPtr, DL_MCAN_INTR_SRC_RX_FIFO0_NEW_MSG, DL_MCAN_INTR_SRC_MCAN_LINE_0);

            if (instancePtr->RxIndicationCb != NULL_PTR)
            {
                instancePtr->RxIndicationCb(instancePtr, MCAN_HAL_RX_FIFO_0, instancePtr->UserArgsPtr);
            }
        }

        /* RX FIFO 1 — new message */
        if (0U != (irStatus & DL_MCAN_INTR_SRC_RX_FIFO1_NEW_MSG))
        {
            anyActive = TRUE;
            DL_MCAN_clearIntrStatus(mcanPtr, DL_MCAN_INTR_SRC_RX_FIFO1_NEW_MSG, DL_MCAN_INTR_SRC_MCAN_LINE_0);

            if (instancePtr->RxIndicationCb != NULL_PTR)
            {
                instancePtr->RxIndicationCb(instancePtr, MCAN_HAL_RX_FIFO_1, instancePtr->UserArgsPtr);
            }
        }

        if (anyActive == FALSE)
        {
            retVal = MCAN_HAL_FIFO_EMPTY;
        }
    }

    return retVal;
}

sint32 Mcan_Hal_RxFifoDequeue(Mcan_Hal_InstanceType *instancePtr, Mcan_Hal_RxFifoType rxFifo,
                              Mcan_Hal_MessageParamsType *msgParamsPtr, Mcan_Hal_TransferParamsType *transferParamsPtr)
{
    sint32     retVal = MCAN_HAL_ERROR_NONE;
    MCAN_Regs *mcanPtr;
    uint8      getIndex = 0U;

#if (MCAN_HAL_CFG_ERROR_CHECK == STD_ON)
    if (NULL_PTR == instancePtr)
    {
        retVal = MCAN_HAL_ERROR_INVALID_INSTANCE;
    }
    else if ((NULL_PTR == msgParamsPtr) || (NULL_PTR == transferParamsPtr) ||
             (NULL_PTR == transferParamsPtr->DataBufferPtr))
    {
        retVal = MCAN_HAL_ERROR_INVALID_PARAM_POINTER;
    }
    else if (MCAN_HAL_STATE_UNCONFIGURED == instancePtr->CurrentState)
    {
        retVal = MCAN_HAL_ERROR_INVALID_STATE;
    }
    else
#endif
    {
        retVal = Mcan_Hal_MH_CheckRxFifoEmpty(instancePtr, rxFifo);

        if (MCAN_HAL_ERROR_NONE == retVal)
        {
            mcanPtr  = (MCAN_Regs *)instancePtr->HwRegsPtr;
            getIndex = Mcan_Hal_MH_GetRxGetIndex(instancePtr, rxFifo);

            Mcan_Hal_MH_ReadRxFifo(instancePtr, rxFifo, getIndex, msgParamsPtr, transferParamsPtr);
            (void)DL_MCAN_writeRxFIFOAck(mcanPtr, (uint32_t)rxFifo, (uint32_t)getIndex);
        }
    }

    return retVal;
}

sint32 Mcan_Hal_RxBufPoll(Mcan_Hal_InstanceType *instancePtr, uint8 *bufferIndexPtr)
{
    sint32                  retVal = MCAN_HAL_ERROR_NONE;
    DL_MCAN_RxNewDataStatus ndatStatus;
    uint8                   i;

#if (MCAN_HAL_CFG_ERROR_CHECK == STD_ON)
    if (NULL_PTR == instancePtr)
    {
        retVal = MCAN_HAL_ERROR_INVALID_INSTANCE;
    }
    else if (NULL_PTR == bufferIndexPtr)
    {
        retVal = MCAN_HAL_ERROR_INVALID_PARAM_POINTER;
    }
    else if (MCAN_HAL_STATE_UNCONFIGURED == instancePtr->CurrentState)
    {
        retVal = MCAN_HAL_ERROR_INVALID_STATE;
    }
    else
#endif
    {
        DL_MCAN_getNewDataStatus((MCAN_Regs *)instancePtr->HwRegsPtr, &ndatStatus);

        retVal = MCAN_HAL_FIFO_EMPTY;

        /* Scan NDAT1 (buffers 0-31) first */
        for (i = 0U; i < 32U; i++)
        {
            if (0U != (ndatStatus.statusLow & ((uint32)1U << (uint32)i)))
            {
                *bufferIndexPtr = i;
                retVal          = MCAN_HAL_ERROR_NONE;
                break;
            }
        }

        /* If nothing in NDAT1, scan NDAT2 (buffers 32-63) */
        if (MCAN_HAL_FIFO_EMPTY == retVal)
        {
            for (i = 0U; i < 32U; i++)
            {
                if (0U != (ndatStatus.statusHigh & ((uint32)1U << (uint32)i)))
                {
                    *bufferIndexPtr = (uint8)(32U + i);
                    retVal          = MCAN_HAL_ERROR_NONE;
                    break;
                }
            }
        }
    }

    return retVal;
}

sint32 Mcan_Hal_RxDedicatedBufDequeue(Mcan_Hal_InstanceType *instancePtr, uint8 bufferIndex,
                                      Mcan_Hal_MessageParamsType  *msgParamsPtr,
                                      Mcan_Hal_TransferParamsType *transferParamsPtr)
{
    sint32                  retVal = MCAN_HAL_ERROR_NONE;
    DL_MCAN_RxNewDataStatus ndatStatus;
    uint32                  ndatBit;

#if (MCAN_HAL_CFG_ERROR_CHECK == STD_ON)
    if (NULL_PTR == instancePtr)
    {
        retVal = MCAN_HAL_ERROR_INVALID_INSTANCE;
    }
    else if ((NULL_PTR == msgParamsPtr) || (NULL_PTR == transferParamsPtr) ||
             (NULL_PTR == transferParamsPtr->DataBufferPtr))
    {
        retVal = MCAN_HAL_ERROR_INVALID_PARAM_POINTER;
    }
    else if (bufferIndex >= MCAN_HAL_RX_BUFFER_MAX)
    {
        retVal = MCAN_HAL_ERROR_INVALID_PARAMS;
    }
    else
#endif
    {
        /* Check NDAT flag before reading, the buffer is valid when the corresponding NDAT bit is set. */
        DL_MCAN_getNewDataStatus((MCAN_Regs *)instancePtr->HwRegsPtr, &ndatStatus);

        if (bufferIndex < 32U)
        {
            ndatBit = ndatStatus.statusLow & ((uint32)1U << (uint32)bufferIndex);
        }
        else
        {
            ndatBit = ndatStatus.statusHigh & ((uint32)1U << (uint32)(bufferIndex - 32U));
        }

        if (0U == ndatBit)
        {
            retVal = MCAN_HAL_FIFO_EMPTY;
        }
        else
        {
            Mcan_Hal_MH_ReadRxBuffer(instancePtr, bufferIndex, msgParamsPtr, transferParamsPtr);
        }
    }

    return retVal;
}

sint32 Mcan_Hal_AddOrUpdateRxFilterElement(Mcan_Hal_InstanceType              *instancePtr,
                                           const Mcan_Hal_RxFilterElementType *filterElementPtr)
{
    sint32 retVal = MCAN_HAL_ERROR_NONE;

#if (MCAN_HAL_CFG_ERROR_CHECK == STD_ON)
    if (NULL_PTR == instancePtr)
    {
        retVal = MCAN_HAL_ERROR_INVALID_INSTANCE;
    }
    else if (NULL_PTR == filterElementPtr)
    {
        retVal = MCAN_HAL_ERROR_INVALID_PARAM_POINTER;
    }
    else
    {
        if ((filterElementPtr->UseExtendedID == TRUE))
        {
            if (filterElementPtr->FilterIndex >= instancePtr->ExtFilterCount)
            {
                retVal = MCAN_HAL_ERROR_INVALID_PARAMS;
            }
        }
        else
        {
            if (filterElementPtr->FilterIndex >= instancePtr->StdFilterCount)
            {
                retVal = MCAN_HAL_ERROR_INVALID_PARAMS;
            }
        }
    }

    if (MCAN_HAL_ERROR_NONE == retVal)
#endif
    {
        Mcan_Hal_MH_WriteFilter(instancePtr, filterElementPtr);
    }

    return retVal;
}

sint32 Mcan_Hal_ClearRxFilterElement(Mcan_Hal_InstanceType              *instancePtr,
                                     const Mcan_Hal_RxFilterElementType *filterElementPtr)
{
    sint32 retVal = MCAN_HAL_ERROR_NONE;

#if (MCAN_HAL_CFG_ERROR_CHECK == STD_ON)
    if (NULL_PTR == instancePtr)
    {
        retVal = MCAN_HAL_ERROR_INVALID_INSTANCE;
    }
    else if (NULL_PTR == filterElementPtr)
    {
        retVal = MCAN_HAL_ERROR_INVALID_PARAM_POINTER;
    }
    else
    {
        if ((filterElementPtr->UseExtendedID == TRUE))
        {
            if (filterElementPtr->FilterIndex >= instancePtr->ExtFilterCount)
            {
                retVal = MCAN_HAL_ERROR_INVALID_PARAMS;
            }
        }
        else
        {
            if (filterElementPtr->FilterIndex >= instancePtr->StdFilterCount)
            {
                retVal = MCAN_HAL_ERROR_INVALID_PARAMS;
            }
        }
    }

    if (MCAN_HAL_ERROR_NONE == retVal)
#endif
    {
        Mcan_Hal_MH_ClearFilter(instancePtr, filterElementPtr);
    }

    return retVal;
}

sint32 Mcan_Hal_EnableInterrupts(const Mcan_Hal_InstanceType *instancePtr)
{
    sint32     retVal = MCAN_HAL_ERROR_NONE;
    MCAN_Regs *mcanPtr;

#if (MCAN_HAL_CFG_ERROR_CHECK == STD_ON)
    if (NULL_PTR == instancePtr)
    {
        retVal = MCAN_HAL_ERROR_INVALID_INSTANCE;
    }
    else if (MCAN_HAL_STATE_UNCONFIGURED == instancePtr->CurrentState)
    {
        retVal = MCAN_HAL_ERROR_INVALID_STATE;
    }
    else
#endif
    {
        mcanPtr            = (MCAN_Regs *)instancePtr->HwRegsPtr;
        uint32 intrMaskAll = 0x0U;

        /* RX interrupts Line 0 */
        if (instancePtr->RxProcessingMode == MCAN_HAL_PROCESSING_MODE_INTERRUPT)
        {
            intrMaskAll = intrMaskAll | instancePtr->RxIntrMask;
        }

        /* TX interrupts Line 0 */
        if (instancePtr->TxProcessingMode == MCAN_HAL_PROCESSING_MODE_INTERRUPT)
        {
            intrMaskAll = intrMaskAll | instancePtr->TxIntrMask;
        }

        /* Error interrupts Line 0 */
        if (instancePtr->ErrorProcessingMode == MCAN_HAL_PROCESSING_MODE_INTERRUPT)
        {
            intrMaskAll = intrMaskAll | instancePtr->ErrorIntrMask;
        }

        if ((instancePtr->RxProcessingMode == MCAN_HAL_PROCESSING_MODE_INTERRUPT) ||
            (instancePtr->TxProcessingMode == MCAN_HAL_PROCESSING_MODE_INTERRUPT) ||
            (instancePtr->ErrorProcessingMode == MCAN_HAL_PROCESSING_MODE_INTERRUPT))
        {
            DL_MCAN_selectIntrLine(mcanPtr, intrMaskAll, (uint32_t)DL_MCAN_INTR_LINE_NUM_0);

            DL_MCAN_enableIntr(mcanPtr, intrMaskAll, true);
            DL_MCAN_enableIntrLine(mcanPtr, (uint32_t)DL_MCAN_INTR_LINE_NUM_0, true);
            DL_MCAN_enableInterrupt(mcanPtr, DL_MCAN_INTERRUPT_LINE0);
        }
    }

    return retVal;
}

sint32 Mcan_Hal_DisableInterrupts(const Mcan_Hal_InstanceType *instancePtr)
{
    sint32     retVal = MCAN_HAL_ERROR_NONE;
    MCAN_Regs *mcanPtr;

#if (MCAN_HAL_CFG_ERROR_CHECK == STD_ON)
    if (NULL_PTR == instancePtr)
    {
        retVal = MCAN_HAL_ERROR_INVALID_INSTANCE;
    }
    else if (MCAN_HAL_STATE_UNCONFIGURED == instancePtr->CurrentState)
    {
        retVal = MCAN_HAL_ERROR_INVALID_STATE;
    }
    else
#endif
    {
        mcanPtr            = (MCAN_Regs *)instancePtr->HwRegsPtr;
        uint32 intrMaskAll = 0x0U;

        if (instancePtr->TxProcessingMode == MCAN_HAL_PROCESSING_MODE_INTERRUPT)
        {
            intrMaskAll = intrMaskAll | instancePtr->TxIntrMask;
        }
        if (instancePtr->RxProcessingMode == MCAN_HAL_PROCESSING_MODE_INTERRUPT)
        {
            intrMaskAll = intrMaskAll | instancePtr->RxIntrMask;
        }
        if (instancePtr->ErrorProcessingMode == MCAN_HAL_PROCESSING_MODE_INTERRUPT)
        {
            intrMaskAll = intrMaskAll | instancePtr->ErrorIntrMask;
        }

        if ((instancePtr->RxProcessingMode == MCAN_HAL_PROCESSING_MODE_INTERRUPT) ||
            (instancePtr->TxProcessingMode == MCAN_HAL_PROCESSING_MODE_INTERRUPT) ||
            (instancePtr->ErrorProcessingMode == MCAN_HAL_PROCESSING_MODE_INTERRUPT))
        {
            DL_MCAN_enableIntrLine(mcanPtr, (uint32_t)DL_MCAN_INTR_LINE_NUM_0, false);
            DL_MCAN_enableIntr(mcanPtr, intrMaskAll, false);
            DL_MCAN_disableInterrupt(mcanPtr, DL_MCAN_INTERRUPT_LINE0);
        }
    }

    return retVal;
}

void Mcan_Hal_InterruptHandler_Line0(Mcan_Hal_InstanceType *instancePtr)
{
    MCAN_Regs              *mcanPtr;
    uint32                  ir;
    DL_MCAN_RxNewDataStatus ndatStatus;
    uint32                  allErrMask;

    if (NULL_PTR == instancePtr)
    {
        return;
    }

    mcanPtr = (MCAN_Regs *)instancePtr->HwRegsPtr;

    ir = DL_MCAN_getIntrStatus(mcanPtr);
    DL_MCAN_clearIntrStatus(mcanPtr, ir, DL_MCAN_INTR_SRC_MCAN_LINE_0);

    /* TX Event FIFO new entry — notify callback.
     * The callback must call Mcan_Hal_TxEventFifoDequeue() to read the event element. */
    if ((0U != (ir & instancePtr->TxIntrMask & MCAN_HAL_INTR_SRC_TX_EVENT_FIFO_NEW_ENTRY)) &&
        (instancePtr->TxConfirmationCb != NULL_PTR))
    {
        instancePtr->TxConfirmationCb(instancePtr, instancePtr->UserArgsPtr);
    }

    /* TX Cancellation Finished */
    if ((0U != (ir & instancePtr->TxIntrMask & MCAN_HAL_INTR_SRC_TX_CANCEL_FINISH)) &&
        (instancePtr->TxConfirmationCb != NULL_PTR))
    {
        instancePtr->TxConfirmationCb(instancePtr, instancePtr->UserArgsPtr);
    }

    /* RX FIFO 0 — new message or watermark reached.
     * Callback must call Mcan_Hal_RxFifoDequeue() to read the frame. */
    if ((0U != (ir & instancePtr->RxIntrMask & MCAN_HAL_INTR_SRC_RX_FIFO0_NEW_MSG)) &&
        (instancePtr->RxIndicationCb != NULL_PTR))
    {
        instancePtr->RxIndicationCb(instancePtr, MCAN_HAL_RX_FIFO_0, instancePtr->UserArgsPtr);
    }

    /* RX FIFO 1 — new message or watermark reached */
    if ((0U != (ir & instancePtr->RxIntrMask & MCAN_HAL_INTR_SRC_RX_FIFO1_NEW_MSG)) &&
        (instancePtr->RxIndicationCb != NULL_PTR))
    {
        instancePtr->RxIndicationCb(instancePtr, MCAN_HAL_RX_FIFO_1, instancePtr->UserArgsPtr);
    }

    /* Dedicated RX buffer — new message stored */
    if ((0U != (ir & instancePtr->RxIntrMask & MCAN_HAL_INTR_SRC_RX_DEDICATED_BUF)) &&
        (instancePtr->RxDedicatedBufCb != NULL_PTR))
    {
        DL_MCAN_getNewDataStatus(mcanPtr, &ndatStatus);
        instancePtr->RxDedicatedBufCb(instancePtr, ndatStatus.statusLow, ndatStatus.statusHigh,
                                      instancePtr->UserArgsPtr);
    }

    /* High Priority Message — stored in FIFO/buffer indicated by MCAN_HPMS.
     * Callback must call Mcan_Hal_GetHighPriorityMsgStatus() to find the storage location. */
    if ((0U != (ir & instancePtr->RxIntrMask & MCAN_HAL_INTR_SRC_RX_HIGH_PRIORITY_MSG)) &&
        (instancePtr->RxIndicationCb != NULL_PTR))
    {
        instancePtr->RxIndicationCb(instancePtr, MCAN_HAL_RX_HIGH_PRIORITY, instancePtr->UserArgsPtr);
    }

    /* All error and status events — tx,rx,bus errors,protocol errors */
    allErrMask =
        instancePtr->ErrorIntrMask &
        (MCAN_HAL_INTR_SRC_ERR_ERROR_PASSIVE | MCAN_HAL_INTR_SRC_ERR_WARNING | MCAN_HAL_INTR_SRC_ERR_BUS_OFF |
         MCAN_HAL_INTR_SRC_ERR_MSG_RAM_ACCESS | MCAN_HAL_INTR_SRC_ERR_PROTOCOL_ARB |
         MCAN_HAL_INTR_SRC_ERR_PROTOCOL_DATA | MCAN_HAL_INTR_SRC_ERR_WATCHDOG |
         MCAN_HAL_INTR_SRC_ERR_BIT_ERR_UNCORRECTED | MCAN_HAL_INTR_SRC_ERR_LOGGING_OVERFLOW |
         MCAN_HAL_INTR_SRC_ERR_RESERVED_ADDR | MCAN_HAL_INTR_SRC_ERR_TIMEOUT | MCAN_HAL_INTR_SRC_ERR_TIMESTAMP_WRAP |
         MCAN_HAL_INTR_SRC_TX_EVENT_FIFO_ELEM_LOST | MCAN_HAL_INTR_SRC_TX_EVENT_FIFO_FULL |
         MCAN_HAL_INTR_SRC_RX_FIFO0_FULL | MCAN_HAL_INTR_SRC_RX_FIFO0_MSG_LOST | MCAN_HAL_INTR_SRC_RX_FIFO1_FULL |
         MCAN_HAL_INTR_SRC_RX_FIFO1_MSG_LOST);

    if ((0U != (ir & allErrMask)) && (instancePtr->ErrorCb != NULL_PTR))
    {
        instancePtr->ErrorCb(instancePtr, ir, instancePtr->UserArgsPtr);
    }
}

sint32 Mcan_Hal_GetProtocolControllerStatus(const Mcan_Hal_InstanceType *instancePtr,
                                            uint32                      *protocolControllerStatusPtr)
{
    sint32                 retVal = MCAN_HAL_ERROR_NONE;
    DL_MCAN_ProtocolStatus dlStatus;

#if (MCAN_HAL_CFG_ERROR_CHECK == STD_ON)
    if (NULL_PTR == instancePtr)
    {
        retVal = MCAN_HAL_ERROR_INVALID_INSTANCE;
    }
    else if (NULL_PTR == protocolControllerStatusPtr)
    {
        retVal = MCAN_HAL_ERROR_INVALID_PARAM_POINTER;
    }
    else
#endif
    {
        DL_MCAN_getProtocolStatus((MCAN_Regs *)instancePtr->HwRegsPtr, &dlStatus);

        *protocolControllerStatusPtr =
            ((uint32)dlStatus.lastErrCode & 0x7U) | (((uint32)dlStatus.act & 0x3U) << 3U) |
            (((uint32)dlStatus.errPassive & 0x1U) << 5U) | (((uint32)dlStatus.warningStatus & 0x1U) << 6U) |
            (((uint32)dlStatus.busOffStatus & 0x1U) << 7U) | (((uint32)dlStatus.dlec & 0x7U) << 8U) |
            (((uint32)dlStatus.resi & 0x1U) << 11U) | (((uint32)dlStatus.rbrs & 0x1U) << 12U) |
            (((uint32)dlStatus.rfdf & 0x1U) << 13U) | (((uint32)dlStatus.pxe & 0x1U) << 14U) |
            (((uint32)dlStatus.tdcv & 0x7FU) << 16U);
    }

    return retVal;
}

sint32 Mcan_Hal_GetErrorCounterStatus(Mcan_Hal_InstanceType *instancePtr, Mcan_Hal_ErrorCounterStatusType *counterPtr)
{
    sint32               retVal = MCAN_HAL_ERROR_NONE;
    DL_MCAN_ErrCntStatus dlErrCnt;

#if (MCAN_HAL_CFG_ERROR_CHECK == STD_ON)
    if (NULL_PTR == instancePtr)
    {
        retVal = MCAN_HAL_ERROR_INVALID_INSTANCE;
    }
    else if (NULL_PTR == counterPtr)
    {
        retVal = MCAN_HAL_ERROR_INVALID_PARAM_POINTER;
    }
    else
#endif
    {
        DL_MCAN_getErrCounters((MCAN_Regs *)instancePtr->HwRegsPtr, &dlErrCnt);

        counterPtr->TransmitErrorCounter = (uint8)dlErrCnt.transErrLogCnt;
        counterPtr->ReceiveErrorCounter  = (uint8)dlErrCnt.recErrCnt;
        counterPtr->ReceiveErrorPassive  = (boolean)((dlErrCnt.rpStatus != 0U) ? TRUE : FALSE);
        counterPtr->ErrorLoggingCounter  = (uint8)dlErrCnt.canErrLogCnt;
    }

    return retVal;
}

sint32 Mcan_Hal_GetHighPriorityMsgStatus(const Mcan_Hal_InstanceType        *instancePtr,
                                         Mcan_Hal_HighPriorityMsgStatusType *statusPtr)
{
    sint32                      retVal = MCAN_HAL_ERROR_NONE;
    DL_MCAN_HighPriorityMsgInfo dlHpm;

#if (MCAN_HAL_CFG_ERROR_CHECK == STD_ON)
    if (NULL_PTR == instancePtr)
    {
        retVal = MCAN_HAL_ERROR_INVALID_INSTANCE;
    }
    else if (NULL_PTR == statusPtr)
    {
        retVal = MCAN_HAL_ERROR_INVALID_PARAM_POINTER;
    }
    else
#endif
    {
        DL_MCAN_getHighPriorityMsgStatus((MCAN_Regs *)instancePtr->HwRegsPtr, &dlHpm);

        statusPtr->FilterList              = (boolean)((dlHpm.filterList != 0U) ? TRUE : FALSE);
        statusPtr->FilterIndex             = (uint8)dlHpm.filterIdx;
        statusPtr->MessageStorageIndicator = (uint8)dlHpm.msi;
        statusPtr->BufferIndex             = (uint8)dlHpm.bufIdx;
    }

    return retVal;
}

sint32 Mcan_Hal_GetMsgRamLayout(const Mcan_Hal_InstanceType *instancePtr, Mcan_Hal_MsgRamLayoutType *layoutPtr)
{
    sint32     retVal = MCAN_HAL_ERROR_NONE;
    MCAN_Regs *mcanPtr;

#if (MCAN_HAL_CFG_ERROR_CHECK == STD_ON)
    if (NULL_PTR == instancePtr)
    {
        retVal = MCAN_HAL_ERROR_INVALID_INSTANCE;
    }
    else if (NULL_PTR == layoutPtr)
    {
        retVal = MCAN_HAL_ERROR_INVALID_PARAM_POINTER;
    }
    else
#endif
    {
        mcanPtr = (MCAN_Regs *)instancePtr->HwRegsPtr;

        layoutPtr->StdFilterListAddr = (mcanPtr->MCANSS.MCAN.MCAN_SIDFC & MCAN_SIDFC_FLSSA_MASK);
        layoutPtr->ExtFilterListAddr = (mcanPtr->MCANSS.MCAN.MCAN_XIDFC & MCAN_XIDFC_FLESA_MASK);
        layoutPtr->TxBufferAddr      = (mcanPtr->MCANSS.MCAN.MCAN_TXBC & MCAN_TXBC_TBSA_MASK);
        layoutPtr->TxEventFifoAddr   = (mcanPtr->MCANSS.MCAN.MCAN_TXEFC & MCAN_TXEFC_EFSA_MASK);
        layoutPtr->RxFifo0Addr       = (mcanPtr->MCANSS.MCAN.MCAN_RXF0C & MCAN_RXF0C_F0SA_MASK);
        layoutPtr->RxFifo1Addr       = (mcanPtr->MCANSS.MCAN.MCAN_RXF1C & MCAN_RXF1C_F1SA_MASK);
        layoutPtr->RxBufferAddr      = (mcanPtr->MCANSS.MCAN.MCAN_RXBC & MCAN_RXBC_RBSA_MASK);
    }

    return retVal;
}

/* ========================================================================== */
/*                 Private Functions                                          */
/* ========================================================================== */

#if (MCAN_HAL_CFG_ERROR_CHECK == STD_ON)

static sint32 Mcan_Hal_ValidateInitParams(const Mcan_Hal_InitParamsType *paramsPtr)
{
    sint32 retVal = Mcan_Hal_ValidateTxConfig(&paramsPtr->TxConfig, paramsPtr->MaxMsgFormat);

    if (MCAN_HAL_ERROR_NONE == retVal)
    {
        retVal = Mcan_Hal_ValidateRxConfig(&paramsPtr->RxConfig, paramsPtr->MaxMsgFormat);
    }

    if (MCAN_HAL_ERROR_NONE == retVal)
    {
        retVal = Mcan_Hal_ValidateMsgRamBoundary(paramsPtr);
    }

    return retVal;
}

static sint32 Mcan_Hal_ValidateTxConfig(const Mcan_Hal_TxConfigType *txConfigPtr, Mcan_Hal_MsgFormatType maxMsgFormat)
{
    sint32 retVal = MCAN_HAL_ERROR_NONE;

    if (((uint32)txConfigPtr->TxBufNum + (uint32)txConfigPtr->TxFifoSize) > (uint32)MCAN_HAL_TX_BUFFER_MAX)
    {
        retVal = MCAN_HAL_ERROR_INVALID_PARAMS;
    }
    else if (txConfigPtr->TxEventFifoSize > 32U)
    {
        retVal = MCAN_HAL_ERROR_INVALID_PARAMS;
    }
    else if (txConfigPtr->TxEventFifoWatermark > txConfigPtr->TxEventFifoSize)
    {
        retVal = MCAN_HAL_ERROR_INVALID_PARAMS;
    }
    else if ((txConfigPtr->TxBufElemSize != 8U) && (txConfigPtr->TxBufElemSize != 12U) &&
             (txConfigPtr->TxBufElemSize != 16U) && (txConfigPtr->TxBufElemSize != 20U) &&
             (txConfigPtr->TxBufElemSize != 24U) && (txConfigPtr->TxBufElemSize != 32U) &&
             (txConfigPtr->TxBufElemSize != 48U) && (txConfigPtr->TxBufElemSize != 64U))
    {
        retVal = MCAN_HAL_ERROR_INVALID_PARAMS;
    }
    /* For Classic CAN, element size must be exactly 8 bytes (no FD payload) */
    else if ((maxMsgFormat == MCAN_HAL_MSG_FORMAT_CLASSIC) &&
             (txConfigPtr->TxBufElemSize != MCAN_HAL_MSG_LEN_MAX_CLASSIC_BYTES))
    {
        retVal = MCAN_HAL_ERROR_INVALID_PARAMS;
    }
    else
    {
        /* Valid */
    }

    return retVal;
}

static sint32 Mcan_Hal_ValidateRxConfig(const Mcan_Hal_RxConfigType *rxConfigPtr, Mcan_Hal_MsgFormatType maxMsgFormat)
{
    sint32 retVal = MCAN_HAL_ERROR_NONE;

    if (rxConfigPtr->StdFilterCount > MCAN_HAL_RX_STD_FILTER_ELEMENT_MAX)
    {
        retVal = MCAN_HAL_ERROR_INVALID_PARAMS;
    }
    else if (rxConfigPtr->ExtFilterCount > MCAN_HAL_RX_EXT_FILTER_ELEMENT_MAX)
    {
        retVal = MCAN_HAL_ERROR_INVALID_PARAMS;
    }
    else if (rxConfigPtr->RxFifo0Size > 64U)
    {
        retVal = MCAN_HAL_ERROR_INVALID_PARAMS;
    }
    else if (rxConfigPtr->RxFifo1Size > 64U)
    {
        retVal = MCAN_HAL_ERROR_INVALID_PARAMS;
    }
    else if (rxConfigPtr->RxBufCount > MCAN_HAL_RX_BUFFER_MAX)
    {
        retVal = MCAN_HAL_ERROR_INVALID_PARAMS;
    }
    else if ((maxMsgFormat == MCAN_HAL_MSG_FORMAT_CLASSIC) &&
             ((rxConfigPtr->RxFifo0ElemSize != MCAN_HAL_MSG_LEN_MAX_CLASSIC_BYTES) ||
              (rxConfigPtr->RxFifo1ElemSize != MCAN_HAL_MSG_LEN_MAX_CLASSIC_BYTES) ||
              (rxConfigPtr->RxBufElemSize != MCAN_HAL_MSG_LEN_MAX_CLASSIC_BYTES)))
    {
        retVal = MCAN_HAL_ERROR_INVALID_PARAMS;
    }
    else if (rxConfigPtr->ExtendedIdMask > 0x1FFFFFFFU)
    {
        retVal = MCAN_HAL_ERROR_INVALID_PARAMS;
    }
    else
    {
        /* Valid */
    }

    return retVal;
}

static sint32 Mcan_Hal_ValidateMsgRamBoundary(const Mcan_Hal_InitParamsType *paramsPtr)
{
    sint32 retVal    = MCAN_HAL_ERROR_NONE;
    uint32 wordsUsed = 0U;
    uint8  txTotalBufs;

    wordsUsed += (uint32)paramsPtr->RxConfig.StdFilterCount;
    wordsUsed += ((uint32)paramsPtr->RxConfig.ExtFilterCount * 2U);

    if (paramsPtr->RxConfig.RxFifo0Size > 0U)
    {
        wordsUsed += ((uint32)paramsPtr->RxConfig.RxFifo0Size *
                      (uint32)Mcan_Hal_ElemSizeToWords(paramsPtr->RxConfig.RxFifo0ElemSize));
    }

    if (paramsPtr->RxConfig.RxFifo1Size > 0U)
    {
        wordsUsed += ((uint32)paramsPtr->RxConfig.RxFifo1Size *
                      (uint32)Mcan_Hal_ElemSizeToWords(paramsPtr->RxConfig.RxFifo1ElemSize));
    }

    if (paramsPtr->RxConfig.RxBufCount > 0U)
    {
        wordsUsed += ((uint32)paramsPtr->RxConfig.RxBufCount *
                      (uint32)Mcan_Hal_ElemSizeToWords(paramsPtr->RxConfig.RxBufElemSize));
    }

    txTotalBufs = paramsPtr->TxConfig.TxBufNum + paramsPtr->TxConfig.TxFifoSize;

    if (txTotalBufs > 0U)
    {
        wordsUsed += ((uint32)txTotalBufs * (uint32)Mcan_Hal_ElemSizeToWords(paramsPtr->TxConfig.TxBufElemSize));
    }

    if (paramsPtr->TxConfig.TxEventFifoSize > 0U)
    {
        wordsUsed += ((uint32)paramsPtr->TxConfig.TxEventFifoSize * 2U);
    }

    if (wordsUsed > MCAN_HAL_MSG_RAM_SIZE_WORDS)
    {
        retVal = MCAN_HAL_ERROR_INVALID_PARAMS;
    }
    else
    {
        /* valid */
    }

    return retVal;
}

static sint32 Mcan_Hal_ValidateNominalTiming(const Mcan_Hal_NominalPhaseTimingType *timingPtr)
{
    sint32 retVal = MCAN_HAL_ERROR_NONE;

    if ((timingPtr->Prescaler < 1U) || (timingPtr->Prescaler > 512U))
    {
        retVal = MCAN_HAL_ERROR_INVALID_PARAMS;
    }
    else if ((timingPtr->TimeSegment1 < 2U) || (timingPtr->TimeSegment1 > 256U))
    {
        retVal = MCAN_HAL_ERROR_INVALID_PARAMS;
    }
    else if ((timingPtr->TimeSegment2 < 2U) || (timingPtr->TimeSegment2 > 128U))
    {
        retVal = MCAN_HAL_ERROR_INVALID_PARAMS;
    }
    else if ((timingPtr->SyncJumpWidth < 1U) || (timingPtr->SyncJumpWidth > 128U))
    {
        retVal = MCAN_HAL_ERROR_INVALID_PARAMS;
    }
    else
    {
        /* Valid */
    }

    return retVal;
}

static sint32 Mcan_Hal_ValidateDataTiming(const Mcan_Hal_DataPhaseTimingType *timingPtr)
{
    sint32 retVal = MCAN_HAL_ERROR_NONE;

    if ((timingPtr->Prescaler < 1U) || (timingPtr->Prescaler > 32U))
    {
        retVal = MCAN_HAL_ERROR_INVALID_PARAMS;
    }
    else if ((timingPtr->TimeSegment1 < 1U) || (timingPtr->TimeSegment1 > 32U))
    {
        retVal = MCAN_HAL_ERROR_INVALID_PARAMS;
    }
    else if ((timingPtr->TimeSegment2 < 1U) || (timingPtr->TimeSegment2 > 16U))
    {
        retVal = MCAN_HAL_ERROR_INVALID_PARAMS;
    }
    else if ((timingPtr->SyncJumpWidth < 1U) || (timingPtr->SyncJumpWidth > 16U))
    {
        retVal = MCAN_HAL_ERROR_INVALID_PARAMS;
    }
    else if (timingPtr->TdcOffset > 127U)
    {
        retVal = MCAN_HAL_ERROR_INVALID_PARAMS;
    }
    else if (timingPtr->TdcFilterWindowLength > 127U)
    {
        retVal = MCAN_HAL_ERROR_INVALID_PARAMS;
    }
    else
    {
        /* Valid */
    }

    return retVal;
}

#endif /* MCAN_HAL_CFG_ERROR_CHECK == STD_ON */
