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

#define APP_TEST_DURATION_MS      (100U)
#define APP_COUNTER_TOLERANCE     (120U)
#define APP_EXPECTED_RATIO        (4U) /* ADC0/ADC1 ratio = 4:1 */
#define APP_MAX_COUNTER_SAMPLES   (100U)
#define APP_NUM_COUNTER_READBACKS (5U)

/* ========================================================================== */
/*                 Private Typedefs                                           */
/* ========================================================================== */

typedef struct
{
    uint32_t errorCount;
    uint32_t adc0TriggerCount;
    uint32_t adc1TriggerCount;
    uint32_t extraADC0Triggers;
    uint32_t adc0CounterReadback[APP_MAX_COUNTER_SAMPLES];
    uint32_t adc1CounterReadback[APP_MAX_COUNTER_SAMPLES];
    uint32_t adc0CounterErrorCount;
    uint32_t adc1CounterErrorCount;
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
    LOG("\r\n[EXAMPLE]: mcpwm_adcsoc_trigger_gen");
    LOG("\r\n[TYPE]:    Multi_peripheral");
    LOG("\r\n[ABOUT]:   Demonstrates periodic generation of ADCSOCA and ADCSOCB triggers from MCPWM to ADC");
    LOG("\r\n           ");
    LOG("\r\n[REQUIREMENTS]: ");
    LOG("\r\n    Monitor 1 channel of APP_MCPWM on scope/logic analyzer");
    LOG("\r\n=============================================");
    LOG("\r\n");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n[MCPWM] configurations");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n  Instance           : APP_MCPWM");
    LOG("\r\n   Channels Enabled : 1A");
    LOG("\r\n");
    LOG("\r\n   Time Base");
    LOG("\r\n     TB Clk         : 250MHz");
    LOG("\r\n     Counter Mode   : UpCount");
    LOG("\r\n     PRD            : 4000 cycles");
    LOG("\r\n     Frequency      : 62.5 kHz");
    LOG("\r\n");
    LOG("\r\n   PWM");
    LOG("\r\n     CMPA           : 1000 cycles (25% duty)");
    LOG("\r\n     Actions 1A     : High on Zero, Low on CMPA hit");
    LOG("\r\n");
    LOG("\r\n   Event Trigger SOCA");
    LOG("\r\n     Source         : CMPA event");
    LOG("\r\n     SOC Period     : 1 (every event)");
    LOG("\r\n     Target         : ADC0");
    LOG("\r\n");
    LOG("\r\n   Event Trigger SOCB");
    LOG("\r\n     Source         : Counter Zero event");
    LOG("\r\n     SOC Period     : 4 (every 4th event)");
    LOG("\r\n     Target         : ADC1");
    LOG("\r\n");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n[ADC] configurations");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n  Instance 1        : APP_ADC0");
    LOG("\r\n   Trigger Source   : MCPWM SOCA");
    LOG("\r\n   Sequencers       : 1");
    LOG("\r\n   SEQ1             :");
    LOG("\r\n    SOCs            : SOC0 - CH15");
    LOG("\r\n   Interrupts       :");
    LOG("\r\n    INT1            : Enabled");
    LOG("\r\n");
    LOG("\r\n Instance 2         : APP_ADC1");
    LOG("\r\n   Trigger Source   : MCPWM SOCB");
    LOG("\r\n   Sequencers       : 1");
    LOG("\r\n   SEQ1             :");
    LOG("\r\n    SOCs            : SOC0 - CH15");
    LOG("\r\n   Interrupts       :");
    LOG("\r\n    INT1            : Enabled");
    LOG("\r\n");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n[VREF] configurations");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n  Reference          : Internal");
    LOG("\r\n   Mode             : 3.3V range");
    LOG("\r\n");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n[SoC] configurations");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n  SYSCTL");
    LOG("\r\n   TBCLK            : Disabled. To be enabled in app");
    LOG("\r\n");
    LOG("\r\n INTERRUPTS");
    LOG("\r\n   Instance         : APP_ADC0_INT1_INT");
    LOG("\r\n     Source         : ADC0 INT1");
    LOG("\r\n     Handler        : APP_ADC0_INT1_INT_Handler");
    LOG("\r\n");
    LOG("\r\n   Instance         : APP_ADC1_INT1_INT");
    LOG("\r\n     Source         : ADC1 INT1");
    LOG("\r\n     Handler        : APP_ADC1_INT1_INT_Handler");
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
    LOG("\r\n");
    LOG("\r\n [SECTION 1] SOCA - CMPA Event (No event skipped)");
    LOG("\r\n   ADC0 Trigger count        : %lu", status->adc0TriggerCount);
    LOG("\r\n   Expected counter value    : %u", APP_MCPWM_PWM1_CMPA);
    LOG("\r\n   Counter tolerance         : ±%u", APP_COUNTER_TOLERANCE);
    LOG("\r\n   Counter readback errors   : %lu", status->adc0CounterErrorCount);

    /* Show first few samples for ADC0 */
    LOG("\r\n");
    LOG("\r\n   First %u counter readbacks:", APP_NUM_COUNTER_READBACKS);
    for (uint32_t i = 0; i < APP_NUM_COUNTER_READBACKS && i < status->adc0TriggerCount; i++)
    {
        uint32_t counterValue = status->adc0CounterReadback[i];
        LOG("\r\n     [%lu] Counter: %lu %s", i, counterValue,
            ((unsigned)abs((int32_t)counterValue - (int32_t)APP_MCPWM_PWM1_CMPA) > APP_COUNTER_TOLERANCE) ? "(ERROR)"
                                                                                                          : "(OK)");
    }
    LOG("\r\n");
    LOG("\r\n [SECTION 2] SOCB - Counter Zero Event (Every 4th event)");
    LOG("\r\n   ADC1 Trigger count        : %lu", status->adc1TriggerCount);
    LOG("\r\n   Expected counter value    : 0");
    LOG("\r\n   Counter tolerance         : ±%u", APP_COUNTER_TOLERANCE);
    LOG("\r\n   Counter readback errors   : %lu", status->adc1CounterErrorCount);

    /* Show first few samples for ADC1 */
    LOG("\r\n");
    LOG("\r\n   First %u counter readbacks:", APP_NUM_COUNTER_READBACKS);
    for (uint32_t i = 0; i < APP_NUM_COUNTER_READBACKS && i < status->adc1TriggerCount; i++)
    {
        uint32_t counterValue = status->adc1CounterReadback[i];
        LOG("\r\n     [%lu] Counter: %lu %s", i, counterValue,
            (counterValue > APP_COUNTER_TOLERANCE) ? "(ERROR)" : "(OK)");
    }
    LOG("\r\n");
    LOG("\r\n [RATIO VERIFICATION]");
    if (status->adc1TriggerCount > 0)
    {
        uint32_t adc0Raw   = status->adc0TriggerCount;
        uint32_t adc0Extra = status->extraADC0Triggers;
        uint32_t adc0Count = adc0Raw - adc0Extra;
        uint32_t adc1Count = status->adc1TriggerCount;
        bool     ratioPass = (adc0Count == (APP_EXPECTED_RATIO * adc1Count));
        LOG("\r\n   Expected (ADC0:ADC1)      : %u:1 (exact)", APP_EXPECTED_RATIO);
        LOG("\r\n   ADC0 count (raw)          : %lu", status->adc0TriggerCount);
        LOG("\r\n   ADC0 extra triggers       : %u", status->extraADC0Triggers);
        LOG("\r\n   ADC0 count (corrected)    : %lu", adc0Count);
        LOG("\r\n   ADC1 count                : %lu", adc1Count);
        LOG("\r\n   Ratio status              : %s", ratioPass ? "PASS" : "FAIL");
    }
    else
    {
        LOG("\r\n   Ratio check               : FAIL (No ADC1 triggers)");
    }
    LOG("\r\n=============================================");
}

int main()
{
    Device_Init();
    SYSCFG_DL_init();

    App_Log_ExampleInfo();
    LOG("\r\n [START]: mcpwm_adcsoc_trigger_gen example started...");

    App_Status.errorCount = 0;

    App_Status.adc0TriggerCount      = 0;
    App_Status.adc1TriggerCount      = 0;
    App_Status.adc0CounterErrorCount = 0;
    App_Status.adc1CounterErrorCount = 0;

    /* Enable the TBCLK (Time Base Clock) for MCPWM */
    DL_MCPWM_enableTBCLK();
    DEVICE_DELAY_MS(APP_TEST_DURATION_MS);
    DL_MCPWM_disableTBCLK();

    /* SOCB prescaler count: extra SOCA triggers fired after the last SOCB event */
    App_Status.extraADC0Triggers = DL_MCPWM_getADCTriggerEventCount(APP_MCPWM_INST, DL_MCPWM_SOC_B);

    /* Verify ADC0 counter readbacks (SOCA - CMPA event) */
    uint32_t sampleCount0 =
        (App_Status.adc0TriggerCount < APP_MAX_COUNTER_SAMPLES) ? App_Status.adc0TriggerCount : APP_MAX_COUNTER_SAMPLES;
    for (uint32_t i = 0; i < sampleCount0; i++)
    {
        if ((unsigned)abs((int32_t)App_Status.adc0CounterReadback[i] - (int32_t)APP_MCPWM_PWM1_CMPA) >
            APP_COUNTER_TOLERANCE)
        {
            App_Status.adc0CounterErrorCount++;
        }
    }

    /* Verify ADC1 counter readbacks (SOCB - Counter Zero event) */
    uint32_t sampleCount1 =
        (App_Status.adc1TriggerCount < APP_MAX_COUNTER_SAMPLES) ? App_Status.adc1TriggerCount : APP_MAX_COUNTER_SAMPLES;
    for (uint32_t i = 0; i < sampleCount1; i++)
    {
        if (App_Status.adc1CounterReadback[i] > APP_COUNTER_TOLERANCE)
        {
            App_Status.adc1CounterErrorCount++;
        }
    }

    /* Verify that ADC trigger events were generated during test duration */
    if (App_Status.adc0TriggerCount == 0)
    {
        App_Status.errorCount++;
    }

    if (App_Status.adc1TriggerCount == 0)
    {
        App_Status.errorCount++;
    }

    /* Add counter readback errors to total error count */
    uint32_t adc0Errors    = App_Status.adc0CounterErrorCount;
    uint32_t adc1Errors    = App_Status.adc1CounterErrorCount;
    App_Status.errorCount += adc0Errors;
    App_Status.errorCount += adc1Errors;

    /* Verify trigger ratio (subtract extra ADC0 triggers to compensate for non-exact test window) */
    uint32_t adc0Raw   = App_Status.adc0TriggerCount;
    uint32_t adc0Extra = App_Status.extraADC0Triggers;
    uint32_t adc0Count = adc0Raw - adc0Extra;
    uint32_t adc1Count = App_Status.adc1TriggerCount;
    if (adc0Count != (APP_EXPECTED_RATIO * adc1Count))
    {
        App_Status.errorCount++;
    }

    App_Log_Status(&App_Status);
    LOG("\r\n [END] mcpwm_adcsoc_trigger_gen example completed!");

    return 0;
}

/* ========================================================================== */
/*                 Private Functions                                          */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Callback Handlers                                  */
/* ========================================================================== */

void APP_ADC0_INT1_INT_Handler()
{
    uint32_t index = App_Status.adc0TriggerCount;

    /* Store MCPWM counter value when ADC trigger occurs */
    if (index < APP_MAX_COUNTER_SAMPLES)
    {
        App_Status.adc0CounterReadback[index] = DL_MCPWM_getTimeBaseCounterValue(APP_MCPWM_INST);
    }

    App_Status.adc0TriggerCount++;

    DL_ADC_clearInterruptStatus(APP_ADC0_INST, DL_ADC_INT_NUMBER1);
}

void APP_ADC1_INT1_INT_Handler()
{
    uint32_t index = App_Status.adc1TriggerCount;

    /* Store MCPWM counter value when ADC trigger occurs */
    if (index < APP_MAX_COUNTER_SAMPLES)
    {
        App_Status.adc1CounterReadback[index] = DL_MCPWM_getTimeBaseCounterValue(APP_MCPWM_INST);
    }

    App_Status.adc1TriggerCount++;

    DL_ADC_clearInterruptStatus(APP_ADC1_INST, DL_ADC_INT_NUMBER1);
}

/* ========================================================================== */
/*                 Test/Debug/Other Sections                                  */
/* ========================================================================== */
