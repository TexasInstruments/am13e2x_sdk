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

/* Standard includes */
#include <inttypes.h>
#include <string.h>

/* SDK includes */
#include "device.h"
#include "log.h"
#include "arch_interrupt.h"
#include "arch_cpu.h"
#include "log.h"

/* FreeRTOS includes */
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
#include "timers.h"

/* Example includes */
#include "ti_sdk_dl_config.h"
#include "ti_sdk_hal_config.h"

/* ========================================================================== */
/*                 Private Definitions and Macros                             */
/* ========================================================================== */
#define APP_MODBUSRTU_MAIN_TASK_STACK_SIZE_STACK_WORDS (2048U / sizeof(configSTACK_DEPTH_TYPE))
#define APP_MODBUSRTU_MAIN_TASK_PRIORITY               (configMAX_PRIORITIES - 1)
#define APP_MODBUSRTU_RTU_SILENCE_TIMER_TICKS          pdMS_TO_TICKS(5)
#define APP_MODBUSRTU_CMDBUFFER_MAX_SIZE_BYTES         (256U)

/* MODBUS RTU slave address and supported function codes */
#define APP_MODBUSRTU_SLAVE_ADDR                     (0x01U)
#define APP_MODBUSRTU_FUNCTION_CODE_READ_HOLDING_REG (0x03U)
#define APP_MODBUSRTU_FUNCTION_CODE_WRITE_SINGLE_REG (0x06U)
#define APP_MODBUSRTU_EXCEPTION_FUNCTION_CODE_MASK   (0x80U)
#define APP_MODBUSRTU_EXCEPTION_ILLEGAL_FUNCTION     (0x01U)
#define APP_MODBUSRTU_EXCEPTION_ILLEGAL_DATA_ADDRESS (0x02U)

/* This example supports a single holding register at address 0x0000 */
#define APP_MODBUSRTU_HOLDING_REG_ADDR (0x0000U)
#define APP_MODBUSRTU_HOLDING_REG_QTY  (0x0001U)

/* Frame sizes: SlaveAddr(1) + FunctionCode(1) + Data(4) + CRC16(2) */
#define APP_MODBUSRTU_MIN_FRAME_SIZE_BYTES           (4U)
#define APP_MODBUSRTU_CRC_SIZE_BYTES                 (2U)
#define APP_MODBUSRTU_READ_REQUEST_SIZE_BYTES        (8U)
#define APP_MODBUSRTU_WRITE_REQUEST_SIZE_BYTES       (8U)
#define APP_MODBUSRTU_RESPONSE_BUFFER_MAX_SIZE_BYTES (8U)

/* MODBUS RTU CRC16 parameters */
#define APP_MODBUSRTU_CRC16_INIT_VALUE (0xFFFFU)
#define APP_MODBUSRTU_CRC16_POLY_MASK  (0xA001U)

/* ========================================================================== */
/*                 Private Typedefs                                           */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Function Prototype                                 */
/* ========================================================================== */
static void     App_ModbusRtu_MainTask(void *);
static void     App_ModbusRtu_RtuSilenceTimerCallback(TimerHandle_t xExpiredTimer);
static uint16_t App_ModbusRtu_Crc16Calc(const uint8_t *bufferPtr, size_t sizeInBytes);
static void     App_ModbusRtu_ProcessCommand(void);
static void     App_ModbusRtu_Transmit(const uint8_t *bufPtr, size_t len);

/* ========================================================================== */
/*                 Private Variable Declaration                               */
/* ========================================================================== */
static StackType_t App_ModbusRtu_MainTaskStack[APP_MODBUSRTU_MAIN_TASK_STACK_SIZE_STACK_WORDS]
    __attribute__((aligned(portBYTE_ALIGNMENT)));
static StaticTask_t      App_ModbusRtu_MainTaskObj;
static TaskHandle_t      App_ModbusRtu_MainTaskHandle;
static uint32_t          App_ModbusRtu_RtuSilenceTimerCntr;
static TimerHandle_t     App_ModbusRtu_RtuSilenceTimerHandle;
static StaticTimer_t     App_ModbusRtu_RtuSilenceTimerBuffer;
static uint8_t           App_ModbusRtu_CmdBuffer[APP_MODBUSRTU_CMDBUFFER_MAX_SIZE_BYTES];
static size_t            App_ModbusRtu_CmdBufferEndIndex;
static SemaphoreHandle_t App_ModbusRtu_ByteRxSemHandle;
static StaticSemaphore_t App_ModbusRtu_ByteRxSemBuffer;
static uint16_t          App_ModbusRtu_HoldingRegValue;

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */
int main()
{
    Device_Init();
    SYSCFG_DL_init();
    SYSCFG_HAL_Init();

    App_ModbusRtu_MainTaskHandle =
        xTaskCreateStatic(App_ModbusRtu_MainTask, "Main", APP_MODBUSRTU_MAIN_TASK_STACK_SIZE_STACK_WORDS, NULL,
                          APP_MODBUSRTU_MAIN_TASK_PRIORITY, App_ModbusRtu_MainTaskStack, &App_ModbusRtu_MainTaskObj);

    configASSERT(App_ModbusRtu_MainTaskHandle != NULL);

    /*
        workaround for IAR Compile time error for release profile:
        Error[Pe550]:
          variable "App_ModbusRtu_MainTaskHandle" was set but never used
    */
    (void)App_ModbusRtu_MainTaskHandle;

    App_ModbusRtu_RtuSilenceTimerHandle = xTimerCreateStatic(
        "rtuSilenceTimer", APP_MODBUSRTU_RTU_SILENCE_TIMER_TICKS, pdFALSE, &App_ModbusRtu_RtuSilenceTimerCntr,
        &App_ModbusRtu_RtuSilenceTimerCallback, &App_ModbusRtu_RtuSilenceTimerBuffer);

    configASSERT(App_ModbusRtu_RtuSilenceTimerHandle != NULL);

    App_ModbusRtu_ByteRxSemHandle = xSemaphoreCreateBinaryStatic(&App_ModbusRtu_ByteRxSemBuffer);

    configASSERT(App_ModbusRtu_ByteRxSemHandle != NULL);

    vTaskStartScheduler();

    configASSERT(0);

    return 0;
}

/* ========================================================================== */
/*                 Private Functions                                          */
/* ========================================================================== */

static void App_ModbusRtu_MainTask(void *params)
{
    (void)params;

    while (TRUE)
    {
        sint32 uartApiStatus;
        /*
            Will start rx interrupt and since we dont know how many bytes
            we will recieve, will start with single byte transfer. Therefore
            for each byte will get an ISR which will call Uart_Hal_RxCompleteCallback.
        */

        memset(App_ModbusRtu_CmdBuffer, 0, sizeof(App_ModbusRtu_CmdBuffer));
        App_ModbusRtu_CmdBufferEndIndex   = 0;
        App_ModbusRtu_RtuSilenceTimerCntr = 0;

        do
        {
            uartApiStatus = Uart_Hal_RxInterrupt(&SYSCFG_HAL_ModbusRtuUart_Instance,
                                                 &App_ModbusRtu_CmdBuffer[App_ModbusRtu_CmdBufferEndIndex++], 1U);

            if (UART_HAL_ERROR_NONE == uartApiStatus)
            {
                /* Block until Uart_Hal_RxCompleteCallback() gives the semaphore
                 * from ISR context, signalling that the byte has been received. */
                (void)xSemaphoreTake(App_ModbusRtu_ByteRxSemHandle, portMAX_DELAY);
            }

        } while ((UART_HAL_ERROR_NONE == uartApiStatus) &&
                 (App_ModbusRtu_CmdBufferEndIndex < APP_MODBUSRTU_CMDBUFFER_MAX_SIZE_BYTES) &&
                 (App_ModbusRtu_RtuSilenceTimerCntr == 0));

        if (App_ModbusRtu_RtuSilenceTimerCntr != 0)
        {
            /* got a MODBUS RTU command */
            App_ModbusRtu_ProcessCommand();
        }
        else if (UART_HAL_ERROR_NONE != uartApiStatus)
        {
            /* some error with the rx function, abort the current transaction */
            uartApiStatus = Uart_Hal_RxAbort(&SYSCFG_HAL_ModbusRtuUart_Instance);

            configASSERT(UART_HAL_ERROR_NONE == uartApiStatus);
        }
        else if (App_ModbusRtu_CmdBufferEndIndex >= APP_MODBUSRTU_CMDBUFFER_MAX_SIZE_BYTES)
        {
            memset(App_ModbusRtu_CmdBuffer, 0, sizeof(App_ModbusRtu_CmdBuffer));
            App_ModbusRtu_CmdBufferEndIndex = 0;
        }
    }
}

/* Computes the MODBUS RTU CRC16 (polynomial mask 0xA001, initial value
 * 0xFFFF) over sizeInBytes bytes starting at bufferPtr. */
static uint16_t App_ModbusRtu_Crc16Calc(const uint8_t *bufferPtr, size_t sizeInBytes)
{
    uint16_t crc = APP_MODBUSRTU_CRC16_INIT_VALUE;
    size_t   byteIndex;
    uint8_t  bitIndex;

    for (byteIndex = 0; byteIndex < sizeInBytes; byteIndex++)
    {
        crc ^= (uint16_t)bufferPtr[byteIndex];

        for (bitIndex = 0U; bitIndex < 8U; bitIndex++)
        {
            if ((crc & 0x0001U) != 0U)
            {
                crc = (uint16_t)((crc >> 1U) ^ APP_MODBUSRTU_CRC16_POLY_MASK);
            }
            else
            {
                crc = (uint16_t)(crc >> 1U);
            }
        }
    }

    return crc;
}

/* Parses the received frame in App_ModbusRtu_CmdBuffer, validates the slave
 * address and CRC, executes a single-holding-register read (function code
 * 0x03) or write (function code 0x06), and transmits the MODBUS RTU
 * response (normal or exception) back. */
static void App_ModbusRtu_ProcessCommand(void)
{
    uint8_t  responseBuffer[APP_MODBUSRTU_RESPONSE_BUFFER_MAX_SIZE_BYTES];
    size_t   responseSizeBytes = 0;
    uint16_t computedCrc;
    uint16_t receivedCrc;
    uint16_t responseCrc;
    uint8_t  functionCode;

    if ((App_ModbusRtu_CmdBufferEndIndex < APP_MODBUSRTU_MIN_FRAME_SIZE_BYTES) ||
        (App_ModbusRtu_CmdBuffer[0] != APP_MODBUSRTU_SLAVE_ADDR))
    {
        /* Frame too short, or not addressed to this slave - silently drop it */
    }
    else
    {
        computedCrc = App_ModbusRtu_Crc16Calc(App_ModbusRtu_CmdBuffer,
                                              App_ModbusRtu_CmdBufferEndIndex - APP_MODBUSRTU_CRC_SIZE_BYTES);
        receivedCrc =
            (uint16_t)((uint16_t)
                           App_ModbusRtu_CmdBuffer[App_ModbusRtu_CmdBufferEndIndex - APP_MODBUSRTU_CRC_SIZE_BYTES] |
                       (uint16_t)((uint16_t)App_ModbusRtu_CmdBuffer[App_ModbusRtu_CmdBufferEndIndex - 1U] << 8U));

        if (computedCrc != receivedCrc)
        {
            /* CRC mismatch - silently drop the frame, per MODBUS RTU spec */
        }
        else
        {
            functionCode = App_ModbusRtu_CmdBuffer[1];

            if (APP_MODBUSRTU_FUNCTION_CODE_READ_HOLDING_REG == functionCode)
            {
                uint16_t startAddr =
                    (uint16_t)(((uint16_t)App_ModbusRtu_CmdBuffer[2] << 8U) | (uint16_t)App_ModbusRtu_CmdBuffer[3]);
                uint16_t qty =
                    (uint16_t)(((uint16_t)App_ModbusRtu_CmdBuffer[4] << 8U) | (uint16_t)App_ModbusRtu_CmdBuffer[5]);

                if ((startAddr == APP_MODBUSRTU_HOLDING_REG_ADDR) && (qty == APP_MODBUSRTU_HOLDING_REG_QTY))
                {
                    responseBuffer[0] = APP_MODBUSRTU_SLAVE_ADDR;
                    responseBuffer[1] = APP_MODBUSRTU_FUNCTION_CODE_READ_HOLDING_REG;
                    responseBuffer[2] = 2U;
                    responseBuffer[3] = (uint8_t)(App_ModbusRtu_HoldingRegValue >> 8U);
                    responseBuffer[4] = (uint8_t)(App_ModbusRtu_HoldingRegValue & 0xFFU);
                    responseSizeBytes = 5U;
                }
                else
                {
                    responseBuffer[0] = APP_MODBUSRTU_SLAVE_ADDR;
                    responseBuffer[1] = functionCode | APP_MODBUSRTU_EXCEPTION_FUNCTION_CODE_MASK;
                    responseBuffer[2] = APP_MODBUSRTU_EXCEPTION_ILLEGAL_DATA_ADDRESS;
                    responseSizeBytes = 3U;
                }
            }
            else if (APP_MODBUSRTU_FUNCTION_CODE_WRITE_SINGLE_REG == functionCode)
            {
                uint16_t regAddr =
                    (uint16_t)(((uint16_t)App_ModbusRtu_CmdBuffer[2] << 8U) | (uint16_t)App_ModbusRtu_CmdBuffer[3]);

                if (regAddr == APP_MODBUSRTU_HOLDING_REG_ADDR)
                {
                    App_ModbusRtu_HoldingRegValue =
                        (uint16_t)(((uint16_t)App_ModbusRtu_CmdBuffer[4] << 8U) | (uint16_t)App_ModbusRtu_CmdBuffer[5]);

                    /* Successful write response echoes the request's address/value fields */
                    responseBuffer[0] = App_ModbusRtu_CmdBuffer[0];
                    responseBuffer[1] = App_ModbusRtu_CmdBuffer[1];
                    responseBuffer[2] = App_ModbusRtu_CmdBuffer[2];
                    responseBuffer[3] = App_ModbusRtu_CmdBuffer[3];
                    responseBuffer[4] = App_ModbusRtu_CmdBuffer[4];
                    responseBuffer[5] = App_ModbusRtu_CmdBuffer[5];
                    responseSizeBytes = 6U;
                }
                else
                {
                    responseBuffer[0] = APP_MODBUSRTU_SLAVE_ADDR;
                    responseBuffer[1] = functionCode | APP_MODBUSRTU_EXCEPTION_FUNCTION_CODE_MASK;
                    responseBuffer[2] = APP_MODBUSRTU_EXCEPTION_ILLEGAL_DATA_ADDRESS;
                    responseSizeBytes = 3U;
                }
            }
            else
            {
                responseBuffer[0] = APP_MODBUSRTU_SLAVE_ADDR;
                responseBuffer[1] = functionCode | APP_MODBUSRTU_EXCEPTION_FUNCTION_CODE_MASK;
                responseBuffer[2] = APP_MODBUSRTU_EXCEPTION_ILLEGAL_FUNCTION;
                responseSizeBytes = 3U;
            }

            responseCrc                             = App_ModbusRtu_Crc16Calc(responseBuffer, responseSizeBytes);
            responseBuffer[responseSizeBytes]       = (uint8_t)(responseCrc & 0xFFU);
            responseBuffer[responseSizeBytes + 1U]  = (uint8_t)(responseCrc >> 8U);
            responseSizeBytes                      += APP_MODBUSRTU_CRC_SIZE_BYTES;

            (void)App_ModbusRtu_Transmit(responseBuffer, (uint32_t)responseSizeBytes);
        }
    }
}
static void App_ModbusRtu_Transmit(const uint8_t *bufPtr, size_t len)
{
    sint32                apiStatus;
    Uart_Hal_TxStatusType txStatus;

    if ((bufPtr != NULL_PTR) && (len > 0U))
    {
        /* Start polling TX for buffer */
        apiStatus = Uart_Hal_TxPolling(&SYSCFG_HAL_ModbusRtuUart_Instance, (uint8 *)bufPtr, len);

        if (apiStatus == UART_HAL_ERROR_NONE)
        {
            /* Wait for TX to complete */
            do
            {
                apiStatus = Uart_Hal_TxContinuePolling(&SYSCFG_HAL_ModbusRtuUart_Instance, &txStatus);
            } while ((apiStatus == UART_HAL_ERROR_NONE) && (txStatus.IsTxComplete == FALSE) &&
                     (txStatus.ErrorCodeMask == 0U));
        }
    }
}

/* ========================================================================== */
/*                 Private Callback Handlers                                  */
/* ========================================================================== */

void MODBUS_RTU_UART_INT_Handler(void)
{
    Uart_Hal_InterruptHandler(&SYSCFG_HAL_ModbusRtuUart_Instance);
}

void Uart_Hal_RxCompleteCallback(Uart_Hal_InstanceType *instancePtr, Uart_Hal_RxStatusType *statusPtr,
                                 void *userArgsPtr)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;

    if (&SYSCFG_HAL_ModbusRtuUart_Instance == instancePtr)
    {
        (void)instancePtr;
        (void)userArgsPtr;

        // if (statusPtr->ErrorCodeMask == 0)
        {
            App_ModbusRtu_RtuSilenceTimerCntr = 0;
            (void)xTimerResetFromISR(App_ModbusRtu_RtuSilenceTimerHandle, &xHigherPriorityTaskWoken);
            (void)xSemaphoreGiveFromISR(App_ModbusRtu_ByteRxSemHandle, &xHigherPriorityTaskWoken);
        }
    }

    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}

static void App_ModbusRtu_RtuSilenceTimerCallback(TimerHandle_t xExpiredTimer)
{
    (void)xExpiredTimer;

    /* Silence period elapsed with no further bytes received - flag the
     * do-while loop's exit condition and unblock App_ModbusRtu_MainTask()
     * so it re-checks the loop condition and exits. Software timer
     * callbacks run in the timer service/daemon task context, not ISR
     * context, so the non-ISR semaphore API is used here. */
    App_ModbusRtu_RtuSilenceTimerCntr++;
    (void)xSemaphoreGive(App_ModbusRtu_ByteRxSemHandle);
}

/* ========================================================================== */
/*                 Test/Debug/Other Sections                                  */
/* ========================================================================== */
