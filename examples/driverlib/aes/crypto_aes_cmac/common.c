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

#include "common.h"

/* ========================================================================== */
/*                 Private Function Prototypes                                */
/* ========================================================================== */

static void App_Aes_LeftShift128(const uint8_t *input, uint8_t *output);
static void App_Aes_Xor128(uint8_t *inout, const uint8_t *b);
static void App_Aes_RunDmaTransfer(const uint8_t *srcPtr, uint8_t numBlocks);

/* ========================================================================== */
/*                 Internal Variables                                         */
/* ========================================================================== */

/* Rb constant for CMAC subkey generation (NIST SP 800-38B) */
static const uint8_t App_Aes_Rb[APP_AES_BLOCK_SIZE_BYTES] __attribute__((aligned(16))) = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x87};

/* All-zero buffer used for L generation in subkey derivation */
static const uint8_t App_Aes_ZeroBlock[APP_AES_BLOCK_SIZE_BYTES] __attribute__((aligned(16))) = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

/* Temporary buffer for final block padding */
static uint8_t finalBlock[APP_AES_BLOCK_SIZE_BYTES] __attribute__((aligned(16)));

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

void App_Aes_Init(void)
{
    Device_Init();
    SYSCFG_DL_init();
}

void App_Aes_GenerateCmacSubkeys(const uint8_t *key, uint32_t keySize, uint8_t *k1, uint8_t *k2)
{
    DL_AES_Config   config;
    DL_AES_STATUS   status;
    uint8_t         L[APP_AES_BLOCK_SIZE_BYTES] = {0U};
    uint32_t        timeout;
    DL_AES_KEY_SIZE aesKeySize;

    if (keySize == 16U)
    {
        aesKeySize = DL_AES_KEY_SIZE_128_BIT;
    }
    else if (keySize == 32U)
    {
        aesKeySize = DL_AES_KEY_SIZE_256_BIT;
    }
    else
    {
        LOG_ASSERT(false, "Invalid key size: %d (must be 16 or 32)", keySize);
        return;
    }

    memset(&config, 0, sizeof(config));
    config.mode              = DL_AES_MODE_ECB;
    config.direction         = DL_AES_DIR_ENCRYPT;
    config.lowerCryptoLength = APP_AES_BLOCK_SIZE_BYTES;
    config.upperCryptoLength = 0U;

    status = DL_AES_setKey(AES, key, aesKeySize);
    LOG_ASSERT(status == DL_AES_STATUS_SUCCESS, "Failed to set AES key for subkey generation");

    DL_AES_initECB(AES, &config);

    timeout = APP_AES_TIMEOUT_ITERATIONS;
    while (!DL_AES_isInputReady(AES))
    {
        timeout--;
        LOG_ASSERT(timeout > 0U, "Timeout waiting for AES input ready during subkey generation");
    }

    status = DL_AES_loadInputData(AES, (uint8_t *)App_Aes_ZeroBlock);
    LOG_ASSERT(status == DL_AES_STATUS_SUCCESS, "Failed to load zero block for subkey generation");

    timeout = APP_AES_TIMEOUT_ITERATIONS;
    while (!DL_AES_isOutputReady(AES))
    {
        timeout--;
        LOG_ASSERT(timeout > 0U, "Timeout waiting for AES output ready during subkey generation");
    }

    status = DL_AES_readOutputData(AES, L);
    LOG_ASSERT(status == DL_AES_STATUS_SUCCESS, "Failed to read L value for subkey generation");

    if ((L[0] & 0x80U) == 0U)
    {
        App_Aes_LeftShift128(L, k1);
    }
    else
    {
        App_Aes_LeftShift128(L, k1);
        App_Aes_Xor128(k1, App_Aes_Rb);
    }

    if ((k1[0] & 0x80U) == 0U)
    {
        App_Aes_LeftShift128(k1, k2);
    }
    else
    {
        App_Aes_LeftShift128(k1, k2);
        App_Aes_Xor128(k2, App_Aes_Rb);
    }
}

void App_Aes_CMAC_GenerateTag_Polling(const uint8_t *key, uint32_t keySize, const uint8_t *k1, const uint8_t *k2,
                                      const uint8_t *message, uint32_t messageLen, uint8_t *mac)
{
    DL_AES_Config   config;
    DL_AES_STATUS   status;
    uint32_t        numBlocks;
    uint32_t        remainingBytes;
    uint32_t        i;
    uint32_t        timeout;
    DL_AES_KEY_SIZE aesKeySize;

    aesKeySize = (keySize == 16U) ? DL_AES_KEY_SIZE_128_BIT : DL_AES_KEY_SIZE_256_BIT;

    memset(&config, 0, sizeof(config));
    config.mode              = DL_AES_MODE_CMAC;
    config.direction         = DL_AES_DIR_ENCRYPT; /* CMAC always uses encrypt direction */
    config.k1                = (uint8_t *)k1;
    config.k2                = (uint8_t *)k2;
    config.lowerCryptoLength = messageLen;
    config.upperCryptoLength = 0U;

    status = DL_AES_setKey(AES, key, aesKeySize);
    LOG_ASSERT(status == DL_AES_STATUS_SUCCESS, "Failed to set AES key");

    DL_AES_initCMAC(AES, &config);

    /* Calculate number of complete blocks and remaining bytes */
    numBlocks      = messageLen / APP_AES_BLOCK_SIZE_BYTES;
    remainingBytes = messageLen % APP_AES_BLOCK_SIZE_BYTES;

    for (i = 0U; i < numBlocks; i++)
    {
        const uint8_t *blockPtr = &message[i * APP_AES_BLOCK_SIZE_BYTES];

        timeout = APP_AES_TIMEOUT_ITERATIONS;
        while (!DL_AES_isInputReady(AES))
        {
            timeout--;
            LOG_ASSERT(timeout > 0U, "Timeout waiting for AES input ready on block %d", i);
        }

        status = DL_AES_loadInputData(AES, (uint8_t *)blockPtr);
        LOG_ASSERT(status == DL_AES_STATUS_SUCCESS, "Failed to load input data for block %d", i);
    }

    /* Handle final block with padding if message is not block-aligned OR zero-length */
    if ((remainingBytes > 0U) || (messageLen == 0U))
    {
        memset(finalBlock, 0, APP_AES_BLOCK_SIZE_BYTES);
        if (remainingBytes > 0U)
        {
            memcpy(finalBlock, &message[numBlocks * APP_AES_BLOCK_SIZE_BYTES], remainingBytes);
        }
        finalBlock[remainingBytes] = 0x80U; /* CMAC padding bit */

        timeout = APP_AES_TIMEOUT_ITERATIONS;
        while (!DL_AES_isInputReady(AES))
        {
            timeout--;
            LOG_ASSERT(timeout > 0U, "Timeout waiting for AES input ready for final padded block");
        }

        status = DL_AES_loadInputData(AES, finalBlock);
        LOG_ASSERT(status == DL_AES_STATUS_SUCCESS, "Failed to load final padded block");
    }

    timeout = APP_AES_TIMEOUT_ITERATIONS;
    while (!DL_AES_isSavedOutputContextReady(AES))
    {
        timeout--;
        LOG_ASSERT(timeout > 0U, "Timeout waiting for CMAC TAG ready");
    }

    status = DL_AES_readTAG(AES, mac);
    LOG_ASSERT(status == DL_AES_STATUS_SUCCESS, "Failed to read CMAC TAG");
}

void App_Aes_CMAC_GenerateTag_DMA(const uint8_t *key, uint32_t keySize, const uint8_t *k1, const uint8_t *k2,
                                  const uint8_t *message, uint32_t messageLen, uint8_t *mac)
{
    DL_AES_Config   config;
    DL_AES_STATUS   status;
    uint32_t        numBlocks;
    uint32_t        remainingBytes;
    uint32_t        timeout;
    DL_AES_KEY_SIZE aesKeySize;

    aesKeySize = (keySize == 16U) ? DL_AES_KEY_SIZE_128_BIT : DL_AES_KEY_SIZE_256_BIT;

    memset(&config, 0, sizeof(config));
    config.mode              = DL_AES_MODE_CMAC;
    config.direction         = DL_AES_DIR_ENCRYPT; /* CMAC always uses encrypt direction */
    config.k1                = (uint8_t *)k1;
    config.k2                = (uint8_t *)k2;
    config.lowerCryptoLength = messageLen;
    config.upperCryptoLength = 0U;

    status = DL_AES_setKey(AES, key, aesKeySize);
    LOG_ASSERT(status == DL_AES_STATUS_SUCCESS, "Failed to set AES key");

    DL_AES_initCMAC(AES, &config);

    /* Calculate number of complete blocks and remaining bytes */
    numBlocks      = messageLen / APP_AES_BLOCK_SIZE_BYTES;
    remainingBytes = messageLen % APP_AES_BLOCK_SIZE_BYTES;

    if (numBlocks > 0U)
    {
        App_Aes_RunDmaTransfer(message, numBlocks);
    }

    /*
     * Handle final block with padding if message is not block-aligned OR zero-length
     * Handling the last padded block using polling
     */
    if ((remainingBytes > 0U) || (messageLen == 0U))
    {
        memset(finalBlock, 0, APP_AES_BLOCK_SIZE_BYTES);
        if (remainingBytes > 0U)
        {
            memcpy(finalBlock, &message[numBlocks * APP_AES_BLOCK_SIZE_BYTES], remainingBytes);
        }
        finalBlock[remainingBytes] = 0x80U; /* CMAC padding bit */

        timeout = APP_AES_TIMEOUT_ITERATIONS;
        while (!DL_AES_isInputReady(AES))
        {
            timeout--;
            LOG_ASSERT(timeout > 0U, "Timeout waiting for AES input ready for final padded block");
        }

        status = DL_AES_loadInputData(AES, finalBlock);
        LOG_ASSERT(status == DL_AES_STATUS_SUCCESS, "Failed to load final padded block");
    }

    timeout = APP_AES_TIMEOUT_ITERATIONS;
    while (!DL_AES_isSavedOutputContextReady(AES))
    {
        timeout--;
        LOG_ASSERT(timeout > 0U, "Timeout waiting for CMAC TAG ready");
    }

    status = DL_AES_readTAG(AES, mac);
    LOG_ASSERT(status == DL_AES_STATUS_SUCCESS, "Failed to read CMAC TAG");
}

void App_Aes_VerifyMAC(const uint8_t *expected, const uint8_t *actual, const char *mode)
{
    bool     passed = true;
    uint32_t i;

    for (i = 0U; i < APP_AES_BLOCK_SIZE_BYTES; i++)
    {
        if (expected[i] != actual[i])
        {
            LOG("ERROR: MAC mismatch at byte %d: expected 0x%02x, got 0x%02x\n", i, expected[i], actual[i]);
            passed = false;
            break;
        }
    }

    if (passed)
    {
        LOG("\nExample PASS - MAC verification with %s successful!\n", mode);
    }
    else
    {
        LOG_ASSERT(false, "Example FAIL - MAC verification with %s failed", mode);
    }
}

void App_Aes_DeInit(void)
{
    DL_AES_reset(AES);
}

/* ========================================================================== */
/*                 Helper Functions                                           */
/* ========================================================================== */

static void App_Aes_RunDmaTransfer(const uint8_t *srcPtr, uint8_t numBlocks)
{
    uint32_t timeout;

    DL_AES_enableDMAOperation(AES);

    DL_DMA_configTransfer(APP_DMA_CH_TX_DMA_INST, APP_DMA_CH_TX_CHANNEL_ID, DL_DMA_SINGLE_TRANSFER_MODE,
                          DL_DMA_NORMAL_MODE, DL_DMA_WIDTH_LONG_LONG, DL_DMA_WIDTH_LONG_LONG, DL_DMA_ADDR_INCREMENT,
                          DL_DMA_ADDR_UNCHANGED);
    DL_DMA_setSrcAddr(APP_DMA_CH_TX_DMA_INST, APP_DMA_CH_TX_CHANNEL_ID, (uint32_t)srcPtr);
    DL_DMA_setDestAddr(APP_DMA_CH_TX_DMA_INST, APP_DMA_CH_TX_CHANNEL_ID, (uint32_t)DL_AES_getDATAINAddr(AES));
    DL_DMA_setTransferSize(APP_DMA_CH_TX_DMA_INST, APP_DMA_CH_TX_CHANNEL_ID, numBlocks);
    DL_DMA_setTrigger(APP_DMA_CH_TX_DMA_INST, APP_DMA_CH_TX_CHANNEL_ID, DL_DMA_TRIGGER_SOURCE_AES_INT_EVENT1,
                      DL_DMA_TRIGGER_TYPE_EXTERNAL);

    DL_DMA_clearInterruptStatus(APP_DMA_CH_TX_DMA_INST, APP_DMA_CH_TX_CHANNEL_INTERRUPT_MASK);

    DL_DMA_enableChannel(APP_DMA_CH_TX_DMA_INST, APP_DMA_CH_TX_CHANNEL_ID);

    DL_AES_enableDMAInputTriggerEvent(AES);

    /*
     * Poll the raw interrupt status register for the TX channel's transfer-complete bit
     */
    timeout = 0U;
    while ((DL_DMA_getRawInterruptStatus(APP_DMA_CH_TX_DMA_INST, APP_DMA_CH_TX_CHANNEL_INTERRUPT_MASK) == 0U) &&
           (timeout < APP_AES_DMA_TIMEOUT_COUNT))
    {
        timeout++;
    }
    LOG_ASSERT(timeout < APP_AES_DMA_TIMEOUT_COUNT, "DMA TX transfer timeout (timeout=%d)", timeout);

    DL_AES_disableDMAInputTriggerEvent(AES);

    DL_DMA_disableChannel(APP_DMA_CH_TX_DMA_INST, APP_DMA_CH_TX_CHANNEL_ID);

    DL_AES_disableDMAOperation(AES);
}

static void App_Aes_LeftShift128(const uint8_t *input, uint8_t *output)
{
    uint32_t i;
    uint8_t  overflow = 0U;

    for (i = APP_AES_BLOCK_SIZE_BYTES; i > 0U; i--)
    {
        uint32_t idx = i - 1U;
        output[idx]  = (input[idx] << 1U) | overflow;
        overflow     = (input[idx] & 0x80U) ? 1U : 0U;
    }
}

static void App_Aes_Xor128(uint8_t *inout, const uint8_t *b)
{
    uint32_t i;

    for (i = 0U; i < APP_AES_BLOCK_SIZE_BYTES; i++)
    {
        inout[i] ^= b[i];
    }
}
