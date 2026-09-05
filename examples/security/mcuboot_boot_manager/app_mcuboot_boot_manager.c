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

#include "app_mcuboot_boot_manager.h"

#ifdef ENABLE_SIGNING
/* Signature header placeholder (replaced during signing) */
const uint8_t App_McubootSignatureHeader[128] __attribute__((section(".header"), used))  = {0x00U};
/* Signature trailer placeholder (replaced during signing) */
const uint8_t App_McubootSignatureTrailer[44] __attribute__((section(".trailer"), used)) = {0x00U};
#endif

/* ========================================================================== */
/*                 Private Function Prototypes                                */
/* ========================================================================== */

static void App_McubootBootManager_PerformFlashBankSwap(void);
static void App_McubootBootManager_JumpToApplication(void);

/* ========================================================================== */
/*                 Private Functions                                          */
/* ========================================================================== */

/*
 * Swap flash memory banks to activate firmware update from secondary slot.
 */
static void App_McubootBootManager_PerformFlashBankSwap(void)
{
    /* Write key value and set upper bank to enable swap */
    SYSCTL->SECCFG.FLBANKSWP = SYSCTL_FLBANKSWP_KEY_VALUE | SYSCTL_FLBANKSWP_USEUPPER_ENABLE;
}

/*
 * Configure vector table base address for application execution.
 */
static void App_McubootBootManager_JumpToApplication(void)
{
    /* Set non-secure vector table offset to application entry point */
    GSC->VTOR_NS = APP_MCUBOOT_APPLICATION_ENTRY_ADDR;
}

/* ========================================================================== */
/*                         Public Functions                                    */
/* ========================================================================== */

/*
 * Execute MCUBoot secure boot process with image validation and optional update.
 */
void App_McubootBootManager_Execute(void)
{
    struct boot_rsp bootResponse;
    int             validationStatus;

    /* Validate and locate active firmware image */
    validationStatus = boot_go(&bootResponse);

    if (validationStatus == APP_MCUBOOT_VALIDATION_SUCCESS)
    {
        /* Check if firmware update from secondary slot needs to be activated */
        if (bootResponse.br_image_off == FLASH_AREA_SECONDARY_SLOT_ADDRESS)
        {
            App_McubootBootManager_PerformFlashBankSwap();
        }

        /* Jump to application entry point */
        App_McubootBootManager_JumpToApplication();
    }

    /* Notify System Controller that boot process is complete */
    DL_SYSCTL_issueINITDONE();
}
