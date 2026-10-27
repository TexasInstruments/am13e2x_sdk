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

/*
    Notes on default hardware configuration:
    1. DMA0 round-robin channel priorities is enabled by default.
    2. DMA0 Burst size has been set to 8 instead of infinite.
*/

#include "log.h"
#include "stdio.h"
#include "device_priv.h"
#include "arch_interrupt.h"
#include "arch_counter.h"

#include "dl_dma.h"
#include "dl_fri.h"
#include "dl_flashctl.h"

/* ========================================================================== */
/*                 Private Definitions and Macros                             */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Typedefs                                           */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Function Prototype                                 */
/* ========================================================================== */

void Device_LogStringPrintf(const char* str);
void Device_LogCharPutchar(const char ch);

/* ========================================================================== */
/*                 Private Variable Declaration                               */
/* ========================================================================== */

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

int32_t Device_InitPrepareHw(void)
{
    /* Enable cache to improve performance of code executed from flash */
    DL_FRI_enableDLB();
    DL_FRI_enableCache();
    /* Enable invalid data verify for flash programming to detect 0->1 transitions */
    DL_FlashCTL_acquireFlashSemaphore();
    NVMNW->GEN.CMDCTL |= NVMNW_CMDCTL_DATAVEREN_ENABLE;
    DL_FlashCTL_releaseFlashSemaphore();

    Arch_Interrupt_Init();
    Arch_Counter_Init();

    DL_DMA_enableRoundRobinPriority(DMA0);

    DL_DMA_setBurstSize(DMA0, DL_DMA_BURST_SIZE_8);

    /* Enable FPU and TMU */
    SCB->CPACR = 0x00300003;

    return 0;
}

int32_t Device_InitPrepareSw(void)
{
    int32_t retVal = 0;

    LOG_INIT();

    return retVal;
}

int32_t Device_InitSetupHw(void)
{
    return 0;
}

int32_t Device_InitSetupSw(void)
{
    int32_t retVal = 0;

    (void)LOG_REGISTER_OUTPUT(Device_LogStringPrintf, Device_LogCharPutchar);

    return retVal;
}

// Called as part of Keil startup code
void SystemInit(void)
{
    /* Enable FPU and TMU */
    SCB->CPACR = 0x00300003;
}

/* ========================================================================== */
/*                 Private Functions                                          */
/* ========================================================================== */

void Device_LogStringPrintf(const char* str)
{
// Semihosting is not supported in Keil uVision IDE. Avoid the usage of printf
// to prevent runtime issues. The #ifdef can be removed if a different IDE is
// used, or if printf output is redirected to UART or other interfaces
#if !defined(__ARMCC_VERSION)
    (void)printf("%s", str);
#endif
}

void Device_LogCharPutchar(const char ch)
{
#if !defined(__ARMCC_VERSION)
    (void)putchar(ch);
#endif
}

/* ========================================================================== */
/*                 Private Callback Handlers                                  */
/* ========================================================================== */

/* ========================================================================== */
/*                 Weak Callbacks                                             */
/* ========================================================================== */

/* ========================================================================== */
/*                 Test/Debug/Other Sections                                  */
/* ========================================================================== */
