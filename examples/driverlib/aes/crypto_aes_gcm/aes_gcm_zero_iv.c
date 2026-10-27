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
/*                 Test Vector Data (NIST SP 800-38D TC-13, AES-256)          */
/* ========================================================================== */

static const uint32_t gAes_gcm_zeroIvKey[APP_GCM_KEY_SIZE_BYTES / sizeof(uint32_t)] __attribute__((aligned(4))) = {
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U};

static uint32_t gAes_gcm_zeroIv_Iv[APP_GCM_BLOCK_SIZE_BYTES / sizeof(uint32_t)]
    __attribute__((aligned(4))) = {0x00000000U, 0x00000000U, 0x00000000U, 0x01000000U};

static const uint8_t gAes_gcm_zeroIvPlaintext[16U] __attribute__((aligned(16))) = {
    0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U};

static const uint8_t gAes_gcm_zeroIvExpectedCiphertext[16U] = {0xceU, 0xa7U, 0x40U, 0x3dU, 0x4dU, 0x60U, 0x6bU, 0x6eU,
                                                               0x07U, 0x4eU, 0xc5U, 0xd3U, 0xbaU, 0xf3U, 0x9dU, 0x18U};

static const uint32_t gAes_gcm_zeroIvExpectedTag[APP_GCM_TAG_SIZE_WORDS]
    __attribute__((aligned(4))) = {0xa7c8d1d0U, 0xf06b9999U, 0xb5985b26U, 0x19b98ad4U};

/* ========================================================================== */
/*                 Output Buffers                                              */
/* ========================================================================== */

/* Buffer for polling encrypted output */
static uint8_t  gAes_gcm_zeroIvCiphertext[16U];
static uint8_t  gAes_gcm_zeroIvDecryptedPlaintext[16U];
static uint32_t gAes_gcm_zeroIvComputedTag[APP_GCM_TAG_SIZE_WORDS] __attribute__((aligned(4)));

/* DMA output buffers — must be 16-byte aligned for DL_DMA_WIDTH_LONG_LONG */
static uint8_t  gAes_gcm_zeroIvDmaCiphertext[16U] __attribute__((aligned(16)));
static uint8_t  gAes_gcm_zeroIvDmaDecryptedPlaintext[16U] __attribute__((aligned(16)));
static uint32_t gAes_gcm_zeroIvDmaComputedTag[APP_GCM_TAG_SIZE_WORDS] __attribute__((aligned(4)));

/* ========================================================================== */
/*                 Public Function Implementation                              */
/* ========================================================================== */

void App_Gcm_ZeroIv(void)
{
    App_Gcm_Context ctx;

    /*
     * GCM_AUTONOMOUS mode: hardware computes H and Y0 internally.
     * hashKeyAlignedPtr is not used in this mode — set to NULL.
     * No AAD: aadLenBytes = 0.
     */
    ctx.keyAlignedPtr     = gAes_gcm_zeroIvKey;
    ctx.hashKeyAlignedPtr = NULL;
    ctx.ivAlignedPtr      = gAes_gcm_zeroIv_Iv;
    ctx.gcmMode           = DL_AES_MODE_GCM_AUTONOMOUS;
    ctx.direction         = DL_AES_DIR_ENCRYPT;
    ctx.aadLenBytes       = 0U;
    ctx.dataLenBytes      = sizeof(gAes_gcm_zeroIvPlaintext);

    /* ------------------------------------------------------------------ */
    /* Pass 1: Polling — Encryption                                       */
    /* ------------------------------------------------------------------ */

    App_Gcm_SetupEngine(&ctx);

    App_Gcm_ProcessDataPolling(gAes_gcm_zeroIvPlaintext, gAes_gcm_zeroIvCiphertext, sizeof(gAes_gcm_zeroIvPlaintext));

    App_Gcm_ReadTag(gAes_gcm_zeroIvComputedTag);

    App_Gcm_VerifyData(gAes_gcm_zeroIvExpectedCiphertext, gAes_gcm_zeroIvCiphertext, sizeof(gAes_gcm_zeroIvPlaintext),
                       "aes_gcm_zero_iv", "Polling Encryption");

    App_Gcm_VerifyTag(gAes_gcm_zeroIvExpectedTag, gAes_gcm_zeroIvComputedTag, "aes_gcm_zero_iv Polling Enc");

    App_Gcm_DeInit();

    /* ------------------------------------------------------------------ */
    /* Pass 2: Polling — Decryption                                       */
    /* ------------------------------------------------------------------ */

    ctx.direction = DL_AES_DIR_DECRYPT;

    App_Gcm_SetupEngine(&ctx);

    App_Gcm_ProcessDataPolling(gAes_gcm_zeroIvCiphertext, gAes_gcm_zeroIvDecryptedPlaintext,
                               sizeof(gAes_gcm_zeroIvPlaintext));

    App_Gcm_ReadTag(gAes_gcm_zeroIvComputedTag);

    App_Gcm_VerifyData(gAes_gcm_zeroIvPlaintext, gAes_gcm_zeroIvDecryptedPlaintext, sizeof(gAes_gcm_zeroIvPlaintext),
                       "aes_gcm_zero_iv", "Polling Decryption");

    App_Gcm_VerifyTag(gAes_gcm_zeroIvExpectedTag, gAes_gcm_zeroIvComputedTag, "aes_gcm_zero_iv Polling Dec");

    App_Gcm_DeInit();

    /* ------------------------------------------------------------------ */
    /* Pass 3: DMA — Encryption                                           */
    /* ------------------------------------------------------------------ */

    ctx.direction = DL_AES_DIR_ENCRYPT;

    App_Gcm_SetupEngine(&ctx);

    App_Gcm_ProcessDataDma(gAes_gcm_zeroIvPlaintext, gAes_gcm_zeroIvDmaCiphertext, sizeof(gAes_gcm_zeroIvPlaintext));

    App_Gcm_ReadTag(gAes_gcm_zeroIvDmaComputedTag);

    App_Gcm_VerifyData(gAes_gcm_zeroIvExpectedCiphertext, gAes_gcm_zeroIvDmaCiphertext,
                       sizeof(gAes_gcm_zeroIvPlaintext), "aes_gcm_zero_iv", "DMA Encryption");

    App_Gcm_VerifyTag(gAes_gcm_zeroIvExpectedTag, gAes_gcm_zeroIvDmaComputedTag, "aes_gcm_zero_iv DMA Enc");

    App_Gcm_DeInit();

    /* ------------------------------------------------------------------ */
    /* Pass 4: DMA — Decryption                                           */
    /* ------------------------------------------------------------------ */

    ctx.direction = DL_AES_DIR_DECRYPT;

    App_Gcm_SetupEngine(&ctx);

    App_Gcm_ProcessDataDma(gAes_gcm_zeroIvDmaCiphertext, gAes_gcm_zeroIvDmaDecryptedPlaintext,
                           sizeof(gAes_gcm_zeroIvPlaintext));

    App_Gcm_ReadTag(gAes_gcm_zeroIvDmaComputedTag);

    App_Gcm_VerifyData(gAes_gcm_zeroIvPlaintext, gAes_gcm_zeroIvDmaDecryptedPlaintext, sizeof(gAes_gcm_zeroIvPlaintext),
                       "aes_gcm_zero_iv", "DMA Decryption");

    App_Gcm_VerifyTag(gAes_gcm_zeroIvExpectedTag, gAes_gcm_zeroIvDmaComputedTag, "aes_gcm_zero_iv DMA Dec");

    App_Gcm_DeInit();
}
