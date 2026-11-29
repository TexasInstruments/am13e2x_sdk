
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

#include "Uart_Sdl.h"

/* ========================================================================== */
/*                 Private Definitions and Macros                             */
/* ========================================================================== */

/**
 *  Maximum UART FIFO size
 */
#define UART_SDL_FIFO_MAX_SIZE (16U)

#define UART_SDL_IBRD_125_MHZ_115200_BAUD (67)
#define UART_SDL_FBRD_125_MHZ_115200_BAUD (52)
/* ========================================================================== */
/*                 Private Typedefs                                           */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Function Prototype                                 */
/* ========================================================================== */
static void Uart_Sdl_LoopbackInit(DL_UNICOMM_Inst_Regs *base);
/* ========================================================================== */
/*                 Private Variable Declaration                               */
/* ========================================================================== */

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

Common_Sdl_StatusType Uart_Sdl_ExecuteLoopback(const Uart_Sdl_LoopbackCfgType *cfgPtr)
{
    Common_Sdl_StatusType retVal = SDL_STATUS_FAIL;

    /* Validate input parameters */
    if ((cfgPtr != NULL_PTR) && (cfgPtr->base != NULL_PTR))
    {
        uint32 txCount = 0U;
        uint32 rxCount = 0U;
        uint32 index;
        bool   testResult = true;

        uint8 txData[UART_SDL_FIFO_MAX_SIZE] = {0x03U, 0xFFU, 0x55U, 0xAAU, 0x0FU, 0xF0U, 0x33U, 0xCCU,
                                                0x01U, 0x80U, 0x7FU, 0xFEU, 0x12U, 0x34U, 0x56U, 0x78U};

        uint8 rxData[UART_SDL_FIFO_MAX_SIZE];

        /* Initialize RX buffer */
        for (index = 0U; index < UART_SDL_FIFO_MAX_SIZE; index++)
        {
            rxData[index] = 0U;
        }

        /* Configure SPI for transfer */
        Uart_Sdl_LoopbackInit(cfgPtr->base);

        /* Interrupts are disabled since polling mode is used */
        DL_UART_disableInterrupt(cfgPtr->base, 0xFFFFFFFF);

        /* Transmit data through UART TX FIFO */
        while ((txCount < UART_SDL_FIFO_MAX_SIZE) && (DL_UART_isTXFIFOFull(cfgPtr->base) == false))
        {
            DL_UART_transmitData(cfgPtr->base, txData[txCount]);
            txCount++;
        }

        /* Receive data from UART RX FIFO */
        while (rxCount < UART_SDL_FIFO_MAX_SIZE)
        {
            uint32 timeout = 10000;
            bool   isDone  = false;

            while (!isDone)
            {
                isDone = DL_UART_receiveDataCheck(cfgPtr->base, &rxData[rxCount]);
                timeout--;
                if (timeout == 0)
                {
                    break;
                }
            }
            if (timeout == 0)
            {
                /* unable to read data due to timeout */
                break;
            }
            rxCount++;
        }

        /* Disable loopback mode */
        DL_UART_disableLoopbackMode(cfgPtr->base);

        /* Compare transmitted and received data */
        for (index = 0U; index < UART_SDL_FIFO_MAX_SIZE; index++)
        {
            if (txData[index] != rxData[index])
            {
                testResult = false;
                break;
            }
        }

        /* Drain any RX bytes, if any */
        DL_UART_drainRXFIFO(cfgPtr->base, rxData, UART_SDL_FIFO_MAX_SIZE);

        /*
         * Clear if any interrupts generated during the test
         */
        DL_UART_clearInterruptStatus(cfgPtr->base, 0xFFFFFFFF);

        if (testResult == true)
        {
            retVal = SDL_STATUS_PASS;
        }
    }
    return retVal;
}

/* ========================================================================== */
/*                 Private Functions                                          */
/* ========================================================================== */
static void Uart_Sdl_LoopbackInit(DL_UNICOMM_Inst_Regs *base)
{
    DL_UART_ClockConfig Uart_Sdl_ClockConfig = {.clockSel    = DL_UART_CLOCK_BUSCLK,
                                                .divideRatio = DL_UART_CLOCK_DIVIDE_RATIO_1};

    DL_UART_Config Uart_Sdl_Config = {.mode        = DL_UART_MODE_NORMAL,
                                      .direction   = DL_UART_DIRECTION_TX_RX,
                                      .flowControl = DL_UART_FLOW_CONTROL_NONE,
                                      .parity      = DL_UART_PARITY_NONE,
                                      .wordLength  = DL_UART_WORD_LENGTH_8_BITS,
                                      .stopBits    = DL_UART_STOP_BITS_ONE};

    DL_UART_reset(base);

    DL_UART_enablePower(base);

    DL_UART_setClockConfig(base, &Uart_Sdl_ClockConfig);

    DL_UART_init(base, &Uart_Sdl_Config);
    /*
     * Configure baud rate */
    DL_UART_setOversampling(base, DL_UART_OVERSAMPLING_RATE_16X);
    DL_UART_setBaudRateDivisor(base, UART_SDL_IBRD_125_MHZ_115200_BAUD, UART_SDL_FBRD_125_MHZ_115200_BAUD);

    /* Configure FIFOs */
    DL_UART_setRXFIFOThreshold(base, DL_UART_RX_FIFO_LEVEL_NOT_EMPTY);
    DL_UART_setTXFIFOThreshold(base, DL_UART_TX_FIFO_LEVEL_EMPTY);

    DL_UART_enableLoopbackMode(base);

    DL_UART_enable(base);
}
/* ========================================================================== */
/*                 Private Callback Handlers                                  */
/* ========================================================================== */

/* ========================================================================== */
/*                 Test/Debug/Other Sections                                  */
/* ========================================================================== */
