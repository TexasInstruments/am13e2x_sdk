/*
 *  Copyright (C) 2025 Texas Instruments Incorporated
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

#ifndef MAIN_H
#define MAIN_H

/* ========================================================================== */
/*                 Includes                                                   */
/* ========================================================================== */

#include "Uart_Hal.h"

/* ========================================================================== */
/*                 Macros                                                     */
/* ========================================================================== */

/** \brief Number of bytes to transfer per DMA transaction */
#define APP_UART_DMA_BUFFER_SIZE_BYTES (256U)

/** \brief UART baud rate in bits per second */
#define APP_UART_DMA_BAUDRATE_BPS (115200U)

/** \brief Return value indicating function success */
#define APP_UART_DMA_FNX_PASS (0)

/** \brief Return value indicating function failure */
#define APP_UART_DMA_FNX_FAIL (-1)

/* ========================================================================== */
/*                 Extern Declarations                                        */
/* ========================================================================== */

/** \brief Set TRUE by TX complete callback; volatile for ISR visibility */
extern volatile boolean App_UartDma_TxComplete;

/** \brief Set TRUE by RX complete callback; volatile for ISR visibility */
extern volatile boolean App_UartDma_RxComplete;

/** \brief Accumulated received byte count, updated by RX callback */
extern volatile uint32 App_UartDma_BytesRx;

#endif /* MAIN_H */
