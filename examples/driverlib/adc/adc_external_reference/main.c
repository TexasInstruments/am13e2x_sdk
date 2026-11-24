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

#define APP_ADC_SOC_COUNT            (16U)     /* Number of SOC results per ADC       */
#define APP_ADC_SEQ_COUNT            (4U)      /* Number of sequencers                */
#define APP_ADC_RESULTS_SOC          (4U)      /* Number of SOC results to be printed */
#define APP_ADC_12BIT_MAX_VALUE      (4095U)   /* Maximum value for 12-bit ADC        */
#define APP_ADC_INVALID_RESULT_VALUE (0xFFFFU) /* Value to prefill result buffer      */
#define APP_ADC_TIMEOUT_COUNT        (3U)      /* Simple loop‑counter timeout         */

/* ========================================================================== */
/*                 Private Typedefs                                           */
/* ========================================================================== */

typedef struct
{
    uint32_t errorCount;
    bool     conversionDone;
    uint16_t measuredResults[APP_ADC_SOC_COUNT];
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
    LOG("\r\n[EXAMPLE]: adc_external_reference");
    LOG("\r\n[TYPE]:    Peripheral_functionality");
    LOG("\r\n[ABOUT]:   ADC conversion with External Reference Voltage");
    LOG("\r\n           ");
    LOG("\r\n[REQUIREMENTS]: ");
    LOG("\r\n    Analog signal input to ADC pin");
    LOG("\r\n    External Reference Voltage (VREFHI): 2.5V or 3.3V");
    LOG("\r\n=============================================");
    LOG("\r\n");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n[ADC] configurations");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n  Instance  : APP_ADC0");
    LOG("\r\n    Sequencers  : 4");
    LOG("\r\n    SEQ1        :");
    LOG("\r\n      SOCs      : SOC0 to SOC3 - same channel for all");
    LOG("\r\n    SEQ2        :");
    LOG("\r\n      SOCs      : SOC4 to SOC7 - same channel for all");
    LOG("\r\n    SEQ3        :");
    LOG("\r\n      SOCs      : SOC8 to SOC11 - same channel for all");
    LOG("\r\n    SEQ4        :");
    LOG("\r\n      SOCs      : SOC12 to SOC15 - same channel for all");
    LOG("\r\n    Interrupts  : ");
    LOG("\r\n      INT1      : Disabled");
    LOG("\r\n      INT2      : Disabled");
    LOG("\r\n      INT3      : Disabled");
    LOG("\r\n      INT4      : Disabled");
    LOG("\r\n");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n[VREF] configurations");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n    Reference   : External");
    LOG("\r\n      Mode      : Full-scale (2.5V/3.3V)");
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
    if (App_Status.conversionDone)
    {
        LOG("\r\n");
        LOG("\r\n Few ADC conversion results:");
        uint32_t i;
        for (i = 0U; i < APP_ADC_RESULTS_SOC; ++i)
        {
            LOG("\r\n ADC0 : SOC%-2u = %u", i, (unsigned)App_Status.measuredResults[i]);
        }
    }
    else
    {
        LOG("\r\n [ERROR] ADC conversion timeout");
    }
    LOG("\r\n=============================================");
}

int main()
{
    Device_Init();
    SYSCFG_DL_init();

    App_Log_ExampleInfo();
    LOG("\r\n [START]: adc_external_reference example started...");

    App_Status.errorCount = 0;

    App_Status.conversionDone = false;
    uint32_t i;
    for (i = 0U; i < APP_ADC_SOC_COUNT; i++)
    {
        App_Status.measuredResults[i] = APP_ADC_INVALID_RESULT_VALUE;
    }

    /* Power-up adc converter core */
    DL_ADC_powerUp(APP_ADC_INST);
    DEVICE_DELAY_US(5000U); /* External Reference Mode */

    /* Trigger every sequencer on both ADC instances */
    uint32_t seq;
    for (seq = 0U; seq < APP_ADC_SEQ_COUNT; ++seq)
    {
        DL_ADC_forceSequencer(APP_ADC_INST, (DL_ADC_SEQ_NUMBER)seq);
    }

    /* Wait until the converters finish their conversions */
    uint32_t timeout = APP_ADC_TIMEOUT_COUNT;
    while (DL_ADC_isBusy(APP_ADC_INST) && (timeout > 0U))
    {
        DEVICE_DELAY_US(10U);
        --timeout;
    }

    if (timeout > 0U)
    {
        App_Status.conversionDone = true;
    }
    else
    {
        App_Status.errorCount++;
    }

    /* Read all SOC results into the local buffer */
    if (App_Status.conversionDone)
    {
        uint32_t soc;
        for (soc = 0U; soc < APP_ADC_SOC_COUNT; ++soc)
        {
            App_Status.measuredResults[soc] = DL_ADC_readResult(APP_ADC_RESULT_INST, (DL_ADC_SOC_NUMBER)soc);
        }
    }

    /* Pass/Fail test – any out-of-range value (or timeout) means failure. */
    if (App_Status.conversionDone)
    {
        uint32_t j;
        for (j = 0U; j < APP_ADC_SOC_COUNT; ++j)
        {
            if (App_Status.measuredResults[j] > APP_ADC_12BIT_MAX_VALUE)
            {
                App_Status.errorCount++;
                break;
            }
        }
    }

    /* Power‑down the converter */
    DL_ADC_powerDown(APP_ADC_INST);
    DL_ADC_disablePower(APP_ADC_INST);

    App_Log_Status(&App_Status);
    LOG("\r\n [END] adc_external_reference example completed!");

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
