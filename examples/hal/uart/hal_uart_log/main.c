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

/*
   This example demonstrates how to route LOG output to UART instead of CIO.
   The LOG macros will output to the configured UART instance, allowing
   debug output to be viewed on a serial terminal without requiring a
   debugger connection.

   See the board-specific README for hardware setup details.
*/

/* STD includes */
#include <string.h>

/* SDK includes */
#include "device.h"
#include "log.h"
#include "Uart_Hal.h"

/* Device specific configuration */

/* Syscfg includes */
#include "ti_sdk_dl_config.h"
#include "ti_sdk_hal_config.h"

/* ========================================================================== */
/*                 Private Definitions and Macros                             */
/* ========================================================================== */

#define APP_LOOP_COUNT (5U)

/* ========================================================================== */
/*                 Private Variable Declarations                              */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Function Prototypes                                */
/* ========================================================================== */

static void App_Log_Uart_Transmit(const uint8 *bufPtr, uint32 len);
static void App_Log_Uart_StringOutput(const char *str);
static void App_Log_Uart_CharOutput(const char ch);

/* ========================================================================== */
/*                 Main Function                                              */
/* ========================================================================== */

int main(void)
{
    uint32 loopCount;

    Device_Init();
    SYSCFG_DL_init();
    SYSCFG_HAL_Init();

    /* Setup UART for LOG output */
    (void)LOG_REGISTER_OUTPUT(App_Log_Uart_StringOutput, App_Log_Uart_CharOutput);

    /* Demonstrate LOG output to UART */
    LOG("\r\n");
    LOG("========================================\r\n");
    LOG("HAL UART Log Example\r\n");
    LOG("========================================\r\n");
    LOG("\r\n");
    LOG("This example demonstrates LOG output via UART.\r\n");
    LOG("LOG macros are routed to UART instead of CIO.\r\n");
    LOG("\r\n");

    /* Demonstrate LOG with format specifiers */
    for (loopCount = 0U; loopCount < APP_LOOP_COUNT; loopCount++)
    {
        LOG("loopCount: %u\r\n", loopCount);
    }

    LOG("\r\n");
    LOG("All tests passed!\r\n");
    LOG("========================================\r\n");

    /* Infinite loop */
    while (1)
    {
        /* Application can continue running here */
    }
}

/* ========================================================================== */
/*                 Private Function Implementations                           */
/* ========================================================================== */

/*
 * Output a string to UART.
 * This function is compatible with Log_StringOutputType.
 */
static void App_Log_Uart_StringOutput(const char *str)
{
    if (str != NULL_PTR)
    {
        App_Log_Uart_Transmit((const uint8 *)str, (uint32)strlen(str));
    }
}

/*
 * Output a single character to UART.
 * This function is compatible with Log_CharOutputType.
 */
static void App_Log_Uart_CharOutput(const char ch)
{
    uint8 txByte = (uint8)ch;
    App_Log_Uart_Transmit(&txByte, 1U);
}

/*
 * Transmit a buffer via UART in polling mode.
 * This function blocks until all bytes are transmitted.
 */
static void App_Log_Uart_Transmit(const uint8 *bufPtr, uint32 len)
{
    sint32                apiStatus;
    Uart_Hal_TxStatusType txStatus;

    if ((bufPtr != NULL_PTR) && (len > 0U))
    {
        /* Start polling TX for buffer */
        apiStatus = Uart_Hal_TxPolling(&SYSCFG_HAL_UART0_Inst, (uint8 *)bufPtr, len);

        if (apiStatus == UART_HAL_ERROR_NONE)
        {
            /* Wait for TX to complete */
            do
            {
                apiStatus = Uart_Hal_TxContinuePolling(&SYSCFG_HAL_UART0_Inst, &txStatus);
            } while ((apiStatus == UART_HAL_ERROR_NONE) && (txStatus.IsTxComplete == FALSE) &&
                     (txStatus.ErrorCodeMask == 0U));
        }
    }
}
