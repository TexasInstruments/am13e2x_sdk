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

#ifndef AES_CCM_COMMON_H_
#define AES_CCM_COMMON_H_

#include <stdint.h>

/* SDK includes */
#include "device.h"
#include "log.h"
/* Syscfg includes */
#include "ti_sdk_dl_config.h"

/* ========================================================================== */
/*                 Common Definitions and Macros                              */
/* ========================================================================== */

#define APP_AES_KEY_SIZE_BYTES   (32U)
#define APP_AES_BLOCK_SIZE_BYTES (16U)
#define APP_AES_NONCE_SIZE_BYTES (13U) /* For 2-byte counter width */
#define APP_AES_TAG_SIZE_BYTES   (4U)
#define APP_PAYLOAD_SIZE_BYTES   (24U) /* Payload size in bytes */
#define APP_AAD_SIZE_BYTES       (32U) /* Additional Authentication Data size */
#define APP_AES_TIMEOUT_COUNT    (0xFFFFFFFFU)

/* ========================================================================== */
/*                 Function Prototypes                                        */
/* ========================================================================== */

/**
 * @brief Initialize AES and DMA peripherals
 */
void App_Aes_Init(void);

/**
 * @brief Test AES-256 CCM mode encryption and decryption using polling
 *
 * @param keyPtr            Pointer to 256-bit AES key
 * @param noncePtr          Pointer to CCM nonce
 * @param aadPtr            Pointer to Additional Authentication Data
 * @param plaintextPtr      Pointer to plaintext input
 * @param goldenCipherPtr   Pointer to expected ciphertext for verification
 * @param goldenTagPtr      Pointer to expected authentication tag
 * @param cipherOutPtr      Pointer to buffer for ciphertext output
 * @param plainOutPtr       Pointer to buffer for decrypted plaintext output
 * @param encTagPtr         Pointer to buffer for encryption tag output
 * @param decTagPtr         Pointer to buffer for decryption tag output
 */
void App_Aes_CCM_EncDec_Polling(uint8_t *keyPtr, uint8_t *noncePtr, uint8_t *aadPtr, uint8_t *plaintextPtr,
                                uint8_t *goldenCipherPtr, const uint8_t *goldenTagPtr, uint8_t *cipherOutPtr,
                                uint8_t *plainOutPtr, uint8_t *encTagPtr, uint8_t *decTagPtr);

/**
 * @brief Test AES-256 CCM mode encryption and decryption using DMA
 *
 * @param keyPtr            Pointer to 256-bit AES key
 * @param noncePtr          Pointer to CCM nonce
 * @param aadPtr            Pointer to Additional Authentication Data
 * @param plaintextPtr      Pointer to plaintext input
 * @param goldenCipherPtr   Pointer to expected ciphertext for verification
 * @param goldenTagPtr      Pointer to expected authentication tag
 * @param cipherOutPtr      Pointer to buffer for ciphertext output
 * @param plainOutPtr       Pointer to buffer for decrypted plaintext output
 * @param encTagPtr         Pointer to buffer for encryption tag output
 * @param decTagPtr         Pointer to buffer for decryption tag output
 */
void App_Aes_CCM_EncDec_DMA(uint8_t *keyPtr, uint8_t *noncePtr, uint8_t *aadPtr, uint8_t *plaintextPtr,
                            uint8_t *goldenCipherPtr, const uint8_t *goldenTagPtr, uint8_t *cipherOutPtr,
                            uint8_t *plainOutPtr, uint8_t *encTagPtr, uint8_t *decTagPtr);

/**
 * @brief Deinitialize AES peripheral
 */
void App_Aes_DeInit(void);

#endif /* AES_CCM_COMMON_H_ */
