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
#include "device.h"
#include "log.h"
#include "arch_interrupt.h"
/* Syscfg includes */
#include "ti_sdk_dl_config.h"

/* ========================================================================== */
/*                 Private Definitions and Macros                             */
/* ========================================================================== */

#define APP_I2C_TIMEOUT_COUNT            (6000000U)
#define APP_I2C_BUFFER_SIZE_BYTES        (128U)
#define APP_I2C_TRANSFER_DATA_SIZE_BYTES (128U) /*Transfering 128 Bytes of Data */
#define APP_I2C_TARGET_ADDRESS           (0x3CU)
#define APP_I2C_CONTROLLER_TIMER_PERIOD  (0x9U)

/* ========================================================================== */
/*                 Private Typedefs                                           */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Function Prototype                                 */
/* ========================================================================== */

static void App_I2c_Init(void);

static void App_I2c_ControllerTransfer(void);
static void App_I2c_TargetTransfer(void);

static void App_I2c_ControllerProcessRemainingBytes(void);
static void App_I2c_TargetProcessRemainingBytes(void);

static bool App_I2c_CheckIfTxComplete(void);
static bool App_I2c_CheckIfRxComplete(void);

static void App_I2c_WaitForCompletion(uint32_t timeoutCount);

static void App_I2c_VerifyTransfer(void);

static void App_I2c_DeInit(void);

/* ========================================================================== */
/*                 Private Variable Declaration                               */
/* ========================================================================== */

static volatile uint32_t App_I2c_TxRemainingBytes = 0U;
static volatile uint32_t App_I2c_TxErrorCount     = 0U;
static volatile bool     App_I2c_IsTxComplete     = false;

static volatile uint32_t App_I2c_RxRemainingBytes = 0U;
static volatile uint32_t App_I2c_RxErrorCount     = 0U;
static volatile bool     App_I2c_IsRxComplete     = false;

static uint8_t* App_I2c_TxBufferPtr = NULL;
static uint8_t* App_I2c_RxBufferPtr = NULL;

static uint8_t App_I2c_RxBuffer[APP_I2C_BUFFER_SIZE_BYTES];
static uint8_t App_I2c_TxBuffer[APP_I2C_BUFFER_SIZE_BYTES];

static uint32_t App_I2c_TotalErrorCount = 0U;

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

int main(void)
{
    /*Initialize sysconfig / setup SPGSS-Loopback and other NVIC related dependencies*/

    App_I2c_Init();

    App_I2c_TargetTransfer();

    App_I2c_ControllerTransfer();

    App_I2c_WaitForCompletion(APP_I2C_TIMEOUT_COUNT);

    /*Transfer completed, deinitialize gracefully and exit */

    App_I2c_VerifyTransfer();

    App_I2c_DeInit();

    return 0;
}

/* ========================================================================== */
/*                 Private Functions                                          */
/* ========================================================================== */

static void App_I2c_Init(void)
{
    /* Driverlib Example Initialization Code */

    Device_Init();

    SYSCFG_DL_init();

    /* Setup the Buffers and Globals */

    App_I2c_RxRemainingBytes = APP_I2C_TRANSFER_DATA_SIZE_BYTES;
    App_I2c_TxRemainingBytes = APP_I2C_TRANSFER_DATA_SIZE_BYTES;

    App_I2c_RxErrorCount    = 0U;
    App_I2c_TxErrorCount    = 0U;
    App_I2c_TotalErrorCount = 0U;

    App_I2c_IsRxComplete = false;
    App_I2c_IsTxComplete = false;

    App_I2c_RxBufferPtr = App_I2c_RxBuffer;
    App_I2c_TxBufferPtr = App_I2c_TxBuffer;

    for (uint8_t i = 0U; i < APP_I2C_TRANSFER_DATA_SIZE_BYTES; i++)
    {
        App_I2c_TxBuffer[i] = (i + 1U); /* Fill with known data for testing */

        App_I2c_RxBuffer[i] = 0U; /*Reset the Target Receive Buffer*/
    }
}

static void App_I2c_ControllerTransfer(void)
{
    /* Driverlib Example Controller Transfer Code*/

    /* This is where the Controller transfer will be initiated from */

    DL_I2CC_enableInterrupt(APP_I2C_CONTROLLER_INST, DL_I2CC_INTERRUPT_TXFIFO_TRIGGER | DL_I2CC_INTERRUPT_STOP);

    App_I2c_ControllerProcessRemainingBytes();
}

static void App_I2c_TargetTransfer(void)
{
    /* Driverlib Example Target Transfer Code*/

    /* This is where the Target transfer will be initiated from */

    DL_I2CT_enableInterrupt(APP_I2C_TARGET_INST, DL_I2CT_INTERRUPT_RXFIFO_TRIGGER | DL_I2CT_INTERRUPT_STOP);

    App_I2c_TargetProcessRemainingBytes();
}

static void App_I2c_ControllerProcessRemainingBytes(void)
{
    uint32_t filledBytes          = 0U;
    bool     isFirstTransfer      = App_I2c_TxRemainingBytes == APP_I2C_TRANSFER_DATA_SIZE_BYTES;
    bool     isTransferInProgress = (DL_I2CC_getStatus(APP_I2C_CONTROLLER_INST) & DL_I2CC_STATUS_BUSY);

    /*
       Fill the Tx FIFO with the requisite data, Our Job here
       is to just push data into the FIFO as long as there is space
       and there are remaining bytes to be sent
    */

    if (!DL_I2CC_isTXFIFOFull(APP_I2C_CONTROLLER_INST) && App_I2c_TxRemainingBytes > 0U)
    {
        filledBytes = DL_I2CC_fillTXFIFO(APP_I2C_CONTROLLER_INST, App_I2c_TxBufferPtr, App_I2c_TxRemainingBytes);

        App_I2c_TxBufferPtr      += filledBytes;
        App_I2c_TxRemainingBytes -= filledBytes;
    }

    /* Only start transfer if not in progress and we have filled bytes */

    if (!isTransferInProgress && filledBytes > 0U)
    {
        DL_I2CC_START startCondition = isFirstTransfer ? DL_I2CC_START_ENABLE : DL_I2CC_START_DISABLE;
        DL_I2CC_STOP  stopCondition  = DL_I2CC_STOP_ENABLE;

        DL_I2CC_startTransferAdvanced(APP_I2C_CONTROLLER_INST, APP_I2C_TARGET_ADDRESS, DL_I2CC_DIRECTION_TX,
                                      APP_I2C_TRANSFER_DATA_SIZE_BYTES, startCondition, stopCondition,
                                      DL_I2CC_ACK_DISABLE);
    }

    bool isTransferComplete = (App_I2c_TxRemainingBytes == 0U);
    bool isFIFOEmpty        = DL_I2CC_isTXFIFOEmpty(APP_I2C_CONTROLLER_INST);

    /* Update the Tx Complete Global to TRUE if all there conditions are satisfied */

    App_I2c_IsTxComplete = (isTransferComplete && isFIFOEmpty);
}

static void App_I2c_TargetProcessRemainingBytes(void)
{
    while (!DL_I2CT_isRXFIFOEmpty(APP_I2C_TARGET_INST) && App_I2c_RxRemainingBytes > 0U)
    {
        *App_I2c_RxBufferPtr = DL_I2CT_receiveData(APP_I2C_TARGET_INST);
        App_I2c_RxBufferPtr++;
        App_I2c_RxRemainingBytes--;
    }

    /* Check for STOP or completion */

    bool isStopDetected = DL_I2CT_getRawInterruptStatus(APP_I2C_TARGET_INST, DL_I2CT_INTERRUPT_STOP);
    if (isStopDetected)
    {
        DL_I2CT_clearInterruptStatus(APP_I2C_TARGET_INST, DL_I2CT_INTERRUPT_STOP);
    }

    /* Transfer is complete if stop is detected or all bytes received */

    App_I2c_IsRxComplete = (App_I2c_RxRemainingBytes == 0U);
}

static bool App_I2c_CheckIfTxComplete(void)
{
    /* Return true if Controller Transfer is complete else false */

    bool status = false;
    status      = ((App_I2c_TxRemainingBytes == 0U) && (App_I2c_IsTxComplete == true));
    return status;
}

static bool App_I2c_CheckIfRxComplete(void)
{
    /* Return true if Target Transfer is complete else false */
    bool status = false;
    status      = ((App_I2c_RxRemainingBytes == 0U) && (App_I2c_IsRxComplete == true));
    return status;
}

static void App_I2c_WaitForCompletion(uint32_t timeoutCount)
{
    /* This will hold the control till Transfer is completed or Error has been thrown */

    volatile bool rxComplete = false;
    volatile bool txComplete = false;

    do
    {
        rxComplete = App_I2c_CheckIfRxComplete();
        txComplete = App_I2c_CheckIfTxComplete();

        if (timeoutCount == 0U)
        {
            /* Transfer Timed out */
            App_I2c_TotalErrorCount++;
            break;
        }
        timeoutCount--;

    } while (rxComplete == false || txComplete == false); /*Do if either of them fails*/
}

static void App_I2c_VerifyTransfer(void)
{
    /* Verify if all bytes sent were received */

    if (App_I2c_RxRemainingBytes != 0U)
    {
        App_I2c_TotalErrorCount++;
    }

    /* Verify if any errors were reported during Tx/Rx */
    App_I2c_TotalErrorCount += App_I2c_TxErrorCount;
    App_I2c_TotalErrorCount += App_I2c_RxErrorCount;

    for (uint8_t i = 0U; i < APP_I2C_TRANSFER_DATA_SIZE_BYTES; i++)
    {
        if (App_I2c_TxBuffer[i] != App_I2c_RxBuffer[i])
        {
            /* Data Verification Failed */

            App_I2c_TotalErrorCount++;
        }
    }

    if (App_I2c_TotalErrorCount == 0U)
    {
        LOG("Example PASS \n");
    }
    else
    {
        LOG("Example FAIL \n");
    }
}
static void App_I2c_DeInit(void)
{
    /* Driverlib Example De Initialization Code */

    /* De-register Interrupts*/

    Arch_Interrupt_Disable(APP_I2C_CONTROLLER_INT);
    Arch_Interrupt_Clear(APP_I2C_CONTROLLER_INT);

    Arch_Interrupt_Disable(APP_I2C_TARGET_INT);
    Arch_Interrupt_Clear(APP_I2C_TARGET_INT);

    /* Reset and Disable the I2C */

    DL_I2CC_reset(APP_I2C_CONTROLLER_INST);
    DL_I2CT_reset(APP_I2C_TARGET_INST);
}

/* ========================================================================== */
/*                 Private Callback Handlers                                  */
/* ========================================================================== */

void APP_I2C_CONTROLLER_INT_Handler()
{
    uint32_t interruptStatus;

    interruptStatus = DL_I2CC_getPendingInterrupt(APP_I2C_CONTROLLER_INST);
    switch (interruptStatus)
    {
        case DL_I2CC_IIDX_TXFIFO_TRIGGER:

            if (App_I2c_TxRemainingBytes > 0U)
            {
                App_I2c_ControllerProcessRemainingBytes();
            }
            if (App_I2c_TxRemainingBytes == 0U)
            {
                DL_I2CC_disableInterrupt(APP_I2C_CONTROLLER_INST, DL_I2CC_INTERRUPT_TXFIFO_TRIGGER);
            }
            break;

        case DL_I2CC_IIDX_STOP:

            /* Transaction Complete, Stop condition detected */
            /* Reset and Disable Start and Stop conditions */

            App_I2c_ControllerProcessRemainingBytes();

            DL_I2CC_disableInterrupt(APP_I2C_CONTROLLER_INST, DL_I2CC_INTERRUPT_STOP);

            if (App_I2c_TxRemainingBytes == 0U)
            {
                /* Transfer Complete */

                DL_I2CC_disableInterrupt(APP_I2C_CONTROLLER_INST,
                                         DL_I2CC_INTERRUPT_TXFIFO_TRIGGER | DL_I2CC_INTERRUPT_RXFIFO_TRIGGER);
            }
            break;

        default:
            break;
    }
}

void APP_I2C_TARGET_INT_Handler(void)
{
    uint32_t interruptStatus;
    interruptStatus = DL_I2CT_getPendingInterrupt(APP_I2C_TARGET_INST);

    switch (interruptStatus)
    {
        case DL_I2CT_IIDX_RXFIFO_TRIGGER:

            App_I2c_TargetProcessRemainingBytes();
            if (App_I2c_RxRemainingBytes == 0U)
            {
                DL_I2CT_disableInterrupt(APP_I2C_TARGET_INST, DL_I2CT_INTERRUPT_RXFIFO_TRIGGER);
            }
            break;

        case DL_I2CT_IIDX_STOP:

            /* Transaction Complete, Stop condition detected
               Process whatever is left and Reset/Disable Start and Stop conditions */

            App_I2c_TargetProcessRemainingBytes();
            DL_I2CT_disableInterrupt(APP_I2C_TARGET_INST, DL_I2CT_INTERRUPT_STOP);

            if (App_I2c_RxRemainingBytes == 0U)
            {
                /* Transfer is Over, All Bytes Processed */
                DL_I2CT_disableInterrupt(APP_I2C_TARGET_INST,
                                         DL_I2CT_INTERRUPT_TXFIFO_TRIGGER | DL_I2CT_INTERRUPT_RXFIFO_TRIGGER);
            }

            break;

        default:
            break;
    }
}

/* ========================================================================== */
/*                 Test/Debug/Other Sections                                  */
/* ========================================================================== */
