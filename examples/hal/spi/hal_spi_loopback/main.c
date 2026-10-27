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
   This example shows a basic usage of SPI.
   SPI transmission has been done using polling mode
   and SPI receive has been done using interrupt
   mode. Functions here are made such that they
   can be copy-paste into the user application.
*/

/* STD includes */
#include <string.h>

/* SDK includes */
#include "device.h"
#include "arch_interrupt.h"
#include "Spi_Hal.h"
#include "log.h"

/* Device specific configuration */
#include "app_cfg.h"

/* Syscfg includes */
#include "ti_sdk_dl_config.h"

/* ========================================================================== */
/*                 Private Definitions and Macros                             */
/* ========================================================================== */

#define APP_API_STATUS_OK       (0U)
#define APP_API_STATUS_FAIL     (1U)
#define APP_BUFF_MAX_SIZE_BYTES (256U)
#define APP_TIMEOUT_COUNT       (1000000U)

/* ========================================================================== */
/*                 Private Variable Declarations                              */
/* ========================================================================== */

Spi_Hal_InstanceType App_Spi_ControllerHandle;
Spi_Hal_InstanceType App_Spi_TargetHandle;
volatile bool        App_Spi_TargetComplete;
volatile sint32      App_Spi_TargetError;
uint8_t              App_Spi_ControllerOutBuff[APP_BUFF_MAX_SIZE_BYTES];
uint8_t              App_Spi_ControllerInBuff[APP_BUFF_MAX_SIZE_BYTES];
uint8_t              App_Spi_TargetOutBuff[APP_BUFF_MAX_SIZE_BYTES];
uint8_t              App_Spi_TargetInBuff[APP_BUFF_MAX_SIZE_BYTES];

/* ========================================================================== */
/*                 Private Function Prototypes                                */
/* ========================================================================== */

static sint32 App_Spi_Init(Spi_Hal_InstanceType *controllerInstancePtr, Spi_Hal_InstanceType *targetInstancePtr);
static sint32 App_Spi_DeInit(Spi_Hal_InstanceType *controllerInstancePtr, Spi_Hal_InstanceType *targetInstancePtr);
static sint32 App_Spi_SendBuffer(Spi_Hal_InstanceType *instancePtr, uint16_t *outBufferPtr, uint16_t *inBufferPtr,
                                 uint16 sizeBytes);
static sint32 App_Spi_ReceiveBufferStart(Spi_Hal_InstanceType *instancePtr, uint16_t *outBufferPtr,
                                         uint16_t *inBufferPtr, uint16 sizeBytes);
static sint32 App_Spi_ReceiveBufferWait();

/* ========================================================================== */
/*                 Main Function                                              */
/* ========================================================================== */

int main(void)
{
    sint32 apiStatus;

    Device_Init();

    /*Initialize SYSCTL and Flash*/

    SYSCFG_DL_init();

    bool overallPass = false;

    do
    {
        for (uint16_t i = 0; i < APP_BUFF_MAX_SIZE_BYTES; i++)
        {
            App_Spi_ControllerOutBuff[i] = (uint8_t)i;  // Test pattern
        }

        apiStatus = App_Spi_Init(&App_Spi_ControllerHandle, &App_Spi_TargetHandle);
        if (APP_API_STATUS_OK != apiStatus)
        {
            LOG("Failed to init\r\n");
            break;
        }

        apiStatus = App_Spi_ReceiveBufferStart(&App_Spi_TargetHandle, (uint16_t *)App_Spi_TargetOutBuff,
                                               (uint16_t *)App_Spi_TargetInBuff, APP_BUFF_MAX_SIZE_BYTES / 2);
        if (APP_API_STATUS_OK != apiStatus)
        {
            LOG("Failed start target receive\r\n");
            break;
        }

        apiStatus = App_Spi_SendBuffer(&App_Spi_ControllerHandle, (uint16_t *)App_Spi_ControllerOutBuff,
                                       (uint16_t *)App_Spi_ControllerInBuff, APP_BUFF_MAX_SIZE_BYTES / 2);
        if (APP_API_STATUS_OK != apiStatus)
        {
            LOG("Failed send buffer\r\n");
            break;
        }

        apiStatus = App_Spi_ReceiveBufferWait();
        if (APP_API_STATUS_OK != apiStatus)
        {
            LOG("Failed wait\r\n");
            break;
        }

        apiStatus = App_Spi_DeInit(&App_Spi_ControllerHandle, &App_Spi_TargetHandle);
        if (APP_API_STATUS_OK != apiStatus)
        {
            LOG("Failed deinit\r\n");
            break;
        }

        if (memcmp(App_Spi_ControllerOutBuff, App_Spi_TargetInBuff, APP_BUFF_MAX_SIZE_BYTES) != 0)
        {
            LOG("Data mismatch\r\n");
            break;
        }

        overallPass = true;
    } while (0);

    if (overallPass)
    {
        LOG("[SUMMARY] Example PASS !\r\n");
    }
    else
    {
        LOG("[SUMMARY] Example FAIL !\r\n");
    }

    return 0;
}

/* ========================================================================== */
/*                 Private Function Implementations                           */
/* ========================================================================== */

static sint32 App_Spi_Init(Spi_Hal_InstanceType *controllerInstancePtr, Spi_Hal_InstanceType *targetInstancePtr)
{
    /*
        controller will send data in polling mode
        and target will receive the data in interrupt mode
    */
    sint32                 retVal;
    sint32                 status;
    Spi_Hal_InitParamsType controllerConfig;
    Spi_Hal_InitParamsType targetConfig;

    retVal = APP_API_STATUS_OK;
    /* controller settings */
    Spi_Hal_InitParamsSetDefault(&controllerConfig);
    controllerConfig.HwRegsPtr = APP_SPI_CONTROLLER_INSTANCE;
    controllerConfig.Mode      = SPI_HAL_MODE_CONTROLLER;

    /* target settings */
    Spi_Hal_InitParamsSetDefault(&targetConfig);
    targetConfig.HwRegsPtr = APP_SPI_TARGET_INSTANCE;
    targetConfig.Mode      = SPI_HAL_MODE_PERIPHERAL;

    status = Spi_Hal_Init(controllerInstancePtr, &controllerConfig);
    if (SPI_HAL_ERROR_NONE != status)
    {
        retVal = APP_API_STATUS_FAIL;
    }
    else
    {
        status = Spi_Hal_Init(targetInstancePtr, &targetConfig);
        if (SPI_HAL_ERROR_NONE != status)
        {
            retVal = APP_API_STATUS_FAIL;
        }
        else
        {
            App_Spi_ExternalLoopbackInit();

            Arch_Interrupt_Disable(APP_SPI_TARGET_IRQ);
            Arch_Interrupt_Clear(APP_SPI_TARGET_IRQ);
            Arch_Interrupt_Enable(APP_SPI_TARGET_IRQ);

            retVal = APP_API_STATUS_OK;
        }
    }
    return retVal;
}

static sint32 App_Spi_DeInit(Spi_Hal_InstanceType *controllerInstancePtr, Spi_Hal_InstanceType *targetInstancePtr)
{
    sint32 retVal;

    Arch_Interrupt_Disable(APP_SPI_TARGET_IRQ);
    Arch_Interrupt_Clear(APP_SPI_TARGET_IRQ);
    App_Spi_ExternalLoopbackDeInit();

    Spi_Hal_DeInit(controllerInstancePtr);
    Spi_Hal_DeInit(targetInstancePtr);

    retVal = APP_API_STATUS_OK;

    return retVal;
}

static sint32 App_Spi_SendBuffer(Spi_Hal_InstanceType *instancePtr, uint16_t *outBufferPtr, uint16_t *inBufferPtr,
                                 uint16 sizeBytes)
{
    Spi_Hal_TransferStatusType txfStatus;
    uint32_least               timeout;
    sint32                     status;
    sint32                     retVal;

    timeout = APP_TIMEOUT_COUNT;
    status  = Spi_Hal_TransferPolling(instancePtr, outBufferPtr, inBufferPtr, sizeBytes);
    if (SPI_HAL_ERROR_NONE == status)
    {
        do
        {
            status = Spi_Hal_TransferContinuePolling(instancePtr, &txfStatus);
        } while ((SPI_HAL_ERROR_NONE == status) && (txfStatus.IsTransferComplete == false) &&
                 (txfStatus.ErrorCodeMask == 0) && (--timeout > 0));
        if ((SPI_HAL_ERROR_NONE == status) && (txfStatus.IsTransferComplete == true) &&
            (txfStatus.ErrorCodeMask == 0) && (timeout > 0))
        {
            retVal = APP_API_STATUS_OK;
        }
        else
        {
            retVal = APP_API_STATUS_FAIL;
        }
    }
    else
    {
        retVal = APP_API_STATUS_FAIL;
    }

    return retVal;
}

static sint32 App_Spi_ReceiveBufferStart(Spi_Hal_InstanceType *instancePtr, uint16_t *outBufferPtr,
                                         uint16_t *inBufferPtr, uint16 sizeBytes)
{
    sint32 retVal;
    sint32 apiStatus;

    App_Spi_TargetComplete = false;
    App_Spi_TargetError    = 0;
    apiStatus              = Spi_Hal_TransferInterrupt(instancePtr, outBufferPtr, inBufferPtr, sizeBytes);
    if (SPI_HAL_ERROR_NONE == apiStatus)
    {
        retVal = APP_API_STATUS_OK;
    }
    else
    {
        retVal = APP_API_STATUS_FAIL;
    }

    return retVal;
}

static sint32 App_Spi_ReceiveBufferWait()
{
    sint32       retVal;
    sint32_least timeout;

    timeout = APP_TIMEOUT_COUNT;

    while (--timeout > 0)
    {
        if ((true == App_Spi_TargetComplete) || (0x0 != App_Spi_TargetError))
        {
            break;
        }
    }

    if ((true == App_Spi_TargetComplete) && (0x0 == App_Spi_TargetError) && (timeout > 0))
    {
        retVal = APP_API_STATUS_OK;
    }
    else
    {
        retVal = APP_API_STATUS_FAIL;
    }

    return retVal;
}

/* ========================================================================== */
/*                 Interrupt Handlers and Callbacks                           */
/* ========================================================================== */

void App_Spi_TargetIRQHandler(void)
{
    Spi_Hal_InterruptHandler(&App_Spi_TargetHandle);
}

void Spi_Hal_TransferCompleteCallback(Spi_Hal_InstanceType *instancePtr, void *userArgsPtr)
{
    (void)userArgsPtr;

    if (instancePtr == &App_Spi_TargetHandle)
    {
        App_Spi_TargetComplete = true;
        App_Spi_TargetError    = 0x0;
    }
    else
    {
        App_Spi_TargetError = -1;
    }
}

void Spi_Hal_ErrorCallback(Spi_Hal_InstanceType *instancePtr, uint32 errorCodeMask, void *userArgsPtr)
{
    (void)userArgsPtr;

    if (instancePtr == &App_Spi_TargetHandle)
    {
        App_Spi_TargetError = errorCodeMask;
    }
    else
    {
        App_Spi_TargetError = -1;
    }
}
