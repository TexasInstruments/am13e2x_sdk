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

/* SDK includes */
#include "device.h"
#include "log.h"

/* Syscfg includes */
#include "ti_sdk_dl_config.h"

/* ========================================================================== */
/*                 Private Definitions and Macros                             */
/* ========================================================================== */
#define APP_TIMER_DURATION APP_TIMER_CAPTURE_0_INST_LOAD_VALUE

/* ========================================================================== */
/*                 Private Typedefs                                           */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Function Prototype                                 */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Variable Declaration                               */
/* ========================================================================== */

volatile bool App_Timer_EdgeCapture0 = false;
volatile bool App_Timer_EdgeCapture1 = false;
volatile bool App_Timer_ZeroEvent    = false;

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

int main()
{
    Device_Init();
    SYSCFG_DL_init();

    DL_TimerG_startCounter(APP_TIMER_CAPTURE_0_INST);

    /* Toggle GPIO to generate a rising edge after some delay*/
    /* User may remove this code snippet and connect an external signal */
    DEVICE_DELAY_US(100);
    DL_GPIO_setPins(GPIO_GRP_0_PORT, GPIO_GRP_0_PIN_0_PIN);
    DEVICE_DELAY_US(100);
    DL_GPIO_setPins(GPIO_GRP_0_PORT, GPIO_GRP_0_PIN_1_PIN);

    /* Wait for interrupt */
    while (!(App_Timer_EdgeCapture0 && App_Timer_EdgeCapture1) && !App_Timer_ZeroEvent)
        ;

    if (App_Timer_EdgeCapture0 && App_Timer_EdgeCapture1)
    {
        /*
         * When the timer is configured in count down mode (counts from APP_TIMER_DURATION to 0)
         * When an edge is detected the current timer count is loaded in to the
         * respective timer CaptureCompare register.
         */
        uint32_t capture0Value = DL_Timer_getCaptureCompareValue(APP_TIMER_CAPTURE_0_INST, DL_TIMER_CC_0_INDEX);
        uint32_t capture1Value = DL_Timer_getCaptureCompareValue(APP_TIMER_CAPTURE_0_INST, DL_TIMER_CC_1_INDEX);

        /* Captured time is in TIMCLK cycles. TIMCLK = 100Mhz */
        LOG("CCP0 Edge detected after %d TIMCLK cycles\n", APP_TIMER_DURATION - capture0Value);
        LOG("CCP1 Edge detected after %d TIMCLK cycles\n", APP_TIMER_DURATION - capture1Value);
        LOG("Example PASS\n");
    }
    else
    {
        // PWM was not captured and Zero event occurred.
        LOG("Example FAIL\n");
    }

    DL_TimerG_disablePower(APP_TIMER_CAPTURE_0_INST);

    return 0;
}

/* ========================================================================== */
/*                 Private Functions                                          */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Callback Handlers                                  */
/* ========================================================================== */

void APP_TIMER_CAPTURE_0_INT_Handler(void)
{
    switch (DL_TimerG_getPendingInterrupt(APP_TIMER_CAPTURE_0_INST))
    {
        case DL_TIMER_IIDX_ZERO:
            App_Timer_ZeroEvent = true;
            break;
        case DL_TIMER_IIDX_CC0_DN:
            App_Timer_EdgeCapture0 = true;
            break;
        case DL_TIMER_IIDX_CC1_DN:
            App_Timer_EdgeCapture1 = true;
            break;
        default:
            break;
    }
}
/* ========================================================================== */
/*                 Test/Debug/Other Sections                                  */
/* ========================================================================== */
