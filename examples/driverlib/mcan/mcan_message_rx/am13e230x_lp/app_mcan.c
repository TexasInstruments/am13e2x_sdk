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
#include <stdio.h>
#include <string.h>

/* SDK include */
#include "log.h"
#include "device.h"
#include "Std_Types.h"
#include "dl_gpio.h"
#include "dl_mcan.h"

/* Syscfg include */
#include "ti_sdk_dl_config.h"

/* App include */
#include "app_cfg.h"
#include "main.h"

/* ========================================================================== */
/*                 Private Definitions and Macros                             */
/* ========================================================================== */

#define APP_MCANRX_RXBUFF_INDEX (0U)

/* CAN Classic maximum data length */
#define APP_MCANRX_CAN_CLASSIC_MAX_DLC   (8U) /* Maximum DLC for standard CAN */
#define APP_MCANRX_CAN_CLASSIC_MAX_BYTES (8U) /* Maximum payload for standard CAN */

/* CAN FD DLC (Data Length Code) values for extended payload sizes */
#define APP_MCANRX_DLC_12_BYTES (9U)  /* DLC=9 represents 12 bytes in CAN FD */
#define APP_MCANRX_DLC_16_BYTES (10U) /* DLC=10 represents 16 bytes in CAN FD */
#define APP_MCANRX_DLC_20_BYTES (11U) /* DLC=11 represents 20 bytes in CAN FD */
#define APP_MCANRX_DLC_24_BYTES (12U) /* DLC=12 represents 24 bytes in CAN FD */
#define APP_MCANRX_DLC_32_BYTES (13U) /* DLC=13 represents 32 bytes in CAN FD */
#define APP_MCANRX_DLC_48_BYTES (14U) /* DLC=14 represents 48 bytes in CAN FD */
#define APP_MCANRX_DLC_64_BYTES (15U) /* DLC=15 represents 64 bytes in CAN FD */

/* Timeout for MCAN mode transition (in loop iterations, ~100ms at typical CPU speed) */
#define APP_MCANRX_MODE_TIMEOUT_LOOPS (1000000U)

/* ========================================================================== */
/*                 Static Variable Declaration                                */
/* ========================================================================== */

/* Error code strings for debug output */
static const char *App_McanRx_ErrCodeStr[] = {"No Error",   "Stuff Error", "Form Error", "Ack Error",
                                              "Bit1 Error", "Bit0 Error",  "CRC Error",  "No Change"};

static volatile uint32_t App_McanRx_InterruptLine1Status;
static volatile bool     App_McanRx_ServiceInt;

static DL_MCAN_RxBufElement App_McanRx_RxMsg;
static DL_MCAN_RxFIFOStatus App_McanRx_RxFS;

static const uint32_t App_McanRx_ErrIntrMask = DL_MCAN_INTR_SRC_PROTOCOL_ERR_ARB | DL_MCAN_INTR_SRC_PROTOCOL_ERR_DATA |
                                               DL_MCAN_INTR_SRC_BUS_OFF_STATUS | DL_MCAN_INTR_SRC_WARNING_STATUS |
                                               DL_MCAN_INTR_SRC_ERR_PASSIVE | DL_MCAN_INTR_SRC_BIT_ERR_UNCORRECTED;
static const uint32_t App_McanRx_RxFifo0Mask =
    DL_MCAN_INTR_SRC_RX_FIFO0_NEW_MSG | DL_MCAN_INTR_SRC_RX_FIFO0_WATERMARK | DL_MCAN_INTR_SRC_RX_FIFO0_FULL;
static const uint32_t App_McanRx_RxBuffMask = DL_MCAN_INTR_SRC_HIGH_PRIO_MSG;

/* Byte counts for CAN FD extended DLC values (DLC 9..15) */
static const uint32_t App_McanRx_FdDlcToBytes[] = {12U, 16U, 20U, 24U, 32U, 48U, 64U};

static void     App_McanRx_PrintBusStatus(void);
static void     App_McanRx_ReadRxMsgFromFifo0(void);
static uint32_t App_McanRx_toBytes(uint32_t dlc, uint32_t fdf);
static void     App_McanRx_PrintFrame(const DL_MCAN_RxBufElement *rxFrameConfig);
static void     App_McanRx_ReadRxBuff(void);
static void     App_McanRx_ConfigUart(void);
static void     App_McanRx_Uart_Transmit(const uint8 *bufPtr, uint32_t len);
static void     App_McanRx_Uart_StringOutput(const char *str);
static void     App_McanRx_Uart_CharOutput(const char ch);

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

int32_t App_McanRx_Init(void)
{
    int32_t  status;
    uint32_t timeoutCounter = 0U;

    Device_Init();
    SYSCFG_DL_init();

    App_McanRx_ServiceInt           = false;
    App_McanRx_InterruptLine1Status = 0U;
    status                          = APP_MCANRX_STATUS_PASS;

    /* Wait for MCAN to enter normal operation mode with timeout */
    while (DL_MCAN_OPERATION_MODE_NORMAL != DL_MCAN_getOpMode(MCAN_INST))
    {
        timeoutCounter++;
        if (timeoutCounter >= APP_MCANRX_MODE_TIMEOUT_LOOPS)
        {
            /* Timeout occurred - MCAN failed to enter normal mode */
            status = APP_MCANRX_STATUS_FAIL;
            break;
        }
    }

    if (APP_MCANRX_STATUS_PASS == status)
    {
        /*
            Clear STB pin of TCAN3414D to enable it.
        */
        DL_GPIO_clearPins(GPIO_GRP_0_PORT, GPIO_GRP_0_TCAN_STB_PIN);

        App_McanRx_ConfigUart();

        LOG("\r\nCAN RX started\r\n");
    }

    return status;
}

int32_t App_McanRx_WaitForRxEvent(void)
{
    int32_t status = APP_MCANRX_STATUS_PASS;

    while (false == App_McanRx_ServiceInt)
    {
        ;
    }

    if (0U != (App_McanRx_InterruptLine1Status & App_McanRx_ErrIntrMask))
    {
        /* some error has occured */
        App_McanRx_PrintBusStatus();
        status = APP_MCANRX_STATUS_FAIL;
    }
    else
    {
        if (0U != (App_McanRx_InterruptLine1Status & App_McanRx_RxFifo0Mask))
        {
            // got new frame in FIFO0
            App_McanRx_ReadRxMsgFromFifo0();
        }
        else
        {
            /* no action */
        }

        if (0U != (App_McanRx_InterruptLine1Status & App_McanRx_RxBuffMask))
        {
            // got new frame in RX BUFF
            App_McanRx_ReadRxBuff();
        }
        else
        {
            /* no action */
        }
    }

    App_McanRx_ServiceInt   = false;
    App_McanRx_RxFS.fillLvl = 0U;

    return status;
}

static void App_McanRx_ReadRxMsgFromFifo0(void)
{
    do
    {
        DL_MCAN_getRxFIFOStatus(MCAN_INST, &App_McanRx_RxFS);
        DL_MCAN_readMsgRam(MCAN_INST, DL_MCAN_MEM_TYPE_FIFO, 0U, App_McanRx_RxFS.num, &App_McanRx_RxMsg);
        DL_MCAN_writeRxFIFOAck(MCAN_INST, App_McanRx_RxFS.num, App_McanRx_RxFS.getIdx);
        LOG("==== MCAN RX FIFO FRAME ====\r\n");
        App_McanRx_PrintFrame(&App_McanRx_RxMsg);
    } while (App_McanRx_RxFS.fillLvl > 0);
}

static void App_McanRx_ReadRxBuff(void)
{
    DL_MCAN_RxBufElement rxFrameConfig;

    DL_MCAN_readMsgRam(MCAN_INST, DL_MCAN_MEM_TYPE_BUF, APP_MCANRX_RXBUFF_INDEX, DL_MCAN_RX_FIFO_NUM_0, &rxFrameConfig);

    LOG("==== MCAN RX BUFF FRAME ====\r\n");

    App_McanRx_PrintFrame(&rxFrameConfig);
}

static void App_McanRx_PrintFrame(const DL_MCAN_RxBufElement *rxFrameConfig)
{
    uint32_t dataSzBytes;

    dataSzBytes = App_McanRx_toBytes(rxFrameConfig->dlc, rxFrameConfig->fdf);

    LOG("ID = %x\tXTD = %x\tData Size = %u Bytes\t", rxFrameConfig->id, rxFrameConfig->xtd, dataSzBytes);

    if (0 == rxFrameConfig->fdf)
    {
        LOG("Standard Frame Format");
    }
    else
    {
        LOG("CAN FD Frame Format");
    }

    for (uint32_t i = 0; i < dataSzBytes; i++)
    {
        if ((i % 8) == 0)
        {
            LOG("\r\n");
        }
        LOG("%02X ", rxFrameConfig->data[i]);
    }

    LOG("\r\n");
}

static void App_McanRx_PrintBusStatus(void)
{
    DL_MCAN_ProtocolStatus protStatus;
    DL_MCAN_ErrCntStatus   errCnt;

    DL_MCAN_getProtocolStatus(MCAN_INST, &protStatus);
    DL_MCAN_getErrCounters(MCAN_INST, &errCnt);

    LOG("=== MCAN Bus Status ===\r\n");
    LOG("Bus Off: %s\r\n", protStatus.busOffStatus ? "YES" : "No");
    LOG("Error Passive: %s\r\n", protStatus.errPassive ? "YES" : "No");
    LOG("Warning Status: %s\r\n", protStatus.warningStatus ? "YES" : "No");
    LOG("Last Error Code: %s\r\n", App_McanRx_ErrCodeStr[protStatus.lastErrCode & 0x7U]);
    LOG("Data Phase Error: %s\r\n", App_McanRx_ErrCodeStr[protStatus.dlec & 0x7U]);
    LOG("TX Error Count: %u\r\n", errCnt.transErrLogCnt);
    LOG("RX Error Count: %u\r\n", errCnt.recErrCnt);
    LOG("Activity: %s\r\n", protStatus.act == 0U   ? "Synchronizing"
                            : protStatus.act == 1U ? "Idle"
                            : protStatus.act == 2U ? "Receiver"
                                                   : "Transmitter");
    LOG("Protocol Exception: %s\r\n", protStatus.pxe ? "YES" : "No");
    LOG("TDC Value: %u\r\n", protStatus.tdcv);
    LOG("=======================\r\n");
}

/* ========================================================================== */
/*                 Interrupt Handlers                                         */
/* ========================================================================== */

void MCAN0_IRQHandler(void)
{
    switch (DL_MCAN_getPendingInterrupt(MCAN_INST))
    {
        case DL_MCAN_IIDX_LINE1:
            /* Check MCAN interrupts fired during TX/RX of CAN package */
            App_McanRx_InterruptLine1Status = DL_MCAN_getIntrStatus(MCAN_INST);
            DL_MCAN_clearIntrStatus(MCAN_INST, App_McanRx_InterruptLine1Status, DL_MCAN_INTR_SRC_MCAN_LINE_1);

            App_McanRx_ServiceInt = true;
            break;
        default:
            break;
    }
}

static uint32_t App_McanRx_toBytes(uint32_t dlc, uint32_t fdf)
{
    uint32_t sizeBytes = 0U;
    uint32_t fdDlcIdx;

    if (0U == fdf)
    {
        if (dlc <= APP_MCANRX_CAN_CLASSIC_MAX_DLC)
        {
            sizeBytes = dlc;
        }
        else
        {
            sizeBytes = APP_MCANRX_CAN_CLASSIC_MAX_BYTES;
        }
    }
    else
    {
        if (dlc <= APP_MCANRX_CAN_CLASSIC_MAX_DLC)
        {
            sizeBytes = dlc;
        }
        else
        {
            fdDlcIdx = dlc - (APP_MCANRX_CAN_CLASSIC_MAX_DLC + 1U);
            if (fdDlcIdx < (uint32_t)(sizeof(App_McanRx_FdDlcToBytes) / sizeof(App_McanRx_FdDlcToBytes[0U])))
            {
                sizeBytes = App_McanRx_FdDlcToBytes[fdDlcIdx];
            }
            else
            {
                sizeBytes = 64U;
            }
        }
    }

    return sizeBytes;
}

static void App_McanRx_ConfigUart(void)
{
    LOG_REGISTER_OUTPUT(App_McanRx_Uart_StringOutput, App_McanRx_Uart_CharOutput);
}

/*
 * Output a string to UART.
 * This function is compatible with Log_StringOutputType.
 */
static void App_McanRx_Uart_StringOutput(const char *str)
{
    if (str != NULL_PTR)
    {
        uint32_t len = (uint32_t)strlen(str);
        App_McanRx_Uart_Transmit((const uint8 *)str, len);
    }
}

/*
 * Output a single character to UART.
 * This function is compatible with Log_CharOutputType.
 */
static void App_McanRx_Uart_CharOutput(const char ch)
{
    uint8 txByte = (uint8)ch;
    App_McanRx_Uart_Transmit(&txByte, 1U);
}

/*
 * Transmit a buffer via UART in polling mode.
 * This function blocks until all bytes are transmitted.
 */
static void App_McanRx_Uart_Transmit(const uint8 *bufPtr, uint32_t lenBytes)
{
    for (uint32_t bytesSent = 0; bytesSent < lenBytes; bytesSent++)
    {
        DL_UART_transmitDataBlocking(APP_LOGUART_INST, *(bufPtr + bytesSent));
    }
}
