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
#include "Gpio_Sdl.h"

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

Common_Sdl_StatusType App_Gpio_Sdl_LoopbackTest()
{
    Common_Sdl_StatusType retVal = SDL_STATUS_PASS;

    if (retVal == SDL_STATUS_PASS)
    {
        Gpio_Sdl_LoopbackCfgType gpioLoopbackCfg = {
            .base = (GPIO_Regs *)GPIO_GRP_0_PORT_BASE, .pin = GPIO_GRP_0_PIN_0_PIN, .pinCMIdx = GPIO_GRP_0_PIN_0_IOMUX};

        retVal = Gpio_Sdl_ExecuteLoopback(&gpioLoopbackCfg);
    }
    if (retVal == SDL_STATUS_PASS)
    {
        Gpio_Sdl_LoopbackCfgType gpioLoopbackCfg = {
            .base = (GPIO_Regs *)GPIO_GRP_0_PORT_BASE, .pin = GPIO_GRP_0_PIN_1_PIN, .pinCMIdx = GPIO_GRP_0_PIN_1_IOMUX};

        retVal = Gpio_Sdl_ExecuteLoopback(&gpioLoopbackCfg);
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
