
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
 * \defgroup DMA_SDL_AM13E230X DMA SDL API
 * \ingroup SDL_AM13E230X
 *
 * @{
 */

#ifndef DMA_SDL_H
#define DMA_SDL_H

#include "Std_Types.h"
#include "Common_Sdl.h"
#include <dl_dma.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ========================================================================== */
/*                 Public Definitions and Macros                              */
/* ========================================================================== */

/* ========================================================================== */
/*                 Public Typedefs                                            */
/* ========================================================================== */
/**
 * \brief Test configuration structure for the test
 */
typedef struct
{
    /** \brief Base address of the DMA instance under test */
    DMA_Regs *base;
    /** \brief DMA channel number used for the test */
    uint32    channelNum;
} Dma_Sdl_ConfigType;

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */
/**
 * \brief Performs the software triggered DMA channel test
 *
 * Relevant Mechanism: DMA3
 *
 * Pre-conditions:
 *   * The user must ensure that the selected DMA channel is not being used
 *     by any application or other process during the execution of this API.
 *
 * Post-conditions:
 *   * The user should re-initialize the peripheral for functional use.
 *
 */
Common_Sdl_StatusType Dma_Sdl_ExecuteSoftwareTriggerChannel(const Dma_Sdl_ConfigType *cfgPtr);

#ifdef __cplusplus
}
#endif

#endif /* DMA_SDL_H */
/** @}*/
