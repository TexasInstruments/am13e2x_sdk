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
#define APP_DELAY_MS              5000U
#define APP_PWM_FREQ_HZ           1250U
#define APP_TIMER_INTERRUPT_COUNT (APP_PWM_FREQ_HZ * (APP_DELAY_MS / 1000U))

/* ========================================================================== */
/*                 Private Typedefs                                           */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Function Prototype                                 */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Variable Declaration                               */
/* ========================================================================== */
volatile uint32_t App_TimerInterruptCount = 0;

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

int main()
{
    Device_Init();
    SYSCFG_DL_init();

    DL_TimerG_startCounter(APP_TIMER_PWM_0_INST);

    /* Delay of 5s */
    /* NOTE: Due to interrupts occurring in between, the actual delay will be
             greater than 5s*/
    DEVICE_DELAY_MS(APP_DELAY_MS);

    DL_TimerG_disablePower(APP_TIMER_PWM_0_INST);

    if (App_TimerInterruptCount >= APP_TIMER_INTERRUPT_COUNT)
    {
        LOG("Example PASS\n");
    }
    else
    {
        LOG("Example FAIL\n");
    }

    return 0;
}

/* ========================================================================== */
/*                 Private Functions                                          */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Callback Handlers                                  */
/* ========================================================================== */

void APP_TIMER_PWM_0_INT_Handler(void)
{
    switch (DL_TimerG_getPendingInterrupt(APP_TIMER_PWM_0_INST))
    {
        case DL_TIMER_IIDX_ZERO:
            App_TimerInterruptCount++;
            break;
        default:
            break;
    }
}
/* ========================================================================== */
/*                 Test/Debug/Other Sections                                  */
/* ========================================================================== */
