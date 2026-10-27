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

#ifndef AES_GCM_COMMON_H_
#define AES_GCM_COMMON_H_

#include <stdint.h>

/* SDK includes */
#include "device.h"
#include "log.h"
/* Syscfg includes */
#include "ti_sdk_dl_config.h"

/* ========================================================================== */
/*                 Common Definitions and Macros                              */
/* ========================================================================== */

#define APP_GCM_KEY_SIZE_BYTES      (32U)
#define APP_GCM_MAX_BLOCK_COUNT     (64U)
#define APP_GCM_BLOCK_SIZE_BYTES    (16U)
#define APP_GCM_TAG_SIZE_BYTES      (16U)
#define APP_GCM_TAG_SIZE_WORDS      (4U)
#define APP_GCM_HASH_KEY_WORDS      (4U)
#define APP_GCM_IV_96BIT_SIZE_BYTES (12U)

#define APP_GCM_AES_INST      (AES)
#define APP_DMA_TIMEOUT_COUNT (1000000U)

/* ========================================================================== */
/*                 Public Types                                               */
/* ========================================================================== */

typedef struct
{
    const uint32_t *keyAlignedPtr;
    /*! GHASH hash key H = AES_K(0^128) (4 words, 32-bit aligned).
     *  Required for GCM_LOAD_HASH_KEY and GCM_FORCE_ZERO modes.
     *  Set to NULL when using GCM_AUTONOMOUS mode. */
    const uint32_t *hashKeyAlignedPtr;
    /*! Pointer to the IV/nonce buffer (32-bit aligned).
     *  For 96-bit IVs the caller must append the counter word 0x01000000
     *  to form a 128-bit value before passing it here.
     *  For non-96-bit IVs this field holds the derived Y0 value (128-bit). */
    uint32_t       *ivAlignedPtr;
    /*! GCM mode: one of DL_AES_MODE_GCM_AUTONOMOUS,
     *  DL_AES_MODE_GCM_LOAD_HASH_KEY, or DL_AES_MODE_GCM_FORCE_ZERO */
    DL_AES_MODE     gcmMode;
    /*! Encrypt or decrypt direction */
    DL_AES_DIR      direction;
    /*! Length of the AAD in bytes (0 if no AAD) */
    uint32_t        aadLenBytes;
    /*! Length of the plaintext/ciphertext payload in bytes (0 for auth-only) */
    uint32_t        dataLenBytes;
} App_Gcm_Context;

/* ========================================================================== */
/*                 Public Function Prototypes                                 */
/* ========================================================================== */

/**
 * \brief Initialize device and AES peripheral.
 *
 * Must be called once before any test case.
 */
void App_Gcm_Init(void);

/**
 * \brief Load key and configure the AES engine for a GCM operation.
 *
 * Loads the 256-bit key, optional hash key, and calls DL_AES_initGCM().
 * After this call the engine is ready to receive AAD (if any) followed
 * by payload data.
 *
 * \param[in] ctxPtr  Pointer to a fully populated App_Gcm_Context.
 */
void App_Gcm_SetupEngine(const App_Gcm_Context *ctxPtr);

/**
 * \brief Feed all AAD blocks into the AES engine using polling.
 *
 * Pads the last block with zeros if aadLenBytes is not a multiple of 16.
 * No output is produced by the engine during the AAD phase.
 *
 * \param[in] aadPtr      Pointer to the AAD byte array.
 * \param[in] aadLenBytes Actual length of the AAD in bytes.
 */
void App_Gcm_FeedAad(const uint8_t *aadPtr, uint32_t aadLenBytes);

/**
 * \brief Process all payload blocks (encrypt or decrypt) using polling.
 *
 * Feeds input blocks one at a time and reads the corresponding output.
 * Pads the last block with zeros if dataLenBytes is not a multiple of 16.
 *
 * \param[in]  inputPtr      Pointer to plaintext (encrypt) or ciphertext (decrypt).
 * \param[out] outputPtr     Pointer to output buffer (must be >= dataLenBytes bytes).
 * \param[in]  dataLenBytes  Actual payload length in bytes.
 */
void App_Gcm_ProcessDataPolling(const uint8_t *inputPtr, uint8_t *outputPtr, uint32_t dataLenBytes);

/**
 * \brief Process all payload blocks (encrypt or decrypt) using DMA for full blocks.
 *
 * Full 16-byte blocks are transferred via DMA (TX: memory→AES, RX: AES→memory).
 * Any partial final block is handled by polling with zero-padding
 *
 * \pre  App_Gcm_SetupEngine() and App_Gcm_FeedAad() must have been called first.
 * \pre  inputPtr must be 16-byte aligned (required by DL_DMA_WIDTH_LONG_LONG).
 *
 * \param[in]  inputPtr      Pointer to plaintext (encrypt) or ciphertext (decrypt).
 *                           Must be 16-byte aligned.
 * \param[out] outputPtr     Pointer to output buffer (must be >= dataLenBytes bytes).
 * \param[in]  dataLenBytes  Actual payload length in bytes.
 */
void App_Gcm_ProcessDataDma(const uint8_t *inputPtr, uint8_t *outputPtr, uint32_t dataLenBytes);

/**
 * \brief Wait for the saved-output-context ready flag and read the 128-bit TAG.
 *
 * Must be called after App_Gcm_ProcessDataPolling() (or after App_Gcm_FeedAad() for
 * authentication-only operations).
 *
 * \param[out] tagAlignedPtr  Pointer to a uint32_t[4] buffer that receives the tag.
 */
void App_Gcm_ReadTag(uint32_t *tagAlignedPtr);

/**
 * \brief Compare actual output bytes against expected bytes and log the result.
 *
 * \param[in] expectedPtr  Pointer to expected data.
 * \param[in] actualPtr    Pointer to actual output data.
 * \param[in] lenBytes     Number of bytes to compare.
 * \param[in] testName     Human-readable test case name (for log messages).
 * \param[in] opName       Operation name, e.g. "Encryption" or "Decryption".
 */
void App_Gcm_VerifyData(const uint8_t *expectedPtr, const uint8_t *actualPtr, uint32_t lenBytes, const char *testName,
                        const char *opName);

/**
 * \brief Compare actual 128-bit authentication tag against expected tag.
 *
 * \param[in] expectedTagPtr  Pointer to expected tag (uint32_t[4]).
 * \param[in] actualTagPtr    Pointer to actual tag (uint32_t[4]).
 * \param[in] testName        Human-readable test case name (for log messages).
 */
void App_Gcm_VerifyTag(const uint32_t *expectedTagPtr, const uint32_t *actualTagPtr, const char *testName);

/**
 * \brief Derive the GCM initial counter block Y0 for a non-96-bit IV.
 *
 * Per NIST SP 800-38D Section 7.1, when len(IV) != 96 bits, Y0 is computed
 * as GHASH_H(IV || 0^(s+64) || len64(IV)) where s is the padding needed to
 * make the IV a multiple of 128 bits.
 *
 * This function performs that computation using the AES engine in
 * DL_AES_MODE_GCM_GHASH_ONLY mode (direction = Decrypt).
 *
 * \param[in]  keyAlignedPtr   Pointer to the 256-bit AES key (uint32_t[8]).
 * \param[in]  hashKeyAlignedPtr Pointer to H = AES_K(0^128) (uint32_t[4]).
 * \param[in]  ivPtr           Pointer to the raw IV byte array.
 * \param[in]  ivLenBytes      Length of the raw IV in bytes.
 * \param[out] j0AlignedPtr    Output buffer for Y0 (uint32_t[4], 128-bit).
 */
void App_Gcm_DeriveY0FromIv(const uint32_t *keyAlignedPtr, const uint32_t *hashKeyAlignedPtr, const uint8_t *ivPtr,
                            uint32_t ivLenBytes, uint32_t *j0AlignedPtr);

/**
 * \brief Reset and power-down the AES peripheral.
 *
 * Must be called once after all test cases complete.
 */
void App_Gcm_DeInit(void);

/**
 * \brief Calculate the GCM Hash Key H = E_K(0^128) using ECB mode.
 *
 * This function computes the hash key internally using ECB encryption of a
 * zero block, eliminating the need to pre-compute H externally.
 *
 * \param[in] keyAlignedPtr Pointer to the AES key (256-bit, 16-byte aligned)
 * \param[out] hashKeyAlignedPtr Pointer to store the calculated H value (16-byte aligned)
 */
void App_Gcm_CalculateHashKey(const uint32_t *keyAlignedPtr, uint32_t *hashKeyAlignedPtr);

/* ========================================================================== */
/*                 Test Case Function Prototypes                              */
/* ========================================================================== */

/**
 * \brief Test Case 1: AES-256 GCM with AAD and plaintext data.
 *
 * 96-bit IV, 20-byte AAD, 60-byte plaintext.
 * Performs encryption, verifies ciphertext and tag, then decrypts and
 * verifies recovered plaintext.
 */
void App_Gcm_AuthEnc(void);

/**
 * \brief Test Case 2: AES-256 GCM with AAD only (no plaintext data).
 *
 * 96-bit IV, 20-byte AAD, 0-byte plaintext (authentication-only).
 * Verifies that the correct authentication tag is produced.
 */
void App_Gcm_Auth(void);

/**
 * \brief Test Case 3: AES-256 GCM with a non-96-bit IV.
 *
 * 480-bit IV, 20-byte AAD, 60-byte plaintext.
 * Derives Y0 via a GHASH-only pre-pass, then performs the main GCM operation.
 */
void App_Gcm_UnalignedIv(void);

/**
 * \brief Test Case 4: AES-256 GCM with an all-zero IV and no AAD.
 *
 * 96-bit all-zero IV, 0-byte AAD, 16-byte plaintext.
 * Verifies ciphertext and tag, then decrypts and verifies plaintext.
 */
void App_Gcm_ZeroIv(void);

#endif /* AES_GCM_COMMON_H_ */
