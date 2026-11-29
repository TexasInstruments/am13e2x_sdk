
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

#include "Spi_Sdl.h"

/* ========================================================================== */
/*                 Private Definitions and Macros                             */
/* ========================================================================== */
/**
 * Maximum SPI FIFO size
 */
#define SPI_SDL_FIFO_MAX_SIZE (16U)
/* ========================================================================== */
/*                 Private Typedefs                                           */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Function Prototype                                 */
/* ========================================================================== */
static void Spi_Sdl_LoopbackInit(DL_UNICOMM_Inst_Regs *base);
/* ========================================================================== */
/*                 Private Variable Declaration                               */
/* ========================================================================== */

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */
Common_Sdl_StatusType Spi_Sdl_ExecuteLoopback(const Spi_Sdl_LoopbackCfgType *cfgPtr)
{
    Common_Sdl_StatusType retVal = SDL_STATUS_FAIL;

    /* Validate input */
    if ((cfgPtr != NULL_PTR) && (cfgPtr->base != NULL_PTR))
    {
        uint32 txCount = 0U;
        uint32 rxCount = 0U;
        uint32 index;
        bool   testResult = true;

        const uint16 txData[SPI_SDL_FIFO_MAX_SIZE] = {0x0000U, 0xFFFFU, 0x5555U, 0xAAAAU, 0x0F0FU, 0xF0F0U,
                                                      0x3333U, 0xCCCCU, 0x0101U, 0x8080U, 0x7F7FU, 0xFEFEU,
                                                      0x1212U, 0x3434U, 0x5656U, 0x7878U};

        uint16 rxData[SPI_SDL_FIFO_MAX_SIZE];

        /* Configure SPI for transfer */
        Spi_Sdl_LoopbackInit(cfgPtr->base);

        /* Flush RX FIFO before starting the test */
        DL_SPI_flushRXFIFO(cfgPtr->base);

        /* Initialize RX buffer */
        for (index = 0U; index < SPI_SDL_FIFO_MAX_SIZE; index++)
        {
            rxData[index] = 0U;
        }

        /* Interrupts are disabled since polling mode is used */
        DL_SPI_disableInterrupt(cfgPtr->base, 0xFFFFFFFF);

        /* Transmit data through SPI TX FIFO */
        while ((txCount < SPI_SDL_FIFO_MAX_SIZE) && (DL_SPI_isTXFIFOFull(cfgPtr->base) == false))
        {
            DL_SPI_transmitData16(cfgPtr->base, txData[txCount]);
            txCount++;
        }

        /* Receive data from SPI RX FIFO with timeout */
        while (rxCount < SPI_SDL_FIFO_MAX_SIZE)
        {
            uint32 timeout = 10000;
            bool   isDone  = false;

            while (!isDone)
            {
                isDone = DL_SPI_receiveDataCheck16(cfgPtr->base, &rxData[rxCount]);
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

        /* Disable internal loopback */
        DL_SPI_disableLoopbackMode(cfgPtr->base);

        /* Compare transmitted and received data */
        for (index = 0U; index < SPI_SDL_FIFO_MAX_SIZE; index++)
        {
            if (txData[index] != rxData[index])
            {
                testResult = false;
                break;
            }
        }

        /* Drain any RX bytes, if any */
        DL_SPI_drainRXFIFO16(cfgPtr->base, rxData, SPI_SDL_FIFO_MAX_SIZE);

        /*
         * Clear if any interrupts generated during the test
         */
        DL_SPI_clearInterruptStatus(cfgPtr->base, 0xFFFFFFFF);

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
static void Spi_Sdl_LoopbackInit(DL_UNICOMM_Inst_Regs *base)
{
    const DL_SPI_Config Spi_Sdl_config = {
        .mode        = DL_SPI_MODE_CONTROLLER,
        .frameFormat = DL_SPI_FRAME_FORMAT_MOTO4_POL0_PHA0,
        .parity      = DL_SPI_PARITY_NONE,
        .dataSize    = DL_SPI_DATA_SIZE_16,
        .bitOrder    = DL_SPI_BIT_ORDER_MSB_FIRST,
    };

    const DL_SPI_ClockConfig Spi_Sdl_clockConfig = {.clockSel    = DL_SPI_CLOCK_BUSCLK,
                                                    .divideRatio = DL_SPI_CLOCK_DIVIDE_RATIO_1};

    DL_SPI_reset(base);

    DL_SPI_enablePower(base);

    DL_SPI_setClockConfig(base, (DL_SPI_ClockConfig *)&Spi_Sdl_clockConfig);

    DL_SPI_init(base, (DL_SPI_Config *)&Spi_Sdl_config);

    /* Configure Controller mode */
    DL_SPI_setBitRateSerialClockDivider(base, 7);
    DL_SPI_enableLoopbackMode(base);
    /* Set RX and TX FIFO threshold levels */
    DL_SPI_setFIFOThreshold(base, DL_SPI_RX_FIFO_LEVEL_1_2_FULL, DL_SPI_TX_FIFO_LEVEL_1_2_EMPTY);

    /* Enable module */
    DL_SPI_enable(base);
}
/* ========================================================================== */
/*                 Private Callback Handlers                                  */
/* ========================================================================== */

/* ========================================================================== */
/*                 Test/Debug/Other Sections                                  */
/* ========================================================================== */
