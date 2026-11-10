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

/* ========================================================================== */
/*                         Included Files                                    */
/* ========================================================================== */

#include "pdi.h"
#include "ethercat_hooks.h"
#include "ti_sdk_dl_config.h"

/* ========================================================================== */
/*                  Private Function Prototypes                              */
/* ========================================================================== */

static void     ESC_PDI_Test_initWriteBlockData(void);
static void     ESC_PDI_Test_clearReadBlockData(void);
static uint16_t ESC_PDI_Test_testBlockData(uint16_t length);
static uint16_t ESC_PDI_Test_checkPdiType(void);
static uint16_t ESC_PDI_Test_testDataWidthAccess(void);
static uint16_t ESC_PDI_Test_checkBlockEven(void);
static uint16_t ESC_PDI_Test_checkBlockOdd(void);

/* ========================================================================== */
/*                  Private Variable Declaration                             */
/* ========================================================================== */

static uint32_t ESC_writeBlockData[ESC_TEST_BLOCK_LENGTH / 4U];
static uint32_t ESC_readBlockData[ESC_TEST_BLOCK_LENGTH / 4U];

/* ========================================================================== */
/*                         Public Functions                                  */
/* ========================================================================== */

static void ESC_PDI_Test_initWriteBlockData(void)
{
    uint16_t i;

    /* Initialize write block data array */
    for (i = 0U; i < (ESC_TEST_BLOCK_LENGTH / 4U); i++)
    {
        ESC_writeBlockData[i] = 0x1234ABCDUL;
    }
}

static void ESC_PDI_Test_clearReadBlockData(void)
{
    uint16_t i;

    /* Clear read block data array */
    for (i = 0U; i < (ESC_TEST_BLOCK_LENGTH / 4U); i++)
    {
        ESC_readBlockData[i] = 0x0UL;
    }
}

static uint16_t ESC_PDI_Test_testBlockData(uint16_t length)
{
    uint16_t i;
    uint8_t *pWriteData = (uint8_t *)(&ESC_writeBlockData[0]);
    uint8_t *pReadData  = (uint8_t *)(&ESC_readBlockData[0]);

    /* Check that data written and data read match */
    for (i = 0U; i < length; i++)
    {
        if (*pWriteData != *pReadData)
        {
            return (ESC_BLOCK_TEST_FAIL);
        }

        pWriteData++;
        pReadData++;
    }

    return (ESC_BLOCK_TEST_PASS);
}

static uint16_t ESC_PDI_Test_checkPdiType(void)
{
    uint16_t retVal = ESC_PDI_TEST_SUCCESS;

    /* Check that correct PDI type (ASYNC16) is configured */
    if (DL_ESCSS_readByte(ESC_O_PDI_CONTROL) != ESC_PDI_CONTROL_ASYNC16)
    {
        retVal = ESC_PDI_TEST_FAIL_PDI_CONTROL;
    }

    return retVal;
}

static uint16_t ESC_PDI_Test_testDataWidthAccess(void)
{
    uint16_t currentAddress = 0x0U;
    uint32_t doubleWordData = 0x0UL;
    uint16_t wordData       = 0x0U;
    uint8_t  byteData       = 0x0U;
    uint16_t retVal         = ESC_PDI_TEST_SUCCESS;

    /* Perform PDI read and write tests for entire ESC PDI RAM range */
    for (currentAddress  = ESC_PDI_RAM_START_ADDRESS_OFFSET; currentAddress <= ESC_PDI_RAM_END_ADDRESS_OFFSET;
         currentAddress += 4U)
    {
        /* Read DWord and Write DWord API Tests */
        doubleWordData = DL_ESCSS_readDWord(currentAddress);
        DL_ESCSS_writeDWord(0xABCD1234UL, currentAddress);
        doubleWordData = DL_ESCSS_readDWord(currentAddress);

        if (doubleWordData != 0xABCD1234UL)
        {
            retVal = ESC_PDI_TEST_FAIL_DWORD;
            break;
        }

        /* Read Word and Write Word API Tests */
        wordData = DL_ESCSS_readWord(currentAddress);
        DL_ESCSS_writeWord(0x6789U, currentAddress);
        wordData = DL_ESCSS_readWord(currentAddress);

        if (wordData != 0x6789U)
        {
            retVal = ESC_PDI_TEST_FAIL_WORD;
            break;
        }

        /* Read Byte and Write Byte API Tests */
        byteData = DL_ESCSS_readByte(currentAddress);
        DL_ESCSS_writeByte(0xEFU, currentAddress);
        byteData = DL_ESCSS_readByte(currentAddress);

        if (byteData != 0xEFU)
        {
            retVal = ESC_PDI_TEST_FAIL_BYTE;
            break;
        }
    }

    return retVal;
}

static uint16_t ESC_PDI_Test_checkBlockEven(void)
{
    uint16_t retVal = ESC_PDI_TEST_SUCCESS;

    /* Setup for read/write block API Tests */
    ESC_PDI_Test_initWriteBlockData();

    /* Perform even length write and read block (non-ISR) API Test */
    ESC_WriteBlock((uint8_t *)(&ESC_writeBlockData[0]), ESC_PDI_RAM_START_ADDRESS_OFFSET, ESC_TEST_BLOCK_LENGTH);
    ESC_ReadBlock((uint8_t *)(&ESC_readBlockData[0]), ESC_PDI_RAM_START_ADDRESS_OFFSET, ESC_TEST_BLOCK_LENGTH);

    if (ESC_PDI_Test_testBlockData(ESC_TEST_BLOCK_LENGTH) != ESC_BLOCK_TEST_PASS)
    {
        retVal = ESC_PDI_TEST_FAIL_BLOCK;
    }

    return retVal;
}

static uint16_t ESC_PDI_Test_checkBlockOdd(void)
{
    uint16_t retVal = ESC_PDI_TEST_SUCCESS;

    ESC_PDI_Test_clearReadBlockData();

    /* Perform odd length write and read block API Test */
    ESC_WriteBlock((uint8_t *)(&ESC_writeBlockData[0]), (ESC_PDI_RAM_START_ADDRESS_OFFSET + 0x2000U),
                   (ESC_TEST_BLOCK_LENGTH - 1U));
    ESC_ReadBlock((uint8_t *)(&ESC_readBlockData[0]), (ESC_PDI_RAM_START_ADDRESS_OFFSET + 0x2000U),
                  (ESC_TEST_BLOCK_LENGTH - 1U));

    if (ESC_PDI_Test_testBlockData((ESC_TEST_BLOCK_LENGTH - 1U)) != ESC_BLOCK_TEST_PASS)
    {
        retVal = ESC_PDI_TEST_FAIL_BLOCK_ODD;
    }

    return retVal;
}

uint16_t ESC_SetupPDITestInterface(void)
{
    uint16_t retVal = ESC_PDI_TEST_SUCCESS;

    retVal = ESC_PDI_Test_checkPdiType();

    if (retVal == ESC_PDI_TEST_SUCCESS)
    {
        retVal = ESC_PDI_Test_testDataWidthAccess();
    }

    if (retVal == ESC_PDI_TEST_SUCCESS)
    {
        retVal = ESC_PDI_Test_checkBlockEven();
    }

    if (retVal == ESC_PDI_TEST_SUCCESS)
    {
        retVal = ESC_PDI_Test_checkBlockOdd();
    }

    return retVal;
}

void ESC_SignalPass(void)
{
    /* Turn on user LEDs (active low) */
    DL_GPIO_clearPins(ESC_PDI_TEST_LED_PASS_PORT, ESC_PDI_TEST_LED_PASS_PIN);
}

void ESC_SignalFail(void)
{
    /* Toggle user LEDs and delay */
    DL_GPIO_togglePins(ESC_PDI_TEST_LED_FAIL_PORT, ESC_PDI_TEST_LED_FAIL_PIN);

    DEVICE_DELAY_US((uint32_t)(500000U));
}

/* End of File */
