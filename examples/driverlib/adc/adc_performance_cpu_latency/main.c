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

#define APP_ADC_SOC_COUNT             (16U)    /* Number of SOC results per ADC  */
#define APP_ADC_LATENCY_THRESHOLD_MIN (2U)     /* Lower bound of acceptable read latency */
#define APP_ADC_LATENCY_THRESHOLD_MAX (6U)     /* Upper bound of acceptable read latency */
#define APP_ADC_NUM_ITERATIONS        (10U)    /* Number of latency measurements */
#define APP_ADC_READS_PER_SOC         (1000U)  /* Number of reads per SOC        */
#define APP_ADC_TIMEOUT_COUNT         (10000U) /* Simple loop‑counter timeout    */

/* ========================================================================== */
/*                 Private Typedefs                                           */
/* ========================================================================== */

typedef struct
{
    uint32_t errorCount;
    bool     conversionDone;
    uint32_t latencyCycles[APP_ADC_SOC_COUNT];
    uint32_t timeoutIterations[APP_ADC_NUM_ITERATIONS];
} App_StatusType;

/* ========================================================================== */
/*                 Private Function Prototype                                 */
/* ========================================================================== */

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
    LOG("\r\n[EXAMPLE]: adc_performance_cpu_latency");
    LOG("\r\n[TYPE]:    Performance");
    LOG("\r\n[ABOUT]:   Measure ADC result read latency from CPU");
    LOG("\r\n           ");
    LOG("\r\n[REQUIREMENTS]: ");
    LOG("\r\n    Analog signal input to ADC pin");
    LOG("\r\n=============================================");
    LOG("\r\n");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n[ADC] configurations");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n  Instance  : APP_ADC");
    LOG("\r\n    Sequencers  : 1");
    LOG("\r\n    SEQ1        :");
    LOG("\r\n      SOCs      : SOC0 to 15. All on the same channel");
    LOG("\r\n    Interrupts  : ");
    LOG("\r\n      INT1      : Enabled. Src-SOC15");
    LOG("\r\n");
    LOG("\r\n");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n[VREF] configurations");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n    Reference   : Internal");
    LOG("\r\n      Mode      : 3.3V range");
    LOG("\r\n");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n[SoC] configurations");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n    INTERRUPTS");
    LOG("\r\n      Instance  : APP_ADC_INT1_INT");
    LOG("\r\n        Source  : ADC INT1");
    LOG("\r\n        Handler : APP_ADC_INT1_INT_Handler");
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
    LOG("\r\n [STATUS] Error count   : %d", status->errorCount);

    /* Log timeout errors */
    uint32_t i;
    for (i = 0U; i < APP_ADC_NUM_ITERATIONS; ++i)
    {
        if (status->timeoutIterations[i] != 0U)
        {
            LOG("\r\n [ERROR] Iteration %u – Conversion timeout", (unsigned)status->timeoutIterations[i]);
        }
    }

    /* Log latency measurements from final iteration */
    for (i = 0U; i < APP_ADC_SOC_COUNT; ++i)
    {
        LOG("\r\n [LATENCY] Iteration %u – SOC %u : %u cycles", (unsigned)APP_ADC_NUM_ITERATIONS, (unsigned)i,
            (unsigned)status->latencyCycles[i]);
    }
    LOG("\r\n=============================================");
}

int main()
{
    Device_Init();
    SYSCFG_DL_init();

    App_Log_ExampleInfo();
    LOG("\r\n [START]: adc_performance_cpu_latency example started...");

    App_Status.errorCount = 0;

    uint32_t idx;
    for (idx = 0U; idx < APP_ADC_NUM_ITERATIONS; ++idx)
    {
        App_Status.timeoutIterations[idx] = 0U;
    }
    for (idx = 0U; idx < APP_ADC_SOC_COUNT; ++idx)
    {
        App_Status.latencyCycles[idx] = 0U;
    }

    uint32_t i, timeout, overheadCycles;

    /* Power-up adc converter core */
    DL_ADC_powerUp(APP_ADC_INST);
    DEVICE_DELAY_US(5000); /* Internal Reference Mode */

    /* Calculate overhead cycles introduced by Arch_Counter_Read32() calls */
    overheadCycles = Arch_Counter_CalcDiff32(Arch_Counter_Read32(), Arch_Counter_Read32());

    /* Run the conversion N times – forcing the sequencer each time */
    for (i = 0U; i < APP_ADC_NUM_ITERATIONS; ++i)
    {
        App_Status.conversionDone = false;
        DL_ADC_forceSequencer(APP_ADC_INST, DL_ADC_SEQ_NUMBER1);

        timeout = APP_ADC_TIMEOUT_COUNT;
        while (!App_Status.conversionDone && (timeout > 0U))
        {
            DEVICE_DELAY_US(1);
            --timeout;
        }

        /* Wait for the conversion‑complete interrupt (or timeout) */
        if (!App_Status.conversionDone)
        {
            App_Status.timeoutIterations[i] = 1;
            App_Status.errorCount++;
            continue;
        }

        /* Measure read latency for every SOC (0 to 15) */
        for (uint32_t soc = 0U; soc < APP_ADC_SOC_COUNT; ++soc)
        {
            uint32_t          startCycles, endCycles;
            volatile uint16_t tempResult;

            /* Measure cycles required for a fixed number of adc reads */
            startCycles = Arch_Counter_Read32();
            for (uint32_t readIdx = 0U; readIdx < APP_ADC_READS_PER_SOC; ++readIdx)
            {
                tempResult = DL_ADC_readResult(APP_ADC_RESULT_INST, (DL_ADC_SOC_NUMBER)soc);
            }
            endCycles = Arch_Counter_Read32();

            /* Account for Arch_Counter_Read32 overhead */
            uint32_t totalReadCycles  = Arch_Counter_CalcDiff32(startCycles, endCycles);
            totalReadCycles          -= overheadCycles;

            /* Calculate average cycles per read */
            uint32_t avgReadCycles = totalReadCycles / APP_ADC_READS_PER_SOC;

            /* Log only on the final iteration */
            if (i == (APP_ADC_NUM_ITERATIONS - 1))
            {
                App_Status.latencyCycles[soc] = avgReadCycles;
            }

            /* Check against the accepted window */
            if ((avgReadCycles < APP_ADC_LATENCY_THRESHOLD_MIN) || (avgReadCycles > APP_ADC_LATENCY_THRESHOLD_MAX))
            {
                App_Status.errorCount++;
            }

            (void)tempResult;
        }
    }

    /* Power‑down the converter */
    DL_ADC_powerDown(APP_ADC_INST);
    DL_ADC_disablePower(APP_ADC_INST);

    App_Log_Status(&App_Status);
    LOG("\r\n [END] adc_performance_cpu_latency example completed!");

    return 0;
}

/* ========================================================================== */
/*                 Private Functions                                          */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Callback Handlers                                  */
/* ========================================================================== */

void APP_ADC_INT1_INT_Handler(void)
{
    if (DL_ADC_getInterruptResultReadyStatus(APP_ADC_INST, DL_ADC_INT_NUMBER1))
    {
        DL_ADC_clearInterruptStatus(APP_ADC_INST, DL_ADC_INT_NUMBER1);
        App_Status.conversionDone = true;
    }
}

/* ========================================================================== */
/*                 Test/Debug/Other Sections                                  */
/* ========================================================================== */
