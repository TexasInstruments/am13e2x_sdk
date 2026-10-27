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
/*                 AES-256 CBC Test Vectors (NIST SP 800-38A F.2.5)          */
/* ========================================================================== */

static uint8_t App_Aes_CBC_Key[APP_AES_KEY_SIZE_BYTES] __attribute__((aligned(16))) = {
    0x31, 0x59, 0x00, 0x14, 0x04, 0xb8, 0x56, 0x27, 0xb9, 0xb4, 0xbb, 0x4b, 0xcd, 0xfd, 0x9f, 0x42,
    0xe0, 0xc7, 0x20, 0x8a, 0xa3, 0xef, 0xfc, 0x0a, 0xca, 0xf3, 0x64, 0xec, 0xa8, 0xbb, 0x06, 0x2c};

static uint8_t App_Aes_CBC_IV[APP_AES_IV_SIZE_BYTES] __attribute__((aligned(16))) = {
    0x56, 0x95, 0x40, 0xc1, 0x55, 0xa4, 0xd1, 0xec, 0xf0, 0x90, 0x51, 0x00, 0xbd, 0x76, 0xd1, 0x95};

static uint8_t App_Aes_CBC_Plaintext[APP_AES_TOTAL_SIZE_BYTES] __attribute__((aligned(16))) = {
    0x2a, 0x45, 0x72, 0x7e, 0x60, 0xfd, 0x03, 0x77, 0x20, 0xe4, 0xb1, 0x52, 0xae, 0x9c, 0xe0, 0x55,
    0x7d, 0xf9, 0xbb, 0xc4, 0xa2, 0xfc, 0xdb, 0xa4, 0xd7, 0x61, 0x12, 0x07, 0x2f, 0x76, 0x0b, 0x6a,
    0x06, 0x69, 0xe8, 0xad, 0x52, 0x1c, 0x3b, 0x9c, 0x8b, 0xc3, 0x86, 0x7e, 0x93, 0xd3, 0x6b, 0xdd,
    0xfb, 0x94, 0x63, 0xb3, 0x25, 0x0d, 0x95, 0x12, 0xf3, 0xc5, 0x9a, 0x9c, 0x9a, 0x8e, 0x3a, 0xa6};

static uint8_t App_Aes_CBC_Ciphertext[APP_AES_TOTAL_SIZE_BYTES] __attribute__((aligned(16))) = {0};

static uint8_t App_Aes_CBC_DecryptedPlaintext[APP_AES_TOTAL_SIZE_BYTES] __attribute__((aligned(16))) = {0};

static const uint8_t App_Aes_CBC_GoldenData[APP_AES_TOTAL_SIZE_BYTES] = {
    0x76, 0x4c, 0xae, 0x30, 0x87, 0x4b, 0xf6, 0x1e, 0xd5, 0x8c, 0x17, 0x16, 0x78, 0xdf, 0xf2, 0x60,
    0x26, 0xa6, 0x90, 0x42, 0x3f, 0x56, 0xfc, 0x46, 0xe1, 0xec, 0x46, 0xe6, 0xd4, 0x39, 0x6e, 0x60,
    0x63, 0x7a, 0x3b, 0x07, 0x29, 0x01, 0x4a, 0x22, 0xbf, 0x46, 0x89, 0x82, 0x6c, 0x87, 0xc0, 0x2e,
    0xf4, 0x79, 0x00, 0xff, 0x36, 0x88, 0x89, 0x57, 0x6b, 0x14, 0xc1, 0x97, 0xa1, 0xb0, 0xed, 0xbb};

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

void App_Aes_TestCBC(void)
{
    LOG("\n--- Testing AES-256-CBC ---\n");

    App_Aes_Init();

    /* Encrypt all blocks using polling mode */
    App_Aes_ProcessBlocksPolling(&App_Aes_CBC_Key[0], DL_AES_KEY_SIZE_256_BIT, DL_AES_MODE_CBC, &App_Aes_CBC_IV[0],
                                 DL_AES_DIR_ENCRYPT, App_Aes_CBC_Plaintext, App_Aes_CBC_Ciphertext, APP_AES_NUM_BLOCKS);

    App_Aes_VerifyResults(App_Aes_CBC_GoldenData, App_Aes_CBC_Ciphertext, APP_AES_TOTAL_SIZE_BYTES, "CBC-256",
                          "Encryption");

    /* Decrypt all blocks using polling mode */
    App_Aes_ProcessBlocksPolling(&App_Aes_CBC_Key[0], DL_AES_KEY_SIZE_256_BIT, DL_AES_MODE_CBC, &App_Aes_CBC_IV[0],
                                 DL_AES_DIR_DECRYPT, App_Aes_CBC_Ciphertext, App_Aes_CBC_DecryptedPlaintext,
                                 APP_AES_NUM_BLOCKS);

    App_Aes_VerifyResults(App_Aes_CBC_Plaintext, App_Aes_CBC_DecryptedPlaintext, APP_AES_TOTAL_SIZE_BYTES, "CBC-256",
                          "Decryption");

    App_Aes_DeInit();
}

/* ========================================================================== */
/*                 Test/Debug/Other Sections                                  */
/* ========================================================================== */
