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

#define APP_NORMAL_RUN_MS      (50U) /* Run PWM normally for 50ms    */
#define APP_POST_TRIP_DELAY_MS (10U) /* Delay after trip for capture */

#define APP_TIMESTAMP_DIFF_MAX (20U) /* Max difference: 20 cycles */

/* ========================================================================== */
/*                 Private Typedefs                                           */
/* ========================================================================== */

typedef struct
{
    uint32_t errorCount;

    /* Trip Zone Status */
    bool     tripZoneInterruptOccurred;
    bool     tripZoneFlagSet;
    uint32_t tripZoneFlags;

    /* ECAP Timestamps - GPIO capture first, then MCPWM trip capture */
    bool     ecapGpioCaptureOccurred;
    bool     ecapMcpwmCaptureOccurred;
    uint32_t ecapGpioFaultTimestamp;
    uint32_t ecapMcpwmFallingEdgeTimestamp;

    /* Timing Validation */
    bool     timestampValid;
    bool     timestampDiffValid;
    uint32_t timestampDifference;
} App_StatusType;

/* ========================================================================== */
/*                 Private Function Prototype                                 */
/* ========================================================================== */

static void App_ValidateTimestamp(volatile App_StatusType *status);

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
    LOG("[EXAMPLE]: mcpwm_tripzone\r\n");
    LOG("[TYPE]:    Peripheral_functionality\r\n");
    LOG("[ABOUT]:   Demonstrates MCPWM trip zone functionality with GPIO fault input\r\n");
    LOG("           \r\n");
    LOG("[REQUIREMENTS]: \r\n");
    LOG("    Monitor 2 channels of APP_MCPWM on scope/logic analyzer\r\n");
    LOG("=============================================\r\n");
    LOG("\r\n");
    LOG("--------------------------------------------\r\n");
    LOG("[MCPWM] configurations\r\n");
    LOG("--------------------------------------------\r\n");
    LOG("  Instance           : APP_MCPWM\r\n");
    LOG("   Channels Enabled : 1A, 1B\r\n");
    LOG("\r\n");
    LOG("   Time Base\r\n");
    LOG("     TB Clk         : 250MHz\r\n");
    LOG("     Counter Mode   : UpCount\r\n");
    LOG("     PRD            : 20000 cycles\r\n");
    LOG("     Frequency      : 12.5 kHz\r\n");
    LOG("\r\n");
    LOG("   PWM\r\n");
    LOG("     CMPA           : 19500 cycles (97.5% duty)\r\n");
    LOG("     CMPB           : 19500 cycles (97.5% duty)\r\n");
    LOG("     Actions 1A     : High on Zero, Low on CMPA hit\r\n");
    LOG("     Actions 1B     : High on Zero, Low on CMPB hit\r\n");
    LOG("\r\n");
    LOG("   Trip Zone\r\n");
    LOG("     Source         : GPIO (TZ1)\r\n");
    LOG("     Trip Type      : One-Shot (latched)\r\n");
    LOG("     Trip Action    : Force PWM outputs LOW\r\n");
    LOG("\r\n");
    LOG("   Event Trigger\r\n");
    LOG("     Interrupt src  : Trip Zone OST Signal\r\n");
    LOG("\r\n");
    LOG("--------------------------------------------\r\n");
    LOG("[ECAP] configurations\r\n");
    LOG("--------------------------------------------\r\n");
    LOG("  Instance 1        : APP_ECAP_TRIP_INPUT_CAPTURE\r\n");
    LOG("   Mode             : One-shot Capture\r\n");
    LOG("   Input Source     : GPIO trip input (event1)\r\n");
    LOG("   Sync Source      : APP_MCPWM SYNCOUT (Ctr == Zero)\r\n");
    LOG("   Interrupt        : On event1 capture\r\n");
    LOG("\r\n");
    LOG(" Instance 2         : APP_ECAP_MCPWM_CAPTURE\r\n");
    LOG("   Mode             : Continuous Capture\r\n");
    LOG("   Input Source     : MCPWM trip event (event2)\r\n");
    LOG("   Sync Source      : APP_MCPWM SYNCOUT (Ctr == Zero)\r\n");
    LOG("   Interrupt        : On event2 capture\r\n");
    LOG("\r\n");
    LOG("--------------------------------------------\r\n");
    LOG("[GPIO] configurations\r\n");
    LOG("--------------------------------------------\r\n");
    LOG("  Instance 1         : APP_TZ_GPIO_TRIP_GEN_PIN\r\n");
    LOG("   Purpose          : Trip generator - toggles to trigger trip\r\n");
    LOG("\r\n");
    LOG(" Instance 2         : APP_TZ_GPIO_TRIP_IN_PIN\r\n");
    LOG("   Purpose          : Trip input - connected to TZ1\r\n");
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
    LOG("   Instance         : APP_MCPWM_INT\r\n");
    LOG("     Source         : APP_MCPWM\r\n");
    LOG("     Handler        : APP_MCPWM_INT_Handler\r\n");
    LOG("\r\n");
    LOG("   Instance         : APP_ECAP_TRIP_INPUT_CAPTURE_INT\r\n");
    LOG("     Source         : ECAP0\r\n");
    LOG("     Handler        : APP_ECAP_TRIP_INPUT_CAPTURE_INT_Handler\r\n");
    LOG("\r\n");
    LOG("   Instance         : APP_ECAP_MCPWM_CAPTURE_INT\r\n");
    LOG("     Source         : ECAP1\r\n");
    LOG("     Handler        : APP_ECAP_MCPWM_CAPTURE_INT_Handler\r\n");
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
    LOG(" [TRIP ZONE STATUS]\r\n");
    LOG("   Interrupt occurred        : %s\r\n", status->tripZoneInterruptOccurred ? "YES" : "NO");
    LOG("   Trip flag set             : %s\r\n", status->tripZoneFlagSet ? "YES" : "NO");
    LOG("\r\n");
    LOG(" [ECAP TIMESTAMP CAPTURE]\r\n");
    LOG("   GPIO fault edge captured            : %s\r\n", status->ecapGpioCaptureOccurred ? "YES" : "NO");
    LOG("   MCPWM output falling edge captured  : %s\r\n", status->ecapMcpwmCaptureOccurred ? "YES" : "NO");
    LOG("   GPIO fault edge timestamp           : %lu cycles\r\n", status->ecapGpioFaultTimestamp);
    LOG("   MCPWM output falling edge timestamp : %lu cycles\r\n", status->ecapMcpwmFallingEdgeTimestamp);
    LOG("\r\n");
    LOG(" [TIMING VALIDATION]\r\n");
    LOG("   Both timestamps valid     : %s\r\n", status->timestampValid ? "YES" : "NO");
    LOG("   Timestamp diff valid      : %s\r\n", status->timestampDiffValid ? "YES" : "NO");
    LOG("   Time difference           : %lu cycles\r\n", status->timestampDifference);
    if (status->errorCount != 0)
    {
        LOG("\r\n");
        LOG(" [ERROR BREAKDOWN]\r\n");
    }
    if (!status->tripZoneInterruptOccurred)
    {
        LOG("   - Trip zone interrupt did not occur\r\n");
    }
    if (!status->tripZoneFlagSet)
    {
        LOG("   - Trip zone flag not set\r\n");
    }
    if (!status->ecapGpioCaptureOccurred)
    {
        LOG("   - GPIO ECAP capture did not occur\r\n");
    }
    if (!status->ecapMcpwmCaptureOccurred)
    {
        LOG("   - MCPWM ECAP capture did not occur\r\n");
    }
    if (!status->timestampValid)
    {
        LOG("   - One or both timestamps are zero/invalid\r\n");
    }
    if (!status->timestampDiffValid)
    {
        LOG("   - Timestamp difference invalid (should be positive and <= %u cycles)\r\n", APP_TIMESTAMP_DIFF_MAX);
    }
    LOG("=============================================\r\n");
}

int main()
{
    Device_Init();
    SYSCFG_DL_init();

    App_Log_ExampleInfo();
    LOG(" [START]: mcpwm_tripzone example started...\r\n");

    App_Status.errorCount = 0;

    App_Status.tripZoneInterruptOccurred     = false;
    App_Status.tripZoneFlagSet               = false;
    App_Status.tripZoneFlags                 = 0;
    App_Status.ecapGpioCaptureOccurred       = false;
    App_Status.ecapMcpwmCaptureOccurred      = false;
    App_Status.ecapGpioFaultTimestamp        = 0;
    App_Status.ecapMcpwmFallingEdgeTimestamp = 0;
    App_Status.timestampValid                = false;
    App_Status.timestampDiffValid            = false;
    App_Status.timestampDifference           = 0;

    /* Enable input buffer on PWM output pin so INPUTXBAR can read it */
    DL_GPIO_setInputEnableBit(APP_MCPWM_1A_GPIO_NUM, DL_GPIO_INPUT_ENABLE);

    /* Enable the TBCLK for MCPWM */
    DL_MCPWM_enableTBCLK();

    /* Start both ECAP counters - synced to a common source, enabling direct timestamp comparison */
    DL_ECAP_startCounter(APP_ECAP_TRIP_INPUT_CAPTURE_INST);
    DL_ECAP_startCounter(APP_ECAP_MCPWM_CAPTURE_INST);
    DL_ECAP_enableTimeStampCapture(APP_ECAP_TRIP_INPUT_CAPTURE_INST);
    DL_ECAP_enableTimeStampCapture(APP_ECAP_MCPWM_CAPTURE_INST);

    DEVICE_DELAY_MS(APP_NORMAL_RUN_MS);

    /* Trigger trip zone by toggling GPIO (simulate fault condition) */
    DL_GPIO_togglePins(APP_TZ_GPIO_TRIP_GEN_PORT, APP_TZ_GPIO_TRIP_GEN_PIN);

    /* Wait for trip to propagate and be captured */
    DEVICE_DELAY_MS(APP_POST_TRIP_DELAY_MS);

    /* Read trip zone flags */
    App_Status.tripZoneFlags   = DL_MCPWM_getTripZoneFlagStatus(APP_MCPWM_INST);
    App_Status.tripZoneFlagSet = (App_Status.tripZoneFlags != 0);

    /* Read timestamps from ECAP registers after trip */
    App_Status.ecapGpioFaultTimestamp = DL_ECAP_getEventTimeStamp(APP_ECAP_TRIP_INPUT_CAPTURE_INST, DL_ECAP_EVENT_1);
    App_Status.ecapMcpwmFallingEdgeTimestamp = DL_ECAP_getEventTimeStamp(APP_ECAP_MCPWM_CAPTURE_INST, DL_ECAP_EVENT_2);

    /* Stop MCPWM and both ECAP counters */
    DL_MCPWM_disableTBCLK();
    DL_ECAP_stopCounter(APP_ECAP_TRIP_INPUT_CAPTURE_INST);
    DL_ECAP_stopCounter(APP_ECAP_MCPWM_CAPTURE_INST);

    /* Validate trip zone interrupt occurred */
    if (!App_Status.tripZoneInterruptOccurred)
    {
        App_Status.errorCount++;
    }

    /* Validate trip zone flag is set */
    if (!App_Status.tripZoneFlagSet)
    {
        App_Status.errorCount++;
    }

    /* Validate both ECAP captures occurred */
    if (!App_Status.ecapGpioCaptureOccurred)
    {
        App_Status.errorCount++;
    }
    if (!App_Status.ecapMcpwmCaptureOccurred)
    {
        App_Status.errorCount++;
    }

    /* Validate timestamp */
    App_ValidateTimestamp(&App_Status);

    App_Log_Status(&App_Status);
    LOG(" [END] mcpwm_tripzone example completed!\r\n");

    return 0;
}

/* ========================================================================== */
/*                 Private Functions                                          */
/* ========================================================================== */

static void App_ValidateTimestamp(volatile App_StatusType *status)
{
    /* Read volatile values into local variables */
    uint32_t gpioFaultTimestamp        = status->ecapGpioFaultTimestamp;
    uint32_t mcpwmFallingEdgeTimestamp = status->ecapMcpwmFallingEdgeTimestamp;

    /* Check if both timestamps are valid (non-zero) */
    if ((gpioFaultTimestamp > 0) && (mcpwmFallingEdgeTimestamp > 0))
    {
        status->timestampValid = true;
    }
    else
    {
        status->timestampValid = false;
        status->errorCount++;
    }

    /* Check timestamp difference is within limit */
    status->timestampDifference = mcpwmFallingEdgeTimestamp - gpioFaultTimestamp;
    if (status->timestampDifference > 0 && status->timestampDifference <= APP_TIMESTAMP_DIFF_MAX)
    {
        status->timestampDiffValid = true;
    }
    else
    {
        status->timestampDiffValid = false;
        status->errorCount++;
    }
}

/* ========================================================================== */
/*                 Private Callback Handlers                                  */
/* ========================================================================== */

void APP_MCPWM_INT_Handler()
{
    App_Status.tripZoneInterruptOccurred = true;

    /* Clear trip zone interrupt */
    DL_MCPWM_clearInterrupt(APP_MCPWM_INST, DL_MCPWM_INT_TZ_OST);
}

void APP_ECAP_TRIP_INPUT_CAPTURE_INT_Handler()
{
    uint32_t ecapStatus;

    /* Check which capture event occurred */
    ecapStatus = DL_ECAP_getInterruptSource(APP_ECAP_TRIP_INPUT_CAPTURE_INST);

    if (ecapStatus & DL_ECAP_ISR_SOURCE_CEVT1)
    {
        App_Status.ecapGpioCaptureOccurred = true;

        DL_ECAP_clearInterrupt(APP_ECAP_TRIP_INPUT_CAPTURE_INST, DL_ECAP_ISR_SOURCE_CEVT1);
    }
    else
    {
        DL_ECAP_clearInterrupt(APP_ECAP_TRIP_INPUT_CAPTURE_INST, ecapStatus);
    }
}

void APP_ECAP_MCPWM_CAPTURE_INT_Handler()
{
    uint32_t ecapStatus;

    /* Check which capture event occurred */
    ecapStatus = DL_ECAP_getInterruptSource(APP_ECAP_MCPWM_CAPTURE_INST);

    if (ecapStatus & DL_ECAP_ISR_SOURCE_CEVT2)
    {
        App_Status.ecapMcpwmCaptureOccurred = true;

        DL_ECAP_clearInterrupt(APP_ECAP_MCPWM_CAPTURE_INST, DL_ECAP_ISR_SOURCE_CEVT2);
    }
    else
    {
        DL_ECAP_clearInterrupt(APP_ECAP_MCPWM_CAPTURE_INST, ecapStatus);
    }
}

/* ========================================================================== */
/*                 Test/Debug/Other Sections                                  */
/* ========================================================================== */
