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
#include "arch_counter.h"

/* Syscfg includes */
#include "ti_sdk_dl_config.h"

/* ========================================================================== */
/*                 Private Definitions and Macros                             */
/* ========================================================================== */

#define APP_MCPWM_CMP_COUNT             (6U)    /* Number of CMP registers (PWM1A/B, PWM2A/B, PWM3A/B) */
#define APP_MCPWM_LATENCY_THRESHOLD_MIN (2U)    /* Lower bound of acceptable write latency */
#define APP_MCPWM_LATENCY_THRESHOLD_MAX (6U)    /* Upper bound of acceptable write latency */
#define APP_MCPWM_NUM_ITERATIONS        (10U)   /* Number of latency measurements */
#define APP_MCPWM_WRITES_PER_CMP        (1000U) /* Number of writes per CMP register */

/* ========================================================================== */
/*                 Private Typedefs                                           */
/* ========================================================================== */

typedef struct
{
    uint32_t errorCount;
    uint32_t latencyCycles;
} App_StatusType;

/* ========================================================================== */
/*                 Private Variable Declaration                               */
/* ========================================================================== */

volatile App_StatusType App_Status;

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

void App_Log_ExampleInfo()
{
    LOG("\r\n=============================================");
    LOG("\r\n[EXAMPLE]: mcpwm_performance_cpu_latency");
    LOG("\r\n[TYPE]:    Performance");
    LOG("\r\n[ABOUT]:   Measure MCPWM CMP write latency from CPU");
    LOG("\r\n           ");
    LOG("\r\n[REQUIREMENTS]: ");
    LOG("\r\n    No external connections required");
    LOG("\r\n=============================================");
    LOG("\r\n");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n[MCPWM] configurations");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n  Instance          : APP_MCPWM");
    LOG("\r\n    Channels Enabled: 1A,1B,2A,2B,3A,3B");
    LOG("\r\n");
    LOG("\r\n    Time Base");
    LOG("\r\n      TB Clk        : 250MHz");
    LOG("\r\n      Counter Mode  : UpCount");
    LOG("\r\n      PRD           : 19999. Freq: 12.5KHz");
    LOG("\r\n");
}

void App_Log_Status(volatile App_StatusType *status)
{
    LOG("\r\n=============================================");
    if (status->errorCount == 0)
    {
        DL_GPIO_clearPins(GPIO_GRP_0_PORT, GPIO_GRP_0_PASS_LED_PIN);
        LOG("\r\n [SUMMARY] Example PASS !");
    }
    else
    {
        DL_GPIO_clearPins(GPIO_GRP_1_PORT, GPIO_GRP_1_FAIL_LED_PIN);
        LOG("\r\n [SUMMARY] Example FAIL !");
    }
    LOG("\r\n---------------------------------------------");
    LOG("\r\n [STATUS] Error count : %d", status->errorCount);
    LOG("\r\n [LATENCY] MCPWM per CMP write : %u cycles", (unsigned)status->latencyCycles);
    LOG("\r\n=============================================");
}

int main()
{
    Device_Init();
    SYSCFG_DL_init();

    App_Log_ExampleInfo();
    LOG("\r\n [START]: mcpwm_performance_cpu_latency example started...");

    App_Status.errorCount    = 0;
    App_Status.latencyCycles = 0U;

    uint32_t i, overheadCycles;

    /* Enable the TBCLK (Time Base Clock) for MCPWM */
    DL_MCPWM_enableTBCLK();

    /* Calculate overhead cycles introduced by Arch_Counter_Read32() calls */
    overheadCycles = Arch_Counter_CalcDiff32(Arch_Counter_Read32(), Arch_Counter_Read32());

    /* Run N iterations of CMP register writes */
    for (i = 0U; i < APP_MCPWM_NUM_ITERATIONS; ++i)
    {
        uint16_t cmpValue = 5000U;
        uint32_t startCycles, endCycles;

        /* Measure latency for 6 consecutive CMP writes per iteration */
        startCycles = Arch_Counter_Read32();
        for (uint32_t writeIdx = 0U; writeIdx < APP_MCPWM_WRITES_PER_CMP; ++writeIdx)
        {
            DL_MCPWM_setCounterCompareActiveValue(APP_MCPWM_INST, DL_MCPWM_COUNTER_COMPARE_1A, cmpValue);
            DL_MCPWM_setCounterCompareActiveValue(APP_MCPWM_INST, DL_MCPWM_COUNTER_COMPARE_1B, cmpValue);
            DL_MCPWM_setCounterCompareActiveValue(APP_MCPWM_INST, DL_MCPWM_COUNTER_COMPARE_2A, cmpValue);
            DL_MCPWM_setCounterCompareActiveValue(APP_MCPWM_INST, DL_MCPWM_COUNTER_COMPARE_2B, cmpValue);
            DL_MCPWM_setCounterCompareActiveValue(APP_MCPWM_INST, DL_MCPWM_COUNTER_COMPARE_3A, cmpValue);
            DL_MCPWM_setCounterCompareActiveValue(APP_MCPWM_INST, DL_MCPWM_COUNTER_COMPARE_3B, cmpValue);
        }
        endCycles = Arch_Counter_Read32();

        uint32_t totalWriteCycles  = Arch_Counter_CalcDiff32(startCycles, endCycles);
        totalWriteCycles          -= overheadCycles;
        uint32_t avgWriteCycles    = totalWriteCycles / (APP_MCPWM_WRITES_PER_CMP * 6U);

        if (i == (APP_MCPWM_NUM_ITERATIONS - 1))
        {
            App_Status.latencyCycles = avgWriteCycles;
        }
        if ((avgWriteCycles < APP_MCPWM_LATENCY_THRESHOLD_MIN) || (avgWriteCycles > APP_MCPWM_LATENCY_THRESHOLD_MAX))
        {
            App_Status.errorCount++;
        }
    }

    /* Disable the TBCLK */
    DL_MCPWM_disableTBCLK();

    App_Log_Status(&App_Status);
    LOG("\r\n [END] mcpwm_performance_cpu_latency example completed!");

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
