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

#ifndef AES_COMMON_POLLING_H_
#define AES_COMMON_POLLING_H_

#include <stdint.h>
#include "dl_aes.h"

/* ========================================================================== */
/*                 Common AES Definitions                                     */
/* ========================================================================== */

#define APP_AES_KEY_SIZE_BYTES     (32U)
#define APP_AES_BLOCK_SIZE_BYTES   (16U)
#define APP_AES_IV_SIZE_BYTES      (16U)
#define APP_AES_NUM_BLOCKS         (4U)
#define APP_AES_TOTAL_SIZE_BYTES   (APP_AES_BLOCK_SIZE_BYTES * APP_AES_NUM_BLOCKS)
#define APP_AES_TIMEOUT_ITERATIONS (100000U)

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
 * \brief Process multiple AES blocks using polling mode
 *
 * \param[in] keyPtr Pointer to encryption key
 * \param[in] keySize Key size (128, 192, or 256 bits)
 * \param[in] mode AES mode (ECB, CBC, CTR, CFB, OFB)
 * \param[in] ivPtr Pointer to initialization vector (NULL for ECB mode)
 * \param[in] direction Encryption or decryption direction
 * \param[in] inputPtr Pointer to input data
 * \param[out] outputPtr Pointer to output buffer
 * \param[in] numBlocks Number of 16-byte blocks to process
 */
void App_Aes_ProcessBlocksPolling(const uint8_t *keyPtr, DL_AES_KEY_SIZE keySize, DL_AES_MODE mode, uint8_t *ivPtr,
                                  DL_AES_DIR direction, uint8_t *inputPtr, uint8_t *outputPtr, uint32_t numBlocks);

/**
 * \brief Verify AES operation results
 *
 * \param[in] expectedPtr Pointer to expected data
 * \param[in] actualPtr Pointer to actual output data
 * \param[in] size Size of data to compare in bytes
 * \param[in] modeName Name of AES mode (for logging)
 * \param[in] operationName Operation name (for logging)
 */
void App_Aes_VerifyResults(const uint8_t *expectedPtr, const uint8_t *actualPtr, uint32_t size, const char *modeName,
                           const char *operationName);

/* ========================================================================== */
/*                 Mode-Specific Test Functions                              */
/* ========================================================================== */

/**
 * \brief Test AES-256 ECB mode encryption and decryption
 */
void App_Aes_TestECB(void);

/**
 * \brief Test AES-256 CBC mode encryption and decryption
 */
void App_Aes_TestCBC(void);

/**
 * \brief Test AES-256 CTR mode encryption and decryption
 */
void App_Aes_TestCTR(void);

/**
 * \brief Test AES-256 CFB mode encryption and decryption
 */
void App_Aes_TestCFB(void);

/**
 * \brief Test AES-256 OFB mode encryption and decryption
 */
void App_Aes_TestOFB(void);

#endif /* AES_COMMON_POLLING_H_ */
