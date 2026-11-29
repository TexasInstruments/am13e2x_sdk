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

#define APP_ADC_NUM_ITERATIONS (10U) /* Number of iterations to perform */
#define APP_ADC_TIMEOUT_COUNT  (3U)  /* Simple loop‑counter timeout     */

#define APP_ADC_SEQ1_FIFO_COUNT (2U) /* Number of FIFO words for Sequencer 1 (SOC0-3)  */
#define APP_ADC_SEQ2_FIFO_COUNT (6U) /* Number of FIFO words for Sequencer 2 (SOC4-15) */

#define APP_ADC_SEQ1_SOC_COUNT (APP_ADC_SEQ1_FIFO_COUNT * 2U) /* 4 SOCs for Sequencer 1  */
#define APP_ADC_SEQ2_SOC_COUNT (APP_ADC_SEQ2_FIFO_COUNT * 2U) /* 12 SOCs for Sequencer 2 */

#define APP_ADC_12BIT_MAX_VALUE (4095U) /* Maximum value for 12-bit ADC */

/* ========================================================================== */
/*                 Private Typedefs                                           */
/* ========================================================================== */

typedef struct
{
    uint32_t errorCount;
    bool     seq1FifoReady;
    bool     seq2FifoReady;
    uint16_t seq1Results[4];
    uint16_t seq2Results[12];
    uint16_t iterationSeq1Results[APP_ADC_NUM_ITERATIONS][2];
    uint16_t iterationSeq2Results[APP_ADC_NUM_ITERATIONS][2];
    bool     seq1PendingReadsError[APP_ADC_NUM_ITERATIONS];
    bool     seq2PendingReadsError[APP_ADC_NUM_ITERATIONS];
    bool     fifoTimeout[APP_ADC_NUM_ITERATIONS];
    bool     iterationPassed[APP_ADC_NUM_ITERATIONS];
} App_StatusType;

/* ========================================================================== */
/*                 Private Function Prototype                                 */
/* ========================================================================== */

static bool App_Adc_WaitForFifo(uint32_t timeout);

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
    LOG("\r\n[EXAMPLE]: adc_results_fifo");
    LOG("\r\n[TYPE]:    Peripheral_functionality");
    LOG("\r\n[ABOUT]:   Demonstrates efficient ADC data collection using per‑sequencer hardware FIFO buffers.");
    LOG("\r\n           ");
    LOG("\r\n[REQUIREMENTS]: ");
    LOG("\r\n    Analog signal input to ADC pin");
    LOG("\r\n=============================================");
    LOG("\r\n");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n[ADC] configurations");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n    1 instance, 2 sequencers (SEQ1 and SEQ2). SEQ1 handles SOC0-SOC3, SEQ2 handles SOC4-SOC15.");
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
    LOG("\r\n    Interrupts - ADC INT1 and INT2.");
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
    uint32_t i;
    for (i = 0; i < APP_ADC_NUM_ITERATIONS; ++i)
    {
        LOG("\r\n\r\n Iteration %u", (unsigned)(i + 1));
        if (status->fifoTimeout[i])
        {
            LOG("\r\n   [ERROR] FIFO timeout");
        }
        else
        {
            uint16_t seq1soc0Result = status->iterationSeq1Results[i][0];
            uint16_t seq1soc1Result = status->iterationSeq1Results[i][1];
            uint16_t seq2soc4Result = status->iterationSeq2Results[i][0];
            uint16_t seq2soc5Result = status->iterationSeq2Results[i][1];
            LOG("\r\n   SEQ1: SOC0 = %u SOC1 = %u | SEQ2: SOC4 = %u SOC5 = %u", (unsigned)seq1soc0Result,
                (unsigned)seq1soc1Result, (unsigned)seq2soc4Result, (unsigned)seq2soc5Result);
            if (status->seq1PendingReadsError[i])
            {
                LOG("\r\n   [ERROR] SEQ1 - Unexpected pending reads count");
            }
            if (status->seq2PendingReadsError[i])
            {
                LOG("\r\n   [ERROR] SEQ2 - Unexpected pending reads count");
            }
            if (status->iterationPassed[i])
            {
                LOG("\r\n   [PASS] All results valid");
            }
            else
            {
                LOG("\r\n   [FAIL] Out‑of‑range result");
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
    LOG("\r\n [START]: adc_results_fifo example started...");

    App_Status.errorCount = 0;

    uint32_t idx;
    for (idx = 0; idx < APP_ADC_NUM_ITERATIONS; ++idx)
    {
        App_Status.iterationPassed[idx]       = false;
        App_Status.seq1PendingReadsError[idx] = false;
        App_Status.seq2PendingReadsError[idx] = false;
        App_Status.fifoTimeout[idx]           = false;
    }

    uint32_t i, j;

    /* Power-up adc converter core */
    DL_ADC_powerUp(APP_ADC_INST);
    DEVICE_DELAY_US(5000); /* Internal Reference Mode */

    /* Run the conversion N times – forcing the sequencer each time */
    for (i = 0U; i < APP_ADC_NUM_ITERATIONS; ++i)
    {
        /* Reset the flags for this iteration */
        App_Status.seq1FifoReady = false;
        App_Status.seq2FifoReady = false;

        /* Clear all results */
        for (j = 0U; j < APP_ADC_SEQ1_SOC_COUNT; ++j)
        {
            App_Status.seq1Results[j] = 0U;
        }
        for (j = 0U; j < APP_ADC_SEQ2_SOC_COUNT; ++j)
        {
            App_Status.seq2Results[j] = 0U;
        }

        /* Trigger sequencer 1 then sequencer 2 */
        DL_ADC_forceSequencer(APP_ADC_INST, DL_ADC_SEQ_NUMBER1);
        DL_ADC_forceSequencer(APP_ADC_INST, DL_ADC_SEQ_NUMBER2);

        /* Wait until the FIFO‑ready ISR fires or timeout */
        if (App_Adc_WaitForFifo(APP_ADC_TIMEOUT_COUNT))
        {
            bool              allResultsValid = true;
            volatile uint32_t pendingReads;

            /* Read FIFO words for Sequencer‑1 (SOC0-3) */
            for (j = 0U; j < APP_ADC_SEQ1_FIFO_COUNT; ++j)
            {
                uint32_t fifoWord                 = DL_ADC_readSeqFIFOResult(APP_ADC_RESULT_INST, DL_ADC_SEQ_NUMBER1);
                App_Status.seq1Results[j * 2]     = (uint16_t)(fifoWord & 0xFFFFU);          /* Even SOC */
                App_Status.seq1Results[j * 2 + 1] = (uint16_t)((fifoWord >> 16U) & 0xFFFFU); /* Odd SOC  */

                /* Verify pending reads after each read operation */
                pendingReads = DL_ADC_getPendingReads(APP_ADC_RESULT_INST, DL_ADC_SEQ_NUMBER1);

                if (j < (APP_ADC_SEQ1_FIFO_COUNT - 1))
                {
                    if (pendingReads != (APP_ADC_SEQ1_FIFO_COUNT - j - 1))
                    {
                        App_Status.seq1PendingReadsError[i] = true;
                        App_Status.errorCount++;
                    }
                }
            }

            /* Read FIFO words for Sequencer‑2 (SOC4-15) */
            for (j = 0U; j < APP_ADC_SEQ2_FIFO_COUNT; ++j)
            {
                uint32_t fifoWord                 = DL_ADC_readSeqFIFOResult(APP_ADC_RESULT_INST, DL_ADC_SEQ_NUMBER2);
                App_Status.seq2Results[j * 2]     = (uint16_t)(fifoWord & 0xFFFFU);          /* Even SOC */
                App_Status.seq2Results[j * 2 + 1] = (uint16_t)((fifoWord >> 16U) & 0xFFFFU); /* Odd SOC  */

                /* Verify pending reads after each read operation */
                pendingReads = DL_ADC_getPendingReads(APP_ADC_RESULT_INST, DL_ADC_SEQ_NUMBER2);

                if (j < (APP_ADC_SEQ2_FIFO_COUNT - 1))
                {
                    if (pendingReads != (APP_ADC_SEQ2_FIFO_COUNT - j - 1))
                    {
                        App_Status.seq2PendingReadsError[i] = true;
                        App_Status.errorCount++;
                    }
                }
            }

            /* Store 2 results per sequencer for logging */
            App_Status.iterationSeq1Results[i][0] = App_Status.seq1Results[0];
            App_Status.iterationSeq1Results[i][1] = App_Status.seq1Results[1];
            App_Status.iterationSeq2Results[i][0] = App_Status.seq2Results[0];
            App_Status.iterationSeq2Results[i][1] = App_Status.seq2Results[1];

            /* Check if all the results are inside the 12‑bit range */
            for (j = 0U; j < APP_ADC_SEQ1_SOC_COUNT; ++j)
            {
                if (App_Status.seq1Results[j] > APP_ADC_12BIT_MAX_VALUE)
                {
                    allResultsValid = false;
                }
            }

            for (j = 0U; j < APP_ADC_SEQ2_SOC_COUNT; ++j)
            {
                if (App_Status.seq2Results[j] > APP_ADC_12BIT_MAX_VALUE)
                {
                    allResultsValid = false;
                }
            }

            if (allResultsValid)
            {
                App_Status.iterationPassed[i] = true;
            }
            else
            {
                App_Status.iterationPassed[i] = false;
                App_Status.errorCount++;
            }
        }
        else
        {
            App_Status.fifoTimeout[i] = true;
            App_Status.errorCount++;
        }
    }

    /* Power‑down the converter */
    DL_ADC_powerDown(APP_ADC_INST);
    DL_ADC_disablePower(APP_ADC_INST);

    App_Log_Status(&App_Status);
    LOG("\r\n [END] adc_results_fifo example completed!");

    return 0;
}

/* ========================================================================== */
/*                 Private Functions                                          */
/* ========================================================================== */

static bool App_Adc_WaitForFifo(uint32_t timeout)
{
    while ((!App_Status.seq1FifoReady || !App_Status.seq2FifoReady) && (timeout > 0U))
    {
        DEVICE_DELAY_US(10);
        --timeout;
    }
    return (App_Status.seq1FifoReady && App_Status.seq2FifoReady);
}

/* ========================================================================== */
/*                 Private Callback Handlers                                  */
/* ========================================================================== */

void APP_ADC_INT1_INT_Handler(void)
{
    if (DL_ADC_isSeqFIFOValid(APP_ADC_RESULT_INST, DL_ADC_SEQ_NUMBER1))
    {
        DL_ADC_clearInterruptStatus(APP_ADC_INST, DL_ADC_INT_NUMBER1);
        App_Status.seq1FifoReady = true;
    }
}

void APP_ADC_INT2_INT_Handler(void)
{
    if (DL_ADC_isSeqFIFOValid(APP_ADC_RESULT_INST, DL_ADC_SEQ_NUMBER2))
    {
        DL_ADC_clearInterruptStatus(APP_ADC_INST, DL_ADC_INT_NUMBER2);
        App_Status.seq2FifoReady = true;
    }
}

/* ========================================================================== */
/*                 Test/Debug/Other Sections                                  */
/* ========================================================================== */
