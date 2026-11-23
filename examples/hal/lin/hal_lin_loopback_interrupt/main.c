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
#include "arch_counter.h"
#include "arch_cpu_cfg.h"
#include "device.h"
#include "log.h"
#include "ti_sdk_sysconfig.h"
#include <string.h>

/* ========================================================================== */
/*                 Private Definitions and Macros                             */
/* ========================================================================== */

#define APP_LIN_PAYLOAD_LENGTH_BYTES (8U)
#define APP_LIN_WRITE_FRAME_ID       (0x12U)
#define APP_LIN_READ_FRAME_ID        (0x13U)
#define APP_LIN_TIMEOUT_MS           (100U)
#define APP_LIN_API_FAILURE          (1)

/* ========================================================================== */
/*                 Private Typedefs                                           */
/* ========================================================================== */

typedef struct
{
    uint8            ControllerTx[APP_LIN_PAYLOAD_LENGTH_BYTES];
    uint8            ControllerRx[APP_LIN_PAYLOAD_LENGTH_BYTES];
    uint8            TargetTx[APP_LIN_PAYLOAD_LENGTH_BYTES];
    uint8            TargetRx[APP_LIN_PAYLOAD_LENGTH_BYTES];
    volatile boolean ControllerDone;
    volatile boolean TargetDone;
    volatile uint32  ErrorMask;
} App_Lin_ContextType;

/* ========================================================================== */
/*                 Private Variable Declarations                              */
/* ========================================================================== */

static App_Lin_ContextType App_Lin_Context;

/* ========================================================================== */
/*                 Private Function Prototypes                                */
/* ========================================================================== */

static sint32 App_Lin_Transfer(boolean transmit);
static void App_Lin_RecordCompletion(Lin_Hal_InstanceType* instancePtr, const Lin_Hal_TransactionStatusType* statusPtr);

/* ========================================================================== */
/*                 Main Function                                              */
/* ========================================================================== */

int main(void)
{
    sint32 status;
    int    result = APP_LIN_API_FAILURE;

    Device_Init();
    /* Clock, pinmux, interrupts and both LIN HAL instances are configured from example.syscfg. */
    status = SYSCFG_Init();
    /* Lin_Hal uses ARCH_CPU_CFG_FREQ_HZ to compute BREAK field timing via the DWT
     * cycle counter. This assert catches a misconfiguration where the SysConfig
     * CPU clock (CPUCLK_FREQ_HZ) differs from the value the HAL was compiled with,
     * which would produce incorrect LIN bit timing and break detection failures. */
    LOG_ASSERT(CPUCLK_FREQ_HZ == ARCH_CPU_CFG_FREQ_HZ, "LIN CPU timing configuration mismatch");
    Arch_Counter_Init();
    for (uint32 index = 0U; index < APP_LIN_PAYLOAD_LENGTH_BYTES; index++)
    {
        App_Lin_Context.ControllerTx[index] = (uint8)(index + 1U);
        App_Lin_Context.TargetTx[index]     = (uint8)(index + 0x20U);
    }
    if (status == LIN_HAL_ERROR_NONE)
    {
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
    /* SYSCFG_HAL_Init stops at the first failing instance, so only de-initialize instances that came up. */
    if (SYSCFG_HAL_LinTarget_Instance.CurrentState != LIN_HAL_STATE_UNCONFIGURED)
    {
        const sint32 deinitStatus = Lin_Hal_DeInit(&SYSCFG_HAL_LinTarget_Instance);
        if (deinitStatus != LIN_HAL_ERROR_NONE)
        {
            result = APP_LIN_API_FAILURE;
        }
    }
    if (SYSCFG_HAL_LinController_Instance.CurrentState != LIN_HAL_STATE_UNCONFIGURED)
    {
        const sint32 deinitStatus = Lin_Hal_DeInit(&SYSCFG_HAL_LinController_Instance);
        if (deinitStatus != LIN_HAL_ERROR_NONE)
        {
            result = APP_LIN_API_FAILURE;
        }
    }
    if (result == 0)
    {
        DL_GPIO_clearPins(GPIO_GRP_0_PORT, GPIO_GRP_0_PASS_LED_PIN);
        LOG("\r\n [SUMMARY] Example PASS !\r\n");
    }
    else
    {
        DL_GPIO_clearPins(GPIO_GRP_1_PORT, GPIO_GRP_1_FAIL_LED_PIN);
        LOG("\r\n [SUMMARY] Example FAIL !\r\n");
    }
    return result;
}

/* ========================================================================== */
/*                 Private Function Implementations                           */
/* ========================================================================== */

void APP_LIN_TARGET_INT_Handler(void)
{
    Lin_Hal_InterruptHandler(&SYSCFG_HAL_LinTarget_Instance);
}

void APP_LIN_CONTROLLER_INT_Handler(void)
{
    Lin_Hal_InterruptHandler(&SYSCFG_HAL_LinController_Instance);
}

void Lin_Hal_TargetHeaderReceivedCallback(Lin_Hal_InstanceType* instancePtr, Lin_Hal_TransferParamsType* paramsPtr,
                                          void* userArgsPtr)
{
    (void)userArgsPtr;
    if (instancePtr == &SYSCFG_HAL_LinTarget_Instance)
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

static void App_Lin_RecordCompletion(Lin_Hal_InstanceType* instancePtr, const Lin_Hal_TransactionStatusType* statusPtr)
{
    if (instancePtr == &SYSCFG_HAL_LinTarget_Instance)
    {
        App_Lin_Context.ErrorMask  |= statusPtr->ErrorCodeMask;
        App_Lin_Context.TargetDone  = statusPtr->IsTransferComplete;
    }
    else if (instancePtr == &SYSCFG_HAL_LinController_Instance)
    {
        App_Lin_Context.ErrorMask      |= statusPtr->ErrorCodeMask;
        App_Lin_Context.ControllerDone  = statusPtr->IsTransferComplete;
    }
    else
    {
        /* Ignore completions from instances this example does not own. */
    }
}

void Lin_Hal_TxCompleteCallback(Lin_Hal_InstanceType* instancePtr, Lin_Hal_TransactionStatusType* statusPtr,
                                void* userArgsPtr)
{
    (void)userArgsPtr;
    App_Lin_RecordCompletion(instancePtr, statusPtr);
}

void Lin_Hal_RxCompleteCallback(Lin_Hal_InstanceType* instancePtr, Lin_Hal_TransactionStatusType* statusPtr,
                                void* userArgsPtr)
{
    (void)userArgsPtr;
    App_Lin_RecordCompletion(instancePtr, statusPtr);
}

void Lin_Hal_ErrorCallback(Lin_Hal_InstanceType* instancePtr, uint32 errorCodeMask, void* userArgsPtr)
{
    (void)userArgsPtr;
    if ((instancePtr == &SYSCFG_HAL_LinController_Instance) || (instancePtr == &SYSCFG_HAL_LinTarget_Instance))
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
        status                    = Lin_Hal_ControllerTransferInterrupt(&SYSCFG_HAL_LinController_Instance, &params);
    }
    startCycles = Arch_Counter_Read32();
    while ((status == LIN_HAL_ERROR_NONE) && (App_Lin_Context.ErrorMask == 0U) &&
           ((App_Lin_Context.ControllerDone == FALSE) || (App_Lin_Context.TargetDone == FALSE)))
    {
        if (Arch_Counter_CalcDiff32(startCycles, Arch_Counter_Read32()) >= timeoutCycles)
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
