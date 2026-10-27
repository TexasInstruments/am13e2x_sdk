/*
 * SPDX-License-Identifier: Apache-2.0
 *
 * Copyright (c) 2025
 *
 * Image MAC (Message Authentication Code) computation
 * Computes AES-CMAC-128 over image data using driverlib AES accelerator
 */

#include <flash_map_backend/flash_map_backend.h>
#include <inttypes.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "bootutil/bootutil_log.h"
#include "mcuboot_config/mcuboot_config.h"

#ifdef MCUBOOT_CMAC_128

#include "bootutil/crypto/cmac.h"
#include "bootutil/image.h"
#include "bootutil_priv.h"

/* Undefine conflicting ASSERT macro from driverlib AES driver */
#ifdef ASSERT
#undef ASSERT
#endif

/* ========================================================================
 * Forward declarations for driverlib backend
 * ======================================================================== */

#if !defined(MCUBOOT_USE_PSA_OR_MBED_TLS) && !defined(MCUBOOT_USE_TINYCRYPT) && !defined(MCUBOOT_USE_CC310)

static int driverlib_cmac_init(bootutil_cmac_context *ctx, uint8_t *key, unsigned int key_size);
static int driverlib_cmac_update(bootutil_cmac_context *ctx, const void *data, unsigned int data_length);
static int driverlib_cmac_finish(bootutil_cmac_context *ctx, uint8_t *tag, unsigned int taglen);

#endif

/* ========================================================================
 * Public CMAC API implementations
 * ======================================================================== */

int bootutil_cmac_init(bootutil_cmac_context *ctx, const uint8_t *key, unsigned int key_size)
{
    int rc = 0;

    if (ctx == NULL || key == NULL)
    {
        return -1;
    }

    memset(ctx, 0, sizeof(bootutil_cmac_context));

#if !defined(MCUBOOT_USE_PSA_OR_MBED_TLS) && !defined(MCUBOOT_USE_TINYCRYPT) && !defined(MCUBOOT_USE_CC310)
    rc = driverlib_cmac_init(ctx, (uint8_t *)key, (uint8_t)key_size);
#endif

    return rc;
}

int bootutil_cmac_update(bootutil_cmac_context *ctx, const void *data, unsigned int data_length)
{
    int rc = 0;

    if (ctx == NULL || data == NULL)
    {
        return -1;
    }

#if !defined(MCUBOOT_USE_PSA_OR_MBED_TLS) && !defined(MCUBOOT_USE_TINYCRYPT) && !defined(MCUBOOT_USE_CC310)
    rc = driverlib_cmac_update(ctx, data, data_length);
#endif

    return rc;
}

int bootutil_cmac_finish(bootutil_cmac_context *ctx, uint8_t *tag, unsigned int taglen)
{
    int rc = 0;

    if (ctx == NULL || tag == NULL)
    {
        return -1;
    }

#if !defined(MCUBOOT_USE_PSA_OR_MBED_TLS) && !defined(MCUBOOT_USE_TINYCRYPT) && !defined(MCUBOOT_USE_CC310)
    rc = driverlib_cmac_finish(ctx, tag, taglen);
#endif

    return rc;
}

/* ========================================================================
 * Image CMAC computation
 * ======================================================================== */

/*
 * Compute AES-CMAC-128 over the image
 * MAC is computed over: image header + image body + protected TLVs
 */
int bootutil_img_cmac(struct boot_loader_state *state, struct image_header *hdr, const struct flash_area *fap,
                      uint8_t *tmp_buf, uint32_t tmp_buf_sz, uint8_t *mac_result)
{
    bootutil_cmac_context cmac_ctx;
    uint32_t              size;
    uint32_t              off;
    uint32_t              blk_sz;
    int                   rc;
    const uint8_t         cmac_key[MCUBOOT_CMAC_KEY_SIZE] = MCUBOOT_CMAC_KEY;

    (void)state;

    /* Initialize CMAC */
    rc = bootutil_cmac_init(&cmac_ctx, cmac_key, MCUBOOT_CMAC_KEY_SIZE);
    if (rc != 0)
    {
        return -1;
    }

    /* Calculate total size: header + image + protected TLVs */
    size = hdr->ih_hdr_size + hdr->ih_img_size + hdr->ih_protect_tlv_size;
    rc   = bootutil_cmac_update(&cmac_ctx, tmp_buf, size);
    if (rc != 0)
    {
        return -1;
    }

    /* Read image data in chunks and update CMAC */
    for (off = 0; off < size; off += blk_sz)
    {
        blk_sz = size - off;
        if (blk_sz > tmp_buf_sz)
        {
            blk_sz = tmp_buf_sz;
        }

        /* Read chunk from flash */
        rc = flash_area_read(fap, off, tmp_buf, blk_sz);
        if (rc != 0)
        {
            return -1;
        }

        /* Update CMAC with chunk (breaks into 16-byte blocks internally) */
        rc = bootutil_cmac_update(&cmac_ctx, tmp_buf, blk_sz);
        if (rc != 0)
        {
            return -1;
        }
    }

    /* Finalize and get MAC tag */
    rc = bootutil_cmac_finish(&cmac_ctx, mac_result, CMAC_SIZE);

    if (rc != 0)
    {
        return -1;
    }

    return 0;
}

/* ========================================================================
 * Driverlib CMAC backend implementations
 * (Only compiled when no other crypto backend is defined)
 * ======================================================================== */

#if !defined(MCUBOOT_USE_PSA_OR_MBED_TLS) && !defined(MCUBOOT_USE_TINYCRYPT) && !defined(MCUBOOT_USE_CC310)

static void cmac_left_shift_128(const uint8_t *input, uint8_t *output)
{
    uint32_t i;
    uint8_t  overflow = 0U;

    for (i = CMAC_BLOCK_SIZE_BYTES; i > 0U; i--)
    {
        uint32_t idx = i - 1U;
        output[idx]  = (input[idx] << 1U) | overflow;
        overflow     = (input[idx] & 0x80U) ? 1U : 0U;
    }
}

static void cmac_xor_128(uint8_t *inout, const uint8_t *b)
{
    uint32_t i;

    for (i = 0U; i < CMAC_BLOCK_SIZE_BYTES; i++)
    {
        inout[i] ^= b[i];
    }
}

int driverlib_cmac_init(bootutil_cmac_context *ctx, uint8_t *key, unsigned int key_size)
{
    DL_AES_Config   config;
    DL_AES_STATUS   status;
    uint32_t        l_value[CMAC_BLOCK_SIZE_BYTES / sizeof(uint32_t)];
    DL_AES_KEY_SIZE aes_key_size;
    const uint32_t  cmac_rb[CMAC_BLOCK_SIZE_BYTES / sizeof(uint32_t)]         = {0x00000000U, 0x00000000U, 0x00000000U,
                                                                                 0x87000000U};
    const uint32_t  cmac_zero_block[CMAC_BLOCK_SIZE_BYTES / sizeof(uint32_t)] = {0x00000000U, 0x00000000U, 0x00000000U,
                                                                                 0x00000000U};

    if (ctx == NULL || key == NULL)
    {
        return -1;
    }

    DL_AES_reset(AES);
    DL_AES_enablePower(AES);
    memcpy(ctx->key, key, CMAC128_KEY_SIZE_BYTES);
    ctx->key_size = key_size;

    if (ctx->key_size == 16U)
    {
        aes_key_size = DL_AES_KEY_SIZE_128_BIT;
    }
    else if (ctx->key_size == 32U)
    {
        aes_key_size = DL_AES_KEY_SIZE_256_BIT;
    }
    else
    {
        return -1;
    }

    memset(&config, 0, sizeof(config));
    config.mode              = DL_AES_MODE_ECB;
    config.direction         = DL_AES_DIR_ENCRYPT;
    config.lowerCryptoLength = CMAC_BLOCK_SIZE_BYTES;
    config.upperCryptoLength = 0U;

    status = DL_AES_setKey(AES, (const uint8_t *)ctx->key, aes_key_size);
    if (status != DL_AES_STATUS_SUCCESS)
    {
        return -1;
    }

    DL_AES_initECB(AES, &config);

    /* Wait for input ready */
    uint32_t timeout = 100000U;
    while (!DL_AES_isInputReady(AES) && timeout > 0U)
    {
        timeout--;
    }
    if (timeout == 0U)
    {
        return -1;
    }

    status = DL_AES_loadInputData(AES, (uint8_t *)cmac_zero_block);
    if (status != DL_AES_STATUS_SUCCESS)
    {
        return -1;
    }

    /* Wait for output ready */
    timeout = 100000U;
    while (!DL_AES_isOutputReady(AES) && timeout > 0U)
    {
        timeout--;
    }
    if (timeout == 0U)
    {
        return -1;
    }

    status = DL_AES_readOutputData(AES, (uint8_t *)l_value);
    if (status != DL_AES_STATUS_SUCCESS)
    {
        return -1;
    }

    /* Derive K1 */
    cmac_left_shift_128((const uint8_t *)l_value, (uint8_t *)ctx->k1);
    if ((((const uint8_t *)l_value)[0] & 0x80U) != 0U)
    {
        cmac_xor_128((uint8_t *)ctx->k1, (const uint8_t *)cmac_rb);
    }

    /* Derive K2 */
    cmac_left_shift_128((const uint8_t *)ctx->k1, (uint8_t *)ctx->k2);
    if ((((const uint8_t *)ctx->k1)[0] & 0x80U) != 0U)
    {
        cmac_xor_128((uint8_t *)ctx->k2, (const uint8_t *)cmac_rb);
    }

    ctx->initialized = 1;

    return 0;
}

int driverlib_cmac_update(bootutil_cmac_context *ctx, const void *data, unsigned int data_length)
{
    DL_AES_Config   config;
    DL_AES_STATUS   status;
    DL_AES_KEY_SIZE aes_key_size;
    const uint8_t  *data_ptr;
    uint32_t        timeout;
    uint32_t        remaining = data_length;

    if (ctx == NULL || data == NULL || !ctx->initialized)
    {
        return -1;
    }

    if (!ctx->hw_started)
    {
        if (ctx->key_size == 16U)
        {
            aes_key_size = DL_AES_KEY_SIZE_128_BIT;
        }
        else if (ctx->key_size == 32U)
        {
            aes_key_size = DL_AES_KEY_SIZE_256_BIT;
        }
        else
        {
            return -1;
        }

        DL_AES_reset(AES);
        DL_AES_enablePower(AES);

        memset(&config, 0, sizeof(config));
        config.mode              = DL_AES_MODE_CMAC;
        config.direction         = DL_AES_DIR_ENCRYPT;
        config.k1                = (uint8_t *)ctx->k1;
        config.k2                = (uint8_t *)ctx->k2;
        config.lowerCryptoLength = data_length;
        config.upperCryptoLength = 0U;

        status = DL_AES_setKey(AES, (const uint8_t *)ctx->key, aes_key_size);
        if (status != DL_AES_STATUS_SUCCESS)
        {
            return -1;
        }

        DL_AES_initCMAC(AES, &config);

        ctx->hw_started = 1;
    }
    else
    {
        uint32_t temp_data_buffer[CMAC_TEM_BUFFER_SIZE / sizeof(uint32_t)];
        memcpy((uint8_t *)temp_data_buffer, data, remaining);
        data_ptr = (const uint8_t *)temp_data_buffer;
        while (remaining >= CMAC_BLOCK_SIZE_BYTES)
        {
            timeout = 100000U;
            while (!DL_AES_isInputReady(AES) && timeout > 0U)
            {
                timeout--;
            }
            if (timeout == 0U)
            {
                return -1;
            }

            status = DL_AES_loadInputData(AES, (uint8_t *)data_ptr);
            if (status != DL_AES_STATUS_SUCCESS)
            {
                return -1;
            }

            data_ptr  += CMAC_BLOCK_SIZE_BYTES;
            remaining -= CMAC_BLOCK_SIZE_BYTES;
        }

        /* Buffer any remaining partial data (less than 16 bytes) */
        if (remaining > 0)
        {
            memcpy((uint8_t *)ctx->partial + ctx->partial_len, data_ptr, remaining);
            ctx->partial_len += remaining;
        }
    }

    return 0;
}

int driverlib_cmac_finish(bootutil_cmac_context *ctx, uint8_t *tag, unsigned int taglen)
{
    uint32_t      final_block[CMAC_BLOCK_SIZE_BYTES / sizeof(uint32_t)];
    DL_AES_STATUS status;
    uint32_t      timeout;

    if (ctx == NULL || tag == NULL || taglen != CMAC_SIZE)
    {
        return -1;
    }

    if (!ctx->initialized)
    {
        memset(tag, 0, taglen);
        return -1;
    }

    memset(final_block, 0, CMAC_BLOCK_SIZE_BYTES);

    if (ctx->partial_len > 0)
    {
        memcpy((uint8_t *)final_block, (const uint8_t *)ctx->partial, ctx->partial_len);
        ((uint8_t *)final_block)[ctx->partial_len] = 0x80U;

        timeout = 100000U;
        while (!DL_AES_isInputReady(AES) && timeout > 0U)
        {
            timeout--;
        }
        if (timeout == 0U)
        {
            memset(tag, 0, taglen);
            return -1;
        }

        status = DL_AES_loadInputData(AES, (uint8_t *)final_block);
        if (status != DL_AES_STATUS_SUCCESS)
        {
            memset(tag, 0, taglen);
            return -1;
        }
    }

    /* Wait for TAG to be ready */
    timeout = 100000U;
    while (!DL_AES_isSavedOutputContextReady(AES) && timeout > 0U)
    {
        timeout--;
    }
    if (timeout == 0U)
    {
        memset(tag, 0, taglen);
        return -1;
    }

    status = DL_AES_readTAG(AES, tag);
    if (status != DL_AES_STATUS_SUCCESS)
    {
        memset(tag, 0, taglen);
        return -1;
    }

    return 0;
}

#endif /* No crypto backend defined, use driverlib */

#endif /* MCUBOOT_CMAC_128 */
