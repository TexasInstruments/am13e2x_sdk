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

#define APP_UART_TIMEOUT_COUNT              (500000U)
#define APP_UART_RX_INTERRUPT_TIMEOUT_BYTES (8U)
#define APP_UART_BUFFER_SIZE_BYTES          (128U)
#define APP_UART_TRANSFER_DATA_SIZE_BYTES   (128U) /*Transfering 128 Bytes of Data */

/* ========================================================================== */
/*                 Private Typedefs                                           */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Function Prototype                                 */
/* ========================================================================== */

static void App_Uart_Init(void);
static void App_Uart_DeInit(void);

static void App_Uart_TransmitterTransfer(void);
static void App_Uart_ReceiverTransfer(void);

static void App_Uart_WaitForCompletion(uint32_t timeoutCount);

static bool App_Uart_CheckIfTxComplete(void);
static bool App_Uart_CheckIfRxComplete(void);

static void App_Uart_ReceiveTillFifoEmptyOrDataOver(void);

static void App_Uart_VerifyTransfer(void);

/* ========================================================================== */
/*                 Private Variable Declaration                               */
/* ========================================================================== */

static volatile uint32_t App_Uart_TxRemainingBytes = 0U;
static volatile uint32_t App_Uart_TxErrorCount     = 0U;
static volatile bool     App_Uart_IsTxComplete     = false;

static volatile uint32_t App_Uart_RxRemainingBytes = 0U;
static volatile uint32_t App_Uart_RxErrorCount     = 0U;
static volatile bool     App_Uart_IsRxComplete     = false;

static uint8_t* App_Uart_TxBufferPtr = NULL;
static uint8_t* App_Uart_RxBufferPtr = NULL;

static uint8_t App_Uart_RxBuffer[APP_UART_BUFFER_SIZE_BYTES];
static uint8_t App_Uart_TxBuffer[APP_UART_BUFFER_SIZE_BYTES];

static uint32_t App_Uart_TotalErrorCount = 0U;

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

int main(void)
{
    /*Initialize sysconfig / setup NVIC related dependencies*/

    App_Uart_Init();

    App_Uart_ReceiverTransfer();

    App_Uart_TransmitterTransfer();

    App_Uart_WaitForCompletion(APP_UART_TIMEOUT_COUNT);

    /*Transfer completed, deinitialize gracefully and exit */

    App_Uart_VerifyTransfer();

    App_Uart_DeInit();

    return 0;
}

/* ========================================================================== */
/*                 Private Functions                                          */
/* ========================================================================== */

static void App_Uart_Init(void)
{
    /* Driverlib Example Initialization Code */

    Device_Init();
    SYSCFG_DL_init();

    /* Setup the Buffers and Globals */

    App_Uart_RxRemainingBytes = APP_UART_TRANSFER_DATA_SIZE_BYTES;
    App_Uart_TxRemainingBytes = APP_UART_TRANSFER_DATA_SIZE_BYTES;

    App_Uart_RxErrorCount    = 0U;
    App_Uart_TxErrorCount    = 0U;
    App_Uart_TotalErrorCount = 0U;

    App_Uart_IsRxComplete = false;
    App_Uart_IsTxComplete = false;

    App_Uart_RxBufferPtr = App_Uart_RxBuffer;
    App_Uart_TxBufferPtr = App_Uart_TxBuffer;

    for (uint8_t i = 0U; i < APP_UART_TRANSFER_DATA_SIZE_BYTES; i++)
    {
        App_Uart_TxBuffer[i] = (i + 1U); /* Fill with known data for testing */

        App_Uart_RxBuffer[i] = 0U; /*Reset the Receiver Receive Buffer*/
    }

    /* The Receiver instance will Trigger Line Time Out (LTOUT) after the specified BYTES worth of time has elapsed*/
    /* Example : Say, APP_UART_RX_INTERRUPT_TIMEOUT_BYTES = 8
       This means the line will wait for 8 byte transfer cycles worth of time for any activity
       ,without which it will trigger the LTOUT interrupt
    */

    DL_UART_setRXInterruptTimeout(APP_UART_RECEIVER_INST, APP_UART_RX_INTERRUPT_TIMEOUT_BYTES);
}

static void App_Uart_TransmitterTransfer(void)
{
    /* Driverlib Example Transmitter Transfer Code*/

    /* This is where the Transmitter transfer will be initiated from */

    uint32_t txSentBytes = 0U;
    txSentBytes = DL_UART_fillTXFIFO(APP_UART_TRANSMITTER_INST, App_Uart_TxBufferPtr, App_Uart_TxRemainingBytes);

    /* Clear Pending Interrupts */
    DL_UART_clearInterruptStatus(APP_UART_TRANSMITTER_INST, DL_UART_INTERRUPT_TX | DL_UART_INTERRUPT_EOT_DONE);

    App_Uart_TxRemainingBytes -= txSentBytes;

    /* Shift the Tx_Buffer to discount already filled bytes */

    App_Uart_TxBufferPtr += txSentBytes;

    if (App_Uart_TxRemainingBytes == 0U)
    {
        /* Enable EOT interrupt as no data is remaining */

        DL_UART_enableInterrupt(APP_UART_TRANSMITTER_INST, DL_UART_INTERRUPT_EOT_DONE);
    }
    else
    {
        /* Enable TX interrupt to handle remaining data */

        DL_UART_enableInterrupt(APP_UART_TRANSMITTER_INST, DL_UART_INTERRUPT_TX);
    }
}

static void App_Uart_ReceiverTransfer(void)
{
    /* Driverlib Example Receiver Transfer Code*/
    /* This is where the Receiver transfer will be initiated from */

    App_Uart_ReceiveTillFifoEmptyOrDataOver();

    if (App_Uart_RxRemainingBytes > 0U)
    {
        /* Enable RX interrupt to handle remaining data */
        DL_UART_enableInterrupt(APP_UART_RECEIVER_INST, DL_UART_INTERRUPT_RX | DL_UART_INTERRUPT_LTOUT);
    }
    else
    {
        /* Disable RX interrupt as no more data to receive */
        DL_UART_disableInterrupt(APP_UART_RECEIVER_INST, DL_UART_INTERRUPT_RX | DL_UART_INTERRUPT_LTOUT);
        App_Uart_IsRxComplete = true;
    }
}

static bool App_Uart_CheckIfTxComplete(void)
{
    /* Return true if Transmitter Transfer is complete else false */
    bool status = false;
    status      = ((App_Uart_TxRemainingBytes == 0U) || (App_Uart_IsTxComplete == true));
    return status;
}

static bool App_Uart_CheckIfRxComplete(void)
{
    /* Return true if Receiver Transfer is complete else false */
    bool status = false;
    status      = ((App_Uart_RxRemainingBytes == 0U) && (App_Uart_IsRxComplete == true));
    return status;
}

static void App_Uart_WaitForCompletion(uint32_t timeoutCount)
{
    /* This will hold the control till Transfer is completed or Error has been thrown */

    volatile bool rxComplete = false;
    volatile bool txComplete = false;

    do
    {
        rxComplete = App_Uart_CheckIfRxComplete();
        txComplete = App_Uart_CheckIfTxComplete();

        if (timeoutCount == 0U)
        {
            /* Transfer Timed out */
            App_Uart_TotalErrorCount++;
            break;
        }
        timeoutCount--;

    } while (rxComplete == false || txComplete == false); /*Do if either of them fails*/
}

static void App_Uart_ReceiveTillFifoEmptyOrDataOver(void)
{
    while (App_Uart_RxRemainingBytes > 0U && !DL_UART_isRXFIFOEmpty(APP_UART_RECEIVER_INST))
    {
        uint32_t rxRecievedBytes =
            DL_UART_drainRXFIFO(APP_UART_RECEIVER_INST, App_Uart_RxBufferPtr, App_Uart_RxRemainingBytes);

        App_Uart_RxBufferPtr      += rxRecievedBytes;
        App_Uart_RxRemainingBytes -= rxRecievedBytes;
    }
}

static void App_Uart_VerifyTransfer(void)
{
    /* Verify if all bytes sent were received */

    if (App_Uart_RxRemainingBytes != 0U)
    {
        App_Uart_TotalErrorCount++;
    }

    /* Verify if any errors were reported during Tx/Rx */

    App_Uart_TotalErrorCount += App_Uart_TxErrorCount;
    App_Uart_TotalErrorCount += App_Uart_RxErrorCount;

    for (uint8_t i = 0U; i < APP_UART_TRANSFER_DATA_SIZE_BYTES; i++)
    {
        if (App_Uart_TxBuffer[i] != App_Uart_RxBuffer[i])
        {
            /* Data Verificaton Failed */

            App_Uart_TotalErrorCount++;
        }
    }

    if (App_Uart_TotalErrorCount == 0U)
    {
        LOG("Example PASS \n");
    }
    else
    {
        LOG("Example FAIL \n");
    }
}
static void App_Uart_DeInit(void)
{
    /* Driverlib Example De Initialization Code */

    /* De-register Interrupts*/

    Arch_Interrupt_Disable(APP_UART_TRANSMITTER_INT);
    Arch_Interrupt_Clear(APP_UART_TRANSMITTER_INT);

    Arch_Interrupt_Disable(APP_UART_RECEIVER_INT);
    Arch_Interrupt_Clear(APP_UART_RECEIVER_INT);

    /* Reset and Disable the UART */

    DL_UART_reset(APP_UART_TRANSMITTER_INST);
    DL_UART_reset(APP_UART_RECEIVER_INST);
}

/* ========================================================================== */
/*                 Private Callback Handlers                                  */
/* ========================================================================== */

void APP_UART_TRANSMITTER_INT_Handler(void)
{
    /*ISR for Transmitter Transfer */

    uint32_t interruptStatus = DL_UART_getPendingInterrupt(APP_UART_TRANSMITTER_INST);
    switch (interruptStatus)
    {
        case DL_UART_IIDX_TX:
        {
            if (App_Uart_TxRemainingBytes > 0U)
            {
                uint32_t sentBytes =
                    DL_UART_fillTXFIFO(APP_UART_TRANSMITTER_INST, App_Uart_TxBufferPtr, App_Uart_TxRemainingBytes);
                App_Uart_TxRemainingBytes -= sentBytes;
                /*Shift the Tx_Buffer to discount already filled bytes */
                App_Uart_TxBufferPtr      += sentBytes;
            }
            if (App_Uart_TxRemainingBytes == 0U)
            {
                /* Disable TX interrupt as no more data to send */
                DL_UART_disableInterrupt(APP_UART_TRANSMITTER_INST, DL_UART_INTERRUPT_TX);
                /* Enable EOT interrupt to signal end of transmission */
                DL_UART_enableInterrupt(APP_UART_TRANSMITTER_INST, DL_UART_INTERRUPT_EOT_DONE);
            }

            break;
        }
        case DL_UART_IIDX_EOT_DONE:
        {
            App_Uart_IsTxComplete = true; /* All bytes sent, and EOT received */
            if (App_Uart_TxRemainingBytes > 0U)
            {
                App_Uart_TxErrorCount += 1U; /* EOT received but not all bytes sent , Throw Error */
            }
            /* Disable EOT interrupt after transmission is complete */
            DL_UART_disableInterrupt(APP_UART_TRANSMITTER_INST, DL_UART_INTERRUPT_EOT_DONE);

            break;
        }
        default:
        {
            break;
        }
    }
}

void APP_UART_RECEIVER_INT_Handler(void)
{
    /*ISR for Receiver Transfer */

    uint32_t interruptStatus = DL_UART_getPendingInterrupt(APP_UART_RECEIVER_INST);
    switch (interruptStatus)
    {
        case DL_UART_IIDX_RX:
        {
            App_Uart_ReceiveTillFifoEmptyOrDataOver();
            if (App_Uart_RxRemainingBytes == 0U)
            {
                /* Transaction Complete */
                /* We can safely wait for LTOUT to finish the transaction */

                DL_UART_disableInterrupt(APP_UART_RECEIVER_INST, DL_UART_INTERRUPT_RX);
                App_Uart_IsRxComplete = true;
            }
            break;
        }
        case DL_UART_IIDX_LTOUT:
        {
            App_Uart_ReceiveTillFifoEmptyOrDataOver();
            if (App_Uart_RxRemainingBytes > 0U)
            {
                /* This is an error Condition raise one */
                App_Uart_RxErrorCount += 1U;
            }
            /* Transaction Complete */
            /* Disable RX and LTOUT interrupts */
            DL_UART_disableInterrupt(APP_UART_RECEIVER_INST, DL_UART_INTERRUPT_RX | DL_UART_INTERRUPT_LTOUT);
            App_Uart_IsRxComplete = true;

            break;
        }
        default:
        {
            break;
        }
    }
}

/* ========================================================================== */
/*                 Test/Debug/Other Sections                                  */
/* ========================================================================== */
