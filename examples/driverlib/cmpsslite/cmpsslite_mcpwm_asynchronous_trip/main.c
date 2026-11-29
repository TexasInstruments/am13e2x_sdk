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

#define APP_CMPSS_DAC_TRIP_VALUE (3072U) /* CMPSS DAC value to trigger comparator */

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

    /* ECAP Timestamps - CMPSS capture first, then MCPWM trip capture */
    bool     ecapCmpssCaptureOccurred;
    bool     ecapMcpwmCaptureOccurred;
    uint32_t ecapCmpssTripHTimestamp;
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
    LOG("\r\n=============================================");
    LOG("\r\n[EXAMPLE]: cmpsslite_mcpwm_asynchronous_trip");
    LOG("\r\n[TYPE]:    Multi_peripheral");
    LOG("\r\n[ABOUT]:   Demonstrates MCPWM trip zone triggered by CMPSSLITE comparator");
    LOG("\r\n           ");
    LOG("\r\n[REQUIREMENTS]: ");
    LOG("\r\n    Monitor 2 channels of APP_MCPWM on scope/logic analyzer");
    LOG("\r\n=============================================");
    LOG("\r\n");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n[CMPSSLITE] configurations");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n  Instance 1         : APP_CMPSSLITE0");
    LOG("\r\n   Purpose          : Trip Zone trigger generator (TZ1)");
    LOG("\r\n   Comparator       : HIGH comparator");
    LOG("\r\n   + Input (pos)    : External pin HP0 (DAC output from APP_CMPSSLITE1)");
    LOG("\r\n   - Input (ref)    : Internal DAC, threshold = 2048 (~1.65V)");
    LOG("\r\n   Output type      : Asynchronous");
    LOG("\r\n   Output           : CTRIPH to PWMXBAR TZ1");
    LOG("\r\n   Hysteresis       : None");
    LOG("\r\n");
    LOG("\r\n  Instance 2         : APP_CMPSSLITE1");
    LOG("\r\n   Purpose          : Analog input generator for APP_CMPSSLITE0");
    LOG("\r\n   Comparator       : Not used");
    LOG("\r\n   LOW DAC          : Initial = 0V, raised to 3072 (~2.48V) to trigger trip");
    LOG("\r\n   DAC output       : Routed externally (DACOUT) to APP_CMPSSLITE0 HP0 pin");
    LOG("\r\n   Hysteresis       : None");
    LOG("\r\n");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n[MCPWM] configurations");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n  Instance           : APP_MCPWM");
    LOG("\r\n   Channels Enabled : 1A, 1B");
    LOG("\r\n");
    LOG("\r\n   Time Base");
    LOG("\r\n     TB Clk         : 250MHz");
    LOG("\r\n     Counter Mode   : UpCount");
    LOG("\r\n     PRD            : 20000 cycles");
    LOG("\r\n     Frequency      : 12.5 kHz");
    LOG("\r\n");
    LOG("\r\n   PWM");
    LOG("\r\n     CMPA           : 19500 cycles (97.5% duty)");
    LOG("\r\n     CMPB           : 19500 cycles (97.5% duty)");
    LOG("\r\n     Actions 1A     : High on Zero, Low on CMPA hit");
    LOG("\r\n     Actions 1B     : High on Zero, Low on CMPB hit");
    LOG("\r\n");
    LOG("\r\n   Trip Zone");
    LOG("\r\n     Source         : CMPSSLITE (TZ1)");
    LOG("\r\n     Trip Type      : One-Shot (latched)");
    LOG("\r\n     Trip Action    : Force PWM outputs LOW");
    LOG("\r\n");
    LOG("\r\n   Event Trigger");
    LOG("\r\n     Interrupt src  : Trip Zone OST Signal");
    LOG("\r\n");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n[ECAP] configurations");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n  Instance 1        : APP_ECAP_TRIP_INPUT_CAPTURE");
    LOG("\r\n   Mode             : One-shot Capture");
    LOG("\r\n   Input Source     : CMPSS trip output (event1)");
    LOG("\r\n   Sync Source      : APP_MCPWM SYNCOUT (Ctr == Zero)");
    LOG("\r\n   Interrupt        : On event1 capture");
    LOG("\r\n");
    LOG("\r\n Instance 2         : APP_ECAP_MCPWM_CAPTURE");
    LOG("\r\n   Mode             : Continuous Capture");
    LOG("\r\n   Input Source     : MCPWM trip event (event2)");
    LOG("\r\n   Sync Source      : APP_MCPWM SYNCOUT (Ctr == Zero)");
    LOG("\r\n   Interrupt        : On event2 capture");
    LOG("\r\n");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n[VREF] configurations");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n  Reference          : Internal");
    LOG("\r\n   Mode             : 3.3V range");
    LOG("\r\n");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n[SoC] configurations");
    LOG("\r\n--------------------------------------------");
    LOG("\r\n  SYSCTL");
    LOG("\r\n   TBCLK            : Disabled. To be enabled in app");
    LOG("\r\n");
    LOG("\r\n INTERRUPTS");
    LOG("\r\n   Instance         : APP_MCPWM_INT");
    LOG("\r\n     Source         : APP_MCPWM");
    LOG("\r\n     Handler        : APP_MCPWM_INT_Handler");
    LOG("\r\n");
    LOG("\r\n   Instance         : APP_ECAP_TRIP_INPUT_CAPTURE_INT");
    LOG("\r\n     Source         : ECAP0");
    LOG("\r\n     Handler        : APP_ECAP_TRIP_INPUT_CAPTURE_INT_Handler");
    LOG("\r\n");
    LOG("\r\n   Instance         : APP_ECAP_MCPWM_CAPTURE_INT");
    LOG("\r\n     Source         : ECAP1");
    LOG("\r\n     Handler        : APP_ECAP_MCPWM_CAPTURE_INT_Handler");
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
    LOG("\r\n");
    LOG("\r\n [TRIP ZONE STATUS]");
    LOG("\r\n   Interrupt occurred        : %s", status->tripZoneInterruptOccurred ? "YES" : "NO");
    LOG("\r\n   Trip flag set             : %s", status->tripZoneFlagSet ? "YES" : "NO");
    LOG("\r\n");
    LOG("\r\n [ECAP TIMESTAMP CAPTURE]");
    LOG("\r\n   CMPSS TRIPH fault edge captured      : %s", status->ecapCmpssCaptureOccurred ? "YES" : "NO");
    LOG("\r\n   MCPWM output falling edge captured  : %s", status->ecapMcpwmCaptureOccurred ? "YES" : "NO");
    LOG("\r\n   CMPSS TRIPH fault edge timestamp    : %lu cycles", status->ecapCmpssTripHTimestamp);
    LOG("\r\n   MCPWM output falling edge timestamp : %lu cycles", status->ecapMcpwmFallingEdgeTimestamp);
    LOG("\r\n");
    LOG("\r\n [TIMING VALIDATION]");
    LOG("\r\n   Both timestamps valid     : %s", status->timestampValid ? "YES" : "NO");
    LOG("\r\n   Timestamp diff valid      : %s", status->timestampDiffValid ? "YES" : "NO");
    LOG("\r\n   Time difference           : %lu cycles", status->timestampDifference);
    if (status->errorCount != 0)
    {
        LOG("\r\n");
        LOG("\r\n [ERROR BREAKDOWN]");
    }
    if (!status->tripZoneInterruptOccurred)
    {
        LOG("\r\n   - Trip zone interrupt did not occur");
    }
    if (!status->tripZoneFlagSet)
    {
        LOG("\r\n   - Trip zone flag not set");
    }
    if (!status->ecapCmpssCaptureOccurred)
    {
        LOG("\r\n   - CMPSS ECAP capture did not occur");
    }
    if (!status->ecapMcpwmCaptureOccurred)
    {
        LOG("\r\n   - MCPWM ECAP capture did not occur");
    }
    if (!status->timestampValid)
    {
        LOG("\r\n   - One or both timestamps are zero/invalid");
    }
    if (!status->timestampDiffValid)
    {
        LOG("\r\n   - Timestamp difference invalid (should be positive and <= %u cycles)", APP_TIMESTAMP_DIFF_MAX);
    }
    LOG("\r\n=============================================");
}

int main()
{
    Device_Init();
    SYSCFG_DL_init();

    App_Log_ExampleInfo();
    LOG("\r\n [START]: cmpsslite_mcpwm_asynchronous_trip example started...");

    App_Status.errorCount = 0;

    App_Status.tripZoneInterruptOccurred     = false;
    App_Status.tripZoneFlagSet               = false;
    App_Status.tripZoneFlags                 = 0;
    App_Status.ecapCmpssCaptureOccurred      = false;
    App_Status.ecapMcpwmCaptureOccurred      = false;
    App_Status.ecapCmpssTripHTimestamp       = 0;
    App_Status.ecapMcpwmFallingEdgeTimestamp = 0;
    App_Status.timestampValid                = false;
    App_Status.timestampDiffValid            = false;
    App_Status.timestampDifference           = 0;

    /* Enable input buffer on PWM output pin so INPUTXBAR can read it */
    DL_GPIO_setInputEnableBit(APP_MCPWM_1A_GPIO_NUM, DL_GPIO_INPUT_ENABLE);

    /* Enable the TBCLK (Time Base Clock) for MCPWM */
    DL_MCPWM_enableTBCLK();

    /* Start both ECAP counters to track timestamps - they are synced together by a common source (MCPWM) */
    DL_ECAP_startCounter(APP_ECAP_TRIP_INPUT_CAPTURE_INST);
    DL_ECAP_startCounter(APP_ECAP_MCPWM_CAPTURE_INST);
    DL_ECAP_enableTimeStampCapture(APP_ECAP_TRIP_INPUT_CAPTURE_INST);
    DL_ECAP_enableTimeStampCapture(APP_ECAP_MCPWM_CAPTURE_INST);

    DEVICE_DELAY_MS(APP_NORMAL_RUN_MS);

    /* Generate fault: raise CMPSSLITE1 DAC output above CMPSSLITE0 threshold, crossing the comparator trip point */
    DL_CMPSSLITE_setDACValueLow(APP_CMPSSLITE1_INST, APP_CMPSS_DAC_TRIP_VALUE);

    /* Wait for trip to propagate through CMPSS -> PWMXBAR -> MCPWM */
    DEVICE_DELAY_MS(APP_POST_TRIP_DELAY_MS);

    /* Read trip zone flags */
    App_Status.tripZoneFlags   = DL_MCPWM_getTripZoneFlagStatus(APP_MCPWM_INST);
    App_Status.tripZoneFlagSet = (App_Status.tripZoneFlags != 0);

    /* Read timestamps from ECAP registers after trip */
    App_Status.ecapCmpssTripHTimestamp = DL_ECAP_getEventTimeStamp(APP_ECAP_TRIP_INPUT_CAPTURE_INST, DL_ECAP_EVENT_1);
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
    if (!App_Status.ecapCmpssCaptureOccurred)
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
    LOG("\r\n [END] cmpsslite_mcpwm_asynchronous_trip example completed!");

    return 0;
}

/* ========================================================================== */
/*                 Private Functions                                          */
/* ========================================================================== */

static void App_ValidateTimestamp(volatile App_StatusType *status)
{
    /* Read volatile values into local variables */
    uint32_t cmpssTripHTimestamp       = status->ecapCmpssTripHTimestamp;
    uint32_t mcpwmFallingEdgeTimestamp = status->ecapMcpwmFallingEdgeTimestamp;

    /* Check if both timestamps are valid (non-zero) */
    if ((cmpssTripHTimestamp > 0) && (mcpwmFallingEdgeTimestamp > 0))
    {
        status->timestampValid = true;
    }
    else
    {
        status->timestampValid = false;
        status->errorCount++;
    }

    /* Check timestamp difference is within limit */
    status->timestampDifference = mcpwmFallingEdgeTimestamp - cmpssTripHTimestamp;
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
        App_Status.ecapCmpssCaptureOccurred = true;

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
