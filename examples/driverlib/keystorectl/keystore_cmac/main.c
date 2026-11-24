/*
 * Copyright (c) 2026, Texas Instruments Incorporated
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
/*                 AES-256-CMAC Test Data (NIST SP 800-38B D.2)              */
/* ========================================================================== */

static uint8_t App_Aes_K1[APP_AES_BLOCK_SIZE_BYTES] __attribute__((aligned(16)));
static uint8_t App_Aes_K2[APP_AES_BLOCK_SIZE_BYTES] __attribute__((aligned(16)));

static const uint8_t App_Aes_Message[APP_AES_MESSAGE_SIZE_BYTES] __attribute__((aligned(16))) = {
    0x6bU, 0xc1U, 0xbeU, 0xe2U, 0x2eU, 0x40U, 0x9fU, 0x96U, 0xe9U, 0x3dU, 0x7eU, 0x11U, 0x73U, 0x93U, 0x17U, 0x2aU,
    0xaeU, 0x2dU, 0x8aU, 0x57U, 0x1eU, 0x03U, 0xacU, 0x9cU, 0x9eU, 0xb7U, 0x6fU, 0xacU, 0x45U, 0xafU, 0x8eU, 0x51U,
    0x30U, 0xc8U, 0x1cU, 0x46U, 0xa3U, 0x5cU, 0xe4U, 0x11U, 0xe5U, 0xfbU, 0xc1U, 0x19U, 0x1aU, 0x0aU, 0x52U, 0xefU,
    0xf6U, 0x9fU, 0x24U, 0x45U, 0xdfU, 0x4fU, 0x9bU, 0x17U, 0xadU, 0x2bU, 0x41U, 0x7bU, 0xe6U, 0x6cU, 0x37U, 0x10U};

static const uint8_t App_Aes_ExpectedMac[APP_AES_BLOCK_SIZE_BYTES] = {
    0xe1U, 0x99U, 0x21U, 0x90U, 0x54U, 0x9fU, 0x6eU, 0xd5U, 0x69U, 0x6aU, 0x2cU, 0x05U, 0x6cU, 0x31U, 0x54U, 0x10U};

static uint8_t App_Aes_Mac_Polling[APP_AES_BLOCK_SIZE_BYTES] __attribute__((aligned(16))) = {0};

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

int main(void)
{
    App_Aes_Init();

    if (DL_SYSCTL_isINITDONEIssued())
    {
        App_Aes_GenerateCmacSubkeys(App_Aes_K1, App_Aes_K2);

        App_Aes_CMAC_GenerateTag_Polling(App_Aes_K1, App_Aes_K2, App_Aes_Message, APP_AES_MESSAGE_SIZE_BYTES,
                                         App_Aes_Mac_Polling);

        App_Aes_VerifyMAC(App_Aes_ExpectedMac, App_Aes_Mac_Polling, "Polling");
    }

    App_Aes_DeInit();

    return 0;
}
