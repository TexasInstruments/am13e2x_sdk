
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
 * \defgroup COMMON_SDL_AM13E230X COMMON SDL API
 * \ingroup SDL_AM13E230X
 *
 * @{
 */

#ifndef COMMON_SDL_H
#define COMMON_SDL_H

#include "Std_Types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ========================================================================== */
/*                 Public Typedefs                                            */
/* ========================================================================== */
/**
 * \brief Error codes
 */
typedef enum
{
    /** \brief No errors */
    COMMON_SDL_ERROR_NO_ERRORS         = 0x00U,
    /** \brief Invalid parameters */
    COMMON_SDL_ERROR_INVALID_ARGUMENTS = 0xA0U,
} Common_Sdl_ErrorType;

/**
 * \brief Register access width
 */
typedef enum
{
    COMMON_SDL_REG_WIDTH_16 = 16U, /**< Register requires a 16-bit read */
    COMMON_SDL_REG_WIDTH_32 = 32U, /**< Register requires a 32-bit read */
} Common_Sdl_RegisterWidthType;

/**
 * \brief Execution status returned by SDL APIs
 */
typedef enum
{
    SDL_STATUS_PASS = 0U, /**< API execution completed successfully */
    SDL_STATUS_FAIL = 1U, /**< API execution failed */
} Common_Sdl_StatusType;

/**
 * \brief Common configuration structure for the static register check tests
 */
typedef struct
{
    /** \brief Base address of the peripheral instance under test */
    uint32        base;
    /** \brief Pointer to array of Bitmask's indicating statically configured channels */
    const uint32 *channelMask;
} Common_Sdl_StaticRegisterCheckCfgType;

/**
 * \brief Common output structure for the static register check tests
 */
typedef struct
{
    /** \brief CRC value calculated by the test */
    uint32               crcOut;
    /** \brief Specific error code when test returns an error */
    Common_Sdl_ErrorType error;
} Common_Sdl_StaticRegisterCheckOutType;

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

/**
 * \brief Performs the static register check for a given peripheral based on
 *        provided static and channel register information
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
Common_Sdl_StatusType Common_Sdl_ExecuteStaticRegisterCheck(
    const Common_Sdl_StaticRegisterCheckCfgType *cfgPtr, Common_Sdl_StaticRegisterCheckOutType *outPtr,
    const uint32 staticAddressList[][3], const uint32 staticAddressLength, const uint32 channelAddressList[][3],
    const uint32 channelAddressLength, const uint32 channelAddressDiffBytes, uint32 numChannels);

#ifdef __cplusplus
}
#endif

#endif /* COMMON_SDL_H */
/** @}*/

/**
 * \defgroup SDL_AM13E230X  SDL (AM13E230X) APIs
 */
