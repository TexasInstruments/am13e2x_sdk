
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

#include "Mcan_Hal_MH.h"
#include "dl_mcan.h"

/* ========================================================================== */
/*                 Private Definitions and Macros                             */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Variable Declaration                               */
/* ========================================================================== */

/* CAN FD DLC [0-15] to data length in bytes lookup table */
static const uint8 Mcan_Hal_FdDlcToBytesTable[MCAN_HAL_FD_DLC_TABLE_SIZE] = {0U, 1U,  2U,  3U,  4U,  5U,  6U,  7U,
                                                                             8U, 12U, 16U, 20U, 24U, 32U, 48U, 64U};

/* Element data field size in bytes, indexed by DL_MCAN_ELEM_SIZE encoding (0-7) */
static const uint8 Mcan_Hal_ElemSizeEncToBytes[8U] = {8U, 12U, 16U, 20U, 24U, 32U, 48U, 64U};

/* ========================================================================== */
/*                 Private Function Prototypes                                */
/* ========================================================================== */

/*
 * Convert a data-field byte size (8/12/16/20/24/32/48/64) to the
 * DL_MCAN_ELEM_SIZE_* encoding (0-7) used by DL_MCAN_MsgRAMConfigParams
 * fields txBufElemSize, rxFIFO0ElemSize, rxFIFO1ElemSize, rxBufElemSize.
 * Returns DL_MCAN_ELEM_SIZE_8BYTES (0) for any unrecognised size.
 */
static uint32_t Mcan_Hal_ElemSizeToDriverlibEnc(uint8 elemSizeBytes);

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

void Mcan_Hal_MH_Reset(Mcan_Hal_InstanceType *instancePtr)
{
    MCAN_Regs *mcanPtr = (MCAN_Regs *)instancePtr->HwRegsPtr;

    /* Assert hardware reset — clears all MCAN configuration registers to their
     * reset values: filter list counts/addresses, TX/RX FIFO/buffer configs,
     * TX Event FIFO config, GFC, XIDAM, CCCR, bit-timing registers, etc.
     */
    DL_MCAN_reset(mcanPtr);

    while (DL_MCAN_isReset(mcanPtr) == false)
    {
    }
}

void Mcan_Hal_MH_Init(Mcan_Hal_InstanceType *instancePtr, const Mcan_Hal_InitParamsType *paramsPtr)
{
    DL_MCAN_MsgRAMConfigParams msgRamCfg;
    MCAN_Regs                 *mcanPtr = (MCAN_Regs *)instancePtr->HwRegsPtr;
    uint32_t                   offset  = 0U;

    /* Calculate Message RAM section start addresses
     *
     * The MCAN Message RAM starts at byte offset 0 relative to the MCAN base.
     *
     * Element sizes (bytes):
     * Standard ID filter : 4 (1 word each)
     * Extended ID filter : 8 (2 words each)
     * TX/RX buffer element : 8 + elemSizeBytes (2 header words + data)
     * TX Event FIFO element : 8 (2 words each) */

    /* Standard ID filter list — 4 bytes per element */
    msgRamCfg.flssa  = offset;
    msgRamCfg.lss    = (uint32_t)paramsPtr->RxConfig.StdFilterCount;
    offset          += (uint32_t)paramsPtr->RxConfig.StdFilterCount * 4U;

    /* Extended ID filter list — 8 bytes per element */
    msgRamCfg.flesa  = offset;
    msgRamCfg.lse    = (uint32_t)paramsPtr->RxConfig.ExtFilterCount;
    offset          += (uint32_t)paramsPtr->RxConfig.ExtFilterCount * 8U;

    /* RX FIFO 0 — 8 header bytes + data bytes per element */
    msgRamCfg.rxFIFO0startAddr = offset;
    msgRamCfg.rxFIFO0size      = (uint32_t)paramsPtr->RxConfig.RxFifo0Size;
    msgRamCfg.rxFIFO0waterMark = (uint32_t)paramsPtr->RxConfig.RxFifo0Watermark;
    msgRamCfg.rxFIFO0OpMode    = (uint32_t)paramsPtr->RxConfig.RxFifo0Mode;
    msgRamCfg.rxFIFO0ElemSize  = Mcan_Hal_ElemSizeToDriverlibEnc(paramsPtr->RxConfig.RxFifo0ElemSize);
    offset += (uint32_t)paramsPtr->RxConfig.RxFifo0Size * (8U + (uint32_t)paramsPtr->RxConfig.RxFifo0ElemSize);

    /* RX FIFO 1 — 8 header bytes + data bytes per element */
    msgRamCfg.rxFIFO1startAddr = offset;
    msgRamCfg.rxFIFO1size      = (uint32_t)paramsPtr->RxConfig.RxFifo1Size;
    msgRamCfg.rxFIFO1waterMark = (uint32_t)paramsPtr->RxConfig.RxFifo1Watermark;
    msgRamCfg.rxFIFO1OpMode    = (uint32_t)paramsPtr->RxConfig.RxFifo1Mode;
    msgRamCfg.rxFIFO1ElemSize  = Mcan_Hal_ElemSizeToDriverlibEnc(paramsPtr->RxConfig.RxFifo1ElemSize);
    offset += (uint32_t)paramsPtr->RxConfig.RxFifo1Size * (8U + (uint32_t)paramsPtr->RxConfig.RxFifo1ElemSize);

    /* Dedicated RX buffers — 8 header bytes + data bytes per element */
    msgRamCfg.rxBufStartAddr = offset;
    msgRamCfg.rxBufElemSize  = Mcan_Hal_ElemSizeToDriverlibEnc(paramsPtr->RxConfig.RxBufElemSize);
    offset += (uint32_t)paramsPtr->RxConfig.RxBufCount * (8U + (uint32_t)paramsPtr->RxConfig.RxBufElemSize);

    /* TX Event FIFO — 8 bytes per element */
    msgRamCfg.txEventFIFOStartAddr  = offset;
    msgRamCfg.txEventFIFOSize       = (uint32_t)paramsPtr->TxConfig.TxEventFifoSize;
    msgRamCfg.txEventFIFOWaterMark  = (uint32_t)paramsPtr->TxConfig.TxEventFifoWatermark;
    offset                         += (uint32_t)paramsPtr->TxConfig.TxEventFifoSize * 8U;

    /* TX buffers (dedicated + FIFO/Queue) — 8 header bytes + data bytes per element */
    msgRamCfg.txStartAddr   = offset;
    msgRamCfg.txBufNum      = (uint32_t)paramsPtr->TxConfig.TxBufNum;
    msgRamCfg.txFIFOSize    = (uint32_t)paramsPtr->TxConfig.TxFifoSize;
    msgRamCfg.txBufMode     = (paramsPtr->TxConfig.TxQueueMode == TRUE) ? 1U : 0U;
    msgRamCfg.txBufElemSize = Mcan_Hal_ElemSizeToDriverlibEnc(paramsPtr->TxConfig.TxBufElemSize);

    (void)DL_MCAN_msgRAMConfig(mcanPtr, &msgRamCfg);
}

void Mcan_Hal_MH_InitGlobalFilter(Mcan_Hal_InstanceType *instancePtr, const Mcan_Hal_InitParamsType *paramsPtr)
{
    DL_MCAN_GlobalFiltConfig gfcCfg;
    MCAN_Regs               *mcanPtr = (MCAN_Regs *)instancePtr->HwRegsPtr;

    gfcCfg.rrfs = (uint32_t)paramsPtr->RxConfig.RejectRemoteStandard;
    gfcCfg.rrfe = (uint32_t)paramsPtr->RxConfig.RejectRemoteExtended;
    gfcCfg.anfs = (uint32_t)paramsPtr->RxConfig.AcceptNonMatchingStandard;
    gfcCfg.anfe = (uint32_t)paramsPtr->RxConfig.AcceptNonMatchingExtended;

    DL_MCAN_ConfigParams cfgParams;

    cfgParams.monEnable        = 0U;
    cfgParams.asmEnable        = 0U;
    cfgParams.tsPrescalar      = (uint32_t)paramsPtr->TimestampPrescaler;
    cfgParams.tsSelect         = 1U; /* internal counter enabled */
    cfgParams.timeoutSelect    = DL_MCAN_TIMEOUT_SELECT_CONT;
    cfgParams.timeoutPreload   = (uint32_t)paramsPtr->TimeoutPreload;
    cfgParams.timeoutCntEnable = (paramsPtr->TimeoutEnable == TRUE) ? 1U : 0U;
    cfgParams.filterConfig     = gfcCfg;

    (void)DL_MCAN_config(mcanPtr, &cfgParams);

    (void)DL_MCAN_setExtIDAndMask(mcanPtr, paramsPtr->RxConfig.ExtendedIdMask);
}

void Mcan_Hal_MH_WriteFilter(const Mcan_Hal_InstanceType        *instancePtr,
                             const Mcan_Hal_RxFilterElementType *filterElementPtr)
{
    MCAN_Regs *mcanPtr = (MCAN_Regs *)instancePtr->HwRegsPtr;

    if (filterElementPtr->UseExtendedID == FALSE)
    {
        DL_MCAN_StdMsgIDFilterElement stdFilter;

        stdFilter.sfid2 = filterElementPtr->MessageIDMask & 0x7FFU;
        stdFilter.sfid1 = filterElementPtr->MessageID & 0x7FFU;
        stdFilter.sfec  = (uint32_t)filterElementPtr->RxFilterAction;
        stdFilter.sft   = (uint32_t)filterElementPtr->FilterType;

        if (filterElementPtr->RxFilterAction == MCAN_HAL_RX_FILTER_ACTION_STORE_RX_BUFFER)
        {
            stdFilter.sfid2 = (uint32_t)filterElementPtr->RxBufferIndex & 0x3FU;
        }

        if (filterElementPtr->Enable == FALSE)
        {
            stdFilter.sft = 3U;
        }

        DL_MCAN_addStdMsgIDFilter(mcanPtr, (uint32_t)filterElementPtr->FilterIndex, &stdFilter);
    }
    else
    {
        DL_MCAN_ExtMsgIDFilterElement extFilter;

        extFilter.efid1 = filterElementPtr->MessageID & 0x1FFFFFFFU;
        extFilter.efid2 = filterElementPtr->MessageIDMask & 0x1FFFFFFFU;
        extFilter.efec  = (uint32_t)filterElementPtr->RxFilterAction;
        extFilter.eft   = (uint32_t)filterElementPtr->FilterType;

        if (filterElementPtr->RxFilterAction == MCAN_HAL_RX_FILTER_ACTION_STORE_RX_BUFFER)
        {
            extFilter.efid2 = (uint32_t)filterElementPtr->RxBufferIndex & 0x3FU;
        }

        if (filterElementPtr->Enable == FALSE)
        {
            extFilter.efec = 0U;
        }

        DL_MCAN_addExtMsgIDFilter(mcanPtr, (uint32_t)filterElementPtr->FilterIndex, &extFilter);
    }
}

void Mcan_Hal_MH_ClearFilter(const Mcan_Hal_InstanceType        *instancePtr,
                             const Mcan_Hal_RxFilterElementType *filterElementPtr)
{
    MCAN_Regs *mcanPtr = (MCAN_Regs *)instancePtr->HwRegsPtr;

    if (filterElementPtr->UseExtendedID == FALSE)
    {
        DL_MCAN_StdMsgIDFilterElement stdFilter;

        stdFilter.sfid2 = 0U;
        stdFilter.sfid1 = 0U;
        stdFilter.sfec  = 0U;
        stdFilter.sft   = 3U;

        DL_MCAN_addStdMsgIDFilter(mcanPtr, (uint32_t)filterElementPtr->FilterIndex, &stdFilter);
    }
    else
    {
        DL_MCAN_ExtMsgIDFilterElement extFilter;

        extFilter.efid1 = 0U;
        extFilter.efid2 = 0U;
        extFilter.efec  = 0U;
        extFilter.eft   = 0U;

        DL_MCAN_addExtMsgIDFilter(mcanPtr, (uint32_t)filterElementPtr->FilterIndex, &extFilter);
    }
}

sint32 Mcan_Hal_MH_CheckTxFifoFull(const Mcan_Hal_InstanceType *instancePtr)
{
    DL_MCAN_TxFIFOStatus txFifoStatus;
    sint32               retVal = MCAN_HAL_ERROR_NONE;

    DL_MCAN_getTxFIFOQueStatus((MCAN_Regs *)instancePtr->HwRegsPtr, &txFifoStatus);

    if (txFifoStatus.fifoFull != 0U)
    {
        retVal = MCAN_HAL_ERROR_HW_BUSY;
    }

    return retVal;
}

sint32 Mcan_Hal_MH_CheckTxDedicatedBufPending(const Mcan_Hal_InstanceType *instancePtr, uint8 bufferIndex)
{
    sint32 retVal  = MCAN_HAL_ERROR_NONE;
    uint32 pending = DL_MCAN_getTxBufReqPend((const MCAN_Regs *)instancePtr->HwRegsPtr);

    if (0U != (pending & ((uint32)1U << (uint32)bufferIndex)))
    {
        retVal = MCAN_HAL_ERROR_HW_BUSY;
    }

    return retVal;
}

uint8 Mcan_Hal_MH_GetTxPutIndex(const Mcan_Hal_InstanceType *instancePtr)
{
    DL_MCAN_TxFIFOStatus txFifoStatus;

    DL_MCAN_getTxFIFOQueStatus((MCAN_Regs *)instancePtr->HwRegsPtr, &txFifoStatus);

    return (uint8)txFifoStatus.putIdx;
}

void Mcan_Hal_MH_WriteTxElem(const Mcan_Hal_InstanceType *instancePtr, uint8 bufferIndex,
                             const Mcan_Hal_MessageParamsType  *msgParamsPtr,
                             const Mcan_Hal_TransferParamsType *transferParamsPtr)
{
    DL_MCAN_TxBufElement txElem;
    uint8                i;
    uint8                dlc;

    if (msgParamsPtr->UseExtendedID == FALSE)
    {
        txElem.id  = (uint32_t)(msgParamsPtr->StandardMessageID & 0x7FFU) << 18U;
        txElem.xtd = 0U;
    }
    else
    {
        txElem.id  = msgParamsPtr->ExtendedMessageID & 0x1FFFFFFFU;
        txElem.xtd = 1U;
    }

    txElem.rtr = (uint32_t)msgParamsPtr->RTR;
    txElem.esi = (uint32_t)msgParamsPtr->ESI;
    txElem.efc = (uint32_t)msgParamsPtr->EFC;
    txElem.mm  = (uint32_t)(msgParamsPtr->MessageMarker & 0xFFU);

    if (msgParamsPtr->MsgFormat == MCAN_HAL_MSG_FORMAT_FD)
    {
        txElem.fdf = 1U;
        txElem.brs = (uint32_t)msgParamsPtr->BRS;
        dlc        = Mcan_Hal_FdBytesToDlc(transferParamsPtr->DataLenBytes);
    }
    else
    {
        txElem.fdf = 0U;
        txElem.brs = 0U;
        dlc        = transferParamsPtr->DataLenBytes;
    }

    txElem.dlc = (uint32_t)dlc;

    /* Copy payload */
    for (i = 0U; i < transferParamsPtr->DataLenBytes; i++)
    {
        txElem.data[i] = transferParamsPtr->DataBufferPtr[i];
    }

    /* Zero-pad remaining bytes up to DLC size */
    uint8 dlcBytes = Mcan_Hal_FdDlcToBytes(dlc);

    for (i = transferParamsPtr->DataLenBytes; i < dlcBytes; i++)
    {
        txElem.data[i] = 0U;
    }

    if (msgParamsPtr->TxBufferType == MCAN_HAL_TX_BUFFER_DEDICATED)
    {
        DL_MCAN_writeMsgRam((MCAN_Regs *)instancePtr->HwRegsPtr, DL_MCAN_MEM_TYPE_BUF, (uint32_t)bufferIndex, &txElem);
    }
    else
    {
        DL_MCAN_writeMsgRam((MCAN_Regs *)instancePtr->HwRegsPtr, DL_MCAN_MEM_TYPE_FIFO, (uint32_t)bufferIndex, &txElem);
    }
}

sint32 Mcan_Hal_MH_CheckTxEventFifoEmpty(const Mcan_Hal_InstanceType *instancePtr)
{
    DL_MCAN_TxEventFIFOStatus tefStatus;
    sint32                    retVal = MCAN_HAL_ERROR_NONE;

    DL_MCAN_getTxEventFIFOStatus((MCAN_Regs *)instancePtr->HwRegsPtr, &tefStatus);

    if (tefStatus.fillLvl == 0U)
    {
        retVal = MCAN_HAL_FIFO_EMPTY;
    }

    return retVal;
}

uint8 Mcan_Hal_MH_GetTxEventGetIndex(const Mcan_Hal_InstanceType *instancePtr)
{
    DL_MCAN_TxEventFIFOStatus tefStatus;

    DL_MCAN_getTxEventFIFOStatus((MCAN_Regs *)instancePtr->HwRegsPtr, &tefStatus);

    return (uint8)tefStatus.getIdx;
}

void Mcan_Hal_MH_ReadTxEventElem(const Mcan_Hal_InstanceType     *instancePtr,
                                 Mcan_Hal_TxEventFifoElementType *txEventElemPtr)
{
    DL_MCAN_TxEventFIFOElement dlElem;
    DL_MCAN_readTxEventFIFO((MCAN_Regs *)instancePtr->HwRegsPtr, &dlElem);

    txEventElemPtr->MessageId        = dlElem.id;
    txEventElemPtr->UseExtendedID    = (boolean)((dlElem.xtd != 0U) ? TRUE : FALSE);
    txEventElemPtr->RTR              = (boolean)((dlElem.rtr != 0U) ? TRUE : FALSE);
    txEventElemPtr->ESI              = (boolean)((dlElem.esi != 0U) ? TRUE : FALSE);
    txEventElemPtr->Timestamp        = (uint16)dlElem.txts;
    txEventElemPtr->DataLengthCode   = (uint8)dlElem.dlc;
    txEventElemPtr->BitRateSwitching = (boolean)((dlElem.brs != 0U) ? TRUE : FALSE);
    txEventElemPtr->CanFdFormat      = (boolean)((dlElem.fdf != 0U) ? TRUE : FALSE);
    txEventElemPtr->EventType        = (uint8)dlElem.et;
    txEventElemPtr->MessageMarker    = (uint8)dlElem.mm;
}

sint32 Mcan_Hal_MH_CheckRxFifoEmpty(const Mcan_Hal_InstanceType *instancePtr, Mcan_Hal_RxFifoType rxFifo)
{
    DL_MCAN_RxFIFOStatus rxFifoStatus;
    sint32               retVal = MCAN_HAL_ERROR_NONE;

    rxFifoStatus.num = (uint32_t)rxFifo;
    DL_MCAN_getRxFIFOStatus((MCAN_Regs *)instancePtr->HwRegsPtr, &rxFifoStatus);

    if (rxFifoStatus.fillLvl == 0U)
    {
        retVal = MCAN_HAL_FIFO_EMPTY;
    }

    return retVal;
}

uint8 Mcan_Hal_MH_GetRxGetIndex(const Mcan_Hal_InstanceType *instancePtr, Mcan_Hal_RxFifoType rxFifo)
{
    DL_MCAN_RxFIFOStatus rxFifoStatus;

    rxFifoStatus.num = (uint32_t)rxFifo;
    DL_MCAN_getRxFIFOStatus((MCAN_Regs *)instancePtr->HwRegsPtr, &rxFifoStatus);

    return (uint8)rxFifoStatus.getIdx;
}

void Mcan_Hal_MH_ReadRxFifo(const Mcan_Hal_InstanceType *instancePtr, Mcan_Hal_RxFifoType rxFifo, uint8 getIndex,
                            Mcan_Hal_MessageParamsType *msgParamsPtr, Mcan_Hal_TransferParamsType *transferParamsPtr)
{
    DL_MCAN_RxBufElement rxFifoElem;
    uint8                i;

    DL_MCAN_readMsgRam((MCAN_Regs *)instancePtr->HwRegsPtr, DL_MCAN_MEM_TYPE_FIFO, (uint32_t)getIndex, (uint32_t)rxFifo,
                       &rxFifoElem);

    msgParamsPtr->Direction = MCAN_HAL_MSG_DIRECTION_RX;

    msgParamsPtr->UseExtendedID = (boolean)((rxFifoElem.xtd != 0U) ? TRUE : FALSE);
    msgParamsPtr->RTR           = (boolean)((rxFifoElem.rtr != 0U) ? TRUE : FALSE);
    msgParamsPtr->ESI           = (boolean)((rxFifoElem.esi != 0U) ? TRUE : FALSE);

    if (msgParamsPtr->UseExtendedID == FALSE)
    {
        msgParamsPtr->StandardMessageID = (rxFifoElem.id >> 18U) & 0x7FFU;
        msgParamsPtr->ExtendedMessageID = 0U;
    }
    else
    {
        msgParamsPtr->ExtendedMessageID = rxFifoElem.id & 0x1FFFFFFFU;
        msgParamsPtr->StandardMessageID = 0U;
    }

    msgParamsPtr->AcceptedNonMatchingFrame = (boolean)((rxFifoElem.anmf != 0U) ? TRUE : FALSE);
    msgParamsPtr->FilterIndex              = (uint8)rxFifoElem.fidx;
    msgParamsPtr->RxTimestamp              = (uint64)rxFifoElem.rxts;

    if (rxFifoElem.fdf != 0U)
    {
        msgParamsPtr->MsgFormat         = MCAN_HAL_MSG_FORMAT_FD;
        msgParamsPtr->BRS               = (boolean)((rxFifoElem.brs != 0U) ? TRUE : FALSE);
        transferParamsPtr->DataLenBytes = Mcan_Hal_FdDlcToBytes((uint8)rxFifoElem.dlc);
    }
    else
    {
        msgParamsPtr->MsgFormat         = MCAN_HAL_MSG_FORMAT_CLASSIC;
        msgParamsPtr->BRS               = FALSE;
        transferParamsPtr->DataLenBytes = (uint8)rxFifoElem.dlc;
    }

    msgParamsPtr->MsgLength = transferParamsPtr->DataLenBytes;

    /* Copy payload */
    for (i = 0U; i < transferParamsPtr->DataLenBytes; i++)
    {
        transferParamsPtr->DataBufferPtr[i] = rxFifoElem.data[i];
    }
}

void Mcan_Hal_MH_ReadRxBuffer(const Mcan_Hal_InstanceType *instancePtr, uint8 bufferIndex,
                              Mcan_Hal_MessageParamsType *msgParamsPtr, Mcan_Hal_TransferParamsType *transferParamsPtr)
{
    DL_MCAN_RxBufElement rxElem;
    uint8                i;

    DL_MCAN_readMsgRam((MCAN_Regs *)instancePtr->HwRegsPtr, DL_MCAN_MEM_TYPE_BUF, (uint32_t)bufferIndex,
                       0U, /* fifoNum ignored for buffer type */
                       &rxElem);

    msgParamsPtr->Direction = MCAN_HAL_MSG_DIRECTION_RX;

    msgParamsPtr->UseExtendedID = (boolean)((rxElem.xtd != 0U) ? TRUE : FALSE);
    msgParamsPtr->RTR           = (boolean)((rxElem.rtr != 0U) ? TRUE : FALSE);
    msgParamsPtr->ESI           = (boolean)((rxElem.esi != 0U) ? TRUE : FALSE);

    if (msgParamsPtr->UseExtendedID == FALSE)
    {
        msgParamsPtr->StandardMessageID = (rxElem.id >> 18U) & 0x7FFU;
        msgParamsPtr->ExtendedMessageID = 0U;
    }
    else
    {
        msgParamsPtr->ExtendedMessageID = rxElem.id & 0x1FFFFFFFU;
        msgParamsPtr->StandardMessageID = 0U;
    }

    msgParamsPtr->AcceptedNonMatchingFrame = (boolean)((rxElem.anmf != 0U) ? TRUE : FALSE);
    msgParamsPtr->FilterIndex              = (uint8)rxElem.fidx;
    msgParamsPtr->RxTimestamp              = (uint64)rxElem.rxts;

    if (rxElem.fdf != 0U)
    {
        msgParamsPtr->MsgFormat         = MCAN_HAL_MSG_FORMAT_FD;
        msgParamsPtr->BRS               = (boolean)((rxElem.brs != 0U) ? TRUE : FALSE);
        transferParamsPtr->DataLenBytes = Mcan_Hal_FdDlcToBytes((uint8)rxElem.dlc);
    }
    else
    {
        msgParamsPtr->MsgFormat         = MCAN_HAL_MSG_FORMAT_CLASSIC;
        msgParamsPtr->BRS               = FALSE;
        transferParamsPtr->DataLenBytes = (uint8)rxElem.dlc;
    }

    msgParamsPtr->MsgLength = transferParamsPtr->DataLenBytes;

    for (i = 0U; i < transferParamsPtr->DataLenBytes; i++)
    {
        transferParamsPtr->DataBufferPtr[i] = rxElem.data[i];
    }

    /* Clear the new-data flag for this buffer slot */
    DL_MCAN_RxNewDataStatus ndatStatus;

    ndatStatus.statusLow  = 0U;
    ndatStatus.statusHigh = 0U;

    if (bufferIndex < 32U)
    {
        ndatStatus.statusLow = (1U << bufferIndex);
    }
    else
    {
        ndatStatus.statusHigh = (1U << (bufferIndex - 32U));
    }

    DL_MCAN_clearNewDataStatus((MCAN_Regs *)instancePtr->HwRegsPtr, &ndatStatus);
}

uint8 Mcan_Hal_FdBytesToDlc(uint8 dataLenBytes)
{
    uint8 dlc = MCAN_HAL_FD_MAX_DLC;
    uint8 i;

    for (i = 0U; i < MCAN_HAL_FD_DLC_TABLE_SIZE; i++)
    {
        if (Mcan_Hal_FdDlcToBytesTable[i] >= dataLenBytes)
        {
            dlc = i;
            break;
        }
    }

    return dlc;
}

uint8 Mcan_Hal_FdDlcToBytes(uint8 dlc)
{
    return Mcan_Hal_FdDlcToBytesTable[dlc & MCAN_HAL_FD_MAX_DLC];
}

uint8 Mcan_Hal_ElemSizeToWords(uint8 elemSizeBytes)
{
    /* Words = (2 header words) + (data bytes / 4) */
    return (uint8)(2U + ((uint32_t)elemSizeBytes >> 2U));
}

uint8 Mcan_Hal_GetMaxMsgLength(Mcan_Hal_MsgFormatType msgFormat)
{
    uint8 maxLen;

    if (msgFormat == MCAN_HAL_MSG_FORMAT_FD)
    {
        maxLen = MCAN_HAL_MSG_LEN_MAX_FD_BYTES;
    }
    else
    {
        maxLen = MCAN_HAL_MSG_LEN_MAX_CLASSIC_BYTES;
    }

    return maxLen;
}

/* ========================================================================== */
/*                 Private Functions                                          */
/* ========================================================================== */

static uint32_t Mcan_Hal_ElemSizeToDriverlibEnc(uint8 elemSizeBytes)
{
    uint32_t enc = (uint32_t)DL_MCAN_ELEM_SIZE_8BYTES;
    uint8    i;

    for (i = 0U; i < 8U; i++)
    {
        if (Mcan_Hal_ElemSizeEncToBytes[i] == elemSizeBytes)
        {
            enc = (uint32_t)i;
            break;
        }
    }

    return enc;
}
