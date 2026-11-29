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
#include "dl_ecap.h"
#include "dl_xbar.h"

/* Syscfg includes */
#include "ti_sdk_dl_config.h"

/* ========================================================================== */
/*                 Private Definitions and Macros                             */
/* ========================================================================== */

#define APP_HRPWM_SWEEP_STEPS       (25U)
#define APP_HRPWM_SWEEP_START       (0U)
#define APP_HRPWM_SWEEP_INCREMENT   (10U)
#define APP_EPWM_CMP_TICKS          (624U)
#define APP_TBCLK_PERIOD_NS         (4.0f)
#define APP_HRPWM_HR_STEPS_PER_TICK (255.0f)
#define APP_TOLERANCE_PERCENT       (3.0f)
#define APP_SYSCLK_HZ               (250000000U)
#define APP_WAIT_TIME_US            (2U * 1000000U)
#define APP_HRCAP_CAL_OVERFLOW      (4294967295.0f)
#define APP_HRCAP_CAL_INV_OVERFLOW  (1.0f / APP_HRCAP_CAL_OVERFLOW)

/* ========================================================================== */
/*                 Private Typedefs                                           */
/* ========================================================================== */

typedef struct
{
    uint32_t errorCount;
    bool     hrpwmCalibrated;
    float    hrpwmScaleFactor;
    bool     hrcapCalibrated;
    float    hrcapScaleFactor;
    uint16_t hrCompValue[APP_HRPWM_SWEEP_STEPS];
    float    expectedOnTimeNs[APP_HRPWM_SWEEP_STEPS];
    float    measuredOnTimeNs[APP_HRPWM_SWEEP_STEPS];
    float    measuredPeriodNs[APP_HRPWM_SWEEP_STEPS];
    bool     isTestFail[APP_HRPWM_SWEEP_STEPS];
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
    LOG("\r\n[EXAMPLE]: epwm_hrduty");
    LOG("\r\n[TYPE]:    Multi_peripheral");
    LOG("\r\n[ABOUT]:   EPWM generation and HR modulation");
    LOG("\r\n           ");
    LOG("\r\n[REQUIREMENTS]: ");
    LOG("\r\n    Monitor EPWM4 channel 1A and 1B on scope/logic analyzer");
    LOG("\r\n=============================================");
    LOG("\r\n");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n[EPWM] configurations");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n  Instance          : EPWM4");
    LOG("\r\n    Channel Enabled : 1A, 1B");
    LOG("\r\n");
    LOG("\r\n    Time Base");
    LOG("\r\n      TB Clk        : 250MHz");
    LOG("\r\n      Counter Mode  : UpCount");
    LOG("\r\n      PRD (initial) : 2499. Freq: 100KHz");
    LOG("\r\n");
    LOG("\r\n    CMPA (initial)  : 624 cycles / 25%%");
    LOG("\r\n    Actions 1A      : High on Zero. Low on CMPA hit");
    LOG("\r\n");
    LOG("\r\n    HRPWM (1A)");
    LOG("\r\n      SFO Calibration : Run once at startup, MEP scale factor written to HRMSTEP");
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
    LOG("\r\n      Instance  : HRCAP2_INT");
    LOG("\r\n        Source  : HRCAP2 calibration done/overflow");
    LOG("\r\n        Handler : HRCAP2_IRQHandler");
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
    {
        bool  hrpwmCalibrated  = status->hrpwmCalibrated;
        float hrpwmScaleFactor = status->hrpwmScaleFactor;
        bool  hrcapCalibrated  = status->hrcapCalibrated;
        float hrcapScaleFactor = status->hrcapScaleFactor;

        LOG("\r\n HRPWM SFO calibration   : %s (scale factor=%.4f)", hrpwmCalibrated ? "COMPLETE" : "FAILED",
            (double)hrpwmScaleFactor);
        LOG("\r\n HRCAP calibration       : %s (scale factor=%.4f)", hrcapCalibrated ? "COMPLETE" : "FAILED",
            (double)hrcapScaleFactor);
    }
    LOG("\r\n Sweep steps             : %d", APP_HRPWM_SWEEP_STEPS);
    LOG("\r\n Tolerance               : +/- %.1f %%", (double)APP_TOLERANCE_PERCENT);
    LOG("\r\n");
    for (uint32_t i = 0; i < APP_HRPWM_SWEEP_STEPS; i++)
    {
        LOG("\r\n   CMPAHR                       : %d", status->hrCompValue[i]);
        LOG("\r\n   Expected On Time (ns)        : %.3f ", (double)status->expectedOnTimeNs[i]);
        LOG("\r\n   Measured On Time (ns)        : %.3f ", (double)status->measuredOnTimeNs[i]);
        LOG("\r\n   Status                       : %s", (status->isTestFail[i]) ? "FAIL" : "PASS");
        LOG("\r\n");
    }
    LOG("\r\n=============================================");
}

int main()
{
    Device_Init();
    SYSCFG_DL_init();

    App_Log_ExampleInfo();
    LOG("\r\n [START]: epwm_hrduty example started...");

    App_Status.errorCount = 0;

    App_Status.currentTestCase = APP_HRPWM_SWEEP_STEPS; /* Invalidate */

    DL_EPWM_HRCalContext App_HRCalContext;

    /* Initialize the measured values and calculate the expected values */
    for (uint32_t i = 0; i < APP_HRPWM_SWEEP_STEPS; i++)
    {
        App_Status.hrCompValue[i] = (uint16_t)(APP_HRPWM_SWEEP_START + (i * APP_HRPWM_SWEEP_INCREMENT));
        App_Status.expectedOnTimeNs[i] =
            ((float)APP_EPWM_CMP_TICKS * APP_TBCLK_PERIOD_NS) +
            (((float)App_Status.hrCompValue[i] / APP_HRPWM_HR_STEPS_PER_TICK) * APP_TBCLK_PERIOD_NS);
        App_Status.measuredOnTimeNs[i] = 0.0f;
        App_Status.measuredPeriodNs[i] = 0.0f;
        App_Status.isTestFail[i]       = false;
    }

    DL_SYSCTL_resetPeripheral(DL_SYSCTL_RESET_EPWM4);
    DL_SYSCTL_enablePower(DL_SYSCTL_PWREN_EPWM4);
    DL_Common_delayCycles(100U);

    DL_SYSCTL_resetPeripheral(DL_SYSCTL_RESET_EPWM0);
    DL_SYSCTL_enablePower(DL_SYSCTL_PWREN_EPWM0);
    DL_Common_delayCycles(100U);

    DL_SYSCTL_resetPeripheral(DL_SYSCTL_RESET_OTTO0);
    DL_SYSCTL_enablePower(DL_SYSCTL_PWREN_OTTO0);
    DL_Common_delayCycles(100U);

    /* Run SFO (Scale Factor Optimizer) calibration for HRPWM before using HR.
       The HRPWMCAL register block for EPWM4 lives at EPWM0's own base address. */
    int32_t hrCalStatus = DL_EPWM_HRPWMCALIBRATION_INCOMPLETE;
    DL_EPWM_setHRCalContextDefaultValues(&App_HRCalContext);

    while (hrCalStatus == DL_EPWM_HRPWMCALIBRATION_INCOMPLETE)
    {
        DL_EPWM_calibrateHRPWMScaleFactor((HRPWMCAL_Regs *)ETPWM0_BASE, &App_HRCalContext, &hrCalStatus);
    }

    App_Status.hrpwmCalibrated  = (hrCalStatus == DL_EPWM_HRPWMCALIBRATION_COMPLETE);
    App_Status.hrpwmScaleFactor = (float)App_HRCalContext.MEPScaleFactor;

    /* Enable internal loopback for verification
       Monitor the EPWM4 1A pin using GPIO. Enable IOMUX INENA in order to loopback EPWM signal to GPIO.*/
    DL_GPIO_initPeripheralOutputFunction(IOMUX_PINCM_PA18, IOMUX_PA18_ETPWM4_1A);
    DL_XBAR_enableRawInput(18U);
    DL_GPIO_setInputEnableBit(IOMUX_PINCM_PA18, DL_GPIO_INPUT_ENABLE);

    /* Enable internal loopback for verification
       Monitor the EPWM4 1B pin using GPIO. Enable IOMUX INENA in order to loopback EPWM signal to GPIO.*/
    DL_GPIO_initPeripheralOutputFunction(IOMUX_PINCM_PB12, IOMUX_PB12_ETPWM4_1B);
    DL_GPIO_setInputEnableBit(IOMUX_PINCM_PB12, DL_GPIO_INPUT_ENABLE);

    /* UP COUNT MODE */
    DL_EPWM_setClockPrescaler((EPWM_Regs *)ETPWM4_BASE, DL_EPWM_CLOCK_DIVIDER_1, DL_EPWM_HS_CLOCK_DIVIDER_1);
    DL_EPWM_setTimeBaseCounterMode((EPWM_Regs *)ETPWM4_BASE, DL_EPWM_TIME_BASE_COUNT_MODE_UP);

    /* Initial waveform (100kHz / 25% duty); the HR sweep rides on top of CMPA below. */
    DL_EPWM_setTimeBasePeriod((EPWM_Regs *)ETPWM4_BASE, 2499);
    DL_EPWM_setCounterCompareValue((EPWM_Regs *)ETPWM4_BASE, DL_EPWM_COUNTER_COMPARE_MODULE_A, APP_EPWM_CMP_TICKS);
    __DSB();
    __ISB();
    DL_EPWM_setCounterCompareValue((EPWM_Regs *)ETPWM4_BASE, DL_EPWM_COUNTER_COMPARE_MODULE_B, APP_EPWM_CMP_TICKS);

    /* Shadow-load period/CMPA at TBCTR=0 */
    DL_EPWM_setPeriodLoadMode((EPWM_Regs *)ETPWM4_BASE, DL_EPWM_PERIOD_LOAD_MODE_SHADOW_LOAD);
    DL_EPWM_selectPeriodLoadEvent((EPWM_Regs *)ETPWM4_BASE, DL_EPWM_PERIOD_SHADOW_LOAD_MODE_COUNTER_ZERO);
    DL_EPWM_setCounterCompareShadowLoadMode((EPWM_Regs *)ETPWM4_BASE, DL_EPWM_COUNTER_COMPARE_MODULE_A,
                                            DL_EPWM_COUNTER_COMPARE_LOAD_MODE_ON_CNTR_ZERO);

    /* Configure MEP edge/control mode and the HR shadow-load event. */
    if (App_Status.hrpwmCalibrated)
    {
        DL_EPWM_setMEPEdgeMode((EPWM_Regs *)ETPWM4_BASE, DL_EPWM_HRPWM_CHANNEL_A, DL_EPWM_HRPWM_MEP_CTRL_FALLING_EDGE);
        DL_EPWM_setMEPControlMode((EPWM_Regs *)ETPWM4_BASE, DL_EPWM_HRPWM_CHANNEL_A,
                                  DL_EPWM_HRPWM_MEP_DUTY_PERIOD_CTRL);
        DL_EPWM_setHRCounterCompareShadowLoadEvent((EPWM_Regs *)ETPWM4_BASE, DL_EPWM_HRPWM_CHANNEL_A,
                                                   DL_EPWM_HRPWM_LOAD_ON_CNTR_ZERO);
        DL_EPWM_setMEPEdgeMode((EPWM_Regs *)ETPWM4_BASE, DL_EPWM_HRPWM_CHANNEL_B, DL_EPWM_HRPWM_MEP_CTRL_FALLING_EDGE);
        DL_EPWM_setMEPControlMode((EPWM_Regs *)ETPWM4_BASE, DL_EPWM_HRPWM_CHANNEL_B,
                                  DL_EPWM_HRPWM_MEP_DUTY_PERIOD_CTRL);
        DL_EPWM_setHRCounterCompareShadowLoadEvent((EPWM_Regs *)ETPWM4_BASE, DL_EPWM_HRPWM_CHANNEL_B,
                                                   DL_EPWM_HRPWM_LOAD_ON_CNTR_ZERO);
        DL_EPWM_enableAutoConversion((EPWM_Regs *)ETPWM4_BASE);
    }

    /* Duty cycle PWM on 1A: High at Zero, Low on CMPA hit. */
    DL_EPWM_setActionQualifierAction((EPWM_Regs *)ETPWM4_BASE, DL_EPWM_ACTION_QUALIFIER_OUTPUT_MODULE_A,
                                     DL_EPWM_ACTION_QUALIFIER_OUTPUT_HIGH,
                                     DL_EPWM_ACTION_QUALIFIER_OUTPUT_EVENT_TIMEBASE_ZERO);
    __DSB();
    __ISB();
    DL_EPWM_setActionQualifierAction((EPWM_Regs *)ETPWM4_BASE, DL_EPWM_ACTION_QUALIFIER_OUTPUT_MODULE_A,
                                     DL_EPWM_ACTION_QUALIFIER_OUTPUT_LOW,
                                     DL_EPWM_ACTION_QUALIFIER_OUTPUT_EVENT_TIMEBASE_UP_CMPA);

    /* Duty cycle PWM on 1B: High at Zero, Low on CMPB hit. */
    DL_EPWM_setActionQualifierAction((EPWM_Regs *)ETPWM4_BASE, DL_EPWM_ACTION_QUALIFIER_OUTPUT_MODULE_B,
                                     DL_EPWM_ACTION_QUALIFIER_OUTPUT_HIGH,
                                     DL_EPWM_ACTION_QUALIFIER_OUTPUT_EVENT_TIMEBASE_ZERO);
    __DSB();
    __ISB();
    DL_EPWM_setActionQualifierAction((EPWM_Regs *)ETPWM4_BASE, DL_EPWM_ACTION_QUALIFIER_OUTPUT_MODULE_B,
                                     DL_EPWM_ACTION_QUALIFIER_OUTPUT_LOW,
                                     DL_EPWM_ACTION_QUALIFIER_OUTPUT_EVENT_TIMEBASE_UP_CMPB);

    /* Interrupt on every Zero event to drive the CMPAHR sweep, handled in EPWM4_IRQHandler.
       setInterruptSource() and enableInterrupt() both read-modify-write the same ETSEL register
       back-to-back; without a barrier between them the first call's write is silently lost. */
    DL_EPWM_setInterruptSource((EPWM_Regs *)ETPWM4_BASE, DL_EPWM_INT_TBCTR_ZERO);
    __DSB();
    __ISB();
    DL_EPWM_enableInterrupt((EPWM_Regs *)ETPWM4_BASE);
    DL_EPWM_setInterruptEventCount((EPWM_Regs *)ETPWM4_BASE, 1U);
    NVIC_EnableIRQ(EPWM4_INT_IRQn);

    /* Enable HRCAP high-resolution capture and run its calibration before using it to measure CMPAHR sweep */
    DL_ECAP_HRCAP_enableHighResolutionClock(HRCAP2);
    DL_ECAP_HRCAP_enableHighResolution(HRCAP2);
    DL_ECAP_HRCAP_setCalibrationPeriod(HRCAP2, APP_SYSCLK_HZ);
    DL_ECAP_HRCAP_setCalibrationMode(HRCAP2);
    DL_ECAP_HRCAP_enableCalibrationInterrupt(
        HRCAP2, DL_ECAP_HRCAP_ISR_SOURCE_CALIBDONE | DL_ECAP_HRCAP_ISR_SOURCE_CALPRDCHKSTS);
    NVIC_EnableIRQ(HRCAP2_INT_IRQn);
    DEVICE_DELAY_US(1000U);
    DL_ECAP_HRCAP_startCalibration(HRCAP2);

    /* Enable ECAP timestamp capture */
    DL_ECAP_startCounter(APP_ECAP_PWMA_CAPTURE_INST);
    DL_ECAP_enableTimeStampCapture(APP_ECAP_PWMA_CAPTURE_INST);

    /* Enable TBCLKSYNC (global time base clock enable shared by MCPWM and EPWM).
      This lets EPWM4's Time Base Counter run with the settings configured above. PWM gets generated.*/
    DL_MCPWM_enableTBCLK();

    for (uint32_t i = 0; i < APP_HRPWM_SWEEP_STEPS; i++)
    {
        /* Set the sweep step to be executed.
           EPWM4_IRQHandler updates CMPAHR; APP_ECAP_PWMA_CAPTURE_INT_Handler captures/measures the result. */
        App_Status.currentTestCase = (uint8_t)i;

        /* Wait for CMPAHR to settle and be captured */
        DEVICE_DELAY_US(APP_WAIT_TIME_US);

        /* Verify against expected values */
        float measured     = App_Status.measuredOnTimeNs[i];
        float expected     = App_Status.expectedOnTimeNs[i];
        float errorPercent = fabsf((measured - expected) / expected) * 100.0f;

        if (!App_Status.hrcapCalibrated)
        {
            App_Status.errorCount++;
            App_Status.isTestFail[i] = true;
        }
        else if (errorPercent > APP_TOLERANCE_PERCENT)
        {
            App_Status.errorCount++;
            App_Status.isTestFail[i] = true;
        }
    }
    DL_MCPWM_disableTBCLK();

    NVIC_DisableIRQ(HRCAP2_INT_IRQn);

    App_Log_Status(&App_Status);
    LOG("\r\n [END] epwm_hrduty example completed!");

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
    and use it to get the CMPA/CMPAHR values to sweep to */
    uint8_t currentTestCase = App_Status.currentTestCase;

    if (currentTestCase < APP_HRPWM_SWEEP_STEPS)
    {
        if (App_Status.hrpwmCalibrated)
        {
            DL_EPWM_setHiResCounterCompareValueOnly((EPWM_Regs *)ETPWM4_BASE, DL_EPWM_HRPWM_COUNTER_COMPARE_A,
                                                    App_Status.hrCompValue[currentTestCase]);
        }
    }

    /* Clear interrupt flag */
    DL_EPWM_clearEventTriggerInterruptFlag((EPWM_Regs *)ETPWM4_BASE);
}

void APP_ECAP_PWMA_CAPTURE_INT_Handler()
{
    uint32_t cap1, cap2, cap3;
    uint32_t capHigh, capLow, capPeriod;

    /* Read timestamps */
    cap1 = DL_ECAP_getEventTimeStamp(APP_ECAP_PWMA_CAPTURE_INST, DL_ECAP_EVENT_1);
    cap2 = DL_ECAP_getEventTimeStamp(APP_ECAP_PWMA_CAPTURE_INST, DL_ECAP_EVENT_2);
    cap3 = DL_ECAP_getEventTimeStamp(APP_ECAP_PWMA_CAPTURE_INST, DL_ECAP_EVENT_3);

    /* Calculate high time (First Rising edge to Falling edge) */
    if (cap2 >= cap1)
    {
        capHigh = cap2 - cap1;
    }
    else
    {
        /* Handle counter overflow */
        capHigh = (0xFFFFFFFFU - cap1) + cap2 + 1U;
    }

    /* Calculate low time (Falling edge to second Rising edge) */
    if (cap3 >= cap2)
    {
        capLow = cap3 - cap2;
    }
    else
    {
        /* Handle counter overflow */
        capLow = (0xFFFFFFFFU - cap2) + cap3 + 1U;
    }

    /* Calculate total period in ECAP counter ticks */
    capPeriod = capHigh + capLow;

    /* Take snapshot of current test case index in a local variable of this ISR
    and use it to populate the results */
    uint8_t currentTestCase = App_Status.currentTestCase;
    if (App_Status.hrcapCalibrated && (currentTestCase < APP_HRPWM_SWEEP_STEPS))
    {
        App_Status.measuredOnTimeNs[currentTestCase] =
            DL_ECAP_HRCAP_convertEventTimeStampNanoseconds(capHigh, App_Status.hrcapScaleFactor);
        App_Status.measuredPeriodNs[currentTestCase] =
            DL_ECAP_HRCAP_convertEventTimeStampNanoseconds(capPeriod, App_Status.hrcapScaleFactor);
    }

    DL_ECAP_clearInterrupt(APP_ECAP_PWMA_CAPTURE_INST, DL_ECAP_ISR_SOURCE_CEVT1 | DL_ECAP_ISR_SOURCE_CEVT2 |
                                                           DL_ECAP_ISR_SOURCE_CEVT3 | DL_ECAP_ISR_SOURCE_CEVT4 |
                                                           DL_ECAP_ISR_SOURCE_CTROVF);
    DL_ECAP_clearGlobalInterrupt(APP_ECAP_PWMA_CAPTURE_INST);
}

void HRCAP2_IRQHandler()
{
    uint32_t calFlags = DL_ECAP_HRCAP_getCalibrationFlags(HRCAP2);

    if ((calFlags & DL_ECAP_HRCAP_ISR_SOURCE_CALPRDCHKSTS) != 0U)
    {
        /* Calibration period overflowed before completing: one (or both) of HRCLKCAP/HRSYSCLKCAP
           saturated at 0xFFFFFFFF, so the raw ratio is invalid. Derive the scale factor from
           whichever counter did not overflow. */
        uint32_t hrclkCount  = DL_ECAP_HRCAP_getCalibrationClockPeriod(HRCAP2, DL_ECAP_HRCAP_CALIBRATION_CLOCK_HRCLK);
        uint32_t sysclkCount = DL_ECAP_HRCAP_getCalibrationClockPeriod(HRCAP2, DL_ECAP_HRCAP_CALIBRATION_CLOCK_SYSCLK);

        if (hrclkCount > sysclkCount)
        {
            /* HRCLK overflowed */
            App_Status.hrcapScaleFactor = (float)sysclkCount * APP_HRCAP_CAL_INV_OVERFLOW;
            App_Status.hrcapCalibrated  = true;
        }
        else if (hrclkCount < sysclkCount)
        {
            /* SYSCLK overflowed */
            App_Status.hrcapScaleFactor = APP_HRCAP_CAL_OVERFLOW / (float)hrclkCount;
            App_Status.hrcapCalibrated  = true;
        }
        else
        {
            /* Both overflowed: neither counter gives a usable ratio. Leave hrcapCalibrated
               unset and let the next continuous-calibration attempt (CALIBCONT) retry. */
        }
    }
    else if ((calFlags & DL_ECAP_HRCAP_ISR_SOURCE_CALIBDONE) != 0U)
    {
        /* Calibration completed within the calibration period: HRCLKCAP/HRSYSCLKCAP hold valid counts */
        App_Status.hrcapScaleFactor = DL_ECAP_HRCAP_getScaleFactor(HRCAP2);
        App_Status.hrcapCalibrated  = true;
    }
    else
    {
        /* Software-forced or other calibration interrupt source; nothing to update */
    }

    DL_ECAP_HRCAP_clearCalibrationFlags(HRCAP2, calFlags);
}

/* ========================================================================== */
/*                 Test/Debug/Other Sections                                  */
/* ========================================================================== */
