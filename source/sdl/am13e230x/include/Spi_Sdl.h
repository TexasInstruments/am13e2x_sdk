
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
 * \defgroup SPI_SDL_AM13E230X SPI SDL API
 * \ingroup SDL_AM13E230X
 *
 * @{
 */

#ifndef SPI_SDL_H
#define SPI_SDL_H

#include "Std_Types.h"
#include "Common_Sdl.h"
#include "dl_unicommspi.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ========================================================================== */
/*                 Public Macros                                            */
/* ========================================================================== */

/* ========================================================================== */
/*                 Public Typedefs                                            */
/* ========================================================================== */

/**
 * \brief Test configuration structure for the test
 */
typedef struct
{
    /** \brief Pointer to the peripheral instance */
    DL_UNICOMM_Inst_Regs *base;
} Spi_Sdl_LoopbackCfgType;

/**
 * \brief Executes the SPI internal loopback test
 *
 * Relevant Mechanism: SPI1
 *
 * Pre-conditions:
 *   * The peripheral is already powered on, enabled, and configured for
 *     normal use
 *   * This test will change the original peripheral configuration in order
 *     to run the test
 *
 * Post-conditions:
 *   * The user should re-initialize the peripheral for functional use.
 *
 * The SPI internal loopback test enables the SPI internal loopback
 * mode and transmits the predefined test data through the SPI TX FIFO.
 *
 * The transmitted data is received through the SPI RX FIFO. The received
 * data is stored in the receive buffer and compared with the transmitted
 * data to verify the correctness of SPI transmission and reception.
 *
 */
Common_Sdl_StatusType Spi_Sdl_ExecuteLoopback(const Spi_Sdl_LoopbackCfgType *cfgPtr);

#ifdef __cplusplus
}
#endif

#endif /* SPI_SDL_H */
/** @}*/
