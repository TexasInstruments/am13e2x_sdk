/*
 * Copyright (c) 2026, Texas Instruments Incorporated
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * *  Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *
 * *  Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * *  Neither the name of Texas Instruments Incorporated nor the names of
 *    its contributors may be used to endorse or promote products derived
 *    from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 * THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR
 * CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS;
 * OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 * WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR
 * OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
 * EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/* ========================================================================== */
/*                         Included Files                                    */
/* ========================================================================== */

/* SDK includes */
#include "device.h"
#include "log.h"

/* Syscfg includes */
#include "ti_sdk_dl_config.h"

/* App includes */
#include "ethercat_hooks.h"
#include "pdi.h"

/* ========================================================================== */
/*               Private Definitions and Macros                              */
/* ========================================================================== */

/* ========================================================================== */
/*                  Private Function Prototypes                              */
/* ========================================================================== */

/* ========================================================================== */
/*                  Private Variable Declaration                             */
/* ========================================================================== */

/* ========================================================================== */
/*                         Public Functions                                  */
/* ========================================================================== */

int main(void)
{
    uint16_t initStatus;
    uint16_t pdiStatus;

    Device_Init();
    SYSCFG_DL_init();
    initStatus = ESC_InitHW();

    if (initStatus != ESC_HW_INIT_SUCCESS)
    {
        while (1)
        {
            ESC_SignalFail();
        }
    }

    /* Enable debug access and populate the ESC register debug log */
    ESC_DebugSetupESCRegLogs();

    pdiStatus = ESC_SetupPDITestInterface();

    if (pdiStatus != ESC_PDI_TEST_SUCCESS)
    {
        while (1)
        {
            ESC_SignalFail();
        }
    }

    ESC_SignalPass();

    while (1)
    {
        ESC_DebugUpdateESCRegLogs();
        DEVICE_DELAY_MS(5U);
    }
}
