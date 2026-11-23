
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

#include "Gpio_Sdl.h"

/* ========================================================================== */
/*                 Private Definitions and Macros                             */
/* ========================================================================== */

/*
 * Specific IOMUX configuration generating a digital loopback on the
 *        associated GPIO pin
 */
#define IOMUX_SDL_DIGITAL_LOOPBACK_CONFIGURATION \
    (IOMUX_PINCM_INENA_ENABLE | IOMUX_PINCM_PC_CONNECTED | ((uint32)0x00000001U))

#define GPIO_SDL_TIMEOUT_COUNT (10U)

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

Common_Sdl_StatusType Gpio_Sdl_ExecuteLoopback(const Gpio_Sdl_LoopbackCfgType *cfgPtr)
{
    Common_Sdl_StatusType retVal = SDL_STATUS_FAIL;

    if (cfgPtr != NULL_PTR)
    {
        uint32 lowRead    = 0U;
        uint32 highRead   = 0U;
        bool   gpioStatus = false;
        uint32 timeoutCount;

        /* Configure pinmux for loopback check. */
        DL_GPIO_setPincmRegister(cfgPtr->pinCMIdx, IOMUX_SDL_DIGITAL_LOOPBACK_CONFIGURATION);

        /* Enable Input block on selected GPIO pin. */
        DL_GPIO_setInputEnableBit(cfgPtr->pinCMIdx, DL_GPIO_INPUT_ENABLE);

        /* Enable output on selected GPIO pin. */
        DL_GPIO_enableOutput(cfgPtr->base, cfgPtr->pin);

        /* Write HIGH to GPIO pin. */
        DL_GPIO_setPins(cfgPtr->base, cfgPtr->pin);

        timeoutCount = GPIO_SDL_TIMEOUT_COUNT;
        do
        {
            highRead = DL_GPIO_readPins(cfgPtr->base, cfgPtr->pin);
            if (highRead == cfgPtr->pin)
            {
                break;
            }
            timeoutCount--;
        } while (timeoutCount > 0U);

        /*  Write LOW to GPIO pin. */
        DL_GPIO_clearPins(cfgPtr->base, cfgPtr->pin);

        timeoutCount = GPIO_SDL_TIMEOUT_COUNT;
        do
        {
            lowRead = DL_GPIO_readPins(cfgPtr->base, cfgPtr->pin);
            if (lowRead == 0U)
            {
                break;
            }
            timeoutCount--;
        } while (timeoutCount > 0U);

        /*
         * Clear interrupts generated during the test
         * for the selected GPIO pin.
         */
        DL_GPIO_clearInterruptStatus(cfgPtr->base, cfgPtr->pin);

        /* Undo GPIO output enable state. */
        DL_GPIO_disableOutput(cfgPtr->base, cfgPtr->pin);

        /* Evaluate loopback result. */
        gpioStatus = ((highRead == cfgPtr->pin) && (lowRead == 0U));

        if (gpioStatus == true)
        {
            retVal = SDL_STATUS_PASS;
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
