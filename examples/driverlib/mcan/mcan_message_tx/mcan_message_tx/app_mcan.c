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

/* Syscfg include */
#include "ti_sdk_dl_config.h"

/* App include */
#include "app_cfg.h"
#include "main.h"

/* ========================================================================== */
/*                 Private Definitions and Macros                             */
/* ========================================================================== */

#define APP_MCANTX_ID_MODE_STANDARD  (0x0U)
#define APP_MCANTX_ID_MODE_EXTENDED  (0x1U)
#define APP_MCANTX_MSG_ID            (0x003U)
#define APP_MCANTX_MSG_DLC           (8U)
#define APP_MCANTX_DELAY_MS          (500U)
#define APP_MCANTX_TXBUFF_INDEX      (0U)
#define APP_MCANTX_STATE_IDLE        (1U << 0U)
#define APP_MCANTX_STATE_BUSOFF      (1U << 1U)
#define APP_MCANTX_STATE_WARN        (1U << 2U)
#define APP_MCANTX_STATE_ERR_PASSIVE (1U << 3U)
#define APP_MCANTX_STATE_PROTO_ERR   (1U << 4U)

/* Error return values */
#define APP_MCANTX_ERR_BUS_OFF     (-1)
#define APP_MCANTX_ERR_WARNING     (-2)
#define APP_MCANTX_ERR_ERR_PASSIVE (-3)
#define APP_MCANTX_ERR_PROTO_ARB   (-4)
#define APP_MCANTX_ERR_PROTO_DATA  (-5)
#define APP_MCANTX_ERR_STATE_ERROR (-6)

/* ========================================================================== */
/*                 Private Type Definitions                                   */
/* ========================================================================== */

typedef struct
{
    volatile uint32  InterruptLine1Status;
    volatile boolean ServiceInt;
    uint32           TxCount;
    uint32           State;
} App_McanTx_ContextType;

/* ========================================================================== */
/*                 Static Variable Declaration                                */
/* ========================================================================== */

static App_McanTx_ContextType App_McanTx_Ctx;

/* ========================================================================== */
/*                 Private Function Prototypes                                */
/* ========================================================================== */

static void App_McanTx_PrintBusStatus(void);

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

int32_t App_McanTx_Init(void)
{
    Device_Init();
    SYSCFG_DL_init();

    App_McanTx_Ctx.ServiceInt           = FALSE;
    App_McanTx_Ctx.InterruptLine1Status = 0U;
    App_McanTx_Ctx.TxCount              = 0U;

    /* Wait for MCAN to enter normal operation mode */
    while (DL_MCAN_OPERATION_MODE_NORMAL != DL_MCAN_getOpMode(MCAN_INST))
    {
        /* Wait */
    }

    /* enable TCAN */
    DL_GPIO_clearPins(GPIO_GRP_0_PORT, GPIO_GRP_0_TCAN_STB_PIN);

    App_McanTx_Ctx.State = APP_MCANTX_STATE_IDLE;

    LOG("\r\nMCAN TX Example Started\r\n");

    return 0;
}

int32_t App_McanTx_TransmitMsg(void)
{
    DL_MCAN_TxBufElement txFrame;

    if (App_McanTx_Ctx.State == APP_MCANTX_STATE_IDLE)
    {
        /* Configure TX message */
        txFrame.id  = APP_MCANTX_MSG_ID << 18U;    /* Standard ID shifted to position */
        txFrame.rtr = 0U;                          /* Not a remote frame */
        txFrame.xtd = APP_MCANTX_ID_MODE_STANDARD; /* Standard ID (11-bit) */
        txFrame.esi = 0U;                          /* Error state indicator */
        txFrame.dlc = APP_MCANTX_MSG_DLC;          /* Data length code */
        txFrame.brs = 1U;                          /* Bit rate switching enabled */
        txFrame.fdf = 1U;                          /* CAN FD format */
        txFrame.efc = 1U;                          /* Event FIFO control */
        txFrame.mm  = 0U;                          /* Message marker */

        /* Fill data bytes with incrementing pattern based on TX count */
        for (uint32 i = 0U; i < APP_MCANTX_MSG_DLC; i++)
        {
            txFrame.data[i] = (uint8)((App_McanTx_Ctx.TxCount + i) & 0xFFU);
        }
        DL_MCAN_writeMsgRam(MCAN_INST, DL_MCAN_MEM_TYPE_BUF, APP_MCANTX_TXBUFF_INDEX, &txFrame);

        DL_MCAN_TXBufTransIntrEnable(MCAN_INST, APP_MCANTX_TXBUFF_INDEX, TRUE);

        DL_MCAN_TXBufAddReq(MCAN_INST, APP_MCANTX_TXBUFF_INDEX);
    }

    return 0;
}

int32_t App_McanTx_WaitForTxComplete(void)
{
    int32_t retVal               = 0;
    boolean printBusStatusNeeded = FALSE;

    while (FALSE == App_McanTx_Ctx.ServiceInt)
    {
        ;
    }

    if (retVal == 0)
    {
        if (DL_MCAN_INTR_SRC_BUS_OFF_STATUS == (DL_MCAN_INTR_SRC_BUS_OFF_STATUS & App_McanTx_Ctx.InterruptLine1Status))
        {
            /* bus_off error state */
            App_McanTx_Ctx.State |= APP_MCANTX_STATE_BUSOFF;
            LOG("[ERROR] BUS OFF ERROR\r\n");
            retVal               = APP_MCANTX_ERR_BUS_OFF;
            printBusStatusNeeded = TRUE;
        }
        else if (DL_MCAN_INTR_SRC_WARNING_STATUS ==
                 (DL_MCAN_INTR_SRC_WARNING_STATUS & App_McanTx_Ctx.InterruptLine1Status))
        {
            App_McanTx_Ctx.State |= APP_MCANTX_STATE_WARN;
            LOG("Warning\r\n");
            retVal               = APP_MCANTX_ERR_WARNING;
            printBusStatusNeeded = TRUE;
        }
        else if (DL_MCAN_INTR_SRC_ERR_PASSIVE == (DL_MCAN_INTR_SRC_ERR_PASSIVE & App_McanTx_Ctx.InterruptLine1Status))
        {
            App_McanTx_Ctx.State |= APP_MCANTX_STATE_ERR_PASSIVE;
            LOG("[ERROR] ERROR PASSIVE STATE\r\n");
            retVal               = APP_MCANTX_ERR_ERR_PASSIVE;
            printBusStatusNeeded = TRUE;
        }
        else if (DL_MCAN_INTR_SRC_PROTOCOL_ERR_ARB ==
                 (DL_MCAN_INTR_SRC_PROTOCOL_ERR_ARB & App_McanTx_Ctx.InterruptLine1Status))
        {
            App_McanTx_Ctx.State |= APP_MCANTX_STATE_PROTO_ERR;
            LOG("[ERROR] PROTOCOL ERROR DURING ARBITRATION PHASE\r\n");
            retVal               = APP_MCANTX_ERR_PROTO_ARB;
            printBusStatusNeeded = TRUE;
        }
        else if (DL_MCAN_INTR_SRC_PROTOCOL_ERR_DATA ==
                 (DL_MCAN_INTR_SRC_PROTOCOL_ERR_DATA & App_McanTx_Ctx.InterruptLine1Status))
        {
            App_McanTx_Ctx.State |= APP_MCANTX_STATE_PROTO_ERR;
            LOG("[ERROR] PROTOCOL ERROR DURING DATA PHASE\r\n");
            retVal               = APP_MCANTX_ERR_PROTO_DATA;
            printBusStatusNeeded = TRUE;
        }
        else
        {
            /* No specific error detected, check if state is IDLE for success */
            if (App_McanTx_Ctx.State == APP_MCANTX_STATE_IDLE)
            {
                App_McanTx_Ctx.TxCount++;
                /* clear TX event */
                App_McanTx_Ctx.InterruptLine1Status &= ~(MCAN_IR_TC_MASK);

                LOG("[OK] TX #%u: ID=0x%03X\r\n", App_McanTx_Ctx.TxCount, APP_MCANTX_MSG_ID);
            }
            else
            {
                /* State is not IDLE but no specific error matched */
                retVal               = APP_MCANTX_ERR_STATE_ERROR;
                printBusStatusNeeded = TRUE;
            }
        }
    }

    if (printBusStatusNeeded)
    {
        App_McanTx_PrintBusStatus();
    }

    App_McanTx_Ctx.ServiceInt = FALSE;
    return retVal;
}

static void App_McanTx_PrintBusStatus(void)
{
    /* Mapping arrays for protocol status decoding */
    static const char *const errCodeStrMap[] = {
        "No Error",    /* 0 */
        "Stuff Error", /* 1 */
        "Form Error",  /* 2 */
        "Ack Error",   /* 3 */
        "Bit1 Error",  /* 4 */
        "Bit0 Error",  /* 5 */
        "CRC Error",   /* 6 */
        "No Change"    /* 7 */
    };

    static const char *const activityStrMap[] = {
        "Synchronizing", /* 0 */
        "Idle",          /* 1 */
        "Receiver",      /* 2 */
        "Transmitter"    /* 3 */
    };

    DL_MCAN_ErrCntStatus   errCntStatus;
    DL_MCAN_ProtocolStatus protocolStatus;
    const char            *errCodeStrPtr;
    const char            *activityStrPtr;

    /* Update status variables for debugger inspection */
    DL_MCAN_getProtocolStatus(MCAN_INST, &protocolStatus);
    DL_MCAN_getErrCounters(MCAN_INST, &errCntStatus);

    /* Decode Last Error Code (LEC) using mapping array */
    if (protocolStatus.lastErrCode < (sizeof(errCodeStrMap) / sizeof(errCodeStrMap[0])))
    {
        errCodeStrPtr = errCodeStrMap[protocolStatus.lastErrCode];
    }
    else
    {
        errCodeStrPtr = "Unknown";
    }

    /* Decode Activity (ACT) using mapping array */
    if (protocolStatus.act < (sizeof(activityStrMap) / sizeof(activityStrMap[0])))
    {
        activityStrPtr = activityStrMap[protocolStatus.act];
    }
    else
    {
        activityStrPtr = "Unknown";
    }

    LOG("\r\n");
    LOG("============ MCAN Protocol Status ============\r\n");
    LOG("LEC (Last Error Code)    : %u (%s)\r\n", protocolStatus.lastErrCode, errCodeStrPtr);
    LOG("ACT (Activity)           : %u (%s)\r\n", protocolStatus.act, activityStrPtr);
    LOG("EP  (Error Passive)      : %u (%s)\r\n", protocolStatus.errPassive,
        protocolStatus.errPassive ? "Error_Passive" : "Error_Active");
    LOG("EW  (Warning Status)     : %u (%s)\r\n", protocolStatus.warningStatus,
        protocolStatus.warningStatus ? "Warning limit reached (>=96)" : "Below warning limit");
    LOG("BO  (Bus_Off Status)     : %u (%s)\r\n", protocolStatus.busOffStatus,
        protocolStatus.busOffStatus ? "Bus_Off" : "Not Bus_Off");
    LOG("DLEC (Data Phase LEC)    : %u\r\n", protocolStatus.dlec);
    LOG("RESI (RX ESI flag)       : %u (%s)\r\n", protocolStatus.resi, protocolStatus.resi ? "ESI set" : "ESI not set");
    LOG("RBRS (RX BRS flag)       : %u (%s)\r\n", protocolStatus.rbrs, protocolStatus.rbrs ? "BRS set" : "BRS not set");
    LOG("RFDF (RX FD Format)      : %u (%s)\r\n", protocolStatus.rfdf,
        protocolStatus.rfdf ? "CAN FD received" : "No CAN FD received");
    LOG("PXE  (Protocol Exception): %u (%s)\r\n", protocolStatus.pxe,
        protocolStatus.pxe ? "Exception occurred" : "No exception");
    LOG("TDCV (TX Delay Comp)     : %u\r\n", protocolStatus.tdcv);
    LOG("\r\n");
    LOG("============ MCAN Error Counters =============\r\n");
    LOG("TEC (TX Error Counter)   : %u\r\n", errCntStatus.transErrLogCnt);
    LOG("REC (RX Error Counter)   : %u\r\n", errCntStatus.recErrCnt);
    LOG("RP  (RX Error Passive)   : %u (%s)\r\n", errCntStatus.rpStatus,
        errCntStatus.rpStatus ? "REC >= 128" : "REC < 128");
    LOG("CEL (CAN Error Logging)  : %u\r\n", errCntStatus.canErrLogCnt);
    LOG("==============================================\r\n");
    LOG("\r\n");
}

void App_McanTx_Delay(void)
{
    DEVICE_DELAY_MS(APP_MCANTX_DELAY_MS);
}

/* ========================================================================== */
/*                 Interrupt Handlers                                         */
/* ========================================================================== */

void MCAN0_IRQHandler(void)
{
    uint32 intrState;
    switch (DL_MCAN_getPendingInterrupt(MCAN_INST))
    {
        case DL_MCAN_IIDX_LINE1:
            intrState                           = DL_MCAN_getIntrStatus(MCAN_INST);
            App_McanTx_Ctx.InterruptLine1Status = intrState;
            App_McanTx_Ctx.ServiceInt           = TRUE;

            DL_MCAN_clearIntrStatus(MCAN_INST, intrState, DL_MCAN_INTR_SRC_MCAN_LINE_1);
            break;
        default:
            break;
    }
}

/* ========================================================================== */
/*                 Private Function Implementations                           */
/* ========================================================================== */
