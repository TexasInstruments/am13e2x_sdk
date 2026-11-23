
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

/**
 * \defgroup GPIO_SDL_AM13E230X GPIO SDL API
 * \ingroup SDL_AM13E230X
 *
 * @{
 */

#ifndef GPIO_SDL_H
#define GPIO_SDL_H

#include "Std_Types.h"
#include "Common_Sdl.h"
#include <dl_gpio.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ========================================================================== */
/*                 Public Typedefs                                            */
/* ========================================================================== */

/**
 * \brief Test configuration structure for the test
 */
typedef struct
{
    /** \brief Base address of the GPIO port whose pin is under test */
    GPIO_Regs *base;
    /** \brief The pin used for the test */
    uint32     pin;
    /** \brief PinCM index of the pin (used for IOMUX configuration). Zero indexed */
    uint8      pinCMIdx;
} Gpio_Sdl_LoopbackCfgType;

/**
 * \brief Runs GPIO loopback test by driving and reading a given GPIO pin
 *
 * Relevant Mechanism: GPIO1
 *
 * Pre-conditions:
 *   * The GPIO peripheral shall be powered and enabled
 *     before calling this API
 *   * The user shall ensure that that driving selected GPIO pin
 *     on the board will not cause any adverse side effects
 *   * This test will change the original peripheral configuration in order
 *     to run the test
 *
 * Post-conditions:
 *   * The user should re-initialize the peripheral for functional use.
 *
 * The GPIO Loopback takes a given GPIO with an associated IOMUX and then drives
 * the pin high and low, taking readings via the same GPIO instance in a
 * loopback configuration.
 *
 */
Common_Sdl_StatusType Gpio_Sdl_ExecuteLoopback(const Gpio_Sdl_LoopbackCfgType *cfgPtr);

#ifdef __cplusplus
}
#endif

#endif /* GPIO_SDL_H */
/** @}*/
