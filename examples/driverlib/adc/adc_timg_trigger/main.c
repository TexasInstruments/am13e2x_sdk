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

#define APP_ADC_RESULT_BUFFER_SIZE   (256U)    /* Number of adc conversion samples */
#define APP_ADC_12BIT_MAX_VALUE      (4095U)   /* Maximum value for 12-bit ADC     */
#define APP_ADC_INVALID_RESULT_VALUE (0xFFFFU) /* Value to prefill result buffer   */
#define APP_TIMERG_TIMEOUT_COUNT     (200U)    /* Simple loop‑counter timeout      */

/* ========================================================================== */
/*                 Private Typedefs                                           */
/* ========================================================================== */

typedef struct
{
    uint32_t errorCount;
    uint32_t sampleIdx;
    uint32_t timerTriggerCount;
    uint16_t measuredResults[APP_ADC_RESULT_BUFFER_SIZE];
    bool     timerTriggersDone;
    bool     conversionDone;
    bool     timerAdcCountMismatch;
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
    LOG("\r\n[EXAMPLE]: adc_timg_trigger");
    LOG("\r\n[TYPE]:    Multi_peripheral");
    LOG("\r\n[ABOUT]:   Demonstrates ADC conversions triggered by the TimerG's zero-event.");
    LOG("\r\n           ");
    LOG("\r\n[REQUIREMENTS]: ");
    LOG("\r\n    Analog signal input to ADC pin");
    LOG("\r\n=============================================");
    LOG("\r\n");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n[ADC] configurations");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n    1 instance, SEQ1 configured to respond to TimerG trigger.");
    LOG("\r\n");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n[TIMG] configurations");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n    1 instance.");
    LOG("\r\n");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n[GPIO] configurations");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n    PASS LED (PASS_LED), FAIL LED (FAIL_LED).");
    LOG("\r\n");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n[VREF] configurations");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n    Internal reference voltage. 3.3V reference range.");
    LOG("\r\n");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n[SoC] configurations");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n    ADC INT1, TIMG INT.");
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
    LOG("\r\n Timer trigger count    : %d", status->timerTriggerCount);
    LOG("\r\n ADC conversion count   : %d", status->sampleIdx);

    /* Log mismatch between timer interrupts fired and ADC samples converted */
    if (status->timerAdcCountMismatch)
    {
        uint32_t timerCount  = status->timerTriggerCount;
        uint32_t sampleCount = status->sampleIdx;
        LOG("\r\n [ERROR] TimerG interrupt count mismatch: expected %u, got %u", (unsigned)timerCount,
            (unsigned)sampleCount);
    }
    LOG("\r\n=============================================");
}

int main()
{
    Device_Init();
    SYSCFG_DL_init();

    App_Log_ExampleInfo();
    LOG("\r\n [START]: adc_timg_trigger example started...");

    App_Status.errorCount = 0;

    App_Status.sampleIdx             = 0;
    App_Status.timerTriggerCount     = 0;
    App_Status.timerTriggersDone     = false;
    App_Status.conversionDone        = false;
    App_Status.timerAdcCountMismatch = false;
    uint32_t i;
    for (i = 0; i < APP_ADC_RESULT_BUFFER_SIZE; i++)
    {
        App_Status.measuredResults[i] = APP_ADC_INVALID_RESULT_VALUE;
    }

    /* Power-up adc convertor core */
    DL_ADC_powerUp(APP_ADC_INST);
    DEVICE_DELAY_US(5000); /* Internal Reference Mode */

    /* Start timer */
    DL_TimerG_startCounter(APP_TIMERG_INST);

    /* Wait for all timer triggers to fire */
    uint32_t timeout = APP_TIMERG_TIMEOUT_COUNT;
    while (!App_Status.timerTriggersDone && (timeout > 0))
    {
        DEVICE_DELAY_US(100);
        --timeout;
    }

    /* Non-volatile copies */
    uint32_t sampleIdx    = App_Status.sampleIdx;
    uint32_t triggerCount = App_Status.timerTriggerCount;

    /* Compare timer‑event count with ADC sample count */
    if (triggerCount != sampleIdx)
    {
        App_Status.timerAdcCountMismatch = true;
        App_Status.errorCount++;
    }

    /* Validate conversion results */
    if (App_Status.conversionDone)
    {
        uint32_t j;
        for (j = 0U; j < APP_ADC_RESULT_BUFFER_SIZE; ++j)
        {
            /* Verify the 12‑bit range */
            if (App_Status.measuredResults[j] > APP_ADC_12BIT_MAX_VALUE)
            {
                App_Status.errorCount++;
            }
        }
    }
    else
    {
        App_Status.errorCount++;
    }

    /* Power‑down the converter */
    DL_ADC_powerDown(APP_ADC_INST);
    DL_ADC_disablePower(APP_ADC_INST);

    App_Log_Status(&App_Status);
    LOG("\r\n [END] adc_timg_trigger example completed!");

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

        if (App_Status.sampleIdx < APP_ADC_RESULT_BUFFER_SIZE)
        {
            App_Status.measuredResults[App_Status.sampleIdx] =
                DL_ADC_readResult(APP_ADC_RESULT_INST, DL_ADC_SOC_NUMBER0);
            ++App_Status.sampleIdx;

            if (App_Status.sampleIdx == APP_ADC_RESULT_BUFFER_SIZE)
            {
                App_Status.conversionDone = true;
            }
        }
    }
}

void APP_TIMERG_INT_Handler(void)
{
    if (DL_TimerG_getPendingInterrupt(APP_TIMERG_INST) == DL_TIMERG_IIDX_ZERO)
    {
        ++App_Status.timerTriggerCount;

        if (App_Status.timerTriggerCount >= APP_ADC_RESULT_BUFFER_SIZE)
        {
            /* Stop timer */
            DL_TimerG_stopCounter(APP_TIMERG_INST);
            App_Status.timerTriggersDone = true;
        }
    }
}

/* ========================================================================== */
/*                 Test/Debug/Other Sections                                  */
/* ========================================================================== */
