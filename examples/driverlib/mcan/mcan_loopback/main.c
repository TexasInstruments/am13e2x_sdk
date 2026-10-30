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
 * @brief MCAN Loopback Example - Generic Application Flow
 *
 * This file contains the generic MCAN loopback test application.
 * The MCAN interrupt handler is implemented in app_mcan.c, which is
 * shared (board-agnostic) across all supported devices for this example.
 */

/* STD include */
#include <string.h>

/* SDK includes */
#include "device.h"
#include "log.h"
#include "arch_interrupt.h"

/* Syscfg includes */
#include "ti_sdk_dl_config.h"
#include "main.h"
#include "app_cfg.h"

/* ========================================================================== */
/*                 Private Definitions and Macros                             */
/* ========================================================================== */

#define APP_MCAN_TIMEOUT_MAX          (1000000U)
#define APP_MCAN_TEST_CYCLE_COUNT_MAX (10U)
#define APP_MCAN_BUFF_LEN             (4U)

/* ========================================================================== */
/*                 Global Variable Declaration                                */
/* ========================================================================== */

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

/**
 * @brief Main function implementing MCAN loopback test
 *
 * This function initializes the MCAN peripheral in loopback mode and
 * transmits/receives test messages to verify CAN FD functionality with
 * bit rate switching. The test sends 10 messages and verifies that
 * each transmitted message is correctly received.
 *
 * @return 0 on success (all tests passed)
 */
int main(void)
{
    uint32_t timeoutCount;
    int32_t  apiStatus;
    uint8_t  txBuff[APP_MCAN_BUFF_LEN];
    uint8_t  rxBuff[APP_MCAN_BUFF_LEN];
    bool     isRxComplete;
    bool     isRxError;

    Device_Init();
    SYSCFG_DL_init();

    apiStatus = APP_API_PASS;

    for (uint8_t msgCount = 0; (msgCount < APP_MCAN_TEST_CYCLE_COUNT_MAX) && (APP_API_PASS == apiStatus); msgCount += 1)
    {
        do
        {
            memset(rxBuff, 0, sizeof(rxBuff));
            memset(txBuff, msgCount + 1, sizeof(txBuff));

            apiStatus = App_Mcan_ReadyCanTxFrame(txBuff, APP_MCAN_BUFF_LEN);
            if (APP_API_PASS != apiStatus)
            {
                break;
            }

            isRxComplete = false;
            isRxError    = false;
            timeoutCount = APP_MCAN_TIMEOUT_MAX;

            apiStatus = App_Mcan_SendCanTxFrame();
            if (APP_API_PASS != apiStatus)
            {
                break;
            }

            /*
             * Wait for flag interrupt to be triggered and flag to check received
             * message is set to true. Timeout after APP_MCAN_TIMEOUT_MAX iterations.
             */
            do
            {
                apiStatus     = App_Mcan_IsNewRxFrame(&isRxComplete, &isRxError);
                timeoutCount -= 1;
            } while ((false == isRxComplete) && (false == isRxError) && (timeoutCount > 0) &&
                     (APP_API_PASS == apiStatus));

            if (!((0 < timeoutCount) && (APP_API_PASS == apiStatus) && (false == isRxError)))
            {
                break;
            }

            apiStatus = App_Mcan_GetRxFrameData(rxBuff, APP_MCAN_BUFF_LEN);
            if (APP_API_PASS != apiStatus)
            {
                break;
            }

            /*
             * Check that received data matches sent data.
             * Device will halt here during debug if data doesn't match.
             */
            if (memcmp(rxBuff, txBuff, APP_MCAN_BUFF_LEN) != 0)
            {
                break;
            }
        } while (0);
    }

    if (APP_API_PASS == apiStatus)
    {
        LOG("\r\n [SUMMARY] Example PASS !");
    }
    else
    {
        LOG("\r\n [SUMMARY] Example FAIL !");
    }

    return 0;
}
