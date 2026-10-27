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

#include <string.h>
#include "aes_gcm_common.h"

/* ========================================================================== */
/*                 Private buffers                                            */
/* ========================================================================== */

static uint32_t App_Gcm_PaddedBlock[APP_GCM_BLOCK_SIZE_BYTES / sizeof(uint32_t)];

static uint32_t App_Gcm_DmaOutBuf[APP_GCM_MAX_BLOCK_COUNT * (APP_GCM_BLOCK_SIZE_BYTES / sizeof(uint32_t))]
    __attribute__((aligned(16)));

/* ========================================================================== */
/*                 Private Function Prototypes                                */
/* ========================================================================== */

static void App_Gcm_LoadBlock(const uint8_t *srcPtr, uint32_t lenBytes);

static void App_Gcm_RunDmaTransfer(const uint8_t *srcPtr, uint8_t *dstPtr, uint32_t numBlocks);

/* ========================================================================== */
/*                 Public Function Implementations                            */
/* ========================================================================== */

void App_Gcm_Init(void)
{
    Device_Init();
    SYSCFG_DL_init();
}

void App_Gcm_SetupEngine(const App_Gcm_Context *ctxPtr)
{
    DL_AES_Config         config;
    /* Zero-initialise the intermediate TAG register (required for new ops) */
    static const uint32_t zeroTag[APP_GCM_TAG_SIZE_WORDS] = {0U, 0U, 0U, 0U};

    DL_AES_enablePower(APP_GCM_AES_INST);

    DL_AES_setKey(APP_GCM_AES_INST, (const uint8_t *)ctxPtr->keyAlignedPtr, DL_AES_KEY_SIZE_256_BIT);

    /* Load the GHASH hash key H when required by the selected mode */
    if (ctxPtr->hashKeyAlignedPtr != NULL)
    {
        DL_AES_setGCMHashKeyAligned(APP_GCM_AES_INST, ctxPtr->hashKeyAlignedPtr);
    }

    /* Load zero intermediate TAG (mandatory for a fresh GCM operation) */
    DL_AES_loadIntermediateTAGAligned(APP_GCM_AES_INST, zeroTag);

    config.mode              = ctxPtr->gcmMode;
    config.direction         = ctxPtr->direction;
    config.iv                = (uint8_t *)ctxPtr->ivAlignedPtr;
    config.lowerCryptoLength = ctxPtr->dataLenBytes;
    config.upperCryptoLength = 0U;
    config.aadLength         = ctxPtr->aadLenBytes;

    /* Enable saved-output-context so the TAG is available after the operation */
    DL_AES_enableSavedOutputContext(APP_GCM_AES_INST);

    DL_AES_initGCM(APP_GCM_AES_INST, &config);
}

void App_Gcm_FeedAad(const uint8_t *aadPtr, uint32_t aadLenBytes)
{
    uint32_t       bytesRemaining;
    uint32_t       bytesInThisBlock;
    const uint8_t *currPtr;

    if ((aadPtr == NULL) || (aadLenBytes == 0U))
    {
        return;
    }

    bytesRemaining = aadLenBytes;
    currPtr        = aadPtr;

    while (bytesRemaining > 0U)
    {
        bytesInThisBlock = (bytesRemaining >= APP_GCM_BLOCK_SIZE_BYTES) ? APP_GCM_BLOCK_SIZE_BYTES : bytesRemaining;
        App_Gcm_LoadBlock(currPtr, bytesInThisBlock);
        currPtr        += bytesInThisBlock;
        bytesRemaining -= bytesInThisBlock;
    }
}

void App_Gcm_ProcessDataPolling(const uint8_t *inputPtr, uint8_t *outputPtr, uint32_t dataLenBytes)
{
    uint32_t       bytesRemaining;
    uint32_t       bytesThisBlock;
    const uint8_t *inCurPtr;
    uint8_t       *outCurPtr;
    DL_AES_STATUS  status;
    uint32_t       timeoutCounter;

    if ((inputPtr == NULL) || (outputPtr == NULL) || (dataLenBytes == 0U))
    {
        return;
    }

    bytesRemaining = dataLenBytes;
    inCurPtr       = inputPtr;
    outCurPtr      = outputPtr;

    while (bytesRemaining > 0U)
    {
        bytesThisBlock = (bytesRemaining >= APP_GCM_BLOCK_SIZE_BYTES) ? APP_GCM_BLOCK_SIZE_BYTES : bytesRemaining;

        App_Gcm_LoadBlock(inCurPtr, bytesThisBlock);

        timeoutCounter = 0U;
        while (!DL_AES_isOutputReady(APP_GCM_AES_INST) && (timeoutCounter < APP_DMA_TIMEOUT_COUNT))
        {
            timeoutCounter++;
        }
        LOG_ASSERT(timeoutCounter < APP_DMA_TIMEOUT_COUNT, "GCM polling output ready timeout at offset %u",
                   (unsigned)(outCurPtr - outputPtr));

        status = DL_AES_readOutputData(APP_GCM_AES_INST, outCurPtr);
        LOG_ASSERT(status == DL_AES_STATUS_SUCCESS, "GCM readOutputData failed at offset %u",
                   (unsigned)(outCurPtr - outputPtr));

        inCurPtr       += bytesThisBlock;
        outCurPtr      += bytesThisBlock;
        bytesRemaining -= bytesThisBlock;
    }
}

void App_Gcm_ReadTag(uint32_t *tagAlignedPtr)
{
    uint32_t timeoutCounter = 0U;

    /* Wait for the saved-output-context (TAG) to be ready */
    while (!DL_AES_isSavedOutputContextReady(APP_GCM_AES_INST) && (timeoutCounter < APP_DMA_TIMEOUT_COUNT))
    {
        timeoutCounter++;
    }
    LOG_ASSERT(timeoutCounter < APP_DMA_TIMEOUT_COUNT, "GCM ReadTag saved-output-context timeout");

    DL_AES_readTAGAligned(APP_GCM_AES_INST, tagAlignedPtr);
}

void App_Gcm_VerifyData(const uint8_t *expectedPtr, const uint8_t *actualPtr, uint32_t lenBytes, const char *testName,
                        const char *opName)
{
    bool     passed = true;
    uint32_t i;

    for (i = 0U; i < lenBytes; i++)
    {
        if (expectedPtr[i] != actualPtr[i])
        {
            LOG("ERROR: %s %s mismatch at byte %u: expected 0x%02x, got 0x%02x\r\n", testName, opName, (unsigned)i,
                (unsigned)expectedPtr[i], (unsigned)actualPtr[i]);
            passed = false;
            break;
        }
    }

    if (passed)
    {
        LOG("AES-GCM-256 %s %s: Example PASS\r\n", testName, opName);
    }
    else
    {
        LOG_ASSERT(false, "AES-GCM-256 %s %s: Example FAIL", testName, opName);
    }
}

void App_Gcm_VerifyTag(const uint32_t *expectedTagPtr, const uint32_t *actualTagPtr, const char *testName)
{
    bool     passed = true;
    uint32_t i;

    for (i = 0U; i < APP_GCM_TAG_SIZE_WORDS; i++)
    {
        if (expectedTagPtr[i] != actualTagPtr[i])
        {
            LOG("ERROR: %s Tag mismatch at word %u: expected 0x%08x, got 0x%08x\r\n", testName, (unsigned)i,
                (unsigned)expectedTagPtr[i], (unsigned)actualTagPtr[i]);
            passed = false;
            break;
        }
    }

    if (passed)
    {
        LOG("AES-GCM-256 %s Tag Verification: Example PASS\r\n", testName);
    }
    else
    {
        LOG_ASSERT(false, "AES-GCM-256 %s Tag Verification: Example FAIL", testName);
    }
}

/*
 * Calculate the GCM Hash Key H = E_K(0^128) using ECB mode
 * This function computes H internally so it doesn't need to be pre-computed
 */
void App_Gcm_CalculateHashKey(const uint32_t *keyAlignedPtr, uint32_t *hashKeyAlignedPtr)
{
    DL_AES_Config   config;
    static uint32_t zeroBlock[APP_GCM_BLOCK_SIZE_BYTES / sizeof(uint32_t)] = {0U, 0U, 0U, 0U};
    uint32_t        timeoutCounter;

    DL_AES_enablePower(APP_GCM_AES_INST);

    DL_AES_setKey(APP_GCM_AES_INST, (const uint8_t *)keyAlignedPtr, DL_AES_KEY_SIZE_256_BIT);

    /* Configure ECB mode to compute H = E_K(0^128) */
    config.mode              = DL_AES_MODE_ECB;
    config.direction         = DL_AES_DIR_ENCRYPT;
    config.iv                = NULL;
    config.lowerCryptoLength = APP_GCM_BLOCK_SIZE_BYTES;
    config.upperCryptoLength = 0U;
    config.aadLength         = 0U;

    DL_AES_initECB(APP_GCM_AES_INST, &config);

    /* Load zero block as plaintext */
    DL_AES_loadInputDataAligned(APP_GCM_AES_INST, zeroBlock);

    /* Wait for output ready and read H */
    timeoutCounter = 0U;
    while (!DL_AES_isOutputReady(APP_GCM_AES_INST) && (timeoutCounter < APP_DMA_TIMEOUT_COUNT))
    {
        timeoutCounter++;
    }
    LOG_ASSERT(timeoutCounter < APP_DMA_TIMEOUT_COUNT, "GCM H calculation output ready timeout");

    DL_AES_readOutputDataAligned(APP_GCM_AES_INST, hashKeyAlignedPtr);

    DL_AES_reset(APP_GCM_AES_INST);
}

void App_Gcm_DeriveY0FromIv(const uint32_t *keyAlignedPtr, const uint32_t *hashKeyAlignedPtr, const uint8_t *ivPtr,
                            uint32_t ivLenBytes, uint32_t *j0AlignedPtr)
{
    DL_AES_Config         config;
    static const uint32_t zeroTag[APP_GCM_TAG_SIZE_WORDS]                      = {0U, 0U, 0U, 0U};
    static uint32_t       dummyIv[APP_GCM_BLOCK_SIZE_BYTES / sizeof(uint32_t)] = {0U, 0U, 0U, 0U};

    DL_AES_enablePower(APP_GCM_AES_INST);

    DL_AES_setKey(APP_GCM_AES_INST, (const uint8_t *)keyAlignedPtr, DL_AES_KEY_SIZE_256_BIT);

    DL_AES_setGCMHashKeyAligned(APP_GCM_AES_INST, hashKeyAlignedPtr);

    DL_AES_loadIntermediateTAGAligned(APP_GCM_AES_INST, zeroTag);

    config.mode              = DL_AES_MODE_GCM_GHASH_ONLY;
    config.direction         = DL_AES_DIR_DECRYPT;
    config.iv                = (uint8_t *)dummyIv;
    config.lowerCryptoLength = ivLenBytes;
    config.upperCryptoLength = 0U;
    config.aadLength         = 0U;

    DL_AES_enableSavedOutputContext(APP_GCM_AES_INST);
    DL_AES_initGCM(APP_GCM_AES_INST, &config);

    App_Gcm_FeedAad(ivPtr, ivLenBytes);

    /* Poll for saved-output-context ready and read Y0 */
    App_Gcm_ReadTag(j0AlignedPtr);
}

void App_Gcm_DeInit(void)
{
    DL_AES_reset(APP_GCM_AES_INST);
}

/* ========================================================================== */
/*                 DMA Specific Implementations                               */
/* ========================================================================== */

void App_Gcm_ProcessDataDma(const uint8_t *inputPtr, uint8_t *outputPtr, uint32_t dataLenBytes)
{
    uint32_t      numBlocks;
    uint32_t      remainingBytes;
    uint32_t      dmaOutBytes;
    uint32_t      timeoutCounter;
    DL_AES_STATUS status;

    if ((inputPtr == NULL) || (outputPtr == NULL) || (dataLenBytes == 0U))
    {
        return;
    }

    numBlocks      = dataLenBytes / APP_GCM_BLOCK_SIZE_BYTES;
    remainingBytes = dataLenBytes % APP_GCM_BLOCK_SIZE_BYTES;

    /* ------------------------------------------------------------------ */
    /* Phase 1: Transfer all full 16-byte blocks via DMA                  */
    /* ------------------------------------------------------------------ */
    if (numBlocks > 0U)
    {
        dmaOutBytes = numBlocks * APP_GCM_BLOCK_SIZE_BYTES;

        DL_AES_enableDMAOperation(APP_GCM_AES_INST);

        App_Gcm_RunDmaTransfer(inputPtr, (uint8_t *)App_Gcm_DmaOutBuf, numBlocks);

        DL_AES_disableDMAOperation(APP_GCM_AES_INST);

        /* Copy DMA output to caller's (potentially unaligned) buffer */
        (void)memcpy(outputPtr, App_Gcm_DmaOutBuf, dmaOutBytes);
    }

    /* ------------------------------------------------------------------ */
    /* Phase 2: Handle partial final block via polling (zero-padded)      */
    /* ------------------------------------------------------------------ */
    if (remainingBytes > 0U)
    {
        App_Gcm_LoadBlock(&inputPtr[numBlocks * APP_GCM_BLOCK_SIZE_BYTES], remainingBytes);

        timeoutCounter = 0U;
        while (!DL_AES_isOutputReady(APP_GCM_AES_INST) && (timeoutCounter < APP_DMA_TIMEOUT_COUNT))
        {
            timeoutCounter++;
        }
        LOG_ASSERT(timeoutCounter < APP_DMA_TIMEOUT_COUNT, "GCM DMA partial block output ready timeout");

        status = DL_AES_readOutputData(APP_GCM_AES_INST, &outputPtr[numBlocks * APP_GCM_BLOCK_SIZE_BYTES]);
        LOG_ASSERT(status == DL_AES_STATUS_SUCCESS, "GCM DMA readOutputData failed for partial block");
    }
}

static void App_Gcm_RunDmaTransfer(const uint8_t *srcPtr, uint8_t *dstPtr, uint32_t numBlocks)
{
    uint32_t timeoutCounter;

    /*
     * DMA TX Channel: Memory -> AES DATA IN
     * - Uses 128-bit (LONGLONG) transfers for entire 16-byte blocks
     * - Triggered by AES_INT_EVENT1 (input ready)
     * - Source address increments; destination (AES DATA IN) is fixed
     */
    DL_DMA_configTransfer(APP_DMA_CH_TX_DMA_INST, APP_DMA_CH_TX_CHANNEL_ID, DL_DMA_SINGLE_TRANSFER_MODE,
                          DL_DMA_NORMAL_MODE, DL_DMA_WIDTH_LONG_LONG, DL_DMA_WIDTH_LONG_LONG, DL_DMA_ADDR_INCREMENT,
                          DL_DMA_ADDR_UNCHANGED);
    DL_DMA_setSrcAddr(APP_DMA_CH_TX_DMA_INST, APP_DMA_CH_TX_CHANNEL_ID, (uint32_t)srcPtr);
    DL_DMA_setDestAddr(APP_DMA_CH_TX_DMA_INST, APP_DMA_CH_TX_CHANNEL_ID,
                       (uint32_t)DL_AES_getDATAINAddr(APP_GCM_AES_INST));
    DL_DMA_setTransferSize(APP_DMA_CH_TX_DMA_INST, APP_DMA_CH_TX_CHANNEL_ID, numBlocks);
    DL_DMA_setTrigger(APP_DMA_CH_TX_DMA_INST, APP_DMA_CH_TX_CHANNEL_ID, DL_DMA_TRIGGER_SOURCE_AES_INT_EVENT1,
                      DL_DMA_TRIGGER_TYPE_EXTERNAL);

    /*
     * DMA RX Channel: AES DATA OUT -> Memory
     * - Uses 128-bit (LONGLONG) transfers for entire 16-byte blocks
     * - Triggered by AES_INT_EVENT2 (output ready)
     * - Source (AES DATA OUT) is fixed; destination address increments
     */
    DL_DMA_configTransfer(APP_DMA_CH_RX_DMA_INST, APP_DMA_CH_RX_CHANNEL_ID, DL_DMA_SINGLE_TRANSFER_MODE,
                          DL_DMA_NORMAL_MODE, DL_DMA_WIDTH_LONG_LONG, DL_DMA_WIDTH_LONG_LONG, DL_DMA_ADDR_UNCHANGED,
                          DL_DMA_ADDR_INCREMENT);
    DL_DMA_setSrcAddr(APP_DMA_CH_RX_DMA_INST, APP_DMA_CH_RX_CHANNEL_ID,
                      (uint32_t)DL_AES_getDATAOUTAddr(APP_GCM_AES_INST));
    DL_DMA_setDestAddr(APP_DMA_CH_RX_DMA_INST, APP_DMA_CH_RX_CHANNEL_ID, (uint32_t)dstPtr);
    DL_DMA_setTransferSize(APP_DMA_CH_RX_DMA_INST, APP_DMA_CH_RX_CHANNEL_ID, numBlocks);
    DL_DMA_setTrigger(APP_DMA_CH_RX_DMA_INST, APP_DMA_CH_RX_CHANNEL_ID, DL_DMA_TRIGGER_SOURCE_AES_INT_EVENT2,
                      DL_DMA_TRIGGER_TYPE_EXTERNAL);

    DL_AES_clearDMAInputTriggerEventStatus(APP_GCM_AES_INST);
    DL_AES_clearDMAOutputTriggerEventStatus(APP_GCM_AES_INST);

    /* Enable RX first so it is ready before TX starts producing output */
    DL_DMA_enableChannel(APP_DMA_CH_RX_DMA_INST, APP_DMA_CH_RX_CHANNEL_ID);
    DL_DMA_enableChannel(APP_DMA_CH_TX_DMA_INST, APP_DMA_CH_TX_CHANNEL_ID);

    /* Enable AES DMA trigger events to start the transfer */
    DL_AES_enableDMAOutputTriggerEvent(APP_GCM_AES_INST);
    DL_AES_enableDMAInputTriggerEvent(APP_GCM_AES_INST);

    /* Poll until RX channel auto-disables (transfer complete) */
    timeoutCounter = 0U;
    while (DL_DMA_isChannelEnabled(APP_DMA_CH_RX_DMA_INST, APP_DMA_CH_RX_CHANNEL_ID) &&
           (timeoutCounter < APP_DMA_TIMEOUT_COUNT))
    {
        timeoutCounter++;
    }
    LOG_ASSERT(timeoutCounter < APP_DMA_TIMEOUT_COUNT, "GCM DMA transfer timeout");

    DL_AES_disableDMAInputTriggerEvent(APP_GCM_AES_INST);
    DL_AES_disableDMAOutputTriggerEvent(APP_GCM_AES_INST);

    DL_DMA_disableChannel(APP_DMA_CH_TX_DMA_INST, APP_DMA_CH_TX_CHANNEL_ID);
    DL_DMA_disableChannel(APP_DMA_CH_RX_DMA_INST, APP_DMA_CH_RX_CHANNEL_ID);
}

/* ========================================================================== */
/*                 Private Function Implementations                           */
/* ========================================================================== */

static void App_Gcm_LoadBlock(const uint8_t *srcPtr, uint32_t lenBytes)
{
    uint32_t timeoutCounter = 0U;

    (void)memset(App_Gcm_PaddedBlock, 0, sizeof(App_Gcm_PaddedBlock));
    (void)memcpy(App_Gcm_PaddedBlock, srcPtr, lenBytes);

    while (!DL_AES_isInputReady(APP_GCM_AES_INST) && (timeoutCounter < APP_DMA_TIMEOUT_COUNT))
    {
        timeoutCounter++;
    }
    LOG_ASSERT(timeoutCounter < APP_DMA_TIMEOUT_COUNT, "GCM LoadBlock input ready timeout");
    DL_AES_loadInputDataAligned(APP_GCM_AES_INST, App_Gcm_PaddedBlock);
}
