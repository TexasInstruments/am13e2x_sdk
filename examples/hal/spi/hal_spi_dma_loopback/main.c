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
#include "ti_sdk_dl_config.h"

#include "main.h"

/* ========================================================================== */
/*                 Private Definitions and Macros                             */
/* ========================================================================== */

#define APP_SPI_DMA_TIMEOUT_COUNT (1000000U)

/* ========================================================================== */
/*                 Private Variable Declarations                              */
/* ========================================================================== */

Spi_Hal_InstanceType App_SpiDma_ControllerHandle;
Spi_Hal_InstanceType App_SpiDma_TargetHandle;

static uint8 App_SpiDma_ControllerOutBuff[APP_SPI_DMA_BUFFER_SIZE_BYTES];
static uint8 App_SpiDma_TargetInBuff[APP_SPI_DMA_BUFFER_SIZE_BYTES];

volatile boolean App_SpiDma_TxComplete;
volatile boolean App_SpiDma_RxComplete;

static volatile sint32 App_SpiDma_TxErrorCode;
static volatile sint32 App_SpiDma_RxErrorCode;

/* ========================================================================== */
/*                 Private Function Prototypes                                */
/* ========================================================================== */

static sint32 App_SpiDma_Init(Spi_Hal_InstanceType *controllerInstancePtr, Spi_Hal_InstanceType *targetInstancePtr);
static sint32 App_SpiDma_DeInit(Spi_Hal_InstanceType *controllerInstancePtr, Spi_Hal_InstanceType *targetInstancePtr);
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

    apiStatus = App_SpiDma_Init(&App_SpiDma_ControllerHandle, &App_SpiDma_TargetHandle);
    LOG_ASSERT(APP_SPI_DMA_FNX_PASS == apiStatus, "SPI DMA Init fail\r\n");

    /* Fill TX buffer with an incrementing pattern */
    for (idx = 0U; idx < APP_SPI_DMA_BUFFER_SIZE_BYTES; idx++)
    {
        App_SpiDma_ControllerOutBuff[idx] = (uint8)(idx + 1U);
        App_SpiDma_TargetInBuff[idx]      = 0U;
    }

    /* Arm RX DMA first (non-blocking) so no bytes are missed */
    apiStatus =
        App_SpiDma_StartReceive(&App_SpiDma_TargetHandle, App_SpiDma_TargetInBuff, APP_SPI_DMA_BUFFER_SIZE_BYTES);
    LOG_ASSERT(APP_SPI_DMA_FNX_PASS == apiStatus, "SPI DMA Rx start fail\r\n");

    apiStatus =
        App_SpiDma_Transmit(&App_SpiDma_ControllerHandle, App_SpiDma_ControllerOutBuff, APP_SPI_DMA_BUFFER_SIZE_BYTES);
    LOG_ASSERT(APP_SPI_DMA_FNX_PASS == apiStatus, "SPI DMA Tx fail\r\n");

    apiStatus = App_SpiDma_WaitReceive();
    LOG_ASSERT(APP_SPI_DMA_FNX_PASS == apiStatus, "SPI DMA Rx wait fail\r\n");

    LOG_ASSERT(0 == memcmp(App_SpiDma_ControllerOutBuff, App_SpiDma_TargetInBuff, APP_SPI_DMA_BUFFER_SIZE_BYTES),
               "Mismatch in RX and TX data\r\n");

    apiStatus = App_SpiDma_DeInit(&App_SpiDma_ControllerHandle, &App_SpiDma_TargetHandle);
    LOG_ASSERT(APP_SPI_DMA_FNX_PASS == apiStatus, "SPI DMA DeInit fail\r\n");

    LOG("\r\n [SUMMARY] Example PASS !");

    return 0;
}

/* ========================================================================== */
/*                 Private Function Implementations                           */
/* ========================================================================== */

static sint32 App_SpiDma_Init(Spi_Hal_InstanceType *controllerInstancePtr, Spi_Hal_InstanceType *targetInstancePtr)
{
    sint32                 retVal;
    sint32                 status;
    Spi_Hal_InitParamsType controllerConfig;
    Spi_Hal_InitParamsType targetConfig;

    Spi_Hal_InitParamsSetDefault(&controllerConfig);
    controllerConfig.HwRegsPtr     = APP_SPI_DMA_CONTROLLER_INSTANCE;
    controllerConfig.Mode          = SPI_HAL_MODE_CONTROLLER;
    controllerConfig.DataWidth     = SPI_HAL_DATA_WIDTH_8;
    controllerConfig.TxDmaInstance = APP_SPI_DMA_DMA_INSTANCE;
    controllerConfig.TxDmaChannel  = APP_SPI_DMA_TX_DMA_CHANNEL;

    Spi_Hal_InitParamsSetDefault(&targetConfig);
    targetConfig.HwRegsPtr     = APP_SPI_DMA_TARGET_INSTANCE;
    targetConfig.Mode          = SPI_HAL_MODE_PERIPHERAL;
    targetConfig.DataWidth     = SPI_HAL_DATA_WIDTH_8;
    targetConfig.RxDmaInstance = APP_SPI_DMA_DMA_INSTANCE;
    targetConfig.RxDmaChannel  = APP_SPI_DMA_RX_DMA_CHANNEL;

    status = Spi_Hal_Init(controllerInstancePtr, &controllerConfig);
    if (SPI_HAL_ERROR_NONE != status)
    {
        retVal = APP_SPI_DMA_FNX_FAIL;
    }
    else
    {
        status = Spi_Hal_Init(targetInstancePtr, &targetConfig);
        if (SPI_HAL_ERROR_NONE != status)
        {
            retVal = APP_SPI_DMA_FNX_FAIL;
        }
        else
        {
            App_SpiDma_LoopbackInit();

            Arch_Interrupt_Disable(APP_SPI_DMA_DMA_IRQn);
            Arch_Interrupt_Clear(APP_SPI_DMA_DMA_IRQn);
            Arch_Interrupt_RegisterHandler(APP_SPI_DMA_DMA_IRQn, App_SpiDma_DmaIrqHandler);
            Arch_Interrupt_Enable(APP_SPI_DMA_DMA_IRQn);

            Arch_Interrupt_Disable(APP_SPI_DMA_CONTROLLER_IRQn);
            Arch_Interrupt_Clear(APP_SPI_DMA_CONTROLLER_IRQn);
            Arch_Interrupt_RegisterHandler(APP_SPI_DMA_CONTROLLER_IRQn, App_SpiDma_ControllerIrqHandler);
            Arch_Interrupt_Enable(APP_SPI_DMA_CONTROLLER_IRQn);

            Arch_Interrupt_Disable(APP_SPI_DMA_TARGET_IRQn);
            Arch_Interrupt_Clear(APP_SPI_DMA_TARGET_IRQn);
            Arch_Interrupt_RegisterHandler(APP_SPI_DMA_TARGET_IRQn, App_SpiDma_TargetIrqHandler);
            Arch_Interrupt_Enable(APP_SPI_DMA_TARGET_IRQn);

            retVal = APP_SPI_DMA_FNX_PASS;
        }
    }

    return retVal;
}

static sint32 App_SpiDma_DeInit(Spi_Hal_InstanceType *controllerInstancePtr, Spi_Hal_InstanceType *targetInstancePtr)
{
    sint32 retVal;
    sint32 status;

    Arch_Interrupt_Disable(APP_SPI_DMA_DMA_IRQn);
    Arch_Interrupt_Clear(APP_SPI_DMA_DMA_IRQn);

    Arch_Interrupt_Disable(APP_SPI_DMA_CONTROLLER_IRQn);
    Arch_Interrupt_Clear(APP_SPI_DMA_CONTROLLER_IRQn);

    Arch_Interrupt_Disable(APP_SPI_DMA_TARGET_IRQn);
    Arch_Interrupt_Clear(APP_SPI_DMA_TARGET_IRQn);

    App_SpiDma_LoopbackDeInit();

    /* Ensure DMA channels are disabled before resetting SPI registers */
    (void)Spi_Hal_TransferAbortDma(controllerInstancePtr);
    (void)Spi_Hal_TransferAbortDma(targetInstancePtr);

    status  = Spi_Hal_DeInit(controllerInstancePtr);
    status |= Spi_Hal_DeInit(targetInstancePtr);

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

void App_SpiDma_ControllerIrqHandler(void)
{
    Spi_Hal_InterruptHandler(&App_SpiDma_ControllerHandle);
}

void App_SpiDma_TargetIrqHandler(void)
{
    Spi_Hal_InterruptHandler(&App_SpiDma_TargetHandle);
}

void App_SpiDma_DmaIrqHandler(void)
{
    Spi_Hal_DmaInterruptHandler(&App_SpiDma_ControllerHandle);
    Spi_Hal_DmaInterruptHandler(&App_SpiDma_TargetHandle);
}

void Spi_Hal_TransferCompleteCallback(Spi_Hal_InstanceType *instancePtr, void *userArgsPtr)
{
    (void)userArgsPtr;

    if (instancePtr == &App_SpiDma_ControllerHandle)
    {
        App_SpiDma_TxComplete = TRUE;
    }
    else if (instancePtr == &App_SpiDma_TargetHandle)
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

    if (instancePtr == &App_SpiDma_ControllerHandle)
    {
        App_SpiDma_TxErrorCode = (sint32)errorCodeMask;
        App_SpiDma_TxComplete  = TRUE;
    }
    else if (instancePtr == &App_SpiDma_TargetHandle)
    {
        App_SpiDma_RxErrorCode = (sint32)errorCodeMask;
        App_SpiDma_RxComplete  = TRUE;
    }
    else
    {
    }
}
