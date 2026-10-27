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
#define APP_VREF_V                 (3.3f)
#define APP_ADC_INPUT_RESOLUTION   (APP_VREF_V / 4096.0f)
#define APP_PGA_TEST_SAMPLES       (5)
#define APP_PGA_GAIN_EXPECTED      (4.0f)
#define APP_PGA_GAIN_TOLERANCE_PCT (5.0f)
#define APP_TIMEOUT                (20U)
#define APP_WAIT_TIME_US           (2U * 1000000)
/* ========================================================================== */
/*                 Private Typedefs                                           */
/* ========================================================================== */

typedef struct
{
    uint32_t errorCount;
    float    vIn[APP_PGA_TEST_SAMPLES];
    float    vOut[APP_PGA_TEST_SAMPLES];
    float    measuredGains[APP_PGA_TEST_SAMPLES];
    uint32_t gainErrorCount;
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
    LOG("\r\n[EXAMPLE]: pga_noninverting_mode");
    LOG("\r\n[TYPE]:    Peripheral_functionality");
    LOG("\r\n[ABOUT]:   Non-inverting mode with known gain");
    LOG("\r\n           DAC -> PGA -> ADC");
    LOG("\r\n[REQUIREMENTS]: ");
    LOG("\r\n    DAC Out pin to PGA input pin loopback");
    LOG("\r\n=============================================");
    LOG("\r\n");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n[PGA] configurations");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n    Mode: Non-inverting");
    LOG("\r\n    Gain: 4x");
    LOG("\r\n");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n[ADC] configurations");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n    Sequencers: 1");
    LOG("\r\n    SOCs: 1");
    LOG("\r\n    Trigger: Software");
    LOG("\r\n");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n[CMPSSLITE] configurations");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n    High Comparator subysystem:");
    LOG("\r\n        COMPH: Unused");
    LOG("\r\n        DAC  : Unused");
    LOG("\r\n    Low Comparator subysystem:");
    LOG("\r\n        COMPH: Unused");
    LOG("\r\n        DAC  : Used");
    LOG("\r\n");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n[SoC] configurations");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n    SYSCTL");
    LOG("\r\n      CMPxL DAC Output      : Enable");
    LOG("\r\n      Analog Reference VREF : Internal 3.3V");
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
    LOG("\r\n Total Samples Tested   : %d", APP_PGA_TEST_SAMPLES);
    LOG("\r\n Expected PGA Gain      : %.2fx", (double)APP_PGA_GAIN_EXPECTED);
    LOG("\r\n Gain Tolerance         : ±%.1f %%", (double)APP_PGA_GAIN_TOLERANCE_PCT);
    for (uint32_t i = 0; i < APP_PGA_TEST_SAMPLES; i++)
    {
        LOG("\r\n   Input (V)          : %.3f V", (double)status->vIn[i]);
        LOG("\r\n   Measured Output (V): %.3f V", (double)status->vOut[i]);
        LOG("\r\n   Measured Gain      : %.2fx", (double)status->measuredGains[i]);
        LOG("\r\n");
    }
    LOG("\r\n Samples with Gain Error  : %lu", status->gainErrorCount);
    LOG("\r\n=============================================");
}

static uint16_t App_Adc_VoltageToCode(float voltage)
{
    return (uint16_t)(voltage / APP_ADC_INPUT_RESOLUTION);
}
static float App_Adc_CodeToVoltage(uint16_t code)
{
    return ((float)code * APP_ADC_INPUT_RESOLUTION);
}

int main()
{
    Device_Init();
    SYSCFG_DL_init();

    App_Log_ExampleInfo();
    LOG("\r\n [START]: pga_noninverting_mode example started...");

    App_Status.errorCount = 0;

    /* Prepare test input - a ramp that avoids saturation */
    for (uint32_t i = 0; i < APP_PGA_TEST_SAMPLES; i++)
    {
        App_Status.vIn[i]  = (i + 1) * ((APP_VREF_V / APP_PGA_GAIN_EXPECTED) / APP_PGA_TEST_SAMPLES);
        App_Status.vOut[i] = 0;
    }

    /* Enable PGA */
    DL_PGA_enable(APP_PGA_INST);

    /* Initialize ADC to sample PGA output */
    DL_ADC_powerUp(APP_ADC_INST);
    DEVICE_DELAY_US(5000); /* Power up time in internal reference mode*/
    DL_ADC_enableSequencer(APP_ADC_INST, DL_ADC_SEQ_NUMBER1);

    for (uint32_t i = 0; i < APP_PGA_TEST_SAMPLES; i++)
    {
        /* Drive DAC to generate input voltage */
        uint16_t dacCode = App_Adc_VoltageToCode(App_Status.vIn[i]);
        DL_CMPSSLITE_setDACValueLow(APP_CMPSSLITE_INST, dacCode);

        /* Sufficient time for DAC output to settle and obseve on pin */
        DEVICE_DELAY_US(APP_WAIT_TIME_US);

        /* Sample PGA output voltage from ADC */
        DL_ADC_forceSequencer(APP_ADC_INST, DL_ADC_SEQ_NUMBER1);
        DEVICE_DELAY_US(1);
        uint32_t timeout = APP_TIMEOUT;
        while (DL_ADC_isBusy(APP_ADC_INST) && (timeout > 0U))
        {
            DEVICE_DELAY_US(1);
            --timeout;
        }
        if (timeout == 0U)
        {
            App_Status.errorCount++;
        }
        else
        {
            uint16_t adcCode = DL_ADC_readResult(APP_ADC_RESULT_INST, DL_ADC_SOC_NUMBER0);

            App_Status.vOut[i] = App_Adc_CodeToVoltage(adcCode);
        }

        float vOut                  = App_Status.vOut[i];
        float vIn                   = App_Status.vIn[i];
        App_Status.measuredGains[i] = vOut / vIn;

        /* Check Gain error */
        float gainErrorPct =
            fabsf((App_Status.measuredGains[i] - APP_PGA_GAIN_EXPECTED) / APP_PGA_GAIN_EXPECTED) * 100.0f;

        if (gainErrorPct > APP_PGA_GAIN_TOLERANCE_PCT)
        {
            App_Status.errorCount++;
            App_Status.gainErrorCount++;
        }
    }

    App_Log_Status(&App_Status);
    LOG("\r\n [END] pga_noninverting_mode example completed!");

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
