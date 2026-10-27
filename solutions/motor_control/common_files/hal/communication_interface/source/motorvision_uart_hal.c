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
 * motorvision_uart_hal.c -- MotorVision UART HAL implementation
 *
 * Provides UART TX primitives and the RX interrupt handler for the
 * MotorVision protocol. The UART instance is injected via MV_Uart_Init()
 * so this file contains no hardcoded SysConfig-generated symbols.
 *
 * The solution's isr.c owns the vector table entry (ISR function name) and
 * delegates all communication stack logic to MV_Uart_HandleRxInterrupt().
 */

#include "motorvision_uart_hal.h"
#include "export.h"

/* ========================================================================== */
/*                           Module-Level State                               */
/* ========================================================================== */

/* Context struct -- all module-level state in one place (compliance rule 10). */
typedef struct
{
    /* UART instance set by MV_Uart_Init() -- stored as void* to match the
     * device-agnostic header; cast to UART_Regs* at point of use. */
    void *UartInst;

    /* Accumulation buffer for incoming MotorVision RX packets.
     * Bytes are collected across multiple ISR invocations (one byte per
     * interrupt when RX FIFO threshold = NOT_EMPTY) until a complete
     * EXPORT_RX_BUFFER_SIZE-byte packet has been received. */
    uint16_t RxBuffer[EXPORT_RX_BUFFER_SIZE];

    /* Number of bytes accumulated so far in RxBuffer. */
    uint16_t RxIndex;
} MV_Uart_ContextType;

static MV_Uart_ContextType MV_Uart_Ctx = {NULL, {0U}, 0U};

/* ========================================================================== */
/*                          Function Definitions                              */
/* ========================================================================== */

void MV_Uart_Init(void *uartInst)
{
    MV_Uart_Ctx.UartInst = uartInst;
}

int32_t MV_Uart_Transmit(const char *data, uint16_t length)
{
    DL_UNICOMM_Inst_Regs *uartPtr;
    uint16_t              i;
    int32_t               retVal = 0;

    if (MV_Uart_Ctx.UartInst == NULL)
    {
        retVal = -1;
    }
    else
    {
        uartPtr = (DL_UNICOMM_Inst_Regs *)MV_Uart_Ctx.UartInst;

        for (i = 0U; i < length; i++)
        {
            if (DL_UART_isTXFIFOFull(uartPtr))
            {
                /* TX FIFO full -- non-blocking: report error without spinning */
                retVal = -2;
                break;
            }
            else
            {
                DL_UART_transmitData(uartPtr, (uint8_t)data[i]);
            }
        }
    }

    return retVal;
}

void MV_Uart_HandleRxInterrupt(void *uartInst)
{
    DL_UNICOMM_Inst_Regs *uartPtr = (DL_UNICOMM_Inst_Regs *)uartInst;
    uint32_t              uartStatus;

    uartStatus = DL_UART_getPendingInterrupt(uartPtr);

    if ((uartStatus & DL_UART_IIDX_RX) != 0U)
    {
        /* Drain all bytes currently available in the RX FIFO without blocking.
         * The RX interrupt threshold is NOT_EMPTY, so this ISR may fire with
         * fewer than EXPORT_RX_BUFFER_SIZE bytes present. Bytes are accumulated
         * in MV_Uart_Ctx.RxBuffer across multiple ISR invocations.
         * EXPORT_rxCallback() is only dispatched once a complete packet has
         * been assembled. */
        while (!DL_UART_isRXFIFOEmpty(uartPtr))
        {
            MV_Uart_Ctx.RxBuffer[MV_Uart_Ctx.RxIndex] = (uint16_t)DL_UART_receiveData(uartPtr);
            MV_Uart_Ctx.RxIndex++;

            if (MV_Uart_Ctx.RxIndex >= EXPORT_RX_BUFFER_SIZE)
            {
                /* Complete packet received -- dispatch and reset accumulator */
                EXPORT_rxCallback(MV_Uart_Ctx.RxBuffer, EXPORT_RX_BUFFER_SIZE);
                MV_Uart_Ctx.RxIndex = 0U;
            }
        }

        /* Clear RX interrupt status */
        DL_UART_clearInterruptStatus(uartPtr, DL_UART_INTERRUPT_RX);
    }
}
