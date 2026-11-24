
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

#include "Dma_Sdl.h"

/* ========================================================================== */
/*                 Private Definitions and Macros                             */
/* ========================================================================== */
#define DMA_SDL_TEST_WORD_COUNT (16U)

/* ========================================================================== */
/*                 Private Typedefs                                           */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Function Prototype                                 */
/* ========================================================================== */
void Dma_Sdl_SoftwareTriggerChannelInit(DMA_Regs *base, uint32 channelNum);

/* ========================================================================== */
/*                 Private Variable Declaration                               */
/* ========================================================================== */

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */
Common_Sdl_StatusType Dma_Sdl_ExecuteSoftwareTriggerChannel(const Dma_Sdl_ConfigType *cfgPtr)
{
    Common_Sdl_StatusType retVal = SDL_STATUS_FAIL;

    if ((cfgPtr != NULL_PTR) && (cfgPtr->base != NULL_PTR))
    {
        uint32 channelInterruptMask;
        uint32 rawInterruptStatus = 0U;
        uint32 index;
        uint32 timeout    = 10000;
        bool   testResult = true;

        const uint32 srcBuffer[DMA_SDL_TEST_WORD_COUNT] = {
            0x12345678U, 0xA5A5A5A5U, 0x5A5A5A5AU, 0xFFFFFFFFU, 0x00000000U, 0x11223344U, 0x55667788U, 0x99AABBCCU,
            0xDEADBEEFU, 0xCAFEBABEU, 0x01020304U, 0xFEDCBA98U, 0x87654321U, 0xAAAAAAAAU, 0x55555555U, 0x0F0F0F0FU};

        uint32 destBuffer[DMA_SDL_TEST_WORD_COUNT];

        /* Initialize destination buffer */
        for (index = 0U; index < DMA_SDL_TEST_WORD_COUNT; index++)
        {
            destBuffer[index] = 0U;
        }

        /* Configure DMA channel for transfer */
        Dma_Sdl_SoftwareTriggerChannelInit(cfgPtr->base, cfgPtr->channelNum);

        channelInterruptMask = ((uint32)1U << cfgPtr->channelNum);

        /* Clear pending DMA interrupt status */
        DL_DMA_clearInterruptStatus(cfgPtr->base, channelInterruptMask);

        /* Configure source address */
        DL_DMA_setSrcAddr(cfgPtr->base, cfgPtr->channelNum, (uint32)&srcBuffer[0]);

        /* Configure destination address */
        DL_DMA_setDestAddr(cfgPtr->base, cfgPtr->channelNum, (uint32)&destBuffer[0]);

        /* Enable DMA channel */
        DL_DMA_enableChannel(cfgPtr->base, cfgPtr->channelNum);

        /* Generate software trigger */
        DL_DMA_startTransfer(cfgPtr->base, cfgPtr->channelNum);

        /* Wait for DMA transfer completion with timeout */
        while ((rawInterruptStatus == 0U) && (timeout > 0U))
        {
            rawInterruptStatus = DL_DMA_getRawInterruptStatus(cfgPtr->base, channelInterruptMask);

            if (rawInterruptStatus == 0U)
            {
                timeout--;
            }
        }

        /* Disable DMA channel */
        DL_DMA_disableChannel(cfgPtr->base, cfgPtr->channelNum);

        /* Clear DMA interrupt status */
        DL_DMA_clearInterruptStatus(cfgPtr->base, channelInterruptMask);

        /* Compare buffers only if DMA transfer completed */
        if (rawInterruptStatus != 0U)
        {
            for (index = 0U; index < DMA_SDL_TEST_WORD_COUNT; index++)
            {
                if (srcBuffer[index] != destBuffer[index])
                {
                    testResult = false;
                    break;
                }
            }

            if (testResult == true)
            {
                retVal = SDL_STATUS_PASS;
            }
        }
    }

    return retVal;
}

/* ========================================================================== */
/*                 Private Functions                                          */
/* ========================================================================== */
void Dma_Sdl_SoftwareTriggerChannelInit(DMA_Regs *base, uint32 channelNum)
{
    const DL_DMA_Config Dma_ChannelConfig = {
        .transferMode  = DL_DMA_SINGLE_BLOCK_TRANSFER_MODE,
        .extendedMode  = DL_DMA_NORMAL_MODE,
        .destIncrement = DL_DMA_ADDR_INCREMENT,
        .srcIncrement  = DL_DMA_ADDR_INCREMENT,
        .destWidth     = DL_DMA_WIDTH_WORD,
        .srcWidth      = DL_DMA_WIDTH_WORD,
        .trigger       = DL_DMA_TRIGGER_SOURCE_DMA_SOFTWARE_TRIGGER,
        .triggerType   = DL_DMA_TRIGGER_TYPE_EXTERNAL,
    };

    /*Initialize DMA channel */
    DL_DMA_initChannel(base, channelNum, (DL_DMA_Config *)&Dma_ChannelConfig);
    /* Configure the DMA for auto-enable */
    DL_DMA_enableAutoEnable(base, DL_DMA_AUTOEN_DISABLE, channelNum);
    /* Configure transfer size in words */
    DL_DMA_setTransferSize(base, channelNum, DMA_SDL_TEST_WORD_COUNT);
}
/* ========================================================================== */
/*                 Private Callback Handlers                                  */
/* ========================================================================== */

/* ========================================================================== */
/*                 Test/Debug/Other Sections                                  */
/* ========================================================================== */
