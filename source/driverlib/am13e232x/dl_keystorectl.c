
/*
 * Copyright (c) 2024, Texas Instruments Incorporated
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

#include <dl_keystorectl.h>

static uint8_t DL_KEYSTORECTL_getWordsFromSize(DL_KEYSTORECTL_KEY_SIZE keySize);

void DL_KEYSTORECTL_loadKey(KEYSTORECTL_Regs *keystorectl, uint32_t *key, DL_KEYSTORECTL_KEY_SIZE keySize)
{
    volatile uint32_t *destPtr  = (volatile uint32_t *)&keystorectl->KEYIN;
    uint8_t            numWords = DL_KEYSTORECTL_getWordsFromSize(keySize);
    uint32_t          *pTemp    = key;
    uint8_t            i;

    for (i = 0U; i < numWords; i++)
    {
        *destPtr = *pTemp++;
    }
}

DL_KEYSTORECTL_STATUS DL_KEYSTORECTL_writeKey(KEYSTORECTL_Regs *keystorectl, DL_KEYSTORECTL_KeyWrConfig *keyWrConfig)
{
    DL_KEYSTORECTL_STATUS status;

    /* 1. Configure the key write: set size and slot in KEYWR */
    DL_Common_updateReg(&keystorectl->KEYWR, ((uint32_t)keyWrConfig->keySize), KEYSTORECTL_KEYWR_KEYSZSEL_MASK);
    DL_Common_updateReg(&keystorectl->KEYWR, ((uint32_t)keyWrConfig->keySlot), KEYSTORECTL_KEYWR_KEYSLOTSEL_MASK);

    /* 2. Confirm a valid write configuration before loading key data */
    status = DL_KEYSTORECTL_getStatus(keystorectl);

    /* 3. Write key data to the KEYIN input buffer */
    if (status == DL_KEYSTORECTL_STATUS_VALID)
    {
        DL_KEYSTORECTL_loadKey(keystorectl, keyWrConfig->key, keyWrConfig->keySize);
        status = DL_KEYSTORECTL_getStatus(keystorectl);
    }

    return status;
}

bool DL_KEYSTORECTL_validSlot(KEYSTORECTL_Regs *keystorectl, const DL_KEYSTORECTL_KeyWrConfig *keyWrConfig)
{
    uint32_t validSlot = (keyWrConfig->keySlot & DL_KEYSTORECTL_getValidKeySlots(keystorectl));

    return (validSlot == keyWrConfig->keySlot);
}

DL_KEYSTORECTL_STATUS DL_KEYSTORECTL_transferKey(KEYSTORECTL_Regs *keystorectl, DL_KEYSTORECTL_Config *config)
{
    /* Configure the read transfer: write size, crypto destination, and slot.
     * Writing keySlot to KEYRD triggers the hardware key transfer immediately.
     */
    DL_Common_updateReg(&keystorectl->KEYRD, ((uint32_t)config->keySize), KEYSTORECTL_KEYRD_KEYSZSEL_MASK);
    DL_Common_updateReg(&keystorectl->KEYRD, ((uint32_t)config->cryptoSel), KEYSTORECTL_KEYRD_CRYPTOSEL_MASK);
    DL_Common_updateReg(&keystorectl->KEYRD, ((uint32_t)config->keySlot), KEYSTORECTL_KEYRD_KEYSLOTSEL_MASK);

    return DL_KEYSTORECTL_getStatus(keystorectl);
}

static uint8_t DL_KEYSTORECTL_getWordsFromSize(DL_KEYSTORECTL_KEY_SIZE keySize)
{
    uint8_t numWords;

    switch (keySize)
    {
        case DL_KEYSTORECTL_KEY_SIZE_128_BITS:
            numWords = 4;
            break;
        case DL_KEYSTORECTL_KEY_SIZE_256_BITS:
            numWords = 8;
            break;
        default:
            numWords = 0;
            break;
    }

    return numWords;
}
