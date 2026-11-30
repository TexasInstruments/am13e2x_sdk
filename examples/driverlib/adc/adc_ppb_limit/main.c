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

#define APP_VREF_V               (3.3f)
#define APP_ADC_INPUT_RESOLUTION (APP_VREF_V / 4096.0f)
#define APP_ADC_TIMEOUT_COUNT    (5U) /* Simple loop‑counter timeout */

/* PPB voltage limits */
#define APP_PPB_TRIP_HIGH_LIMIT_V (2.5f) /* PPB trip high limit voltage */
#define APP_PPB_TRIP_LOW_LIMIT_V  (1.0f) /* PPB trip low limit voltage  */

/* Test voltage values */
#define APP_TEST_IN_LIMIT_V  (1.65f) /* Voltage for in-limit test  */
#define APP_TEST_TRIP_HIGH_V (3.0f)  /* Voltage for high-trip test */
#define APP_TEST_TRIP_LOW_V  (0.5f)  /* Voltage for low-trip test  */

/* ========================================================================== */
/*                 Private Typedefs                                           */
/* ========================================================================== */

typedef struct
{
    uint32_t errorCount;
    bool     isPPBTripLow;
    bool     isPPBTripHigh;
    bool     isPPBInLimit;
} App_StatusType;

/* ========================================================================== */
/*                 Private Function Prototype                                 */
/* ========================================================================== */

static uint16_t App_Adc_VoltageToCode(float voltage);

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
    LOG("[EXAMPLE]: adc_ppb_limits\r\n");
    LOG("[TYPE]:    Peripheral_functionality\r\n");
    LOG("[ABOUT]:   Demonstrates PPB limit detection for monitoring analog signals against set thresholds.\r\n");
    LOG("           \r\n");
    LOG("[REQUIREMENTS]: \r\n");
    LOG("    DAC Out pin to ADC input pin loopback\r\n");
    LOG("=============================================\r\n");
    LOG("\r\n");
    LOG("--------------------------------------------\r\n");
    LOG("[ADC] configurations\r\n");
    LOG("--------------------------------------------\r\n");
    LOG("    1 instance with Post-Processing Block (PPB1) configured with threshold limits.\r\n");
    LOG("\r\n");
    LOG("--------------------------------------------\r\n");
    LOG("[CMPSSLITE] configurations\r\n");
    LOG("--------------------------------------------\r\n");
    LOG("    Used to generate test voltages for the ADC input.\r\n");
    LOG("\r\n");
    LOG("--------------------------------------------\r\n");
    LOG("[GPIO] configurations\r\n");
    LOG("--------------------------------------------\r\n");
    LOG("    PASS LED (PASS_LED), FAIL LED (FAIL_LED).\r\n");
    LOG("\r\n");
    LOG("--------------------------------------------\r\n");
    LOG("[VREF] configurations\r\n");
    LOG("--------------------------------------------\r\n");
    LOG("    Internal reference voltage. 3.3V reference range.\r\n");
    LOG("\r\n");
    LOG("--------------------------------------------\r\n");
    LOG("[SoC] configurations\r\n");
    LOG("--------------------------------------------\r\n");
    LOG("    Interrupts - ADC EVT.\r\n");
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

    /* Test configuration and PPB Limits */
    LOG("\r\n");
    LOG(" This example demonstrates PPB1 events with the following configuration:\r\n");
    LOG("   - Trip High Limit: %.1fV\r\n", APP_PPB_TRIP_HIGH_LIMIT_V);
    LOG("   - Trip Low Limit: %.1fV\r\n", APP_PPB_TRIP_LOW_LIMIT_V);
    LOG("   - In-limit: Voltage between Trip Low and Trip High (%.1fV - %.1fV)\r\n", APP_PPB_TRIP_LOW_LIMIT_V,
        APP_PPB_TRIP_HIGH_LIMIT_V);

    /* Section‑wise PASS/FAIL results */
    LOG("\r\n");
    LOG(" [SECTION‑1] In‑limit test\r\n");
    LOG("   %s\r\n", status->isPPBInLimit ? "PASS – event triggered" : "FAIL – event NOT triggered (timeout)");
    LOG("\r\n");
    LOG(" [SECTION‑2] Trip‑high test\r\n");
    LOG("   %s\r\n", status->isPPBTripHigh ? "PASS – event triggered" : "FAIL – event NOT triggered (timeout)");
    LOG("\r\n");
    LOG(" [SECTION‑3] Trip‑low test\r\n");
    LOG("   %s\r\n", status->isPPBTripLow ? "PASS – event triggered" : "FAIL – event NOT triggered (timeout)");
    LOG("=============================================\r\n");
}

int main()
{
    Device_Init();
    SYSCFG_DL_init();

    App_Log_ExampleInfo();
    LOG(" [START]: adc_ppb_limits example started...\r\n");

    App_Status.errorCount = 0;

    App_Status.isPPBTripLow  = false;
    App_Status.isPPBTripHigh = false;
    App_Status.isPPBInLimit  = false;

    /* Power-up adc converter core */
    DL_ADC_powerUp(APP_ADC_INST);
    DEVICE_DELAY_US(5000); /* Internal Reference Mode */

    /* SECTION 1 - In-limit trigger */
    /* Drive DAC to generate input voltage */
    uint16_t dacCode = App_Adc_VoltageToCode(APP_TEST_IN_LIMIT_V);
    DL_CMPSSLITE_setDACValueLow(APP_CMPSSLITE_INST, dacCode);
    DEVICE_DELAY_US(1);

    /* Trigger SEQ1 so that it forces SOC0 */
    DL_ADC_forceSequencer(APP_ADC_INST, DL_ADC_SEQ_NUMBER1);

    uint32_t timeout = APP_ADC_TIMEOUT_COUNT;
    while (!App_Status.isPPBInLimit && (timeout > 0U))
    {
        DEVICE_DELAY_US(1);
        --timeout;
    }

    if (timeout == 0U)
    {
        App_Status.errorCount++;
    }

    /* SECTION 2 - High-trip trigger */
    /* Drive DAC to generate input voltage */
    dacCode = App_Adc_VoltageToCode(APP_TEST_TRIP_HIGH_V);
    DL_CMPSSLITE_setDACValueLow(APP_CMPSSLITE_INST, dacCode);
    DEVICE_DELAY_US(1);

    /* Trigger SEQ1 so that it forces SOC0 */
    DL_ADC_forceSequencer(APP_ADC_INST, DL_ADC_SEQ_NUMBER1);

    timeout = APP_ADC_TIMEOUT_COUNT;
    while (!App_Status.isPPBTripHigh && (timeout > 0U))
    {
        DEVICE_DELAY_US(1);
        --timeout;
    }

    if (timeout == 0U)
    {
        App_Status.errorCount++;
    }

    /* SECTION 3 - Low-trip trigger */
    /* Drive DAC to generate input voltage */
    dacCode = App_Adc_VoltageToCode(APP_TEST_TRIP_LOW_V);
    DL_CMPSSLITE_setDACValueLow(APP_CMPSSLITE_INST, dacCode);
    DEVICE_DELAY_US(1);

    /* Trigger SEQ1 so that it forces SOC0 */
    DL_ADC_forceSequencer(APP_ADC_INST, DL_ADC_SEQ_NUMBER1);

    timeout = APP_ADC_TIMEOUT_COUNT;
    while (!App_Status.isPPBTripLow && (timeout > 0U))
    {
        DEVICE_DELAY_US(1);
        --timeout;
    }

    if (timeout == 0U)
    {
        App_Status.errorCount++;
    }

    /* Power‑down the converter */
    DL_ADC_powerDown(APP_ADC_INST);
    DL_ADC_disablePower(APP_ADC_INST);

    App_Log_Status(&App_Status);
    LOG(" [END] adc_ppb_limits example completed!\r\n");

    return 0;
}

/* ========================================================================== */
/*                 Private Functions                                          */
/* ========================================================================== */

static uint16_t App_Adc_VoltageToCode(float voltage)
{
    return (uint16_t)(voltage / APP_ADC_INPUT_RESOLUTION);
}

/* ========================================================================== */
/*                 Private Callback Handlers                                  */
/* ========================================================================== */

void APP_ADC_EVT_INT_Handler(void)
{
    if (DL_ADC_getPPBTripHighStatus(APP_ADC_INST, APP_ADC_PPB1))
    {
        DL_ADC_clearPPBEventStatus(APP_ADC_INST, APP_ADC_PPB1, DL_ADC_EVT_TRIPHI);
        App_Status.isPPBTripHigh = true;
    }

    if (DL_ADC_getPPBTripLowStatus(APP_ADC_INST, APP_ADC_PPB1))
    {
        DL_ADC_clearPPBEventStatus(APP_ADC_INST, APP_ADC_PPB1, DL_ADC_EVT_TRIPLO);
        App_Status.isPPBTripLow = true;
    }

    if (DL_ADC_getPPBTripLimitStatus(APP_ADC_INST, APP_ADC_PPB1))
    {
        DL_ADC_clearPPBEventStatus(APP_ADC_INST, APP_ADC_PPB1, DL_ADC_EVT_NLIMIT);
        App_Status.isPPBInLimit = true;
    }
}

/* ========================================================================== */
/*                 Test/Debug/Other Sections                                  */
/* ========================================================================== */
