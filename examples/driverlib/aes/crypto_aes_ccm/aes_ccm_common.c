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

#include "aes_ccm_common.h"

/* ========================================================================== */
/*                 Private Function Prototypes                                */
/* ========================================================================== */

static void App_Aes_LoadAad(const uint8_t *aadPtr, uint32_t aadLength);
static void App_Aes_ProcessCcmPolling(DL_AES_DIR direction, uint8_t *keyPtr, uint8_t *noncePtr, uint8_t *aadPtr,
                                      uint8_t *inputPtr, uint8_t *outputPtr, uint8_t *tagPtr);
static void App_Aes_ProcessCcmDma(DL_AES_DIR direction, uint8_t *keyPtr, uint8_t *noncePtr, uint8_t *aadPtr,
                                  const uint8_t *inputPtr, uint8_t *outputPtr, uint8_t *tagPtr);
static void App_Aes_RunDmaTransfer(const uint8_t *srcPtr, uint8_t *dstPtr, uint32_t numBlocks);
static void App_Aes_VerifyResults(const uint8_t *expectedPtr, const uint8_t *actualPtr, uint32_t length,
                                  const char *operationName);

/* ========================================================================== */
/*                 Public Function Implementations                            */
/* ========================================================================== */

void App_Aes_Init(void)
{
    Device_Init();
    SYSCFG_DL_init();
}

void App_Aes_CCM_EncDec_Polling(uint8_t *keyPtr, uint8_t *noncePtr, uint8_t *aadPtr, uint8_t *plaintextPtr,
                                uint8_t *goldenCipherPtr, const uint8_t *goldenTagPtr, uint8_t *cipherOutPtr,
                                uint8_t *plainOutPtr, uint8_t *encTagPtr, uint8_t *decTagPtr)
{
    /* Test CCM Polling Encryption */
    App_Aes_ProcessCcmPolling(DL_AES_DIR_ENCRYPT, keyPtr, noncePtr, aadPtr, plaintextPtr, cipherOutPtr, encTagPtr);

    App_Aes_VerifyResults(goldenCipherPtr, cipherOutPtr, APP_PAYLOAD_SIZE_BYTES, "Polling Encryption");
    App_Aes_VerifyResults(goldenTagPtr, encTagPtr, APP_AES_TAG_SIZE_BYTES, "Polling Encryption TAG");

    /* Init Deinit initialization for Decryption */
    App_Aes_DeInit();
    App_Aes_Init();

    /* Test CCM Polling Decryption */
    App_Aes_ProcessCcmPolling(DL_AES_DIR_DECRYPT, keyPtr, noncePtr, aadPtr, cipherOutPtr, plainOutPtr, decTagPtr);

    App_Aes_VerifyResults(plaintextPtr, plainOutPtr, APP_PAYLOAD_SIZE_BYTES, "Polling Decryption");
    App_Aes_VerifyResults(encTagPtr, decTagPtr, APP_AES_TAG_SIZE_BYTES, "Polling Decryption TAG");

    App_Aes_DeInit();
}

void App_Aes_CCM_EncDec_DMA(uint8_t *keyPtr, uint8_t *noncePtr, uint8_t *aadPtr, uint8_t *plaintextPtr,
                            uint8_t *goldenCipherPtr, const uint8_t *goldenTagPtr, uint8_t *cipherOutPtr,
                            uint8_t *plainOutPtr, uint8_t *encTagPtr, uint8_t *decTagPtr)
{
    App_Aes_Init();

    /* Test CCM DMA Encryption */
    App_Aes_ProcessCcmDma(DL_AES_DIR_ENCRYPT, keyPtr, noncePtr, aadPtr, plaintextPtr, cipherOutPtr, encTagPtr);

    App_Aes_VerifyResults(goldenCipherPtr, cipherOutPtr, APP_PAYLOAD_SIZE_BYTES, "DMA Encryption");
    App_Aes_VerifyResults(goldenTagPtr, encTagPtr, APP_AES_TAG_SIZE_BYTES, "DMA Encryption TAG");

    /* Init Deinit initialization for Decryption */
    App_Aes_DeInit();
    App_Aes_Init();

    /* Test CCM DMA Decryption */
    App_Aes_ProcessCcmDma(DL_AES_DIR_DECRYPT, keyPtr, noncePtr, aadPtr, cipherOutPtr, plainOutPtr, decTagPtr);

    App_Aes_VerifyResults(plaintextPtr, plainOutPtr, APP_PAYLOAD_SIZE_BYTES, "DMA Decryption");
    App_Aes_VerifyResults(encTagPtr, decTagPtr, APP_AES_TAG_SIZE_BYTES, "DMA Decryption TAG");
}

void App_Aes_DeInit(void)
{
    DL_AES_reset(AES);
}

/* ========================================================================== */
/*                 Private Function Implementations                           */
/* ========================================================================== */

static void App_Aes_LoadAad(const uint8_t *aadPtr, uint32_t aadLength)
{
    uint32_t      currentBlockIndex;
    uint32_t      fullBlocks;
    uint32_t      remainingBytes;
    uint32_t      timeout;
    DL_AES_STATUS status;

    fullBlocks     = aadLength / APP_AES_BLOCK_SIZE_BYTES;
    remainingBytes = aadLength % APP_AES_BLOCK_SIZE_BYTES;

    for (currentBlockIndex = 0U; currentBlockIndex < fullBlocks; currentBlockIndex++)
    {
        timeout = 0U;
        while (!DL_AES_isInputReady(AES) && (timeout < APP_AES_TIMEOUT_COUNT))
        {
            timeout++;
        }
        LOG_ASSERT(timeout < APP_AES_TIMEOUT_COUNT, "Timeout waiting for AES input ready on AAD block %u",
                   currentBlockIndex);

        status = DL_AES_loadInputData(AES, (uint8_t *)&aadPtr[currentBlockIndex * APP_AES_BLOCK_SIZE_BYTES]);
        LOG_ASSERT(status == DL_AES_STATUS_SUCCESS, "AAD block %u load failed", currentBlockIndex);
    }

    /* Load partial AAD block zero-padded to 16 bytes */
    if (remainingBytes > 0U)
    {
        static uint8_t partialAadBlock[APP_AES_BLOCK_SIZE_BYTES] __attribute__((aligned(16)));
        uint32_t       remainingBlockIndex;
        uint32_t       fullAadBlockBytes = fullBlocks * APP_AES_BLOCK_SIZE_BYTES;

        for (remainingBlockIndex = 0U; remainingBlockIndex < APP_AES_BLOCK_SIZE_BYTES; remainingBlockIndex++)
        {
            partialAadBlock[remainingBlockIndex] = 0U;
        }
        for (remainingBlockIndex = 0U; remainingBlockIndex < remainingBytes; remainingBlockIndex++)
        {
            partialAadBlock[remainingBlockIndex] = aadPtr[fullAadBlockBytes + remainingBlockIndex];
        }

        timeout = 0U;
        while (!DL_AES_isInputReady(AES) && (timeout < APP_AES_TIMEOUT_COUNT))
        {
            timeout++;
        }
        LOG_ASSERT(timeout < APP_AES_TIMEOUT_COUNT, "Timeout waiting for AES input ready on partial AAD block");

        status = DL_AES_loadInputData(AES, partialAadBlock);
        LOG_ASSERT(status == DL_AES_STATUS_SUCCESS, "AAD partial block load failed");
    }
}

static void App_Aes_ProcessCcmPolling(DL_AES_DIR direction, uint8_t *keyPtr, uint8_t *noncePtr, uint8_t *aadPtr,
                                      uint8_t *inputPtr, uint8_t *outputPtr, uint8_t *tagPtr)
{
    uint32_t      timeout;
    DL_AES_STATUS status;
    DL_AES_Config config;
    uint32_t      fullBlocks;
    uint32_t      remainingBytes;
    uint32_t      currentBlockIndex;

    config.mode              = DL_AES_MODE_CCM;
    config.direction         = direction;
    config.ccm_ctrWidth      = DL_AES_CCM_CTR_WIDTH_2_BYTES;
    config.ccm_tagWidth      = DL_AES_CCM_TAG_WIDTH_2_BYTES;
    config.nonce             = noncePtr;
    config.lowerCryptoLength = APP_PAYLOAD_SIZE_BYTES;
    config.upperCryptoLength = 0U;
    config.aadLength         = APP_AAD_SIZE_BYTES;

    status = DL_AES_setKey(AES, keyPtr, DL_AES_KEY_SIZE_256_BIT);
    LOG_ASSERT(status == DL_AES_STATUS_SUCCESS, "Key load failed");

    DL_AES_initCCM(AES, &config);

    timeout = 0U;
    while (!DL_AES_isInputReady(AES) && (timeout < APP_AES_TIMEOUT_COUNT))
    {
        timeout++;
    }
    LOG_ASSERT(timeout < APP_AES_TIMEOUT_COUNT, "AES not ready after init");

    App_Aes_LoadAad(aadPtr, APP_AAD_SIZE_BYTES);

    fullBlocks     = APP_PAYLOAD_SIZE_BYTES / APP_AES_BLOCK_SIZE_BYTES;
    remainingBytes = APP_PAYLOAD_SIZE_BYTES % APP_AES_BLOCK_SIZE_BYTES;

    /* Process full 16-byte blocks */
    for (currentBlockIndex = 0U; currentBlockIndex < fullBlocks; currentBlockIndex++)
    {
        timeout = 0U;
        while (!DL_AES_isInputReady(AES) && (timeout < APP_AES_TIMEOUT_COUNT))
        {
            timeout++;
        }
        LOG_ASSERT(timeout < APP_AES_TIMEOUT_COUNT, "Timeout waiting for AES input ready on block %u",
                   currentBlockIndex);

        status = DL_AES_loadInputData(AES, &inputPtr[currentBlockIndex * APP_AES_BLOCK_SIZE_BYTES]);
        LOG_ASSERT(status == DL_AES_STATUS_SUCCESS, "Failed to load input data for block %u", currentBlockIndex);

        timeout = 0U;
        while (!DL_AES_isOutputReady(AES) && (timeout < APP_AES_TIMEOUT_COUNT))
        {
            timeout++;
        }
        LOG_ASSERT(timeout < APP_AES_TIMEOUT_COUNT, "Timeout waiting for AES output ready on block %u",
                   currentBlockIndex);

        status = DL_AES_readOutputData(AES, &outputPtr[currentBlockIndex * APP_AES_BLOCK_SIZE_BYTES]);
        LOG_ASSERT(status == DL_AES_STATUS_SUCCESS, "Failed to read output data for block %u", currentBlockIndex);
    }

    /* Handle partial block: zero-pad to 16 bytes before loading */
    if (remainingBytes > 0U)
    {
        static uint8_t partialBlock[APP_AES_BLOCK_SIZE_BYTES] __attribute__((aligned(16)));
        static uint8_t partialOutput[APP_AES_BLOCK_SIZE_BYTES] __attribute__((aligned(16)));
        uint32_t       remainingBlockIndex;
        uint32_t       fullBlockBytes = fullBlocks * APP_AES_BLOCK_SIZE_BYTES;

        for (remainingBlockIndex = 0U; remainingBlockIndex < APP_AES_BLOCK_SIZE_BYTES; remainingBlockIndex++)
        {
            partialBlock[remainingBlockIndex] = 0U;
        }
        for (remainingBlockIndex = 0U; remainingBlockIndex < remainingBytes; remainingBlockIndex++)
        {
            partialBlock[remainingBlockIndex] = inputPtr[fullBlockBytes + remainingBlockIndex];
        }

        timeout = 0U;
        while (!DL_AES_isInputReady(AES) && (timeout < APP_AES_TIMEOUT_COUNT))
        {
            timeout++;
        }
        LOG_ASSERT(timeout < APP_AES_TIMEOUT_COUNT, "Timeout waiting for AES input ready on partial block");

        status = DL_AES_loadInputData(AES, partialBlock);
        LOG_ASSERT(status == DL_AES_STATUS_SUCCESS, "Failed to load partial block");

        timeout = 0U;
        while (!DL_AES_isOutputReady(AES) && (timeout < APP_AES_TIMEOUT_COUNT))
        {
            timeout++;
        }
        LOG_ASSERT(timeout < APP_AES_TIMEOUT_COUNT, "Timeout waiting for AES output ready on partial block");

        status = DL_AES_readOutputData(AES, partialOutput);
        LOG_ASSERT(status == DL_AES_STATUS_SUCCESS, "Failed to read partial block output");

        for (remainingBlockIndex = 0U; remainingBlockIndex < remainingBytes; remainingBlockIndex++)
        {
            outputPtr[fullBlockBytes + remainingBlockIndex] = partialOutput[remainingBlockIndex];
        }
    }
    timeout = 0U;
    while (!DL_AES_isSavedOutputContextReady(AES) && (timeout < APP_AES_TIMEOUT_COUNT))
    {
        timeout++;
    }
    LOG_ASSERT(timeout < APP_AES_TIMEOUT_COUNT, "Final TAG ready timeout");

    status = DL_AES_readTAG(AES, tagPtr);
    LOG_ASSERT(status == DL_AES_STATUS_SUCCESS, "Final TAG read failed");
}

static void App_Aes_ProcessCcmDma(DL_AES_DIR direction, uint8_t *keyPtr, uint8_t *noncePtr, uint8_t *aadPtr,
                                  const uint8_t *inputPtr, uint8_t *outputPtr, uint8_t *tagPtr)
{
    DL_AES_STATUS  status;
    DL_AES_Config  config;
    uint32_t       timeout;
    uint32_t       numBlocks;
    uint32_t       remainingBytes;
    uint32_t       remainingBlockIndex;
    static uint8_t partialBlock[APP_AES_BLOCK_SIZE_BYTES] __attribute__((aligned(16)));
    static uint8_t partialOutput[APP_AES_BLOCK_SIZE_BYTES] __attribute__((aligned(16)));

    config.mode              = DL_AES_MODE_CCM;
    config.direction         = direction;
    config.ctr_ctrWidth      = DL_AES_CTR_WIDTH_64_BIT;
    config.ccm_ctrWidth      = DL_AES_CCM_CTR_WIDTH_2_BYTES; /* 2-byte counter field */
    config.ccm_tagWidth      = DL_AES_CCM_TAG_WIDTH_2_BYTES; /* 4-byte authentication tag */
    config.nonce             = noncePtr;
    config.lowerCryptoLength = APP_PAYLOAD_SIZE_BYTES;
    config.upperCryptoLength = 0U;
    config.aadLength         = APP_AAD_SIZE_BYTES;

    status = DL_AES_setKey(AES, keyPtr, DL_AES_KEY_SIZE_256_BIT);
    LOG_ASSERT(status == DL_AES_STATUS_SUCCESS, "Key load failed");

    DL_AES_initCCM(AES, &config);

    DL_AES_enableSavedOutputContext(AES);

    App_Aes_LoadAad(aadPtr, APP_AAD_SIZE_BYTES);

    numBlocks      = APP_PAYLOAD_SIZE_BYTES / APP_AES_BLOCK_SIZE_BYTES;
    remainingBytes = APP_PAYLOAD_SIZE_BYTES % APP_AES_BLOCK_SIZE_BYTES;

    /* Process full 16-byte blocks using DMA */
    if (numBlocks > 0U)
    {
        DL_AES_enableDMAOperation(AES);
        App_Aes_RunDmaTransfer(inputPtr, outputPtr, numBlocks);
        DL_AES_disableDMAOperation(AES);
    }

    /* Handle partial block using polling mode */
    if (remainingBytes > 0U)
    {
        uint32_t fullBlockBytes = numBlocks * APP_AES_BLOCK_SIZE_BYTES;

        for (remainingBlockIndex = 0U; remainingBlockIndex < APP_AES_BLOCK_SIZE_BYTES; remainingBlockIndex++)
        {
            partialBlock[remainingBlockIndex] = 0U;
        }
        for (remainingBlockIndex = 0U; remainingBlockIndex < remainingBytes; remainingBlockIndex++)
        {
            partialBlock[remainingBlockIndex] = inputPtr[fullBlockBytes + remainingBlockIndex];
        }

        timeout = 0U;
        while (!DL_AES_isInputReady(AES) && (timeout < APP_AES_TIMEOUT_COUNT))
        {
            timeout++;
        }
        LOG_ASSERT(timeout < APP_AES_TIMEOUT_COUNT, "Timeout waiting for AES input ready on partial block");

        status = DL_AES_loadInputData(AES, partialBlock);
        LOG_ASSERT(status == DL_AES_STATUS_SUCCESS, "Failed to load partial block");

        timeout = 0U;
        while (!DL_AES_isOutputReady(AES) && (timeout < APP_AES_TIMEOUT_COUNT))
        {
            timeout++;
        }
        LOG_ASSERT(timeout < APP_AES_TIMEOUT_COUNT, "Timeout waiting for AES output ready on partial block");

        status = DL_AES_readOutputData(AES, partialOutput);
        LOG_ASSERT(status == DL_AES_STATUS_SUCCESS, "Failed to read partial block output");

        for (remainingBlockIndex = 0U; remainingBlockIndex < remainingBytes; remainingBlockIndex++)
        {
            outputPtr[fullBlockBytes + remainingBlockIndex] = partialOutput[remainingBlockIndex];
        }
    }

    timeout = 0U;
    while (!DL_AES_isSavedOutputContextReady(AES) && (timeout < APP_AES_TIMEOUT_COUNT))
    {
        timeout++;
    }
    LOG_ASSERT(timeout < APP_AES_TIMEOUT_COUNT, "TAG ready timeout");

    status = DL_AES_readTAG(AES, tagPtr);
    LOG_ASSERT(status == DL_AES_STATUS_SUCCESS, "TAG read failed");
}

static void App_Aes_RunDmaTransfer(const uint8_t *srcPtr, uint8_t *dstPtr, uint32_t numBlocks)
{
    uint32_t timeout;

    /*
     * DMA TX Channel: Memory -> AES DATA IN
     * - Uses 128-bit (LONGLONG) transfers for entire 16-byte blocks
     * - Triggered by AES_INT_EVENT1 (input ready)
     */
    DL_DMA_configTransfer(APP_DMA_CH_TX_DMA_INST, APP_DMA_CH_TX_CHANNEL_ID, DL_DMA_SINGLE_TRANSFER_MODE,
                          DL_DMA_NORMAL_MODE, DL_DMA_WIDTH_LONG_LONG, DL_DMA_WIDTH_LONG_LONG, DL_DMA_ADDR_INCREMENT,
                          DL_DMA_ADDR_UNCHANGED);
    DL_DMA_setSrcAddr(APP_DMA_CH_TX_DMA_INST, APP_DMA_CH_TX_CHANNEL_ID, (uint32_t)srcPtr);
    DL_DMA_setDestAddr(APP_DMA_CH_TX_DMA_INST, APP_DMA_CH_TX_CHANNEL_ID, (uint32_t)DL_AES_getDATAINAddr(AES));
    DL_DMA_setTransferSize(APP_DMA_CH_TX_DMA_INST, APP_DMA_CH_TX_CHANNEL_ID, numBlocks);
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
    DL_DMA_setSrcAddr(APP_DMA_CH_RX_DMA_INST, APP_DMA_CH_RX_CHANNEL_ID, (uint32_t)DL_AES_getDATAOUTAddr(AES));
    DL_DMA_setDestAddr(APP_DMA_CH_RX_DMA_INST, APP_DMA_CH_RX_CHANNEL_ID, (uint32_t)dstPtr);
    DL_DMA_setTransferSize(APP_DMA_CH_RX_DMA_INST, APP_DMA_CH_RX_CHANNEL_ID, numBlocks);
    DL_DMA_setTrigger(APP_DMA_CH_RX_DMA_INST, APP_DMA_CH_RX_CHANNEL_ID, DL_DMA_TRIGGER_SOURCE_AES_INT_EVENT2,
                      DL_DMA_TRIGGER_TYPE_EXTERNAL);

    /* Clear any pending interrupts and enable DMA channel interrupts */
    DL_DMA_clearInterruptStatus(APP_DMA_CH_RX_DMA_INST, APP_DMA_CH_RX_CHANNEL_INTERRUPT_MASK);
    DL_DMA_enableInterrupt(APP_DMA_CH_RX_DMA_INST, APP_DMA_CH_RX_CHANNEL_INTERRUPT_MASK);

    DL_DMA_enableChannel(APP_DMA_CH_RX_DMA_INST, APP_DMA_CH_RX_CHANNEL_ID);
    DL_DMA_enableChannel(APP_DMA_CH_TX_DMA_INST, APP_DMA_CH_TX_CHANNEL_ID);

    /* Enable DMA trigger events */
    DL_AES_enableDMAOutputTriggerEvent(AES);
    DL_AES_enableDMAInputTriggerEvent(AES);

    /* Wait for DMA RX transfer to complete */
    timeout = 0U;
    while ((DL_DMA_getRawInterruptStatus(APP_DMA_CH_RX_DMA_INST, APP_DMA_CH_RX_CHANNEL_INTERRUPT_MASK) == 0U) &&
           (timeout < APP_AES_TIMEOUT_COUNT))
    {
        timeout++;
    }
    LOG_ASSERT(timeout < APP_AES_TIMEOUT_COUNT, "DMA transfer timeout");

    DL_DMA_clearInterruptStatus(APP_DMA_CH_RX_DMA_INST, APP_DMA_CH_RX_CHANNEL_INTERRUPT_MASK);

    DL_AES_disableDMAInputTriggerEvent(AES);
    DL_AES_disableDMAOutputTriggerEvent(AES);

    DL_DMA_disableChannel(APP_DMA_CH_TX_DMA_INST, APP_DMA_CH_TX_CHANNEL_ID);
    DL_DMA_disableChannel(APP_DMA_CH_RX_DMA_INST, APP_DMA_CH_RX_CHANNEL_ID);
}

static void App_Aes_VerifyResults(const uint8_t *expectedPtr, const uint8_t *actualPtr, uint32_t length,
                                  const char *operationName)
{
    bool     passed = true;
    uint32_t i;

    for (i = 0U; i < length; i++)
    {
        if (expectedPtr[i] != actualPtr[i])
        {
            LOG("ERROR: %s mismatch at byte %u: expected 0x%02x, got 0x%02x\r\n", operationName, i, expectedPtr[i],
                actualPtr[i]);
            passed = false;
            break;
        }
    }

    if (passed)
    {
        LOG("AES CCM 256 %s : Example PASS\r\n", operationName);
    }
    else
    {
        LOG_ASSERT(false, "AES CCM 256 %s: Example FAIL", operationName);
    }
}
