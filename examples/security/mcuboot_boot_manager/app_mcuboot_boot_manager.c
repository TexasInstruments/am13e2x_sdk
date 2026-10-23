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
#include "log.h"

/* ========================================================================== */
/*                 Global variables                                           */
/* ========================================================================== */

#ifdef ENABLE_SIGNING_ROM
static const uint8_t App_McubootSignatureHeader[128] __attribute__((section(".header"), used)) = {
    0x00U /* Dummy initialization — will be updated with actual header binary */
};

static const uint8_t App_McubootSignatureTrailer[44] __attribute__((section(".trailer"), used)) = {
    0x00U /* Dummy initialization — will be updated with actual trailer binary */
};
#endif

/* ========================================================================== */
/*                         Public Functions                                    */
/* ========================================================================== */

/*
 * Execute MCUBoot secure boot process with image validation and optional update.
 */
void App_McubootBootManager_Execute(void)
{
    struct boot_rsp bootResponse;
    fih_ret         validationStatus;

    if (!DL_SYSCTL_isINITDONEIssued())
    {
        /* Validate and locate active firmware image */
        validationStatus = boot_go(&bootResponse);

        LOG_ASSERT((validationStatus == FIH_SUCCESS), "Firmware validation failed");

        /* Check if firmware update from secondary slot needs to be activated */
        if (bootResponse.br_image_off == FLASH_AREA_SECONDARY_SLOT_ADDRESS)
        {
            DL_SYSCTL_swapFlashBank();
        }

        /* Jump to application entry point */
        DL_GSC_setVTOR_NS(GSC, APP_MCUBOOT_APPLICATION_ENTRY_ADDR);

        /* Notify System Controller that boot process is complete */
        DL_SYSCTL_issueINITDONE();
    }
    else
    {
        /* INITDONE already issued - unexpected re-entry */
        LOG_ASSERT(0, "Boot process already completed");
    }
}
