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

#include "aes_common_dma.h"

/* ========================================================================== */
/*                 Private Function Prototypes                                */
/* ========================================================================== */

static void App_Aes_RunDmaTransfer(const uint8_t *srcPtr, uint8_t *dstPtr);

/* ========================================================================== */
/*                 Public Function Implementations                            */
/* ========================================================================== */

void App_Aes_Init(void)
{
    Device_Init();
    SYSCFG_DL_init();
}

void App_Aes_DeInit(void)
{
    DL_AES_reset(APP_AES_INST);
}

void App_Aes_ProcessBlocksDMA(DL_AES_MODE mode, DL_AES_DIR direction, const uint8_t *keyPtr, const uint8_t *ivPtr,
                              const uint8_t *inputPtr, uint8_t *outputPtr)
{
    DL_AES_STATUS status;

    DL_AES_setMode(APP_AES_INST, mode);

    /* Load the AES-256 key (must be done for each operation as direction change may require key reload) */
    status = DL_AES_setKey(APP_AES_INST, keyPtr, DL_AES_KEY_SIZE_256_BIT);
    LOG_ASSERT(status == DL_AES_STATUS_SUCCESS, "Key load failed");

    DL_AES_setDirection(APP_AES_INST, direction);

    /* Load IV if required for the mode (CBC, CFB, CTR, OFB need IV; ECB doesn't) */
    if (ivPtr != NULL)
    {
        status = DL_AES_loadInitializationVector(APP_AES_INST, (uint8_t *)ivPtr);
        LOG_ASSERT(status == DL_AES_STATUS_SUCCESS, "IV load failed");
    }

    DL_AES_enableDMAOperation(APP_AES_INST);

    /* Set crypto length for the transfer */
    DL_AES_setUpperCryptoLength(APP_AES_INST, 0U);
    DL_AES_setLowerCryptoLength(APP_AES_INST, APP_AES_TOTAL_SIZE_BYTES);

    App_Aes_RunDmaTransfer(inputPtr, outputPtr);

    DL_AES_disableDMAOperation(APP_AES_INST);
}

void App_Aes_VerifyResults(const uint8_t *expectedPtr, const uint8_t *actualPtr, const char *modeName,
                           const char *operationName)
{
    bool passed = true;

    for (uint32_t i = 0U; i < APP_AES_TOTAL_SIZE_BYTES; i++)
    {
        if (expectedPtr[i] != actualPtr[i])
        {
            LOG("ERROR: %s %s mismatch at byte %d: expected 0x%02x, got 0x%02x\r\n", modeName, operationName, i,
                expectedPtr[i], actualPtr[i]);
            passed = false;
            break;
        }
    }

    if (passed)
    {
        LOG("AES %s 256 DMA %s: Example PASS\r\n", modeName, operationName);
    }
    else
    {
        LOG_ASSERT(false, "AES %s 256 DMA %s: Example FAIL", modeName, operationName);
    }
}

/* ========================================================================== */
/*                 Private Function Implementations                           */
/* ========================================================================== */

static void App_Aes_RunDmaTransfer(const uint8_t *srcPtr, uint8_t *dstPtr)
{
    uint32_t timeoutCounter;

    /*
     * DMA TX Channel: Memory -> AES DATA IN
     * - Uses 128-bit (LONGLONG) transfers for entire 16-byte blocks
     * - Triggered by AES_INT_EVENT1 (input ready)
     */
    DL_DMA_configTransfer(APP_DMA_CH_TX_DMA_INST, APP_DMA_CH_TX_CHANNEL_ID, DL_DMA_SINGLE_TRANSFER_MODE,
                          DL_DMA_NORMAL_MODE, DL_DMA_WIDTH_LONG_LONG, DL_DMA_WIDTH_LONG_LONG, DL_DMA_ADDR_INCREMENT,
                          DL_DMA_ADDR_UNCHANGED);
    DL_DMA_setSrcAddr(APP_DMA_CH_TX_DMA_INST, APP_DMA_CH_TX_CHANNEL_ID, (uint32_t)srcPtr);
    DL_DMA_setDestAddr(APP_DMA_CH_TX_DMA_INST, APP_DMA_CH_TX_CHANNEL_ID, (uint32_t)DL_AES_getDATAINAddr(APP_AES_INST));
    DL_DMA_setTransferSize(APP_DMA_CH_TX_DMA_INST, APP_DMA_CH_TX_CHANNEL_ID, APP_AES_NUM_BLOCKS);
    DL_DMA_setTrigger(APP_DMA_CH_TX_DMA_INST, APP_DMA_CH_TX_CHANNEL_ID, DL_DMA_TRIGGER_SOURCE_AES_INT_EVENT1,
                      DL_DMA_TRIGGER_TYPE_EXTERNAL);

    /*
     * DMA RX Channel: AES DATA OUT -> Memory
     * - Uses 128-bit (LONGLONG) transfers for entire 16-byte blocks
     * - Triggered by AES_INT_EVENT2 (output ready)
     */
    DL_DMA_configTransfer(APP_DMA_CH_RX_DMA_INST, APP_DMA_CH_RX_CHANNEL_ID, DL_DMA_SINGLE_TRANSFER_MODE,
                          DL_DMA_NORMAL_MODE, DL_DMA_WIDTH_LONG_LONG, DL_DMA_WIDTH_LONG_LONG, DL_DMA_ADDR_UNCHANGED,
                          DL_DMA_ADDR_INCREMENT);
    DL_DMA_setSrcAddr(APP_DMA_CH_RX_DMA_INST, APP_DMA_CH_RX_CHANNEL_ID, (uint32_t)DL_AES_getDATAOUTAddr(APP_AES_INST));
    DL_DMA_setDestAddr(APP_DMA_CH_RX_DMA_INST, APP_DMA_CH_RX_CHANNEL_ID, (uint32_t)dstPtr);
    DL_DMA_setTransferSize(APP_DMA_CH_RX_DMA_INST, APP_DMA_CH_RX_CHANNEL_ID, APP_AES_NUM_BLOCKS);
    DL_DMA_setTrigger(APP_DMA_CH_RX_DMA_INST, APP_DMA_CH_RX_CHANNEL_ID, DL_DMA_TRIGGER_SOURCE_AES_INT_EVENT2,
                      DL_DMA_TRIGGER_TYPE_EXTERNAL);

    DL_DMA_clearInterruptStatus(APP_DMA_CH_RX_DMA_INST, APP_DMA_CH_RX_CHANNEL_INTERRUPT_MASK);

    DL_DMA_enableChannel(APP_DMA_CH_RX_DMA_INST, APP_DMA_CH_RX_CHANNEL_ID);
    DL_DMA_enableChannel(APP_DMA_CH_TX_DMA_INST, APP_DMA_CH_TX_CHANNEL_ID);

    /* Enable DMA trigger events */
    DL_AES_enableDMAOutputTriggerEvent(APP_AES_INST);
    DL_AES_enableDMAInputTriggerEvent(APP_AES_INST);

    /*
     * Poll the raw interrupt status register for the RX channel's transfer-complete bit.
     */
    timeoutCounter = 0U;
    while ((DL_DMA_getRawInterruptStatus(APP_DMA_CH_RX_DMA_INST, APP_DMA_CH_RX_CHANNEL_INTERRUPT_MASK) == 0U) &&
           (timeoutCounter < APP_DMA_TIMEOUT_COUNT))
    {
        timeoutCounter++;
    }
    LOG_ASSERT(timeoutCounter < APP_DMA_TIMEOUT_COUNT, "DMA RX transfer timeout (timeout=%d)", timeoutCounter);

    DL_AES_disableDMAInputTriggerEvent(APP_AES_INST);
    DL_AES_disableDMAOutputTriggerEvent(APP_AES_INST);

    DL_DMA_disableChannel(APP_DMA_CH_TX_DMA_INST, APP_DMA_CH_TX_CHANNEL_ID);
    DL_DMA_disableChannel(APP_DMA_CH_RX_DMA_INST, APP_DMA_CH_RX_CHANNEL_ID);
}
