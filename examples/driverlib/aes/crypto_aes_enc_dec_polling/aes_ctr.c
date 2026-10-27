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

#include "aes_common_polling.h"
#include "log.h"
#include <string.h>

/* ========================================================================== */
/*                 AES-256 CTR Test Vectors (NIST SP 800-38A F.5.5)          */
/* ========================================================================== */

static uint8_t App_Aes_CTR_Key[APP_AES_KEY_SIZE_BYTES] __attribute__((aligned(16))) = {
    0x72, 0x88, 0x5f, 0xdb, 0x6e, 0x72, 0xd7, 0x3f, 0xeb, 0xff, 0xd0, 0xa2, 0x7c, 0xfa, 0x28, 0xf9,
    0xe2, 0xcd, 0x0f, 0x6b, 0xf1, 0xc7, 0xf7, 0x1f, 0x55, 0x86, 0x18, 0xe2, 0xb2, 0xe7, 0x20, 0xfb};

static uint8_t App_Aes_CTR_IV[APP_AES_IV_SIZE_BYTES] __attribute__((aligned(16))) = {
    0x3b, 0x1a, 0x4b, 0xf1, 0xe5, 0x5b, 0xe5, 0x69, 0xea, 0x3a, 0xf1, 0xa4, 0x00, 0x00, 0x00, 0x01};

static uint8_t App_Aes_CTR_Plaintext[APP_AES_TOTAL_SIZE_BYTES] __attribute__((aligned(16))) = {
    0x60, 0xba, 0x97, 0x4b, 0xfc, 0xcb, 0xcc, 0x8b, 0x8e, 0x6f, 0x9c, 0x33, 0x39, 0xa0, 0x78, 0xfe,
    0x3d, 0x97, 0x50, 0x0a, 0x36, 0x52, 0x5f, 0x09, 0xd4, 0x5c, 0xa6, 0x3a, 0xfd, 0x65, 0xaf, 0x87,
    0x33, 0x09, 0x42, 0xf4, 0xf8, 0x66, 0x91, 0x33, 0xd8, 0x45, 0xbd, 0x50, 0xd1, 0xcc, 0x7b, 0xfc,
    0xc1, 0x15, 0x48, 0x61, 0x6f, 0x53, 0x04, 0xa3, 0xae, 0x8f, 0xb2, 0x8d, 0xff, 0xa4, 0xd0, 0x4c};

static uint8_t App_Aes_CTR_Ciphertext[APP_AES_TOTAL_SIZE_BYTES] __attribute__((aligned(16))) = {0};

static uint8_t App_Aes_CTR_DecryptedPlaintext[APP_AES_TOTAL_SIZE_BYTES] __attribute__((aligned(16))) = {0};

static const uint8_t App_Aes_CTR_GoldenData[APP_AES_TOTAL_SIZE_BYTES] = {
    0x0d, 0xad, 0x34, 0x34, 0x6f, 0xe7, 0x62, 0x35, 0x8d, 0x02, 0xc3, 0x26, 0x60, 0x13, 0xeb, 0xbb,
    0xb9, 0x1d, 0xdd, 0x8a, 0x87, 0x18, 0x86, 0xbf, 0x47, 0x91, 0xf1, 0xd4, 0x01, 0xa6, 0xd1, 0xb2,
    0xae, 0x6f, 0x2c, 0xf4, 0x5a, 0x78, 0x92, 0x5a, 0x35, 0x98, 0x3a, 0x89, 0x0a, 0x62, 0x78, 0x47,
    0x91, 0x92, 0xc7, 0xad, 0xeb, 0x98, 0xcc, 0xc2, 0xe0, 0x1f, 0x5c, 0x6a, 0x98, 0xa0, 0x7c, 0x28};

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

void App_Aes_TestCTR(void)
{
    LOG("\n--- Testing AES-256-CTR ---\n");

    App_Aes_Init();

    /* Encrypt all blocks using polling mode */
    App_Aes_ProcessBlocksPolling(&App_Aes_CTR_Key[0], DL_AES_KEY_SIZE_256_BIT, DL_AES_MODE_CTR, &App_Aes_CTR_IV[0],
                                 DL_AES_DIR_ENCRYPT, App_Aes_CTR_Plaintext, App_Aes_CTR_Ciphertext, APP_AES_NUM_BLOCKS);

    App_Aes_VerifyResults(App_Aes_CTR_GoldenData, App_Aes_CTR_Ciphertext, APP_AES_TOTAL_SIZE_BYTES, "CTR-256",
                          "Encryption");

    /* Decrypt all blocks using polling mode (CTR mode uses same operation for decrypt) */
    App_Aes_ProcessBlocksPolling(&App_Aes_CTR_Key[0], DL_AES_KEY_SIZE_256_BIT, DL_AES_MODE_CTR, &App_Aes_CTR_IV[0],
                                 DL_AES_DIR_ENCRYPT, App_Aes_CTR_Ciphertext, App_Aes_CTR_DecryptedPlaintext,
                                 APP_AES_NUM_BLOCKS);

    App_Aes_VerifyResults(App_Aes_CTR_Plaintext, App_Aes_CTR_DecryptedPlaintext, APP_AES_TOTAL_SIZE_BYTES, "CTR-256",
                          "Decryption");

    App_Aes_DeInit();
}

/* ========================================================================== */
/*                 Test/Debug/Other Sections                                  */
/* ========================================================================== */
