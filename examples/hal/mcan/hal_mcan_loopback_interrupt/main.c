/*
 *  Copyright (C) 2026 Texas Instruments Incorporated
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
 * \file  main.c
 * \brief MCAN HAL FIFO Loopback Interrupt Example
 *
 * Demonstrates CAN FD internal loopback with Tx and Rx in interrupt mode
 *   - Internal loopback mode
 *   - CAN FD frame (64-byte payload)
 *   - Standard 11-bit ID 0xC0 from APP_MCAN_STD_ID
 *   - TX FIFO (4 elements) -> RX FIFO 0 (4 elements)
 *   - Standard ID filter: DUAL -> exact-match on APP_MCAN_STD_ID -> RX FIFO 0
 *   - TX interrupt: TX Event FIFO new entry fires TxConfirmationCb
 *   - RX interrupt: RX FIFO 0 new message fires RxIndicationCb
 *   - 10 messages transmitted and verified
 */

#include <string.h>
#include "arch_interrupt.h"
#include "device.h"
#include "hw_ints.h"
#include "log.h"
#include "Mcan_Hal.h"
#include "app_cfg.h"
#include "soc.h"
#include "ti_sdk_dl_config.h"

/* ========================================================================== */
/*                 Private Definitions and Macros                             */
/* ========================================================================== */

/** \brief Number of CAN messages to transmit and verify */
#define APP_MCAN_NUM_MESSAGES (10U)

/** \brief CAN payload length in bytes (CAN FD) */
#define APP_MCAN_BUFF_LEN_BYTES (64U)

/** \brief TX FIFO depth allocated in Message RAM */
#define APP_MCAN_TX_FIFO_SIZE (4U)

/** \brief TX Event FIFO depth allocated in Message RAM */
#define APP_MCAN_TX_EVENT_FIFO_SIZE (4U)

/** \brief RX FIFO 0 depth allocated in Message RAM */
#define APP_MCAN_RX_FIFO0_SIZE (4U)

/** \brief Number of standard ID filter elements */
#define APP_MCAN_STD_FILTER_COUNT (1U)

/** \brief Wait timeout count — prevents infinite loops on HW failure. */
#define APP_MCAN_TIMEOUT_MAX (1000000U)

/** \brief Nominal Bit rate 500 kbps
 *  Actual values written into register: APP_MCAN_NOM_x - 1
 */
#define APP_MCAN_NOM_PRESCALER (1U)
#define APP_MCAN_NOM_TSEG1     (67U)
#define APP_MCAN_NOM_TSEG2     (12U)
#define APP_MCAN_NOM_SJW       (6U)

/** \brief Data Bit rate 1 Mbps
 *  Actual values written into register: APP_MCAN_DATA_x - 1
 */
#define APP_MCAN_DATA_PRESCALER (1U)
#define APP_MCAN_DATA_TSEG1     (31U)
#define APP_MCAN_DATA_TSEG2     (8U)
#define APP_MCAN_DATA_SJW       (4U)

/* ========================================================================== */
/*                 Private Types                                              */
/* ========================================================================== */

/**
 * \brief Application context shared between main and the ISR callbacks.
 */
typedef struct
{
    /** \brief Receive data buffer */
    uint8                           RxBuff[APP_MCAN_BUFF_LEN_BYTES];
    /** \brief Received message header */
    Mcan_Hal_MessageParamsType      RxMsg;
    /** \brief Transfer params used inside the callback */
    Mcan_Hal_TransferParamsType     RxTransfer;
    /** \brief Return value from Mcan_Hal_RxFifoDequeue() inside the callback */
    sint32                          RxRetVal;
    /** \brief Set to TRUE by App_Mcan_RxIndicationCb() when a frame has been dequeued */
    volatile boolean                RxDone;
    /** \brief TX Event FIFO element populated by App_Mcan_TxConfirmationCb() */
    Mcan_Hal_TxEventFifoElementType TxEvent;
    /** \brief Return value from Mcan_Hal_TxEventFifoDequeue() inside the callback */
    sint32                          TxEventRetVal;
    /** \brief Set to TRUE by App_Mcan_TxConfirmationCb() when TX is confirmed */
    volatile boolean                TxDone;
} App_Mcan_ContextType;

/* ========================================================================== */
/*                 Private Variables                                          */
/* ========================================================================== */

static Mcan_Hal_InstanceType      App_Mcan_Instance;
static Mcan_Hal_InitParamsType    App_Mcan_InitParams;
static Mcan_Hal_MessageParamsType App_Mcan_MessageParams;
static Mcan_Hal_BaudParamsType    App_Mcan_BaudParams;
static App_Mcan_ContextType       App_Mcan_Ctx;

/* ========================================================================== */
/*                 Private Function Declarations                              */
/* ========================================================================== */

void           App_Mcan_ISR(void);
static sint32  App_Mcan_Setup(void);
static void    App_Mcan_TxConfirmationCb(Mcan_Hal_InstanceType *instancePtr, void *userArgsPtr);
static void    App_Mcan_RxIndicationCb(Mcan_Hal_InstanceType *instancePtr, Mcan_Hal_RxFifoType rxSource,
                                       void *userArgsPtr);
static boolean App_Mcan_ValidateRxMsg(uint32 msgCount, const uint8 *txBuff);

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

int main(void)
{
    sint32                      retVal;
    uint32                      timeoutCount;
    uint32                      msgCount;
    uint32                      idx;
    uint8                       txBuff[APP_MCAN_BUFF_LEN_BYTES];
    Mcan_Hal_TransferParamsType txTransfer;
    boolean                     overallPass;

    Device_Init();
    SYSCFG_DL_init();

    overallPass = TRUE;
    LOG("MCAN HAL FIFO Loopback Interrupt Example Started\r\n");

    retVal = App_Mcan_Setup();
    if (MCAN_HAL_ERROR_NONE != retVal)
    {
        LOG("Error: MCAN HAL setup failed (retVal=%d)\r\n", retVal);
        return -1;
    }

    Arch_Interrupt_Disable(MCAN0_INT_IRQn);
    Arch_Interrupt_Clear(MCAN0_INT_IRQn);
    Arch_Interrupt_RegisterHandler(MCAN0_INT_IRQn, App_Mcan_ISR);
    Arch_Interrupt_Enable(MCAN0_INT_IRQn);

    for (msgCount = 0U; msgCount < APP_MCAN_NUM_MESSAGES; msgCount++)
    {
        /* Fill TX buffer with a unique test pattern per message */
        for (idx = 0U; idx < APP_MCAN_BUFF_LEN_BYTES; idx++)
        {
            txBuff[idx] = idx + 0xA0U;
        }

        App_Mcan_Ctx.TxDone = FALSE;
        App_Mcan_Ctx.RxDone = FALSE;

        txTransfer.DataLenBytes  = APP_MCAN_BUFF_LEN_BYTES;
        txTransfer.DataBufferPtr = txBuff;

        retVal = Mcan_Hal_Tx(&App_Mcan_Instance, &App_Mcan_MessageParams, &txTransfer);
        if (MCAN_HAL_ERROR_NONE != retVal)
        {
            LOG("Error: Mcan_Hal_Tx failed for message %u (retVal=%d)\r\n", msgCount + 1U, retVal);
            overallPass = FALSE;
            break;
        }

        /* Wait for TX confirmation interrupt */
        timeoutCount = APP_MCAN_TIMEOUT_MAX;
        while ((FALSE == App_Mcan_Ctx.TxDone) && (timeoutCount > 0U))
        {
            timeoutCount--;
        }

        if (0U == timeoutCount)
        {
            LOG("Error: Timeout waiting for TX confirmation for message %u\r\n", msgCount + 1U);
            overallPass = FALSE;
            break;
        }

        if (MCAN_HAL_ERROR_NONE != App_Mcan_Ctx.TxEventRetVal)
        {
            LOG("Error: TxEventFifoDequeue failed for message %u (retVal=%d)\r\n", msgCount + 1U,
                App_Mcan_Ctx.TxEventRetVal);
            overallPass = FALSE;
            break;
        }

        /* Wait for RX indication interrupt */
        timeoutCount = APP_MCAN_TIMEOUT_MAX;
        while ((FALSE == App_Mcan_Ctx.RxDone) && (timeoutCount > 0U))
        {
            timeoutCount--;
        }

        if (0U == timeoutCount)
        {
            LOG("Error: Timeout waiting for RX message %u\r\n", msgCount + 1U);
            overallPass = FALSE;
            break;
        }

        if (FALSE == App_Mcan_ValidateRxMsg(msgCount, txBuff))
        {
            overallPass = FALSE;
            break;
        }

        LOG("Message %u/%u: OK\r\n", msgCount + 1U, APP_MCAN_NUM_MESSAGES);
    }

    Arch_Interrupt_Disable(MCAN0_INT_IRQn);
    (void)Mcan_Hal_Stop(&App_Mcan_Instance);
    (void)Mcan_Hal_DeInit(&App_Mcan_Instance);

    if (overallPass)
    {
        LOG("\r\n [SUMMARY] Example PASS !\r\n");
    }
    else
    {
        LOG("\r\n [SUMMARY] Example FAIL !\r\n");
    }

    return 0;
}

/* ========================================================================== */
/*                 Private Functions                                          */
/* ========================================================================== */

/**
 * \brief MCAN0 CPU interrupt service routine
 */
void App_Mcan_ISR(void)
{
    Mcan_Hal_InterruptHandler_Line0(&App_Mcan_Instance);
}

/**
 * \brief Configure and start the MCAN HAL instance for interrupt-driven
 *        internal loopback.
 *
 * Performs this sequence
 *   1. Mcan_Hal_InitParamsSetDefault
 *   2. Override params for CAN FD, TX FIFO + TX Event FIFO (interrupt mode),
 *      RX FIFO 0 (interrupt mode), 1 standard ID filter
 *   3. Register App_Mcan_TxConfirmationCb and App_Mcan_RxIndicationCb
 *   4. Mcan_Hal_Init  (calls Mcan_Hal_EnableInterrupts internally)
 *   5. Mcan_Hal_SetBaudrate (500 kbps nominal / 1 Mbps data @ 40 MHz)
 *   6. Mcan_Hal_ConfigureLoopbackMode(INTERNAL)
 *   7. Mcan_Hal_Start
 *   8. Mcan_Hal_AddOrUpdateRxFilterElement (STD ID, DUAL, FIFO 0)
 *
 * \return MCAN_HAL_ERROR_NONE on success, otherwise error code
 */
static sint32 App_Mcan_Setup(void)
{
    sint32                       retVal;
    Mcan_Hal_RxFilterElementType filter;

    retVal = Mcan_Hal_InitParamsSetDefault(&App_Mcan_InitParams);
    if (MCAN_HAL_ERROR_NONE != retVal)
    {
        return retVal;
    }

    App_Mcan_InitParams.HwRegsPtr    = APP_MCAN_HAL_INSTANCE;
    App_Mcan_InitParams.UserArgsPtr  = &App_Mcan_Ctx;
    App_Mcan_InitParams.MaxMsgFormat = MCAN_HAL_MSG_FORMAT_FD;

    App_Mcan_InitParams.TxConfig.TxFifoSize       = APP_MCAN_TX_FIFO_SIZE;
    App_Mcan_InitParams.TxConfig.TxBufElemSize    = APP_MCAN_BUFF_LEN_BYTES;
    App_Mcan_InitParams.TxConfig.TxEventFifoSize  = APP_MCAN_TX_EVENT_FIFO_SIZE;
    App_Mcan_InitParams.TxConfig.TxProcessingMode = MCAN_HAL_PROCESSING_MODE_INTERRUPT;
    App_Mcan_InitParams.TxConfig.TxConfirmationCb = App_Mcan_TxConfirmationCb;
    App_Mcan_InitParams.TxConfig.TxIntrMask       = MCAN_HAL_INTR_SRC_TX_DEFAULT;

    App_Mcan_InitParams.RxConfig.RxFifo0Size      = APP_MCAN_RX_FIFO0_SIZE;
    App_Mcan_InitParams.RxConfig.RxFifo0ElemSize  = APP_MCAN_BUFF_LEN_BYTES;
    App_Mcan_InitParams.RxConfig.RxFifo0Mode      = MCAN_HAL_RX_FIFO_MODE_BLOCKING;
    App_Mcan_InitParams.RxConfig.StdFilterCount   = APP_MCAN_STD_FILTER_COUNT;
    App_Mcan_InitParams.RxConfig.RxProcessingMode = MCAN_HAL_PROCESSING_MODE_INTERRUPT;
    App_Mcan_InitParams.RxConfig.RxIndicationCb   = App_Mcan_RxIndicationCb;
    App_Mcan_InitParams.RxConfig.RxIntrMask       = MCAN_HAL_INTR_SRC_RX_FIFO0_NEW_MSG;

    App_Mcan_InitParams.RxConfig.AcceptNonMatchingStandard = MCAN_HAL_NON_MATCHING_REJECT;
    App_Mcan_InitParams.RxConfig.AcceptNonMatchingExtended = MCAN_HAL_NON_MATCHING_REJECT;

    App_Mcan_InitParams.ErrorProcessingMode = MCAN_HAL_PROCESSING_MODE_POLLING;
    App_Mcan_InitParams.ErrorIntrMask       = 0U;
    App_Mcan_InitParams.EmulationEnable     = 1U;

    retVal = Mcan_Hal_MessageParamsSetDefault(&App_Mcan_MessageParams);
    if (MCAN_HAL_ERROR_NONE != retVal)
    {
        return retVal;
    }

    App_Mcan_MessageParams.MsgFormat         = MCAN_HAL_MSG_FORMAT_FD;
    App_Mcan_MessageParams.Direction         = MCAN_HAL_MSG_DIRECTION_TX;
    App_Mcan_MessageParams.MsgLength         = APP_MCAN_BUFF_LEN_BYTES;
    App_Mcan_MessageParams.StandardMessageID = APP_MCAN_STD_ID;
    App_Mcan_MessageParams.TxBufferType      = MCAN_HAL_TX_BUFFER_FIFO;
    App_Mcan_MessageParams.EFC               = TRUE;

    retVal = Mcan_Hal_Init(&App_Mcan_Instance, &App_Mcan_InitParams);
    if (MCAN_HAL_ERROR_NONE != retVal)
    {
        return retVal;
    }

    App_Mcan_BaudParams.NominalTiming.Prescaler     = APP_MCAN_NOM_PRESCALER;
    App_Mcan_BaudParams.NominalTiming.TimeSegment1  = APP_MCAN_NOM_TSEG1;
    App_Mcan_BaudParams.NominalTiming.TimeSegment2  = APP_MCAN_NOM_TSEG2;
    App_Mcan_BaudParams.NominalTiming.SyncJumpWidth = APP_MCAN_NOM_SJW;

    App_Mcan_BaudParams.DataTiming.Prescaler     = APP_MCAN_DATA_PRESCALER;
    App_Mcan_BaudParams.DataTiming.TimeSegment1  = APP_MCAN_DATA_TSEG1;
    App_Mcan_BaudParams.DataTiming.TimeSegment2  = APP_MCAN_DATA_TSEG2;
    App_Mcan_BaudParams.DataTiming.SyncJumpWidth = APP_MCAN_DATA_SJW;
    App_Mcan_BaudParams.DataTiming.TdcEnable     = FALSE;

    retVal = Mcan_Hal_SetBaudrate(&App_Mcan_Instance, &App_Mcan_BaudParams);
    if (MCAN_HAL_ERROR_NONE != retVal)
    {
        return retVal;
    }

    retVal = Mcan_Hal_ConfigureLoopbackMode(&App_Mcan_Instance, MCAN_HAL_LOOPBACK_INTERNAL);
    if (MCAN_HAL_ERROR_NONE != retVal)
    {
        return retVal;
    }

    retVal = Mcan_Hal_Start(&App_Mcan_Instance);
    if (MCAN_HAL_ERROR_NONE != retVal)
    {
        return retVal;
    }

    filter.FilterIndex    = 0U;
    filter.Enable         = TRUE;
    filter.RxFilterAction = MCAN_HAL_RX_FILTER_ACTION_ACCEPT_FIFO0;
    filter.UseExtendedID  = FALSE;
    filter.FilterType     = MCAN_HAL_RX_FILTER_TYPE_DUAL;
    filter.MessageID      = APP_MCAN_STD_ID;
    filter.MessageIDMask  = APP_MCAN_STD_ID; /* second ID in DUAL = same ID */
    filter.RxBufferIndex  = 0U;

    retVal = Mcan_Hal_AddOrUpdateRxFilterElement(&App_Mcan_Instance, &filter);

    return retVal;
}

/**
 * \brief TX confirmation callback — called from Mcan_Hal_InterruptHandler_Line0()
 *        when MCAN_IR.TEFN fires (TX Event FIFO new entry).
 *
 * Dequeues the TX event element and sets App_Mcan_Ctx.TxDone = TRUE
 *
 * \param[in] instancePtr Pointer to the MCAN HAL instance
 * \param[in] userArgsPtr Pointer to App_Mcan_ContextType
 */
static void App_Mcan_TxConfirmationCb(Mcan_Hal_InstanceType *instancePtr, void *userArgsPtr)
{
    App_Mcan_ContextType *ctxPtr = (App_Mcan_ContextType *)userArgsPtr;

    ctxPtr->TxEventRetVal = Mcan_Hal_TxEventFifoDequeue(instancePtr, &ctxPtr->TxEvent);
    ctxPtr->TxDone        = TRUE;
}

/**
 * \brief RX indication callback — called from Mcan_Hal_InterruptHandler_Line0()
 *        when MCAN_IR.RF0N fires (new message in RX FIFO 0).
 *
 * Dequeues the received frame into App_Mcan_Ctx.RxBuff and sets
 * App_Mcan_Ctx.RxDone = TRUE
 *
 * \param[in] instancePtr Pointer to the MCAN HAL instance
 * \param[in] rxSource    RX source that triggered the callback
 * \param[in] userArgsPtr Pointer to App_Mcan_ContextType
 */
static void App_Mcan_RxIndicationCb(Mcan_Hal_InstanceType *instancePtr, Mcan_Hal_RxFifoType rxSource, void *userArgsPtr)
{
    App_Mcan_ContextType *ctxPtr = (App_Mcan_ContextType *)userArgsPtr;

    ctxPtr->RxTransfer.DataLenBytes  = APP_MCAN_BUFF_LEN_BYTES;
    ctxPtr->RxTransfer.DataBufferPtr = ctxPtr->RxBuff;
    ctxPtr->RxRetVal = Mcan_Hal_RxFifoDequeue(instancePtr, rxSource, &ctxPtr->RxMsg, &ctxPtr->RxTransfer);
    ctxPtr->RxDone   = TRUE;
}

/**
 * \brief Validate the current received message against the payload.
 *
 * \param[in] msgCount  Message index/count
 * \param[in] txBuff    Pointer to tx payload
 *
 * \return TRUE if all checks pass, FALSE otherwise
 */
static boolean App_Mcan_ValidateRxMsg(uint32 msgCount, const uint8 *txBuff)
{
    boolean retVal = TRUE;

    if (MCAN_HAL_ERROR_NONE != App_Mcan_Ctx.RxRetVal)
    {
        LOG("Error: RxFifoDequeue failed for message %u (retVal=%d)\r\n", msgCount + 1U, App_Mcan_Ctx.RxRetVal);
        retVal = FALSE;
    }
    else if (App_Mcan_Ctx.RxMsg.StandardMessageID != APP_MCAN_STD_ID)
    {
        LOG("Error: ID mismatch for message %u (expected=0x%X, got=0x%X)\r\n", msgCount + 1U, APP_MCAN_STD_ID,
            App_Mcan_Ctx.RxMsg.StandardMessageID);
        retVal = FALSE;
    }
    else if (0 != memcmp(App_Mcan_Ctx.RxBuff, txBuff, APP_MCAN_BUFF_LEN_BYTES))
    {
        LOG("Error: Payload mismatch for message %u\r\n", msgCount + 1U);
        retVal = FALSE;
    }
    else
    {
        /* All checks passed */
    }

    return retVal;
}
