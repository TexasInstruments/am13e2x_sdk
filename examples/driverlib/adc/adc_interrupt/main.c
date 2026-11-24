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

#define APP_ADC_NUM_ITERATIONS (10U) /* Number of iterations to perform */
#define APP_ADC_TIMEOUT_COUNT  (3U)  /* Simple loop‑counter timeout     */

/* ========================================================================== */
/*                 Private Typedefs                                           */
/* ========================================================================== */

typedef struct
{
    uint32_t errorCount;

    /* Section 1 – normal interrupt (ADC0 INT1) */
    bool adc0IsIntReceived;

    /* Section 2 – normal (ADC0 INT2) and early (ADC1 INT1) */
    bool adc0IsNormalIntReceived; /* ADC0 INT2 */
    bool adc1IsEarlyIntReceived;  /* ADC1 INT1 */

    /* Section 3 – continue‑to‑interrupt (ADC0 INT3) */
    uint32_t adc0ContinueCount;

    /* Result storage */
    uint16_t adc0FinalResult;  /* Section 1 */
    uint16_t adc0NormalResult; /* Section 2 */

    /* Time‑stamp storage for Section 2 */
    uint32_t adc0InitTimeStamp;
    uint32_t adc1InitTimeStamp;
    uint32_t adc0NormalTimeStamp;
    uint32_t adc1EarlyTimeStamp;

    /* Status storage for logging */
    uint16_t sec1Results[APP_ADC_NUM_ITERATIONS];
    bool     sec1Timeout[APP_ADC_NUM_ITERATIONS];
    bool     sec2EarlyTimeout[APP_ADC_NUM_ITERATIONS];
    bool     sec2NormalTimeout[APP_ADC_NUM_ITERATIONS];
    uint32_t sec2EarlyCycles[APP_ADC_NUM_ITERATIONS];
    uint32_t sec2NormalCycles[APP_ADC_NUM_ITERATIONS];
    uint16_t sec2NormalResults[APP_ADC_NUM_ITERATIONS];
    bool     sec3Pass;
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
    LOG("\r\n[EXAMPLE]: adc_interrupt");
    LOG("\r\n[TYPE]:    Peripheral_functionality");
    LOG("\r\n[ABOUT]:   Demonstrate ADC interrupts");
    LOG("\r\n           ");
    LOG("\r\n[REQUIREMENTS]: ");
    LOG("\r\n    Analog signal input to ADC pin");
    LOG("\r\n=============================================");
    LOG("\r\n");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n[ADC] configurations");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n  Instance  : APP_ADC0");
    LOG("\r\n    Sequencers  : 2");
    LOG("\r\n    SEQ1        :");
    LOG("\r\n      SOCs      : SOC0 - same channel as SOC1");
    LOG("\r\n    SEQ2        :");
    LOG("\r\n      SOCs      : SOC1 - same channel as SOC0");
    LOG("\r\n    Interrupts  : ");
    LOG("\r\n      INT1      : Enabled");
    LOG("\r\n      INT2      : Enabled");
    LOG("\r\n      INT3      : Enabled. With Continuous mode");
    LOG("\r\n");
    LOG("\r\n  Instance  : APP_ADC1");
    LOG("\r\n    Sequencers  : 1");
    LOG("\r\n    SEQ1        :");
    LOG("\r\n      SOCs      : SOC0 - different channel from APP_ADC0");
    LOG("\r\n    Interrupts  : ");
    LOG("\r\n      Offset    : 2 (early interrupt)");
    LOG("\r\n      INT1      : Enabled");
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
    LOG("\r\n    SYSCTL");
    LOG("\r\n      TBCLK     : Disabled. To be enabled in app");
    LOG("\r\n");
    LOG("\r\n    INTERRUPTS");
    LOG("\r\n      Instance  : APP_ADC0_INT1_INT");
    LOG("\r\n        Source  : ADC0 INT1");
    LOG("\r\n        Handler : APP_ADC0_INT1_INT_Handler");
    LOG("\r\n");
    LOG("\r\n      Instance  : APP_ADC0_INT2_INT");
    LOG("\r\n        Source  : ADC0 INT2");
    LOG("\r\n        Handler : APP_ADC0_INT2_INT_Handler");
    LOG("\r\n");
    LOG("\r\n      Instance  : APP_ADC0_INT3_INT");
    LOG("\r\n        Source  : ADC0 INT3");
    LOG("\r\n        Handler : APP_ADC0_INT3_INT_Handler");
    LOG("\r\n");
    LOG("\r\n      Instance  : APP_ADC1_INT1_INT");
    LOG("\r\n        Source  : ADC1 INT1");
    LOG("\r\n        Handler : APP_ADC1_INT1_INT_Handler");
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

    /* Log Section 1 results and timeouts */
    uint32_t i;
    for (i = 0U; i < APP_ADC_NUM_ITERATIONS; ++i)
    {
        LOG("\r\n\r\n SECTION-1 Iteration %u", (unsigned)(i + 1U));
        if (status->sec1Timeout[i])
        {
            LOG("\r\n   ADC timed‑out or no final result");
        }
        else
        {
            LOG("\r\n   ADC0 Final Result – SOC0 = %u", (unsigned)status->sec1Results[i]);
        }
    }

    /* Log Section 2 results, timeouts, and timing comparisons */
    for (i = 0U; i < APP_ADC_NUM_ITERATIONS; ++i)
    {
        LOG("\r\n\r\n SECTION-2 Iteration %u", (unsigned)(i + 1U));
        if (status->sec2EarlyTimeout[i])
        {
            LOG("\r\n   [ERROR] Early interrupt (ADC1) never arrived");
        }
        if (status->sec2NormalTimeout[i])
        {
            LOG("\r\n   [ERROR] Normal interrupt (ADC0) never arrived");
        }
        if (!status->sec2EarlyTimeout[i] && !status->sec2NormalTimeout[i])
        {
            uint32_t sec2EarlyCycles  = status->sec2EarlyCycles[i];
            uint32_t sec2NormalCycles = status->sec2NormalCycles[i];
            LOG("\r\n   ADC1 Early Cycles  = %u", (unsigned)sec2EarlyCycles);
            LOG("\r\n   ADC0 Normal Cycles = %u", (unsigned)sec2NormalCycles);
            if (sec2EarlyCycles < sec2NormalCycles)
            {
                LOG("\r\n   PASS – early interrupt arrived before normal interrupt");
            }
            else
            {
                LOG("\r\n   FAIL – early interrupt NOT earlier than normal");
            }
            LOG("\r\n   ADC0 Normal Result = %u", (unsigned)status->sec2NormalResults[i]);
        }
    }

    /* Log Section 3 results */
    LOG("\r\n\r\n SECTION-3");
    if (status->sec3Pass)
    {
        LOG("\r\n   PASS – %u continue‑interrupts received", (unsigned)status->adc0ContinueCount);
    }
    else
    {
        LOG("\r\n   [ERROR] FAIL – expected %u interrupts, got %u", (unsigned)APP_ADC_NUM_ITERATIONS,
            (unsigned)status->adc0ContinueCount);
    }
    LOG("\r\n=============================================");
}

int main()
{
    Device_Init();
    SYSCFG_DL_init();

    App_Log_ExampleInfo();
    LOG("\r\n [START]: adc_interrupt example started...");

    App_Status.errorCount = 0;

    uint32_t idx;
    for (idx = 0U; idx < APP_ADC_NUM_ITERATIONS; ++idx)
    {
        App_Status.sec1Results[idx]       = 0U;
        App_Status.sec1Timeout[idx]       = false;
        App_Status.sec2EarlyTimeout[idx]  = false;
        App_Status.sec2NormalTimeout[idx] = false;
        App_Status.sec2EarlyCycles[idx]   = 0U;
        App_Status.sec2NormalCycles[idx]  = 0U;
        App_Status.sec2NormalResults[idx] = 0U;
    }
    App_Status.sec3Pass = false;

    uint32_t i, timeout;

    /* Power-up adc converter cores */
    DL_ADC_powerUp(APP_ADC0_INST);
    DL_ADC_powerUp(APP_ADC1_INST);
    DEVICE_DELAY_US(5000); /* Internal Reference Mode */

    /* SECTION 1 - Normal Result Interrupt (ADC0) */
    for (i = 0U; i < APP_ADC_NUM_ITERATIONS; ++i)
    {
        App_Status.adc0IsIntReceived = false;

        /* Trigger SEQ1 so that it forces SOC0 */
        DL_ADC_forceSequencer(APP_ADC0_INST, DL_ADC_SEQ_NUMBER1);

        timeout = APP_ADC_TIMEOUT_COUNT;
        while (!App_Status.adc0IsIntReceived && (timeout > 0U))
        {
            DL_Common_delayCycles(100);
            --timeout;
        }

        if (App_Status.adc0IsIntReceived)
        {
            App_Status.sec1Results[i] = App_Status.adc0FinalResult;
        }
        else
        {
            App_Status.sec1Timeout[i] = true;
            App_Status.errorCount++;
        }
    }

    /* SECTION 2 - Measure delay between early interrupt (ADC0) and normal interrupt (ADC1)*/
    for (i = 0U; i < APP_ADC_NUM_ITERATIONS; ++i)
    {
        App_Status.adc0IsNormalIntReceived = false;
        App_Status.adc1IsEarlyIntReceived  = false;
        App_Status.adc0NormalResult        = 0;
        App_Status.adc0InitTimeStamp       = 0;
        App_Status.adc1InitTimeStamp       = 0;
        App_Status.adc0NormalTimeStamp     = 0;
        App_Status.adc1EarlyTimeStamp      = 0;

        /* Start both converters back‑to‑back */
        App_Status.adc0InitTimeStamp = Arch_Counter_Read32();
        DL_ADC_forceSequencer(APP_ADC0_INST, DL_ADC_SEQ_NUMBER1);
        App_Status.adc1InitTimeStamp = Arch_Counter_Read32();
        DL_ADC_forceSequencer(APP_ADC1_INST, DL_ADC_SEQ_NUMBER1);

        /* Wait for early result (ADC1) */
        timeout = APP_ADC_TIMEOUT_COUNT;
        while (!App_Status.adc1IsEarlyIntReceived && (timeout > 0U))
        {
            DL_Common_delayCycles(10);
            --timeout;
        }
        if (!App_Status.adc1IsEarlyIntReceived)
        {
            App_Status.sec2EarlyTimeout[i] = true;
            App_Status.errorCount++;
        }

        /* Wait for final result (ADC0) */
        timeout = APP_ADC_TIMEOUT_COUNT;
        while (!App_Status.adc0IsNormalIntReceived && (timeout > 0U))
        {
            DL_Common_delayCycles(100);
            --timeout;
        }
        if (!App_Status.adc0IsNormalIntReceived)
        {
            App_Status.sec2NormalTimeout[i] = true;
            App_Status.errorCount++;
        }

        /* Compute the cycle count for each ADC instance */
        /* Read the volatile timestamps into temporary variables */
        uint32_t earlyTimeStamp      = App_Status.adc1EarlyTimeStamp;
        uint32_t earlyInitTimeStamp  = App_Status.adc1InitTimeStamp;
        uint32_t normalTimeStamp     = App_Status.adc0NormalTimeStamp;
        uint32_t normalInitTimeStamp = App_Status.adc0InitTimeStamp;

        uint32_t earlyCycles  = earlyTimeStamp - earlyInitTimeStamp;
        uint32_t normalCycles = normalTimeStamp - normalInitTimeStamp;

        /* Store timing data */
        App_Status.sec2EarlyCycles[i]   = earlyCycles;
        App_Status.sec2NormalCycles[i]  = normalCycles;
        App_Status.sec2NormalResults[i] = App_Status.adc0NormalResult;

        if (earlyCycles >= normalCycles)
        {
            App_Status.errorCount++;
        }
    }

    /* SECTION 3 - Continue-to-interrupt (ADC0)*/
    App_Status.adc0ContinueCount = 0U;
    for (i = 0U; i < APP_ADC_NUM_ITERATIONS; ++i)
    {
        DL_ADC_forceSequencer(APP_ADC0_INST, DL_ADC_SEQ_NUMBER2);
        DL_Common_delayCycles(100);
    }

    if (App_Status.adc0ContinueCount == APP_ADC_NUM_ITERATIONS)
    {
        App_Status.sec3Pass = true;
    }
    else
    {
        App_Status.errorCount++;
    }

    /* Power‑down both the converters */
    DL_ADC_powerDown(APP_ADC0_INST);
    DL_ADC_disablePower(APP_ADC0_INST);
    DL_ADC_powerDown(APP_ADC1_INST);
    DL_ADC_disablePower(APP_ADC1_INST);

    App_Log_Status(&App_Status);
    LOG("\r\n [END] adc_interrupt example completed!");

    return 0;
}

/* ========================================================================== */
/*                 Private Functions                                          */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Callback Handlers                                  */
/* ========================================================================== */

void APP_ADC0_INT1_INT_Handler(void)
{
    if (DL_ADC_getInterruptResultReadyStatus(APP_ADC0_INST, DL_ADC_INT_NUMBER1))
    {
        DL_ADC_clearInterruptStatus(APP_ADC0_INST, DL_ADC_INT_NUMBER1);
        App_Status.adc0IsIntReceived = true;

        App_Status.adc0FinalResult = DL_ADC_readResult(APP_ADC0_RESULT_INST, APP_ADC0_SOC0);
    }
}

void APP_ADC0_INT2_INT_Handler(void)
{
    App_Status.adc0NormalTimeStamp = Arch_Counter_Read32();

    if (DL_ADC_getInterruptResultReadyStatus(APP_ADC0_INST, DL_ADC_INT_NUMBER2))
    {
        DL_ADC_clearInterruptStatus(APP_ADC0_INST, DL_ADC_INT_NUMBER2);
        App_Status.adc0IsNormalIntReceived = true;

        App_Status.adc0NormalResult = DL_ADC_readResult(APP_ADC0_RESULT_INST, APP_ADC0_SOC0);
    }
}

void APP_ADC0_INT3_INT_Handler(void)
{
    /* Interrupt flag need not be cleared in continuous mode */
    ++App_Status.adc0ContinueCount;
}

void APP_ADC1_INT1_INT_Handler(void)
{
    App_Status.adc1EarlyTimeStamp = Arch_Counter_Read32();

    DL_ADC_clearInterruptStatus(APP_ADC1_INST, DL_ADC_INT_NUMBER1);
    App_Status.adc1IsEarlyIntReceived = true;
}

/* ========================================================================== */
/*                 Test/Debug/Other Sections                                  */
/* ========================================================================== */
