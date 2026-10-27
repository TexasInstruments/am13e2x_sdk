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

volatile bool App_Timer_CC1Event  = false;
volatile bool App_Timer_ZeroEvent = false;
volatile bool App_Timer_Synced    = false;

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

int main()
{
    Device_Init();
    SYSCFG_DL_init();

    DL_TimerG_startCounter(APP_TIMER_CAPTURE_0_INST);

    /* Toggle GPIO to generate a PWM pulse */
    /* User may remove this code snippet and connect an external signal */
    DL_GPIO_setPins(GPIO_GRP_0_PORT, GPIO_GRP_0_PIN_0_PIN);
    DEVICE_DELAY_US(100);
    DL_GPIO_clearPins(GPIO_GRP_0_PORT, GPIO_GRP_0_PIN_0_PIN);
    DEVICE_DELAY_US(300);
    DL_GPIO_setPins(GPIO_GRP_0_PORT, GPIO_GRP_0_PIN_0_PIN);

    /* Wait for interrupt */
    while (!App_Timer_CC1Event && !App_Timer_ZeroEvent)
        ;

    if (App_Timer_CC1Event)
    {
        /*
         * When the timer is operating in DL_TIMER_CAPTURE_COMBINED_MODE_PULSE_WIDTH_AND_PERIOD mode,
         * the timer counts from APP_TIMER_DURATION to 0 (timer is
         * configured in count down mode)
         * Falling edge is captured on CounterCompare0 register and rising edge is captured on
         * CounterCompare1 register
         */
        uint32_t cc0Value = DL_Timer_getCaptureCompareValue(APP_TIMER_CAPTURE_0_INST, DL_TIMER_CC_0_INDEX);
        uint32_t cc1Value = DL_Timer_getCaptureCompareValue(APP_TIMER_CAPTURE_0_INST, DL_TIMER_CC_1_INDEX);
        uint32_t period   = APP_TIMER_DURATION - cc1Value;
        uint32_t width    = APP_TIMER_DURATION - cc0Value;

        /* Captured time is in TIMCLK cycles. TIMCLK = 100Mhz */
        LOG("PWM Period = %d TIMCLK cycles\n", period);
        LOG("PWM Width  = %d TIMCLK cycles\n", width);
        LOG("PWM Duty   = %d%%\n", width * 100 / period);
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
        case DL_TIMER_IIDX_CC1_DN:
            if (App_Timer_Synced)
            {
                App_Timer_CC1Event = true;
            }
            else
            {
                App_Timer_Synced = true;
            }
            /* Manual reload is needed to workaround timer capture limitation */
            DL_TimerG_setTimerCount(APP_TIMER_CAPTURE_0_INST, APP_TIMER_DURATION);
            break;
        default:
            break;
    }
}
/* ========================================================================== */
/*                 Test/Debug/Other Sections                                  */
/* ========================================================================== */
