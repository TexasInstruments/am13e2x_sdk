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
/*                 AES-256 OFB Test Vectors (NIST SP 800-38A F.4.5)          */
/* ========================================================================== */

static uint8_t App_Aes_OFB_Key[APP_AES_KEY_SIZE_BYTES] __attribute__((aligned(16))) = {
    0x60, 0x3d, 0xeb, 0x10, 0x15, 0xca, 0x71, 0xbe, 0x2b, 0x73, 0xae, 0xf0, 0x85, 0x7d, 0x77, 0x81,
    0x1f, 0x35, 0x2c, 0x07, 0x3b, 0x61, 0x08, 0xd7, 0x2d, 0x98, 0x10, 0xa3, 0x09, 0x14, 0xdf, 0xf4};

static uint8_t App_Aes_OFB_IV[APP_AES_IV_SIZE_BYTES] __attribute__((aligned(16))) = {
    0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f};

static uint8_t App_Aes_OFB_Plaintext[APP_AES_TOTAL_SIZE_BYTES] __attribute__((aligned(16))) = {
    0x6b, 0xc1, 0xbe, 0xe2, 0x2e, 0x40, 0x9f, 0x96, 0xe9, 0x3d, 0x7e, 0x11, 0x73, 0x93, 0x17, 0x2a,
    0xae, 0x2d, 0x8a, 0x57, 0x1e, 0x03, 0xac, 0x9c, 0x9e, 0xb7, 0x6f, 0xac, 0x45, 0xaf, 0x8e, 0x51,
    0x30, 0xc8, 0x1c, 0x46, 0xa3, 0x5c, 0xe4, 0x11, 0xe5, 0xfb, 0xc1, 0x19, 0x1a, 0x0a, 0x52, 0xef,
    0xf6, 0x9f, 0x24, 0x45, 0xdf, 0x4f, 0x9b, 0x17, 0xad, 0x2b, 0x41, 0x7b, 0xe6, 0x6c, 0x37, 0x10};

static uint8_t App_Aes_OFB_Ciphertext[APP_AES_TOTAL_SIZE_BYTES] __attribute__((aligned(16))) = {0};

static uint8_t App_Aes_OFB_DecryptedPlaintext[APP_AES_TOTAL_SIZE_BYTES] __attribute__((aligned(16))) = {0};

static const uint8_t App_Aes_OFB_GoldenData[APP_AES_TOTAL_SIZE_BYTES] = {
    0xdc, 0x7e, 0x84, 0xbf, 0xda, 0x79, 0x16, 0x4b, 0x7e, 0xcd, 0x84, 0x86, 0x98, 0x5d, 0x38, 0x60,
    0x4f, 0xeb, 0xdc, 0x67, 0x40, 0xd2, 0x0b, 0x3a, 0xc8, 0x8f, 0x6a, 0xd8, 0x2a, 0x4f, 0xb0, 0x8d,
    0x71, 0xab, 0x47, 0xa0, 0x86, 0xe8, 0x6e, 0xed, 0xf3, 0x9d, 0x1c, 0x5b, 0xba, 0x97, 0xc4, 0x08,
    0x01, 0x26, 0x14, 0x1d, 0x67, 0xf3, 0x7b, 0xe8, 0x53, 0x8f, 0x5a, 0x8b, 0xe7, 0x40, 0xe4, 0x84};

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

void App_Aes_TestOFB(void)
{
    LOG("\n--- Testing AES-256-OFB ---\n");

    App_Aes_Init();

    /* Encrypt all blocks using polling mode */
    App_Aes_ProcessBlocksPolling(&App_Aes_OFB_Key[0], DL_AES_KEY_SIZE_256_BIT, DL_AES_MODE_OFB, &App_Aes_OFB_IV[0],
                                 DL_AES_DIR_ENCRYPT, App_Aes_OFB_Plaintext, App_Aes_OFB_Ciphertext, APP_AES_NUM_BLOCKS);

    App_Aes_VerifyResults(App_Aes_OFB_GoldenData, App_Aes_OFB_Ciphertext, APP_AES_TOTAL_SIZE_BYTES, "OFB-256",
                          "Encryption");

    /* Decrypt all blocks using polling mode (OFB mode uses same operation for decrypt) */
    App_Aes_ProcessBlocksPolling(&App_Aes_OFB_Key[0], DL_AES_KEY_SIZE_256_BIT, DL_AES_MODE_OFB, &App_Aes_OFB_IV[0],
                                 DL_AES_DIR_ENCRYPT, App_Aes_OFB_Ciphertext, App_Aes_OFB_DecryptedPlaintext,
                                 APP_AES_NUM_BLOCKS);

    App_Aes_VerifyResults(App_Aes_OFB_Plaintext, App_Aes_OFB_DecryptedPlaintext, APP_AES_TOTAL_SIZE_BYTES, "OFB-256",
                          "Decryption");

    App_Aes_DeInit();
}

/* ========================================================================== */
/*                 Test/Debug/Other Sections                                  */
/* ========================================================================== */
