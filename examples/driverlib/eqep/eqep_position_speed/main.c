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

/* IQ Math definitions */
#define GLOBAL_Q     (24U)
#define _IQ15toIQ(A) ((long)(A) << (GLOBAL_Q - 15))
#define _IQ24(A)     (long)((A) * 16777216.0L)
#define _IQ(A)       _IQ24(A)
#define _IQmpy(A, B) ((A) * (B))
#define _IQdiv(A, B) ((float)(A) / (float)(B))
typedef int64_t _iq;

#define APP_EQEP_COUNTER_FREQ_MHZ  (250U) /* EQEP counter clock frequency in MHz */
#define APP_EQEP_RESOLUTION_FACTOR (4U)   /* 2X resolution × 2 quadrature signals = 4 counts per cycle */

#define APP_EQEP_UNIT_TIMER_PERIOD     (250000000U) /* Unit timer period in EQEP counter cycles (1 second at 250 MHz) */
#define APP_EQEP_UNIT_TIMER_PERIOD_SEC ((float)APP_EQEP_UNIT_TIMER_PERIOD / (APP_EQEP_COUNTER_FREQ_MHZ * 1000000UL))

#define APP_EQEP_CAP_PRESCALE         (128U) /* Capture clock prescaler */
#define APP_EQEP_UPEVNT_PRESCALE      (2U)   /* Unit position event prescaler (2 position increments) */
#define APP_EQEP_PRESCALED_CAP_CLK_HZ ((APP_EQEP_COUNTER_FREQ_MHZ * 1000000UL) / APP_EQEP_CAP_PRESCALE)

#define APP_EQEP_ENCODER_RESOLUTION (12000U) /* Encoder counts per revolution */
#define APP_EQEP_BASE_RPM_FR        (60U)    /* Convert rev/sec to RPM for 1-second FR measurement period (60/1) */
#define APP_EQEP_BASE_RPM_PR        (60U)    /* Convert rev/sec to RPM for PR method */
#define APP_EQEP_MECH_SCALER        (5592U)  /* 1/12000 in Q26 fixed-point format (0.9999/12000) */

#define APP_EXPECTED_SPEED_RPM  (40U) /* Expected speed: 8000 counts/1sec × 60/12000 = 40 RPM */
#define APP_SPEED_TOLERANCE_RPM (5U)  /* Allow ±5 RPM tolerance */

#define APP_WAIT_TIMEOUT_US (5000000U)

/* ========================================================================== */
/*                 Private Typedefs                                           */
/* ========================================================================== */

typedef struct
{
    uint32_t errorCount;
    uint32_t frErrorCount;
    uint32_t prErrorCount;
    _iq      newPosCnt;
    _iq      oldPosCnt;
    uint32_t frInterruptCount;
    bool     frValidationComplete;
    bool     prValidationComplete;
    int16_t  directionQEP;
    _iq      speedFR;
    int16_t  speedRPMFR;
    int16_t  speedRPMPR;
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
    LOG("[EXAMPLE]: eqep_position_speed\r\n");
    LOG("[TYPE]:    Peripheral_functionality\r\n");
    LOG("[ABOUT]:   Speed measurement using EQEP (FR and PR methods)\r\n");
    LOG("           MCPWM -> GPIO -> Ext loopback -> GPIO -> INPUTXBAR -> EQEP\r\n");
    LOG("[REQUIREMENTS]: \r\n");
    LOG("    PWM pin to GPIO pin loopback\r\n");
    LOG("=============================================\r\n");
    LOG("\r\n");
    LOG("--------------------------------------------\r\n");
    LOG("[EQEP] configurations\r\n");
    LOG("--------------------------------------------\r\n");
    LOG("  Instance          : APP_EQEP\r\n");
    LOG("\r\n");
    LOG("    Frequency Register (FR) Method\r\n");
    LOG("      Unit Timer Period : 250000000 cycles (250 MHz counter)\r\n");
    LOG("      Timer Interrupt   : Unit Timeout Event\r\n");
    LOG("\r\n");
    LOG("    Period Register (PR) Method\r\n");
    LOG("      Capture Prescale  : 128\r\n");
    LOG("      Unit Position Event Prescale : 2\r\n");
    LOG("\r\n");
    LOG("    Inputs\r\n");
    LOG("      QEPA (Phase A)  : APP_INPUTXBAR_0 -> APP_MCPWM 1A\r\n");
    LOG("      QEPB (Phase B)  : APP_INPUTXBAR_1 -> APP_MCPWM 2A\r\n");
    LOG("      INDEX           : APP_INPUTXBAR_2 -> APP_MCPWM 2B\r\n");
    LOG("\r\n");
    LOG("--------------------------------------------\r\n");
    LOG("[MCPWM] configurations (Test Signal Generation)\r\n");
    LOG("--------------------------------------------\r\n");
    LOG("  Instance          : APP_MCPWM\r\n");
    LOG("    Channels Enabled: 1A,1B,2A,2B\r\n");
    LOG("    TB Clk           : 250MHz / 4 = 62.5MHz\r\n");
    LOG("    Counter Mode     : Up-Down\r\n");
    LOG("    Period           : 15623 cycles\r\n");
    LOG("\r\n");
    LOG("    PWM 1A\r\n");
    LOG("      CMPA           : 7812 cycles\r\n");
    LOG("      Action         : High on Zero, Low on Period\r\n");
    LOG("    PWM 1B\r\n");
    LOG("      CMPB           : 3906 cycles\r\n");
    LOG("      Action         : Low on Zero\r\n");
    LOG("    PWM 2A\r\n");
    LOG("      CMPA           : 7812 cycles\r\n");
    LOG("      Action         : Low on Zero, High on CMPA UP, Low on CMPA Down\r\n");
    LOG("    PWM 2B\r\n");
    LOG("      CMPB           : 3906 cycles\r\n");
    LOG("      Action         : Low on Zero\r\n");
    LOG("\r\n");
    LOG("--------------------------------------------\r\n");
    LOG("[INTERRUPTS]\r\n");
    LOG("--------------------------------------------\r\n");
    LOG("    Instance  : APP_EQEP_INT\r\n");
    LOG("      Source  : EQEP (Unit Timeout)\r\n");
    LOG("      Handler : APP_EQEP_INT_Handler\r\n");
    LOG("      Priority: Default\r\n");
    LOG("\r\n");
}

void App_Log_Status(volatile App_StatusType *status)
{
    LOG("=============================================\r\n");
    if (status->errorCount == 0U)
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

    if (!status->frValidationComplete)
    {
        LOG(" [FR] unit timeout event did not fire\r\n");
    }
    else
    {
        LOG(" [FR] Measured Speed: %d RPM, Expected Speed: %d RPM\r\n", status->speedRPMFR, APP_EXPECTED_SPEED_RPM);
    }

    if (!status->prValidationComplete)
    {
        LOG(" [PR] unit position event did not fire\r\n");
    }
    else
    {
        LOG(" [PR] Measured Speed: %d RPM, Expected Speed: %d RPM\r\n", status->speedRPMPR, APP_EXPECTED_SPEED_RPM);
    }

    LOG(" [FR] Error count: %lu\r\n", status->frErrorCount);

    LOG(" [PR] Error count: %lu\r\n", status->prErrorCount);

    LOG(" Error count: %d\r\n", status->errorCount);

    LOG("=============================================\r\n");
}

int main()
{
    Device_Init();
    SYSCFG_DL_init();

    /* Disable interrupts during logging to prevent CIO corruption */
    __disable_irq();

    App_Log_ExampleInfo();
    LOG(" [START]: eqep_position_speed example started...\r\n");

    /* Re-enable interrupts after logging */
    __enable_irq();

    /* Initialize App_Status */
    App_Status.errorCount           = 0U;
    App_Status.frErrorCount         = 0U;
    App_Status.prErrorCount         = 0U;
    App_Status.newPosCnt            = _IQ(0);
    App_Status.oldPosCnt            = _IQ(0);
    App_Status.frInterruptCount     = 0U;
    App_Status.frValidationComplete = false;
    App_Status.prValidationComplete = false;
    App_Status.directionQEP         = 1;
    App_Status.speedFR              = _IQ(0);
    App_Status.speedRPMFR           = 0;
    App_Status.speedRPMPR           = 0;

    /* Local variable declarations */
    uint32_t timeoutCounter;
    uint32_t prTimeoutCounter;
    int16_t  speedDiff;
    uint16_t capturePeriod;
    float    timeWindow;
    float    speedPerUnit;
    float    speedRPM_float;

    /* Enable MCPWM for test signal generation */
    DL_MCPWM_enableTBCLK();
    DEVICE_DELAY_US(1000U);

    /* Enable EQEP module */
    DL_EQEP_enableModule(APP_EQEP_INST);
    DEVICE_DELAY_US(1000U);

    /* Wait for FR validation to complete */
    timeoutCounter = APP_WAIT_TIMEOUT_US;
    while (!App_Status.frValidationComplete && timeoutCounter > 0U)
    {
        timeoutCounter--;
        DEVICE_DELAY_US(1U);
    }

    /* Validate FR speed measurement */
    if (!App_Status.frValidationComplete)
    {
        App_Status.frErrorCount++;
        App_Status.errorCount++;
    }
    else
    {
        speedDiff = App_Status.speedRPMFR - APP_EXPECTED_SPEED_RPM;
        if ((speedDiff < -(int16_t)APP_SPEED_TOLERANCE_RPM) || (speedDiff > (int16_t)APP_SPEED_TOLERANCE_RPM))
        {
            App_Status.frErrorCount++;
            App_Status.errorCount++;
        }
    }

    /* Wait for PR validation to complete */
    prTimeoutCounter = APP_WAIT_TIMEOUT_US;
    while (!App_Status.prValidationComplete && prTimeoutCounter > 0U)
    {
        /* Check for unit position event status flag */
        if (DL_EQEP_getStatus(APP_EQEP_INST) & DL_EQEP_STS_UNIT_POS_EVNT)
        {
            /* Read capture period latch value */
            capturePeriod = DL_EQEP_getCapturePeriodLatch(APP_EQEP_INST);

            /* Get motor direction for PR calculation */
            App_Status.directionQEP = DL_EQEP_getDirection(APP_EQEP_INST);

            /* Step 1: Calculate time window = capturePeriod / prescaledCapClockHz */
            timeWindow = (float)capturePeriod / (float)APP_EQEP_PRESCALED_CAP_CLK_HZ;

            /* Step 2: Calculate per-unit speed (normalized position change per second)
               speedPerUnit = UPEVNT_PRESCALE / ENCODER_RESOLUTION / timeWindow */
            speedPerUnit = (float)APP_EQEP_UPEVNT_PRESCALE / ((float)APP_EQEP_ENCODER_RESOLUTION * timeWindow);

            /* Step 3: Convert per-unit speed to RPM
               RPM = speedPerUnit * BASE_RPM */
            speedRPM_float        = speedPerUnit * (float)APP_EQEP_BASE_RPM_PR;
            App_Status.speedRPMPR = (int16_t)speedRPM_float;

            if (App_Status.directionQEP == -1)
            {
                App_Status.speedRPMPR = -App_Status.speedRPMPR;
            }

            App_Status.prValidationComplete = true;

            /* Clear the UNIT_POS_EVNT flag */
            DL_EQEP_clearStatus(APP_EQEP_INST, DL_EQEP_STS_UNIT_POS_EVNT);
        }

        prTimeoutCounter--;
        DEVICE_DELAY_US(1U);
    }

    /* Validate PR speed measurement */
    if (!App_Status.prValidationComplete)
    {
        App_Status.prErrorCount++;
        App_Status.errorCount++;
    }
    else
    {
        int16_t speedDiff = App_Status.speedRPMPR - APP_EXPECTED_SPEED_RPM;
        if ((speedDiff < -(int16_t)APP_SPEED_TOLERANCE_RPM) || (speedDiff > (int16_t)APP_SPEED_TOLERANCE_RPM))
        {
            App_Status.prErrorCount++;
            App_Status.errorCount++;
        }
    }

    /* Disable MCPWM and EQEP */
    DL_MCPWM_disableTBCLK();
    DL_EQEP_disableModule(APP_EQEP_INST);

    /* Disable interrupts during logging to prevent CIO corruption */
    __disable_irq();

    App_Log_Status(&App_Status);
    LOG(" [END] eqep_position_speed example completed!\r\n");

    /* Re-enable interrupts after logging */
    __enable_irq();

    return 0;
}

/* ========================================================================== */
/*                 Private Functions                                          */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Callback Handlers                                  */
/* ========================================================================== */

void APP_EQEP_INT_Handler()
{
    int32_t  temp;
    uint16_t pos16bVal;
    _iq      delta;

    /* Wait for 3 interrupts to allow speed calculation to stabilize */
    if (App_Status.frInterruptCount < 3U)
    {
        int16_t direction;
        _iq     newPos;
        _iq     oldPos;

        /* Get motor direction */
        App_Status.directionQEP = DL_EQEP_getDirection(APP_EQEP_INST);

        /* Capture position using latch (synchronized read) */
        pos16bVal = (uint16_t)DL_EQEP_getPositionLatch(APP_EQEP_INST);

        /* Convert position to IQ24 using mechScaler (Q26 fixed-point)
           temp = Q0 * Q26 = Q26 */
        temp  = (int32_t)pos16bVal * (int32_t)APP_EQEP_MECH_SCALER;
        temp &= 0x03FFF000U;

        /* Convert Q26 to Q15 by shifting right 11 bits */
        temp  = temp >> 11;
        temp &= 0x7FFFU;

        /* Convert Q15 to IQ24 format */
        App_Status.newPosCnt = _IQ15toIQ((long)temp);

        /* Read volatile values into local variables to avoid undefined behavior */
        direction = App_Status.directionQEP;
        newPos    = App_Status.newPosCnt;
        oldPos    = App_Status.oldPosCnt;

        /* Calculate position delta with direction-aware wrap-around handling */
        if (direction == -1) /* POSCNT is counting down (CCW) */
        {
            if (newPos > oldPos)
            {
                /* Wrap-around: x2 - x1 should be negative */
                delta = -(_IQ(1) - newPos + oldPos);
            }
            else
            {
                delta = newPos - oldPos;
            }
        }
        else /* POSCNT is counting up (CW) */
        {
            if (newPos < oldPos)
            {
                /* Wrap-around: add one full revolution */
                delta = _IQ(1) + newPos - oldPos;
            }
            else
            {
                /* Normal case: x2 - x1 should be positive */
                delta = newPos - oldPos;
            }
        }

        /* Saturate speed to ±1.0 per-unit */
        if (delta > _IQ(1))
        {
            App_Status.speedFR = _IQ(1);
        }
        else if (delta < _IQ(-1))
        {
            App_Status.speedFR = _IQ(-1);
        }
        else
        {
            App_Status.speedFR = delta;
        }

        /* Convert per-unit speed to RPM using IQmpy and bit shift */
        _iq speedRPM_iq       = _IQmpy((_iq)APP_EQEP_BASE_RPM_FR, App_Status.speedFR);
        App_Status.speedRPMFR = (int16_t)(speedRPM_iq >> GLOBAL_Q);

        /* Update old position for next interval */
        App_Status.oldPosCnt = App_Status.newPosCnt;

        App_Status.frInterruptCount++;

        if (App_Status.frInterruptCount == 3U)
        {
            App_Status.frValidationComplete = true;
        }
    }

    DL_EQEP_clearInterruptStatus(APP_EQEP_INST, DL_EQEP_INT_UNIT_TIME_OUT | DL_EQEP_INT_GLOBAL);
}

/* ========================================================================== */
/*                 Test/Debug/Other Sections                                  */
/* ========================================================================== */
