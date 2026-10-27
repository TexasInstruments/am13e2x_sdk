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

/**
 * @file app_mcan.c
 * @brief MCAN FIFO Loopback - Device-specific implementation for AM13E2X
 *
 * This file contains the device-specific MCAN implementation using
 * TX FIFO for transmission and RX FIFO0 for reception.
 */

/* STD include */
#include <string.h>

/* SDK includes */
#include "ti_sdk_dl_config.h"

/* app includes */
#include "app_cfg.h"
#include "app_mcan.h"

/* ========================================================================== */
/*                 Private Definitions and Macros                             */
/* ========================================================================== */

#define APP_MCAN_STD_ID          (0x4U)
#define APP_MCAN_MAX_PAYLOAD_LEN DL_MCAN_MAX_PAYLOAD_BYTES

/* ========================================================================== */
/*                 Private Type Definitions                                   */
/* ========================================================================== */

/* ========================================================================== */
/*                 Private Variables                                          */
/* ========================================================================== */

static volatile bool        App_Mcan_IsRxCompleteFlag = false;
static volatile bool        App_Mcan_IsRxErrorFlag    = false;
static DL_MCAN_RxBufElement App_Mcan_RxElem;

/* ========================================================================== */
/*                 Private Function Declarations                              */
/* ========================================================================== */

/**
 * @brief Converts byte length to CAN FD DLC (Data Length Code) value
 *
 * For CAN FD, DLC encoding:
 *   - 0-8  bytes: DLC = byte count (0-8)
 *   - 9-12 bytes: DLC = 9
 *   - 13-16 bytes: DLC = 10
 *   - 17-20 bytes: DLC = 11
 *   - 21-24 bytes: DLC = 12
 *   - 25-32 bytes: DLC = 13
 *   - 33-48 bytes: DLC = 14
 *   - 49-64 bytes: DLC = 15
 *
 * @note This example only supports up to APP_MCAN_MAX_PAYLOAD_LEN bytes,
 *       so DLC values 9-15 are not used.
 *
 * @param[in] lenBytes Number of data bytes to encode
 *
 * @return CAN FD DLC value (0-15)
 */
static uint8_t App_Mcan_BytesToDlc(size_t lenBytes);

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

void App_Mcan_Init(void)
{
    App_Mcan_IsRxCompleteFlag = false;
    App_Mcan_IsRxErrorFlag    = false;
}

int32_t App_Mcan_SendCanTxFrame(const uint8_t *dataPtr, size_t lenBytes)
{
    int32_t              retVal;
    DL_MCAN_TxBufElement txBuffElement;
    DL_MCAN_TxFIFOStatus txFifoStatus;
    uint32_t             txFifoPutIdx;
    size_t               copyLen;

    if ((NULL == dataPtr) || (0U == lenBytes))
    {
        retVal = APP_API_ERROR;
    }
    else
    {
        /* Calculate actual bytes to copy (limited by APP_MCAN_MAX_PAYLOAD_LEN) */
        copyLen = (lenBytes > APP_MCAN_MAX_PAYLOAD_LEN) ? APP_MCAN_MAX_PAYLOAD_LEN : lenBytes;

        /* Initialize TX element structure */
        (void)memset(&txBuffElement, 0, sizeof(DL_MCAN_TxBufElement));

        /* Configure message header */
        txBuffElement.id  = (APP_MCAN_STD_ID << 18U);     /* Standard ID shifted to proper position */
        txBuffElement.rtr = 0U;                           /* Not a remote frame */
        txBuffElement.xtd = 0U;                           /* Standard identifier (11-bit) */
        txBuffElement.esi = 0U;                           /* Error state indicator - recessive */
        txBuffElement.dlc = App_Mcan_BytesToDlc(copyLen); /* DLC based on actual bytes to transmit */
        txBuffElement.brs = 1U;                           /* Bit rate switching enabled */
        txBuffElement.fdf = 1U;                           /* CAN FD format */
        txBuffElement.efc = 0U;                           /* Don't store TX event */
        txBuffElement.mm  = 0U;                           /* Message marker */

        /* Copy data to TX element */
        (void)memcpy(txBuffElement.data, dataPtr, copyLen);

        /* Get TX FIFO status and check if full */
        DL_MCAN_getTxFIFOQueStatus(APP_MCAN_INSTANCE, &txFifoStatus);

        if (0U != txFifoStatus.fifoFull)
        {
            retVal = APP_API_ERROR;
        }
        else
        {
            txFifoPutIdx = txFifoStatus.putIdx;

            /* Write TX element to TX FIFO */
            DL_MCAN_writeMsgRam(APP_MCAN_INSTANCE, DL_MCAN_MEM_TYPE_FIFO, txFifoPutIdx, &txBuffElement);

            /* Add transmission request for the TX FIFO element */
            DL_MCAN_TXBufAddReq(APP_MCAN_INSTANCE, txFifoPutIdx);

            retVal = APP_API_PASS;
        }
    }

    return retVal;
}

int32_t App_Mcan_GetRxFrameData(uint8_t *dataPtr, size_t lenBytes)
{
    int32_t retVal;

    if ((NULL == dataPtr) || !(lenBytes < APP_MCAN_MAX_PAYLOAD_LEN))
    {
        retVal = APP_API_ERROR;
    }
    else
    {
        /* Copy received data to output buffer */
        (void)memcpy(dataPtr, App_Mcan_RxElem.data, lenBytes);

        /* Reset RX complete flag */
        App_Mcan_IsRxCompleteFlag = false;
        App_Mcan_IsRxErrorFlag    = false;

        retVal = APP_API_PASS;
    }

    return retVal;
}

int32_t App_Mcan_IsNewRxFrame(bool *isNewRxFramePtr, bool *isRxErrorPtr)
{
    int32_t retVal;

    if ((NULL == isNewRxFramePtr) || (NULL == isRxErrorPtr))
    {
        retVal = APP_API_ERROR;
    }
    else
    {
        *isNewRxFramePtr = App_Mcan_IsRxCompleteFlag;
        *isRxErrorPtr    = App_Mcan_IsRxErrorFlag;
        retVal           = APP_API_PASS;
    }

    return retVal;
}

/* ========================================================================== */
/*                 Interrupt Handler                                          */
/* ========================================================================== */

/*
 * MCAN0 interrupt handler for Line 1 interrupts.
 * Handles MCAN Line 1 interrupts for transmission complete and
 * RX FIFO0 new message events. Reads received message from RX FIFO0
 * and sets appropriate flags for the main loop.
 */
void MCAN0_IRQHandler(void)
{
    DL_MCAN_RxFIFOStatus rxFifoStatus;
    uint32_t             intrStatus;

    switch (DL_MCAN_getPendingInterrupt(APP_MCAN_INSTANCE))
    {
        case DL_MCAN_IIDX_LINE1:
            /* Check MCAN interrupts fired during TX/RX of CAN package */
            intrStatus = DL_MCAN_getIntrStatus(APP_MCAN_INSTANCE) & MCAN_0_INST_MCAN_INTERRUPTS;
            DL_MCAN_clearIntrStatus(APP_MCAN_INSTANCE, intrStatus, DL_MCAN_INTR_SRC_MCAN_LINE_1);

            /* Check for RX FIFO0 new message */
            if ((intrStatus & DL_MCAN_INTR_SRC_RX_FIFO0_NEW_MSG) != 0U)
            {
                /* Set RX FIFO number before getting status */
                rxFifoStatus.num = APP_MCAN_RX_FIFO_NUM;

                /* Get RX FIFO0 status */
                DL_MCAN_getRxFIFOStatus(APP_MCAN_INSTANCE, &rxFifoStatus);

                /* Read message from RX FIFO0 */
                DL_MCAN_readMsgRam(APP_MCAN_INSTANCE, DL_MCAN_MEM_TYPE_FIFO, rxFifoStatus.getIdx, APP_MCAN_RX_FIFO_NUM,
                                   &App_Mcan_RxElem);

                /* Acknowledge RX FIFO0 element */
                DL_MCAN_writeRxFIFOAck(APP_MCAN_INSTANCE, APP_MCAN_RX_FIFO_NUM, rxFifoStatus.getIdx);

                /* Set RX complete flag */
                App_Mcan_IsRxCompleteFlag = true;
            }

            /* Check for error conditions */
            if ((intrStatus &
                 (DL_MCAN_INTR_SRC_BUS_OFF_STATUS | DL_MCAN_INTR_SRC_ERR_PASSIVE | DL_MCAN_INTR_SRC_PROTOCOL_ERR_ARB |
                  DL_MCAN_INTR_SRC_PROTOCOL_ERR_DATA | DL_MCAN_INTR_SRC_MSG_RAM_ACCESS_FAILURE)) != 0U)
            {
                App_Mcan_IsRxErrorFlag = true;
            }

            break;

        default:
            App_Mcan_IsRxErrorFlag = true;
            break;
    }
}

/* ========================================================================== */
/*                 Private Functions                                          */
/* ========================================================================== */

static uint8_t App_Mcan_BytesToDlc(size_t lenBytes)
{
    uint8_t dlc;

    if (lenBytes <= 8U)
    {
        dlc = (uint8_t)lenBytes;
    }
    else if (lenBytes <= 12U)
    {
        dlc = 9U;
    }
    else if (lenBytes <= 16U)
    {
        dlc = 10U;
    }
    else if (lenBytes <= 20U)
    {
        dlc = 11U;
    }
    else if (lenBytes <= 24U)
    {
        dlc = 12U;
    }
    else if (lenBytes <= 32U)
    {
        dlc = 13U;
    }
    else if (lenBytes <= 48U)
    {
        dlc = 14U;
    }
    else
    {
        dlc = 15U;
    }

    return dlc;
}
