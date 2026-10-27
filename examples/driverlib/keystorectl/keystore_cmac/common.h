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

#ifndef COMMON_CMAC_H_
#define COMMON_CMAC_H_

#include <stdbool.h>
#include <stdint.h>
#include <string.h>

/* SDK includes */
#include "device.h"
#include "log.h"
#include "ti_sdk_dl_config.h"

/* ========================================================================== */
/*                 Common Definitions and Macros                              */
/* ========================================================================== */

#define APP_AES_BLOCK_SIZE_BYTES   (16U)
#define APP_AES_KEY_256_SIZE_BYTES (32U)
#define APP_AES_KEY_128_SIZE_BYTES (16U)
#define APP_AES_MESSAGE_SIZE_BYTES (64U)
#define APP_AES_TIMEOUT_ITERATIONS (100000U)

/*! @brief Keystore slot 0 used for the 256-bit key */
#define APP_AES_KEYSTORE_SLOT_0 (DL_KEYSTORECTL_KEY_SLOT_0)

/* ========================================================================== */
/*                 Function Prototypes                                        */
/* ========================================================================== */

/**
 * @brief Initialize AES peripheral, then load the key into the keystore
 */
void App_Aes_Init(void);

/**
 * @brief Deinitialize AES peripheral
 */
void App_Aes_DeInit(void);

/**
 * @brief Initialize the keystore with the AES-256 key
 *
 * Configures the KEYSTORECTL for one 256-bit key and writes the key into
 * slot 0 (which occupies hardware slots 0 and 1). This must be called once
 * before any AES operation that uses the keystore.
 *
 * @note The keystore cannot be overwritten after a successful write. A full
 *       BOOTRST is required to re-initialize the keystore.
 */
void App_Aes_KeystoreInit(void);

/**
 * @brief Generate CMAC subkeys K1 and K2 per NIST SP 800-38B
 *
 * Implements the subkey generation algorithm from NIST SP 800-38B Section 6.1.
 * The key is loaded from the keystore into the AES engine via
 * DL_KEYSTORECTL_transferKey(). The algorithm encrypts an all-zero block with
 * the main key (ECB mode), then derives K1 and K2 through left-shifting and
 * conditional XOR with the Rb constant.
 *
 * @param k1 Pointer to output buffer for K1 subkey (16 bytes)
 * @param k2 Pointer to output buffer for K2 subkey (16 bytes)
 */
void App_Aes_GenerateCmacSubkeys(uint8_t *k1, uint8_t *k2);

/**
 * @brief Generate CMAC using polling mode
 *
 * Processes message blocks using CPU polling to feed data into AES engine.
 * The key is loaded from the keystore into the AES engine via
 * DL_KEYSTORECTL_transferKey().
 *
 * @param k1 Pointer to K1 subkey (16 bytes)
 * @param k2 Pointer to K2 subkey (16 bytes)
 * @param message Pointer to message data
 * @param messageLen Length of message in bytes
 * @param mac Pointer to output buffer for MAC tag (16 bytes)
 */
void App_Aes_CMAC_GenerateTag_Polling(const uint8_t *k1, const uint8_t *k2, const uint8_t *message, uint32_t messageLen,
                                      uint8_t *mac);

/**
 * @brief Verify MAC tag matches expected value
 *
 * @param expected Pointer to expected MAC tag (16 bytes)
 * @param actual Pointer to actual MAC tag (16 bytes)
 * @param mode Mode string for logging (e.g., "Polling", "DMA")
 */
void App_Aes_VerifyMAC(const uint8_t *expected, const uint8_t *actual, const char *mode);

#endif /* COMMON_CMAC_H_ */
