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
    LOG("=============================================\r\n");
    LOG("[EXAMPLE]: adc_external_reference\r\n");
    LOG("[TYPE]:    Peripheral_functionality\r\n");
    LOG("[ABOUT]:   ADC conversion with External Reference Voltage\r\n");
    LOG("           \r\n");
    LOG("[REQUIREMENTS]: \r\n");
    LOG("    Analog signal input to ADC pin\r\n");
    LOG("    External Reference Voltage (VREFHI): 2.5V or 3.3V\r\n");
    LOG("=============================================\r\n");
    LOG("\r\n");
    LOG("--------------------------------------------\r\n");
    LOG("[ADC] configurations\r\n");
    LOG("--------------------------------------------\r\n");
    LOG("  Instance  : APP_ADC0\r\n");
    LOG("    Sequencers  : 4\r\n");
    LOG("    SEQ1        :\r\n");
    LOG("      SOCs      : SOC0 to SOC3 - same channel for all\r\n");
    LOG("    SEQ2        :\r\n");
    LOG("      SOCs      : SOC4 to SOC7 - same channel for all\r\n");
    LOG("    SEQ3        :\r\n");
    LOG("      SOCs      : SOC8 to SOC11 - same channel for all\r\n");
    LOG("    SEQ4        :\r\n");
    LOG("      SOCs      : SOC12 to SOC15 - same channel for all\r\n");
    LOG("    Interrupts  : \r\n");
    LOG("      INT1      : Disabled\r\n");
    LOG("      INT2      : Disabled\r\n");
    LOG("      INT3      : Disabled\r\n");
    LOG("      INT4      : Disabled\r\n");
    LOG("\r\n");
    LOG("--------------------------------------------\r\n");
    LOG("[VREF] configurations\r\n");
    LOG("--------------------------------------------\r\n");
    LOG("    Reference   : External\r\n");
    LOG("      Mode      : Full-scale (2.5V/3.3V)\r\n");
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
    if (App_Status.conversionDone)
    {
        LOG("\r\n");
        LOG(" Few ADC conversion results:\r\n");
        uint32_t i;
        for (i = 0U; i < APP_ADC_RESULTS_SOC; ++i)
        {
            LOG(" ADC0 : SOC%-2u = %u\r\n", i, (unsigned)App_Status.measuredResults[i]);
        }
    }
    else
    {
        LOG(" [ERROR] ADC conversion timeout\r\n");
    }
    LOG("=============================================\r\n");
}

int main()
{
    Device_Init();
    SYSCFG_DL_init();

    App_Log_ExampleInfo();
    LOG(" [START]: adc_external_reference example started...\r\n");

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
    LOG(" [END] adc_external_reference example completed!\r\n");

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
