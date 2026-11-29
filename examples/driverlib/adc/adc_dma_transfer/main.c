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

#define APP_ADC_SAMPLE_SIZE        (1024U)                     /* Number of ADC results               */
#define APP_ADC_FIFO_SAMPLES       (APP_ADC_SAMPLE_SIZE >> 1U) /* 2 results per FIFO word             */
#define APP_ADC_NUM_ITERATIONS     (10U)                       /* Number of iterations to perform     */
#define APP_ADC_INVALID_FIFO_VALUE (0xFFFFFFFFU)               /* Value to prefill destination buffer */
#define APP_ADC_12BIT_MAX_VALUE    (4095U)                     /* Maximum value for 12-bit ADC        */
#define APP_DMA_TIMEOUT_COUNT      (100U)                      /* Simple loop‑counter timeout         */

/* ========================================================================== */
/*                 Private Typedefs                                           */
/* ========================================================================== */

typedef struct
{
    uint32_t errorCount;
    bool     dmaComplete;
    uint32_t adcSamples[APP_ADC_FIFO_SAMPLES];
    bool     iterationTimeout[APP_ADC_NUM_ITERATIONS];
    uint32_t iterationPass[APP_ADC_NUM_ITERATIONS];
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
    LOG("\r\n[EXAMPLE]: adc_dma_transfer");
    LOG("\r\n[TYPE]:    Multi_peripheral");
    LOG("\r\n[ABOUT]:   Conversion triggered by software and results moved to RAM with DMA.");
    LOG("\r\n           ");
    LOG("\r\n[REQUIREMENTS]: ");
    LOG("\r\n    Analog signal input to ADC pin");
    LOG("\r\n=============================================");
    LOG("\r\n");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n[ADC] configurations");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n    1 instance, 2 SOCs (SOC0, SOC1) on SEQ1.");
    LOG("\r\n");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n[DMA] configurations");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n    1 instance in repeated single transfer mode.");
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
    LOG("\r\n    Interrupts - DMAINT1 of ADC and DMA interrupt.");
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

    /* Log timeout errors */
    uint32_t i;
    for (i = 0U; i < APP_ADC_NUM_ITERATIONS; ++i)
    {
        if (status->iterationTimeout[i])
        {
            LOG("\r\n [ERROR] Iteration %u – DMA timeout", (unsigned)(i + 1U));
        }
    }

    /* Log pass/fail for each iteration */
    for (i = 0U; i < APP_ADC_NUM_ITERATIONS; ++i)
    {
        if (!status->iterationTimeout[i])
        {
            if (status->iterationPass[i] == 1U)
            {
                LOG("\r\n [PASS] Iteration %u – All samples within 12‑bit range", (unsigned)(i + 1U));
            }
            else
            {
                LOG("\r\n [FAIL] Iteration %u – Sample out of range", (unsigned)(i + 1U));
            }
        }
    }
    LOG("\r\n=============================================");
}

int main()
{
    Device_Init();
    SYSCFG_DL_init();

    App_Log_ExampleInfo();
    LOG("\r\n [START]: adc_dma_transfer example started...");

    App_Status.errorCount = 0;

    uint32_t idx;
    for (idx = 0U; idx < APP_ADC_NUM_ITERATIONS; ++idx)
    {
        App_Status.iterationTimeout[idx] = false;
        App_Status.iterationPass[idx]    = 0U;
    }

    /* Power-up adc convertor core */
    DL_ADC_powerUp(APP_ADC_INST);
    DEVICE_DELAY_US(5000); /* Internal Reference Mode */

    /* DMA configuration – source = ADC FIFO, dest = RAM buffer */
    DL_DMA_setSrcAddr(APP_DMA_INST, APP_CHANNEL_ID, (uint32_t)(&APP_ADC_RESULT_INST->ADCSEQ1FIFORESULT));
    DL_DMA_setDestAddr(APP_DMA_INST, APP_CHANNEL_ID, (uint32_t)&App_Status.adcSamples[0]);
    DL_DMA_enableChannel(APP_DMA_INST, APP_CHANNEL_ID);

    /* Run the conversion N times – forcing the sequencer each time */
    uint32_t i;
    for (i = 0U; i < APP_ADC_NUM_ITERATIONS; ++i)
    {
        /* Reset flag for this iteration */
        App_Status.dmaComplete = false;

        /* Prefill result array with out-of-range values */
        uint32_t j;
        for (j = 0U; j < APP_ADC_FIFO_SAMPLES; ++j)
        {
            App_Status.adcSamples[j] = APP_ADC_INVALID_FIFO_VALUE;
        }

        /* Trigger SEQ1 to force SOC0 and SOC1 */
        for (j = 0U; j < APP_ADC_FIFO_SAMPLES; ++j)
        {
            DL_ADC_forceSequencer(APP_ADC_INST, DL_ADC_SEQ_NUMBER1);
            DL_Common_delayCycles(200);
        }

        /* Wait for DMA transfer to finish */
        uint32_t timeout = APP_DMA_TIMEOUT_COUNT;
        while (!App_Status.dmaComplete && (timeout > 0U))
        {
            DL_Common_delayCycles(10);
            --timeout;
        }

        if (!App_Status.dmaComplete)
        {
            App_Status.iterationTimeout[i] = true;
            App_Status.errorCount++;
            continue;
        }

        /* Verify that all transferred samples are inside the 12‑bit range */
        bool iterPass = true;
        for (j = 0U; j < APP_ADC_FIFO_SAMPLES; ++j)
        {
            uint16_t evenResult = (uint16_t)(App_Status.adcSamples[j] & 0xFFFFU);
            uint16_t oddResult  = (uint16_t)((App_Status.adcSamples[j] >> 16U) & 0xFFFFU);
            if ((evenResult > APP_ADC_12BIT_MAX_VALUE) || (oddResult > APP_ADC_12BIT_MAX_VALUE))
            {
                iterPass = false;
                break;
            }
        }

        if (iterPass)
        {
            App_Status.iterationPass[i] = 1U;
        }
        else
        {
            App_Status.errorCount++;
        }
    }

    /* Reset the DMA channel */
    DL_DMA_resetChannel(APP_DMA_INST, APP_CHANNEL_ID);

    /* Power‑down the converter */
    DL_ADC_powerDown(APP_ADC_INST);
    DL_ADC_disablePower(APP_ADC_INST);

    App_Log_Status(&App_Status);
    LOG("\r\n [END] adc_dma_transfer example completed!");

    return 0;
}

/* ========================================================================== */
/*                 Private Functions                                          */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Callback Handlers                                  */
/* ========================================================================== */

void DMA0_INT_Handler(void)
{
    if (DL_DMA_getRawInterruptStatus(APP_DMA_INST, APP_CHANNEL_INTERRUPT_MASK))
    {
        DL_DMA_clearInterruptStatus(APP_DMA_INST, APP_CHANNEL_INTERRUPT_MASK);
        App_Status.dmaComplete = true;
    }
}

/* ========================================================================== */
/*                 Test/Debug/Other Sections                                  */
/* ========================================================================== */
