
/*
 * Copyright (c) 2024, Texas Instruments Incorporated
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

#include <dl_gsc.h>

bool DL_GSC_configureHideProtectionRegion(GSC_Regs* gsc, uint8_t startSec, uint8_t endSec, uint8_t bank)
{
    bool retVal = true;

    if (endSec < startSec)
    {
        retVal = false;
    }
    else if (bank == 0U)
    {
        /* Bank 0: use HDPPROT0 */
        gsc->FPC_HDPPROT0_CONFIG = ((uint32_t)startSec << GSC_FPC_HDPPROT0_CONFIG_HDPSTART_OFS) |
                                   ((uint32_t)endSec << GSC_FPC_HDPPROT0_CONFIG_HDPEND_OFS);
    }
    else if (bank == 1U)
    {
        /* Bank 1: use HDPPROT1 */
        gsc->FPC_HDPPROT1_CONFIG = ((uint32_t)startSec << GSC_FPC_HDPPROT1_CONFIG_HDPSTART_OFS) |
                                   ((uint32_t)endSec << GSC_FPC_HDPPROT1_CONFIG_HDPEND_OFS);
    }
    else
    {
        retVal = false;
    }

    return retVal;
}

void DL_GSC_setHideProtectionAccess(GSC_Regs* gsc, bool enable, uint8_t bank)
{
    // Read current control register value
    uint32_t val = gsc->FPC_HDPPROT_CONTROL;

    if (bank == 0U)
    {
        /* HDPPROT0ACCDIS = 0: enable access, 1: disable access */
        val                      &= ~GSC_FPC_HDPPROT_CONTROL_HDPPROT0ACCDIS_MASK;
        val                      |= ((enable ? 0U : 1U) << GSC_FPC_HDPPROT_CONTROL_HDPPROT0ACCDIS_OFS);
        gsc->FPC_HDPPROT_CONTROL  = val;
    }
    else if (bank == 1U)
    {
        /* HDPPROT1ACCDIS = 0: enable access, 1: disable access */
        val                      &= ~GSC_FPC_HDPPROT_CONTROL_HDPPROT1ACCDIS_MASK;
        val                      |= ((enable ? 0U : 1U) << GSC_FPC_HDPPROT_CONTROL_HDPPROT1ACCDIS_OFS);
        gsc->FPC_HDPPROT_CONTROL  = val;
    }
    else
    {
        /* Invalid bank — no register access */
    }
}

void DL_GSC_configureMainFlashWriteProtect(GSC_Regs* gsc, DL_GSC_MainFlashBank bank, uint32_t sector0, uint32_t sector1)
{
    if (bank == DL_GSC_MAIN_FLASH_BANK_0)
    {
        gsc->FPC_WEPROTA0 = sector0;
        gsc->FPC_WEPROTB0 = sector1;
    }
    else
    {
        gsc->FPC_WEPROTA1 = sector0;
        gsc->FPC_WEPROTB1 = sector1;
    }
}

void DL_GSC_getMainFlashWriteProtectStatus(GSC_Regs* gsc, DL_GSC_MainFlashBank bank, uint32_t* sector0,
                                           uint32_t* sector1)
{
    if (bank == DL_GSC_MAIN_FLASH_BANK_0)
    {
        *sector0 = gsc->FPC_WEPROTA0;
        *sector1 = gsc->FPC_WEPROTB0;
    }
    else
    {
        *sector0 = gsc->FPC_WEPROTA1;
        *sector1 = gsc->FPC_WEPROTB1;
    }
}

void DL_GSC_configureNONMAINWriteProtect(GSC_Regs* gsc, DL_GSC_MainFlashBank bank, uint32_t sector0, uint32_t sector1)
{
    if (bank == DL_GSC_MAIN_FLASH_BANK_0)
    {
        gsc->FPC_WEPROTNONMAIN0 = sector0;
    }
    else
    {
        gsc->FPC_WEPROTNONMAIN1 = sector0;
    }
    (void)sector1;
}

void DL_GSC_getNONMAINWriteProtectStatus(GSC_Regs* gsc, DL_GSC_MainFlashBank bank, uint32_t* sector0, uint32_t* sector1)
{
    if (bank == DL_GSC_MAIN_FLASH_BANK_0)
    {
        *sector0 = gsc->FPC_WEPROTNONMAIN0;
    }
    else
    {
        *sector0 = gsc->FPC_WEPROTNONMAIN1;
    }
    *sector1 = 0U;
}

void DL_GSC_configureMainFlashPrivilege(GSC_Regs* gsc, DL_GSC_MainFlashBank bank, uint32_t sector0, uint32_t sector1)
{
    if (bank == DL_GSC_MAIN_FLASH_BANK_0)
    {
        gsc->FPC_PRIVATTRIBA0 = sector0;
        gsc->FPC_PRIVATTRIBB0 = sector1;
    }
    else
    {
        gsc->FPC_PRIVATTRIBA1 = sector0;
        gsc->FPC_PRIVATTRIBB1 = sector1;
    }
}

void DL_GSC_getMainFlashPrivilegeStatus(GSC_Regs* gsc, DL_GSC_MainFlashBank bank, uint32_t* sector0, uint32_t* sector1)
{
    if (bank == DL_GSC_MAIN_FLASH_BANK_0)
    {
        *sector0 = gsc->FPC_PRIVATTRIBA0;
        *sector1 = gsc->FPC_PRIVATTRIBB0;
    }
    else
    {
        *sector0 = gsc->FPC_PRIVATTRIBA1;
        *sector1 = gsc->FPC_PRIVATTRIBB1;
    }
}
