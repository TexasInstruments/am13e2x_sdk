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
#include "arch_counter.h"

/* Syscfg includes */
#include "ti_sdk_dl_config.h"

/* ========================================================================== */
/*                 Private Definitions and Macros                             */
/* ========================================================================== */

#define APP_BURST_REGS_PER_MCPWM (6U) /* 3xCMPA + 3xCMPB */
#define APP_NUM_MCPWM_INSTANCES  (2U)
#define APP_TRANSFER             (4U) /* Number of compare configs to cycle through */

/* DMA table layout: each register write = [dest_addr, value] pair */
#define APP_TABLE_WORDS_PER_PAIR      (2U)
#define APP_TABLE_WORDS_PER_CONFIG_CH (APP_BURST_REGS_PER_MCPWM * APP_TABLE_WORDS_PER_PAIR)
#define APP_TABLE_TOTAL_WORDS_CH      (APP_TRANSFER * APP_TABLE_WORDS_PER_CONFIG_CH)

#define APP_VALIDATION_STEPS     (20U)
#define APP_TIMING_TOLERANCE_PCT (5.0f)
#define APP_SOCA_EVENT_PERIOD    (3U)
#define APP_WAIT_TIMEOUT_MS      (2000U) /* Timeout for validation to complete */

#define APP_CH_M0 (0U)
#define APP_CH_M1 (1U)

/* ========================================================================== */
/*                 Private Typedefs                                           */
/* ========================================================================== */

typedef struct
{
    uint32_t errorCount;
    struct
    {
        uint16_t          setCompare[APP_VALIDATION_STEPS][APP_BURST_REGS_PER_MCPWM];
        uint16_t          actualCompare[APP_VALIDATION_STEPS][APP_BURST_REGS_PER_MCPWM];
        uint32_t          compareErrorCount;
        uint32_t          dmaTimestamp[APP_VALIDATION_STEPS];
        uint32_t          dmaInterval[APP_VALIDATION_STEPS];
        uint32_t          expecteddmaInterval;
        uint32_t          timingErrorCount;
        bool              isTestFail[APP_VALIDATION_STEPS];
        volatile uint32_t currentStep;
        volatile uint32_t configIdx;
        volatile bool     isFirstISR;
        volatile bool     validationComplete;
    } ch[APP_NUM_MCPWM_INSTANCES];
} App_StatusType;

/* ========================================================================== */
/*                 Private Function Prototype                                 */
/* ========================================================================== */

static void App_buildDmaTable(uint32_t *table, uint32_t mcpwmBase, const uint32_t *configs);
static void App_readChActiveCompare(MCPWM_Regs *mcpwm, uint16_t *buf);
static void App_handleDmaChannelISR(volatile App_StatusType *status, uint32_t chIdx, MCPWM_Regs *mcpwm,
                                    uint32_t *dmaTable, DMA_Regs *dma, uint32_t channelId);
static void App_initChStatus(volatile App_StatusType *status, uint32_t chIdx, const uint32_t *configs,
                             MCPWM_Regs *mcpwm);
static void App_evaluateChResults(volatile App_StatusType *status, uint32_t chIdx);

uint32_t compareConfigs_M0[APP_TRANSFER * APP_BURST_REGS_PER_MCPWM] = {
    /* P1A    P1B    P2A    P2B    P3A    P3B  */
    7500U, 3000U, 7000U, 2800U, 6500U, 2600U, 7000U, 2800U, 6500U, 2600U, 6000U, 2400U,
    6500U, 2600U, 6000U, 2400U, 5500U, 2200U, 6000U, 2400U, 5500U, 2200U, 5000U, 2000U,
};

uint32_t compareConfigs_M1[APP_TRANSFER * APP_BURST_REGS_PER_MCPWM] = {
    /* P1A    P1B    P2A    P2B    P3A    P3B  */
    7500U, 3000U, 7000U, 2800U, 6500U, 2600U, 7000U, 2800U, 6500U, 2600U, 6000U, 2400U,
    6500U, 2600U, 6000U, 2400U, 5500U, 2200U, 6000U, 2400U, 5500U, 2200U, 5000U, 2000U,
};

__attribute__((aligned(8))) uint32_t dmaTable_M0[APP_TABLE_TOTAL_WORDS_CH];
__attribute__((aligned(8))) uint32_t dmaTable_M1[APP_TABLE_TOTAL_WORDS_CH];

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
    LOG("[EXAMPLE]: mcpwm_dma_transfer\r\n");
    LOG("[TYPE]:    Multi_peripheral\r\n");
    LOG("[ABOUT]:   DMA table-mode transfer to MCPWM compare shadow registers with internal verification\r\n");
    LOG("           \r\n");
    LOG("[REQUIREMENTS]: \r\n");
    LOG("    No external connections required. Optionally, monitor 12 MCPWM channels on scope/logic analyzer\r\n");
    LOG("=============================================\r\n");
    LOG("\r\n");
    LOG("--------------------------------------------\r\n");
    LOG("[MCPWM] configurations\r\n");
    LOG("--------------------------------------------\r\n");
    LOG("  Instance          : APP_MCPWM0\r\n");
    LOG("    Channels Enabled: 1A,1B,2A,2B,3A,3B\r\n");
    LOG("\r\n");
    LOG("    Time Base\r\n");
    LOG("      TB Clk        : 250MHz\r\n");
    LOG("      Counter Mode  : UpCount\r\n");
    LOG("      PRD           : 8000. Freq: 31.25KHz\r\n");
    LOG("\r\n");
    LOG("    PWM 1\r\n");
    LOG("      CMPA (initial): 7200 cycles / 90%%\r\n");
    LOG("      CMPB (initial): 7200 cycles / 90%%\r\n");
    LOG("      Actions 1A    : High on Zero. Low on CMPA hit\r\n");
    LOG("      Actions 1B    : High on Zero. Low on CMPB hit\r\n");
    LOG("    PWM 2\r\n");
    LOG("      CMPA (initial): 6400 cycles / 80%%\r\n");
    LOG("      CMPB (initial): 6400 cycles / 80%%\r\n");
    LOG("      Actions 2A    : High on Zero. Low on CMPA hit\r\n");
    LOG("      Actions 2B    : High on Zero. Low on CMPB hit\r\n");
    LOG("    PWM 3\r\n");
    LOG("      CMPA (initial): 6000 cycles / 75%%\r\n");
    LOG("      CMPB (initial): 6000 cycles / 75%%\r\n");
    LOG("      Actions 3A    : High on Zero. Low on CMPA hit\r\n");
    LOG("      Actions 3B    : High on Zero. Low on CMPB hit\r\n");
    LOG("\r\n");
    LOG("    Deadband        : Unused\r\n");
    LOG("    TripZone        : Unused\r\n");
    LOG("    Event Trigger\r\n");
    LOG("      SOCA Source   : Ctr=Zero event\r\n");
    LOG("      SOCA Period   : Every 3 events (set in app)\r\n");
    LOG("\r\n");
    LOG(" Instance          : APP_MCPWM1\r\n");
    LOG("    Channels Enabled: 1A,1B,2A,2B,3A,3B\r\n");
    LOG("\r\n");
    LOG("    Time Base\r\n");
    LOG("      TB Clk        : 250MHz\r\n");
    LOG("      Counter Mode  : UpCount\r\n");
    LOG("      PRD           : 8000. Freq: 31.25KHz\r\n");
    LOG("\r\n");
    LOG("    PWM 1\r\n");
    LOG("      CMPA (initial): 7200 cycles / 90%%\r\n");
    LOG("      CMPB (initial): 7200 cycles / 90%%\r\n");
    LOG("      Actions 1A    : High on Zero. Low on CMPA hit\r\n");
    LOG("      Actions 1B    : High on Zero. Low on CMPB hit\r\n");
    LOG("    PWM 2\r\n");
    LOG("      CMPA (initial): 6400 cycles / 80%%\r\n");
    LOG("      CMPB (initial): 6400 cycles / 80%%\r\n");
    LOG("      Actions 2A    : High on Zero. Low on CMPA hit\r\n");
    LOG("      Actions 2B    : High on Zero. Low on CMPB hit\r\n");
    LOG("    PWM 3\r\n");
    LOG("      CMPA (initial): 6000 cycles / 75%%\r\n");
    LOG("      CMPB (initial): 6000 cycles / 75%%\r\n");
    LOG("      Actions 3A    : High on Zero. Low on CMPA hit\r\n");
    LOG("      Actions 3B    : High on Zero. Low on CMPB hit\r\n");
    LOG("\r\n");
    LOG("    Deadband        : Unused\r\n");
    LOG("    TripZone        : Unused\r\n");
    LOG("    Event Trigger\r\n");
    LOG("      SOCA Source   : Ctr=Zero event\r\n");
    LOG("      SOCA Period   : Every 3 events (set in app)\r\n");
    LOG("\r\n");
    LOG("--------------------------------------------\r\n");
    LOG("[DMA] configurations\r\n");
    LOG("--------------------------------------------\r\n");
    LOG("  Instance  : APP_DMA_CH0\r\n");
    LOG("    Mode        : Table\r\n");
    LOG("    Table size  : 6\r\n");
    LOG("    Src Addr Inc: Increment\r\n");
    LOG("    Trigger     : PWM0_SOCA\r\n");
    LOG("    Interrupt   : Enabled\r\n");
    LOG(" Instance  : APP_DMA_CH1\r\n");
    LOG("    Mode        : Table\r\n");
    LOG("    Table size  : 6\r\n");
    LOG("    Src Addr Inc: Increment\r\n");
    LOG("    Trigger     : PWM4_SOCA\r\n");
    LOG("    Interrupt   : Enabled\r\n");
    LOG("\r\n");
    LOG("--------------------------------------------\r\n");
    LOG("[GPIO] configurations\r\n");
    LOG("--------------------------------------------\r\n");
    LOG("    PASS LED (PASS_LED), FAIL LED (FAIL_LED).\r\n");
    LOG("\r\n");
    LOG("--------------------------------------------\r\n");
    LOG("[SoC] configurations\r\n");
    LOG("--------------------------------------------\r\n");
    LOG("    SYSCTL\r\n");
    LOG("      TBCLK     : Disabled. To be enabled in app\r\n");
    LOG("\r\n");
    LOG("    INTERRUPTS\r\n");
    LOG("      Instance  : DMA0_INT\r\n");
    LOG("        Source  : DMA\r\n");
    LOG("        Handler : DMA0_INT_Handler\r\n");
    LOG("        Priority: Default\r\n");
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
    static const char *chNames[APP_NUM_MCPWM_INSTANCES] = {"APP_MCPWM0", "APP_MCPWM1"};
    for (uint32_t chIdx = 0U; chIdx < APP_NUM_MCPWM_INSTANCES; chIdx++)
    {
        LOG("---------------------------------------------\r\n");
        if (!status->ch[chIdx].validationComplete)
        {
            LOG(" [%s] INCOMPLETE - DMA ISR did not fire. Validation incomplete\r\n", chNames[chIdx]);
            continue;
        }
        uint32_t cmpErrCount = status->ch[chIdx].compareErrorCount;
        uint32_t timErrCount = status->ch[chIdx].timingErrorCount;
        LOG(" [%s] %s\r\n", chNames[chIdx], ((cmpErrCount + timErrCount) == 0U) ? "PASS" : "FAIL");
        LOG("   Compare errors : %lu\r\n", status->ch[chIdx].compareErrorCount);
        LOG("   Timing errors  : %lu\r\n", status->ch[chIdx].timingErrorCount);
        for (uint32_t step = 0U; step < APP_VALIDATION_STEPS; step++)
        {
            uint32_t cfgIdx = step % APP_TRANSFER;
            LOG("  Step %2lu  [cfg %lu]  %s\r\n", step, cfgIdx, (status->ch[chIdx].isTestFail[step]) ? "FAIL" : "PASS");
            LOG("    Expected: \r\n");
            for (uint32_t r = 0U; r < APP_BURST_REGS_PER_MCPWM; r++)
            {
                LOG("%5u ", status->ch[chIdx].setCompare[step][r]);
            }
            LOG("\r\n");
            LOG("    Actual  : \r\n");
            for (uint32_t r = 0U; r < APP_BURST_REGS_PER_MCPWM; r++)
            {
                LOG("%5u ", status->ch[chIdx].actualCompare[step][r]);
            }
            LOG("\r\n");
            uint32_t stepInterval = status->ch[chIdx].dmaInterval[step];
            uint32_t stepExpected = status->ch[chIdx].expecteddmaInterval;
            LOG("    Interval: %lu ticks (expected: %lu)\r\n", stepInterval, stepExpected);
            LOG("\r\n");
        }
    }
    LOG("=============================================\r\n");
}

int main()
{
    Device_Init();
    SYSCFG_DL_init();

    App_Log_ExampleInfo();
    LOG(" [START]: mcpwm_dma_transfer example started...\r\n");

    App_Status.errorCount = 0;

    /* Set SOCA event period for both MCPWM instances */
    DL_MCPWM_setADCTriggerEventPrescale(APP_MCPWM0_INST, DL_MCPWM_SOC_A, APP_SOCA_EVENT_PERIOD);
    DL_MCPWM_setADCTriggerEventPrescale(APP_MCPWM1_INST, DL_MCPWM_SOC_A, APP_SOCA_EVENT_PERIOD);

    /* Build DMA table mode source arrays from compare config values */
    App_buildDmaTable(dmaTable_M0, (uint32_t)APP_MCPWM0_INST, compareConfigs_M0);
    App_buildDmaTable(dmaTable_M1, (uint32_t)APP_MCPWM1_INST, compareConfigs_M1);

    /* Initialize the compare values to be set and validation status */
    App_initChStatus(&App_Status, APP_CH_M0, compareConfigs_M0, APP_MCPWM0_INST);
    App_initChStatus(&App_Status, APP_CH_M1, compareConfigs_M1, APP_MCPWM1_INST);

    /* Set up DMA CH0 for MCPWM_0 and CH1 for MCPWM_1 */
    DL_DMA_setSrcAddr(APP_DMA_CH0_DMA_INST, APP_DMA_CH0_CHANNEL_ID, (uint32_t)&dmaTable_M0[0]);
    DL_DMA_setTransferSize(APP_DMA_CH0_DMA_INST, APP_DMA_CH0_CHANNEL_ID, APP_BURST_REGS_PER_MCPWM);
    DL_DMA_enableChannel(APP_DMA_CH0_DMA_INST, APP_DMA_CH0_CHANNEL_ID);

    DL_DMA_setSrcAddr(APP_DMA_CH1_DMA_INST, APP_DMA_CH1_CHANNEL_ID, (uint32_t)&dmaTable_M1[0]);
    DL_DMA_setTransferSize(APP_DMA_CH1_DMA_INST, APP_DMA_CH1_CHANNEL_ID, APP_BURST_REGS_PER_MCPWM);
    DL_DMA_enableChannel(APP_DMA_CH1_DMA_INST, APP_DMA_CH1_CHANNEL_ID);

    /* Enable DMA interrupt. ISR validates and re-arms both channels */
    NVIC_EnableIRQ(DMA0_INT_IRQn);

    /* Enable the TBCLK (Time Base Clock) for MCPWM.
       This starts PWM generation and SOCA triggers begin firing,
       which kick off DMA transfers each SOCA event period */
    DL_MCPWM_enableTBCLK();

    /* Wait for both channels to complete validation, with timeout */
    uint32_t timeoutCounter = APP_WAIT_TIMEOUT_MS;
    while ((!App_Status.ch[APP_CH_M0].validationComplete || !App_Status.ch[APP_CH_M1].validationComplete) &&
           (timeoutCounter > 0U))
    {
        DEVICE_DELAY_MS(1U);
        timeoutCounter--;
    }

    if (!App_Status.ch[APP_CH_M0].validationComplete)
    {
        App_Status.errorCount++;
    }
    if (!App_Status.ch[APP_CH_M1].validationComplete)
    {
        App_Status.errorCount++;
    }

    DL_MCPWM_disableTBCLK();
    NVIC_DisableIRQ(DMA0_INT_IRQn);

    /* Verify against expected values */
    if (App_Status.ch[APP_CH_M0].validationComplete)
    {
        App_evaluateChResults(&App_Status, APP_CH_M0);
    }
    if (App_Status.ch[APP_CH_M1].validationComplete)
    {
        App_evaluateChResults(&App_Status, APP_CH_M1);
    }

    App_Log_Status(&App_Status);
    LOG(" [END] mcpwm_dma_transfer example completed!\r\n");

    return 0;
}

/* ========================================================================== */
/*                 Private Functions                                          */
/* ========================================================================== */

static void App_buildDmaTable(uint32_t *table, uint32_t mcpwmBase, const uint32_t *configs)
{
    const uint32_t destAddr[APP_BURST_REGS_PER_MCPWM] = {
        mcpwmBase + MCPWM_PWM1_CMPAS, mcpwmBase + MCPWM_PWM1_CMPBS, mcpwmBase + MCPWM_PWM2_CMPAS,
        mcpwmBase + MCPWM_PWM2_CMPBS, mcpwmBase + MCPWM_PWM3_CMPAS, mcpwmBase + MCPWM_PWM3_CMPBS,
    };

    for (uint32_t t = 0U; t < APP_TRANSFER; t++)
    {
        for (uint32_t ch = 0U; ch < APP_BURST_REGS_PER_MCPWM; ch++)
        {
            uint32_t base    = (t * APP_TABLE_WORDS_PER_CONFIG_CH) + (ch * APP_TABLE_WORDS_PER_PAIR);
            table[base + 0U] = destAddr[ch];
            table[base + 1U] = configs[t * APP_BURST_REGS_PER_MCPWM + ch];
        }
    }
}

static void App_readChActiveCompare(MCPWM_Regs *mcpwm, uint16_t *buf)
{
    static const DL_MCPWM_COUNTER_COMPARE_MODULE compModules[APP_BURST_REGS_PER_MCPWM] = {
        DL_MCPWM_COUNTER_COMPARE_1A, DL_MCPWM_COUNTER_COMPARE_1B, DL_MCPWM_COUNTER_COMPARE_2A,
        DL_MCPWM_COUNTER_COMPARE_2B, DL_MCPWM_COUNTER_COMPARE_3A, DL_MCPWM_COUNTER_COMPARE_3B};
    for (uint32_t ch = 0U; ch < APP_BURST_REGS_PER_MCPWM; ch++)
    {
        buf[ch] = DL_MCPWM_getCounterCompareActiveValue(mcpwm, compModules[ch]);
    }
}

static void App_initChStatus(volatile App_StatusType *status, uint32_t chIdx, const uint32_t *configs,
                             MCPWM_Regs *mcpwm)
{
    status->ch[chIdx].compareErrorCount   = 0U;
    status->ch[chIdx].timingErrorCount    = 0U;
    status->ch[chIdx].currentStep         = 0U;
    status->ch[chIdx].configIdx           = 0U;
    status->ch[chIdx].isFirstISR          = true;
    status->ch[chIdx].validationComplete  = false;
    status->ch[chIdx].expecteddmaInterval = DL_MCPWM_getTimeBasePeriodActive(mcpwm) * APP_SOCA_EVENT_PERIOD;

    for (uint32_t step = 0U; step < APP_VALIDATION_STEPS; step++)
    {
        uint32_t config = step % APP_TRANSFER;

        status->ch[chIdx].isTestFail[step]  = false;
        status->ch[chIdx].dmaInterval[step] = 0U;

        for (uint32_t ch = 0U; ch < APP_BURST_REGS_PER_MCPWM; ch++)
        {
            status->ch[chIdx].setCompare[step][ch] = (uint16_t)configs[config * APP_BURST_REGS_PER_MCPWM + ch];
        }
    }
}

static void App_evaluateChResults(volatile App_StatusType *status, uint32_t chIdx)
{
    for (uint32_t step = 0U; step < APP_VALIDATION_STEPS; step++)
    {
        for (uint32_t ch = 0U; ch < APP_BURST_REGS_PER_MCPWM; ch++)
        {
            uint16_t actualVal   = status->ch[chIdx].actualCompare[step][ch];
            uint16_t expectedVal = status->ch[chIdx].setCompare[step][ch];
            if (actualVal != expectedVal)
            {
                status->errorCount++;
                status->ch[chIdx].compareErrorCount++;
                status->ch[chIdx].isTestFail[step] = true;
            }
        }

        uint32_t interval         = status->ch[chIdx].dmaInterval[step];
        uint32_t expectedInterval = status->ch[chIdx].expecteddmaInterval;
        float    errorPct         = fabsf((float)interval - (float)expectedInterval) / (float)expectedInterval * 100.0f;
        if (errorPct > APP_TIMING_TOLERANCE_PCT)
        {
            status->errorCount++;
            status->ch[chIdx].timingErrorCount++;
            status->ch[chIdx].isTestFail[step] = true;
        }
    }
}

static void App_handleDmaChannelISR(volatile App_StatusType *status, uint32_t chIdx, MCPWM_Regs *mcpwm,
                                    uint32_t *dmaTable, DMA_Regs *dma, uint32_t channelId)
{
    if (status->ch[chIdx].isFirstISR)
    {
        /* Skip first ISR - active regs still hold SysConfig defaults, not DMA values */
        status->ch[chIdx].isFirstISR      = false;
        status->ch[chIdx].dmaTimestamp[0] = Arch_Counter_Read32();
    }
    else
    {
        uint32_t step = status->ch[chIdx].currentStep;

        if (step < APP_VALIDATION_STEPS)
        {
            uint32_t timestamp = Arch_Counter_Read32();
            uint32_t prev =
                (step == 0U) ? status->ch[chIdx].dmaTimestamp[0] : status->ch[chIdx].dmaTimestamp[step - 1U];

            status->ch[chIdx].dmaTimestamp[step] = timestamp;
            status->ch[chIdx].dmaInterval[step]  = Arch_Counter_CalcDiff32(prev, timestamp);

            App_readChActiveCompare(mcpwm, (uint16_t *)status->ch[chIdx].actualCompare[step]);

            status->ch[chIdx].currentStep = step + 1U;

            if ((step + 1U) >= APP_VALIDATION_STEPS)
            {
                status->ch[chIdx].validationComplete = true;
            }
        }
    }

    /* Cycle to next config and re-arm DMA */
    status->ch[chIdx].configIdx++;
    if (status->ch[chIdx].configIdx >= APP_TRANSFER)
    {
        status->ch[chIdx].configIdx = 0U;
    }

    DL_DMA_setSrcAddr(dma, channelId, (uint32_t)&dmaTable[status->ch[chIdx].configIdx * APP_TABLE_WORDS_PER_CONFIG_CH]);
    DL_DMA_setTransferSize(dma, channelId, APP_BURST_REGS_PER_MCPWM);
    DL_DMA_enableChannel(dma, channelId);
}

/* ========================================================================== */
/*                 Private Callback Handlers                                  */
/* ========================================================================== */

void DMA0_INT_Handler(void)
{
    /* CH0: MCPWM_0 (triggered by PWM0_SOCA) */
    if (DL_DMA_getRawInterruptStatus(APP_DMA_CH0_DMA_INST, APP_DMA_CH0_CHANNEL_INTERRUPT_MASK))
    {
        DL_DMA_clearInterruptStatus(APP_DMA_CH0_DMA_INST, APP_DMA_CH0_CHANNEL_INTERRUPT_MASK);
        App_handleDmaChannelISR(&App_Status, APP_CH_M0, APP_MCPWM0_INST, dmaTable_M0, APP_DMA_CH0_DMA_INST,
                                APP_DMA_CH0_CHANNEL_ID);
    }

    /* CH1: MCPWM_1 (triggered by PWM4_SOCA) */
    if (DL_DMA_getRawInterruptStatus(APP_DMA_CH1_DMA_INST, APP_DMA_CH1_CHANNEL_INTERRUPT_MASK))
    {
        DL_DMA_clearInterruptStatus(APP_DMA_CH1_DMA_INST, APP_DMA_CH1_CHANNEL_INTERRUPT_MASK);
        App_handleDmaChannelISR(&App_Status, APP_CH_M1, APP_MCPWM1_INST, dmaTable_M1, APP_DMA_CH1_DMA_INST,
                                APP_DMA_CH1_CHANNEL_ID);
    }
}

/* ========================================================================== */
/*                 Test/Debug/Other Sections                                  */
/* ========================================================================== */
