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

/* SDK includes */
#include "I2c_Hal.h"
#include "log.h"
#include "device.h"
#include "arch_interrupt.h"
#include <string.h>

/* Device specific configuration */
#include "app_cfg.h"

/* Syscfg includes */
#include "ti_sdk_sysconfig.h"

/* ========================================================================== */
/*                 Private Definitions and Macros                             */
/* ========================================================================== */

#define APP_I2C_BUFFER_SIZE_BYTES     (20U)
#define APP_I2C_TIMEOUT_COUNT         (0x10000U)
#define APP_I2C_MODULO_BASE           (256U)
#define APP_I2C_HW_BUSY_TIMEOUT_COUNT (10000U)

#define APP_I2C_CIPHER_MODE_COMPARISON_TRUE  (1U)
#define APP_I2C_CIPHER_MODE_COMPARISON_FALSE (0U)

#define APP_I2C_SHIFT_DATA(dataPtr, index, baseValue) ((((dataPtr[index]) + (index)) % (baseValue)))

/* ========================================================================== */
/*                 Private Variable Declarations                              */
/* ========================================================================== */

static uint8 App_I2c_ControllerTxBuffer[APP_I2C_BUFFER_SIZE_BYTES];
static uint8 App_I2c_ControllerRxBuffer[APP_I2C_BUFFER_SIZE_BYTES];
static uint8 App_I2c_TargetRxBuffer[APP_I2C_BUFFER_SIZE_BYTES];
static uint8 App_I2c_TargetTxBuffer[APP_I2C_BUFFER_SIZE_BYTES];

static volatile boolean App_I2c_ControllerTransferDone;
static volatile boolean App_I2c_TargetTransferDone;
static volatile boolean App_I2c_ControllerTransferError;
static volatile boolean App_I2c_TargetTransferError;

/* ========================================================================== */
/*                 Private Function Prototypes                                */
/* ========================================================================== */

static void    App_I2c_InitializeBuffers(uint8 *txBufferPtr, uint8 *rxBufferPtr);
static void    App_I2c_CipherShiftData(uint8 *dataPtr, uint32 sizeBytes);
static sint32  App_I2c_WaitForTransferCompletion(uint32 timeoutCount);
static boolean App_I2c_VerifyTransferData(uint8 *txBufferPtr, uint8 *rxBufferPtr, uint32 sizeBytes,
                                          boolean isCipherMode);

static void App_I2c_ExampleInitialization(void);

/* ========================================================================== */
/*                 Main Function                                              */
/* ========================================================================== */

int main(void)
{
    I2c_Hal_ControllerTransactionType controllerRxConfig;
    I2c_Hal_ControllerTransactionType controllerTxConfig;
    I2c_Hal_TargetTransactionType     targetRxConfig;
    I2c_Hal_TargetTransactionType     targetTxConfig;

    sint32  status          = I2C_HAL_ERROR_NONE;
    boolean transferSuccess = FALSE;
    int     returnStatus    = 0;

    Device_Init();

    /*Initialize SYSCTL and Flash*/

    SYSCFG_Init();

    Arch_Interrupt_Disable(APP_I2C_CONTROLLER_IRQ);
    Arch_Interrupt_Clear(APP_I2C_CONTROLLER_IRQ);
    Arch_Interrupt_Enable(APP_I2C_CONTROLLER_IRQ);

    Arch_Interrupt_Disable(APP_I2C_TARGET_IRQ);
    Arch_Interrupt_Clear(APP_I2C_TARGET_IRQ);
    Arch_Interrupt_Enable(APP_I2C_TARGET_IRQ);

    App_I2c_ExampleInitialization();

    /*
     * PART 1: Controller writes data to Target
     */

    App_I2c_ControllerTransferDone  = FALSE;
    App_I2c_TargetTransferDone      = FALSE;
    App_I2c_ControllerTransferError = FALSE;
    App_I2c_TargetTransferError     = FALSE;

    targetRxConfig.BufferPtr       = App_I2c_TargetRxBuffer;
    targetRxConfig.SizeInBytes     = APP_I2C_BUFFER_SIZE_BYTES;
    targetRxConfig.TransferOptions = I2C_HAL_TARGET_TRANSFER_OPTION_RX;

    status = I2c_Hal_TargetTransferStart(APP_I2C_TARGET_INSTANCE, &targetRxConfig);
    LOG_ASSERT(status == I2C_HAL_ERROR_NONE, "I2C Target Transfer Start Failed");

    /* Setup controller transmitter */
    controllerTxConfig.BufferPtr      = App_I2c_ControllerTxBuffer;
    controllerTxConfig.SizeInBytes    = APP_I2C_BUFFER_SIZE_BYTES;
    controllerTxConfig.TargetAddress  = APP_I2C_TARGET_ADDRESS;
    controllerTxConfig.AddressingMode = I2C_HAL_ADDRESSING_MODE_7BIT;
    controllerTxConfig.TransferOptions =
        I2C_HAL_TRANSFER_OPTION_WRITE | I2C_HAL_TRANSFER_OPTION_START_ENABLE; /* No STOP to maintain bus control */

    status = I2c_Hal_ControllerTransferInterrupt(APP_I2C_CONTROLLER_INSTANCE, &controllerTxConfig);
    LOG_ASSERT(status == I2C_HAL_ERROR_NONE, "I2C Controller Transfer Interrupt Failed");

    /* Wait for transfer to complete */
    status = App_I2c_WaitForTransferCompletion(APP_I2C_TIMEOUT_COUNT);
    LOG_ASSERT(status == I2C_HAL_ERROR_NONE, "I2C Wait For Transfer Completion Failed");

    /*  Abort to logically finish the current transaction. */
    status = I2c_Hal_TargetTransferAbort(APP_I2C_TARGET_INSTANCE, NULL_PTR);
    LOG_ASSERT(status == I2C_HAL_ERROR_NONE, "I2C Target Abort Fail");

    status = I2c_Hal_ControllerTransferAbort(APP_I2C_CONTROLLER_INSTANCE, APP_I2C_HW_BUSY_TIMEOUT_COUNT, NULL_PTR);
    LOG_ASSERT(status == I2C_HAL_ERROR_NONE, "I2C Controller Abort Fail");

    /* Verify the target received the correct data */
    transferSuccess = App_I2c_VerifyTransferData(App_I2c_ControllerTxBuffer, App_I2c_TargetRxBuffer,
                                                 APP_I2C_BUFFER_SIZE_BYTES, APP_I2C_CIPHER_MODE_COMPARISON_FALSE);
    LOG_ASSERT(transferSuccess, "Part 1 Data verification failed!");
    /* Apply cipher transformation to the data */
    App_I2c_CipherShiftData(App_I2c_TargetRxBuffer, APP_I2C_BUFFER_SIZE_BYTES);

    /* Copy to target tx buffer for sending back */
    for (uint32 i = 0; i < APP_I2C_BUFFER_SIZE_BYTES; i++)
    {
        App_I2c_TargetTxBuffer[i] = App_I2c_TargetRxBuffer[i];
    }

    /*
     * PART 2: Target sends processed data back to Controller (with repeated start)
     */

    App_I2c_ControllerTransferDone  = FALSE;
    App_I2c_TargetTransferDone      = FALSE;
    App_I2c_ControllerTransferError = FALSE;
    App_I2c_TargetTransferError     = FALSE;

    targetTxConfig.BufferPtr       = App_I2c_TargetTxBuffer;
    targetTxConfig.SizeInBytes     = APP_I2C_BUFFER_SIZE_BYTES;
    targetTxConfig.TransferOptions = I2C_HAL_TARGET_TRANSFER_OPTION_TX;

    status = I2c_Hal_TargetTransferStart(APP_I2C_TARGET_INSTANCE, &targetTxConfig);
    LOG_ASSERT(status == I2C_HAL_ERROR_NONE, "I2C Target Repeat Transfer Start Failed");

    controllerRxConfig.BufferPtr      = App_I2c_ControllerRxBuffer;
    controllerRxConfig.SizeInBytes    = APP_I2C_BUFFER_SIZE_BYTES;
    controllerRxConfig.TargetAddress  = APP_I2C_TARGET_ADDRESS;
    controllerRxConfig.AddressingMode = I2C_HAL_ADDRESSING_MODE_7BIT;
    controllerRxConfig.TransferOptions =
        I2C_HAL_TRANSFER_OPTION_READ | I2C_HAL_TRANSFER_OPTION_START_ENABLE | I2C_HAL_TRANSFER_OPTION_STOP_ENABLE;

    status = I2c_Hal_ControllerTransferInterrupt(APP_I2C_CONTROLLER_INSTANCE, &controllerRxConfig);
    LOG_ASSERT(status == I2C_HAL_ERROR_NONE, "I2C Controller Repeat Transfer Interrupt Failed");

    /* Wait for the read transfer to complete */
    status = App_I2c_WaitForTransferCompletion(APP_I2C_TIMEOUT_COUNT);
    LOG_ASSERT(status == I2C_HAL_ERROR_NONE, "I2C Wait For Transfer Completion Failed");

    /*  Abort to logically finish the current transaction. */
    status = I2c_Hal_TargetTransferAbort(APP_I2C_TARGET_INSTANCE, NULL_PTR);
    LOG_ASSERT(status == I2C_HAL_ERROR_NONE, "I2C Target Abort Fail");

    status = I2c_Hal_ControllerTransferAbort(APP_I2C_CONTROLLER_INSTANCE, APP_I2C_HW_BUSY_TIMEOUT_COUNT, NULL_PTR);
    LOG_ASSERT(status == I2C_HAL_ERROR_NONE, "I2C Controller Abort Fail");

    /* Verify the data received matches the expected cipher-shifted data */
    transferSuccess = App_I2c_VerifyTransferData(App_I2c_ControllerTxBuffer, App_I2c_ControllerRxBuffer,
                                                 APP_I2C_BUFFER_SIZE_BYTES, APP_I2C_CIPHER_MODE_COMPARISON_TRUE);
    LOG_ASSERT(transferSuccess, "Example FAIL \n");

    LOG("Example PASS \n");

    return returnStatus;
}

/* ========================================================================== */
/*                 Private Function Implementations                           */
/* ========================================================================== */

static void App_I2c_InitializeBuffers(uint8 *txBufferPtr, uint8 *rxBufferPtr)
{
    for (uint32 i = 0; i < APP_I2C_BUFFER_SIZE_BYTES; i++)
    {
        txBufferPtr[i] = (uint8)(i + 1U);
    }

    memset(rxBufferPtr, 0, APP_I2C_BUFFER_SIZE_BYTES);
}

static void App_I2c_CipherShiftData(uint8 *dataPtr, uint32 sizeBytes)
{
    /* Simple cipher: Shift each byte by its position in the array */
    for (uint32 i = 0; i < sizeBytes; i++)
    {
        dataPtr[i] = (uint8)(APP_I2C_SHIFT_DATA(dataPtr, i, APP_I2C_MODULO_BASE));
    }
}

static sint32 App_I2c_WaitForTransferCompletion(uint32 timeoutCount)
{
    I2c_Hal_TransactionStatusType controllerStatus, targetStatus;
    sint32                        status = I2C_HAL_ERROR_NONE;
    do
    {
        if (App_I2c_ControllerTransferError || App_I2c_TargetTransferError)
        {
            status = I2C_HAL_ERROR_TRANSFER;
            break;
        }

        if (timeoutCount == 0)
        {
            /* Abort transfers on timeout */
            status = I2c_Hal_ControllerTransferAbort(APP_I2C_CONTROLLER_INSTANCE, APP_I2C_HW_BUSY_TIMEOUT_COUNT,
                                                     &controllerStatus);
            LOG_ASSERT(status == I2C_HAL_ERROR_NONE, "Error in controller transfer abort.\n");

            status = I2c_Hal_TargetTransferAbort(APP_I2C_TARGET_INSTANCE, &targetStatus);
            LOG_ASSERT(status == I2C_HAL_ERROR_NONE, "Error in target transfer abort.\n");

            status = I2C_HAL_ERROR_TRANSFER;
            break;
        }
        timeoutCount--;

    } while (!App_I2c_ControllerTransferDone || !App_I2c_TargetTransferDone);

    return status;
}

static boolean App_I2c_VerifyTransferData(uint8 *txBufferPtr, uint8 *rxBufferPtr, uint32 sizeBytes,
                                          boolean isCipherMode)
{
    boolean status       = TRUE;
    uint8   expectedByte = 0;
    for (uint32 i = 0; i < sizeBytes; i++)
    {
        if (isCipherMode)
        {
            expectedByte = (uint8)(APP_I2C_SHIFT_DATA(txBufferPtr, i, APP_I2C_MODULO_BASE));
        }
        else
        {
            expectedByte = (uint8)(txBufferPtr[i]);
        }
        if (rxBufferPtr[i] != expectedByte)
        {
            status = FALSE;  // Verification failed
            break;
        }
    }
    return status;  // Return verification result
}

static void App_I2c_ExampleInitialization(void)
{
    App_I2c_ExternalLoopbackInit();

    App_I2c_InitializeBuffers(App_I2c_ControllerTxBuffer, App_I2c_TargetRxBuffer);

    App_I2c_InitializeBuffers(App_I2c_TargetTxBuffer, App_I2c_ControllerRxBuffer);
}

/* ========================================================================== */
/*                 Interrupt Handlers and Callbacks                           */
/* ========================================================================== */

void App_I2c_ControllerIRQHandler(void)
{
    I2c_Hal_ControllerInterruptHandler(APP_I2C_CONTROLLER_INSTANCE);
}

void App_I2c_TargetIRQHandler(void)
{
    I2c_Hal_TargetInterruptHandler(APP_I2C_TARGET_INSTANCE);
}

void I2c_Hal_ControllerTransferCompleteCallback(I2c_Hal_ControllerInstanceType *controllerInstancePtr,
                                                I2c_Hal_TransactionStatusType *transferStatusPtr, void *userArgsPtr)
{
    (void)controllerInstancePtr;
    (void)userArgsPtr;

    App_I2c_ControllerTransferDone = TRUE;
}

/* Note: The I2C HAL Tx underflow handling intentionally re-submits the same TX buffer when the
 * controller requests more bytes than originally provided (extra SCL clocks). This is expected
 * behavior for target mode where the same data should repeat if the controller continues clocking. */

void I2c_Hal_ControllerErrorCallback(I2c_Hal_ControllerInstanceType *controllerInstancePtr,
                                     I2c_Hal_TransactionStatusType *transferStatusPtr, void *userArgsPtr)
{
    I2c_Hal_TransactionStatusType controllerStatus;

    (void)userArgsPtr;
    (void)transferStatusPtr;

    App_I2c_ControllerTransferError = TRUE;
    I2c_Hal_ControllerTransferAbort(controllerInstancePtr, APP_I2C_HW_BUSY_TIMEOUT_COUNT, &controllerStatus);
}

void I2c_Hal_TargetTxCompleteCallback(I2c_Hal_TargetInstanceType *targetInstancePtr, const uint8 *txBufferPtr,
                                      uint32 txSizeBytes, I2c_Hal_TargetCompleteEventType event, void *userArgsPtr)
{
    (void)targetInstancePtr;
    (void)txBufferPtr;
    (void)txSizeBytes;
    (void)userArgsPtr;

    if (I2C_HAL_TARGET_COMPLETE_EVENT_TX_UNDERFLOW == event)
    {
        I2c_Hal_TargetSubmitTxBuffer(targetInstancePtr, txBufferPtr, txSizeBytes);
    }
    else
    {
        App_I2c_TargetTransferDone  = TRUE;
        App_I2c_TargetTransferError = FALSE;
    }
}

void I2c_Hal_TargetRxCompleteCallback(I2c_Hal_TargetInstanceType *targetInstancePtr, uint8 *rxBufferPtr,
                                      uint32 rxSizeBytes, I2c_Hal_TargetCompleteEventType event, void *userArgsPtr)
{
    (void)targetInstancePtr;
    (void)rxBufferPtr;
    (void)rxSizeBytes;
    (void)userArgsPtr;

    if (I2C_HAL_TARGET_COMPLETE_EVENT_RX_OVERFLOW == event)
    {
        I2c_Hal_TargetSubmitRxBuffer(targetInstancePtr, rxBufferPtr, rxSizeBytes);
    }
    else
    {
        App_I2c_TargetTransferDone  = TRUE;
        App_I2c_TargetTransferError = FALSE;
    }
}

void I2c_Hal_TargetErrorCallback(I2c_Hal_TargetInstanceType *targetInstancePtr, uint32 errorCodeMask, void *userArgsPtr)
{
    (void)userArgsPtr;
    (void)errorCodeMask;

    App_I2c_TargetTransferError = TRUE;
}
