/*
 * Copyright (c) 2025, Texas Instruments Incorporated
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

/* SDK includes */
#include "device.h"
#include "log.h"

/* Syscfg includes */
#include "ti_sdk_dl_config.h"

/* ========================================================================== */
/*                 Private Definitions and Macros                             */
/* ========================================================================== */
#define FCC_SRC_CLK_FREQ_HZ SYSPLLCLK0_FREQ_HZ
#define FCC_REF_CLK_FREQ_HZ LFOSC_FREQ_HZ
#define FCC_PERIOD          2

/** Accuracy of FCC source. Please refer to device datasheet to determine
 *  accuracy of source oscillator/clock */
#define FCC_SRC_CLK_TOLERANCE 2.5

/** The following defines are used to derived calculation to determine the
 * pass/fail range for FCC test */
#define SRC_CLK_FREQ_DEV     (FCC_SRC_CLK_FREQ_HZ * FCC_SRC_CLK_TOLERANCE / 100)
#define MAX_SRC_CLK_FREQ_DEV (FCC_SRC_CLK_FREQ_HZ + SRC_CLK_FREQ_DEV)
#define MIN_SRC_CLK_FREQ_DEV (FCC_SRC_CLK_FREQ_HZ - SRC_CLK_FREQ_DEV)
#define EXPECTED_FCC_VAL_MIN (uint32_t)((MIN_SRC_CLK_FREQ_DEV * FCC_PERIOD) / FCC_REF_CLK_FREQ_HZ)
#define EXPECTED_FCC_VAL_MAX (uint32_t)((MAX_SRC_CLK_FREQ_DEV * FCC_PERIOD) / FCC_REF_CLK_FREQ_HZ)

/* ========================================================================== */
/*                 Private Typedefs                                           */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Function Prototype                                 */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Variable Declaration                               */
/* ========================================================================== */

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

int main(void)
{
    Device_Init();
    SYSCFG_DL_init();

    /* Start FCC and wait till completion*/
    DL_SYSCTL_startFCC();
    while (!DL_SYSCTL_isFCCDone())
        ;

    /* Determine if measured FCC source periods are within expected range */
    uint32_t fccVal = DL_SYSCTL_readFCC();

    LOG("FCC Value : %d \r\n", fccVal);
    LOG("Expected Range : %d - %d \r\n", EXPECTED_FCC_VAL_MIN, EXPECTED_FCC_VAL_MAX);

    if ((fccVal <= EXPECTED_FCC_VAL_MAX) && (fccVal >= EXPECTED_FCC_VAL_MIN))
    {
        LOG("Example PASS\r\n");
    }
    else
    {
        LOG("Example FAIL\r\n");
    }

    return 0;
}
