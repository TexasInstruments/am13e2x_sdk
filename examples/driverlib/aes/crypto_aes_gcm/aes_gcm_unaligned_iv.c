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
/*                 Test Vector Data (NIST SP 800-38D TC-16, AES-256)          */
/* ========================================================================== */

static const uint32_t gAes_gcm_unalignedIvKey[APP_GCM_KEY_SIZE_BYTES / sizeof(uint32_t)] __attribute__((aligned(4))) = {
    0x92e9fffeU, 0x1c736586U, 0x948f6a6dU, 0x08833067U, 0x92e9fffeU, 0x1c736586U, 0x948f6a6dU, 0x08833067U};

static uint32_t gAes_gcm_unalignedIvHashKey[APP_GCM_HASH_KEY_WORDS] __attribute__((aligned(16)));

static const uint8_t gAes_gcm_unalignedRawIv[60U] __attribute__((aligned(16))) = {
    0x93U, 0x13U, 0x22U, 0x5dU, 0xf8U, 0x84U, 0x06U, 0xe5U, 0x55U, 0x90U, 0x9cU, 0x5aU, 0xffU, 0x52U, 0x69U,
    0xaaU, 0x6aU, 0x7aU, 0x95U, 0x38U, 0x53U, 0x4fU, 0x7dU, 0xa1U, 0xe4U, 0xc3U, 0x03U, 0xd2U, 0xa3U, 0x18U,
    0xa7U, 0x28U, 0xc3U, 0xc0U, 0xc9U, 0x51U, 0x56U, 0x80U, 0x95U, 0x39U, 0xfcU, 0xf0U, 0xe2U, 0x42U, 0x9aU,
    0x6bU, 0x52U, 0x54U, 0x16U, 0xaeU, 0xdbU, 0xf5U, 0xa0U, 0xdeU, 0x6aU, 0x57U, 0xa6U, 0x37U, 0xb3U, 0x9bU};

static const uint8_t gAes_gcm_unalignedIvAad[20U]
    __attribute__((aligned(16))) = {0xfeU, 0xedU, 0xfaU, 0xceU, 0xdeU, 0xadU, 0xbeU, 0xefU, 0xfeU, 0xedU,
                                    0xfaU, 0xceU, 0xdeU, 0xadU, 0xbeU, 0xefU, 0xabU, 0xadU, 0xdaU, 0xd2U};

static const uint8_t gAes_gcm_unalignedIvPlaintext[60U] __attribute__((aligned(16))) = {
    0xd9U, 0x31U, 0x32U, 0x25U, 0xf8U, 0x84U, 0x06U, 0xe5U, 0xa5U, 0x59U, 0x09U, 0xc5U, 0xafU, 0xf5U, 0x26U,
    0x9aU, 0x86U, 0xa7U, 0xa9U, 0x53U, 0x15U, 0x34U, 0xf7U, 0xdaU, 0x2eU, 0x4cU, 0x30U, 0x3dU, 0x8aU, 0x31U,
    0x8aU, 0x72U, 0x1cU, 0x3cU, 0x0cU, 0x95U, 0x95U, 0x68U, 0x09U, 0x53U, 0x2fU, 0xcfU, 0x0eU, 0x24U, 0x49U,
    0xa6U, 0xb5U, 0x25U, 0xb1U, 0x6aU, 0xedU, 0xf5U, 0xaaU, 0x0dU, 0xe6U, 0x57U, 0xbaU, 0x63U, 0x7bU, 0x39U};

static const uint8_t gAes_gcm_unalignedIvExpectedCiphertext[60U] = {
    0x5aU, 0x8dU, 0xefU, 0x2fU, 0x0cU, 0x9eU, 0x53U, 0xf1U, 0xf7U, 0x5dU, 0x78U, 0x53U, 0x65U, 0x9eU, 0x2aU,
    0x20U, 0xeeU, 0xb2U, 0xb2U, 0x2aU, 0xafU, 0xdeU, 0x64U, 0x19U, 0xa0U, 0x58U, 0xabU, 0x4fU, 0x6fU, 0x74U,
    0x6bU, 0xf4U, 0x0fU, 0xc0U, 0xc3U, 0xb7U, 0x80U, 0xf2U, 0x44U, 0x45U, 0x2dU, 0xa3U, 0xebU, 0xf1U, 0xc5U,
    0xd8U, 0x2cU, 0xdeU, 0xa2U, 0x41U, 0x89U, 0x97U, 0x20U, 0x0eU, 0xf8U, 0x2eU, 0x44U, 0xaeU, 0x7eU, 0x3fU};

static const uint32_t gAes_gcm_unalignedIvExpectedTag[APP_GCM_TAG_SIZE_WORDS]
    __attribute__((aligned(4))) = {0x66824aa4U, 0xb08e1ceeU, 0xcfd4b5c8U, 0x9af1e95aU};

/* ========================================================================== */
/*                 Output Buffers                                              */
/* ========================================================================== */

static uint32_t gAes_gcm_unalignedIvDerivedJ0[APP_GCM_BLOCK_SIZE_BYTES / sizeof(uint32_t)] __attribute__((aligned(4)));
static uint8_t  gAes_gcm_unalignedIvCiphertext[64U];
static uint8_t  gAes_gcm_unalignedIvDecryptedPlaintext[64U];
static uint32_t gAes_gcm_unalignedIvComputedTag[APP_GCM_TAG_SIZE_WORDS] __attribute__((aligned(4)));

/* DMA output buffers — must be 16-byte aligned for DL_DMA_WIDTH_LONG_LONG */
static uint8_t  gAes_gcm_unalignedIvDmaCiphertext[64U] __attribute__((aligned(16)));
static uint8_t  gAes_gcm_unalignedIvDmaDecryptedPlaintext[64U] __attribute__((aligned(16)));
static uint32_t gAes_gcm_unalignedIvDmaComputedTag[APP_GCM_TAG_SIZE_WORDS] __attribute__((aligned(4)));

/* ========================================================================== */
/*                 Public Function Implementation                              */
/* ========================================================================== */

void App_Gcm_UnalignedIv(void)
{
    App_Gcm_Context ctx;

    /* Calculate the hash key H = E_K(0^128) internally */
    App_Gcm_CalculateHashKey(gAes_gcm_unalignedIvKey, gAes_gcm_unalignedIvHashKey);

    /* ------------------------------------------------------------------ */
    /* Pass 1: Polling — Encryption                                       */
    /* ------------------------------------------------------------------ */

    App_Gcm_DeriveY0FromIv(gAes_gcm_unalignedIvKey, gAes_gcm_unalignedIvHashKey, gAes_gcm_unalignedRawIv,
                           sizeof(gAes_gcm_unalignedRawIv), gAes_gcm_unalignedIvDerivedJ0);

    ctx.keyAlignedPtr     = gAes_gcm_unalignedIvKey;
    ctx.hashKeyAlignedPtr = gAes_gcm_unalignedIvHashKey;
    ctx.ivAlignedPtr      = gAes_gcm_unalignedIvDerivedJ0;
    ctx.gcmMode           = DL_AES_MODE_GCM_LOAD_HASH_KEY;
    ctx.direction         = DL_AES_DIR_ENCRYPT;
    ctx.aadLenBytes       = sizeof(gAes_gcm_unalignedIvAad);
    ctx.dataLenBytes      = sizeof(gAes_gcm_unalignedIvPlaintext);

    App_Gcm_SetupEngine(&ctx);

    App_Gcm_FeedAad(gAes_gcm_unalignedIvAad, sizeof(gAes_gcm_unalignedIvAad));

    App_Gcm_ProcessDataPolling(gAes_gcm_unalignedIvPlaintext, gAes_gcm_unalignedIvCiphertext,
                               sizeof(gAes_gcm_unalignedIvPlaintext));

    App_Gcm_ReadTag(gAes_gcm_unalignedIvComputedTag);

    App_Gcm_VerifyData(gAes_gcm_unalignedIvExpectedCiphertext, gAes_gcm_unalignedIvCiphertext,
                       sizeof(gAes_gcm_unalignedIvPlaintext), "aes_gcm_unaligned_iv", "Polling Encryption");

    App_Gcm_VerifyTag(gAes_gcm_unalignedIvExpectedTag, gAes_gcm_unalignedIvComputedTag,
                      "aes_gcm_unaligned_iv Polling Enc");

    App_Gcm_DeInit();

    /* ------------------------------------------------------------------ */
    /* Pass 2: Polling — Decryption using Y0 as the IV                    */
    /* ------------------------------------------------------------------ */

    App_Gcm_DeriveY0FromIv(gAes_gcm_unalignedIvKey, gAes_gcm_unalignedIvHashKey, gAes_gcm_unalignedRawIv,
                           sizeof(gAes_gcm_unalignedRawIv), gAes_gcm_unalignedIvDerivedJ0);

    ctx.direction = DL_AES_DIR_DECRYPT;

    App_Gcm_SetupEngine(&ctx);

    App_Gcm_FeedAad(gAes_gcm_unalignedIvAad, sizeof(gAes_gcm_unalignedIvAad));

    App_Gcm_ProcessDataPolling(gAes_gcm_unalignedIvCiphertext, gAes_gcm_unalignedIvDecryptedPlaintext,
                               sizeof(gAes_gcm_unalignedIvPlaintext));

    App_Gcm_ReadTag(gAes_gcm_unalignedIvComputedTag);

    App_Gcm_VerifyData(gAes_gcm_unalignedIvPlaintext, gAes_gcm_unalignedIvDecryptedPlaintext,
                       sizeof(gAes_gcm_unalignedIvPlaintext), "aes_gcm_unaligned_iv", "Polling Decryption");

    App_Gcm_VerifyTag(gAes_gcm_unalignedIvExpectedTag, gAes_gcm_unalignedIvComputedTag,
                      "aes_gcm_unaligned_iv Polling Dec");

    App_Gcm_DeInit();

    /* ------------------------------------------------------------------ */
    /* Pass 3: DMA — Encryption                                           */
    /* ------------------------------------------------------------------ */

    App_Gcm_DeriveY0FromIv(gAes_gcm_unalignedIvKey, gAes_gcm_unalignedIvHashKey, gAes_gcm_unalignedRawIv,
                           sizeof(gAes_gcm_unalignedRawIv), gAes_gcm_unalignedIvDerivedJ0);

    ctx.direction = DL_AES_DIR_ENCRYPT;

    App_Gcm_SetupEngine(&ctx);

    App_Gcm_FeedAad(gAes_gcm_unalignedIvAad, sizeof(gAes_gcm_unalignedIvAad));

    App_Gcm_ProcessDataDma(gAes_gcm_unalignedIvPlaintext, gAes_gcm_unalignedIvDmaCiphertext,
                           sizeof(gAes_gcm_unalignedIvPlaintext));

    App_Gcm_ReadTag(gAes_gcm_unalignedIvDmaComputedTag);

    App_Gcm_VerifyData(gAes_gcm_unalignedIvExpectedCiphertext, gAes_gcm_unalignedIvDmaCiphertext,
                       sizeof(gAes_gcm_unalignedIvPlaintext), "aes_gcm_unaligned_iv", "DMA Encryption");

    App_Gcm_VerifyTag(gAes_gcm_unalignedIvExpectedTag, gAes_gcm_unalignedIvDmaComputedTag,
                      "aes_gcm_unaligned_iv DMA Enc");

    App_Gcm_DeInit();

    /* ------------------------------------------------------------------ */
    /* Pass 4: DMA — Decryption using Y0 as the IV                        */
    /* ------------------------------------------------------------------ */

    App_Gcm_DeriveY0FromIv(gAes_gcm_unalignedIvKey, gAes_gcm_unalignedIvHashKey, gAes_gcm_unalignedRawIv,
                           sizeof(gAes_gcm_unalignedRawIv), gAes_gcm_unalignedIvDerivedJ0);

    ctx.direction = DL_AES_DIR_DECRYPT;

    App_Gcm_SetupEngine(&ctx);

    App_Gcm_FeedAad(gAes_gcm_unalignedIvAad, sizeof(gAes_gcm_unalignedIvAad));

    App_Gcm_ProcessDataDma(gAes_gcm_unalignedIvDmaCiphertext, gAes_gcm_unalignedIvDmaDecryptedPlaintext,
                           sizeof(gAes_gcm_unalignedIvPlaintext));

    App_Gcm_ReadTag(gAes_gcm_unalignedIvDmaComputedTag);

    App_Gcm_VerifyData(gAes_gcm_unalignedIvPlaintext, gAes_gcm_unalignedIvDmaDecryptedPlaintext,
                       sizeof(gAes_gcm_unalignedIvPlaintext), "aes_gcm_unaligned_iv", "DMA Decryption");

    App_Gcm_VerifyTag(gAes_gcm_unalignedIvExpectedTag, gAes_gcm_unalignedIvDmaComputedTag,
                      "aes_gcm_unaligned_iv DMA Dec");

    App_Gcm_DeInit();
}
