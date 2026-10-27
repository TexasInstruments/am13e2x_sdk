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

/* ========================================================================== */
/*                 Private Typedefs                                           */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Function Prototype                                 */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Variable Declaration                               */
/* ========================================================================== */

volatile bool App_Timer_CC0Event = false;

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

int main()
{
    uint32_t i;
    bool     errorFlag = false;

    Device_Init();
    SYSCFG_DL_init();

    DL_TimerG_startCounter(APP_TIMER_COMPARE_0_INST);

    /* Toggle GPIO to generate a 10 rising edges */
    /* User may remove this code snippet and connect an external signal */
    for (i = 0; i < 9; i++)
    {
        DL_GPIO_setPins(GPIO_GRP_0_PORT, GPIO_GRP_0_PIN_0_PIN);
        DEVICE_DELAY_US(100);
        DL_GPIO_clearPins(GPIO_GRP_0_PORT, GPIO_GRP_0_PIN_0_PIN);
        DEVICE_DELAY_US(100);

        if (App_Timer_CC0Event)
        {
            errorFlag = true;
        }
    }

    if (!errorFlag)
    {
        /* 10th rising edge */
        DL_GPIO_setPins(GPIO_GRP_0_PORT, GPIO_GRP_0_PIN_0_PIN);
        DEVICE_DELAY_US(100);

        if (App_Timer_CC0Event)
        {
            LOG("Example PASS\n");
        }
        else
        {
            LOG("Interrupt was not generated!\n");
            LOG("Example FAIL\n");
        }
    }
    else
    {
        LOG("Interrupt was generated after %d rising edges!\n", i);
        LOG("Example FAIL\n");
    }

    DL_TimerG_disablePower(APP_TIMER_COMPARE_0_INST);

    return 0;
}

/* ========================================================================== */
/*                 Private Functions                                          */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Callback Handlers                                  */
/* ========================================================================== */

void APP_TIMER_COMPARE_0_INT_Handler(void)
{
    switch (DL_TimerG_getPendingInterrupt(APP_TIMER_COMPARE_0_INST))
    {
        case DL_TIMER_IIDX_CC0_DN:
            App_Timer_CC0Event = true;
            break;
        default:
            break;
    }
}
/* ========================================================================== */
/*                 Test/Debug/Other Sections                                  */
/* ========================================================================== */
