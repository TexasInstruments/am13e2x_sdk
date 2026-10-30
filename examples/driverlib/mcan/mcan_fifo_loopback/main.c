/*
 *  Copyright (C) 2025 Texas Instruments Incorporated
 *
 *  Redistribution and use in source and binary forms, with or without
 *  modification, are permitted provided that the following conditions
 *  are met:
 *
 *    Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *
 *    Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the
 *    distribution.
 *
 *    Neither the name of Texas Instruments Incorporated nor the names of
 *    its contributors may be used to endorse or promote products derived
 *    from this software without specific prior written permission.
 *
 *  THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 *  "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 *  LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
 *  A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
 *  OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
 *  SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
 *  LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
 *  DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
 *  THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 *  (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 *  OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/**
 * @file main.c
 * @brief MCAN FIFO Loopback Example - Generic Application Flow
 *
 * This file contains the generic MCAN FIFO loopback test application.
 * Unlike the dedicated buffer loopback example, this example uses TX FIFO
 * for transmission and RX FIFO0 for reception.
 *
 * The MCAN interrupt handler is implemented in app_mcan.c, which is
 * shared (board-agnostic) across all supported devices for this example.
 */

/* STD include */
#include <string.h>

/* SDK includes */
#include "log.h"
#include "device.h"

/* Syscfg includes */
#include "ti_sdk_dl_config.h"

/* example includes */
#include "app_mcan.h"
#include "app_cfg.h"

/* ========================================================================== */
/*                 Private Definitions and Macros                             */
/* ========================================================================== */

#define APP_MCAN_TIMEOUT_MAX        (1000000U)
#define APP_MCAN_NUM_MESSAGES_TO_TX (10U)
#define APP_MCAN_BUFF_LEN           (8U)

/* ========================================================================== */
/*                 Global Variable Declaration                                */
/* ========================================================================== */

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

int main(void)
{
    uint32_t timeoutCount;
    int32_t  apiStatus;
    uint8_t  txBuff[APP_MCAN_BUFF_LEN];
    uint8_t  rxBuff[APP_MCAN_BUFF_LEN];
    bool     isRxComplete;
    bool     isRxError;
    bool     overallPass = true;

    Device_Init();

    SYSCFG_DL_init();

    LOG("MCAN FIFO Loopback Test Started\r\n");

    App_Mcan_Init();

    for (uint8_t msgCount = 0; msgCount < APP_MCAN_NUM_MESSAGES_TO_TX; msgCount += 1)
    {
        memset(rxBuff, 0, sizeof(rxBuff));
        /* Fill TX buffer with test pattern */
        for (uint8_t i = 0; i < APP_MCAN_BUFF_LEN; i++)
        {
            txBuff[i] = (uint8_t)(msgCount + i + 1U);
        }

        isRxComplete = false;
        isRxError    = false;
        timeoutCount = APP_MCAN_TIMEOUT_MAX;

        apiStatus = App_Mcan_SendCanTxFrame(txBuff, APP_MCAN_BUFF_LEN);
        if (APP_API_PASS != apiStatus)
        {
            LOG("Error: TX FIFO full or invalid parameters for message %d\r\n", msgCount + 1);
            overallPass = false;
            break;
        }

        /* Wait for RX interrupt to set the received message flag. */
        while ((false == isRxComplete) && (false == isRxError) && (timeoutCount > 0U) && (APP_API_PASS == apiStatus))
        {
            apiStatus = App_Mcan_IsNewRxFrame(&isRxComplete, &isRxError);
            timeoutCount--;
        }

        if (0U == timeoutCount)
        {
            LOG("Error: Timeout waiting for RX message %d\r\n", msgCount + 1);
            overallPass = false;
            break;
        }

        if (APP_API_PASS != apiStatus)
        {
            LOG("Error: API failure during RX polling\r\n");
            overallPass = false;
            break;
        }

        if (true == isRxError)
        {
            LOG("Error: RX error detected for message %d\r\n", msgCount + 1);
            overallPass = false;
            break;
        }

        apiStatus = App_Mcan_GetRxFrameData(rxBuff, APP_MCAN_BUFF_LEN);
        if (APP_API_PASS != apiStatus)
        {
            LOG("Error: Failed to get RX frame data for message %d\r\n", msgCount + 1);
            overallPass = false;
            break;
        }

        /*
         * Check that received data matches sent data.
         */
        if (0 != memcmp(rxBuff, txBuff, APP_MCAN_BUFF_LEN))
        {
            LOG("Error: RX data mismatch for message %d\r\n", msgCount + 1);
            overallPass = false;
            break;
        }
    }

    if (overallPass)
    {
        LOG("\r\n [SUMMARY] Example PASS !");
    }
    else
    {
        LOG("\r\n [SUMMARY] Example FAIL !");
    }

    return 0;
}
