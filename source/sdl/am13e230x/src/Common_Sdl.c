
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

#include <dl_common.h>

#include "Common_Sdl.h"
#include "Checker_Sdl.h"

/* ========================================================================== */
/*                 Private Definitions and Macros                             */
/* ========================================================================== */
/** Maximum channels allowed */
#define COMMON_SDL_STAT_REG_CHECK_MAXIMUM_CHANNELS (128U)

/* ========================================================================== */
/*                 Private Typedefs                                           */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Function Prototype                                 */
/* ========================================================================== */

static void Common_Sdl_IterateThroughStaticList(uint32 base, const uint32 staticAddressList[][3],
                                                const uint32 staticAddressLength);

static void Common_Sdl_IterateThroughChannelList(uint32 base, const uint32 channelAddressList[][3],
                                                 const uint32 channelAddressLength,
                                                 const uint32 channelAddressDiffBytes, const uint32 *channelMask,
                                                 const uint32 numChannels);

/* ========================================================================== */
/*                 Private Variable Declaration                               */
/* ========================================================================== */

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

Common_Sdl_StatusType Common_Sdl_ExecuteStaticRegisterCheck(
    const Common_Sdl_StaticRegisterCheckCfgType *cfgPtr, Common_Sdl_StaticRegisterCheckOutType *outPtr,
    const uint32 staticAddressList[][3], const uint32 staticAddressLength, const uint32 channelAddressList[][3],
    const uint32 channelAddressLength, const uint32 channelAddressDiffBytes, const uint32 numChannels)
{
    Common_Sdl_StatusType retVal = SDL_STATUS_FAIL;
    uint32                crcValue;

    /* check arguments for NULL */
    if ((cfgPtr != NULL_PTR) && (outPtr != NULL_PTR))
    {
        /* current limitation to only 32 channels per call due to width
         * of channel code */
        if (numChannels > COMMON_SDL_STAT_REG_CHECK_MAXIMUM_CHANNELS)
        {
            outPtr->error = COMMON_SDL_ERROR_INVALID_ARGUMENTS;
        }
        else
        {
            Checker_Sdl_Init();

            Common_Sdl_IterateThroughStaticList(cfgPtr->base, staticAddressList, staticAddressLength);
            if ((channelAddressList != NULL_PTR) && (numChannels != 0U))
            {
                Common_Sdl_IterateThroughChannelList(cfgPtr->base, channelAddressList, channelAddressLength,
                                                     channelAddressDiffBytes, cfgPtr->channelMask, numChannels);
            }

            crcValue = Checker_Sdl_GetResult32();

            outPtr->crcOut = crcValue;
            /* non error exit condition */
            outPtr->error  = COMMON_SDL_ERROR_NO_ERRORS;

            retVal = SDL_STATUS_PASS;
        }
    }

    return retVal;
}

/* ========================================================================== */
/*                 Private Functions                                          */
/* ========================================================================== */

static void Common_Sdl_IterateThroughStaticList(uint32 base, const uint32 staticAddressList[][3],
                                                const uint32 staticAddressLength)
{
    uint32 i;
    uint32 tempValue;
    uint32 registerAddress;

    /* Iterate through the entire static list */
    for (i = 0U; i < staticAddressLength; i++)
    {
        /* Calculate register address */
        registerAddress = base + staticAddressList[i][0];
        /* read register value */
        if (staticAddressList[i][2] == COMMON_SDL_REG_WIDTH_16)
        {
            tempValue = (uint32)HWREGH(registerAddress);
        }
        else
        {
            tempValue = HWREG(registerAddress);
        }

        /* mask with the provided mask in the static array list */
        tempValue = (tempValue & staticAddressList[i][1]);

        /* Feed register value to CRC checker */
        Checker_Sdl_FeedData32(tempValue);
    }
}

static void Common_Sdl_IterateThroughChannelList(uint32 base, const uint32 channelAddressList[][3],
                                                 const uint32 channelAddressLength,
                                                 const uint32 channelAddressDiffBytes, const uint32 *channelMask,
                                                 const uint32 numChannels)
{
    uint32      i, chId;
    uint32      tempValue, index;
    uint32      channelInIndex;
    uint32      registerAddress;
    const uint8 NUM_CHANNELS_PER_INDEX = 32U;

    /* Iterate through active channel codes */
    for (chId = 0U; chId < numChannels; chId++)
    {
        index = chId / NUM_CHANNELS_PER_INDEX;

        channelInIndex = (uint32)1U << (chId % NUM_CHANNELS_PER_INDEX);

        if ((channelInIndex & channelMask[index]) != 0U)
        {
            /* iterate through the channel list for channel chId */
            for (i = 0U; i < channelAddressLength; i++)
            {
                /* calculate channel specific register index */
                registerAddress = base + channelAddressList[i][0] + (channelAddressDiffBytes * chId);
                if (channelAddressList[i][2] == COMMON_SDL_REG_WIDTH_16)
                {
                    tempValue = (uint32)HWREGH(registerAddress);
                }
                else
                {
                    tempValue = HWREG(registerAddress);
                }

                /* mask with the provided mask in the static array list */
                tempValue = (tempValue & channelAddressList[i][1]);

                /* Feed register value to CRC checker */
                Checker_Sdl_FeedData32(tempValue);
            }
        }
    }
}

/* ========================================================================== */
/*                 Private Callback Handlers                                  */
/* ========================================================================== */

/* ========================================================================== */
/*                 Test/Debug/Other Sections                                  */
/* ========================================================================== */
