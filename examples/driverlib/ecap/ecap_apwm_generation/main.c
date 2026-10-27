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

#define APP_NUM_TEST_CASES        (10)
#define APP_TOLERANCE_PERCENT     (5.0f)
#define APP_ECAP_COUNTER_FREQ_MHZ (250U)
#define APP_PWM_COUNTER_FREQ_MHZ  (250U)
#define APP_WAIT_TIME_US          (2U * 1000000)

/* ========================================================================== */
/*                 Private Typedefs                                           */
/* ========================================================================== */

typedef struct
{
    uint32_t      errorCount;
    uint32_t      setFrequencyHz[APP_NUM_TEST_CASES];
    float         setDutyPercent[APP_NUM_TEST_CASES];
    uint32_t      measuredPeriodNanoSeconds[APP_NUM_TEST_CASES];
    float         measuredDutyPercent[APP_NUM_TEST_CASES];
    uint32_t      periodErrorCount;
    uint32_t      dutyErrorCount;
    bool          iterationPassed[APP_NUM_TEST_CASES];
    uint8_t       currentTestCase;
    volatile bool captureComplete;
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
    LOG("\r\n[EXAMPLE]: ecap_apwm_generation");
    LOG("\r\n[TYPE]:    Peripheral_functionality");
    LOG("\r\n[ABOUT]:   Generate and verify APWM from eCAP");
    LOG("\r\n           APP_ECAP_APWM -> OutputXBar -> APP_ECAP_CAPTURE");
    LOG("\r\n[REQUIREMENTS]: ");
    LOG("\r\n    No external connections required");
    LOG("\r\n=============================================");
    LOG("\r\n");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n[ECAP] configurations");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n  Instance  : APP_ECAP_APWM");
    LOG("\r\n    Mode        : APWM");
    LOG("\r\n    Clk         : 250MHz");
    LOG("\r\n    Period      : 19999 (10KHz initial)");
    LOG("\r\n    Compare     : 5000 (25%% duty initial)");
    LOG("\r\n");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n[ECAP] configurations");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n  Instance  : APP_ECAP_CAPTURE");
    LOG("\r\n    Input       : APP_INPUTXBAR");
    LOG("\r\n    Mode        : Capture");
    LOG("\r\n    Clk         : 250MHz");
    LOG("\r\n    Edges       : R F R");
    LOG("\r\n    Interrupt   : On event3");
    LOG("\r\n");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n[OUTPUTXBAR] configurations");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n  Instance  : APP_OUTPUTXBAR");
    LOG("\r\n    Src         : ECAP - APP_ECAP_APWM");
    LOG("\r\n    Dest        : ECAP - APP_ECAP_CAPTURE");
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
    LOG("\r\n Total test cases       : %d", APP_NUM_TEST_CASES);
    LOG("\r\n Tolerance              : ±%.1f %%", (double)APP_TOLERANCE_PERCENT);
    for (uint32_t i = 0; i < APP_NUM_TEST_CASES; i++)
    {
        LOG("\r\n   Set Frequency (Hz)           : %d", (int)status->setFrequencyHz[i]);
        LOG("\r\n   Set Duty (percent)           : %.1f %%", (double)status->setDutyPercent[i]);
        LOG("\r\n   Measured Period (ns)         : %lu", status->measuredPeriodNanoSeconds[i]);
        LOG("\r\n   Measured Duty (percent)      : %.1f %%", (double)status->measuredDutyPercent[i]);
        LOG("\r\n   Status                       : %s", (status->iterationPassed[i]) ? "PASS" : "FAIL");
        LOG("\r\n");
    }
    LOG("\r\n Cases with period Error  : %lu", status->periodErrorCount);
    LOG("\r\n Cases with duty Error    : %lu", status->dutyErrorCount);
    LOG("\r\n=============================================");
}

int main()
{
    Device_Init();
    SYSCFG_DL_init();

    App_Log_ExampleInfo();
    LOG("\r\n [START]: ecap_apwm_generation example started...");

    App_Status.errorCount       = 0;
    App_Status.periodErrorCount = 0;
    App_Status.dutyErrorCount   = 0;
    App_Status.currentTestCase  = 0;
    uint32_t testIndex          = 0;

    /* Test Case 0: 10kHz, 25% duty */
    App_Status.setFrequencyHz[testIndex] = 10000U;
    App_Status.setDutyPercent[testIndex] = 25.0f;
    testIndex++;

    /* Test Case 1: 10kHz, 50% duty */
    App_Status.setFrequencyHz[testIndex] = 10000U;
    App_Status.setDutyPercent[testIndex] = 50.0f;
    testIndex++;

    /* Test Case 2: 10kHz, 75% duty */
    App_Status.setFrequencyHz[testIndex] = 10000U;
    App_Status.setDutyPercent[testIndex] = 75.0f;
    testIndex++;

    /* Test Case 3: 20kHz, 30% duty */
    App_Status.setFrequencyHz[testIndex] = 20000U;
    App_Status.setDutyPercent[testIndex] = 30.0f;
    testIndex++;

    /* Test Case 4: 5kHz, 60% duty */
    App_Status.setFrequencyHz[testIndex] = 5000U;
    App_Status.setDutyPercent[testIndex] = 60.0f;
    testIndex++;

    /* Test Case 5: 50kHz, 40% duty */
    App_Status.setFrequencyHz[testIndex] = 50000U;
    App_Status.setDutyPercent[testIndex] = 40.0f;
    testIndex++;

    /* Test Case 6: 1kHz, 10% duty (low duty cycle) */
    App_Status.setFrequencyHz[testIndex] = 1000U;
    App_Status.setDutyPercent[testIndex] = 10.0f;
    testIndex++;

    /* Test Case 7: 1kHz, 90% duty (high duty cycle) */
    App_Status.setFrequencyHz[testIndex] = 1000U;
    App_Status.setDutyPercent[testIndex] = 90.0f;
    testIndex++;

    /* Test Case 8: 100kHz, 33% duty (high frequency) */
    App_Status.setFrequencyHz[testIndex] = 100000U;
    App_Status.setDutyPercent[testIndex] = 33.0f;
    testIndex++;

    /* Test Case 9: 2.5kHz, 55% duty */
    App_Status.setFrequencyHz[testIndex] = 2500U;
    App_Status.setDutyPercent[testIndex] = 55.0f;
    testIndex++;

    for (uint32_t i = 0; i < APP_NUM_TEST_CASES; i++)
    {
        App_Status.measuredPeriodNanoSeconds[i] = 0;
        App_Status.measuredDutyPercent[i]       = 0;
        App_Status.iterationPassed[i]           = false;
    }

    /* Enable ECAP timestamp capture for Capture instance */
    DL_ECAP_startCounter(APP_ECAP_CAPTURE_INST);
    DL_ECAP_enableTimeStampCapture(APP_ECAP_CAPTURE_INST);

    for (uint32_t i = 0; i < APP_NUM_TEST_CASES; i++)
    {
        /* Stop APWM counter before reconfiguration */
        DL_ECAP_stopCounter(APP_ECAP_APWM_INST);

        App_Status.currentTestCase = i;
        App_Status.captureComplete = false;

        /* Configure APWM period and compare for desired frequency and duty cycle */
        uint32_t ecapPeriod  = (APP_ECAP_COUNTER_FREQ_MHZ * 1000000U / App_Status.setFrequencyHz[i]) - 1;
        uint32_t ecapCompare = (uint32_t)((App_Status.setDutyPercent[i] / 100.0f) * (ecapPeriod + 1U));

        DL_ECAP_setAPWMPeriod(APP_ECAP_APWM_INST, ecapPeriod);
        DL_ECAP_setAPWMCompare(APP_ECAP_APWM_INST, ecapCompare);

        /* Start APWM counter after reconfiguration */
        DL_ECAP_startCounter(APP_ECAP_APWM_INST);
        DEVICE_DELAY_US(1U);

        /* Wait for capture interrupt to complete measurement */
        uint32_t timeoutCount = 0;
        while (!App_Status.captureComplete && timeoutCount < 100000)
        {
            timeoutCount++;
            DEVICE_DELAY_US(10);
        }

        if (!App_Status.captureComplete)
        {
            App_Status.errorCount++;
            App_Status.iterationPassed[i] = false;
            continue;
        }

        /* Verify measured values against expected values */
        uint32_t expectedPeriodNs = 1000000000U / App_Status.setFrequencyHz[i];
        float    measuredPeriod   = (float)App_Status.measuredPeriodNanoSeconds[i];
        float    setPeriod        = (float)expectedPeriodNs;
        float    errorPeriodPct   = fabsf((measuredPeriod - setPeriod) / setPeriod) * 100.0f;

        float measuredDuty = App_Status.measuredDutyPercent[i];
        float setDuty      = App_Status.setDutyPercent[i];
        float errorDuty    = fabsf((measuredDuty - setDuty) / setDuty) * 100.0f;

        if ((errorPeriodPct <= APP_TOLERANCE_PERCENT) && (errorDuty <= APP_TOLERANCE_PERCENT))
        {
            App_Status.iterationPassed[i] = true;
        }
        else
        {
            App_Status.errorCount++;
            if (errorPeriodPct > APP_TOLERANCE_PERCENT)
            {
                App_Status.periodErrorCount++;
            }
            if (errorDuty > APP_TOLERANCE_PERCENT)
            {
                App_Status.dutyErrorCount++;
            }
        }
    }

    /* Disable timestamp capture and stop counters */
    DL_ECAP_disableTimeStampCapture(APP_ECAP_CAPTURE_INST);
    DL_ECAP_stopCounter(APP_ECAP_APWM_INST);
    DL_ECAP_stopCounter(APP_ECAP_CAPTURE_INST);

    App_Log_Status(&App_Status);
    LOG("\r\n [END] ecap_apwm_generation example completed!");

    return 0;
}

/* ========================================================================== */
/*                 Private Functions                                          */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Callback Handlers                                  */
/* ========================================================================== */

void APP_ECAP_CAPTURE_INT_Handler(void)
{
    uint32_t cap1, cap2, cap3;
    uint32_t capPeriod, capHigh, capLow;
    float    capDuty;

    /* Read timestamps from capture events */
    cap1 = DL_ECAP_getEventTimeStamp(APP_ECAP_CAPTURE_INST, DL_ECAP_EVENT_1);
    cap2 = DL_ECAP_getEventTimeStamp(APP_ECAP_CAPTURE_INST, DL_ECAP_EVENT_2);
    cap3 = DL_ECAP_getEventTimeStamp(APP_ECAP_CAPTURE_INST, DL_ECAP_EVENT_3);

    /* Calculate high time (First Rising edge to Falling edge) */
    if (cap2 >= cap1)
    {
        capHigh = cap2 - cap1;
    }
    else
    {
        /* Handle counter overflow */
        capHigh = (0xFFFFFFFFU - cap1) + cap2 + 1;
    }

    /* Calculate low time (Falling edge to Second Rising edge) */
    if (cap3 >= cap2)
    {
        capLow = cap3 - cap2;
    }
    else
    {
        /* Handle counter overflow */
        capLow = (0xFFFFFFFFU - cap2) + cap3 + 1;
    }

    /* Calculate total period in ECAP counter ticks */
    capPeriod = capHigh + capLow;

    /* Calculate duty cycle percentage */
    if (capPeriod > 0)
    {
        capDuty = ((float)capHigh * 100.0f) / (float)capPeriod;
    }
    else
    {
        capDuty = 0.0f;
    }

    /* Store measured period and duty cycle for current test case */
    uint8_t currentTestCase                               = App_Status.currentTestCase;
    App_Status.measuredPeriodNanoSeconds[currentTestCase] = capPeriod * (1000U / APP_ECAP_COUNTER_FREQ_MHZ);
    App_Status.measuredDutyPercent[currentTestCase]       = capDuty;
    App_Status.captureComplete                            = true;

    /* Clear all ECAP interrupts */
    DL_ECAP_clearInterrupt(APP_ECAP_CAPTURE_INST, DL_ECAP_ISR_SOURCE_CEVT1 | DL_ECAP_ISR_SOURCE_CEVT2 |
                                                      DL_ECAP_ISR_SOURCE_CEVT3 | DL_ECAP_ISR_SOURCE_CEVT4 |
                                                      DL_ECAP_ISR_SOURCE_CTROVF);

    DL_ECAP_clearGlobalInterrupt(APP_ECAP_CAPTURE_INST);
}

/* ========================================================================== */
/*                 Test/Debug/Other Sections                                  */
/* ========================================================================== */
