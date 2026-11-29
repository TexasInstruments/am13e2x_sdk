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
#include "dl_gsc.h"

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
void Device_LogCharPutChar(const char ch);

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

    /*
     * Configure the GSC (Global Security Controller) so that FreeRTOS MPU
     * unprivileged tasks can execute from flash and access their SRAM regions
     * without triggering a Security NMI.
     *
     * The GSC operates independently from the ARMv8-M MPU and has three
     * controllers, each with the same two-directional checks:
     *   SPC (SRAM Protection Controller)       — all SRAM defaults to privileged-only
     *   FPC (Flash Protection Controller)      — all Flash defaults to privileged-only
     *   PPC (Peripheral Protection Controller) — all peripherals default to privileged-only
     *
     * Violations:
     *   1. Non-privileged master → privileged region  : always Security NMI
     *      Fix: mark all regions as non-privileged (PRIVATTRIB = 0)
     *   2. Privileged master → non-privileged region  : configurable PRIVVIOL bit
     *      Fix: clear PRIVVIOL so privileged handlers (PendSV/SVC) can access
     *           user-task memory
     *
     * CRITICAL ORDER: clear both PRIVVIOL bits BEFORE marking regions as
     * non-privileged.  If an interrupt fires after PRIVATTRIB is cleared but
     * before PRIVVIOL is cleared, the privileged exception handler writing to
     * now-non-privileged SRAM would immediately trigger a Security NMI.
     *
     * The ARMv8-M MPU already enforces the kernel/user boundary, so the GSC
     * privilege-attribute layer is redundant in this FreeRTOS MPU configuration.
     */

    /* Step 1: allow privileged code to access non-privileged regions (clears PRIVVIOL) */
    DL_GSC_allowPrivilegeAccessToNonPrivilegedSRAM(GSC);
    DL_GSC_allowPrivilegeAccessToNonPrivilegeFlash(GSC);
    DL_GSC_allowPrivilegeAccessToNonPrivilegePeripheral(GSC);

    /* Step 2: mark all SRAM as non-privileged */
    DL_GSC_setSRAMPrivilegeAttrib0(GSC, DL_GSC_SPC_PRIVATTRIB_ALL_NONPRIVILEGED);
    DL_GSC_setSRAMPrivilegeAttrib1(GSC, DL_GSC_SPC_PRIVATTRIB_ALL_NONPRIVILEGED);

    /* Step 3: mark all main flash sectors as non-privileged (both banks).
     * sector0 = 0 clears all 32 bits of FPC_PRIVATTRIBA (sectors 0-31).
     * sector1 = 0 clears bits [4:15] of FPC_PRIVATTRIBB (sectors 32-127). */
    DL_GSC_configureMainFlashPrivilege(GSC, DL_GSC_MAIN_FLASH_BANK_0, 0x00000000U, 0x00000000U);
    DL_GSC_configureMainFlashPrivilege(GSC, DL_GSC_MAIN_FLASH_BANK_1, 0x00000000U, 0x00000000U);

    /* Step 4: mark peripherals used by FreeRTOS MPU user tasks as non-privileged.
     * The ARMv8-M MPU enforces the per-task peripheral boundary; the GSC PPC
     * defaults all peripherals to privileged-only at reset, which would block
     * unprivileged task accesses even when the MPU grants them.  Mark only the
     * peripherals explicitly granted to user tasks via MPU xRegions. */
    DL_GSC_blockPrivilegeAccess(GSC, DL_GSC_PRIV_ACCESS_S1U4);  /* UC4 UART (user1 task) */
    DL_GSC_blockPrivilegeAccess(GSC, DL_GSC_PRIV_ACCESS_GPIO0); /* GPIO0 / LP board LED  */
    DL_GSC_blockPrivilegeAccess(GSC, DL_GSC_PRIV_ACCESS_GPIO3); /* GPIO3 / SOM board LED */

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

    (void)LOG_REGISTER_OUTPUT(Device_LogStringPrintf, Device_LogCharPutChar);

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

void Device_LogCharPutChar(const char ch)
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
