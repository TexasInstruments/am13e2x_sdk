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

/* SDK includes */
#include "device.h"
#include "log.h"

/* Syscfg includes */
#include "ti_sdk_dl_config.h"

/* ========================================================================== */
/*                 Private Definitions and Macros                             */
/* ========================================================================== */

/* UART Transfer Size which has to be less than the TX and RX FIFO size */
#define APP_UART_TRANSFER_SIZE (0x8U)

/* ========================================================================== */
/*                 Private Typedefs                                           */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Function Prototype                                 */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Variable Declaration                               */
/* ========================================================================== */

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

int main()
{
    bool    testResult = true;
    uint8_t txCount = 0, rxCount = 0, loop;
    /* Buffer to store TX and RX data */
    uint8_t txData[APP_UART_TRANSFER_SIZE] = {'T', 'E', 'S', 'T', 'D', 'A', 'T', 'A'},
            rxData[APP_UART_TRANSFER_SIZE] = {0};

    Device_Init();
    SYSCFG_DL_init();

    /* Start transmitting data by adding mulitiple bytes into the FIFO */
    while (txCount < APP_UART_TRANSFER_SIZE)
    {
        DL_UART_transmitData(APP_UART_0_INST, txData[txCount]);
        txCount++;
    }

    /* Read Data from the FIFO */
    while (rxCount < APP_UART_TRANSFER_SIZE)
    {
        rxData[rxCount] = DL_UART_receiveDataBlocking(APP_UART_0_INST);
        rxCount++;
    }

    /* Compare RX and TX data for any mismatch */
    for (loop = 0; loop < APP_UART_TRANSFER_SIZE; loop++)
    {
        if (txData[loop] != rxData[loop])
        {
            testResult = false;
            break;
        }
    }

    if (testResult == true)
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

/* ========================================================================== */
/*                 Private Callback Handlers                                  */
/* ========================================================================== */

/* ========================================================================== */
/*                 Test/Debug/Other Sections                                  */
/* ========================================================================== */
