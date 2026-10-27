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

#include <string.h>
#include "device.h"
#include "log.h"
#include "ti_sdk_dl_config.h"
#include "dl_gsc.h"
#include "dl_sysctl.h"
#include "hw/hw_eam.h"

/*
 * Test 4 result — must be global so the NMI handler can set it.
 */
static volatile bool NonprivUser_PrivPeriph_NmiHandled = false;

int main(void)
{
    volatile uint32_t adcVal;
    volatile uint32_t gpioVal;

    /* Test result variables — local (no NMI handler access needed for tests 1-3) */
    bool privUser_PrivPeriph       = false;
    bool privUser_NonprivPeriph    = false;
    bool nonprivUser_NonprivPeriph = false;

    Device_Init();
    SYSCFG_DL_init();

    /* Make SRAM non-privileged so unprivileged Thread mode can use the stack.*/
    DL_GSC_setSRAMPrivilegeAttrib0(GSC, DL_GSC_SPC_PRIVATTRIB_ALL_NONPRIVILEGED);
    DL_GSC_setSRAMPrivilegeAttrib1(GSC, DL_GSC_SPC_PRIVATTRIB_ALL_NONPRIVILEGED);

    /* ========================================================================
     * Test 1: Privileged user accesses privileged peripheral (ADC0)
     * Thread mode = privileged (default at reset), ADC0 = privileged-only.
     * ======================================================================== */
    DL_GSC_allowPrivilegeAccess(GSC, DL_GSC_PRIV_ACCESS_ADC0);

    adcVal = ADC0->GPRCM.RSTCTL;
    (void)adcVal;

    privUser_PrivPeriph = true;

    /* ========================================================================
     * Test 2: Privileged user accesses non-privileged peripheral (GPIO0)
     * GPIO0 is non-privileged by default.
     * ======================================================================== */
    gpioVal = GPIO0->GPRCM.RSTCTL;
    (void)gpioVal;

    privUser_NonprivPeriph = true;

    /* ========================================================================
     * Test 3: Non-privileged user accesses non-privileged peripheral (GPIO0)
     * Drop Thread mode to unprivileged. GPIO0 is NP
     * ======================================================================== */

    DL_GSC_configureMainFlashPrivilege(GSC, DL_GSC_MAIN_FLASH_BANK_0, 0x0U, 0x0U);
    DL_GSC_configureMainFlashPrivilege(GSC, DL_GSC_MAIN_FLASH_BANK_1, 0x0U, 0x0U);

    __set_CONTROL(__get_CONTROL() | CONTROL_nPRIV_Msk);
    __ISB();

    gpioVal = GPIO0->GPRCM.RSTCTL;
    (void)gpioVal;

    nonprivUser_NonprivPeriph = true;

    /* ========================================================================
     * Test 4: Non-privileged user accesses privileged peripheral (ADC0)
     * ADC0 is still privileged-only (set in Test 1).
     * Drop Thread mode to unprivileged. Access triggers Security NMI.
     * NMI handler reads ADC0 (privileged Handler mode), makes ADC0 NP,
     * sets testResult_nonprivUser_privPeriph_nmiHandled = true.
     * ======================================================================== */
    /* NMI result tracked via NonprivUser_PrivPeriph_NmiHandled */

    __set_CONTROL(__get_CONTROL() | CONTROL_nPRIV_Msk);
    __ISB();

    adcVal = ADC0->GPRCM.RSTCTL;
    (void)adcVal;

    /* Restore privileged Thread mode via SVC */
    __asm volatile("svc #0" ::: "memory");

    /* Restore ADC0 as privileged-only (NMI handler made it NP) */
    DL_GSC_allowPrivilegeAccess(GSC, DL_GSC_PRIV_ACCESS_ADC0);

    /* ========================================================================
     * Example complete — log results (Thread mode is privileged here)
     * ======================================================================== */
    LOG("=== GSC Privilege Example Complete ===\r\n");
    LOG("Test 1 (priv user  -> priv periph):          %s\r\n", privUser_PrivPeriph ? "Example PASS" : "Example FAIL");
    LOG("Test 2 (priv user  -> nonpriv periph):        %s\r\n",
        privUser_NonprivPeriph ? "Example PASS" : "Example FAIL");
    LOG("Test 3 (nonpriv user -> nonpriv periph):      %s\r\n",
        nonprivUser_NonprivPeriph ? "Example PASS" : "Example FAIL");
    LOG("Test 4 (nonpriv user -> priv periph, NMI):    %s\r\n",
        NonprivUser_PrivPeriph_NmiHandled ? "Example PASS" : "Example FAIL");

    return 0;
}

/* ============================================================================
 * NMI Handler — triggered in Test 4 when unprivileged Thread mode accesses
 * ADC0 (privileged-only). Handler mode is always privileged.
 * ============================================================================ */
void NMI_Handler(void)
{
    DL_SYSCTL_NMI_IIDX pending = DL_SYSCTL_getPendingNonMaskableInterrupt();

    if (pending == DL_SYSCTL_NMI_IIDX_SECURITY)
    {
        /* Read ADC0 in privileged Handler mode */
        volatile uint32_t adcVal = ADC0->GPRCM.RSTCTL;
        (void)adcVal;

        NonprivUser_PrivPeriph_NmiHandled = true;

        /* Clear EAM security error flag (W1C) */
        EAM->SECURITY_ERR_CLR = EAM_SECURITY_ERR_FLAG_PRIV_MASK;
        __DSB();

        /* Make ADC0 non-privileged so the faulting READ retries successfully */
        DL_GSC_blockPrivilegeAccess(GSC, DL_GSC_PRIV_ACCESS_ADC0);
        __DSB();
        __ISB();
    }
}

void SVC_Handler(void)
{
    __set_CONTROL(__get_CONTROL() & ~CONTROL_nPRIV_Msk);
    __ISB();
}
