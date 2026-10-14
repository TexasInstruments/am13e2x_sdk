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
#include <stdbool.h>
#include "device.h"
#include "eeprom_emul_core.h"

/* Syscfg includes */
#include "ti_sdk_dl_config.h"

/* ========================================================================== */
/*                 Private Definitions and Macros                             */
/* ========================================================================== */

/* Virtual addresses for EEPROM emulation variables */
#define APP_COUNTER_ADDR (1U)
#define APP_STATUS_ADDR  (2U)

/* Counter range: test increments from COUNTER_FIRST_VALUE to COUNTER_LAST_VALUE (100 cycles) */
#define APP_COUNTER_FIRST_VALUE (1U)
#define APP_COUNTER_LAST_VALUE  (100U)

/* Status value written to APP_STATUS_ADDR on test completion */
#define APP_STATUS_DONE_VALUE (0xABABABABU)

/* LED blink period in milliseconds */
#define APP_LED_DELAY_MS (200U)

/* ========================================================================== */
/*                 Private Typedefs                                           */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Function Prototype                                 */
/* ========================================================================== */

static void App_LoopForever(bool isError);

/* ========================================================================== */
/*                 Private Variable Declaration                               */
/* ========================================================================== */

static ee_object_t App_EeObj;

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

int main(void)
{
    uint32_t  counterVal   = 0U;
    uint32_t  appStatusVal = 0U;
    ee_status status;

    Device_Init();
    DL_CRCP_enablePower(CRC);
    SYSCFG_DL_init();

    App_EeObj.f_object   = NULL;
    App_EeObj.crc_object = CRC;

    status = EE_Init(&App_EeObj, EE_CONDITIONAL_ERASE);

    if (status == EE_OK)
    {
        status = EE_ReadVariable32bits(APP_STATUS_ADDR, &appStatusVal);

        if (status != EE_OK || appStatusVal == APP_STATUS_DONE_VALUE)
        {
            /* First run or test complete: erase EEPROM and load initial values */
            status = EE_Format(EE_FORCED_ERASE);

            if (status == EE_OK)
            {
                status = EE_Init(&App_EeObj, EE_CONDITIONAL_ERASE);
            }

            if (status == EE_OK)
            {
                counterVal = APP_COUNTER_FIRST_VALUE;
                status     = EE_WriteVariable32bits(APP_COUNTER_ADDR, counterVal);
            }

            if (status == EE_OK)
            {
                status = EE_WriteVariable32bits(APP_STATUS_ADDR, ~APP_STATUS_DONE_VALUE);
            }
        }
        else
        {
            /* Software POR: read and increment counter */
            status = EE_ReadVariable32bits(APP_COUNTER_ADDR, &counterVal);

            if (status == EE_OK)
            {
                counterVal++;
                status = EE_WriteVariable32bits(APP_COUNTER_ADDR, counterVal);
            }
        }
    }

    if (status == EE_OK)
    {
        if (counterVal == APP_COUNTER_LAST_VALUE)
        {
            /* Test complete: write done status, blink green LED */
            status = EE_WriteVariable32bits(APP_STATUS_ADDR, APP_STATUS_DONE_VALUE);
            if (status == EE_OK)
            {
                App_LoopForever(false);
            }
        }
        else
        {
            /* Trigger next software POR to continue counting */
            DL_SYSCTL_resetDevice(DL_SYSCTL_RESET_POR);
        }
    }

    if (status != EE_OK)
    {
        App_LoopForever(true);
    }

    return 0;
}

/* ========================================================================== */
/*                 Private Functions                                          */
/* ========================================================================== */

static void App_LoopForever(bool isError)
{
    while (1)
    {
        if (isError)
        {
            DL_GPIO_togglePins(LED4_PORT, LED4_RED_PIN);
        }
        else
        {
            DL_GPIO_togglePins(LED5_PORT, LED5_GREEN_PIN);
        }
        DEVICE_DELAY_MS(APP_LED_DELAY_MS);
    }
}

/* ========================================================================== */
/*                 Private Callback Handlers                                  */
/* ========================================================================== */

/* ========================================================================== */
/*                 Test/Debug/Other Sections                                  */
/* ========================================================================== */
