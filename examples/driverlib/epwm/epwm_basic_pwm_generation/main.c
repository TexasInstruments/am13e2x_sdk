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
#include "dl_epwm.h"

/* Syscfg includes */
#include "ti_sdk_dl_config.h"

/* ========================================================================== */
/*                 Private Definitions and Macros                             */
/* ========================================================================== */

#define APP_MODULATION_STEPS      (20U)
#define APP_DUTY_MIN              (0.05f)
#define APP_DUTY_MAX              (0.95f)
#define APP_TOLERANCE_PERCENT     (3.0f)
#define APP_ECAP_COUNTER_FREQ_MHZ (250U)
#define APP_PWM_COUNTER_FREQ_MHZ  (250U)
#define APP_WAIT_TIME_US          (2U * 1000000)

/* ========================================================================== */
/*                 Private Typedefs                                           */
/* ========================================================================== */

typedef struct
{
    uint32_t errorCount;
    uint32_t setPeriodNanoSeconds[APP_MODULATION_STEPS];
    float    setDutyPercent[APP_MODULATION_STEPS];
    uint32_t measuredPeriodNanoSeconds[APP_MODULATION_STEPS];
    float    measuredDutyPercent[APP_MODULATION_STEPS];
    uint32_t periodErrorCount;
    uint32_t dutyErrorCount;
    bool     isTestFail[APP_MODULATION_STEPS];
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
    LOG("\r\n[EXAMPLE]: epwm_basic_pwm_generation");
    LOG("\r\n[TYPE]:    Peripheral_functionality");
    LOG("\r\n[ABOUT]:   EPWM generation and modulation");
    LOG("\r\n           ");
    LOG("\r\n[REQUIREMENTS]: ");
    LOG("\r\n    Monitor EPWM4 channel 1A on scope/logic analyzer");
    LOG("\r\n=============================================");
    LOG("\r\n");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n[EPWM] configurations");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n  Instance          : EPWM4");
    LOG("\r\n    Channel Enabled : 1A");
    LOG("\r\n");
    LOG("\r\n    Time Base");
    LOG("\r\n      TB Clk        : 250MHz");
    LOG("\r\n      Counter Mode  : UpCount");
    LOG("\r\n      PRD (initial) : 2499. Freq: 100KHz");
    LOG("\r\n");
    LOG("\r\n    CMPA (initial)  : 624 cycles / 25%%");
    LOG("\r\n    Actions 1A      : High on Zero. Low on CMPA hit");
    LOG("\r\n");
    LOG("\r\n    Deadband        : Unused");
    LOG("\r\n    TripZone        : Unused");
    LOG("\r\n    Interrupt");
    LOG("\r\n      Source        : Ctr=Zero event");
    LOG("\r\n      Period        : Every 1 event");
    LOG("\r\n");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n[ECAP] configurations");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n  Instance  : APP_ECAP_PWMA_CAPTURE");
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
    LOG("\r\n    Src         : GPIO - of EPWM4 1A");
    LOG("\r\n    Dest        : ECAP - APP_ECAP_PWMA_CAPTURE");
    LOG("\r\n");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n[SoC] configurations");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n    SYSCTL");
    LOG("\r\n      TBCLK     : Disabled. To be enabled in app");
    LOG("\r\n");
    LOG("\r\n    INTERRUPTS");
    LOG("\r\n      Instance  : APP_ECAP_PWMA_CAPTURE_INT");
    LOG("\r\n        Source  : ECAP");
    LOG("\r\n        Handler : APP_ECAP_PWMA_CAPTURE_INT_Handler");
    LOG("\r\n        Priority: Default");
    LOG("\r\n      Instance  : EPWM4_INT");
    LOG("\r\n        Source  : EPWM4");
    LOG("\r\n        Handler : EPWM4_IRQHandler");
    LOG("\r\n        Priority: Default");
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
    LOG("\r\n Minimum Duty           : %f", (double)APP_DUTY_MIN);
    LOG("\r\n Maximum Duty           : %f", (double)APP_DUTY_MAX);
    LOG("\r\n Modulation steps       : %d", APP_MODULATION_STEPS);
    LOG("\r\n Tolerance              : ±%.1f %%", (double)APP_TOLERANCE_PERCENT);
    LOG("\r\n");
    for (uint32_t i = 0; i < APP_MODULATION_STEPS; i++)
    {
        LOG("\r\n   Set PWM Period (ns)          : %.3f ", (double)status->setPeriodNanoSeconds[i]);
        LOG("\r\n   Set PWM Duty (percent)       : %.1f %%", (double)status->setDutyPercent[i]);
        LOG("\r\n   Measured Period (ns)         : %.3f ", (double)status->measuredPeriodNanoSeconds[i]);
        LOG("\r\n   Measured Duty (percent)      : %.1f %%", (double)status->measuredDutyPercent[i]);
        LOG("\r\n   Status                       : %s", (status->isTestFail[i]) ? "FAIL" : "PASS");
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
    LOG("\r\n [START]: epwm_basic_pwm_generation example started...");

    App_Status.errorCount = 0;

    App_Status.periodErrorCount = 0;
    App_Status.dutyErrorCount   = 0;
    App_Status.currentTestCase  = APP_MODULATION_STEPS; /*Invalidate*/

    /* Initialize the period and duty to be set */
    uint32_t i;
    for (i = 0; i < APP_MODULATION_STEPS; i++)
    {
        /* Fixed 100kHz */
        App_Status.setPeriodNanoSeconds[i] = 10000;

        /* Sweep duty cycle from MIN to MAX */
        App_Status.setDutyPercent[i]  = (APP_DUTY_MIN) + ((i * (APP_DUTY_MAX - APP_DUTY_MIN)) / APP_MODULATION_STEPS);
        App_Status.setDutyPercent[i] *= 100.0f;

        /* Initialize measured values */
        App_Status.measuredPeriodNanoSeconds[i] = 0;
        App_Status.measuredDutyPercent[i]       = 0;

        App_Status.isTestFail[i] = false;
    }

    DL_SYSCTL_resetPeripheral(DL_SYSCTL_RESET_EPWM4);
    DL_SYSCTL_enablePower(DL_SYSCTL_PWREN_EPWM4);
    DL_Common_delayCycles(100U);

    /* Enable internal loopback for verification
       Monitor the EPWM4 1A pin using GPIO. Enable IOMUX INENA in order to loopback EPWM signal to GPIO.*/
    DL_GPIO_initPeripheralOutputFunction(IOMUX_PINCM_PA18, IOMUX_PA18_ETPWM4_1A);
    DL_GPIO_setInputEnableBit(IOMUX_PINCM_PA18, DL_GPIO_INPUT_ENABLE);

    /* UP COUNT MODE */
    DL_EPWM_setClockPrescaler((EPWM_Regs *)ETPWM4_BASE, DL_EPWM_CLOCK_DIVIDER_1, DL_EPWM_HS_CLOCK_DIVIDER_1);
    DL_EPWM_setTimeBaseCounterMode((EPWM_Regs *)ETPWM4_BASE, DL_EPWM_TIME_BASE_COUNT_MODE_UP);

    /* Initial waveform (100kHz / 25% duty) */
    DL_EPWM_setTimeBasePeriod((EPWM_Regs *)ETPWM4_BASE, 2499);
    DL_EPWM_setCounterCompareValue((EPWM_Regs *)ETPWM4_BASE, DL_EPWM_COUNTER_COMPARE_MODULE_A, 624);

    /* Shadow-load period/CMPA at TBCTR=0 */
    DL_EPWM_setPeriodLoadMode((EPWM_Regs *)ETPWM4_BASE, DL_EPWM_PERIOD_LOAD_MODE_SHADOW_LOAD);
    DL_EPWM_selectPeriodLoadEvent((EPWM_Regs *)ETPWM4_BASE, DL_EPWM_PERIOD_SHADOW_LOAD_MODE_COUNTER_ZERO);
    DL_EPWM_setCounterCompareShadowLoadMode((EPWM_Regs *)ETPWM4_BASE, DL_EPWM_COUNTER_COMPARE_MODULE_A,
                                            DL_EPWM_COUNTER_COMPARE_LOAD_MODE_ON_CNTR_ZERO);

    /* Duty cycle PWM on 1A: High at Zero, Low on CMPA hit. */
    DL_EPWM_setActionQualifierAction((EPWM_Regs *)ETPWM4_BASE, DL_EPWM_ACTION_QUALIFIER_OUTPUT_MODULE_A,
                                     DL_EPWM_ACTION_QUALIFIER_OUTPUT_HIGH,
                                     DL_EPWM_ACTION_QUALIFIER_OUTPUT_EVENT_TIMEBASE_ZERO);
    DL_EPWM_setActionQualifierAction((EPWM_Regs *)ETPWM4_BASE, DL_EPWM_ACTION_QUALIFIER_OUTPUT_MODULE_A,
                                     DL_EPWM_ACTION_QUALIFIER_OUTPUT_LOW,
                                     DL_EPWM_ACTION_QUALIFIER_OUTPUT_EVENT_TIMEBASE_UP_CMPA);

    /* Interrupt on every Zero event to drive the duty cycle sweep, handled in EPWM4_IRQHandler.
       setInterruptSource() and enableInterrupt() both read-modify-write the same ETSEL register
       back-to-back; without a barrier between them first call's write is silently lost. */
    DL_EPWM_setInterruptSource((EPWM_Regs *)ETPWM4_BASE, DL_EPWM_INT_TBCTR_ZERO);
    __DSB();
    __ISB();
    DL_EPWM_enableInterrupt((EPWM_Regs *)ETPWM4_BASE);
    DL_EPWM_setInterruptEventCount((EPWM_Regs *)ETPWM4_BASE, 1U);
    NVIC_EnableIRQ(EPWM4_INT_IRQn);

    /* Enable ECAP timestamp capture */
    DL_ECAP_startCounter(APP_ECAP_PWMA_CAPTURE_INST);
    DL_ECAP_enableTimeStampCapture(APP_ECAP_PWMA_CAPTURE_INST);

    /* Enable TBCLKSYNC (global time base clock enable shared by MCPWM and EPWM).
      This lets EPWM4's Time Base Counter run with the settings configured above. PWM gets generated.*/
    DL_MCPWM_enableTBCLK();
    DEVICE_DELAY_US(APP_WAIT_TIME_US);

    for (uint32_t i = 0; i < APP_MODULATION_STEPS; i++)
    {
        /* Set the test case to be executed.
           EPWM4_IRQHandler updates/modulates the PWM duty cycle */
        App_Status.currentTestCase = i;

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
    LOG("\r\n [END] epwm_basic_pwm_generation example completed!");

    return 0;
}

/* ========================================================================== */
/*                 Private Functions                                          */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Callback Handlers                                  */
/* ========================================================================== */

void EPWM4_IRQHandler()
{
    /* Take snapshot of current test case index in a local variable of this ISR
    and use it to get the period and duty to be set */
    uint8_t currentTestCase = App_Status.currentTestCase;

    if (currentTestCase < APP_MODULATION_STEPS)
    {
        uint32_t setPeriodNanoSeconds = App_Status.setPeriodNanoSeconds[currentTestCase];
        float    setDutyPercent       = App_Status.setDutyPercent[currentTestCase];

        /* Set period and compare value for duty cycle*/
        uint16_t tbprd = (uint16_t)(((setPeriodNanoSeconds * APP_PWM_COUNTER_FREQ_MHZ) / 1000) - 1);

        uint16_t cmpa = (uint16_t)((setDutyPercent / 100) * tbprd);

        DL_EPWM_setTimeBasePeriod((EPWM_Regs *)ETPWM4_BASE, tbprd);
        DL_EPWM_setCounterCompareValue((EPWM_Regs *)ETPWM4_BASE, DL_EPWM_COUNTER_COMPARE_MODULE_A, cmpa);
    }

    /* Clear interrupt flag */
    DL_EPWM_clearEventTriggerInterruptFlag((EPWM_Regs *)ETPWM4_BASE);
}

void APP_ECAP_PWMA_CAPTURE_INT_Handler()
{
    uint32_t cap1, cap2, cap3;
    uint32_t capPeriod, capHigh, capLow;
    float    capDuty;

    /* Read timestamps */
    cap1 = DL_ECAP_getEventTimeStamp(APP_ECAP_PWMA_CAPTURE_INST, DL_ECAP_EVENT_1);
    cap2 = DL_ECAP_getEventTimeStamp(APP_ECAP_PWMA_CAPTURE_INST, DL_ECAP_EVENT_2);
    cap3 = DL_ECAP_getEventTimeStamp(APP_ECAP_PWMA_CAPTURE_INST, DL_ECAP_EVENT_3);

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
    uint8_t currentTestCase = App_Status.currentTestCase;
    if (currentTestCase < APP_MODULATION_STEPS)
    {
        App_Status.measuredPeriodNanoSeconds[currentTestCase] = capPeriod * (1000U / APP_ECAP_COUNTER_FREQ_MHZ);
        App_Status.measuredDutyPercent[currentTestCase]       = capDuty;
    }

    DL_ECAP_clearInterrupt(APP_ECAP_PWMA_CAPTURE_INST, DL_ECAP_ISR_SOURCE_CEVT1 | DL_ECAP_ISR_SOURCE_CEVT2 |
                                                           DL_ECAP_ISR_SOURCE_CEVT3 | DL_ECAP_ISR_SOURCE_CEVT4 |
                                                           DL_ECAP_ISR_SOURCE_CTROVF);

    DL_ECAP_clearGlobalInterrupt(APP_ECAP_PWMA_CAPTURE_INST);
}

/* ========================================================================== */
/*                 Test/Debug/Other Sections                                  */
/* ========================================================================== */
