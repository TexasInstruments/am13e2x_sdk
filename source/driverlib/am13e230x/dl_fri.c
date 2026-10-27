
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

#include <dl_fri.h>

RAMFUNC void DL_FRI_enableDLB(void)
{
    FRI->FRD_INTF_CTRL = (FRI->FRD_INTF_CTRL | FRI_FRD_INTF_CTRL_DLB_EN_MASK);
}

RAMFUNC void DL_FRI_disableDLB(void)
{
    FRI->FRD_INTF_CTRL = (FRI->FRD_INTF_CTRL & (~FRI_FRD_INTF_CTRL_DLB_EN_MASK));
}

RAMFUNC void DL_FRI_enableCache(void)
{
    FRI->FRD_INTF_CTRL = (FRI->FRD_INTF_CTRL | FRI_FRD_INTF_CTRL_CACHE_EN_MASK);
}

RAMFUNC void DL_FRI_disableCache(void)
{
    FRI->FRD_INTF_CTRL = (FRI->FRD_INTF_CTRL & (~FRI_FRD_INTF_CTRL_CACHE_EN_MASK));
}

RAMFUNC void DL_FRI_setZeroReadWaitStates(void)
{
    HWREG(FRI_BASE + FRI_FRDCNTL) = HWREG(FRI_BASE + FRI_FRDCNTL) | FRI_FRDCNTL_WS0_MODE_MASK;
}

RAMFUNC void DL_FRI_setReadWaitStates(uint32_t states)
{
    // Disable cache before changing wait states
    DL_FRI_disableDLB();
    DL_FRI_disableCache();
    if (states == DL_FRI_ZERO_WAIT_STATES)
    {
        DL_FRI_setZeroReadWaitStates();
    }
    else
    {
        HWREG(FRI_BASE + FRI_FRDCNTL) = HWREG(FRI_BASE + FRI_FRDCNTL) & (~FRI_FRDCNTL_WS0_MODE_MASK);
        __DSB();
        __ISB();
        HWREG(FRI_BASE + FRI_FRDCNTL) = (HWREG(FRI_BASE + FRI_FRDCNTL) & (~FRI_FRDCNTL_RWAIT_MASK)) |
                                        ((states << FRI_FRDCNTL_RWAIT_OFS) & FRI_FRDCNTL_RWAIT_MASK);
    }
    // Enable cache to improve performance of code executed from flash.
    DL_FRI_enableDLB();
    DL_FRI_enableCache();
}
