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
volatile uint16_t App_perform_one_shot_load = 0;

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

void App_Log_ExampleInfo()
{
    LOG("\r\n=============================================");
    LOG("\r\n[EXAMPLE]: mcpwm_global_load_use_case");
    LOG("\r\n[TYPE]:    Peripheral_functionality");
    LOG("\r\n[ABOUT]:   MCPWM Global Load Feature Showcase");
    LOG("\r\n[REQUIREMENTS]: ");
    LOG("\r\n=============================================");
    LOG("\r\n");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n[MCPWM] configurations");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n    Primary MCPWM_0 Config:");
    LOG("\r\n    TBCLK          : 250MHz");
    LOG("\r\n    MODE           : UpCount");
    LOG("\r\n    PRD            : 8000 cycles");
    LOG("\r\n    FREQUENCY      : 31.25KHz");
    LOG("\r\n    SyncIn Source  : MCPWM_1");
    LOG("\r\n    Emulation      : Free Run emulation mode");
    LOG("\r\n    CMPA/B on 1A/B : 4000 (50% duty cycle)");
    LOG("\r\n    Actions on 1A  : High on Counter matches CMPA. Low on Period hit");
    LOG("\r\n    Actions on 1B  : High on Counter matches CMPB. Low on Period hit");
    LOG("\r\n");
    LOG("\r\n    Primary MCPWM_1 Config:");
    LOG("\r\n    TBCLK          : 250MHz");
    LOG("\r\n    MODE           : UpCount");
    LOG("\r\n    PRD            : 8000 cycles");
    LOG("\r\n    CMPA/B on 1A/B : 7200 (10% duty cycle)");
    LOG("\r\n    CMPA/B on 2A/B : 6400 (20% duty cycle)");
    LOG("\r\n    CMPA/B on 3A/B : 6000 (25% duty cycle)");
    LOG("\r\n    Actions on 1/2/3A   : High on Counter matches CMPA. Low on Period hit");
    LOG("\r\n    Actions on 1/2/3B   : High on Counter matches CMPB. Low on Period hit");
    LOG("\r\n    Deadband       : Deadband Active High");
    LOG("\r\n    RED            : 40 (160ns)");
    LOG("\r\n    FED            : 40 (160ns)");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n    After Global Load Feature Implementation:");
    LOG("\r\n    MCPWM_0 Config Updates:");
    LOG("\r\n    CMPA on 1A      : 6000 (25% duty cycle)");
    LOG("\r\n    Actions on 1A   : High on Counter matches Period. Low on CMPA hit");
    LOG("\r\n    Deadband        : Deadband Active High");
    LOG("\r\n    RED             : 60 (240ns)");
    LOG("\r\n    FED             : 60 (240ns)");
    LOG("\r\n    MCPWM_1 Config Updates:");
    LOG("\r\n    CMPA on 1A      : 1000 (12% duty cycle)");
    LOG("\r\n    CMPA on 2A      : 2000 (25% duty cycle)");
    LOG("\r\n    CMPA on 3A      : 4000 (50% duty cycle)");
    LOG("\r\n    Actions on 1/2/3A   : High on Counter matches Period. Low on CMPA hit");
    LOG("\r\n    Deadband       : Deadband Active High");
    LOG("\r\n    RED            : 60 (240ns)");
    LOG("\r\n    FED            : 60 (240ns)");
    LOG("\r\n");
}

int main()
{
    Device_Init();
    SYSCFG_DL_init();

    App_Log_ExampleInfo();
    LOG("\r\n [START]: mcpwm_global_load_use_case example started...");

    /* Enable the TBCLK (Time Base Clock) for all MCPWMs.
      This lets the configured MCPWM modules' Time Base Counter to run with
      the initial settings in Sysconfig. PWMs get generated.*/
    DL_MCPWM_enableTBCLK();

    //
    // IDLE loop
    //
    for (;;)
    {
        if (App_perform_one_shot_load == 1)
        {
            //
            // Update shadow compare values for MCPWM_0 and MCPWM_1
            //
            DL_MCPWM_setCounterCompareShadowValue(MCPWM_1_INST, DL_MCPWM_COUNTER_COMPARE_1A, 1000);
            DL_MCPWM_setCounterCompareShadowValue(MCPWM_1_INST, DL_MCPWM_COUNTER_COMPARE_2A, 2000);
            DL_MCPWM_setCounterCompareShadowValue(MCPWM_1_INST, DL_MCPWM_COUNTER_COMPARE_3A, 4000);

            DL_MCPWM_setCounterCompareShadowValue(MCPWM_0_INST, DL_MCPWM_COUNTER_COMPARE_1A, 6000);

            //
            // Change Action Qualifier shadow settings for all pairs in MCPWM_0 and MCPWM_1
            //
            DL_MCPWM_setActionQualifierActionShadow(MCPWM_1_INST, DL_MCPWM_AQ_OUTPUT_1A, DL_MCPWM_AQ_OUTPUT_LOW,
                                                    DL_MCPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPA);
            DL_MCPWM_setActionQualifierActionShadow(MCPWM_1_INST, DL_MCPWM_AQ_OUTPUT_1A, DL_MCPWM_AQ_OUTPUT_HIGH,
                                                    DL_MCPWM_AQ_OUTPUT_ON_TIMEBASE_PERIOD);

            DL_MCPWM_setActionQualifierActionShadow(MCPWM_1_INST, DL_MCPWM_AQ_OUTPUT_2A, DL_MCPWM_AQ_OUTPUT_LOW,
                                                    DL_MCPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPA);
            DL_MCPWM_setActionQualifierActionShadow(MCPWM_1_INST, DL_MCPWM_AQ_OUTPUT_2A, DL_MCPWM_AQ_OUTPUT_HIGH,
                                                    DL_MCPWM_AQ_OUTPUT_ON_TIMEBASE_PERIOD);

            DL_MCPWM_setActionQualifierActionShadow(MCPWM_1_INST, DL_MCPWM_AQ_OUTPUT_3A, DL_MCPWM_AQ_OUTPUT_LOW,
                                                    DL_MCPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPA);
            DL_MCPWM_setActionQualifierActionShadow(MCPWM_1_INST, DL_MCPWM_AQ_OUTPUT_3A, DL_MCPWM_AQ_OUTPUT_HIGH,
                                                    DL_MCPWM_AQ_OUTPUT_ON_TIMEBASE_PERIOD);

            DL_MCPWM_setActionQualifierActionShadow(MCPWM_0_INST, DL_MCPWM_AQ_OUTPUT_3A, DL_MCPWM_AQ_OUTPUT_LOW,
                                                    DL_MCPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPA);
            DL_MCPWM_setActionQualifierActionShadow(MCPWM_0_INST, DL_MCPWM_AQ_OUTPUT_3A, DL_MCPWM_AQ_OUTPUT_HIGH,
                                                    DL_MCPWM_AQ_OUTPUT_ON_TIMEBASE_PERIOD);

            //
            // Update Deadband shadow parameters (example: increase to 240ns)
            //
            DL_MCPWM_setRisingEdgeDelayCountShadow(MCPWM_0_INST, 60);
            DL_MCPWM_setFallingEdgeDelayCountShadow(MCPWM_0_INST, 60);

            DL_MCPWM_setRisingEdgeDelayCountShadow(MCPWM_1_INST, 60);
            DL_MCPWM_setFallingEdgeDelayCountShadow(MCPWM_1_INST, 60);

            //
            // Trigger global load - will update all shadow registers
            //
            DL_MCPWM_setGlobalLoadOneShotLatch(MCPWM_0_INST);
            DL_MCPWM_setGlobalLoadOneShotLatch(MCPWM_1_INST);

            //
            // Clear the flag
            //
            App_perform_one_shot_load = 0;
        }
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
