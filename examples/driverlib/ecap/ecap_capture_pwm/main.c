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
    uint32_t errorCount;
    uint32_t setPeriodNanoSeconds[APP_NUM_TEST_CASES];
    float    setDutyPercent[APP_NUM_TEST_CASES];
    uint32_t measuredPeriodNanoSeconds[APP_NUM_TEST_CASES];
    float    measuredDutyPercent[APP_NUM_TEST_CASES];
    uint32_t periodErrorCount;
    uint32_t dutyErrorCount;
    bool     isTestFail[APP_NUM_TEST_CASES];
    uint8_t  currentTestCase;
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
    LOG("\r\n[EXAMPLE]: ecap_capture_pwm");
    LOG("\r\n[TYPE]:    Peripheral_functionality");
    LOG("\r\n[ABOUT]:   Capture period and duty cycle of PWM");
    LOG("\r\n           PWM -> GPIO -> Ext loopback -> GPIO -> INPUTXBAR -> ECAP");
    LOG("\r\n[REQUIREMENTS]: ");
    LOG("\r\n    PWM pin to GPIO pin loopback");
    LOG("\r\n=============================================");
    LOG("\r\n");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n[ECAP] configurations");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n  Instance  : APP_ECAP");
    LOG("\r\n    Input       : APP_INPUTXBAR");
    LOG("\r\n    Mode        : Capture");
    LOG("\r\n    Clk         : 250MHz");
    LOG("\r\n    Edges       : R F R");
    LOG("\r\n    Interrupt   : On event3");
    LOG("\r\n");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n[INPUTXBAR] configurations");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n  Instance  : APP_INPUTXBAR");
    LOG("\r\n    Src         : GPIO - GPIO_CAPTURE_SIGNAL");
    LOG("\r\n    Dest        : ECAP - APP_ECAP");
    LOG("\r\n");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n[MCPWM] configurations");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n  Instance          : APP_MCPWM");
    LOG("\r\n    Channels Enabled: 1A");
    LOG("\r\n    Time Base");
    LOG("\r\n      TB Clk        : 250MHz");
    LOG("\r\n      Counter Mode  : UpCount");
    LOG("\r\n      PRD (initial) : 19999. Freq: 12.5KHz");
    LOG("\r\n    PWM 1");
    LOG("\r\n      CMPA (initial): 5000 cycles / 25%%");
    LOG("\r\n      Actions 1A    : High on Zero. Low on CMPA hit");
    LOG("\r\n");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n[GPIO] configurations");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n    Pin: GPIO_CAPTURE_SIGNAL_PIN");
    LOG("\r\n      Direction: Input");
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
        LOG("\r\n   Set PWM Period (ns)          : %.3f ", (double)status->setPeriodNanoSeconds[i]);
        LOG("\r\n   Set PWM Duty (percent)       : %.1f %", (double)status->setDutyPercent[i]);
        LOG("\r\n   Measured Period (ns)         : %.3f ", (double)status->measuredPeriodNanoSeconds[i]);
        LOG("\r\n   Measured Duty (percent)      : %.1f %", (double)status->measuredDutyPercent[i]);
        LOG("\r\n   Status                       : %s", (status->isTestFail[i]) ? "FAIL" : "PASS");
        LOG("\r\n");
    }
    LOG("\r\n Cases with period Error  : %lu", status->periodErrorCount);
    LOG("\r\n Cases with duty Error    : %lu", status->dutyErrorCount);
    LOG("\r\n=============================================");
}

void APP_ECAP_INT_Handler()
{
    uint32_t cap1, cap2, cap3;
    uint32_t capPeriod, capHigh, capLow;
    float    capDuty;

    /* Read timestamps */
    cap1 = DL_ECAP_getEventTimeStamp(APP_ECAP_INST, DL_ECAP_EVENT_1);
    cap2 = DL_ECAP_getEventTimeStamp(APP_ECAP_INST, DL_ECAP_EVENT_2);
    cap3 = DL_ECAP_getEventTimeStamp(APP_ECAP_INST, DL_ECAP_EVENT_3);

    /* Compute */
    /* Calculate high time (First Rising edge to Falling edge) */
    if (cap2 >= cap1)
    {
        capHigh = cap2 - cap1;
    }
    else
    {
        /* Handle counter overflow */
        capHigh = (0xFFFFFFFF - cap1) + cap2 + 1;
    }

    /* Calculate low time (Falling edge to Second Rising edge) */
    if (cap3 >= cap2)
    {
        capLow = cap3 - cap2;
    }
    else
    {
        /* Handle counter overflow */
        capLow = (0xFFFFFFFF - cap2) + cap3 + 1;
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

    /* Take snapshot of current test case index in a local variable of this ISR
    and use it to populate the results */
    uint8_t currentTestCase                               = App_Status.currentTestCase;
    App_Status.measuredPeriodNanoSeconds[currentTestCase] = capPeriod * (1000U / APP_ECAP_COUNTER_FREQ_MHZ);
    App_Status.measuredDutyPercent[currentTestCase]       = capDuty;

    DL_ECAP_clearInterrupt(APP_ECAP_INST, DL_ECAP_ISR_SOURCE_CEVT1 | DL_ECAP_ISR_SOURCE_CEVT2 |
                                              DL_ECAP_ISR_SOURCE_CEVT3 | DL_ECAP_ISR_SOURCE_CEVT4 |
                                              DL_ECAP_ISR_SOURCE_CTROVF);

    DL_ECAP_clearGlobalInterrupt(APP_ECAP_INST);
}

int main()
{
    Device_Init();
    SYSCFG_DL_init();

    App_Log_ExampleInfo();
    LOG("\r\n [START]: ecap_capture_pwm example started...");

    App_Status.errorCount = 0;

    App_Status.periodErrorCount = 0;
    App_Status.dutyErrorCount   = 0;
    App_Status.currentTestCase  = 0;
    uint32_t testIndex          = 0;

    /* Test Case 0: 10kHz, 25% duty */
    App_Status.setPeriodNanoSeconds[testIndex] = 10000;
    App_Status.setDutyPercent[testIndex]       = 25.0f;
    testIndex++;

    /* Test Case 1: 10kHz, 50% duty */
    App_Status.setPeriodNanoSeconds[testIndex] = 10000;
    App_Status.setDutyPercent[testIndex]       = 50.0f;
    testIndex++;

    /* Test Case 2: 10kHz, 75% duty */
    App_Status.setPeriodNanoSeconds[testIndex] = 10000;
    App_Status.setDutyPercent[testIndex]       = 75.0f;
    testIndex++;

    /* Test Case 3: 20kHz, 30% duty */
    App_Status.setPeriodNanoSeconds[testIndex] = 5000;
    App_Status.setDutyPercent[testIndex]       = 30.0f;
    testIndex++;

    /* Test Case 4: 5kHz, 60% duty */
    App_Status.setPeriodNanoSeconds[testIndex] = 20000;
    App_Status.setDutyPercent[testIndex]       = 60.0f;
    testIndex++;

    /* Test Case 5: 50kHz, 40% duty */
    App_Status.setPeriodNanoSeconds[testIndex] = 2000;
    App_Status.setDutyPercent[testIndex]       = 40.0f;
    testIndex++;

    /* Test Case 6: 1kHz, 10% duty (low duty cycle) */
    App_Status.setPeriodNanoSeconds[testIndex] = 100000;
    App_Status.setDutyPercent[testIndex]       = 10.0f;
    testIndex++;

    /* Test Case 7: 1kHz, 90% duty (high duty cycle) */
    App_Status.setPeriodNanoSeconds[testIndex] = 100000;
    App_Status.setDutyPercent[testIndex]       = 90.0f;
    testIndex++;

    /* Test Case 8: 100kHz, 33% duty (high frequency) */
    App_Status.setPeriodNanoSeconds[testIndex] = 1000;
    App_Status.setDutyPercent[testIndex]       = 33.0f;
    testIndex++;

    /* Test Case 9: 2.5kHz, 55% duty */
    App_Status.setPeriodNanoSeconds[testIndex] = 40000;
    App_Status.setDutyPercent[testIndex]       = 55.0f;
    testIndex++;

    for (uint32_t i = 0; i < APP_NUM_TEST_CASES; i++)
    {
        App_Status.measuredPeriodNanoSeconds[i] = 0;
        App_Status.measuredDutyPercent[i]       = 0;
        App_Status.isTestFail[i]                = false;
    }

    /* Enable ECAP timestamp capture */
    DL_ECAP_startCounter(APP_ECAP_INST);
    DL_ECAP_enableTimeStampCapture(APP_ECAP_INST);

    /* Enable the TBCLK (Time Base Clock) for MCPWM.
      This lets the configured MCPWM modules' Time Base Counter to run with
      the initial settings in Sysconfig. PWMs get generated.*/
    DL_MCPWM_enableTBCLK();
    DEVICE_DELAY_US(APP_WAIT_TIME_US);

    for (uint32_t i = 0; i < APP_NUM_TEST_CASES; i++)
    {
        App_Status.currentTestCase = i;

        /* Re-configure PWM */
        /* Stop PWM counter before reconfiguration */
        DL_MCPWM_setTimeBaseCounterMode(APP_MCPWM_INST, DL_MCPWM_COUNTER_MODE_STOP_FREEZE);

        /* Set period and compare value for duty cycle*/
        uint16_t tbprd = (uint16_t)(((App_Status.setPeriodNanoSeconds[i] * APP_PWM_COUNTER_FREQ_MHZ) / 1000) - 1);
        uint16_t cmpa  = (uint16_t)((App_Status.setDutyPercent[i] / 100) * tbprd);
        DL_MCPWM_setTimeBasePeriodShadow(APP_MCPWM_INST, tbprd);
        DL_MCPWM_setCounterCompareShadowValue(APP_MCPWM_INST, DL_MCPWM_COUNTER_COMPARE_1A, cmpa);

        /* Run PWM counter after reconfiguration */
        DL_MCPWM_setTimeBaseCounterMode(APP_MCPWM_INST, DL_MCPWM_COUNTER_MODE_UP);

        /* Wait for capture and measurement to complete */
        DEVICE_DELAY_US(APP_WAIT_TIME_US);

        /* Verify against expected values */
        float measuredPeriod = App_Status.measuredPeriodNanoSeconds[i];
        float setPeriod      = App_Status.setPeriodNanoSeconds[i];
        float errorPeriodPct = fabsf((measuredPeriod - setPeriod) / setPeriod) * 100.0f;

        float measuredDuty = App_Status.measuredDutyPercent[i];
        float setDuty      = App_Status.setDutyPercent[i];
        float errorDuty    = fabsf((measuredDuty - setDuty) / setDuty) * 100.0f;

        if (errorPeriodPct > APP_TOLERANCE_PERCENT)
        {
            App_Status.errorCount++;
            App_Status.periodErrorCount++;
            App_Status.isTestFail[i] = true;
        }

        if (errorDuty > APP_TOLERANCE_PERCENT)
        {
            App_Status.errorCount++;
            App_Status.dutyErrorCount++;
            App_Status.isTestFail[i] = true;
        }
    }
    DL_MCPWM_disableTBCLK();

    App_Log_Status(&App_Status);
    LOG("\r\n [END] ecap_capture_pwm example completed!");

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
