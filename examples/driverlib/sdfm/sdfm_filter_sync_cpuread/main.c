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
#include "dl_sdfm.h"
#include "dl_epwm.h"
#include "dl_mcpwm.h"

/* Syscfg includes */
#include "ti_sdk_dl_config.h"

/* ========================================================================== */
/*                 Private Definitions and Macros                             */
/* ========================================================================== */

#define APP_SDFM_INST        (SDFM0)
#define APP_SDFM_NUM_FILTERS (4U)
#define APP_SDFM_DATA_OSR    (128U)
#define APP_SDFM_DATA_SHIFT  (7U)
#define APP_MAX_SAMPLES      (16U)
#define APP_WAIT_TIMEOUT_MS  (100U)

/* ========================================================================== */
/*                 Private Typedefs                                           */
/* ========================================================================== */

typedef struct
{
    uint32_t          errorCount;
    volatile int16_t  filterResult[APP_SDFM_NUM_FILTERS][APP_MAX_SAMPLES];
    volatile uint32_t sampleCount;
    volatile bool     sampleCaptureComplete;
} App_StatusType;

/* ========================================================================== */
/*                 Private Function Prototype                                 */
/* ========================================================================== */

static void App_configSdfm(void);
static void App_configGpioPinmux(void);
static void App_configEpwm(void);
static void App_configSysctl(void);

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
    LOG("\r\n[EXAMPLE]: sdfm_filter_sync_cpuread");
    LOG("\r\n[TYPE]:    Peripheral_functionality");
    LOG("\r\n[ABOUT]:   Configure all 4 SDFM data filters, read filter output from CPU in SDFM ISR");
    LOG("\r\n           ");
    LOG("\r\n[REQUIREMENTS]: ");
    LOG("\r\n    External Sigma-Delta modulator data bitstreams, modulator clock loopback from EPWM)");
    LOG("\r\n=============================================");
    LOG("\r\n");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n[SDFM] configurations");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n    Instance             : APP_SDFM");
    LOG("\r\n    Filters enabled      : 1, 2, 3, 4");
    LOG("\r\n    Filter 1 clock       : SD1_C1");
    LOG("\r\n    Filter 2 clock       : SD1_C1; share filter 1's clock");
    LOG("\r\n    Filter 3 clock       : SD1_C1; share filter 1's clock");
    LOG("\r\n    Filter 4 clock       : SD1_C1; share filter 1's clock");
    LOG("\r\n    Data filter          : Sinc3, OSR = 128, 16-bit output, shift = 7");
    LOG("\r\n    Interrupts           : For all 4 filters ");
    LOG("\r\n                         : Data filter acknowledge - enabled");
    LOG("\r\n                         : Modulator failure - enabled");
    LOG("\r\n");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n[EPWM] configurations");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n     MODE      : UpCount");
    LOG("\r\n    PRD       : 20 cycles");
    LOG("\r\n    Actions   : Toggle output A on Period hit.");
    LOG("\r\n    Output    : PWM_A");
    LOG("\r\n");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n[SoC] configurations");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n    INTERRUPTS");
    LOG("\r\n      Instance  : SDFM0_INT");
    LOG("\r\n      Handler   : SDFM0_IRQHandler");
    LOG("\r\n      Priority  : Default");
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
    LOG("\r\n Samples captured     : %lu / %u", status->sampleCount, APP_MAX_SAMPLES);
    if (status->sampleCaptureComplete)
    {
        for (uint32_t sample = 0U; sample < APP_MAX_SAMPLES; sample++)
        {
            int16_t res0, res1, res2, res3;
            res0 = status->filterResult[0U][sample];
            res1 = status->filterResult[1U][sample];
            res2 = status->filterResult[2U][sample];
            res3 = status->filterResult[3U][sample];
            LOG("\r\n   Sample %2lu : F1=%6d  F2=%6d  F3=%6d  F4=%6d", sample, res0, res1, res2, res3);
        }
    }
    else
    {
        LOG("\r\n   No data filter acknowledge interrupts were seen before the timeout.");
        LOG("\r\n   Connect Sigma-Delta modulator clock;");
    }
    LOG("\r\n=============================================");
}

int main()
{
    Device_Init();
    SYSCFG_DL_init();

    App_Log_ExampleInfo();
    LOG("\r\n [START]: sdfm_filter_sync_cpuread example started...");

    App_Status.errorCount = 0;

    App_Status.sampleCount           = 0U;
    App_Status.sampleCaptureComplete = false;
    uint32_t timeoutCounter          = APP_WAIT_TIMEOUT_MS;

    App_configSysctl();
    App_configGpioPinmux();
    App_configEpwm();
    App_configSdfm();

    /* Enable main interrupt so that any of the filter interrupts can trigger the SDFM interrupt to the CPU */
    DL_SDFM_enableMainInterrupt(APP_SDFM_INST);
    NVIC_EnableIRQ(SDFM0_INT_IRQn);

    /* Wait for the ISR to capture APP_MAX_SAMPLES data-ready events, with a timeout in case no external
     * Sigma-Delta modulator bitstream is connected to drive the filters. */
    while (!App_Status.sampleCaptureComplete && (timeoutCounter > 0U))
    {
        DEVICE_DELAY_MS(1U);
        timeoutCounter--;
    }

    NVIC_DisableIRQ(SDFM0_INT_IRQn);
    DL_SDFM_disableMainInterrupt(APP_SDFM_INST);

    if (!App_Status.sampleCaptureComplete)
    {
        App_Status.errorCount++;
    }

    App_Log_Status(&App_Status);
    LOG("\r\n [END] sdfm_filter_sync_cpuread example completed!");

    return 0;
}

/* ========================================================================== */
/*                 Private Functions                                          */
/* ========================================================================== */

/* Reset and power up the SDFM and EPWM peripherals used by this example */
static void App_configSysctl(void)
{
    DL_SYSCTL_resetPeripheral(DL_SYSCTL_RESET_SDFM0);
    DL_SYSCTL_enablePower(DL_SYSCTL_PWREN_SDFM0);

    DL_SYSCTL_resetPeripheral(DL_SYSCTL_RESET_EPWM4);
    DL_SYSCTL_enablePower(DL_SYSCTL_PWREN_EPWM4);
    DL_Common_delayCycles(100);
}

/* Configure the IOMUX pinmux for the EPWM output and the SDFM clock/data inputs */
static void App_configGpioPinmux(void)
{
    /* Generate the Sigma-Delta modulator clock on EPWM4_1A (PA18) by toggling the output every time-base
     * period event; this drives SDFM0 C1's modulator clock input in place of an external clock source. */
    DL_GPIO_initPeripheralOutputFunction(IOMUX_PINCM_PA18, IOMUX_PA18_ETPWM4_1A);

    /* SDFM0 C1 - PA9: shared modulator clock input for all 4 filter channels */
    DL_GPIO_initPeripheralInputFunction(IOMUX_PINCM_PA9, IOMUX_PA9_SD0_C1);
    DL_GPIO_setInputEnableBit(IOMUX_PINCM_PA9, DL_GPIO_INPUT_ENABLE);

    /* SDFM0 D1-D4: one modulator data bitstream input per filter channel */
    /* SDFM0 D1 - PA10 (filter 1) */
    DL_GPIO_initPeripheralInputFunction(IOMUX_PINCM_PA10, IOMUX_PA10_SD0_D1);
    DL_GPIO_setInputEnableBit(IOMUX_PINCM_PA10, DL_GPIO_INPUT_ENABLE);
    /* SDFM0 D2 - PA5 (filter 2) */
    DL_GPIO_initPeripheralInputFunction(IOMUX_PINCM_PA5, IOMUX_PA5_SD0_D2);
    DL_GPIO_setInputEnableBit(IOMUX_PINCM_PA5, DL_GPIO_INPUT_ENABLE);
    /* SDFM0 D3 - PA25 (filter 3) */
    DL_GPIO_initPeripheralInputFunction(IOMUX_PINCM_PA25, IOMUX_PA25_SD0_D3);
    DL_GPIO_setInputEnableBit(IOMUX_PINCM_PA25, DL_GPIO_INPUT_ENABLE);
    /* SDFM0 D4 - PA8 (filter 4) */
    DL_GPIO_initPeripheralInputFunction(IOMUX_PINCM_PA8, IOMUX_PA8_SD0_D4);
    DL_GPIO_setInputEnableBit(IOMUX_PINCM_PA8, DL_GPIO_INPUT_ENABLE);
}

/* Configure EPWM as a free-running toggle output that serves as a clock source */
static void App_configEpwm(void)
{
    DL_EPWM_setTimeBasePeriod((EPWM_Regs *)ETPWM4_BASE, 20);
    DL_EPWM_setTimeBaseCounterMode((EPWM_Regs *)ETPWM4_BASE, DL_EPWM_TIME_BASE_COUNT_MODE_UP);
    DL_EPWM_setActionQualifierAction((EPWM_Regs *)ETPWM4_BASE, DL_EPWM_ACTION_QUALIFIER_OUTPUT_MODULE_A,
                                     DL_EPWM_ACTION_QUALIFIER_OUTPUT_TOGGLE,
                                     DL_EPWM_ACTION_QUALIFIER_OUTPUT_EVENT_TIMEBASE_PERIOD);

    /* Start the shared time-base clock so EPWM4's time-base counter runs */
    DL_MCPWM_enableTBCLK();
}

/* Configure all 4 SDFM data filters (clock source, comparator, data filter, interrupts) and synchronize
 * them via the main filter enable bit */
static void App_configSdfm(void)
{
    DL_SDFM_FILTER_NUMBER filter[APP_SDFM_NUM_FILTERS] = {DL_SDFM_FILTER_1, DL_SDFM_FILTER_2, DL_SDFM_FILTER_3,
                                                          DL_SDFM_FILTER_4};

    for (uint32_t i = 0U; i < APP_SDFM_NUM_FILTERS; i++)
    {
        if (filter[i] == DL_SDFM_FILTER_1)
        {
            /* Filter 1 clocks from its own SD1_C1 pin, driven by the EPWM4_1A clock signal generated in main() */
            DL_SDFM_selectClockSource(APP_SDFM_INST, filter[i], DL_SDFM_CHANNEL_CLK);
        }
        else
        {
            /* Filters 2-4 share filter 1's SD1 clock instead of using their own clock pins */
            DL_SDFM_selectClockSource(APP_SDFM_INST, filter[i], DL_SDFM_SD1_CLK);
        }

        /* Input Control Unit: Modulator clock rate = modulator data rate */
        DL_SDFM_setupModulatorClock(APP_SDFM_INST, filter[i], DL_SDFM_MODULATOR_CLK_EQUAL_DATA_RATE);

        /* Data Filter Unit: Sinc3 filter, OSR = 128, 16-bit output format, filter enabled, shift = 7 */
        DL_SDFM_configDataFilter(
            APP_SDFM_INST, ((uint16_t)filter[i] | (uint16_t)DL_SDFM_FILTER_SINC_3 | DL_SDFM_SET_OSR(APP_SDFM_DATA_OSR)),
            ((uint16_t)DL_SDFM_DATA_FORMAT_16_BIT | DL_SDFM_FILTER_ENABLE | DL_SDFM_SHIFT_VALUE(APP_SDFM_DATA_SHIFT)));

        /* PWM compare signals are not used to synchronize/reset the filters in this example */
        DL_SDFM_disableExternalReset(APP_SDFM_INST, filter[i]);

        /* Enable modulator failure and data filter acknowledge interrupts for this filter */
        DL_SDFM_enableInterrupt(APP_SDFM_INST, filter[i],
                                (DL_SDFM_MODULATOR_FAILURE_INTERRUPT | DL_SDFM_DATA_FILTER_ACKNOWLEDGE_INTERRUPT));

        DL_SDFM_enableFilter(APP_SDFM_INST, filter[i]);
    }

    /* Enable main filter bit: unless this bit is set none of the filter modules can be enabled. All the filter
     * modules are synchronized when the main filter bit is enabled after the individual filter modules. */
    DL_SDFM_enableMainFilter(APP_SDFM_INST);
}

/* ========================================================================== */
/*                 Private Callback Handlers                                  */
/* ========================================================================== */

void SDFM0_IRQHandler(void)
{
    DL_SDFM_FILTER_NUMBER filter[APP_SDFM_NUM_FILTERS] = {DL_SDFM_FILTER_1, DL_SDFM_FILTER_2, DL_SDFM_FILTER_3,
                                                          DL_SDFM_FILTER_4};

    if (!App_Status.sampleCaptureComplete)
    {
        uint32_t sample = App_Status.sampleCount;

        for (uint32_t i = 0U; i < APP_SDFM_NUM_FILTERS; i++)
        {
            App_Status.filterResult[i][sample] = (int16_t)(DL_SDFM_getFilterData(APP_SDFM_INST, filter[i]) >> 16U);
        }

        App_Status.sampleCount = sample + 1U;
        if (App_Status.sampleCount >= APP_MAX_SAMPLES)
        {
            App_Status.sampleCaptureComplete = true;
        }
    }

    /* Clear all pending SDFM interrupt flags */
    DL_SDFM_clearInterruptFlag(APP_SDFM_INST, DL_SDFM_ALL_INTERRUPT_FLAGS_MASK);
}

/* ========================================================================== */
/*                 Test/Debug/Other Sections                                  */
/* ========================================================================== */
