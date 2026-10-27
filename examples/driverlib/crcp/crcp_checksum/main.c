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
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS BE
 * LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 * SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
 * INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
 * CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
 * ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF
 * THE POSSIBILITY OF SUCH DAMAGE.
 */

#include "device.h"
#include "log.h"
#include "ti_sdk_dl_config.h"
#include <dl_crcp.h>

/* ========================================================================== */
/*                 Static Variables                                           */
/* ========================================================================== */

__attribute__((aligned(16))) static const uint8_t App_Crcp_InputData[] = {0x31, 0x32, 0x33, 0x34, 0x35,
                                                                          0x36, 0x37, 0x38, 0x39};

#define APP_CRCP_DATALEN_BYTES (9U)

#define APP_CRCP_X16_25_VALUE     (0x31C3U)
#define APP_CRCP_X16_ANSI_VALUE   (0xFEE8U)
#define APP_CRCP_X16_BISYNC_VALUE (0xBB3DU)
#define APP_CRCP_X32_IEEE_VALUE   (0x0376E6E7U)

#define APP_CRCP_CALCULATE_32_BIT (1U)
#define APP_CRCP_CALCULATE_16_BIT (0U)

/* ========================================================================== */
/*                Private Function Declarations                               */
/* ========================================================================== */

static void     App_Crcp_Init(void);
static uint32_t App_Crcp_CalculateCRC(CRCP_Regs *crcpPtr, const uint8_t *dataPtr, uint32_t lenBytes, uint32_t is32Bit);
static uint16_t App_Crcp_GetCRC16_X25(const uint8_t *dataPtr, uint32_t lenBytes);
static uint16_t App_Crcp_GetCRC16_ANSI(const uint8_t *dataPtr, uint32_t lenBytes);
static uint16_t App_Crcp_GetCRC16_Bisync(const uint8_t *dataPtr, uint32_t lenBytes);
static uint32_t App_Crcp_GetCRC32_IEEE(const uint8_t *dataPtr, uint32_t lenBytes);
static int32_t  App_Crcp_RunPollingDemo(void);
static void     App_Crcp_DeInit(void);

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

int main(void)
{
    int32_t status;

    App_Crcp_Init();

    status = App_Crcp_RunPollingDemo();

    App_Crcp_DeInit();

    if (status == 0)
    {
        LOG("Example PASS\n");
    }
    else
    {
        LOG("Example FAIL\n");
    }

    return 0;
}

/* ========================================================================== */
/*                 Private Functions                                          */
/* ========================================================================== */

static void App_Crcp_Init(void)
{
    Device_Init();
    SYSCFG_DL_init();
}

static uint32_t App_Crcp_CalculateCRC(CRCP_Regs *crcpPtr, const uint8_t *dataPtr, uint32_t lenBytes, uint32_t is32Bit)
{
    uint32_t dataIndex;
    uint32_t result;

    for (dataIndex = 0U; dataIndex < lenBytes; dataIndex++)
    {
        DL_CRCP_feedData8(crcpPtr, dataPtr[dataIndex]);
    }

    if (is32Bit == APP_CRCP_CALCULATE_32_BIT)
    {
        result = DL_CRCP_getResult32(crcpPtr);
    }
    else
    {
        result = (uint32_t)DL_CRCP_getResult16(crcpPtr);
    }

    return result;
}

static uint16_t App_Crcp_GetCRC16_X25(const uint8_t *dataPtr, uint32_t lenBytes)
{
    uint16_t result;

    DL_CRCP_init(CRC, DL_CRCP_POLYNOMIAL_SIZE_16, DL_CRCP_BIT_NOT_REVERSED, DL_CRCP_INPUT_ENDIANESS_LITTLE_ENDIAN,
                 DL_CRCP_OUTPUT_BYTESWAP_DISABLED);
    DL_CRCP_setPolynomial(CRC, DL_CRCP_CRCPOLY_POLYNOMIAL_16_CCIT_ZERO);
    DL_CRCP_setSeed16(CRC, (uint16_t)DL_CRCP_CRCSEED_SEED_16_CCIT_ZERO);

    result = (uint16_t)App_Crcp_CalculateCRC(CRC, dataPtr, lenBytes, APP_CRCP_CALCULATE_16_BIT);

    return result;
}

static uint16_t App_Crcp_GetCRC16_ANSI(const uint8_t *dataPtr, uint32_t lenBytes)
{
    uint16_t result;

    DL_CRCP_init(CRC, DL_CRCP_POLYNOMIAL_SIZE_16, DL_CRCP_BIT_NOT_REVERSED, DL_CRCP_INPUT_ENDIANESS_LITTLE_ENDIAN,
                 DL_CRCP_OUTPUT_BYTESWAP_DISABLED);
    DL_CRCP_setPolynomial(CRC, DL_CRCP_CRCPOLY_POLYNOMIAL_16_BUYPASS);
    DL_CRCP_setSeed16(CRC, (uint16_t)DL_CRCP_CRCSEED_SEED_16_BUYPASS);

    result = (uint16_t)App_Crcp_CalculateCRC(CRC, dataPtr, lenBytes, APP_CRCP_CALCULATE_16_BIT);

    return result;
}

static uint16_t App_Crcp_GetCRC16_Bisync(const uint8_t *dataPtr, uint32_t lenBytes)
{
    uint16_t result;

    DL_CRCP_init(CRC, DL_CRCP_POLYNOMIAL_SIZE_16, DL_CRCP_BIT_REVERSED, DL_CRCP_INPUT_ENDIANESS_LITTLE_ENDIAN,
                 DL_CRCP_OUTPUT_BYTESWAP_DISABLED);
    DL_CRCP_setPolynomial(CRC, DL_CRCP_CRCPOLY_POLYNOMIAL_16_BUYPASS);
    DL_CRCP_setSeed16(CRC, (uint16_t)DL_CRCP_CRCSEED_SEED_16_BUYPASS);

    result = (uint16_t)App_Crcp_CalculateCRC(CRC, dataPtr, lenBytes, APP_CRCP_CALCULATE_16_BIT);

    return result;
}

static uint32_t App_Crcp_GetCRC32_IEEE(const uint8_t *dataPtr, uint32_t lenBytes)
{
    uint32_t result;

    DL_CRCP_init(CRC, DL_CRCP_POLYNOMIAL_SIZE_32, DL_CRCP_BIT_NOT_REVERSED, DL_CRCP_INPUT_ENDIANESS_LITTLE_ENDIAN,
                 DL_CRCP_OUTPUT_BYTESWAP_DISABLED);
    DL_CRCP_setPolynomial(CRC, DL_CRCP_CRCPOLY_POLYNOMIAL_32_MPEG2);
    DL_CRCP_setSeed32(CRC, DL_CRCP_CRCSEED_SEED_32_MPEG2);

    result = App_Crcp_CalculateCRC(CRC, dataPtr, lenBytes, APP_CRCP_CALCULATE_32_BIT);

    return result;
}

static int32_t App_Crcp_RunPollingDemo(void)
{
    uint16_t crc16X25Result;
    uint16_t crc16AnsiResult;
    uint16_t crc16BisyncResult;
    uint32_t crc32IeeeResult;
    int32_t  status = 0;

    /* Calculate CRC */
    crc16X25Result = App_Crcp_GetCRC16_X25(App_Crcp_InputData, APP_CRCP_DATALEN_BYTES);
    LOG("CRC-16/X.25:        0x%04X\n", crc16X25Result);
    if (crc16X25Result != APP_CRCP_X16_25_VALUE)
    {
        LOG("CRC-16/X.25 verification failed: expected 0x%04X, got 0x%04X\n", APP_CRCP_X16_25_VALUE, crc16X25Result);
        status = -1;
    }

    crc16AnsiResult = App_Crcp_GetCRC16_ANSI(App_Crcp_InputData, APP_CRCP_DATALEN_BYTES);
    LOG("CRC-16-ANSI:        0x%04X\n", crc16AnsiResult);
    if (crc16AnsiResult != APP_CRCP_X16_ANSI_VALUE)
    {
        LOG("CRC-16-ANSI verification failed: expected 0x%04X, got 0x%04X\n", APP_CRCP_X16_ANSI_VALUE, crc16AnsiResult);
        status = -1;
    }

    crc16BisyncResult = App_Crcp_GetCRC16_Bisync(App_Crcp_InputData, APP_CRCP_DATALEN_BYTES);
    LOG("CRC-16 Bisync:      0x%04X\n", crc16BisyncResult);
    if (crc16BisyncResult != APP_CRCP_X16_BISYNC_VALUE)
    {
        LOG("CRC-16 Bisync verification failed: expected 0x%04X, got 0x%04X\n", APP_CRCP_X16_BISYNC_VALUE,
            crc16BisyncResult);
        status = -1;
    }

    crc32IeeeResult = App_Crcp_GetCRC32_IEEE(App_Crcp_InputData, APP_CRCP_DATALEN_BYTES);
    LOG("CRC32-IEEE/MPEG2:   0x%08X\n", crc32IeeeResult);
    if (crc32IeeeResult != APP_CRCP_X32_IEEE_VALUE)
    {
        LOG("CRC32-IEEE/MPEG2 verification failed: expected 0x%08X, got 0x%08X\n", APP_CRCP_X32_IEEE_VALUE,
            crc32IeeeResult);
        status = -1;
    }

    return status;
}

static void App_Crcp_DeInit(void)
{
    DL_CRCP_disablePower(CRC);
}
