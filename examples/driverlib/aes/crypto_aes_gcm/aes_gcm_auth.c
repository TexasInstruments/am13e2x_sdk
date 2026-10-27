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
/*   Test Vector Data (NIST CAVS 14.0 gcmEncryptExtIV256.rsp, Count=0)       */
/* ========================================================================== */

static const uint32_t gAes_gcm_authKey[APP_GCM_KEY_SIZE_BYTES / sizeof(uint32_t)] __attribute__((aligned(4))) = {
    0x0a4edc78U, 0x35d952afU, 0xea1ec0c3U, 0x008f4257U, 0x75d41fcaU, 0xa486daf5U, 0x3dd78d9cU, 0x23e2c868U};

static uint32_t gAes_gcm_authHashKey[APP_GCM_HASH_KEY_WORDS] __attribute__((aligned(16)));

static uint32_t gAes_gcm_authIv[APP_GCM_BLOCK_SIZE_BYTES / sizeof(uint32_t)]
    __attribute__((aligned(4))) = {0x2df29cd7U, 0x93c74c50U, 0x8a6cfbc3U, 0x01000000U};

static const uint8_t gAes_gcm_authAad[16U] __attribute__((aligned(16))) = {
    0xb9U, 0x6bU, 0xaaU, 0x8cU, 0x1cU, 0x75U, 0xa6U, 0x71U, 0xbfU, 0xb2U, 0xd0U, 0x8dU, 0x06U, 0xbeU, 0x5fU, 0x36U};

static const uint32_t gAes_gcm_authExpectedTag[APP_GCM_TAG_SIZE_WORDS]
    __attribute__((aligned(4))) = {0x6a485d3eU, 0x220be3a2U, 0x57b840e0U, 0x766ea023U};

/* ========================================================================== */
/*                 Output Buffers                                              */
/* ========================================================================== */

static uint32_t gAes_gcm_authComputedTag[APP_GCM_TAG_SIZE_WORDS] __attribute__((aligned(4)));

/* ========================================================================== */
/*                 Public Function Implementation                              */
/* ========================================================================== */

void App_Gcm_Auth(void)
{
    App_Gcm_Context ctx;

    /* Calculate the hash key H = E_K(0^128) internally */
    App_Gcm_CalculateHashKey(gAes_gcm_authKey, gAes_gcm_authHashKey);

    ctx.keyAlignedPtr     = gAes_gcm_authKey;
    ctx.hashKeyAlignedPtr = gAes_gcm_authHashKey;
    ctx.ivAlignedPtr      = gAes_gcm_authIv;
    ctx.gcmMode           = DL_AES_MODE_GCM_LOAD_HASH_KEY;
    ctx.direction         = DL_AES_DIR_ENCRYPT;
    ctx.aadLenBytes       = sizeof(gAes_gcm_authAad);
    ctx.dataLenBytes      = 0U;

    App_Gcm_SetupEngine(&ctx);

    /* Feed AAD — no data phase follows */
    App_Gcm_FeedAad(gAes_gcm_authAad, sizeof(gAes_gcm_authAad));

    App_Gcm_ReadTag(gAes_gcm_authComputedTag);

    App_Gcm_VerifyTag(gAes_gcm_authExpectedTag, gAes_gcm_authComputedTag, "aes_gcm_auth");

    App_Gcm_DeInit();
}
