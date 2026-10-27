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

#ifndef AES_COMMON_DMA_H_
#define AES_COMMON_DMA_H_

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
#define APP_AES_IV_SIZE_BYTES    (16U)
#define APP_AES_NUM_BLOCKS       (4U)
#define APP_AES_TOTAL_SIZE_BYTES (APP_AES_BLOCK_SIZE_BYTES * APP_AES_NUM_BLOCKS)

/* Timeout for DMA transfer completion (in loop iterations) */
#define APP_DMA_TIMEOUT_COUNT (1000000U)

#define APP_AES_INST (AES)

/* ========================================================================== */
/*                 Common Function Prototypes                                 */
/* ========================================================================== */

/**
 * @brief Initialize AES and DMA peripherals
 */
void App_Aes_Init(void);

/**
 * @brief Deinitialize AES peripheral
 */
void App_Aes_DeInit(void);

/**
 * @brief Process AES blocks using DMA
 *
 * @param mode AES mode (ECB, CBC, CFB, CTR)
 * @param direction Encryption or decryption direction
 * @param keyPtr Pointer to AES key (32 bytes for AES-256)
 * @param ivPtr Pointer to IV (16 bytes, NULL for ECB mode)
 * @param inputPtr Pointer to input data (plaintext or ciphertext)
 * @param outputPtr Pointer to output buffer
 */
void App_Aes_ProcessBlocksDMA(DL_AES_MODE mode, DL_AES_DIR direction, const uint8_t *keyPtr, const uint8_t *ivPtr,
                              const uint8_t *inputPtr, uint8_t *outputPtr);

/**
 * @brief Verify AES operation results
 *
 * @param expectedPtr Pointer to expected data
 * @param actualPtr Pointer to actual output data
 * @param modeName Name of AES mode (for logging)
 * @param operationName Operation name (Encryption/Decryption)
 */
void App_Aes_VerifyResults(const uint8_t *expectedPtr, const uint8_t *actualPtr, const char *modeName,
                           const char *operationName);

/* ========================================================================== */
/*                 Mode-Specific Function Prototypes                          */
/* ========================================================================== */

/**
 * @brief Test AES-256 ECB mode encryption and decryption
 */
void App_Aes_TestEcbMode(void);

/**
 * @brief Test AES-256 CBC mode encryption and decryption
 */
void App_Aes_TestCbcMode(void);

/**
 * @brief Test AES-256 CFB mode encryption and decryption
 */
void App_Aes_TestCfbMode(void);

/**
 * @brief Test AES-256 CTR mode encryption and decryption
 */
void App_Aes_TestCtrMode(void);

/**
 * @brief Test AES-256 OFB mode encryption and decryption
 */
void App_Aes_TestOfbMode(void);

#endif /* AES_COMMON_DMA_H_ */
