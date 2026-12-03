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

MV_Uart_ContextType MV_Uart_Ctx = {NULL, {0U}, {0U}, 0U};

static void (*rxCallback)(uint16_t *, uint16_t) = NULL;

void MV_Uart_RegisterRxCallback(void (*callback)(uint16_t *, uint16_t))
{
    rxCallback = callback;
}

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
    uint16_t              i;
    uint8_t               newestIndex;

    if (DL_UART_getPendingInterrupt(uartPtr) & DL_UART_IIDX_RX)
    {
        DL_UART_clearInterruptStatus(uartPtr, DL_UART_INTERRUPT_RX);

        while (!DL_UART_isRXFIFOEmpty(uartPtr))
        {
            MV_Uart_Ctx.RxRingBuffer[MV_Uart_Ctx.RxRingBufferHead] = DL_UART_receiveData(uartPtr);
            MV_Uart_Ctx.RxRingBufferHead = (MV_Uart_Ctx.RxRingBufferHead + 1U) & (MV_UART_RX_RING_MASK);
            newestIndex = (uint8_t)((MV_Uart_Ctx.RxRingBufferHead + MV_UART_RX_RING_MASK) & MV_UART_RX_RING_MASK);
            if ((MV_Uart_Ctx.RxRingBuffer[MV_Uart_Ctx.RxRingBufferHead] == MV_UART_PACKET_START_BYTE) &&
                (MV_Uart_Ctx.RxRingBuffer[newestIndex] == MV_UART_PACKET_END_BYTE))
            {
                for (i = 0U; i < MV_UART_RX_BUFFER_SIZE; i++)
                {
                    MV_Uart_Ctx.RxBuffer[i] =
                        MV_Uart_Ctx.RxRingBuffer[(MV_Uart_Ctx.RxRingBufferHead + i) & MV_UART_RX_RING_MASK];
                }
                if (rxCallback != NULL)
                {
                    rxCallback(MV_Uart_Ctx.RxBuffer, MV_UART_RX_BUFFER_SIZE);
                }
            }
        }
    }
}
