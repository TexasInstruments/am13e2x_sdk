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
#include "ti_sdk_dl_config.h"

/* ========================================================================== */
/*                 Private Definitions and Macros                             */
/* ========================================================================== */

#define APP_I2C_BUFFER_SIZE_BYTES     16
#define APP_I2C_TIMEOUT_COUNT         100000
#define APP_I2C_MODULO_BASE           256U
#define APP_I2C_HW_BUSY_TIMEOUT_COUNT (10000U)

#define APP_I2C_CIPHER_MODE_COMPARISON_TRUE  (1U)
#define APP_I2C_CIPHER_MODE_COMPARISON_FALSE (0U)

#define APP_I2C_SHIFT_DATA(dataPtr, index, baseValue) ((((dataPtr[index]) + (index)) % (baseValue)))

/* ========================================================================== */
/*                 Private Variable Declarations                              */
/* ========================================================================== */

static I2c_Hal_TargetInstanceType     App_I2c_TargetHandle;
static I2c_Hal_ControllerInstanceType App_I2c_ControllerHandle;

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

static sint32 App_I2c_Controller_Init(void);
static sint32 App_I2c_Target_Init(void);
static sint32 App_I2c_DeInit(void);

static void App_I2c_ExampleInitialization(void);

/* ========================================================================== */
/*                 Main Function                                              */
/* ========================================================================== */

int main(void)
{
    sint32                            status = I2C_HAL_ERROR_NONE;
    I2c_Hal_ControllerTransactionType controllerTxConfig, controllerRxConfig;
    I2c_Hal_TargetTransactionType     targetRxConfig, targetTxConfig;
    boolean                           transferSuccess = FALSE;
    int                               returnStatus    = 0;

    Device_Init();

    /*Initialize SYSCTL and Flash*/

    SYSCFG_DL_init();

    status = App_I2c_Controller_Init();
    LOG_ASSERT(status == I2C_HAL_ERROR_NONE, "I2C Controller Initialization FAILED!\n");

    status = App_I2c_Target_Init();
    LOG_ASSERT(status == I2C_HAL_ERROR_NONE, "I2C Target Initialization FAILED!\n");

    App_I2c_ExampleInitialization();

    /*
     * PART 1: Controller writes data to Target
     */

    App_I2c_ControllerTransferDone  = FALSE;
    App_I2c_TargetTransferDone      = FALSE;
    App_I2c_ControllerTransferError = FALSE;
    App_I2c_TargetTransferError     = FALSE;

    /* Setup target receiver */
    targetRxConfig.BufferPtr       = App_I2c_TargetRxBuffer;
    targetRxConfig.SizeInBytes     = APP_I2C_BUFFER_SIZE_BYTES;
    targetRxConfig.TransferOptions = I2C_HAL_TRANSFER_OPTION_READ | I2C_HAL_TRANSFER_OPTION_CLOCK_STRETCH_ENABLE;

    status = I2c_Hal_TargetTransferInterrupt(&App_I2c_TargetHandle, &targetRxConfig);
    LOG_ASSERT(status == I2C_HAL_ERROR_NONE, "I2C Target Transfer Interrupt Failed");

    /* Setup controller transmitter */
    controllerTxConfig.BufferPtr      = App_I2c_ControllerTxBuffer;
    controllerTxConfig.SizeInBytes    = APP_I2C_BUFFER_SIZE_BYTES;
    controllerTxConfig.TargetAddress  = APP_I2C_TARGET_ADDRESS;
    controllerTxConfig.AddressingMode = I2C_HAL_ADDRESSING_MODE_7BIT;
    controllerTxConfig.TransferOptions =
        I2C_HAL_TRANSFER_OPTION_WRITE | I2C_HAL_TRANSFER_OPTION_START_ENABLE; /* No STOP to maintain bus control */

    status = I2c_Hal_ControllerTransferInterrupt(&App_I2c_ControllerHandle, &controllerTxConfig);
    LOG_ASSERT(status == I2C_HAL_ERROR_NONE, "I2C Controller Transfer Interrupt Failed");

    /* Wait for transfer to complete */
    status = App_I2c_WaitForTransferCompletion(APP_I2C_TIMEOUT_COUNT);
    LOG_ASSERT(status == I2C_HAL_ERROR_NONE, "I2C Wait For Transfer Completion Failed");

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
    targetTxConfig.TransferOptions = I2C_HAL_TRANSFER_OPTION_WRITE | I2C_HAL_TRANSFER_OPTION_CLOCK_STRETCH_ENABLE;

    status = I2c_Hal_TargetTransferInterrupt(&App_I2c_TargetHandle, &targetTxConfig);
    LOG_ASSERT(status == I2C_HAL_ERROR_NONE, "I2C Target Repeat Transfer Interrupt Failed");

    controllerRxConfig.BufferPtr      = App_I2c_ControllerRxBuffer;
    controllerRxConfig.SizeInBytes    = APP_I2C_BUFFER_SIZE_BYTES;
    controllerRxConfig.TargetAddress  = APP_I2C_TARGET_ADDRESS;
    controllerRxConfig.AddressingMode = I2C_HAL_ADDRESSING_MODE_7BIT;
    controllerRxConfig.TransferOptions =
        I2C_HAL_TRANSFER_OPTION_READ | I2C_HAL_TRANSFER_OPTION_START_ENABLE | I2C_HAL_TRANSFER_OPTION_STOP_ENABLE;

    status = I2c_Hal_ControllerTransferInterrupt(&App_I2c_ControllerHandle, &controllerRxConfig);
    LOG_ASSERT(status == I2C_HAL_ERROR_NONE, "I2C Controller Repeat Transfer Interrupt Failed");

    /* Wait for the read transfer to complete */
    status = App_I2c_WaitForTransferCompletion(APP_I2C_TIMEOUT_COUNT);
    LOG_ASSERT(status == I2C_HAL_ERROR_NONE, "I2C Wait For Transfer Completion Failed");

    App_I2c_DeInit();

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
        dataPtr[i] = APP_I2C_SHIFT_DATA(dataPtr, i, APP_I2C_MODULO_BASE);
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
            I2c_Hal_ControllerTransferAbort(&App_I2c_ControllerHandle, APP_I2C_HW_BUSY_TIMEOUT_COUNT,
                                            &controllerStatus);
            I2c_Hal_TargetTransferAbort(&App_I2c_TargetHandle, &targetStatus);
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

static sint32 App_I2c_Controller_Init(void)
{
    I2c_Hal_ControllerInitParamsType controllerInitParams;

    /* Initialize controller with default parameters */
    I2c_Hal_ControllerInitParamsSetDefault(&controllerInitParams);

    controllerInitParams.HwRegsPtr   = APP_I2C_CONTROLLER_INSTANCE;
    controllerInitParams.UserArgsPtr = NULL_PTR;
    controllerInitParams.Speed       = I2C_HAL_SPEED_STANDARD;

    sint32 status = I2c_Hal_ControllerInit(&App_I2c_ControllerHandle, &controllerInitParams);

    Arch_Interrupt_Disable(APP_I2C_CONTROLLER_IRQ);
    Arch_Interrupt_Clear(APP_I2C_CONTROLLER_IRQ);
    Arch_Interrupt_Enable(APP_I2C_CONTROLLER_IRQ);

    return status;
}

static sint32 App_I2c_Target_Init(void)
{
    I2c_Hal_TargetInitParamsType targetInitParams;

    /* Initialize target with default parameters */
    I2c_Hal_TargetInitParamsSetDefault(&targetInitParams);

    targetInitParams.HwRegsPtr  = APP_I2C_TARGET_INSTANCE;
    targetInitParams.OwnAddress = APP_I2C_TARGET_ADDRESS;

    sint32 status = I2c_Hal_TargetInit(&App_I2c_TargetHandle, &targetInitParams);

    Arch_Interrupt_Disable(APP_I2C_TARGET_IRQ);
    Arch_Interrupt_Clear(APP_I2C_TARGET_IRQ);
    Arch_Interrupt_Enable(APP_I2C_TARGET_IRQ);

    return status;
}

static void App_I2c_ExampleInitialization(void)
{
    App_I2c_ExternalLoopbackInit();

    App_I2c_InitializeBuffers(App_I2c_ControllerTxBuffer, App_I2c_TargetRxBuffer);

    App_I2c_InitializeBuffers(App_I2c_TargetTxBuffer, App_I2c_ControllerRxBuffer);
}

static sint32 App_I2c_DeInit(void)
{
    sint32 status = I2c_Hal_TargetDeInit(&App_I2c_TargetHandle);
    LOG_ASSERT(status == I2C_HAL_ERROR_NONE, "I2C Target De-Initialization FAILED!\n");

    status = I2c_Hal_ControllerDeInit(&App_I2c_ControllerHandle);
    LOG_ASSERT(status == I2C_HAL_ERROR_NONE, "I2C Controller De-Initialization FAILED!\n");

    Arch_Interrupt_Disable(APP_I2C_CONTROLLER_IRQ);
    Arch_Interrupt_Clear(APP_I2C_CONTROLLER_IRQ);

    Arch_Interrupt_Disable(APP_I2C_TARGET_IRQ);
    Arch_Interrupt_Clear(APP_I2C_TARGET_IRQ);

    App_I2c_ExternalLoopbackDeInit();

    return status;
}

/* ========================================================================== */
/*                 Interrupt Handlers and Callbacks                           */
/* ========================================================================== */

void App_I2c_ControllerIRQHandler(void)
{
    I2c_Hal_ControllerInterruptHandler(&App_I2c_ControllerHandle);
}

void App_I2c_TargetIRQHandler(void)
{
    I2c_Hal_TargetInterruptHandler(&App_I2c_TargetHandle);
}

void I2c_Hal_ControllerTransferCompleteCallback(I2c_Hal_ControllerInstanceType *controllerInstancePtr,
                                                I2c_Hal_TransactionStatusType *transferStatusPtr, void *userArgsPtr)
{
    if (transferStatusPtr->IsTransferComplete && (controllerInstancePtr == &App_I2c_ControllerHandle) &&
        (controllerInstancePtr->UserArgsPtr == userArgsPtr))
    {
        App_I2c_ControllerTransferDone = TRUE;
    }
    else
    {
        App_I2c_ControllerTransferError = TRUE;
    }
}

void I2c_Hal_TargetTransferCompleteCallback(I2c_Hal_TargetInstanceType    *targetInstancePtr,
                                            I2c_Hal_TransactionStatusType *transferStatusPtr, void *userArgsPtr)
{
    if (transferStatusPtr->IsTransferComplete && (targetInstancePtr == &App_I2c_TargetHandle) &&
        (targetInstancePtr->UserArgsPtr == userArgsPtr))
    {
        App_I2c_TargetTransferDone = TRUE;
    }
    else
    {
        App_I2c_TargetTransferError = TRUE;
    }
}

void I2c_Hal_ControllerErrorCallback(I2c_Hal_ControllerInstanceType *controllerInstancePtr,
                                     I2c_Hal_TransactionStatusType *transferStatusPtr, void *userArgsPtr)
{
    I2c_Hal_TransactionStatusType controllerStatus;

    (void)userArgsPtr;
    (void)transferStatusPtr;

    App_I2c_ControllerTransferError = TRUE;
    I2c_Hal_ControllerTransferAbort(controllerInstancePtr, APP_I2C_HW_BUSY_TIMEOUT_COUNT, &controllerStatus);
}

void I2c_Hal_TargetErrorCallback(I2c_Hal_TargetInstanceType    *targetInstancePtr,
                                 I2c_Hal_TransactionStatusType *transferStatusPtr, void *userArgsPtr)
{
    I2c_Hal_TransactionStatusType targetStatus;

    (void)userArgsPtr;
    (void)transferStatusPtr;

    App_I2c_TargetTransferError = TRUE;
    I2c_Hal_TargetTransferAbort(targetInstancePtr, &targetStatus);
}
