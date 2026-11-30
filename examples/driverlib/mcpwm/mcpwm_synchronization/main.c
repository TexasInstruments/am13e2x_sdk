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

/* STD include */
#include <stdlib.h>
#include <time.h>
#include <math.h>

/* SDK includes */
#include "device.h"
#include "log.h"

/* Syscfg includes */
#include "ti_sdk_dl_config.h"

/* ========================================================================== */
/*                 Private Definitions and Macros                             */
/* ========================================================================== */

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

void App_Log_ExampleInfo()
{
    LOG("=============================================\r\n");
    LOG("[EXAMPLE]: mcpwm_synchronization\r\n");
    LOG("[TYPE]:    Peripheral_functionality\r\n");
    LOG("[ABOUT]:   MCPWM Synchronization feature with phase shift\r\n");
    LOG("[REQUIREMENTS]: \r\n");
    LOG("=============================================\r\n");
    LOG("\r\n");
    LOG("--------------------------------------------\r\n");
    LOG("[MCPWM] configurations\r\n");
    LOG("--------------------------------------------\r\n");
    LOG("    TBCLK          : 250MHz\r\n");
    LOG("    MODE           : UpCount\r\n");
    LOG("    PRD            : 20000 cycles\r\n");
    LOG("    FREQUENCY      : 12.5KHz\r\n");
    LOG("    Actions on xA   : High on Counter equals Zero. Low on CMPA hit\r\n");
    LOG("    Actions on xB   : High on Counter equals Zero. Low on CMPB hit\r\n");
    LOG("    DUTY of xA     : 50%\r\n");
    LOG("    DUTY of xB     : 25%\r\n");
    LOG("\r\n");
    LOG("    Sync Config for MCPWM_0:\r\n");
    LOG("    Phase shift    : Without phase shift as sync source\r\n");
    LOG("    SyncOut        : Every Counter equals Period event\r\n");
    LOG("\r\n");
    LOG("    Sync Config for MCPWM_1:\r\n");
    LOG("    SyncIn Source  : MCPWM0, with phase shift load enabled\r\n");
    LOG("    Phase shift    : 5000 cycles (90-degree)\r\n");
    LOG("\r\n");
    LOG("    Sync Config for MCPWM_2:\r\n");
    LOG("    Phase shift    : Without phase shift as sync source\r\n");
    LOG("    SyncOut        : Every Counter equals Period event\r\n");
    LOG("\r\n");
    LOG("    Sync Config for MCPWM_3:\r\n");
    LOG("    SyncIn Source  : MCPWM2, with phase shift load enabled\r\n");
    LOG("    Phase shift    : 6667 cycles (120-degree)\r\n");
    LOG("\r\n");
}

int main()
{
    Device_Init();
    SYSCFG_DL_init();

    App_Log_ExampleInfo();
    LOG(" [START]: mcpwm_synchronization example started...\r\n");

    /* Enable the TBCLK (Time Base Clock) for all MCPWMs.
      This lets the configured MCPWM modules' Time Base Counter to run with
      the initial settings in Sysconfig. PWMs get generated.*/
    DL_MCPWM_enableTBCLK();

    //
    // IDLE loop
    //
    for (;;)
    {
    }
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
