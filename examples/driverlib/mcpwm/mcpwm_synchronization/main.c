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
    LOG("\r\n=============================================");
    LOG("\r\n[EXAMPLE]: mcpwm_synchronization");
    LOG("\r\n[TYPE]:    Peripheral_functionality");
    LOG("\r\n[ABOUT]:   MCPWM Synchronization feature with phase shift");
    LOG("\r\n[REQUIREMENTS]: ");
    LOG("\r\n=============================================");
    LOG("\r\n");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n[MCPWM] configurations");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n    TBCLK          : 250MHz");
    LOG("\r\n    MODE           : UpCount");
    LOG("\r\n    PRD            : 20000 cycles");
    LOG("\r\n    FREQUENCY      : 12.5KHz");
    LOG("\r\n    Actions on xA   : High on Counter equals Zero. Low on CMPA hit");
    LOG("\r\n    Actions on xB   : High on Counter equals Zero. Low on CMPB hit");
    LOG("\r\n    DUTY of xA     : 50%");
    LOG("\r\n    DUTY of xB     : 25%");
    LOG("\r\n");
    LOG("\r\n    Sync Config for MCPWM_0:");
    LOG("\r\n    Phase shift    : Without phase shift as sync source");
    LOG("\r\n    SyncOut        : Every Counter equals Period event");
    LOG("\r\n");
    LOG("\r\n    Sync Config for MCPWM_1:");
    LOG("\r\n    SyncIn Source  : MCPWM0, with phase shift load enabled");
    LOG("\r\n    Phase shift    : 5000 cycles (90-degree)");
    LOG("\r\n");
    LOG("\r\n    Sync Config for MCPWM_2:");
    LOG("\r\n    Phase shift    : Without phase shift as sync source");
    LOG("\r\n    SyncOut        : Every Counter equals Period event");
    LOG("\r\n");
    LOG("\r\n    Sync Config for MCPWM_3:");
    LOG("\r\n    SyncIn Source  : MCPWM2, with phase shift load enabled");
    LOG("\r\n    Phase shift    : 6667 cycles (120-degree)");
    LOG("\r\n");
}

int main()
{
    Device_Init();
    SYSCFG_DL_init();

    App_Log_ExampleInfo();
    LOG("\r\n [START]: mcpwm_synchronization example started...");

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
