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
    LOG("\r\n[EXAMPLE]: mcpwm_deadband");
    LOG("\r\n[TYPE]:    Peripheral_functionality");
    LOG("\r\n[ABOUT]:   Demonstrate the Deadband features of MCPWM");
    LOG("\r\n[REQUIREMENTS]: ");
    LOG("\r\n=============================================");
    LOG("\r\n");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n[MCPWM] configurations");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n    TBCLK          : 250MHz");
    LOG("\r\n    MODE           : UpDownCount");
    LOG("\r\n    PRD            : 4000 cycles");
    LOG("\r\n    FREQUENCY      : 31.25KHz");
    LOG("\r\n    DUTY of 1A     : 75%");
    LOG("\r\n");
    LOG("\r\n    Deadband Config for MCPWM_NO_DB:");
    LOG("\r\n    Deadband       : Disabled");
    LOG("\r\n");
    LOG("\r\n    Deadband Config for MCPWM_AH:");
    LOG("\r\n    Deadband       : Deadband Active High");
    LOG("\r\n    RED            : 1000 (4μs)");
    LOG("\r\n    FED            : 1000 (4μs)");
    LOG("\r\n    RED Polarity   : Not Inverted");
    LOG("\r\n    FED Polarity   : Not Inverted");
    LOG("\r\n    DUTY of 3A after deadband    : 62.5%");
    LOG("\r\n    DUTY of 3B after deadband    : 87.5%");
    LOG("\r\n");
    LOG("\r\n    Deadband Config for MCPWM_AHC:");
    LOG("\r\n    Deadband       : Deadband Active High Complementary");
    LOG("\r\n    RED            : 1000 (4μs)");
    LOG("\r\n    FED            : 1000 (4μs)");
    LOG("\r\n    RED Polarity   : Not Inverted");
    LOG("\r\n    FED Polarity   : Inverted");
    LOG("\r\n    DUTY of 2A after deadband    : 62.5%");
    LOG("\r\n    DUTY of 2B after deadband    : 12.5%");
    LOG("\r\n");
    LOG("\r\n    Deadband Config for MCPWM_AL:");
    LOG("\r\n    Deadband       : Deadband Active Low");
    LOG("\r\n    RED            : 1000 (4μs)");
    LOG("\r\n    FED            : 1000 (4μs)");
    LOG("\r\n    RED Polarity   : Inverted");
    LOG("\r\n    FED Polarity   : Inverted");
    LOG("\r\n    DUTY of 3A after deadband    : 37.5%");
    LOG("\r\n    DUTY of 3B after deadband    : 12.5%");
    LOG("\r\n");
    LOG("\r\n    Deadband Config for MCPWM_ALC:");
    LOG("\r\n    Deadband       : Deadband Active Low Complementary");
    LOG("\r\n    RED            : 1000 (4μs)");
    LOG("\r\n    FED            : 1000 (4μs)");
    LOG("\r\n    RED Polarity   : Inverted");
    LOG("\r\n    FED Polarity   : Not Inverted");
    LOG("\r\n    DUTY of 1A after deadband    : 37.5%");
    LOG("\r\n    DUTY of 1B after deadband    : 87.5%");
    LOG("\r\n");
}

int main()
{
    Device_Init();
    SYSCFG_DL_init();

    App_Log_ExampleInfo();
    LOG("\r\n [START]: mcpwm_deadband example started...");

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
