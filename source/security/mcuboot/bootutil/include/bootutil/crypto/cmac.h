/*
 * SPDX-License-Identifier: Apache-2.0
 *
 * Copyright (c) 2025
 *
 * Thin abstraction for AES-CMAC-128 computation.
 * This module provides a consistent API for computing AES-CMAC-128 over image
 * data.
 *
 * Backend implementation: To be added based on available crypto library
 */

#ifndef BOOTUTIL_CRYPTO_CMAC_H
#define BOOTUTIL_CRYPTO_CMAC_H

#include "mcuboot_config/mcuboot_config.h"
#include <stddef.h>
#include <stdint.h>

/* Universal defines for CMAC */

#define CMAC_SIZE              16  /* AES-CMAC always produces 128-bit (16-byte) tag */
#define CMAC_BLOCK_SIZE_BYTES  16U /* AES-CMAC block size is always 128-bit (16-byte) */
#define CMAC128_KEY_SIZE_BYTES 16U

#if defined(MCUBOOT_USE_PSA_CRYPTO) || defined(MCUBOOT_USE_MBED_TLS)
#define MCUBOOT_USE_PSA_OR_MBED_TLS
#endif /* MCUBOOT_USE_PSA_CRYPTO || MCUBOOT_USE_MBED_TLS */

#if (defined(MCUBOOT_USE_PSA_OR_MBED_TLS) + defined(MCUBOOT_USE_TINYCRYPT) + defined(MCUBOOT_USE_CC310)) == 1
/* One crypto backend has been: either CC310/MBED_TLS/TINYCRYPT/PSA_CRYPTO */
#else
/* No Crypto backend has been defined, use driverlib as backend */
#include "dl_aes.h"

/* Internal context for driverlib CMAC */
typedef struct
{
    uint8_t      key[CMAC128_KEY_SIZE_BYTES] __attribute__((aligned(16)));
    uint8_t      k1[CMAC_BLOCK_SIZE_BYTES] __attribute__((aligned(16)));
    uint8_t      k2[CMAC_BLOCK_SIZE_BYTES] __attribute__((aligned(16)));
    uint8_t      partial[CMAC_BLOCK_SIZE_BYTES] __attribute__((aligned(16)));
    uint32_t     partial_len;
    unsigned int key_size;
    int          initialized;
    int          hw_started; /* Hardware CMAC operation started */
} bootutil_cmac_context;
#endif

/**
 * \defgroup BOOTUTIL_CMAC CMAC APIs
 * \brief AES-CMAC-128 computation APIs
 * @{
 */

/**
 * \brief Initialize CMAC context with key
 *
 * \param[inout] ctx CMAC context
 * \param[in] key AES key (16 or 32 bytes)
 * \param[in] key_size Key size in bytes (16 for AES-128, 32 for AES-256)
 *
 * \return 0 on success, -1 on error
 */
int bootutil_cmac_init(bootutil_cmac_context *ctx, const uint8_t *key, unsigned int key_size);

/**
 * \brief Update CMAC with data
 *
 * \param[inout] ctx CMAC context
 * \param[in] data Data to authenticate
 * \param[in] data_length Length of data in bytes
 *
 * \return 0 on success, -1 on error
 */
int bootutil_cmac_update(bootutil_cmac_context *ctx, const void *data, unsigned int data_length);

/**
 * \brief Finalize CMAC and get the tag
 *
 * \param[inout] ctx CMAC context
 * \param[out] tag Output buffer for CMAC tag (must be at least CMAC_SIZE bytes)
 * \param[in] taglen Expected tag length (must be CMAC_SIZE = 16)
 *
 * \return 0 on success, -1 on error
 */
int bootutil_cmac_finish(bootutil_cmac_context *ctx, uint8_t *tag, unsigned int taglen);

/** @} */

#endif /* BOOTUTIL_CRYPTO_CMAC_H */
