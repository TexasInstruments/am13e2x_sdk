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
    LOG("=============================================\r\n");
    LOG("[EXAMPLE]: mcpwm_adcsoc_trigger_gen\r\n");
    LOG("[TYPE]:    Multi_peripheral\r\n");
    LOG("[ABOUT]:   Demonstrates periodic generation of ADCSOCA and ADCSOCB triggers from MCPWM to ADC\r\n");
    LOG("           \r\n");
    LOG("[REQUIREMENTS]: \r\n");
    LOG("    Monitor 1 channel of APP_MCPWM on scope/logic analyzer\r\n");
    LOG("=============================================\r\n");
    LOG("\r\n");
    LOG("--------------------------------------------\r\n");
    LOG("[MCPWM] configurations\r\n");
    LOG("--------------------------------------------\r\n");
    LOG("  Instance           : APP_MCPWM\r\n");
    LOG("   Channels Enabled : 1A\r\n");
    LOG("\r\n");
    LOG("   Time Base\r\n");
    LOG("     TB Clk         : 250MHz\r\n");
    LOG("     Counter Mode   : UpCount\r\n");
    LOG("     PRD            : 4000 cycles\r\n");
    LOG("     Frequency      : 62.5 kHz\r\n");
    LOG("\r\n");
    LOG("   PWM\r\n");
    LOG("     CMPA           : 1000 cycles (25% duty)\r\n");
    LOG("     Actions 1A     : High on Zero, Low on CMPA hit\r\n");
    LOG("\r\n");
    LOG("   Event Trigger SOCA\r\n");
    LOG("     Source         : CMPA event\r\n");
    LOG("     SOC Period     : 1 (every event)\r\n");
    LOG("     Target         : ADC0\r\n");
    LOG("\r\n");
    LOG("   Event Trigger SOCB\r\n");
    LOG("     Source         : Counter Zero event\r\n");
    LOG("     SOC Period     : 4 (every 4th event)\r\n");
    LOG("     Target         : ADC1\r\n");
    LOG("\r\n");
    LOG("--------------------------------------------\r\n");
    LOG("[ADC] configurations\r\n");
    LOG("--------------------------------------------\r\n");
    LOG("  Instance 1        : APP_ADC0\r\n");
    LOG("   Trigger Source   : MCPWM SOCA\r\n");
    LOG("   Sequencers       : 1\r\n");
    LOG("   SEQ1             :\r\n");
    LOG("    SOCs            : SOC0 - CH15\r\n");
    LOG("   Interrupts       :\r\n");
    LOG("    INT1            : Enabled\r\n");
    LOG("\r\n");
    LOG(" Instance 2         : APP_ADC1\r\n");
    LOG("   Trigger Source   : MCPWM SOCB\r\n");
    LOG("   Sequencers       : 1\r\n");
    LOG("   SEQ1             :\r\n");
    LOG("    SOCs            : SOC0 - CH15\r\n");
    LOG("   Interrupts       :\r\n");
    LOG("    INT1            : Enabled\r\n");
    LOG("\r\n");
    LOG("--------------------------------------------\r\n");
    LOG("[VREF] configurations\r\n");
    LOG("--------------------------------------------\r\n");
    LOG("  Reference          : Internal\r\n");
    LOG("   Mode             : 3.3V range\r\n");
    LOG("\r\n");
    LOG("--------------------------------------------\r\n");
    LOG("[SoC] configurations\r\n");
    LOG("--------------------------------------------\r\n");
    LOG("  SYSCTL\r\n");
    LOG("   TBCLK            : Disabled. To be enabled in app\r\n");
    LOG("\r\n");
    LOG(" INTERRUPTS\r\n");
    LOG("   Instance         : APP_ADC0_INT1_INT\r\n");
    LOG("     Source         : ADC0 INT1\r\n");
    LOG("     Handler        : APP_ADC0_INT1_INT_Handler\r\n");
    LOG("\r\n");
    LOG("   Instance         : APP_ADC1_INT1_INT\r\n");
    LOG("     Source         : ADC1 INT1\r\n");
    LOG("     Handler        : APP_ADC1_INT1_INT_Handler\r\n");
    LOG("\r\n");
}

void App_Log_Status(volatile App_StatusType *status)
{
    LOG("=============================================\r\n");
    if (status->errorCount == 0)
    {
        DL_GPIO_clearPins(GPIO_GRP_0_PORT, GPIO_GRP_0_PASS_LED_PIN);
        LOG("[SUMMARY] Example PASS !\r\n");
    }
    else
    {
        DL_GPIO_clearPins(GPIO_GRP_1_PORT, GPIO_GRP_1_FAIL_LED_PIN);
        LOG("[SUMMARY] Example FAIL !\r\n");
    }
    LOG("---------------------------------------------\r\n");
    LOG(" [STATUS] Error count   : %d\r\n", status->errorCount);
    LOG("\r\n");
    LOG(" [SECTION 1] SOCA - CMPA Event (No event skipped)\r\n");
    LOG("   ADC0 Trigger count        : %lu\r\n", status->adc0TriggerCount);
    LOG("   Expected counter value    : %u\r\n", APP_MCPWM_PWM1_CMPA);
    LOG("   Counter tolerance         : ±%u\r\n", APP_COUNTER_TOLERANCE);
    LOG("   Counter readback errors   : %lu\r\n", status->adc0CounterErrorCount);

    /* Show first few samples for ADC0 */
    LOG("\r\n");
    LOG("   First %u counter readbacks:\r\n", APP_NUM_COUNTER_READBACKS);
    for (uint32_t i = 0; i < APP_NUM_COUNTER_READBACKS && i < status->adc0TriggerCount; i++)
    {
        uint32_t counterValue = status->adc0CounterReadback[i];
        LOG("     [%lu] Counter: %lu %s\r\n", i, counterValue,
            ((unsigned)abs((int32_t)counterValue - (int32_t)APP_MCPWM_PWM1_CMPA) > APP_COUNTER_TOLERANCE) ? "(ERROR)"
                                                                                                          : "(OK)");
    }
    LOG("\r\n");
    LOG(" [SECTION 2] SOCB - Counter Zero Event (Every 4th event)\r\n");
    LOG("   ADC1 Trigger count        : %lu\r\n", status->adc1TriggerCount);
    LOG("   Expected counter value    : 0\r\n");
    LOG("   Counter tolerance         : ±%u\r\n", APP_COUNTER_TOLERANCE);
    LOG("   Counter readback errors   : %lu\r\n", status->adc1CounterErrorCount);

    /* Show first few samples for ADC1 */
    LOG("\r\n");
    LOG("   First %u counter readbacks:\r\n", APP_NUM_COUNTER_READBACKS);
    for (uint32_t i = 0; i < APP_NUM_COUNTER_READBACKS && i < status->adc1TriggerCount; i++)
    {
        uint32_t counterValue = status->adc1CounterReadback[i];
        LOG("     [%lu] Counter: %lu %s\r\n", i, counterValue,
            (counterValue > APP_COUNTER_TOLERANCE) ? "(ERROR)" : "(OK)");
    }
    LOG("\r\n");
    LOG(" [RATIO VERIFICATION]\r\n");
    if (status->adc1TriggerCount > 0)
    {
        uint32_t adc0Raw   = status->adc0TriggerCount;
        uint32_t adc0Extra = status->extraADC0Triggers;
        uint32_t adc0Count = adc0Raw - adc0Extra;
        uint32_t adc1Count = status->adc1TriggerCount;
        bool     ratioPass = (adc0Count == (APP_EXPECTED_RATIO * adc1Count));
        LOG("   Expected (ADC0:ADC1)      : %u:1 (exact)\r\n", APP_EXPECTED_RATIO);
        LOG("   ADC0 count (raw)          : %lu\r\n", status->adc0TriggerCount);
        LOG("   ADC0 extra triggers       : %u\r\n", status->extraADC0Triggers);
        LOG("   ADC0 count (corrected)    : %lu\r\n", adc0Count);
        LOG("   ADC1 count                : %lu\r\n", adc1Count);
        LOG("   Ratio status              : %s\r\n", ratioPass ? "PASS" : "FAIL");
    }
    else
    {
        LOG("   Ratio check               : FAIL (No ADC1 triggers)\r\n");
    }
    LOG("=============================================\r\n");
}

int main()
{
    Device_Init();
    SYSCFG_DL_init();

    App_Log_ExampleInfo();
    LOG(" [START]: mcpwm_adcsoc_trigger_gen example started...\r\n");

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
    LOG(" [END] mcpwm_adcsoc_trigger_gen example completed!\r\n");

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
