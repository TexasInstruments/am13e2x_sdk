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

#include "aes_gcm_common.h"

/* ========================================================================== */
/*                 Test Vector Data (NIST SP 800-38D TC-15, AES-256)          */
/* ========================================================================== */

static const uint32_t gAes_gcm_authEncKey[APP_GCM_KEY_SIZE_BYTES / sizeof(uint32_t)] __attribute__((aligned(4))) = {
    0x92e9fffeU, 0x1c736586U, 0x948f6a6dU, 0x08833067U, 0x92e9fffeU, 0x1c736586U, 0x948f6a6dU, 0x08833067U};

static uint32_t gAes_gcm_authEncHashKey[APP_GCM_HASH_KEY_WORDS] __attribute__((aligned(16)));

static uint32_t gAes_gcm_authEncIv[APP_GCM_BLOCK_SIZE_BYTES / sizeof(uint32_t)]
    __attribute__((aligned(4))) = {0xbebafecaU, 0xaddbcefaU, 0x88f8cadeU, 0x01000000U};

static const uint8_t gAes_gcm_authEncAad[20U]
    __attribute__((aligned(16))) = {0xfeU, 0xedU, 0xfaU, 0xceU, 0xdeU, 0xadU, 0xbeU, 0xefU, 0xfeU, 0xedU,
                                    0xfaU, 0xceU, 0xdeU, 0xadU, 0xbeU, 0xefU, 0xabU, 0xadU, 0xdaU, 0xd2U};

static const uint8_t gAes_gcm_authEncPlaintext[60U] __attribute__((aligned(16))) = {
    0xd9U, 0x31U, 0x32U, 0x25U, 0xf8U, 0x84U, 0x06U, 0xe5U, 0xa5U, 0x59U, 0x09U, 0xc5U, 0xafU, 0xf5U, 0x26U,
    0x9aU, 0x86U, 0xa7U, 0xa9U, 0x53U, 0x15U, 0x34U, 0xf7U, 0xdaU, 0x2eU, 0x4cU, 0x30U, 0x3dU, 0x8aU, 0x31U,
    0x8aU, 0x72U, 0x1cU, 0x3cU, 0x0cU, 0x95U, 0x95U, 0x68U, 0x09U, 0x53U, 0x2fU, 0xcfU, 0x0eU, 0x24U, 0x49U,
    0xa6U, 0xb5U, 0x25U, 0xb1U, 0x6aU, 0xedU, 0xf5U, 0xaaU, 0x0dU, 0xe6U, 0x57U, 0xbaU, 0x63U, 0x7bU, 0x39U};

static const uint8_t gAes_gcm_authEncExpectedCiphertext[60U] = {
    0x52U, 0x2dU, 0xc1U, 0xf0U, 0x99U, 0x56U, 0x7dU, 0x07U, 0xf4U, 0x7fU, 0x37U, 0xa3U, 0x2aU, 0x84U, 0x42U,
    0x7dU, 0x64U, 0x3aU, 0x8cU, 0xdcU, 0xbfU, 0xe5U, 0xc0U, 0xc9U, 0x75U, 0x98U, 0xa2U, 0xbdU, 0x25U, 0x55U,
    0xd1U, 0xaaU, 0x8cU, 0xb0U, 0x8eU, 0x48U, 0x59U, 0x0dU, 0xbbU, 0x3dU, 0xa7U, 0xb0U, 0x8bU, 0x10U, 0x56U,
    0x82U, 0x88U, 0x38U, 0xc5U, 0xf6U, 0x1eU, 0x63U, 0x93U, 0xbaU, 0x7aU, 0x0aU, 0xbcU, 0xc9U, 0xf6U, 0x62U};

static const uint32_t gAes_gcm_authEncExpectedTag[APP_GCM_TAG_SIZE_WORDS]
    __attribute__((aligned(4))) = {0xce6efc76U, 0x68174e0fU, 0x5388dfcdU, 0x1b552dbbU};

/* ========================================================================== */
/*                 Output Buffers                                              */
/* ========================================================================== */

static uint8_t  gAes_gcm_authEncCiphertext[64U];
static uint8_t  gAes_gcm_authEncDecryptedPlaintext[64U];
static uint32_t gAes_gcm_authEncComputedTag[APP_GCM_TAG_SIZE_WORDS] __attribute__((aligned(4)));

/* DMA output buffers — must be 16-byte aligned for DL_DMA_WIDTH_LONG_LONG */
static uint8_t  gAes_gcm_authEncDmaCiphertext[64U] __attribute__((aligned(16)));
static uint8_t  gAes_gcm_authEncDmaDecryptedPlaintext[64U] __attribute__((aligned(16)));
static uint32_t gAes_gcm_authEncDmaComputedTag[APP_GCM_TAG_SIZE_WORDS] __attribute__((aligned(4)));

/* ========================================================================== */
/*                 Public Function Implementation                              */
/* ========================================================================== */

void App_Gcm_AuthEnc(void)
{
    App_Gcm_Context ctx;

    /* Calculate the hash key H = E_K(0^128) internally */
    App_Gcm_CalculateHashKey(gAes_gcm_authEncKey, gAes_gcm_authEncHashKey);

    /* ------------------------------------------------------------------ */
    /* Pass 1: Polling — Encryption                                       */
    /* ------------------------------------------------------------------ */

    ctx.keyAlignedPtr     = gAes_gcm_authEncKey;
    ctx.hashKeyAlignedPtr = gAes_gcm_authEncHashKey;
    ctx.ivAlignedPtr      = gAes_gcm_authEncIv;
    ctx.gcmMode           = DL_AES_MODE_GCM_LOAD_HASH_KEY;
    ctx.direction         = DL_AES_DIR_ENCRYPT;
    ctx.aadLenBytes       = sizeof(gAes_gcm_authEncAad);
    ctx.dataLenBytes      = sizeof(gAes_gcm_authEncPlaintext);

    App_Gcm_SetupEngine(&ctx);

    App_Gcm_FeedAad(gAes_gcm_authEncAad, sizeof(gAes_gcm_authEncAad));

    App_Gcm_ProcessDataPolling(gAes_gcm_authEncPlaintext, gAes_gcm_authEncCiphertext,
                               sizeof(gAes_gcm_authEncPlaintext));

    App_Gcm_ReadTag(gAes_gcm_authEncComputedTag);

    App_Gcm_VerifyData(gAes_gcm_authEncExpectedCiphertext, gAes_gcm_authEncCiphertext,
                       sizeof(gAes_gcm_authEncPlaintext), "aes_gcm_auth_enc", "Polling Encryption");

    App_Gcm_VerifyTag(gAes_gcm_authEncExpectedTag, gAes_gcm_authEncComputedTag, "aes_gcm_auth_enc Polling Enc");

    App_Gcm_DeInit();

    /* ------------------------------------------------------------------ */
    /* Pass 2: Polling — Decryption                                       */
    /* ------------------------------------------------------------------ */

    ctx.direction = DL_AES_DIR_DECRYPT;

    App_Gcm_SetupEngine(&ctx);

    App_Gcm_FeedAad(gAes_gcm_authEncAad, sizeof(gAes_gcm_authEncAad));

    App_Gcm_ProcessDataPolling(gAes_gcm_authEncCiphertext, gAes_gcm_authEncDecryptedPlaintext,
                               sizeof(gAes_gcm_authEncPlaintext));

    App_Gcm_ReadTag(gAes_gcm_authEncComputedTag);

    App_Gcm_VerifyData(gAes_gcm_authEncPlaintext, gAes_gcm_authEncDecryptedPlaintext, sizeof(gAes_gcm_authEncPlaintext),
                       "aes_gcm_auth_enc", "Polling Decryption");

    App_Gcm_VerifyTag(gAes_gcm_authEncExpectedTag, gAes_gcm_authEncComputedTag, "aes_gcm_auth_enc Polling Dec");

    App_Gcm_DeInit();

    /* ------------------------------------------------------------------ */
    /* Pass 3: DMA — Encryption                                           */
    /* ------------------------------------------------------------------ */

    ctx.direction = DL_AES_DIR_ENCRYPT;

    App_Gcm_SetupEngine(&ctx);

    App_Gcm_FeedAad(gAes_gcm_authEncAad, sizeof(gAes_gcm_authEncAad));

    App_Gcm_ProcessDataDma(gAes_gcm_authEncPlaintext, gAes_gcm_authEncDmaCiphertext, sizeof(gAes_gcm_authEncPlaintext));

    App_Gcm_ReadTag(gAes_gcm_authEncDmaComputedTag);

    App_Gcm_VerifyData(gAes_gcm_authEncExpectedCiphertext, gAes_gcm_authEncDmaCiphertext,
                       sizeof(gAes_gcm_authEncPlaintext), "aes_gcm_auth_enc", "DMA Encryption");

    App_Gcm_VerifyTag(gAes_gcm_authEncExpectedTag, gAes_gcm_authEncDmaComputedTag, "aes_gcm_auth_enc DMA Enc");

    App_Gcm_DeInit();

    /* ------------------------------------------------------------------ */
    /* Pass 4: DMA — Decryption                                           */
    /* ------------------------------------------------------------------ */

    ctx.direction = DL_AES_DIR_DECRYPT;

    App_Gcm_SetupEngine(&ctx);

    App_Gcm_FeedAad(gAes_gcm_authEncAad, sizeof(gAes_gcm_authEncAad));

    App_Gcm_ProcessDataDma(gAes_gcm_authEncDmaCiphertext, gAes_gcm_authEncDmaDecryptedPlaintext,
                           sizeof(gAes_gcm_authEncPlaintext));

    App_Gcm_ReadTag(gAes_gcm_authEncDmaComputedTag);

    App_Gcm_VerifyData(gAes_gcm_authEncPlaintext, gAes_gcm_authEncDmaDecryptedPlaintext,
                       sizeof(gAes_gcm_authEncPlaintext), "aes_gcm_auth_enc", "DMA Decryption");

    App_Gcm_VerifyTag(gAes_gcm_authEncExpectedTag, gAes_gcm_authEncDmaComputedTag, "aes_gcm_auth_enc DMA Dec");

    App_Gcm_DeInit();
}
