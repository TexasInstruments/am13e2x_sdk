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

#define APP_EQEP_COUNTER_FREQ_MHZ  (250U) /* EQEP counter clock frequency in MHz */
#define APP_EQEP_RESOLUTION_FACTOR (4U)   /* 2X resolution × 2 quadrature signals = 4 counts per cycle */

#define APP_EQEP_UNIT_TIMER_PERIOD     (250000000U) /* Unit timer period in EQEP counter cycles (1 second at 250 MHz) */
#define APP_EQEP_UNIT_TIMER_PERIOD_SEC ((float)APP_EQEP_UNIT_TIMER_PERIOD / (APP_EQEP_COUNTER_FREQ_MHZ * 1000000UL))

#define APP_EQEP_CAP_PRESCALE         (128U) /* Capture clock prescaler */
#define APP_EQEP_UPEVNT_PRESCALE      (2U)   /* Unit position event prescaler */
#define APP_EQEP_PRESCALED_CAP_CLK_HZ ((APP_EQEP_COUNTER_FREQ_MHZ * 1000000UL) / APP_EQEP_CAP_PRESCALE)

#define APP_WAIT_TIMEOUT_US   (5000000U)
#define APP_EXPECTED_FREQ_HZ  (2000U)
#define APP_TOLERANCE_PERCENT (5.0f)

/* ========================================================================== */
/*                 Private Typedefs                                           */
/* ========================================================================== */

typedef struct
{
    uint32_t errorCount;
    uint32_t frErrorCount;
    uint32_t prErrorCount;
    uint32_t newPosCnt;
    uint32_t oldPosCnt;
    uint32_t frInterruptCount;
    float    freqFR_Hz;
    bool     frValidationComplete;
    float    freqPR_Hz;
    bool     prValidationComplete;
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
    LOG("\r\n[EXAMPLE]: eqep_frequency_measurement");
    LOG("\r\n[TYPE]:    Peripheral_functionality");
    LOG("\r\n[ABOUT]:   Frequency measurement using EQEP (FR and PR methods)");
    LOG("\r\n           MCPWM -> GPIO -> Ext loopback -> GPIO -> INPUTXBAR -> EQEP");
    LOG("\r\n[REQUIREMENTS]: ");
    LOG("\r\n    PWM pin to GPIO pin loopback");
    LOG("\r\n=============================================");
    LOG("\r\n");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n[EQEP] configurations");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n  Instance          : APP_EQEP");
    LOG("\r\n");
    LOG("\r\n    Frequency Register (FR) Method");
    LOG("\r\n      Unit Timer Period : 250000000 cycles (250 MHz counter)");
    LOG("\r\n      Timer Interrupt   : Unit Timeout Event");
    LOG("\r\n");
    LOG("\r\n    Period Register (PR) Method");
    LOG("\r\n      Capture Prescale  : 128");
    LOG("\r\n      Unit Position Event Prescale : 2");
    LOG("\r\n");
    LOG("\r\n    Inputs");
    LOG("\r\n      QEPA (Phase A)  : APP_INPUTXBAR_0 -> APP_MCPWM 1A");
    LOG("\r\n      QEPB (Phase B)  : APP_INPUTXBAR_1 -> APP_MCPWM 2A");
    LOG("\r\n      INDEX           : APP_INPUTXBAR_2 -> APP_MCPWM 2B");
    LOG("\r\n");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n[MCPWM] configurations (Test Signal Generation)");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n  Instance          : APP_MCPWM");
    LOG("\r\n    Channels Enabled: 1A,1B,2A,2B");
    LOG("\r\n    TB Clk           : 250MHz / 4 = 62.5MHz");
    LOG("\r\n    Counter Mode     : Up-Down");
    LOG("\r\n    Period           : 15623 cycles");
    LOG("\r\n");
    LOG("\r\n    PWM 1A");
    LOG("\r\n      CMPA           : 7812 cycles");
    LOG("\r\n      Action         : High on Zero, Low on Period");
    LOG("\r\n    PWM 1B");
    LOG("\r\n      CMPB           : 3906 cycles");
    LOG("\r\n      Action         : Low on Zero");
    LOG("\r\n    PWM 2A");
    LOG("\r\n      CMPA           : 7812 cycles");
    LOG("\r\n      Action         : Low on Zero, High on CMPA UP, Low on CMPA Down");
    LOG("\r\n    PWM 2B");
    LOG("\r\n      CMPB           : 3906 cycles");
    LOG("\r\n      Action         : Low on Zero");
    LOG("\r\n");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n[INTERRUPTS]");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n    Instance  : APP_EQEP_INT");
    LOG("\r\n      Source  : EQEP (Unit Timeout)");
    LOG("\r\n      Handler : APP_EQEP_INT_Handler");
    LOG("\r\n      Priority: Default");
    LOG("\r\n");
}

void App_Log_Status(volatile App_StatusType *status)
{
    LOG("\r\n=============================================");
    if (status->errorCount == 0U)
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

    if (!status->frValidationComplete)
    {
        LOG("\r\n [FR] unit timeout event did not fire");
    }
    else
    {
        LOG("\r\n [FR] Measured Frequency: %.2f Hz, Expected Frequency: %u Hz", (double)status->freqFR_Hz,
            APP_EXPECTED_FREQ_HZ);
    }

    if (!status->prValidationComplete)
    {
        LOG("\r\n [PR] unit position event did not fire");
    }
    else
    {
        LOG("\r\n [PR] Measured Frequency: %.2f Hz, Expected Frequency: %u Hz", (double)status->freqPR_Hz,
            APP_EXPECTED_FREQ_HZ);
    }

    LOG("\r\n [FR] Error count: %lu", status->frErrorCount);

    LOG("\r\n [PR] Error count: %lu", status->prErrorCount);

    LOG("\r\n Error count: %d", status->errorCount);

    LOG("\r\n=============================================");
}

int main()
{
    Device_Init();
    SYSCFG_DL_init();

    /* Disable interrupts during logging to prevent CIO corruption */
    __disable_irq();

    App_Log_ExampleInfo();
    LOG("\r\n [START]: eqep_frequency_measurement example started...");

    /* Re-enable interrupts after logging */
    __enable_irq();

    /* Initialize App_Status */
    App_Status.errorCount           = 0U;
    App_Status.frErrorCount         = 0U;
    App_Status.prErrorCount         = 0U;
    App_Status.newPosCnt            = 0U;
    App_Status.oldPosCnt            = 0U;
    App_Status.frInterruptCount     = 0U;
    App_Status.freqFR_Hz            = 0.0f;
    App_Status.frValidationComplete = false;
    App_Status.freqPR_Hz            = 0.0f;
    App_Status.prValidationComplete = false;

    /* Enable MCPWM for test signal generation */
    DL_MCPWM_enableTBCLK();
    DEVICE_DELAY_US(1000U);

    /* Enable EQEP module */
    DL_EQEP_enableModule(APP_EQEP_INST);
    DEVICE_DELAY_US(1000U);

    /* Wait for FR validation to complete */
    uint32_t timeoutCounter = APP_WAIT_TIMEOUT_US;
    while (!App_Status.frValidationComplete && timeoutCounter > 0U)
    {
        timeoutCounter--;
        DEVICE_DELAY_US(1U);
    }

    /* Wait for PR validation to complete */
    uint32_t prTimeoutCounter = APP_WAIT_TIMEOUT_US;
    while (!App_Status.prValidationComplete && prTimeoutCounter > 0U)
    {
        /* Check for unit position event status flag */
        if (DL_EQEP_getStatus(APP_EQEP_INST) & DL_EQEP_STS_UNIT_POS_EVNT)
        {
            /* Read capture period latch value (events between UPEVNT) */
            uint16_t capturePeriod = DL_EQEP_getCapturePeriodLatch(APP_EQEP_INST);

            /* Step 1: Calculate time window = capturePeriod / prescaledCapClockHz */
            float timeWindow = (float)capturePeriod / (float)APP_EQEP_PRESCALED_CAP_CLK_HZ;

            /* Step 2: UPEVNT_PRESCALE (2) position increments captured = 2/4 mechanical cycles */
            /* Step 3: Calculate frequency = (mechanical cycles) / (time window) */
            App_Status.freqPR_Hz = ((float)APP_EQEP_UPEVNT_PRESCALE / (float)APP_EQEP_RESOLUTION_FACTOR) / timeWindow;

            App_Status.prValidationComplete = true;

            /* Clear the UPEVNT status flag */
            DL_EQEP_clearStatus(APP_EQEP_INST, DL_EQEP_STS_UNIT_POS_EVNT);
        }

        prTimeoutCounter--;
        DEVICE_DELAY_US(1U);
    }

    /* Validate FR frequency measurement */
    if (!App_Status.frValidationComplete)
    {
        App_Status.frErrorCount++;
        App_Status.errorCount++;
    }
    else
    {
        float freqErrorFR =
            fabsf(App_Status.freqFR_Hz - (float)APP_EXPECTED_FREQ_HZ) / (float)APP_EXPECTED_FREQ_HZ * 100.0f;

        if (freqErrorFR > APP_TOLERANCE_PERCENT)
        {
            App_Status.frErrorCount++;
            App_Status.errorCount++;
        }
    }

    /* Validate PR frequency measurement */
    if (!App_Status.prValidationComplete)
    {
        App_Status.prErrorCount++;
        App_Status.errorCount++;
    }
    else
    {
        float freqErrorPR =
            fabsf(App_Status.freqPR_Hz - (float)APP_EXPECTED_FREQ_HZ) / (float)APP_EXPECTED_FREQ_HZ * 100.0f;

        if (freqErrorPR > APP_TOLERANCE_PERCENT)
        {
            App_Status.prErrorCount++;
            App_Status.errorCount++;
        }
    }

    /* Disable MCPWM and EQEP */
    DL_MCPWM_disableTBCLK();
    DL_EQEP_disableModule(APP_EQEP_INST);

    /* Disable interrupts during logging to prevent CIO corruption */
    __disable_irq();

    App_Log_Status(&App_Status);
    LOG("\r\n [END] eqep_frequency_measurement example completed!");

    /* Re-enable interrupts after logging */
    __enable_irq();

    return 0;
}

/* ========================================================================== */
/*                 Private Functions                                          */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Callback Handlers                                  */
/* ========================================================================== */

void APP_EQEP_INT_Handler()
{
    uint32_t delta;
    uint32_t newPos = DL_EQEP_getPosition(APP_EQEP_INST);
    uint32_t oldPos = App_Status.oldPosCnt;

    App_Status.newPosCnt = newPos;

    /* Calculate delta from previous position */
    if (newPos >= oldPos)
    {
        delta = newPos - oldPos;
    }
    else
    {
        /* Handle counter wrap-around */
        delta = ((uint32_t)0xFFFFFFFFU - oldPos) + 1U + newPos;
    }

    /* Calculate frequency at each interrupt, stop after 3rd - Frequency calculation stabilizes */
    if (App_Status.frInterruptCount < 3U)
    {
        App_Status.freqFR_Hz = (float)delta / (float)APP_EQEP_RESOLUTION_FACTOR / APP_EQEP_UNIT_TIMER_PERIOD_SEC;
        App_Status.frInterruptCount++;

        if (App_Status.frInterruptCount == 3U)
        {
            App_Status.frValidationComplete = true;
        }
    }

    /* Update for next interval */
    App_Status.oldPosCnt = newPos;

    DL_EQEP_clearInterruptStatus(APP_EQEP_INST, DL_EQEP_INT_UNIT_TIME_OUT | DL_EQEP_INT_GLOBAL);
}

/* ========================================================================== */
/*                 Test/Debug/Other Sections                                  */
/* ========================================================================== */
