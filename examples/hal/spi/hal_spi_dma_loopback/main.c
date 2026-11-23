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

/* STD includes */
#include <string.h>

/* SDK includes */
#include "Spi_Hal.h"
#include "arch_interrupt.h"
#include "device.h"
#include "log.h"

/* Device specific configuration */
#include "app_cfg.h"

/* Syscfg includes */
#include "ti_sdk_sysconfig.h"

#include "main.h"

/* ========================================================================== */
/*                 Private Definitions and Macros                             */
/* ========================================================================== */

#define APP_SPI_DMA_TIMEOUT_COUNT (1000000U)

/* ========================================================================== */
/*                 Private Variable Declarations                              */
/* ========================================================================== */

static uint8 App_SpiDma_ControllerOutBuff[APP_SPI_DMA_BUFFER_SIZE_BYTES];
static uint8 App_SpiDma_TargetInBuff[APP_SPI_DMA_BUFFER_SIZE_BYTES];

volatile boolean App_SpiDma_TxComplete;
volatile boolean App_SpiDma_RxComplete;

static volatile sint32 App_SpiDma_TxErrorCode;
static volatile sint32 App_SpiDma_RxErrorCode;

/* ========================================================================== */
/*                 Private Function Prototypes                                */
/* ========================================================================== */

static sint32 App_SpiDma_StartReceive(Spi_Hal_InstanceType *instancePtr, uint8 *bufferPtr, uint32 sizeInBytes);
static sint32 App_SpiDma_Transmit(Spi_Hal_InstanceType *instancePtr, const uint8 *bufferPtr, uint32 sizeInBytes);
static sint32 App_SpiDma_WaitReceive(void);

void App_SpiDma_ControllerIrqHandler(void);
void App_SpiDma_TargetIrqHandler(void);
void App_SpiDma_DmaIrqHandler(void);

/* ========================================================================== */
/*                 Main Function                                              */
/* ========================================================================== */

int main(void)
{
    sint32 apiStatus;
    uint32 idx;

    Device_Init();
    SYSCFG_DL_init();

    LOG_ASSERT(0U == SYSCFG_HAL_Init(), "SPI Init Fail");

    /* Configure Loopback */
    App_SpiDma_LoopbackInit();

    /* Fill TX buffer with an incrementing pattern */
    for (idx = 0U; idx < APP_SPI_DMA_BUFFER_SIZE_BYTES; idx++)
    {
        App_SpiDma_ControllerOutBuff[idx] = (uint8)(idx + 1U);
        App_SpiDma_TargetInBuff[idx]      = 0U;
    }

    /* Arm RX DMA first (non-blocking) so no bytes are missed */
    apiStatus = App_SpiDma_StartReceive(&SYSCFG_HAL_APP_SPI_TARGET_Instance, App_SpiDma_TargetInBuff,
                                        APP_SPI_DMA_BUFFER_SIZE_BYTES);
    LOG_ASSERT(APP_SPI_DMA_FNX_PASS == apiStatus, "SPI DMA Rx start fail\r\n");

    apiStatus = App_SpiDma_Transmit(&SYSCFG_HAL_APP_SPI_CONTROLLER_Instance, App_SpiDma_ControllerOutBuff,
                                    APP_SPI_DMA_BUFFER_SIZE_BYTES);
    LOG_ASSERT(APP_SPI_DMA_FNX_PASS == apiStatus, "SPI DMA Tx fail\r\n");

    apiStatus = App_SpiDma_WaitReceive();
    LOG_ASSERT(APP_SPI_DMA_FNX_PASS == apiStatus, "SPI DMA Rx wait fail\r\n");

    LOG_ASSERT(0 == memcmp(App_SpiDma_ControllerOutBuff, App_SpiDma_TargetInBuff, APP_SPI_DMA_BUFFER_SIZE_BYTES),
               "Mismatch in RX and TX data\r\n");

    Spi_Hal_DeInit(&SYSCFG_HAL_APP_SPI_CONTROLLER_Instance);
    Spi_Hal_DeInit(&SYSCFG_HAL_APP_SPI_TARGET_Instance);

    LOG("\r\n [SUMMARY] Example PASS !");

    return 0;
}

/* ========================================================================== */
/*                 Private Function Implementations                           */
/* ========================================================================== */

static sint32 App_SpiDma_StartReceive(Spi_Hal_InstanceType *instancePtr, uint8 *bufferPtr, uint32 sizeInBytes)
{
    sint32 retVal;
    sint32 status;

    App_SpiDma_RxComplete  = FALSE;
    App_SpiDma_RxErrorCode = 0;

    status = Spi_Hal_TransferDma(instancePtr, NULL_PTR, bufferPtr, sizeInBytes);

    if (SPI_HAL_ERROR_NONE == status)
    {
        retVal = APP_SPI_DMA_FNX_PASS;
    }
    else
    {
        retVal = APP_SPI_DMA_FNX_FAIL;
    }

    return retVal;
}

static sint32 App_SpiDma_Transmit(Spi_Hal_InstanceType *instancePtr, const uint8 *bufferPtr, uint32 sizeInBytes)
{
    sint32       retVal;
    sint32       status;
    sint32_least timeout;

    App_SpiDma_TxComplete  = FALSE;
    App_SpiDma_TxErrorCode = 0;

    status = Spi_Hal_TransferDma(instancePtr, (uint8 *)bufferPtr, NULL_PTR, sizeInBytes);

    if (SPI_HAL_ERROR_NONE == status)
    {
        timeout = APP_SPI_DMA_TIMEOUT_COUNT;
        while ((FALSE == App_SpiDma_TxComplete) && (0 == App_SpiDma_TxErrorCode) && (--timeout > 0))
        {
        }

        if ((TRUE == App_SpiDma_TxComplete) && (0 == App_SpiDma_TxErrorCode) && (timeout > 0))
        {
            retVal = APP_SPI_DMA_FNX_PASS;
        }
        else
        {
            retVal = APP_SPI_DMA_FNX_FAIL;
        }
    }
    else
    {
        retVal = APP_SPI_DMA_FNX_FAIL;
    }

    return retVal;
}

static sint32 App_SpiDma_WaitReceive(void)
{
    sint32       retVal;
    sint32_least timeout;

    timeout = APP_SPI_DMA_TIMEOUT_COUNT;
    while ((FALSE == App_SpiDma_RxComplete) && (0 == App_SpiDma_RxErrorCode) && (--timeout > 0))
    {
    }

    if ((TRUE == App_SpiDma_RxComplete) && (0 == App_SpiDma_RxErrorCode) && (timeout > 0))
    {
        retVal = APP_SPI_DMA_FNX_PASS;
    }
    else
    {
        retVal = APP_SPI_DMA_FNX_FAIL;
    }

    return retVal;
}

/* ========================================================================== */
/*                 Interrupt Handlers and Callbacks                           */
/* ========================================================================== */

void APP_DMA_INT_Handler(void)
{
    Spi_Hal_DmaInterruptHandler(&SYSCFG_HAL_APP_SPI_CONTROLLER_Instance);
    Spi_Hal_DmaInterruptHandler(&SYSCFG_HAL_APP_SPI_TARGET_Instance);
}

void Spi_Hal_TransferCompleteCallback(Spi_Hal_InstanceType *instancePtr, void *userArgsPtr)
{
    (void)userArgsPtr;

    if (instancePtr == &SYSCFG_HAL_APP_SPI_CONTROLLER_Instance)
    {
        App_SpiDma_TxComplete = TRUE;
    }
    else if (instancePtr == &SYSCFG_HAL_APP_SPI_TARGET_Instance)
    {
        App_SpiDma_RxComplete = TRUE;
    }
    else
    {
    }
}

void Spi_Hal_ErrorCallback(Spi_Hal_InstanceType *instancePtr, uint32 errorCodeMask, void *userArgsPtr)
{
    (void)userArgsPtr;

    if (instancePtr == &SYSCFG_HAL_APP_SPI_CONTROLLER_Instance)
    {
        App_SpiDma_TxErrorCode = (sint32)errorCodeMask;
        App_SpiDma_TxComplete  = TRUE;
    }
    else if (instancePtr == &SYSCFG_HAL_APP_SPI_TARGET_Instance)
    {
        App_SpiDma_RxErrorCode = (sint32)errorCodeMask;
        App_SpiDma_RxComplete  = TRUE;
    }
    else
    {
    }
}
