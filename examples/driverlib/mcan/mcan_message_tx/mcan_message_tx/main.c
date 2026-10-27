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
   This example demonstrates MCAN message transmission with LOG output via UART.
   The LOG macros output to the configured UART instance, allowing debug output
   to be viewed on a serial terminal without requiring a debugger connection.
*/

/* STD includes */
#include <string.h>
#include <stdint.h>

/* SDK includes */

/* Application includes */
#include "main.h"
#include "app_cfg.h"
#include "log.h"

/* ========================================================================== */
/*                 Private Definitions and Macros                             */
/* ========================================================================== */
#define APP_MCANTX_LOOPCOUNT_MAX (10U)

/* ========================================================================== */
/*                 Private Variable Declarations                              */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Function Prototypes                                */
/* ========================================================================== */

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

int main(void)
{
    int32_t retVal;
    bool    overallPass = true;

    /* Initialize the MCAN application (device-specific) */
    retVal = App_McanTx_Init();
    if (retVal != 0)
    {
        overallPass = false;
    }
    else
    {
        for (uint32_t loopCnt = 0; loopCnt < APP_MCANTX_LOOPCOUNT_MAX; loopCnt++)
        {
            retVal = App_McanTx_TransmitMsg();
            if (retVal != 0)
            {
                overallPass = false;
                break;
            }

            /*
                in case of RTOS, use semaphore.
                here using while loop (no-rtos case here)
            */
            retVal = App_McanTx_WaitForTxComplete();
            if (retVal != 0)
            {
                overallPass = false;
                break;
            }

            /*
                in case of RTOS, use os delay to set the corresponding thread to inactive state.
                here using while loop (no-rtos case here)
            */
            App_McanTx_Delay();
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
