/*
 * Copyright (c) 2025 Texas Instruments Incorporated - http://www.ti.com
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

/*
 * comm_int.c -- MotorVision UART communication implementation
 *
 * Provides MV_CommInterface_transmitChar (retry-safe single-byte TX) and
 * MV_CommInterface_init which wires the UART HAL to the MotorVision RX path.
 */

#include "comm_int.h"
#include "motorvision_uart_hal.h"
#include "export.h"

/* Matches the former MV_TX_MAX_RETRIES in export.c.
 * At 100 MHz / ~5 cycles per iteration this is ~50 us — enough for the TX
 * FIFO to drain several bytes at 9.2 Mbaud. */
#define MV_TX_MAX_RETRIES 10000U

void MV_CommInterface_transmitChar(uint16_t data)
{
    char     c = (char)(data & 0xFFU);
    int32_t  result;
    uint32_t retries = 0U;

    do
    {
        result = MV_Uart_Transmit(&c, 1U);
    } while (result == -2 && ++retries < MV_TX_MAX_RETRIES);
}

/* ========================================================================== */
/*                          Public API                                        */
/* ========================================================================== */

void MV_CommInterface_init(void* uartInst)
{
    MV_Uart_Init(uartInst);
    MV_Uart_RegisterRxCallback(EXPORT_rxCallback);
}
