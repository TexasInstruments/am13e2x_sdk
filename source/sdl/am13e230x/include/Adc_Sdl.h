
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
 * \defgroup ADC_SDL_AM13E230X ADC SDL API
 * \ingroup SDL_AM13E230X
 *
 * \note, in case of ADC a channel corresponds to a SOC (Start of conversion)
 *
 * @{
 */

#ifndef ADC_SDL_H
#define ADC_SDL_H

#include "Std_Types.h"
#include "Common_Sdl.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ========================================================================== */
/*                 Public Definitions and Macros                              */
/* ========================================================================== */

/** \brief Number of static registers to check for */
#define ADC_SDL_STATIC_ADDRESS_LENGTH (13U)

/** \brief Number of static register per channel to check for */
#define ADC_SDL_CHANNEL_ADDRESS_LENGTH (1U)

/** \brief Number of channel in this peripheral */
#define ADC_SDL_NUM_CHANNELS (16U)

/** \brief Byte difference between two channel configuration registers. */
#define ADC_SDL_CHANNEL_ADDRESS_DIFF (0x4U)

/** \brief Channel mask array length */
#define ADC_SDL_CHANNEL_MASK_ARRAY_LENGTH (1U)

/* ========================================================================== */
/*                 Public Typedefs                                            */
/* ========================================================================== */

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

/**
 * \brief Performs the static register check of a configured peripheral instance's
 *        configuration register
 *
 * Relevant Mechanism: ADC1
 *
 * Pre-conditions:
 *   * The peripheral is already powered on, enabled, and configured for
 *     normal use
 *   * The test must have exclusive access to the CRC for the duration of the
 *     test
 *
 * Post-conditions:
 *   * None
 */
static Common_Sdl_StatusType Adc_Sdl_ExecuteStaticRegisterCheck(const Common_Sdl_StaticRegisterCheckCfgType *cfgPtr,
                                                                Common_Sdl_StaticRegisterCheckOutType       *outPtr)
{
    extern const uint32 Adc_Sdl_StaticAddressList[][3];
    extern const uint32 Adc_Sdl_ChannelAddressList[][3];

    return Common_Sdl_ExecuteStaticRegisterCheck(
        cfgPtr, outPtr, Adc_Sdl_StaticAddressList, ADC_SDL_STATIC_ADDRESS_LENGTH, Adc_Sdl_ChannelAddressList,
        ADC_SDL_CHANNEL_ADDRESS_LENGTH, ADC_SDL_CHANNEL_ADDRESS_DIFF, ADC_SDL_NUM_CHANNELS);
}

#ifdef __cplusplus
}
#endif

#endif /* ADC_SDL_H */
       /** @}*/
