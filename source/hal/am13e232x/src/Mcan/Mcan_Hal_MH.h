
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

/**
 * \file  Mcan_Hal_MH.h
 *
 * \brief Private header — MCAN Message Handler (MH) internal functions.
 *
 * This file is private to the MCAN HAL module and must NOT be included
 * by any file outside of the Mcan HAL source directory.
 */

#ifndef MCAN_HAL_MH_H
#define MCAN_HAL_MH_H

#ifdef __cplusplus
extern "C" {
#endif

#include "Mcan_Hal.h"

/* ========================================================================== */
/*                 Private Definitions and Macros                             */
/* ========================================================================== */

/** \brief Message RAM size in 32-bit words (1 KB / 4 bytes) */
#define MCAN_HAL_MSG_RAM_SIZE_WORDS (256U)

/** \brief Message RAM base word offset (always starts at word 0) */
#define MCAN_HAL_MSG_RAM_BASE_OFFSET (0U)

/* FD DLC lookup table size */
#define MCAN_HAL_FD_MAX_DLC        (15U)
#define MCAN_HAL_FD_DLC_TABLE_SIZE (MCAN_HAL_FD_MAX_DLC + 1U)

/* ========================================================================== */
/*                 Private Function Prototypes — MsgRam Layout Init           */
/* ========================================================================== */

/*
 * Reset all Message RAM configuration registers to 0.
 * Called at the start of Mcan_Hal_Init() before writing new configuration.
 */
void Mcan_Hal_MH_Reset(Mcan_Hal_InstanceType *instancePtr);

/*
 * Calculate the sequential Message RAM layout and write all section start
 * addresses and sizes to hardware registers. Caches the calculated word
 * offsets and element sizes in instancePtr for use during TX/RX operations.
 *
 * Layout order (word offsets):
 *   Standard Filter List → Extended Filter List → RX FIFO 0 → RX FIFO 1 →
 *   RX Buffers → TX Buffers → TX Event FIFO
 */
void Mcan_Hal_MH_Init(Mcan_Hal_InstanceType *instancePtr, const Mcan_Hal_InitParamsType *paramsPtr);

/*
 * Write MCAN_GFC register from RxConfig global filter fields and
 * MCAN_XIDAM from RxConfig.ExtendedIdMask.
 */
void Mcan_Hal_MH_InitGlobalFilter(Mcan_Hal_InstanceType *instancePtr, const Mcan_Hal_InitParamsType *paramsPtr);

/* ========================================================================== */
/*                 Private Function Prototypes — Filter Element Access        */
/* ========================================================================== */

/*
 * Write a standard or extended ID filter element to Message RAM.
 * Dispatches to WriteStdFilter or WriteExtFilter based on UseExtendedID.
 */
void Mcan_Hal_MH_WriteFilter(const Mcan_Hal_InstanceType        *instancePtr,
                             const Mcan_Hal_RxFilterElementType *filterElementPtr);

/*
 * Disable (zero out) a filter element slot in Message RAM.
 * For standard ID: writes 0 to the S0 word.
 * For extended ID: writes 0 to both F0 and F1 words.
 */
void Mcan_Hal_MH_ClearFilter(const Mcan_Hal_InstanceType        *instancePtr,
                             const Mcan_Hal_RxFilterElementType *filterElementPtr);

/* ========================================================================== */
/*                 Private Function Prototypes — TX Write                     */
/* ========================================================================== */

/*
 * Check whether the TX FIFO/Queue is full.
 * Returns MCAN_HAL_ERROR_HW_BUSY if MCAN_TXFQS.TFQF == 1.
 * Returns MCAN_HAL_ERROR_NONE if space is available.
 */
sint32 Mcan_Hal_MH_CheckTxFifoFull(const Mcan_Hal_InstanceType *instancePtr);

/*
 * Check whether a dedicated TX buffer has a pending transmission request.
 * Returns MCAN_HAL_ERROR_HW_BUSY if MCAN_TXBRP bit [bufferIndex] == 1.
 * Returns MCAN_HAL_ERROR_NONE if the buffer is free to write.
 */
sint32 Mcan_Hal_MH_CheckTxDedicatedBufPending(const Mcan_Hal_InstanceType *instancePtr, uint8 bufferIndex);

/*
 * Get the TX FIFO/Queue put index (MCAN_TXFQS.TFQP).
 * Returns the buffer index where the next TX message should be written.
 */
uint8 Mcan_Hal_MH_GetTxPutIndex(const Mcan_Hal_InstanceType *instancePtr);

/*
 * Build T0 and T1 header words and write the complete TX buffer element
 * (header + payload) to Message RAM at the given buffer index.
 */
void Mcan_Hal_MH_WriteTxElem(const Mcan_Hal_InstanceType *instancePtr, uint8 bufferIndex,
                             const Mcan_Hal_MessageParamsType  *msgParamsPtr,
                             const Mcan_Hal_TransferParamsType *transferParamsPtr);

/* ========================================================================== */
/*                 Private Function Prototypes — TX Event FIFO Read           */
/* ========================================================================== */

/*
 * Check whether the TX Event FIFO is empty.
 * Returns MCAN_HAL_FIFO_EMPTY if MCAN_TXEFS.EFFL == 0.
 * Returns MCAN_HAL_ERROR_NONE if at least one element is available.
 */
sint32 Mcan_Hal_MH_CheckTxEventFifoEmpty(const Mcan_Hal_InstanceType *instancePtr);

/*
 * Get the TX Event FIFO get index (MCAN_TXEFS.EFGI).
 */
uint8 Mcan_Hal_MH_GetTxEventGetIndex(const Mcan_Hal_InstanceType *instancePtr);

/*
 * Read one TX Event FIFO element (E0 + E1 words) from Message RAM at the
 * given get index and populate txEventElemPtr.
 */
void Mcan_Hal_MH_ReadTxEventElem(const Mcan_Hal_InstanceType     *instancePtr,
                                 Mcan_Hal_TxEventFifoElementType *txEventElemPtr);

/* ========================================================================== */
/*                 Private Function Prototypes — RX Read                      */
/* ========================================================================== */

/*
 * Check whether the specified RX FIFO is empty.
 * Returns MCAN_HAL_FIFO_EMPTY if fill level == 0.
 * Returns MCAN_HAL_ERROR_NONE if at least one element is available.
 */
sint32 Mcan_Hal_MH_CheckRxFifoEmpty(const Mcan_Hal_InstanceType *instancePtr, Mcan_Hal_RxFifoType rxFifo);

/*
 * Get the RX FIFO get index (MCAN_RXFnS.FnGI) for the specified FIFO.
 */
uint8 Mcan_Hal_MH_GetRxGetIndex(const Mcan_Hal_InstanceType *instancePtr, Mcan_Hal_RxFifoType rxFifo);

/*
 * Read one RX FIFO element from Message RAM: parse R0+R1 header into
 * msgParamsPtr and read payload into transferParamsPtr->DataBufferPtr.
 */
void Mcan_Hal_MH_ReadRxFifo(const Mcan_Hal_InstanceType *instancePtr, Mcan_Hal_RxFifoType rxFifo, uint8 getIndex,
                            Mcan_Hal_MessageParamsType *msgParamsPtr, Mcan_Hal_TransferParamsType *transferParamsPtr);

/*
 * Read one dedicated RX buffer element from Message RAM at the given
 * buffer index: parse R0+R1 header and read payload.
 */
void Mcan_Hal_MH_ReadRxBuffer(const Mcan_Hal_InstanceType *instancePtr, uint8 bufferIndex,
                              Mcan_Hal_MessageParamsType *msgParamsPtr, Mcan_Hal_TransferParamsType *transferParamsPtr);

/* ========================================================================== */
/*                 Private Function Prototypes — DLC / Size Helpers           */
/* ========================================================================== */

/*
 * Convert a byte count to a CAN FD DLC code [0-15].
 * Rounds up to the next valid CAN FD frame size.
 * Saturates to DLC 15 (64 bytes) for values above 64.
 */
uint8 Mcan_Hal_FdBytesToDlc(uint8 dataLenBytes);

/*
 * Convert a CAN FD DLC code [0-15] to the corresponding byte count.
 * Uses the standard CAN FD DLC-to-bytes lookup table.
 */
uint8 Mcan_Hal_FdDlcToBytes(uint8 dlc);

/*
 * Convert an element data field size in bytes to the number of 32-bit words
 * required for one Message RAM element (header words + data words).
 * Valid inputs: 8, 12, 16, 20, 24, 32, 48, 64.
 * Returns 0 for invalid inputs.
 */
uint8 Mcan_Hal_ElemSizeToWords(uint8 elemSizeBytes);

/*
 * Return the maximum payload length in bytes for the given message format.
 * Classic CAN: 8, CAN FD: 64.
 */
uint8 Mcan_Hal_GetMaxMsgLength(Mcan_Hal_MsgFormatType msgFormat);

#ifdef __cplusplus
}
#endif

#endif /* MCAN_HAL_MH_H */
