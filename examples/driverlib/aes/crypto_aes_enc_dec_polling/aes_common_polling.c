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
#include "device.h"
#include "log.h"
#include "ti_sdk_dl_config.h"
#include <string.h>

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

void App_Aes_Init(void)
{
    /* Initialize device and syscfg (syscfg configures AES peripheral) */
    Device_Init();
    SYSCFG_DL_init();
}

void App_Aes_DeInit(void)
{
    DL_AES_reset(AES);
}

void App_Aes_ProcessBlocksPolling(const uint8_t *keyPtr, DL_AES_KEY_SIZE keySize, DL_AES_MODE mode, uint8_t *ivPtr,
                                  DL_AES_DIR direction, uint8_t *inputPtr, uint8_t *outputPtr, uint32_t numBlocks)
{
    DL_AES_STATUS status;
    uint32_t      timeout;

    DL_AES_setMode(AES, mode);

    DL_AES_setDirection(AES, direction);

    status = DL_AES_setKey(AES, keyPtr, keySize);
    LOG_ASSERT(status == DL_AES_STATUS_SUCCESS, "Key load failed");

    if (ivPtr != NULL)
    {
        status = DL_AES_loadInitializationVector(AES, ivPtr);
        LOG_ASSERT(status == DL_AES_STATUS_SUCCESS, "IV load failed");
    }

    for (uint32_t block = 0U; block < numBlocks; block++)
    {
        timeout = APP_AES_TIMEOUT_ITERATIONS;
        while (!DL_AES_isInputReady(AES))
        {
            timeout--;
            LOG_ASSERT(timeout > 0U, "Timeout waiting for AES input ready on block %d", block);
        }

        uint8_t *blockInputPtr = &inputPtr[block * APP_AES_BLOCK_SIZE_BYTES];
        status                 = DL_AES_loadInputData(AES, blockInputPtr);
        LOG_ASSERT(status == DL_AES_STATUS_SUCCESS, "Failed to load input data for block %d", block);

        timeout = APP_AES_TIMEOUT_ITERATIONS;
        while (!DL_AES_isOutputReady(AES))
        {
            timeout--;
            LOG_ASSERT(timeout > 0U, "Timeout waiting for AES output ready on block %d", block);
        }

        uint8_t *blockOutputPtr = &outputPtr[block * APP_AES_BLOCK_SIZE_BYTES];
        status                  = DL_AES_readOutputData(AES, blockOutputPtr);
        LOG_ASSERT(status == DL_AES_STATUS_SUCCESS, "Failed to read output data for block %d", block);
    }
}

void App_Aes_VerifyResults(const uint8_t *expectedPtr, const uint8_t *actualPtr, uint32_t size, const char *modeName,
                           const char *operationName)
{
    bool passed = true;

    for (uint32_t i = 0U; i < size; i++)
    {
        if (expectedPtr[i] != actualPtr[i])
        {
            LOG("ERROR: %s %s mismatch at byte %d: expected 0x%02x, got 0x%02x\n", modeName, operationName, i,
                expectedPtr[i], actualPtr[i]);
            passed = false;
            break;
        }
    }

    if (passed)
    {
        LOG("AES POLLING%s %s: Example PASS\n", modeName, operationName);
    }
    else
    {
        LOG_ASSERT(false, "AES POLLING %s %s: Example FAIL", modeName, operationName)
    }
}

/* ========================================================================== */
/*                 Test/Debug/Other Sections                                  */
/* ========================================================================== */
