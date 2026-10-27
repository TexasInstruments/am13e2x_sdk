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

/*
 * This example demonstrates DMA-based UART loopback using the HAL layer.
 *
 * Two UART instances are used:
 *   - TX instance (UC1): transmits data via DMA
 *   - RX instance (UC2): receives data via DMA
 *
 * The TX output is routed to the RX input through the on-chip SPGSS
 * (Signal-Path Generator Sub-System) loopback — no external jumper wires
 * are required.
 *
 * Sequence:
 *   1. Fill TX buffer with an incrementing pattern.
 *   2. Arm the RX DMA (non-blocking) so no bytes are missed.
 *   3. Start the TX DMA and wait for TX-complete callback.
 *   4. Wait for RX-complete callback.
 *   5. Compare TX and RX buffers byte-by-byte.
 *   6. Print "[SUMMARY] Example PASS !" or "[SUMMARY] Example FAIL !".
 *
 * All board-specific details (UART instances, DMA instance/channel, IRQ
 * numbers, loopback helpers) are isolated in app_cfg.h under the board
 * sub-directory.  main.c is never modified when adding a new board.
 */

/* STD includes */
#include <string.h>

/* SDK includes */
#include "Uart_Hal.h"
#include "arch_interrupt.h"
#include "device.h"
#include "log.h"

/* Board-specific configuration — resolved via compiler include path */
#include "app_cfg.h"

/* Syscfg-generated peripheral initialisation */
#include "ti_sdk_dl_config.h"
#include "ti_sdk_hal_config.h"

/* Example-level declarations shared with callbacks */
#include "main.h"

/* ========================================================================== */
/*                 Private Variable Declarations                              */
/* ========================================================================== */

static uint8 App_UartDma_TxBuffer[APP_UART_DMA_BUFFER_SIZE_BYTES];
static uint8 App_UartDma_RxBuffer[APP_UART_DMA_BUFFER_SIZE_BYTES];

volatile boolean App_UartDma_TxComplete;
volatile boolean App_UartDma_RxComplete;
volatile uint32  App_UartDma_BytesRx;

/* ========================================================================== */
/*                 Private Function Prototypes                                */
/* ========================================================================== */

static sint32 App_UartDma_StartReceive(Uart_Hal_InstanceType *instancePtr, uint8 *bufferPtr, uint32 sizeInBytes);
static sint32 App_UartDma_Transmit(Uart_Hal_InstanceType *instancePtr, const uint8 *bufferPtr, uint32 sizeInBytes);
static sint32 App_UartDma_WaitReceive(uint32 sizeInBytes);

void App_UartDma_TxUartIrq_Handler(void);
void App_UartDma_RxUartIrq_Handler(void);
void App_UartDma_DmaIrq_Handler(void);

/* ========================================================================== */
/*                 Main Function                                              */
/* ========================================================================== */

int main(void)
{
    sint32 apiStatus;

    Device_Init();
    SYSCFG_DL_init();

    if (UART_HAL_ERROR_NONE != SYSCFG_HAL_Init())
    {
        Log_Msg("UART DMA Init fail\r\n");
        while (TRUE)
        {
        }
    }

    for (uint32 idx = 0U; idx < APP_UART_DMA_BUFFER_SIZE_BYTES; idx++)
    {
        App_UartDma_TxBuffer[idx] = (uint8)(idx + 1U);
        App_UartDma_RxBuffer[idx] = 0U;
    }

    App_UartDma_LoopbackInit();

    /* Allow SPGSS routing to settle before the first byte is transmitted.
     * At 115200 baud one UART frame is ~87 µs; 20 000 cycles @ 200 MHz ≈ 100 µs. */
    DL_Common_delayCycles(20000U);

    /* Arm RX DMA first (non-blocking) so no bytes are missed */
    apiStatus =
        App_UartDma_StartReceive(&SYSCFG_HAL_UART_RX_Instance, App_UartDma_RxBuffer, APP_UART_DMA_BUFFER_SIZE_BYTES);

    if (APP_UART_DMA_FNX_PASS != apiStatus)
    {
        LOG("UART DMA Rx start fail\r\n");
        while (TRUE)
        {
        }
    }

    apiStatus =
        App_UartDma_Transmit(&SYSCFG_HAL_UART_TX_Instance, App_UartDma_TxBuffer, APP_UART_DMA_BUFFER_SIZE_BYTES);
    if (APP_UART_DMA_FNX_PASS != apiStatus)
    {
        LOG("UART DMA Tx fail\r\n");
        while (TRUE)
        {
        }
    }

    apiStatus = App_UartDma_WaitReceive(APP_UART_DMA_BUFFER_SIZE_BYTES);
    if (APP_UART_DMA_FNX_PASS != apiStatus)
    {
        LOG("UART DMA Rx wait fail\r\n");
        while (TRUE)
        {
        }
    }

    if (0U != memcmp(App_UartDma_TxBuffer, App_UartDma_RxBuffer, APP_UART_DMA_BUFFER_SIZE_BYTES))
    {
        LOG("Mismatch in RX and TX data\r\n");
        while (TRUE)
        {
        }
    }

    LOG("\r\nExample PASS !");

    return 0;
}

/* ========================================================================== */
/*                 Private Function Implementations                           */
/* ========================================================================== */

/*
 * Arm the DMA receive — non-blocking.  Returns immediately after configuring
 * the DMA channel; the caller must call App_UartDma_WaitReceive() later.
 */
static sint32 App_UartDma_StartReceive(Uart_Hal_InstanceType *instancePtr, uint8 *bufferPtr, uint32 sizeInBytes)
{
    sint32 retVal;
    sint32 status;

    App_UartDma_BytesRx    = 0U;
    App_UartDma_RxComplete = FALSE;

    status = Uart_Hal_RxDma(instancePtr, bufferPtr, sizeInBytes);

    if (UART_HAL_ERROR_NONE == status)
    {
        retVal = APP_UART_DMA_FNX_PASS;
    }
    else
    {
        retVal = APP_UART_DMA_FNX_FAIL;
    }

    return retVal;
}

/*
 * Start a DMA transmit and block until the TX-complete callback fires.
 */
static sint32 App_UartDma_Transmit(Uart_Hal_InstanceType *instancePtr, const uint8 *bufferPtr, uint32 sizeInBytes)
{
    sint32 retVal;
    sint32 status;

    App_UartDma_TxComplete = FALSE;

    /* Cast away const: the DMA engine reads the buffer but does not modify it */
    status = Uart_Hal_TxDma(instancePtr, (uint8 *)bufferPtr, sizeInBytes);

    if (UART_HAL_ERROR_NONE == status)
    {
        while (FALSE == App_UartDma_TxComplete)
        {
            /* Busy-wait for DMA TX completion callback */
        }
        retVal = APP_UART_DMA_FNX_PASS;
    }
    else
    {
        retVal = APP_UART_DMA_FNX_FAIL;
    }

    return retVal;
}

/*
 * Block until the full RX buffer has been received.
 * Must be called after App_UartDma_StartReceive() and App_UartDma_Transmit().
 * The RX callback may fire multiple times if the DMA channel size is smaller
 * than sizeInBytes, so we loop until BytesRx reaches the requested count.
 */
static sint32 App_UartDma_WaitReceive(uint32 sizeInBytes)
{
    sint32 retVal;
    sint32 status;

    status = UART_HAL_ERROR_NONE;

    do
    {
        while (FALSE == App_UartDma_RxComplete)
        {
            /* Busy-wait for DMA RX completion callback */
        }

        /*
         * Snapshot BytesRx before clearing RxComplete: the RX callback can
         * fire again at any time and update BytesRx/RxComplete concurrently,
         * so BytesRx must be captured first to avoid racing with the ISR.
         */
        uint32 bytesRxSnapshot = App_UartDma_BytesRx;

        if (bytesRxSnapshot < sizeInBytes)
        {
            /*
             * More bytes expected — clear RxComplete before re-arming the
             * DMA so that a completion signalled by a fast subsequent
             * transfer is not missed.
             */
            App_UartDma_RxComplete = FALSE;
            status = Uart_Hal_RxDma(&SYSCFG_HAL_UART_RX_Instance, &App_UartDma_RxBuffer[bytesRxSnapshot],
                                    sizeInBytes - bytesRxSnapshot);
            if (UART_HAL_ERROR_NONE != status)
            {
                break;
            }
        }
    } while (App_UartDma_BytesRx < sizeInBytes);

    if (UART_HAL_ERROR_NONE == status)
    {
        retVal = APP_UART_DMA_FNX_PASS;
    }
    else
    {
        retVal = APP_UART_DMA_FNX_FAIL;
    }

    return retVal;
}

/* ========================================================================== */
/*                 Interrupt Handlers and Callbacks                           */
/* ========================================================================== */

void App_UartDma_TxUartIrq_Handler(void)
{
    Uart_Hal_InterruptHandler(&SYSCFG_HAL_UART_TX_Instance);
}

void App_UartDma_RxUartIrq_Handler(void)
{
    Uart_Hal_InterruptHandler(&SYSCFG_HAL_UART_RX_Instance);
}

void App_UartDma_DmaIrq_Handler(void)
{
    Uart_Hal_DmaInterruptHandler(&SYSCFG_HAL_UART_TX_Instance);
    Uart_Hal_DmaInterruptHandler(&SYSCFG_HAL_UART_RX_Instance);
}

/*
 * TX-complete callback — called from interrupt context.
 * Only update the flag; do not call LOG here.
 */
void Uart_Hal_TxCompleteCallback(Uart_Hal_InstanceType *instancePtr, Uart_Hal_TxStatusType *statusPtr,
                                 void *userArgsPtr)
{
    (void)userArgsPtr;

    if (&SYSCFG_HAL_UART_TX_Instance == instancePtr)
    {
        App_UartDma_TxComplete = statusPtr->IsTxComplete;
    }
}

/*
 * RX-complete callback — called from interrupt context.
 * Accumulate the byte count; do not call LOG here.
 */
void Uart_Hal_RxCompleteCallback(Uart_Hal_InstanceType *instancePtr, Uart_Hal_RxStatusType *statusPtr,
                                 void *userArgsPtr)
{
    (void)userArgsPtr;

    if (&SYSCFG_HAL_UART_RX_Instance == instancePtr)
    {
        App_UartDma_BytesRx    += statusPtr->SizeInBytes - statusPtr->RemainingSizeInBytes;
        App_UartDma_RxComplete  = TRUE;
    }
}
