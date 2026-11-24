/*
 *  Copyright (C) 2026 Texas Instruments Incorporated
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

/* Syscfg includes */
#include "ti_sdk_dl_config.h"

/* SDK includes */
#include "dl_sysctl.h"
#include "Sysctl_Sdl.h"

/* ========================================================================== */
/*                 Private Definitions and Macros                             */
/* ========================================================================== */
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

Common_Sdl_StatusType App_Sysctl_StaticRegisterCheck()
{
    Common_Sdl_StatusType                 retVal;
    Common_Sdl_StaticRegisterCheckOutType crcOut;
    uint32                                goldenCrc;

    Common_Sdl_StaticRegisterCheckCfgType sysctlSdlCfg = {.base = (uint32)SYSCTL_BASE, .channelMask = NULL_PTR};

    /* Calculate the first CRC. */
    retVal = Sysctl_Sdl_ExecuteStaticRegisterCheck(&sysctlSdlCfg, &crcOut);

    if (retVal == SDL_STATUS_PASS)
    {
        goldenCrc = crcOut.crcOut;

        /*
         * Calculate the first CRC again without changing configuration.
         * Both CRC values should be identical.
         */
        retVal = Sysctl_Sdl_ExecuteStaticRegisterCheck(&sysctlSdlCfg, &crcOut);

        if (retVal == SDL_STATUS_PASS)
        {
            if (goldenCrc == crcOut.crcOut)
            {
                retVal = SDL_STATUS_PASS;

                /* Modify a static register value to show that CRC check will fail */
                DL_SYSCTL_enableInterrupt(DL_SYSCTL_INTERRUPT_SYSPLLGOOD);

                retVal = Sysctl_Sdl_ExecuteStaticRegisterCheck(&sysctlSdlCfg, &crcOut);

                DL_SYSCTL_disableInterrupt(DL_SYSCTL_INTERRUPT_SYSPLLGOOD);

                if (retVal == SDL_STATUS_PASS)
                {
                    /* CRC should be different since a static register value was changed */
                    if (goldenCrc != crcOut.crcOut)
                    {
                        retVal = SDL_STATUS_PASS;
                    }
                    else
                    {
                        retVal = SDL_STATUS_FAIL;
                    }
                }
            }
            else
            {
                retVal = SDL_STATUS_FAIL;
            }
        }
    }

    return retVal;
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
