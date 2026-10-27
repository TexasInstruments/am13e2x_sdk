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
/*                 Test Vectors (NIST CCM DVPT256 Count=216)                 */
/* ========================================================================== */

/* NIST AES-256 CCM Test Vector: Count = 216
 * Source: DVPT256.rsp (Variable Payload Test)
 * Configuration: Alen=32, Plen=24, Nlen=13, Tlen=4 (4-byte TAG)
 */
uint8_t gAes256Key[APP_AES_KEY_SIZE_BYTES] __attribute__((aligned(16))) = {
    0x70u, 0x53u, 0x34u, 0xe3u, 0x0fu, 0x53u, 0xddu, 0x2fu, 0x92u, 0xd1u, 0x90u, 0xd2u, 0xc1u, 0x43u, 0x7cu, 0x87u,
    0x72u, 0xf9u, 0x40u, 0xc5u, 0x5au, 0xa3u, 0x5eu, 0x56u, 0x22u, 0x14u, 0xedu, 0x45u, 0xbdu, 0x45u, 0x8fu, 0xfeu};

uint8_t gCcmNonce[APP_AES_NONCE_SIZE_BYTES] __attribute__((aligned(16))) = {
    0x3eu, 0x0fu, 0xe3u, 0x42u, 0x7eu, 0xedu, 0xa8u, 0x0fu, 0x02u, 0xddu, 0xa4u, 0xfeu, 0xd5u};

uint8_t gAad[APP_AAD_SIZE_BYTES] __attribute__((aligned(16))) = {
    0xaeu, 0x0du, 0x1cu, 0x9cu, 0x83u, 0x4du, 0x60u, 0xffu, 0x0eu, 0xcfu, 0xb3u, 0xc0u, 0xd7u, 0x8cu, 0x72u, 0xddu,
    0xb7u, 0x89u, 0xe5u, 0x8au, 0xdfu, 0xc1u, 0x66u, 0xc8u, 0x1du, 0x5fu, 0xc6u, 0x39u, 0x5bu, 0x31u, 0xecu, 0x33u};

uint8_t gPlaintext[APP_PAYLOAD_SIZE_BYTES]
    __attribute__((aligned(16))) = {0x38u, 0x33u, 0x3cu, 0xe7u, 0x81u, 0x10u, 0xbfu, 0x53u, 0xa2u, 0xc2u, 0xabu, 0xc7u,
                                    0xdbu, 0x99u, 0xe1u, 0x33u, 0xadu, 0x21u, 0x8cu, 0xa4u, 0x3fu, 0xf7u, 0xa7u, 0xbcu};

uint8_t gGoldenCiphertext[APP_PAYLOAD_SIZE_BYTES]
    __attribute__((aligned(16))) = {0xd8u, 0x8fu, 0x8fu, 0xcdu, 0x77u, 0x21u, 0x25u, 0x21u, 0x2cu, 0xe0u, 0x9cu, 0x2au,
                                    0x6eu, 0x5bu, 0x56u, 0x93u, 0xddu, 0x35u, 0x07u, 0x3fu, 0x99u, 0x20u, 0x04u, 0xf0u};

const uint8_t gGoldenTag[APP_AES_TAG_SIZE_BYTES] __attribute__((aligned(16))) = {0xd1u, 0x8fu, 0xc8u, 0x89u};

/* ========================================================================== */
/*                 Test Buffers                                               */
/* ========================================================================== */

uint8_t gCiphertextOutput[APP_PAYLOAD_SIZE_BYTES] __attribute__((aligned(16)));
uint8_t gPlaintextOutput[APP_PAYLOAD_SIZE_BYTES] __attribute__((aligned(16)));
uint8_t gEncryptionTag[16] __attribute__((aligned(16))); /* readTAG always reads 16 bytes */
uint8_t gDecryptionTag[16] __attribute__((aligned(16))); /* readTAG always reads 16 bytes */

/* ========================================================================== */
/*                 Main Function                                              */
/* ========================================================================== */

int main(void)
{
    App_Aes_Init();

    App_Aes_CCM_EncDec_Polling(gAes256Key, gCcmNonce, gAad, gPlaintext, gGoldenCiphertext, gGoldenTag,
                               gCiphertextOutput, gPlaintextOutput, gEncryptionTag, gDecryptionTag);

    App_Aes_CCM_EncDec_DMA(gAes256Key, gCcmNonce, gAad, gPlaintext, gGoldenCiphertext, gGoldenTag, gCiphertextOutput,
                           gPlaintextOutput, gEncryptionTag, gDecryptionTag);

    App_Aes_DeInit();

    return 0;
}
