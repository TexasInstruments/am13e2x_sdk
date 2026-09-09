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
 * @brief AM13E2X device-specific MCAN interrupt handler implementation
 *
 * This file contains the device-specific MCAN interrupt handler that
 * links to the startup vector table. The generic application logic
 * is handled in the main.c file.
 */

/* STD include */
#include <string.h>

/* SDK includes */
#include "ti_sdk_dl_config.h"

/* app includes */
#include "app_cfg.h"
#include "main.h"

/* ========================================================================== */
/*                 External Variable Declaration                              */
/* ========================================================================== */

static volatile bool App_RxComplete;
static volatile bool App_Error;

/* ========================================================================== */
/*                 Private Definitions and Macros                             */
/* ========================================================================== */

#define APP_MCAN_MSG_INT                (0x80200U)
#define APP_MCAN_DEFAULT_MESSAGE_MARKER (0xAAU)
#define APP_MCAN_DEFAULT_CANFD_ID       (((uint32_t)(0x4U)) << 18U)
#define APP_MCAN_DATA_LENGTH_BYTES      (4U)

/* ========================================================================== */
/*                 Global Variable Declaration                                */
/* ========================================================================== */

static DL_MCAN_TxBufElement App_McanTxFrameConfig;
static DL_MCAN_RxBufElement App_McanRxFrameConfig;

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

int32_t App_Mcan_ReadyCanTxFrame(uint8_t *data, size_t lenBytes)
{
    int32_t retVal;

    App_RxComplete = false;
    App_Error      = false;

    /* Null pointer check */
    if (NULL == data || 0 == lenBytes)
    {
        retVal = APP_API_ERROR;
    }
    else
    {
        /*

         Initialize message to transmit.

         MCAN_CCCR.BRSE is global bit rate switching setting, done from syscfg
         MCAN_CCCR.FDOE is CAN FD mode enable, done from syscfg
         FDF :=  DL_MCAN_TxBufElement::fdf
         BRS := DL_MCAN_TxBufElement::brs

         +---------------------+---------------------+----------------------------------+
         |  MCAN_CCCR Register |   Buffer Element    |       Frame Transmission         |
         +-----------+---------+---------+-----------+----------------------------------+
         |   BRSE    |  FDOE   |   FDF   |    BRS    |                                  |
         +-----------+---------+---------+-----------+----------------------------------+
         |  ignored  |    0    | ignored |  ignored  | Classic CAN                      |
         +-----------+---------+---------+-----------+----------------------------------+
         |     0     |    1    |    0    |  ignored  | Classic CAN                      |
         +-----------+---------+---------+-----------+----------------------------------+
         |     0     |    1    |    1    |  ignored  | CAN FD without bit rate switching|
         +-----------+---------+---------+-----------+----------------------------------+
         |     1     |    1    |    0    |  ignored  | Classic CAN                      |
         +-----------+---------+---------+-----------+----------------------------------+
         |     1     |    1    |    1    |     0     | CAN FD without bit rate switching|
         +-----------+---------+---------+-----------+----------------------------------+
         |     1     |    1    |    1    |     1     | CAN FD with bit rate switching   |
         +-----------+---------+---------+-----------+----------------------------------+

         In this example BRSE = 1 and FDOE = 1 and for each frame, FDF = 1 and BRS = 1.
         So, according to the above table, CAN FD with bit rate switching has been
         selected.
         */

        /* Identifier Value. */
        App_McanTxFrameConfig.id  = APP_MCAN_DEFAULT_CANFD_ID;
        /* Transmit data frame. */
        App_McanTxFrameConfig.rtr = 0U;
        /* 11-bit standard identifier. */
        App_McanTxFrameConfig.xtd = 0U;
        /* ESI bit in CAN FD format depends only on App_Error passive flag. */
        App_McanTxFrameConfig.esi = 0U;
        /* Transmitting 4 bytes. */
        App_McanTxFrameConfig.dlc = APP_MCAN_DATA_LENGTH_BYTES;
        /* CAN FD frames transmitted with bit rate switching. */
        App_McanTxFrameConfig.brs = 1U;
        /* Frame transmitted in CAN FD format. */
        App_McanTxFrameConfig.fdf = 1U;
        /* Store Tx events. */
        App_McanTxFrameConfig.efc = 1U;
        /* Message Marker. */
        App_McanTxFrameConfig.mm  = APP_MCAN_DEFAULT_MESSAGE_MARKER;

        /* Copy data to TX frame buffer, using smaller of APP_MCAN_DATA_LENGTH_BYTES or lenBytes */
        memcpy(App_McanTxFrameConfig.data, data,
               (lenBytes < APP_MCAN_DATA_LENGTH_BYTES) ? lenBytes : APP_MCAN_DATA_LENGTH_BYTES);

        /* Write Tx Message to the Message RAM. */
        DL_MCAN_writeMsgRam(APP_MCAN_INSTANCE, DL_MCAN_MEM_TYPE_BUF, APP_MCAN_TXBUFF_INDEX, &App_McanTxFrameConfig);

        /* Enable Transmission interrupt.*/
        DL_MCAN_TXBufTransIntrEnable(APP_MCAN_INSTANCE, APP_MCAN_TXBUFF_INDEX, TRUE);

        retVal = APP_API_PASS;
    }
    return retVal;
}

int32_t App_Mcan_SendCanTxFrame(void)
{
    /* Add request for transmission. */
    DL_MCAN_TXBufAddReq(APP_MCAN_INSTANCE, APP_MCAN_TXBUFF_INDEX);

    return APP_API_PASS;
}

int32_t App_Mcan_GetRxFrameData(uint8_t *data, size_t lenBytes)
{
    DL_MCAN_RxNewDataStatus newDataStatus;
    int32_t                 retVal;
    if (NULL != data && lenBytes >= APP_MCAN_DATA_LENGTH_BYTES)
    {
        memset(App_McanRxFrameConfig.data, 0, sizeof(App_McanRxFrameConfig.data));
        /*
         * Extract received message from MCAN RAM RX buffer and copy content to
         * mcanRxMsg
         */
        DL_MCAN_readMsgRam(APP_MCAN_INSTANCE, DL_MCAN_MEM_TYPE_BUF, APP_MCAN_RXBUFF_INDEX, DL_MCAN_RX_FIFO_NUM_1,
                           &App_McanRxFrameConfig);

        memcpy(data, App_McanRxFrameConfig.data, APP_MCAN_DATA_LENGTH_BYTES);

        /*
         * Clear new data status flag. Read the registers and write
         * same value to it, to clean the enabled bits
         */
        DL_MCAN_getNewDataStatus(APP_MCAN_INSTANCE, &newDataStatus);

        DL_MCAN_clearNewDataStatus(APP_MCAN_INSTANCE, &newDataStatus);
        retVal = APP_API_PASS;
    }
    else
    {
        retVal = APP_API_ERROR;
    }
    return retVal;
}

int32_t App_Mcan_IsNewRxFrame(bool *isNewRxFrame, bool *isRxError)
{
    int32_t retVal;

    if (NULL != isNewRxFrame && NULL != isRxError)
    {
        *isNewRxFrame = App_RxComplete;
        *isRxError    = App_Error;
        retVal        = APP_API_PASS;
    }
    else
    {
        retVal = APP_API_ERROR;
    }

    return retVal;
}

/* ========================================================================== */
/*                 Interrupt Handlers                                         */
/* ========================================================================== */

/**
 * @brief MCAN0 interrupt handler for Line 1 interrupts
 *
 * Handles MCAN Line 1 interrupts for transmission complete and
 * reception complete events. Sets appropriate flags (App_RxComplete
 * or App_Error) based on the interrupt status for the main loop.
 *
 * @note This handler is called from the vector table when MCAN
 *       interrupts are triggered during TX/RX operations
 */
void MCAN0_IRQHandler(void)
{
    uint32_t intrStatus;

    switch (DL_MCAN_getPendingInterrupt(APP_MCAN_INSTANCE))
    {
        case DL_MCAN_IIDX_LINE1:
            /* Check MCAN interrupts fired during TX/RX of CAN package */
            intrStatus = DL_MCAN_getIntrStatus(APP_MCAN_INSTANCE) & APP_MCAN_0_INST_MCAN_INTERRUPTS;
            DL_MCAN_clearIntrStatus(APP_MCAN_INSTANCE, intrStatus, DL_MCAN_INTR_SRC_MCAN_LINE_1);

            /*
             * Check if MCAN interrupts set correspond to a complete
             * transmission and reception of a CAN package.
             */
            if (APP_MCAN_MSG_INT != intrStatus)
            {
                App_Error = true;
            }
            else
            {
                App_RxComplete = true;
            }

            break;
        default:
            App_Error = true;
            break;
    }
}
