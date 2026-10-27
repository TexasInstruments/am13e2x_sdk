/*
 * Copyright (C) 2026 Texas Instruments Incorporated
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * Redistributions of source code must retain the above copyright
 * notice, this list of conditions and the following disclaimer.
 *
 * Redistributions in binary form must reproduce the above copyright
 * notice, this list of conditions and the following disclaimer in the
 * documentation and/or other materials provided with the distribution.
 *
 * Neither the name of Texas Instruments Incorporated nor the names of
 * its contributors may be used to endorse or promote products derived
 * from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 * "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 * LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
 * A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
 * OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
 * SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
 * LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
 * DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
 * THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/*
 * Firmware update over UART (UC4, 115200 8N1) running concurrently with a
 * real-time timer ISR, to demonstrate that the update happens transparently
 * in the background. See README_AM13E230X.md for the protocol and status LED
 * behavior, and fw_update.h for the wire format and state machine.
 */

#include <stdbool.h>
#include <string.h>

/* Example board config (includes device.h, ti_sdk_dl_config.h, ti_sdk_hal_config.h) */
#include "app_cfg.h"

/* Firmware update implementation */
#include "fw_update.h"

/* ========================================================================== */
/*                 Private Variable Declarations                              */
/* ========================================================================== */

static FwUpdate_InstanceType App_FwUpdate_Instance;

/* Receive buffer for one 262-byte wire packet (FwUpdate_CmdPacketType is packed) */
static FwUpdate_CmdPacketType App_FwUpdate_RxPkt;

/*
 * Callback copies received packet data here. fw_update reads from this buffer during
 * ProcessPacket(). Enables non-blocking operation where the main loop stays responsive
 * and the ISR just signals data availability.
 */
static FwUpdate_CmdPacketType FwUpdate_RxPacketBuffer;

/* Volatile flag set by Uart_Hal_RxCompleteCallback to signal packet received */
static volatile bool App_FwUpdate_PacketReady;

/* Counts APP_TIMER_0 ISR hits; wraps every APP_TIMER_LED_TOGGLE_TICKS to toggle the LED */
static volatile uint32 App_Timer_TickCount;

/* Counts APP_TIMER_0 ISR hits for the status LED; wraps at whichever blink
 * period matches the current fw_update state */
static volatile uint32 App_StatusLed_TickCount;

/* Latches the last non-zero TX failure (either Uart_Hal_TxInterrupt() failing
 * to start, or Uart_Hal_TxStatusType.ErrorCodeMask at completion); 0 = no
 * error seen. Diagnostic only - inspect via debugger, no UART to log to. */
static volatile uint32 App_Uart_LastTxErrorMask;

/* ========================================================================== */
/*                 Private Function Prototypes                                */
/* ========================================================================== */

static sint32 App_FwUpdate_SendAck_Async(uint32 seqNum, sint32 errorCode);

/* ========================================================================== */
/*                 Interrupt Handlers                                         */
/* ========================================================================== */

/*
 * Timer ISR, NVIC priority 0 (highest) - can preempt APP_UART_Handler.
 * Fires every 50 us: toggles the heartbeat LED every APP_TIMER_LED_TOGGLE_TICKS
 * ticks, and drives the status LED per the current fw_update state (see
 * README_AM13E230X.md).
 */
void APP_TIMER_0_INT_Handler(void)
{
    FwUpdate_StateType fwState;

    switch (DL_TimerG_getPendingInterrupt(APP_TIMER_0_INST))
    {
        case DL_TIMER_IIDX_ZERO:
            App_Timer_TickCount++;
            if (App_Timer_TickCount >= APP_TIMER_LED_TOGGLE_TICKS)
            {
                DL_GPIO_togglePins(APP_HEARTBEAT_LED_PORT, APP_HEARTBEAT_LED_PIN);
                App_Timer_TickCount = 0U;
            }
            else
            {
            }

            App_StatusLed_TickCount++;
            fwState = App_FwUpdate_Instance.CurrentState;
            switch (fwState)
            {
                case FW_UPDATE_STATE_IDLE:
                    /* Pin is active-low: setPins drives it high, which is "off" */
                    DL_GPIO_setPins(APP_STATUS_LED_PORT, APP_STATUS_LED_PIN);
                    App_StatusLed_TickCount = 0U;
                    break;

                case FW_UPDATE_STATE_COMPLETE:
                    /* Pin is active-low: clearPins drives it low, which is "on" */
                    DL_GPIO_clearPins(APP_STATUS_LED_PORT, APP_STATUS_LED_PIN);
                    App_StatusLed_TickCount = 0U;
                    break;

                case FW_UPDATE_STATE_ERROR:
                    if (App_StatusLed_TickCount >= APP_STATUS_LED_FAST_BLINK_TICKS)
                    {
                        DL_GPIO_togglePins(APP_STATUS_LED_PORT, APP_STATUS_LED_PIN);
                        App_StatusLed_TickCount = 0U;
                    }
                    else
                    {
                    }
                    break;

                case FW_UPDATE_STATE_READY:
                case FW_UPDATE_STATE_DOWNLOADING:
                default:
                    if (App_StatusLed_TickCount >= APP_STATUS_LED_SLOW_BLINK_TICKS)
                    {
                        DL_GPIO_togglePins(APP_STATUS_LED_PORT, APP_STATUS_LED_PIN);
                        App_StatusLed_TickCount = 0U;
                    }
                    else
                    {
                    }
                    break;
            }
            break;
        default:
            break;
    }
}

/* UC4 UART ISR, NVIC priority 1. Services the TX/RX FIFOs and fires the
 * Uart_Hal_*CompleteCallback() below when a transfer finishes. */
void APP_UART_Handler(void)
{
    Uart_Hal_InterruptHandler(&SYSCFG_HAL_UART0_Instance);
}

/* ========================================================================== */
/*                 UART HAL Callbacks                                         */
/* ========================================================================== */

/*
 * Called by Uart_Hal_InterruptHandler when all requested RX bytes have been
 * received. Overrides the __WEAK stub in Uart_Hal.c.
 *
 * Re-arms the next receive here, in ISR context, rather than in the main
 * loop, so the UART is always listening and never misses the start of the
 * next packet while the main loop is busy processing the current one.
 */
void Uart_Hal_RxCompleteCallback(Uart_Hal_InstanceType *instancePtr, Uart_Hal_RxStatusType *statusPtr,
                                 void *userArgsPtr)
{
    /* Always NULL_PTR - no per-call user context is registered for this instance */
    (void)userArgsPtr;

    if ((instancePtr == &SYSCFG_HAL_UART0_Instance) && (statusPtr != NULL_PTR))
    {
        memcpy((uint8 *)&FwUpdate_RxPacketBuffer, (uint8 *)&App_FwUpdate_RxPkt, FW_UPDATE_PACKET_TOTAL_SIZE);

        App_FwUpdate_PacketReady = true;

        Uart_Hal_RxInterrupt(&SYSCFG_HAL_UART0_Instance, (uint8 *)&App_FwUpdate_RxPkt, FW_UPDATE_PACKET_TOTAL_SIZE);
    }
}

/*
 * Called by Uart_Hal_InterruptHandler when all requested TX bytes have been
 * transmitted. Overrides the __WEAK stub in Uart_Hal.c.
 */
void Uart_Hal_TxCompleteCallback(Uart_Hal_InstanceType *instancePtr, Uart_Hal_TxStatusType *statusPtr,
                                 void *userArgsPtr)
{
    /* Always NULL_PTR - no per-call user context is registered for this instance */
    (void)userArgsPtr;

    if ((instancePtr == &SYSCFG_HAL_UART0_Instance) && (statusPtr != NULL_PTR))
    {
        if (statusPtr->ErrorCodeMask != 0U)
        {
            App_Uart_LastTxErrorMask = statusPtr->ErrorCodeMask;
        }
        else
        {
        }
    }
}

/* ========================================================================== */
/*                 Main Function                                              */
/* ========================================================================== */

int main(void)
{
    sint32 apiStatus          = 0;
    uint32 targetFlashAddress = 0U;

    App_Init();
    /* This timer and the LED blink is a synonymous representation of an application executing in multi-context with
     * continous task-switch case.*/
    DL_TimerG_startCounter(APP_TIMER_0_INST);
    targetFlashAddress = APP_FW_UPDATE_BANK_ADDRESS;

    apiStatus = FwUpdate_Init(&App_FwUpdate_Instance, targetFlashAddress);
    if (apiStatus == (sint32)FW_UPDATE_ERROR_NONE)
    {
        /* Start listening for first packet; RX callback re-arms itself thereafter */
        Uart_Hal_RxInterrupt(&SYSCFG_HAL_UART0_Instance, (uint8 *)&App_FwUpdate_RxPkt, FW_UPDATE_PACKET_TOTAL_SIZE);
    }

    /* Non-blocking main loop — timer ISR keeps preempting on schedule regardless */
    while (1)
    {
        if (App_FwUpdate_PacketReady)
        {
            apiStatus = FwUpdate_ProcessPacket(&App_FwUpdate_Instance, &FwUpdate_RxPacketBuffer);

            apiStatus = App_FwUpdate_SendAck_Async(FwUpdate_RxPacketBuffer.SequenceNumber, apiStatus);
            if (apiStatus != (sint32)FW_UPDATE_ERROR_NONE)
            {
                App_Uart_LastTxErrorMask = (uint32)apiStatus;
            }
            else
            {
            }

            App_FwUpdate_PacketReady = false;
        }
    }

    return 0;
}

/* ========================================================================== */
/*                 Private Functions                                          */
/* ========================================================================== */

/*
 * Non-blocking ACK transmission.
 * Asks fw_update to build the ACK packet, then starts interrupt-driven TX
 * and returns immediately.
 */
static sint32 App_FwUpdate_SendAck_Async(uint32 seqNum, sint32 errorCode)
{
    sint32                 retVal = -1;
    FwUpdate_AckPacketType ackPkt = {0U};

    retVal = FwUpdate_CreateAckPacket(seqNum, errorCode, &ackPkt);
    if (retVal == (sint32)FW_UPDATE_ERROR_NONE)
    {
        retVal = Uart_Hal_TxInterrupt(&SYSCFG_HAL_UART0_Instance, (uint8 *)&ackPkt, FW_UPDATE_ACK_PACKET_SIZE);
    }
    else
    {
        /* ACK packet creation failed - nothing to transmit */
    }

    return retVal;
}
