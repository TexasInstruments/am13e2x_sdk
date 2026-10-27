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
#include <stdbool.h>

/* Syscfg includes */
#include "ti_sdk_dl_config.h"

/* ========================================================================== */
/*                 Private Definitions and Macros                             */
/* ========================================================================== */
#define APP_ARRAY_LEN_WORD32 (1024U)
#define APP_FILL_PATTERN     (0xF711BEEF)

/* ========================================================================== */
/*                 Private Typedefs                                           */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Function Prototype                                 */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Variable Declaration                               */
/* ========================================================================== */
volatile uint32_t App_DestArr[APP_ARRAY_LEN_WORD32];

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

int main()
{
    volatile uint32_t rawInterruptStatus = 0;
    uint32_t          timeout            = 100000;

    Device_Init();
    SYSCFG_DL_init();

    for (uint32_t i = 0; i < APP_ARRAY_LEN_WORD32; i++)
    {
        App_DestArr[i] = 0;
    }

    /*
        make sure that syscfg has been correctly configured and SYSCFG_DL_init
        has been called.
    */
    DL_DMA_setSrcAddr(DMACH_0_DMA_INST, DMACH_0_CHANNEL_ID, APP_FILL_PATTERN);
    DL_DMA_setDestAddr(DMACH_0_DMA_INST, DMACH_0_CHANNEL_ID, (uint32_t)App_DestArr);
    DL_DMA_setTransferSize(DMACH_0_DMA_INST, DMACH_0_CHANNEL_ID, APP_ARRAY_LEN_WORD32);
    DL_DMA_enableChannel(DMACH_0_DMA_INST, DMACH_0_CHANNEL_ID);

    /*
        In syscfg, "Trigger Source" has been selected to DMA_SOFTWARE_TRIGGER.
        Therefore, DL_DMA_startTransfer function is called to provide the DMA
        channel a software trigger.
    */
    DL_DMA_startTransfer(DMACH_0_DMA_INST, DMACH_0_CHANNEL_ID);

    /*
        waiting for the block to get copied.
    */
    do
    {
        rawInterruptStatus = DL_DMA_getRawInterruptStatus(DMACH_0_DMA_INST, DMACH_0_CHANNEL_INTERRUPT_MASK);
    } while ((0 == rawInterruptStatus) && (--timeout > 0));

    DL_DMA_clearInterruptStatus(DMACH_0_DMA_INST, DMACH_0_CHANNEL_INTERRUPT_MASK);
    DL_DMA_disableChannel(DMACH_0_DMA_INST, DMACH_0_CHANNEL_ID);

    /* verify */
    bool testPassed = false;
    if (timeout > 0)
    {
        testPassed = true;
        for (uint32_t i = 0; i < APP_ARRAY_LEN_WORD32; i++)
        {
            if (App_DestArr[i] != APP_FILL_PATTERN)
            {
                testPassed = false;
                break;
            }
        }
    }

    if (testPassed)
    {
        LOG("\r\n [SUMMARY] Example PASS !");
    }
    else
    {
        LOG("\r\n [SUMMARY] Example FAIL !");
    }

    return 0;
}

/* ========================================================================== */
/*                 Private Functions                                          */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Callback Handlers                                  */
/* ========================================================================== */

/* ========================================================================== */
/*                 Test/Debug/Other Sections                                  */
/* ========================================================================== */
