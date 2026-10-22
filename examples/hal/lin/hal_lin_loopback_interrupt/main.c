/*
 *  Copyright (C) 2026 Texas Instruments Incorporated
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

#include "Lin_Hal.h"
#include "app_cfg.h"
#include "arch_cpu_cfg.h"
#include "arch_interrupt.h"
#include "device.h"
#include "log.h"
#include <string.h>

#define APP_LIN_PAYLOAD_LENGTH_BYTES (8U)
#define APP_LIN_WRITE_FRAME_ID       (0x12U)
#define APP_LIN_READ_FRAME_ID        (0x13U)
#define APP_LIN_TIMEOUT_MS           (100U)
#define APP_LIN_API_FAILURE          (1)

typedef struct
{
    Lin_Hal_InstanceType Controller;
    Lin_Hal_InstanceType Target;
    uint8                ControllerTx[APP_LIN_PAYLOAD_LENGTH_BYTES];
    uint8                ControllerRx[APP_LIN_PAYLOAD_LENGTH_BYTES];
    uint8                TargetTx[APP_LIN_PAYLOAD_LENGTH_BYTES];
    uint8                TargetRx[APP_LIN_PAYLOAD_LENGTH_BYTES];
    volatile boolean     ControllerDone;
    volatile boolean     TargetDone;
    volatile uint32      ErrorMask;
} App_Lin_ContextType;

static App_Lin_ContextType App_Lin_Context;

void App_Lin_TargetIRQHandler(void)
{
    Lin_Hal_InterruptHandler(&App_Lin_Context.Target);
}

void App_Lin_ControllerIRQHandler(void)
{
    Lin_Hal_InterruptHandler(&App_Lin_Context.Controller);
}

void Lin_Hal_TargetHeaderReceivedCallback(Lin_Hal_InstanceType* instancePtr, Lin_Hal_TransferParamsType* paramsPtr,
                                          void* userArgsPtr)
{
    if ((instancePtr == &App_Lin_Context.Target) && (userArgsPtr == &App_Lin_Context))
    {
        paramsPtr->DataLenBytes       = APP_LIN_PAYLOAD_LENGTH_BYTES;
        paramsPtr->ContinueProcessing = TRUE;
        if (paramsPtr->FrameId == APP_LIN_WRITE_FRAME_ID)
        {
            paramsPtr->EnableTransmit = FALSE;
            paramsPtr->DataBufferPtr  = App_Lin_Context.TargetRx;
        }
        else if (paramsPtr->FrameId == APP_LIN_READ_FRAME_ID)
        {
            paramsPtr->EnableTransmit = TRUE;
            paramsPtr->DataBufferPtr  = App_Lin_Context.TargetTx;
        }
        else
        {
            /* Reject frames outside this example's two-entry schedule. */
            paramsPtr->ContinueProcessing = FALSE;
        }
    }
}

static void App_Lin_RecordCompletion(Lin_Hal_InstanceType* instancePtr, const Lin_Hal_TransactionStatusType* statusPtr,
                                     void* userArgsPtr)
{
    if (userArgsPtr == &App_Lin_Context)
    {
        App_Lin_Context.ErrorMask |= statusPtr->ErrorCodeMask;
        if (instancePtr == &App_Lin_Context.Target)
        {
            App_Lin_Context.TargetDone = statusPtr->IsTransferComplete;
        }
        else if (instancePtr == &App_Lin_Context.Controller)
        {
            App_Lin_Context.ControllerDone = statusPtr->IsTransferComplete;
        }
    }
}

void Lin_Hal_TxCompleteCallback(Lin_Hal_InstanceType* instancePtr, Lin_Hal_TransactionStatusType* statusPtr,
                                void* userArgsPtr)
{
    App_Lin_RecordCompletion(instancePtr, statusPtr, userArgsPtr);
}

void Lin_Hal_RxCompleteCallback(Lin_Hal_InstanceType* instancePtr, Lin_Hal_TransactionStatusType* statusPtr,
                                void* userArgsPtr)
{
    App_Lin_RecordCompletion(instancePtr, statusPtr, userArgsPtr);
}

void Lin_Hal_ErrorCallback(Lin_Hal_InstanceType* instancePtr, uint32 errorCodeMask, void* userArgsPtr)
{
    if ((userArgsPtr == &App_Lin_Context) &&
        ((instancePtr == &App_Lin_Context.Controller) || (instancePtr == &App_Lin_Context.Target)))
    {
        App_Lin_Context.ErrorMask |= errorCodeMask;
    }
}

static sint32 App_Lin_Transfer(boolean transmit)
{
    Lin_Hal_TransferParamsType params;
    sint32                     status        = Lin_Hal_TransferParamsSetDefault(&params);
    const uint32               timeoutCycles = (ARCH_CPU_CFG_FREQ_HZ / 1000U) * APP_LIN_TIMEOUT_MS;
    uint32                     startCycles;

    App_Lin_Context.ControllerDone = FALSE;
    App_Lin_Context.TargetDone     = FALSE;
    App_Lin_Context.ErrorMask      = 0U;
    if (status == LIN_HAL_ERROR_NONE)
    {
        params.EnableTransmit     = transmit;
        params.DataLenBytes       = APP_LIN_PAYLOAD_LENGTH_BYTES;
        params.FrameId            = (transmit == TRUE) ? APP_LIN_WRITE_FRAME_ID : APP_LIN_READ_FRAME_ID;
        params.DataBufferPtr      = (transmit == TRUE) ? App_Lin_Context.ControllerTx : App_Lin_Context.ControllerRx;
        params.ContinueProcessing = FALSE;
        status                    = Lin_Hal_ControllerTransferInterrupt(&App_Lin_Context.Controller, &params);
    }
    startCycles = DWT->CYCCNT;
    while ((status == LIN_HAL_ERROR_NONE) && (App_Lin_Context.ErrorMask == 0U) &&
           ((App_Lin_Context.ControllerDone == FALSE) || (App_Lin_Context.TargetDone == FALSE)))
    {
        if ((DWT->CYCCNT - startCycles) >= timeoutCycles)
        {
            status = APP_LIN_API_FAILURE;
        }
    }
    if (App_Lin_Context.ErrorMask != 0U)
    {
        status = APP_LIN_API_FAILURE;
    }
    return status;
}

int main(void)
{
    Lin_Hal_InitParamsType params;
    sint32                 status;
    boolean                controllerInitialized = FALSE;
    boolean                targetInitialized     = FALSE;
    int                    result                = APP_LIN_API_FAILURE;

    Device_Init();
    App_Lin_BoardInit();
    /* HAL BREAK and this application's timeout calculation use the same CPU
     * clock. */
    LOG_ASSERT(APP_LIN_CPU_CLOCK_HZ == ARCH_CPU_CFG_FREQ_HZ, "LIN CPU timing configuration mismatch");
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    DWT->CTRL        |= DWT_CTRL_CYCCNTENA_Msk;
    for (uint32 index = 0U; index < APP_LIN_PAYLOAD_LENGTH_BYTES; index++)
    {
        App_Lin_Context.ControllerTx[index] = (uint8)(index + 1U);
        App_Lin_Context.TargetTx[index]     = (uint8)(index + 0x20U);
    }
    status = Lin_Hal_InitParamsSetDefault(&params);
    if (status == LIN_HAL_ERROR_NONE)
    {
        params.BaudRateBps    = APP_LIN_BAUD_RATE_BPS;
        params.HwRegsPtr      = APP_LIN_CONTROLLER_INST;
        params.InputClockHz   = APP_LIN_CONTROLLER_INST_FREQUENCY;
        params.UserArgsPtr    = &App_Lin_Context;
        status                = Lin_Hal_Init(&App_Lin_Context.Controller, &params);
        controllerInitialized = (status == LIN_HAL_ERROR_NONE) ? TRUE : FALSE;
    }
    if (status == LIN_HAL_ERROR_NONE)
    {
        params.HwRegsPtr     = APP_LIN_TARGET_INST;
        params.InputClockHz  = APP_LIN_TARGET_INST_FREQUENCY;
        params.OperatingMode = LIN_HAL_MODE_TARGET;
        status               = Lin_Hal_Init(&App_Lin_Context.Target, &params);
        targetInitialized    = (status == LIN_HAL_ERROR_NONE) ? TRUE : FALSE;
    }
    if (status == LIN_HAL_ERROR_NONE)
    {
        Arch_Interrupt_Disable(APP_LIN_TARGET_IRQ);
        Arch_Interrupt_Clear(APP_LIN_TARGET_IRQ);
        Arch_Interrupt_Enable(APP_LIN_TARGET_IRQ);
        Arch_Interrupt_Disable(APP_LIN_CONTROLLER_IRQ);
        Arch_Interrupt_Clear(APP_LIN_CONTROLLER_IRQ);
        Arch_Interrupt_Enable(APP_LIN_CONTROLLER_IRQ);
        status = App_Lin_Transfer(TRUE);
        if ((status == LIN_HAL_ERROR_NONE) &&
            (memcmp(App_Lin_Context.ControllerTx, App_Lin_Context.TargetRx, APP_LIN_PAYLOAD_LENGTH_BYTES) != 0))
        {
            status = APP_LIN_API_FAILURE;
        }
        if (status == LIN_HAL_ERROR_NONE)
        {
            Log_Msg("LIN controller write verified\n");
            status = App_Lin_Transfer(FALSE);
        }
        if ((status == LIN_HAL_ERROR_NONE) &&
            (memcmp(App_Lin_Context.TargetTx, App_Lin_Context.ControllerRx, APP_LIN_PAYLOAD_LENGTH_BYTES) != 0))
        {
            status = APP_LIN_API_FAILURE;
        }
        if (status == LIN_HAL_ERROR_NONE)
        {
            Log_Msg("LIN target response verified\n");
            result = 0;
        }
    }
    Arch_Interrupt_Disable(APP_LIN_TARGET_IRQ);
    Arch_Interrupt_Clear(APP_LIN_TARGET_IRQ);
    Arch_Interrupt_Disable(APP_LIN_CONTROLLER_IRQ);
    Arch_Interrupt_Clear(APP_LIN_CONTROLLER_IRQ);
    if (targetInitialized == TRUE)
    {
        const sint32 deinitStatus = Lin_Hal_DeInit(&App_Lin_Context.Target);
        if (deinitStatus != LIN_HAL_ERROR_NONE)
        {
            result = APP_LIN_API_FAILURE;
        }
    }
    if (controllerInitialized == TRUE)
    {
        const sint32 deinitStatus = Lin_Hal_DeInit(&App_Lin_Context.Controller);
        if (deinitStatus != LIN_HAL_ERROR_NONE)
        {
            result = APP_LIN_API_FAILURE;
        }
    }
    if (result == 0)
    {
        LOG("\r\n [SUMMARY] Example PASS !\r\n");
    }
    else
    {
        LOG("\r\n [SUMMARY] Example FAIL !\r\n");
    }
    return result;
}
