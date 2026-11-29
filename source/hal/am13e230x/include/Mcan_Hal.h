
/*
 * Copyright (c) 2026, Texas Instruments Incorporated
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * *  Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *
 * *  Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * *  Neither the name of Texas Instruments Incorporated nor the names of
 *    its contributors may be used to endorse or promote products derived
 *    from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 * THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR
 * CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS;
 * OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 * WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR
 * OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
 * EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/**
 * \defgroup MCAN_HAL_AM13E230X CAN HAL API
 * \ingroup HAL_AM13E230X
 *
 * CAN (Controller Area Network) HAL driver provides APIs for CAN communication using
 * the Bosch MCAN FD IP core
 * \note All transfer APIs are non-blocking unless specified otherwise, i.e they
 * dont wait for the RX/TX operation to complete.
 *
 * @{
 */

#ifndef MCAN_HAL_H
#define MCAN_HAL_H

#ifdef __cplusplus
extern "C" {
#endif

#include "Std_Types.h"
#include "hw_mcan.h"
#include "Mcan_Hal_Cfg.h"

/* ========================================================================== */
/*                 Public Definitions and Macros                              */
/* ========================================================================== */

/**
 * \anchor Mcan_Hal_ErrorType
 * \name CAN HAL module error codes
 *
 * All APIs in this module return below error codes
 *
 * @{
 */

/** \brief No error */
#define MCAN_HAL_ERROR_NONE                  (0)
/** \brief Invalid instance pointer */
#define MCAN_HAL_ERROR_INVALID_INSTANCE      (1)
/** \brief Invalid parameter pointer */
#define MCAN_HAL_ERROR_INVALID_PARAM_POINTER (2)
/** \brief Invalid parameters */
#define MCAN_HAL_ERROR_INVALID_PARAMS        (3)
/** \brief Unsupported operation */
#define MCAN_HAL_ERROR_UNSUPPORTED_FEATURE   (4)
/** \brief CAN transfer fail since underlying HW was busy */
#define MCAN_HAL_ERROR_HW_BUSY               (5)
/** \brief Invalid state for the requested operation */
#define MCAN_HAL_ERROR_INVALID_STATE         (6)
/** \brief RX FIFO is empty — no message available to read */
#define MCAN_HAL_FIFO_EMPTY                  (7)

/** @} */

/**
 * \anchor Mcan_Hal_MsgLenLimits
 * \name CAN message length limits per message format
 *
 * Maximum data length in bytes for each CAN message format
 *
 * @{
 */

/** \brief Maximum data length for Classic CAN (8 bytes) */
#define MCAN_HAL_MSG_LEN_MAX_CLASSIC_BYTES (8U)
/** \brief Maximum data length for CAN FD (64 bytes) */
#define MCAN_HAL_MSG_LEN_MAX_FD_BYTES      (64U)

/** @} */

/**
 * \anchor MCAN_HAL_INTR_SRC_TX
 * \name MCAN interrupt source bit-masks (MCAN_IR / MCAN_IE register)
 *
 * Bit-mask constants for individual MCAN_IR interrupt sources. OR one or more
 * macros to build a custom TxIntrMask, RxIntrMask, or ErrorIntrMask value in
 * Mcan_Hal_TxConfigType, Mcan_Hal_RxConfigType, or Mcan_Hal_InitParamsType.
 *
 * TX interrupt sources (for TxIntrMask):
 * @{
 */
/** \brief TX Event FIFO New Entry */
#define MCAN_HAL_INTR_SRC_TX_EVENT_FIFO_NEW_ENTRY (MCAN_IR_TEFN_MASK)
/** \brief TX Event FIFO Watermark Reached */
#define MCAN_HAL_INTR_SRC_TX_EVENT_FIFO_WATERMARK (MCAN_IR_TEFW_MASK)
/** \brief TX Event FIFO Full */
#define MCAN_HAL_INTR_SRC_TX_EVENT_FIFO_FULL      (MCAN_IR_TEFF_MASK)
/** \brief TX Event FIFO Element Lost */
#define MCAN_HAL_INTR_SRC_TX_EVENT_FIFO_ELEM_LOST (MCAN_IR_TEFL_MASK)
/** \brief TX FIFO Empty */
#define MCAN_HAL_INTR_SRC_TX_FIFO_EMPTY           (MCAN_IR_TFE_MASK)
/** \brief Transmission Completed */
#define MCAN_HAL_INTR_SRC_TX_COMPLETE             (MCAN_IR_TC_MASK)
/** \brief Transmission Cancellation Finished */
#define MCAN_HAL_INTR_SRC_TX_CANCEL_FINISH        (MCAN_IR_TCF_MASK)
/** \brief Default TX interrupt mask */
#define MCAN_HAL_INTR_SRC_TX_DEFAULT \
    ((uint32)(MCAN_HAL_INTR_SRC_TX_EVENT_FIFO_NEW_ENTRY | MCAN_HAL_INTR_SRC_TX_CANCEL_FINISH))
/** @} */

/**
 * \anchor MCAN_HAL_INTR_SRC_RX
 * \name RX interrupt sources (for RxIntrMask)
 * @{
 */
/** \brief RX FIFO 0 New Message */
#define MCAN_HAL_INTR_SRC_RX_FIFO0_NEW_MSG     (MCAN_IR_RF0N_MASK)
/** \brief RX FIFO 0 Watermark Reached */
#define MCAN_HAL_INTR_SRC_RX_FIFO0_WATERMARK   (MCAN_IR_RF0W_MASK)
/** \brief RX FIFO 0 Full */
#define MCAN_HAL_INTR_SRC_RX_FIFO0_FULL        (MCAN_IR_RF0F_MASK)
/** \brief RX FIFO 0 Message Lost */
#define MCAN_HAL_INTR_SRC_RX_FIFO0_MSG_LOST    (MCAN_IR_RF0L_MASK)
/** \brief RX FIFO 1 New Message */
#define MCAN_HAL_INTR_SRC_RX_FIFO1_NEW_MSG     (MCAN_IR_RF1N_MASK)
/** \brief RX FIFO 1 Watermark Reached */
#define MCAN_HAL_INTR_SRC_RX_FIFO1_WATERMARK   (MCAN_IR_RF1W_MASK)
/** \brief RX FIFO 1 Full */
#define MCAN_HAL_INTR_SRC_RX_FIFO1_FULL        (MCAN_IR_RF1F_MASK)
/** \brief RX FIFO 1 Message Lost */
#define MCAN_HAL_INTR_SRC_RX_FIFO1_MSG_LOST    (MCAN_IR_RF1L_MASK)
/** \brief High Priority Message */
#define MCAN_HAL_INTR_SRC_RX_HIGH_PRIORITY_MSG (MCAN_IR_HPM_MASK)
/** \brief Message Stored to Dedicated RX Buffer */
#define MCAN_HAL_INTR_SRC_RX_DEDICATED_BUF     (MCAN_IR_DRX_MASK)
/** \brief Default RX interrupt mask */
#define MCAN_HAL_INTR_SRC_RX_DEFAULT                                                    \
    ((uint32)(MCAN_HAL_INTR_SRC_RX_FIFO0_NEW_MSG | MCAN_HAL_INTR_SRC_RX_FIFO1_NEW_MSG | \
              MCAN_HAL_INTR_SRC_RX_HIGH_PRIORITY_MSG | MCAN_HAL_INTR_SRC_RX_DEDICATED_BUF))
/** @} */

/**
 * \anchor MCAN_HAL_INTR_SRC_ERR
 * \name Error/status interrupt sources (for ErrorIntrMask)
 * @{
 */
/** \brief Error Passive state change */
#define MCAN_HAL_INTR_SRC_ERR_ERROR_PASSIVE       (MCAN_IR_EP_MASK)
/** \brief Warning Status change */
#define MCAN_HAL_INTR_SRC_ERR_WARNING             (MCAN_IR_EW_MASK)
/** \brief Bus Off state change */
#define MCAN_HAL_INTR_SRC_ERR_BUS_OFF             (MCAN_IR_BO_MASK)
/** \brief Watchdog Interrupt */
#define MCAN_HAL_INTR_SRC_ERR_WATCHDOG            (MCAN_IR_WDI_MASK)
/** \brief Protocol Error in Arbitration Phase */
#define MCAN_HAL_INTR_SRC_ERR_PROTOCOL_ARB        (MCAN_IR_PEA_MASK)
/** \brief Protocol Error in Data Phase */
#define MCAN_HAL_INTR_SRC_ERR_PROTOCOL_DATA       (MCAN_IR_PED_MASK)
/** \brief Access to Reserved Address */
#define MCAN_HAL_INTR_SRC_ERR_RESERVED_ADDR       (MCAN_IR_ARA_MASK)
/** \brief Message RAM Access Failure */
#define MCAN_HAL_INTR_SRC_ERR_MSG_RAM_ACCESS      (MCAN_IR_MRAF_MASK)
/** \brief Timeout Occurred */
#define MCAN_HAL_INTR_SRC_ERR_TIMEOUT             (MCAN_IR_TOO_MASK)
/** \brief Timestamp Wraparound */
#define MCAN_HAL_INTR_SRC_ERR_TIMESTAMP_WRAP      (MCAN_IR_TSW_MASK)
/** \brief Error Logging Overflow */
#define MCAN_HAL_INTR_SRC_ERR_LOGGING_OVERFLOW    (MCAN_IR_ELO_MASK)
/** \brief Bit Error Uncorrected */
#define MCAN_HAL_INTR_SRC_ERR_BIT_ERR_UNCORRECTED (MCAN_IR_BEU_MASK)
/** \brief Default error interrupt mask */
#define MCAN_HAL_INTR_SRC_ERR_DEFAULT                                                                               \
    ((uint32)(MCAN_HAL_INTR_SRC_ERR_BUS_OFF | MCAN_HAL_INTR_SRC_ERR_ERROR_PASSIVE | MCAN_HAL_INTR_SRC_ERR_WARNING | \
              MCAN_HAL_INTR_SRC_ERR_MSG_RAM_ACCESS | MCAN_HAL_INTR_SRC_RX_FIFO0_MSG_LOST |                          \
              MCAN_HAL_INTR_SRC_RX_FIFO1_MSG_LOST | MCAN_HAL_INTR_SRC_TX_EVENT_FIFO_ELEM_LOST))
/** @} */

/**
 * \anchor Mcan_Hal_RxFilterElementLimits
 * \name CAN RX filter element limits
 *
 * Maximum number of filter elements supported
 *
 * @{
 */

/** \brief Maximum number of standard ID RX filter elements supported by MCAN FD */
#define MCAN_HAL_RX_STD_FILTER_ELEMENT_MAX (128U)
/** \brief Maximum number of extended ID RX filter elements supported by MCAN FD */
#define MCAN_HAL_RX_EXT_FILTER_ELEMENT_MAX (64U)
/** \brief Maximum number of RX filter elements supported by MCAN FD */
#define MCAN_HAL_RX_FILTER_ELEMENT_MAX     (128U)

/** @} */

/** \brief Maximum number of dedicated RX buffers (MCAN_RXBC, up to 64 */
#define MCAN_HAL_RX_BUFFER_MAX (64U)

/** \brief Maximum number of TX buffers (dedicated + FIFO/Queue combined, MCAN_TXBC, up to 32 ) */
#define MCAN_HAL_TX_BUFFER_MAX (32U)

/* ========================================================================== */
/*                 Public Typedefs                                            */
/* ========================================================================== */

/* -------------------------------------------------------------------------- */
/*                 CAN Instance Enumerations                                  */
/* -------------------------------------------------------------------------- */

/**
 * @brief CAN instance states
 */
typedef enum
{
    /** \brief Instance is not configured */
    MCAN_HAL_STATE_UNCONFIGURED = 0U,
    /** \brief Instance is initialized but not yet started on the bus */
    MCAN_HAL_STATE_INITIALIZED,
    /** \brief Instance is stopped (SW_INIT mode, not on bus) */
    MCAN_HAL_STATE_STOP,
    /** \brief Instance is started and actively communicating on the bus */
    MCAN_HAL_STATE_START
} Mcan_Hal_StateType;

/**
 * @brief CAN processing mode
 *
 * Selects whether a CAN event (TX confirmation, RX indication) is handled
 * by polling or by interrupt-driven callback. This is a controller-level,
 * init-time setting — all hardware objects on the same controller share the
 * same processing mode and it must not be changed after Mcan_Hal_Init() returns.
 */
typedef enum
{
    /** \brief Polling mode — application calls the Poll API to check for events */
    MCAN_HAL_PROCESSING_MODE_POLLING   = 0U,
    /** \brief Interrupt mode — hardware interrupt triggers the registered callback */
    MCAN_HAL_PROCESSING_MODE_INTERRUPT = 1U
} Mcan_Hal_ProcessingModeType;

/**
 * \anchor MCAN_HAL_PROTOCOL_CONTROLLER_STATUS
 * \name Protocol Controller status bit-flags (MCAN_PSR register)
 *
 * Bit-mask constants reflecting the live state of the CAN Protocol Controller
 * as read from the MCAN_PSR register. Multiple flags may be set simultaneously
 * (e.g. MCAN_HAL_PROTOCOL_CONTROLLER_STATUS_ERROR_PASSIVE and
 * MCAN_HAL_PROTOCOL_CONTROLLER_STATUS_BUS_OFF).
 * Test individual bits against the uint32 value returned by
 * Mcan_Hal_GetProtocolControllerStatus().
 *
 * The ACT field (MCAN_PSR[4:3]) encodes the current bus activity as a 2-bit value.
 * Compare the uint32 result directly against the ACT_* constants after masking with
 * 0x18U (bits [4:3]).
 * @{
 */
/** \brief ACT == 0b00: Controller is synchronizing (bus integration) */
#define MCAN_HAL_PROTOCOL_CONTROLLER_STATUS_ACT_SYNCHRONIZING (0x00U)
/** \brief ACT == 0b01: Controller is idle on the CAN bus */
#define MCAN_HAL_PROTOCOL_CONTROLLER_STATUS_ACT_IDLE          (1U << MCAN_PSR_ACT_OFS)
/** \brief ACT == 0b10: Controller is currently receiving a frame */
#define MCAN_HAL_PROTOCOL_CONTROLLER_STATUS_ACT_RECEIVER      (2U << MCAN_PSR_ACT_OFS)
/** \brief ACT == 0b11: Controller is currently transmitting a frame */
#define MCAN_HAL_PROTOCOL_CONTROLLER_STATUS_ACT_TRANSMITTER   (3U << MCAN_PSR_ACT_OFS)
/** \brief Mask to extract the ACT field from the status value */
#define MCAN_HAL_PROTOCOL_CONTROLLER_STATUS_ACT_MASK          (MCAN_PSR_ACT_MASK)
/** \brief Error Passive flag (MCAN_PSR.EP == 1).
 *         The node's error counter has exceeded the error-passive threshold (128). */
#define MCAN_HAL_PROTOCOL_CONTROLLER_STATUS_ERROR_PASSIVE     (MCAN_PSR_EP_MASK)
/** \brief Warning Status flag (MCAN_PSR.EW == 1).
 *         At least one error counter has reached the warning level (96). */
#define MCAN_HAL_PROTOCOL_CONTROLLER_STATUS_WARNING           (MCAN_PSR_EW_MASK)
/** \brief Bus Off flag (MCAN_PSR.BO == 1).
 *         The transmit error counter exceeded 255; CAN protocol operation is stopped. */
#define MCAN_HAL_PROTOCOL_CONTROLLER_STATUS_BUS_OFF           (MCAN_PSR_BO_MASK)
/** @} */

/**
 * @brief CAN Message Format Type
 */
typedef enum
{
    /** \brief Classic CAN message format (up to 8 bytes) */
    MCAN_HAL_MSG_FORMAT_CLASSIC = 0U,
    /** \brief CAN FD message format (up to 64 bytes) */
    MCAN_HAL_MSG_FORMAT_FD
} Mcan_Hal_MsgFormatType;

/**
 * @brief CAN Message Direction Type
 */
typedef enum
{
    /** \brief Receive direction */
    MCAN_HAL_MSG_DIRECTION_RX = 0U,
    /** \brief Transmit direction */
    MCAN_HAL_MSG_DIRECTION_TX
} Mcan_Hal_MsgDirectionType;

/**
 * @brief CAN RX Source Type
 *
 * Identifies the RX hardware source passed to the
 * \ref Mcan_Hal_RxIndicationCallbackType callback and used in Mcan_Hal_RxFifoDequeue().
 *
 * When used in Mcan_Hal_RxFifoDequeue(), only \ref MCAN_HAL_RX_FIFO_0 and
 * \ref MCAN_HAL_RX_FIFO_1 are valid.
 *
 * When passed to the RX indication callback:
 * - \ref MCAN_HAL_RX_FIFO_0 / \ref MCAN_HAL_RX_FIFO_1 :
 *   Call Mcan_Hal_RxFifoDequeue() with the same source to read the frame.
 * - \ref MCAN_HAL_RX_DEDICATED_BUF :
 *   Call Mcan_Hal_RxBufPoll() to find which buffer index has new data,
 *   then call Mcan_Hal_RxDedicatedBufDequeue() for each returned index.
 * - \ref MCAN_HAL_RX_HIGH_PRIORITY :
 *   A high-priority frame has been received. Call Mcan_Hal_GetHighPriorityMsgStatus()
 *   to find where it was stored (FIFO 0, FIFO 1, or dedicated buffer), then call the
 *   appropriate read function. The normal FIFO or dedicated buffer callback will also
 *   fire for the same frame — the application must ensure the frame is read exactly once.
 *   Typical use: read the frame immediately in the HPM callback and skip the subsequent
 *   FIFO callback, or use the HPM callback only to set a priority flag and let the
 *   normal FIFO callback do the actual read.
 */
typedef enum
{
    /** \brief RX FIFO 0 */
    MCAN_HAL_RX_FIFO_0        = 0U,
    /** \brief RX FIFO 1 */
    MCAN_HAL_RX_FIFO_1        = 1U,
    /** \brief Dedicated RX buffer — new message stored (MCAN_IR.DRX).
     *         Call Mcan_Hal_RxBufPoll() to find which buffer index has new data. */
    MCAN_HAL_RX_DEDICATED_BUF = 2U,
    /** \brief High Priority Message (MCAN_IR.HPM) — a frame matching a high-priority
     *         filter has been received. Call Mcan_Hal_GetHighPriorityMsgStatus() to
     *         find the storage location. The normal FIFO or buffer callback also fires. */
    MCAN_HAL_RX_HIGH_PRIORITY = 3U
} Mcan_Hal_RxFifoType;

/**
 * @brief CAN RX FIFO Operation Mode Type
 *
 * Selects whether an RX FIFO operates in blocking or overwrite mode.
 * Maps to MCAN_RXFnC.FnOM bit.
 */
typedef enum
{
    /** \brief Blocking mode (default): new messages are rejected when FIFO is full */
    MCAN_HAL_RX_FIFO_MODE_BLOCKING  = 0U,
    /** \brief Overwrite mode: oldest message is overwritten when FIFO is full */
    MCAN_HAL_RX_FIFO_MODE_OVERWRITE = 1U
} Mcan_Hal_RxFifoModeType;

/**
 * @brief CAN TX Buffer Selection Type
 */
typedef enum
{
    /** \brief TX FIFO — messages transmitted in FIFO order (MCAN_TXBC.TFQM=0) */
    MCAN_HAL_TX_BUFFER_FIFO = 0U,
    /** \brief TX Queue — messages transmitted in priority order, lowest ID first (MCAN_TXBC.TFQM=1) */
    MCAN_HAL_TX_BUFFER_QUEUE,
    /** \brief TX Dedicated Buffer — message placed in a specific numbered buffer */
    MCAN_HAL_TX_BUFFER_DEDICATED
} Mcan_Hal_TxBufferType;

/**
 * @brief CAN RX Filter Action Type
 *
 * Specifies the action taken when a filter element matches a received frame.
 * Maps to the SFEC/EFEC field in the Standard/Extended Message ID Filter Element.
 */
typedef enum
{
    /** \brief Disable filter element — no action (SFEC/EFEC = 000) */
    MCAN_HAL_RX_FILTER_ACTION_DISABLE             = 0U,
    /** \brief Accept the message into RX FIFO 0 on filter match (SFEC/EFEC = 001) */
    MCAN_HAL_RX_FILTER_ACTION_ACCEPT_FIFO0        = 1U,
    /** \brief Accept the message into RX FIFO 1 on filter match (SFEC/EFEC = 002) */
    MCAN_HAL_RX_FILTER_ACTION_ACCEPT_FIFO1        = 2U,
    /** \brief Reject the message on filter match (SFEC/EFEC = 003) */
    MCAN_HAL_RX_FILTER_ACTION_REJECT              = 3U,
    /** \brief Set High Priority Message interrupt (MCAN_IR.HPM) on filter match (SFEC/EFEC = 004) */
    MCAN_HAL_RX_FILTER_ACTION_HIGH_PRIORITY       = 4U,
    /** \brief Set HPM interrupt and store in RX FIFO 0 on filter match (SFEC/EFEC = 005) */
    MCAN_HAL_RX_FILTER_ACTION_HIGH_PRIORITY_FIFO0 = 5U,
    /** \brief Set HPM interrupt and store in RX FIFO 1 on filter match (SFEC/EFEC = 006) */
    MCAN_HAL_RX_FILTER_ACTION_HIGH_PRIORITY_FIFO1 = 6U,
    /** \brief Store into dedicated Rx Buffer (SFEC/EFEC = 007, SFT/EFT ignored) */
    MCAN_HAL_RX_FILTER_ACTION_STORE_RX_BUFFER     = 7U
} Mcan_Hal_RxFilterActionType;

/**
 * @brief CAN Protocol Error Code Type
 *
 * Enumerates the different protocol error codes that can occur during CAN communication.
 */
typedef enum
{
    /** \brief No error - LEC has been reset by successful reception/transmission */
    MCAN_HAL_PROTOCOL_ERROR_NO_ERROR = 0U,
    /** \brief Bit stuffing error - more than 5 equal bits in a sequence */
    MCAN_HAL_PROTOCOL_ERROR_STUFF_ERROR,
    /** \brief Form error - fixed format part has wrong format */
    MCAN_HAL_PROTOCOL_ERROR_FORM_ERROR,
    /** \brief ACK error - message was not acknowledged by another node */
    MCAN_HAL_PROTOCOL_ERROR_ACK_ERROR,
    /** \brief Bit 1 error - recessive bit was transmitted but dominant was monitored */
    MCAN_HAL_PROTOCOL_ERROR_BIT1_ERROR,
    /** \brief Bit 0 error - dominant bit was transmitted but recessive was monitored */
    MCAN_HAL_PROTOCOL_ERROR_BIT0_ERROR,
    /** \brief CRC error - received CRC does not match calculated CRC */
    MCAN_HAL_PROTOCOL_ERROR_CRC_ERROR,
    /** \brief No change - no CAN bus event detected since last read */
    MCAN_HAL_PROTOCOL_ERROR_NO_CHANGE
} Mcan_Hal_ProtocolErrorType;

/**
 * @brief CAN Activity State Type
 *
 * Enumerates the different activity states of the CAN controller during communication.
 */
typedef enum
{
    /** \brief Synchronizing - controller is synchronizing on CAN communication */
    MCAN_HAL_ACTIVITY_STATE_SYNCHRONIZING = 0U,
    /** \brief Idle - controller is neither transmitting nor receiving */
    MCAN_HAL_ACTIVITY_STATE_IDLE,
    /** \brief Receiver - controller is operating as receiver */
    MCAN_HAL_ACTIVITY_STATE_RECEIVER,
    /** \brief Transmitter - controller is operating as transmitter */
    MCAN_HAL_ACTIVITY_STATE_TRANSMITTER
} Mcan_Hal_ActivityStateType;

/**
 * @brief CAN Non-matching Frame Handling Type
 *
 * Defines how received frames that do not match any filter element are handled.
 * Maps to MCAN_GFC.ANFS (standard) and MCAN_GFC.ANFE (extended) fields.
 */
typedef enum
{
    /** \brief Accept non-matching frames into RX FIFO 0 */
    MCAN_HAL_NON_MATCHING_ACCEPT_FIFO0 = 0U,
    /** \brief Accept non-matching frames into RX FIFO 1 */
    MCAN_HAL_NON_MATCHING_ACCEPT_FIFO1 = 1U,
    /** \brief Reject non-matching frames */
    MCAN_HAL_NON_MATCHING_REJECT       = 2U
} Mcan_Hal_NonMatchingFrameHandlingType;

/**
 * \brief Loopback mode selection
 *
 * Controls which loopback mode is activated
 */
typedef enum
{
    /** \brief No loopback — normal bus operation */
    MCAN_HAL_LOOPBACK_NONE     = 0U,
    /** \brief Internal loopback — TX connected to RX internally */
    MCAN_HAL_LOOPBACK_INTERNAL = 1U,
    /** \brief External loopback — TX connected to RX via bus; frames visible on bus */
    MCAN_HAL_LOOPBACK_EXTERNAL = 2U
} Mcan_Hal_LoopbackModeType;

/* -------------------------------------------------------------------------- */
/*                 CAN Instance Structures                                    */
/* -------------------------------------------------------------------------- */

/* Forward declaration for callback function pointer types */
struct Mcan_Hal_InstanceType_s;
struct Mcan_Hal_TransferParamsType_s;
struct Mcan_Hal_MessageParamsType_s;

/**
 * @brief CAN RX Indication callback function pointer type
 *
 * Called from Mcan_Hal_InterruptHandler_Line0() (interrupt mode) or
 * Mcan_Hal_RxFifoPoll() (non-interrupt mode) when a CAN message is received.
 * The \p rxSource parameter identifies where the frame was stored:
 *
 * - \ref MCAN_HAL_RX_FIFO_0 / \ref MCAN_HAL_RX_FIFO_1 :
 *   Call Mcan_Hal_RxFifoDequeue() with the same source to read the frame.
 * - \ref MCAN_HAL_RX_DEDICATED_BUF :
 *   Call Mcan_Hal_RxBufPoll() to find which buffer index has new data,
 *   then call Mcan_Hal_RxDedicatedBufDequeue() for each returned index.
 * - \ref MCAN_HAL_RX_HIGH_PRIORITY :
 *   A high-priority frame has been received (MCAN_IR.HPM). Call
 *   Mcan_Hal_GetHighPriorityMsgStatus() to find the storage location, then call
 *   the appropriate read function. The normal FIFO or buffer callback will also fire
 *   for the same frame — ensure the frame is read exactly once.
 *
 * \param[in] instancePtr  Pointer to CAN HW instance
 * \param[in] rxSource     RX source identifying where the message was stored
 * \param[in] userArgsPtr  Pointer to user arguments
 */
typedef void (*Mcan_Hal_RxIndicationCallbackType)(struct Mcan_Hal_InstanceType_s *instancePtr,
                                                  Mcan_Hal_RxFifoType rxSource, void *userArgsPtr);

/**
 * @brief CAN Dedicated RX Buffer indication callback function pointer type
 *
 * Called from Mcan_Hal_InterruptHandler_Line0() when MCAN_IR.DRX fires (one or more
 * dedicated RX buffers have new data). The \p ndatLow and \p ndatHigh parameters carry
 * the full MCAN_NDAT1 and MCAN_NDAT2 register values captured at interrupt time, so the
 * application can determine which buffer indices have new data without an extra register
 * read.
 *
 * Bit N of \p ndatLow corresponds to dedicated RX buffer N (0-31).
 * Bit N of \p ndatHigh corresponds to dedicated RX buffer N+32 (32-63).
 *
 * For each set bit, call Mcan_Hal_RxDedicatedBufDequeue() with the corresponding buffer
 * index to read the frame and clear the NDAT flag.
 *
 * \param[in] instancePtr  Pointer to CAN HW instance
 * \param[in] ndatLow      MCAN_NDAT1 value — new-data flags for buffers 0-31
 * \param[in] ndatHigh     MCAN_NDAT2 value — new-data flags for buffers 32-63
 * \param[in] userArgsPtr  Pointer to user arguments
 */
typedef void (*Mcan_Hal_RxDedicatedBufCallbackType)(struct Mcan_Hal_InstanceType_s *instancePtr, uint32 ndatLow,
                                                    uint32 ndatHigh, void *userArgsPtr);

/**
 * @brief CAN TX Confirmation callback function pointer type
 *
 * Called when a CAN message is successfully transmitted.
 *
 * \param[in] instancePtr Pointer to CAN HW instance
 * \param[in] userArgsPtr Pointer to user arguments
 */
typedef void (*Mcan_Hal_TxConfirmationCallbackType)(struct Mcan_Hal_InstanceType_s *instancePtr, void *userArgsPtr);

/**
 * @brief CAN Error/Status confirmation callback function pointer type
 *
 * Called from Mcan_Hal_InterruptHandler_Line0() when one or more error or status
 * interrupt sources (MCAN_IR register) are pending and enabled.
 * The MCAN_IR value has already been cleared before this callback is invoked.
 *
 * \param[in] instancePtr  Pointer to CAN HW instance
 * \param[in] intrStatus   MCAN_IR register value captured before clearing,
 *                         indicating which interrupt sources fired
 * \param[in] userArgsPtr  Pointer to user arguments
 */
typedef void (*Mcan_Hal_ErrorCallbackType)(struct Mcan_Hal_InstanceType_s *instancePtr, uint32 intrStatus,
                                           void *userArgsPtr);

/**
 * @brief CAN RX Filter Type
 *
 * Specifies the filter matching type for RX filtering.
 * Maps to SFT[1:0] (standard) and EFT[1:0] (extended) fields.
 */
typedef enum
{
    /** \brief Range filter: sfid2 >= ID >= sfid1 for standard, efid2 >= ID >= efid1 for extended */
    MCAN_HAL_RX_FILTER_TYPE_RANGE          = 0U,
    /** \brief Dual filter: ID matches sfid1 OR sfid2 */
    MCAN_HAL_RX_FILTER_TYPE_DUAL           = 1U,
    /** \brief Mask filter: (ID & mask) == (filter_id & mask) */
    MCAN_HAL_RX_FILTER_TYPE_MASK           = 2U,
    /** \brief Range filter without XIDAM mask (extended only, EFT = 11) */
    MCAN_HAL_RX_FILTER_TYPE_RANGE_NO_XIDAM = 3U
} Mcan_Hal_RxFilterType;

/**
 * @brief CAN RX Filter Element Configuration (FEC)
 *
 * Filter Element Configuration ID + Mask.
 * The IP supports up to 128 Standard ID Filter Elements and 64 Extended ID Filter Elements.
 *
 * RX filtering is done to filter all incoming messages based on their identifiers.
 * Filters can be configured to accept or reject messages with specific IDs, thereby
 * reducing the number of messages that need to be processed by the software.
 */
typedef struct
{
    /** \brief Filter element index (0 to MCAN_HAL_RX_STD_FILTER_ELEMENT_MAX-1 for standard,
     *         0 to MCAN_HAL_RX_EXT_FILTER_ELEMENT_MAX-1 for extended) */
    uint8                       FilterIndex;
    /** \brief Enable/Disable bit - tells the IP whether to use this filter element for filtering.
     *         Can be enabled/disabled anytime while the IP is in operation. */
    boolean                     Enable;
    /** \brief Filter action - determines what happens when this filter matches (SFEC/EFEC field).
     *         The target FIFO is implicit in the action:
     *         ACCEPT_FIFO0 / HIGH_PRIORITY_FIFO0 → RX FIFO 0
     *         ACCEPT_FIFO1 / HIGH_PRIORITY_FIFO1 → RX FIFO 1
     *         STORE_RX_BUFFER → dedicated RX buffer (see RxBufferIndex)
     *         REJECT / DISABLE → no storage */
    Mcan_Hal_RxFilterActionType RxFilterAction;
    /** \brief Dedicated RX buffer index - used when RxFilterAction is STORE_RX_BUFFER
     *         (SFID2[5:0] / EFID2[5:0]); must be < MCAN_HAL_RX_BUFFER_MAX */
    uint8                       RxBufferIndex;
    /** \brief Message ID value to filter (standard 11-bit or extended 29-bit) */
    uint32                      MessageID;
    /** \brief Message ID mask - bits set to 1 are compared, bits set to 0 are ignored
     *         (used for MASK filter type) */
    uint32                      MessageIDMask;
    /** \brief Extended identifier flag - FALSE for standard (11-bit), TRUE for extended (29-bit) */
    boolean                     UseExtendedID;
    /** \brief Filter type - Range, Dual, Mask, or Range-no-XIDAM */
    Mcan_Hal_RxFilterType       FilterType;
} Mcan_Hal_RxFilterElementType;

/**
 * @brief CAN Global Filter Configuration Type
 *
 * Controls how non-matching frames and remote frames are handled globally.
 * Maps to the MCAN_GFC register (offset 0x7080).
 */
typedef struct
{
    /** \brief Handling of non-matching standard frames (MCAN_GFC.ANFS) */
    Mcan_Hal_NonMatchingFrameHandlingType AcceptNonMatchingStandard;
    /** \brief Handling of non-matching extended frames (MCAN_GFC.ANFE) */
    Mcan_Hal_NonMatchingFrameHandlingType AcceptNonMatchingExtended;
    /** \brief Reject all remote frames with 11-bit standard IDs (MCAN_GFC.RRFS) */
    boolean                               RejectRemoteStandard;
    /** \brief Reject all remote frames with 29-bit extended IDs (MCAN_GFC.RRFE) */
    boolean                               RejectRemoteExtended;
} Mcan_Hal_GlobalFilterConfigType;

/**
 * @brief CAN High Priority Message Status Type
 *
 * Status information from the MCAN_HPMS register, updated whenever a filter
 * element configured with SFEC/EFEC = 100, 101, or 110 matches a received frame.
 * A dedicated RX buffer can be used to receive high-priority messages by
 * configuring a filter element with SFEC/EFEC = 111 (STORE_RX_BUFFER action).
 */
typedef struct
{
    /** \brief Filter list indicator: FALSE = Standard Filter List, TRUE = Extended Filter List */
    boolean FilterList;
    /** \brief Index of the matching filter element (0 to LSS-1 or LSE-1) */
    uint8   FilterIndex;
    /** \brief Message Storage Indicator: 0=No FIFO, 1=FIFO message lost,
     *         2=stored in FIFO 0, 3=stored in FIFO 1 */
    uint8   MessageStorageIndicator;
    /** \brief Buffer index of the Rx FIFO element where the message was stored
     *         (valid when MSI[1]=1) */
    uint8   BufferIndex;
} Mcan_Hal_HighPriorityMsgStatusType;

/**
 * @brief CAN Transfer Parameters
 *
 * \note The caller is responsible for ensuring that DataBufferPtr points to a
 * buffer of at least DataLenBytes size. Only DataLenBytes number of bytes
 * will be accessed from DataBufferPtr. Maximum payload is 64 bytes (CAN FD).
 */
typedef struct Mcan_Hal_TransferParamsType_s
{
    /** \brief Data length in bytes (number of bytes to transfer from/to DataBufferPtr).
     *         Maximum value is MCAN_HAL_MSG_LEN_MAX_FD_BYTES (64). */
    uint8  DataLenBytes;
    /** \brief Pointer to data buffer (must be at least DataLenBytes in size) */
    uint8 *DataBufferPtr;
} Mcan_Hal_TransferParamsType;

/**
 * @brief CAN Message Parameters
 *
 * Message header parameters structure for both TX and RX operations.
 */
typedef struct Mcan_Hal_MessageParamsType_s
{
    /** \brief Message format - Classic CAN or CAN FD */
    Mcan_Hal_MsgFormatType    MsgFormat;
    /** \brief Message direction - RX or TX */
    Mcan_Hal_MsgDirectionType Direction;
    /** \brief Message length in bytes */
    uint8                     MsgLength;
    /** \brief Standard Message ID (11-bit, valid when UseExtendedID=FALSE, range 0x000-0x7FF). */
    uint32                    StandardMessageID;
    /** \brief Extended Message ID (29-bit, valid when UseExtendedID=TRUE, range 0x00000000-0x1FFFFFFF). */
    uint32                    ExtendedMessageID;
    /** \brief Extended identifier flag - FALSE for standard (11-bit), TRUE for extended (29-bit) */
    boolean                   UseExtendedID;
    /** \brief Remote Transmission Request flag */
    boolean                   RTR;
    /** \brief Bit Rate Switch (BRS) - FD only, ignored for Classic CAN */
    boolean                   BRS;
    /** \brief Error State Indicator (ESI) - FD only, ignored for Classic CAN */
    boolean                   ESI;
    /** \brief Event FIFO Control (EFC) - TX only: TRUE to store TX event in TX Event FIFO */
    boolean                   EFC;
    /** \brief Message Marker [7:0] - TX only: copied into TX Event FIFO element for identification.
     *         Note: MCAN hardware MM field is 8-bit (T1[31:24]); only lower 8 bits are used. */
    uint16                    MessageMarker;
    /** \brief TX Buffer index - used when TxBufferType is MCAN_HAL_TX_BUFFER_DEDICATED (0-31) */
    uint8                     TxBufferIndex;
    /** \brief TX Buffer type selection - FIFO, Queue, or Dedicated */
    Mcan_Hal_TxBufferType     TxBufferType;
    /** \brief RX source — output only: identifies where the received frame was stored.
     *         Set by Mcan_Hal_RxFifoDequeue() and Mcan_Hal_RxDedicatedBufDequeue() on return. */
    Mcan_Hal_RxFifoType       RxSource;
    /** \brief Accepted Non-Matching Frame flag - RX only: TRUE if frame did not match any filter */
    boolean                   AcceptedNonMatchingFrame;
    /** \brief Filter Index - RX only: index of the matching filter element
     *         (valid when ANMF=FALSE) */
    uint8                     FilterIndex;
    /** \brief RX Timestamp - RX only: timestamp counter value captured at start of frame reception
     *         (RXTS[15:0] from Rx Buffer/FIFO element R1). The internal counter is 16-bit;
     *         an external 64-bit timestamp counter can be used via MCAN_TSCC.TSS=10. */
    uint64                    RxTimestamp;
} Mcan_Hal_MessageParamsType;

/**
 * @brief CAN TX configuration parameters
 *
 * Groups all TX-related Message RAM and queue configuration fields used during initialization.
 *
 */
typedef struct
{
    /** \brief Number of dedicated TX buffers
     *         Total dedicated + FIFO/Queue must not exceed MCAN_HAL_TX_BUFFER_MAX (32). */
    uint8                               TxBufNum;
    /** \brief TX FIFO/Queue size
     *         Total dedicated + FIFO/Queue must not exceed MCAN_HAL_TX_BUFFER_MAX (32). */
    uint8                               TxFifoSize;
    /** \brief TX FIFO/Queue operating mode
     *         FALSE (default): TX FIFO — messages transmitted in FIFO order.
     *         TRUE            : TX Queue — hardware transmits highest-priority message first. */
    boolean                             TxQueueMode;
    /** \brief TX Buffer element data field size in bytes
     *         For Classic CAN (MaxMsgFormat=CLASSIC): fixed at 8 bytes.
     *         For CAN FD (MaxMsgFormat=FD): choose 8, 12, 16, 20, 24, 32, 48, or 64. */
    uint8                               TxBufElemSize;
    /** \brief TX Event FIFO size. Set to 0 to disable TX Event FIFO. */
    uint8                               TxEventFifoSize;
    /** \brief TX Event FIFO watermark level (0=disabled, MCAN_TXEFC.EFWM);
     *         MCAN_IR.TEFW fires when fill level reaches this value */
    uint8                               TxEventFifoWatermark;
    /** \brief TX processing mode: polling or interrupt.
     *         POLLING   — use Mcan_Hal_CheckTxConfirmationPoll() to detect TX completion.
     *         INTERRUPT — TX Event FIFO new entry fires the TxConfirmationCb callback. */
    Mcan_Hal_ProcessingModeType         TxProcessingMode;
    /** \brief TX Confirmation callback — called from Mcan_Hal_InterruptHandler_Line0() when a frame
     *         has been successfully transmitted */
    Mcan_Hal_TxConfirmationCallbackType TxConfirmationCb;
    /** \brief TX interrupt enable mask. OR \ref MCAN_HAL_INTR_SRC_TX macros to select which
     *         TX interrupt sources are enabled. Use \ref MCAN_HAL_INTR_SRC_TX_DEFAULT for the
     *         recommended set. Set to 0U to disable all TX interrupts. */
    uint32                              TxIntrMask;
    /** \brief Disable Automatic Retransmission (MCAN_CCCR.DAR).
     *         FALSE (default): automatic retransmission enabled.
     *         TRUE : automatic retransmission disabled. */
    boolean                             DisableAutoRetransmission;
    /** \brief Enable Transmit Pause
     *         When TRUE, MCAN pauses 2 CAN bit times after each successful transmission. */
    boolean                             EnableTransmitPause;
} Mcan_Hal_TxConfigType;

/**
 * @brief CAN RX configuration parameters
 *
 * Groups all RX-related Message RAM, FIFO, filter, and global filter configuration fields
 * used during initialization.
 *
 * \note Global filter configuration (MCAN_GFC) and Extended ID AND Mask (MCAN_XIDAM) are
 *       applied internally by Mcan_Hal_Init() using the fields below.
 */
typedef struct
{
    /** \brief Number of Standard ID filters (0-128) */
    uint8                                 StdFilterCount;
    /** \brief Number of Extended ID filters (0-64) */
    uint8                                 ExtFilterCount;
    /** \brief RX FIFO 0 Size — count of message elements the FIFO can hold (0-64).
     *         Set to 0 to disable RX FIFO 0. */
    uint8                                 RxFifo0Size;
    /** \brief RX FIFO 0 element data field size in bytes.
     *         For Classic CAN (MaxMsgFormat=CLASSIC): fixed at 8 bytes.
     *         For CAN FD (MaxMsgFormat=FD): choose 8, 12, 16, 20, 24, 32, 48, or 64. */
    uint8                                 RxFifo0ElemSize;
    /** \brief RX FIFO 0 operation mode: blocking or overwrite */
    Mcan_Hal_RxFifoModeType               RxFifo0Mode;
    /** \brief RX FIFO 0 watermark level (0=disabled) */
    uint8                                 RxFifo0Watermark;
    /** \brief RX FIFO 1 Size — count of message elements the FIFO can hold (0-64).
     *         Set to 0 to disable RX FIFO 1. */
    uint8                                 RxFifo1Size;
    /** \brief RX FIFO 1 element data field size in bytes.
     *         For Classic CAN (MaxMsgFormat=CLASSIC): fixed at 8 bytes.
     *         For CAN FD (MaxMsgFormat=FD): choose 8, 12, 16, 20, 24, 32, 48, or 64. */
    uint8                                 RxFifo1ElemSize;
    /** \brief RX FIFO 1 operation mode: blocking or overwrite */
    Mcan_Hal_RxFifoModeType               RxFifo1Mode;
    /** \brief RX FIFO 1 watermark level (0=disabled) */
    uint8                                 RxFifo1Watermark;
    /** \brief Number of dedicated RX buffers (0-64) */
    uint8                                 RxBufCount;
    /** \brief RX Buffer element data field size in bytes
     *         For Classic CAN (MaxMsgFormat=CLASSIC): fixed at 8 bytes.
     *         For CAN FD (MaxMsgFormat=FD): choose 8, 12, 16, 20, 24, 32, 48, or 64. */
    uint8                                 RxBufElemSize;
    /** \brief Handling of non-matching standard frames */
    Mcan_Hal_NonMatchingFrameHandlingType AcceptNonMatchingStandard;
    /** \brief Handling of non-matching extended frames */
    Mcan_Hal_NonMatchingFrameHandlingType AcceptNonMatchingExtended;
    /** \brief Reject all remote frames with 11-bit standard IDs */
    boolean                               RejectRemoteStandard;
    /** \brief Reject all remote frames with 29-bit extended IDs */
    boolean                               RejectRemoteExtended;
    /** \brief Extended ID AND Mask (MCAN_XIDAM.EIDM, 29-bit).
     *         The received 29-bit ID is ANDed with this mask before range filter comparison.
     *         Set to 0x1FFFFFFFU to disable masking (reset default) */
    uint32                                ExtendedIdMask;
    /** \brief RX FIFO processing mode: polling or interrupt */
    Mcan_Hal_ProcessingModeType           RxProcessingMode;
    /** \brief RX Indication callback — called from Mcan_Hal_InterruptHandler_Line0() when a frame
     *         is received into RX FIFO 0, RX FIFO 1. */
    Mcan_Hal_RxIndicationCallbackType     RxIndicationCb;
    /** \brief Dedicated RX buffer indication callback — called from Mcan_Hal_InterruptHandler_Line0()
     *         when MCAN_IR.DRX fires. Passes the full MCAN_NDAT1 (ndatLow) and MCAN_NDAT2 (ndatHigh)
     *         bitmasks.
     *         Set to NULL_PTR to ignore dedicated RX buffer events. */
    Mcan_Hal_RxDedicatedBufCallbackType   RxDedicatedBufCb;
    /** \brief RX interrupt enable mask. OR \ref MCAN_HAL_INTR_SRC_RX macros to select which
     *         RX interrupt sources are enabled. Use \ref MCAN_HAL_INTR_SRC_RX_DEFAULT for the
     *         recommended set. Set to 0U to disable all RX interrupts. */
    uint32                                RxIntrMask;
} Mcan_Hal_RxConfigType;

/** \brief CAN HW initialization parameters */
typedef struct
{
    /** \brief Pointer to CAN HW registers - MCAN base address. */
    void                       *HwRegsPtr;
    /** \brief Pointer to user arguments, returned back to user when any CAN callback is called */
    void                       *UserArgsPtr;
    /** \brief Maximum message format supported by this instance (Classic or FD).
     *         Configures MCAN_CCCR.FDOE and MCAN_CCCR.BRSE bits */
    Mcan_Hal_MsgFormatType      MaxMsgFormat;
    /** \brief TX queue, buffer, and callback configuration */
    Mcan_Hal_TxConfigType       TxConfig;
    /** \brief RX FIFO, buffer, filter, global filter, and callback configuration */
    Mcan_Hal_RxConfigType       RxConfig;
    /** \brief Error/status callback — called from Mcan_Hal_InterruptHandler_Line0() when one or more
     *         error/status interrupt sources (MCAN_IR) are pending. Only called when non-NULL. */
    Mcan_Hal_ErrorCallbackType  ErrorCb;
    /** \brief Error processing mode set during Mcan_Hal_Init */
    Mcan_Hal_ProcessingModeType ErrorProcessingMode;
    /** \brief Error interrupt enable mask. OR \ref MCAN_HAL_INTR_SRC_ERR macros to select which
     *         error/status interrupt sources are enabled. Use \ref MCAN_HAL_INTR_SRC_ERR_DEFAULT
     *         for the recommended set. Set to 0U to disable all error interrupts. */
    uint32                      ErrorIntrMask;
    /** \brief Timestamp counter prescaler
     *         Timestamp increments every (TimestampPrescaler + 1) CAN bit periods.
     *         0 (default) = increment every CAN bit period. */
    uint8                       TimestampPrescaler;
    /** \brief Enable the MCAN timeout counter
     *         When TRUE, MCAN_IR.TOO fires when the counter reaches 0.
     *         FALSE (default): timeout counter disabled. */
    boolean                     TimeoutEnable;
    /** \brief Timeout counter preload value
     *         Counter counts down from this value. Only used when TimeoutEnable=TRUE. */
    uint16                      TimeoutPreload;
    /** \brief Emulation/debug suspend mode (MCANSS_CTRL.DBGSUSP_FREE).
     *         FALSE (default): MCAN stops immediately when debugger asserts
     *                          suspend (DBGSUSP_FREE=0).
     *         TRUE : When suspend is asserted, an internal clock-stop request is issued; MCAN finishes all pending TX
     * frames, waits for bus idle, then sets MCAN_CCCR.INIT=1. */
    boolean                     EmulationEnable;
    /** \brief Edge Filtering during Bus Integration (MCAN_CCCR.EFBI).
     *         FALSE (default): Edge filtering disabled.
     *         TRUE : Two consecutive dominant time quanta required to detect an edge for hard synchronization. */
    boolean                     EdgeFilteringEnable;
    /** \brief Protocol Exception Handling Disable (MCAN_CCCR.PXHD).
     *         FALSE (default): Protocol exception handling enabled — MCAN enters integrating state
     *                          on protocol exception.
     *         TRUE : Protocol exception handling disabled — MCAN transmits an error frame on protocol exception. */
    boolean                     ProtocolExceptionHandlingDisable;
    /** \brief Wakeup Request Enable (MCANSS_CTRL.WAKEUPREQEN).
     *         FALSE (default) : Wakeup request disabled.
     *         TRUE : MCAN generates a wakeup request when the RX pin is dominant
     *                          (logical 0) during clock-stop mode. */
    boolean                     WakeupRequestEnable;
    /** \brief Auto-Wakeup Enable (MCANSS_CTRL.AUTOWAKEUP).
     *         FALSE (default) : Auto-wakeup disabled.
     *         TRUE : After clock-stop removal, MCAN automatically clears
     *                          MCAN_CCCR.INIT to resume operation. Requires WakeupRequestEnable=TRUE. */
    boolean                     AutoWakeupEnable;
    /** \brief Message RAM Watchdog Counter preload value (MCAN_RWD.WDC, range 0x00-0xFF).
     *         The watchdog monitors the Message RAM READY signal. A value of 0 (default) disables
     *         the watchdog. When non-zero, the counter starts on each Message RAM access and fires
     *         MCAN_IR.WDI if the RAM does not respond before the counter reaches zero. */
    uint8                       WatchdogCounterPreload;
} Mcan_Hal_InitParamsType;

/**
 * @brief CAN nominal bit timing parameters
 *
 * Configures the arbitration phase bit timing (MCAN_NBTP register).
 * Used for both Classic CAN and the arbitration phase of CAN FD.
 */
typedef struct
{
    /** \brief Nominal Bit Rate Prescaler (NBRP: 0-511; hardware adds 1) */
    uint16 Prescaler;
    /** \brief Nominal Time Segment Before Sample Point (NTSEG1: 1-255; hardware adds 1,
     *         sum of Prop_Seg + Phase_Seg1) */
    uint16 TimeSegment1;
    /** \brief Nominal Time Segment After Sample Point (NTSEG2: 1-127; hardware adds 1,
     *         Phase_Seg2) */
    uint8  TimeSegment2;
    /** \brief Nominal (Re)Synchronization Jump Width (NSJW: 0-127; hardware adds 1) */
    uint8  SyncJumpWidth;
} Mcan_Hal_NominalPhaseTimingType;

/**
 * @brief CAN data phase bit timing parameters (CAN FD only)
 *
 * Configures the data phase bit timing (MCAN_DBTP register).
 * Only relevant when CAN FD operation is enabled (MCAN_CCCR.FDOE=1).
 * Includes Transmitter Delay Compensation (TDC) configuration since TDC
 * is tightly coupled to the data phase bit timing (MCAN_DBTP.TDC and MCAN_TDCR).
 */
typedef struct
{
    /** \brief Data Bit Rate Prescaler (DBRP: 0-31; hardware adds 1) */
    uint8   Prescaler;
    /** \brief Data Time Segment Before Sample Point (DTSEG1: 0-31; hardware adds 1,
     *         sum of Prop_Seg + Phase_Seg1) */
    uint8   TimeSegment1;
    /** \brief Data Time Segment After Sample Point (DTSEG2: 0-15; hardware adds 1,
     *         Phase_Seg2) */
    uint8   TimeSegment2;
    /** \brief Data Resynchronization Jump Width (DSJW: 0-15; hardware adds 1) */
    uint8   SyncJumpWidth;
    /** \brief TDC Offset — Secondary Sampling Point offset (MCAN_TDCR.TDCO), range [0-127] mtq.
     *         Used to adjust the SSP position inside the received bit.
     *         Recommended for data phase bit rates > 1 Mbps. */
    uint8   TdcOffset;
    /** \brief TDC Filter Window Length (MCAN_TDCR.TDCF), range [0-127] mtq.
     *         Defines minimum SSP position to filter dominant glitches. Set to 0 to disable. */
    uint8   TdcFilterWindowLength;
    /** \brief Enable Transmitter Delay Compensation (MCAN_DBTP.TDC).
     *         FALSE (default): TDC disabled
     *         TRUE : TDC enabled
     *         (SSP = measured delay + 0 offset). */
    boolean TdcEnable;
} Mcan_Hal_DataPhaseTimingType;

/** \brief CAN bit rate parameters */
typedef struct
{
    /** \brief Nominal Bit Timing for Arbitration Phase (MCAN_NBTP) */
    Mcan_Hal_NominalPhaseTimingType NominalTiming;
    /** \brief Data Phase Bit Timing for CAN FD (MCAN_DBTP, optional for Classic CAN).
     *         Also contains TDC configuration (MCAN_DBTP.TDC and MCAN_TDCR). */
    Mcan_Hal_DataPhaseTimingType    DataTiming;
} Mcan_Hal_BaudParamsType;

/**
 * @brief CAN Message RAM Layout Type
 *
 * Holds the configured start addresses of all Message RAM sections as read back
 * from the hardware registers. Populated by Mcan_Hal_GetMsgRamLayout().
 * A field is 0 when the corresponding section was not configured.
 */
typedef struct
{
    /** \brief Standard ID Filter List Start Address (MCAN_SIDFC.FLSSA) */
    uint32 StdFilterListAddr;
    /** \brief Extended ID Filter List Start Address (MCAN_XIDFC.FLESA) */
    uint32 ExtFilterListAddr;
    /** \brief TX Buffer Start Address (MCAN_TXBC.TBSA) */
    uint32 TxBufferAddr;
    /** \brief TX Event FIFO Start Address (MCAN_TXEFC.EFSA) */
    uint32 TxEventFifoAddr;
    /** \brief RX FIFO 0 Start Address (MCAN_RXF0C.F0SA) */
    uint32 RxFifo0Addr;
    /** \brief RX FIFO 1 Start Address (MCAN_RXF1C.F1SA) */
    uint32 RxFifo1Addr;
    /** \brief RX Buffer Start Address (MCAN_RXBC.RBSA) */
    uint32 RxBufferAddr;
} Mcan_Hal_MsgRamLayoutType;

/**
 * @brief CAN Protocol Status Type
 *
 * Raw MCAN_PSR register value. The caller can inspect individual fields using
 * the MCAN_PSR_* bit-field masks defined in hw_mcan.h. This avoids the overhead
 * of unpacking every field when only a subset is needed.
 *
 * Key fields in MCAN_PSR:
 * - LEC  [2:0]  : Last Error Code (see Mcan_Hal_ProtocolErrorType)
 * - ACT  [4:3]  : Activity state (see Mcan_Hal_ActivityStateType)
 * - EP   [5]    : Error Passive flag
 * - EW   [6]    : Warning Status flag
 * - BO   [7]    : Bus Off flag
 * - DLEC [10:8] : Data phase Last Error Code
 * - RESI [11]   : ESI flag of last received FD message
 * - RBRS [12]   : BRS flag of last received FD message
 * - RFDF [13]   : Received an FD message flag
 * - PXE  [14]   : Protocol Exception Event flag
 * - TDCV [22:16]: Transmitter Delay Compensation Value (0-127 mtq)
 */
typedef uint32 Mcan_Hal_ProtocolStatusType;

/**
 * @brief CAN Error Counter Status Type
 *
 * Error counter status containing TX/RX error counts and error passive status.
 */
typedef struct
{
    /** \brief Transmit error counter (0-255, MCAN_ECR.TEC) */
    uint8   TransmitErrorCounter;
    /** \brief Receive error counter (0-127, MCAN_ECR.REC) */
    uint8   ReceiveErrorCounter;
    /** \brief Receive error passive status - TRUE if REC >= 128 (MCAN_ECR.RP) */
    boolean ReceiveErrorPassive;
    /** \brief CAN Error Logging counter (0-255, MCAN_ECR.CEL); cleared on read */
    uint8   ErrorLoggingCounter;
} Mcan_Hal_ErrorCounterStatusType;

/**
 * @brief CAN RX FIFO Status Type
 *
 * Provides status information about an RX FIFO, including fill level,
 * get/put indices, and error flags.
 */
typedef struct
{
    /** \brief RX FIFO Fill Level - number of elements in FIFO (FnFL) */
    uint8   FillLevel;
    /** \brief RX FIFO Get Index - read pointer (FnGI) */
    uint8   GetIndex;
    /** \brief RX FIFO Put Index - write pointer (FnPI) */
    uint8   PutIndex;
    /** \brief RX FIFO Full flag - TRUE if FIFO is full (FnF) */
    boolean FifoFull;
    /** \brief RX FIFO Message Lost flag - TRUE if message was lost (RFnL) */
    boolean MessageLost;
} Mcan_Hal_RxFifoStatusType;

/**
 * @brief CAN TX FIFO Status Type
 *
 * Provides status information about the TX FIFO, including free level,
 * get/put indices, and full flag.
 */
typedef struct
{
    /** \brief TX FIFO Free Level - number of free slots in FIFO (TFFL) */
    uint8   FreeLvl;
    /** \brief TX FIFO Get Index - read pointer (TFGI) */
    uint8   GetIndex;
    /** \brief TX FIFO Put Index - write pointer (TFQP) */
    uint8   PutIndex;
    /** \brief TX FIFO Full flag - TRUE if FIFO is full (TFQF) */
    boolean FifoFull;
} Mcan_Hal_TxFifoStatusType;

/**
 * @brief CAN Transmit Event FIFO Status Type
 *
 * Provides status information about the Tx Event FIFO, including fill level,
 * get/put indices, and error flags.
 */
typedef struct
{
    /** \brief Event FIFO Fill Level - number of elements in FIFO (EFFL) */
    uint8   FillLevel;
    /** \brief Event FIFO Get Index - read pointer (EFGI) */
    uint8   GetIndex;
    /** \brief Event FIFO Put Index - write pointer (EFPI) */
    uint8   PutIndex;
    /** \brief Event FIFO Full flag - TRUE if FIFO is full (EFF) */
    boolean FifoFull;
    /** \brief Event FIFO Element Lost flag - TRUE if element was lost (TEFL) */
    boolean ElementLost;
} Mcan_Hal_TxEventFifoStatusType;

/**
 * @brief CAN Transmit Event FIFO Element Type
 *
 * Represents a single element read from the Tx Event FIFO, containing information
 * about a transmitted message including timestamp, DLC, format, and event type.
 * Maps to the E0/E1 words of the Tx Event FIFO element
 */
typedef struct
{
    /** \brief Message Identifier (ID[28:0]; standard ID stored in [28:18]) */
    uint32  MessageId;
    /** \brief Extended Identifier flag - FALSE for standard (11-bit), TRUE for extended (29-bit) */
    boolean UseExtendedID;
    /** \brief Remote Transmission Request flag */
    boolean RTR;
    /** \brief Error State Indicator - TRUE if transmitting node was error passive */
    boolean ESI;
    /** \brief Transmit Timestamp (TXTS[15:0]) */
    uint16  Timestamp;
    /** \brief Data Length Code - 0-8 for Classic CAN, 0-15 for CAN FD */
    uint8   DataLengthCode;
    /** \brief Bit Rate Switching - TRUE if frame was transmitted with BRS */
    boolean BitRateSwitching;
    /** \brief CAN FD Frame - TRUE if frame was in CAN FD format */
    boolean CanFdFormat;
    /** \brief Event Type (ET[1:0]): 0=Reserved, 1=Tx Event, 2=Tx in spite of cancellation, 3=Reserved */
    uint8   EventType;
    /** \brief Message Marker [7:0] - application-specific marker copied from original TX buffer */
    uint8   MessageMarker;
} Mcan_Hal_TxEventFifoElementType;

/** \brief CAN HW instance structure. Should not be modified by application directly */
typedef struct Mcan_Hal_InstanceType_s
{
    /** \brief Pointer to CAN HW registers - MCAN base address */
    void                               *HwRegsPtr;
    /** \brief Pointer to user arguments, returned back to user when any CAN callback is called */
    void                               *UserArgsPtr;
    /** \brief Current state of CAN HAL */
    Mcan_Hal_StateType                  CurrentState;
    /** \brief Maximum message format supported by this instance (Classic or FD) */
    Mcan_Hal_MsgFormatType              MaxMsgFormat;
    /** \brief TX processing mode; mirrors Mcan_Hal_InitParamsType::TxProcessingMode set during Mcan_Hal_Init */
    Mcan_Hal_ProcessingModeType         TxProcessingMode;
    /** \brief RX FIFO processing mode; mirrors Mcan_Hal_InitParamsType::RxProcessingMode set during Mcan_Hal_Init */
    Mcan_Hal_ProcessingModeType         RxProcessingMode;
    /** \brief Error processing mode; mirrors Mcan_Hal_InitParamsType::ErrorProcessingMode set during Mcan_Hal_Init */
    Mcan_Hal_ProcessingModeType         ErrorProcessingMode;
    /** \brief RX Indication callback - called on FIFO 0/1 new message */
    Mcan_Hal_RxIndicationCallbackType   RxIndicationCb;
    /** \brief Dedicated RX buffer callback - called on MCAN_IR.DRX with NDAT1/NDAT2 bitmasks */
    Mcan_Hal_RxDedicatedBufCallbackType RxDedicatedBufCb;
    /** \brief TX Confirmation callback - called on successful message transmission */
    Mcan_Hal_TxConfirmationCallbackType TxConfirmationCb;
    /** \brief Error/status callback - called when error/status interrupt sources fire */
    Mcan_Hal_ErrorCallbackType          ErrorCb;
    /** \brief TX interrupt enable mask (MCAN_IR bits) */
    uint32                              TxIntrMask;
    /** \brief RX interrupt enable mask (MCAN_IR bits) */
    uint32                              RxIntrMask;
    /** \brief Error interrupt enable mask (MCAN_IR bits) */
    uint32                              ErrorIntrMask;
    /** \brief Number of dedicated TX buffers allocated in message RAM (mirrors TxConfig.TxBufNum) */
    uint8                               TxBufNum;
    /** \brief TX FIFO/Queue size allocated in message RAM (mirrors TxConfig.TxFifoSize). */
    uint8                               TxFifoSize;
    /** \brief Number of Standard ID filter slots allocated in message RAM (mirrors RxConfig.StdFilterCount) */
    uint8                               StdFilterCount;
    /** \brief Number of Extended ID filter slots allocated in message RAM (mirrors RxConfig.ExtFilterCount) */
    uint8                               ExtFilterCount;

} Mcan_Hal_InstanceType;

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

/**
 * \brief Initializes the CAN module with Default Parameters
 *
 * \param[out] paramsPtr Pointer to CAN HW initialization parameters
 *
 * \return \ref MCAN_HAL_ERROR_NONE on success, otherwise error code \ref Mcan_Hal_ErrorType
 */
sint32 Mcan_Hal_InitParamsSetDefault(Mcan_Hal_InitParamsType *paramsPtr);

/**
 * \brief Initialize a CAN HW instance
 *
 * Initializes the CAN hardware instance with the provided configuration parameters.
 * Sets up the basic instance structure, registers, and state.
 *
 * \param[inout] instancePtr Pointer to CAN HW instance
 * \param[in]    paramsPtr   Pointer to CAN HW initialization parameters
 *
 * \return \ref MCAN_HAL_ERROR_NONE on success, otherwise error code \ref Mcan_Hal_ErrorType
 *         \ref MCAN_HAL_ERROR_INVALID_INSTANCE if instancePtr is NULL
 *         \ref MCAN_HAL_ERROR_INVALID_PARAM_POINTER if paramsPtr is NULL
 *         \ref MCAN_HAL_ERROR_INVALID_STATE if instancePtr is not in UNCONFIGURED state
 */
sint32 Mcan_Hal_Init(Mcan_Hal_InstanceType *instancePtr, const Mcan_Hal_InitParamsType *paramsPtr);

/**
 * \brief De-initialize a CAN HW instance
 *
 * Disable the HW and any enabled interrupts at the CAN HW.
 * Resets the instance state to UNCONFIGURED.
 *
 * \param[in] instancePtr Pointer to CAN HW instance
 *
 * \return \ref MCAN_HAL_ERROR_NONE on success, otherwise error code \ref Mcan_Hal_ErrorType
 *         \ref MCAN_HAL_ERROR_INVALID_INSTANCE if instancePtr is NULL
 */
sint32 Mcan_Hal_DeInit(Mcan_Hal_InstanceType *instancePtr);

/**
 * \brief Set CAN bit rate parameters
 *
 * Configures the CAN bit rate using the provided parameters.
 * Must be called while controller is in SW_INIT mode (after Mcan_Hal_Init(), before Mcan_Hal_Start()).
 *
 * \pre CAN communication must be stopped (controller in SW_INIT mode, MCAN_CCCR.INIT=1 and CCE=1)
 *
 * \param[in] instancePtr  Pointer to CAN HW instance
 * \param[in] bitparamsPtr Pointer to CAN bit rate parameters
 *
 * \return \ref MCAN_HAL_ERROR_NONE on success, otherwise error code \ref Mcan_Hal_ErrorType
 *         \ref MCAN_HAL_ERROR_INVALID_INSTANCE if instancePtr is NULL
 *         \ref MCAN_HAL_ERROR_INVALID_PARAM_POINTER if bitparamsPtr is NULL
 */
sint32 Mcan_Hal_SetBaudrate(Mcan_Hal_InstanceType *instancePtr, const Mcan_Hal_BaudParamsType *bitparamsPtr);

/**
 * \brief Get the configured Message RAM layout
 *
 * Reads the hardware address registers for all Message RAM sections
 * (Standard/Extended filter lists, TX buffers, TX Event FIFO, RX FIFO 0/1, RX buffers)
 * and returns them in a single Mcan_Hal_MsgRamLayoutType structure.
 * A field is 0 when the corresponding section was not configured.
 *
 * \pre Mcan_Hal_Init() must have been called successfully.
 *
 * \param[in]  instancePtr Pointer to CAN HW instance
 * \param[out] layoutPtr   Pointer to structure to receive all section start addresses
 *
 * \return \ref MCAN_HAL_ERROR_NONE on success, otherwise error code \ref Mcan_Hal_ErrorType
 *         \ref MCAN_HAL_ERROR_INVALID_INSTANCE if instancePtr is NULL
 *         \ref MCAN_HAL_ERROR_INVALID_PARAM_POINTER if layoutPtr is NULL
 */
sint32 Mcan_Hal_GetMsgRamLayout(const Mcan_Hal_InstanceType *instancePtr, Mcan_Hal_MsgRamLayoutType *layoutPtr);

/**
 * \brief Start CAN protocol operation
 *
 * Transitions the CAN controller from SW_INIT mode to Normal operational mode by clearing
 * MCAN_CCCR.INIT. After this call, the controller is actively monitoring the CAN bus and
 * can transmit/receive messages. Instance state transitions to START.
 *
 * \pre Controller must be in STOP state (after \ref Mcan_Hal_SetBaudrate())
 *
 * \param[in] instancePtr Pointer to CAN HW instance
 *
 * \return \ref MCAN_HAL_ERROR_NONE on success, otherwise error code \ref Mcan_Hal_ErrorType
 *         \ref MCAN_HAL_ERROR_INVALID_INSTANCE if instancePtr is NULL
 *         \ref MCAN_HAL_ERROR_INVALID_STATE if controller is not in STOP state
 */
sint32 Mcan_Hal_Start(Mcan_Hal_InstanceType *instancePtr);

/**
 * \brief Stop CAN protocol operation (immediate)
 *
 * Sets MCAN_CCCR.INIT=1 directly to enter SW_INIT mode. Any frame currently being
 * transmitted is aborted immediately. Instance state transitions to STOP.
 *
 * \note This is an **immediate stop**
 *       For a graceful stop (finish current frame before stopping), use the
 *       clock-stop request mechanism:
 *       1. Set MCAN_CCCR.CSR=1 (via DL_MCAN directly
 *       2. Poll Mcan_Hal_GetStopStatus() until it returns TRUE
 *          (hardware sets MCAN_CCCR.INIT=1 and MCAN_CCCR.CSA=1 when done)
 *       3. Call Mcan_Hal_Stop() to update the HAL state to STOP
 *
 * \param[in] instancePtr Pointer to CAN HW instance
 *
 * \return \ref MCAN_HAL_ERROR_NONE on success, otherwise error code \ref Mcan_Hal_ErrorType
 *         \ref MCAN_HAL_ERROR_INVALID_INSTANCE if instancePtr is NULL
 *         \ref MCAN_HAL_ERROR_INVALID_STATE if controller is in UNCONFIGURED state
 */
sint32 Mcan_Hal_Stop(Mcan_Hal_InstanceType *instancePtr);

/**
 * \brief Check whether the CAN controller has stopped
 *
 * Reads MCAN_CCCR.INIT to determine if the controller is in SW_INIT mode (stopped).
 * Returns TRUE when MCAN_CCCR.INIT=1, FALSE when MCAN_CCCR.INIT=0 (normal operation).
 *
 * Use this after requesting a graceful stop (MCAN_CCCR.CSR=1) to poll until the
 * hardware has finished pending transmissions and entered SW_INIT mode. After this
 * returns TRUE, call Mcan_Hal_Stop() to update the HAL state.
 *
 * \param[in]  instancePtr Pointer to CAN HW instance
 * \param[out] isStopPtr   Pointer to boolean; set to TRUE when MCAN_CCCR.INIT=1 (stopped),
 *                         FALSE when MCAN_CCCR.INIT=0 (running)
 *
 * \return \ref MCAN_HAL_ERROR_NONE on success, otherwise error code \ref Mcan_Hal_ErrorType
 *         \ref MCAN_HAL_ERROR_INVALID_INSTANCE if instancePtr is NULL
 *         \ref MCAN_HAL_ERROR_INVALID_PARAM_POINTER if isStopPtr is NULL
 *         \ref MCAN_HAL_ERROR_INVALID_STATE if controller is in UNCONFIGURED state
 */
sint32 Mcan_Hal_GetStopStatus(const Mcan_Hal_InstanceType *instancePtr, boolean *isStopPtr);

/**
 * \brief Protocol-level reset of the CAN controller
 *
 * Performs a CAN protocol reset by toggling MCAN_CCCR.INIT (SW_INIT → Normal).
 * This resets the CAN protocol state machine and error counters, and causes the
 * controller to re-synchronize to the bus after detecting 11 consecutive recessive bits.
 *
 * \note This is a **protocol-only reset**. It does NOT clear filter lists, message RAM
 *       configuration, TX/RX FIFO/buffer layouts, or interrupt settings. To perform a
 *       full peripheral reset (clearing all configuration), call Mcan_Hal_DeInit()
 *       followed by Mcan_Hal_Init().
 *
 * \param[in] instancePtr Pointer to CAN HW instance
 *
 * \return \ref MCAN_HAL_ERROR_NONE on success, otherwise error code \ref Mcan_Hal_ErrorType
 *         \ref MCAN_HAL_ERROR_INVALID_INSTANCE if instancePtr is NULL
 *         \ref MCAN_HAL_ERROR_INVALID_STATE if controller is not in INITIALIZED or STOP state
 */
sint32 Mcan_Hal_Reset(const Mcan_Hal_InstanceType *instancePtr);

/**
 * \brief Configure CAN loopback mode
 *
 * Configures the MCAN controller loopback mode. When \ref MCAN_HAL_LOOPBACK_INTERNAL is
 * selected, MCAN_CCCR.TEST=1, MCAN_TEST.LBCK=1, and MCAN_CCCR.MON=1 are set — every
 * transmitted frame is received by this node without appearing on the external CAN bus.
 * When \ref MCAN_HAL_LOOPBACK_EXTERNAL is selected, MCAN_CCCR.TEST=1 and MCAN_TEST.LBCK=1
 * are set — transmitted frames appear on the bus and are also received by this node.
 * When \ref MCAN_HAL_LOOPBACK_NONE is selected, all loopback and test bits are cleared.
 *
 * \pre CAN controller must not be in \ref MCAN_HAL_STATE_START (must be stopped or initialized)
 *
 * \param[in] instancePtr Pointer to CAN HW instance
 * \param[in] mode        Loopback mode: \ref MCAN_HAL_LOOPBACK_NONE,
 *                        \ref MCAN_HAL_LOOPBACK_INTERNAL, or \ref MCAN_HAL_LOOPBACK_EXTERNAL
 *
 * \return \ref MCAN_HAL_ERROR_NONE on success, otherwise error code \ref Mcan_Hal_ErrorType
 *         \ref MCAN_HAL_ERROR_INVALID_INSTANCE if instancePtr is NULL
 *         \ref MCAN_HAL_ERROR_INVALID_STATE if controller is in \ref MCAN_HAL_STATE_START
 */
sint32 Mcan_Hal_ConfigureLoopbackMode(const Mcan_Hal_InstanceType *instancePtr, Mcan_Hal_LoopbackModeType mode);

/**
 * \brief Get CAN protocol controller status
 *
 * Reads the MCAN_PSR register and returns a bitmask of active
 * \ref MCAN_HAL_PROTOCOL_CONTROLLER_STATUS flags. Multiple flags may be set
 * simultaneously; test individual bits with the
 * MCAN_HAL_PROTOCOL_CONTROLLER_STATUS_* macros.
 *
 * \param[in]  instancePtr                  Pointer to CAN HW instance
 * \param[out] protocolControllerStatusPtr  Pointer to store the bitmask of active
 *                                          MCAN_HAL_PROTOCOL_CONTROLLER_STATUS flags
 *
 * \return \ref MCAN_HAL_ERROR_NONE on success, otherwise error code \ref Mcan_Hal_ErrorType
 *         \ref MCAN_HAL_ERROR_INVALID_INSTANCE if instancePtr is NULL
 *         \ref MCAN_HAL_ERROR_INVALID_PARAM_POINTER if protocolControllerStatusPtr is NULL
 */
sint32 Mcan_Hal_GetProtocolControllerStatus(const Mcan_Hal_InstanceType *instancePtr,
                                            uint32                      *protocolControllerStatusPtr);

/**
 * \brief Get CAN error counter status
 *
 * Retrieves the transmit and receive error counters along with error passive status
 * from MCAN_ECR register.
 *
 * \param[in]  instancePtr Pointer to CAN HW instance
 * \param[out] counterPtr  Pointer to store error counter status information
 *
 * \return \ref MCAN_HAL_ERROR_NONE on success, otherwise error code \ref Mcan_Hal_ErrorType
 *         \ref MCAN_HAL_ERROR_INVALID_INSTANCE if instancePtr is NULL
 *         \ref MCAN_HAL_ERROR_INVALID_PARAM_POINTER if counterPtr is NULL
 */
sint32 Mcan_Hal_GetErrorCounterStatus(Mcan_Hal_InstanceType *instancePtr, Mcan_Hal_ErrorCounterStatusType *counterPtr);

/**
 * \brief Get High Priority Message status
 *
 * Reads the MCAN_HPMS register which is updated whenever a filter element configured
 * with SFEC/EFEC = 100, 101, or 110 (High Priority Message actions) matches a received frame.
 *
 * \param[in]  instancePtr Pointer to CAN HW instance
 * \param[out] statusPtr   Pointer to store high priority message status
 *
 * \return \ref MCAN_HAL_ERROR_NONE on success, otherwise error code \ref Mcan_Hal_ErrorType
 *         \ref MCAN_HAL_ERROR_INVALID_INSTANCE if instancePtr is NULL
 *         \ref MCAN_HAL_ERROR_INVALID_PARAM_POINTER if statusPtr is NULL
 */
sint32 Mcan_Hal_GetHighPriorityMsgStatus(const Mcan_Hal_InstanceType        *instancePtr,
                                         Mcan_Hal_HighPriorityMsgStatusType *statusPtr);

/**
 * \brief Initializes the CAN Message Parameters with Default Values
 *
 * Sets all fields of the Mcan_Hal_MessageParamsType structure to their default values.
 * This function should be called before configuring specific message parameters.
 *
 * \param[out] msgParamsPtr Pointer to CAN message parameters
 *
 * \return \ref MCAN_HAL_ERROR_NONE on success, otherwise error code \ref Mcan_Hal_ErrorType
 *         \ref MCAN_HAL_ERROR_INVALID_PARAM_POINTER if msgParamsPtr is NULL
 */
sint32 Mcan_Hal_MessageParamsSetDefault(Mcan_Hal_MessageParamsType *msgParamsPtr);

/**
 * \brief Transmit a CAN message
 *
 * Queues a CAN message for transmission via the specified TX buffer type (FIFO, Queue, or Dedicated buffer).
 *
 * \pre Controller must be in START state (after Mcan_Hal_Start())
 * \pre For Classic CAN: DataLenBytes must be 0-8; for CAN FD: 0-64
 * \pre For standard ID: MessageID must be 0-0x7FF; for extended: 0-0x1FFFFFFF
 * \pre DataBufferPtr must point to a buffer of at least DataLenBytes bytes
 *
 * \param[in] instancePtr      Pointer to CAN HW instance
 * \param[in] msgParamsPtr     Pointer to message parameters (ID, format, flags)
 * \param[in] transferParamsPtr Pointer to transfer parameters (data buffer and length)
 *
 * \return \ref MCAN_HAL_ERROR_NONE : Message queued successfully
 * \return \ref MCAN_HAL_ERROR_INVALID_INSTANCE : instancePtr is NULL
 * \return \ref MCAN_HAL_ERROR_INVALID_PARAMS : Invalid message length, ID range, or buffer index
 * \return \ref MCAN_HAL_ERROR_INVALID_STATE : Controller not in START state
 * \return \ref MCAN_HAL_ERROR_HW_BUSY : TX FIFO/Queue full
 */
sint32 Mcan_Hal_Tx(Mcan_Hal_InstanceType *instancePtr, const Mcan_Hal_MessageParamsType *msgParamsPtr,
                   const Mcan_Hal_TransferParamsType *transferParamsPtr);

/**
 * \brief Cancel a pending TX buffer transmission
 *
 * Requests cancellation of a pending transmission from a dedicated TX buffer or TX Queue buffer
 * by setting the corresponding bit in MCAN_TXBCR. Cancellation is not intended for TX FIFO.
 * Successful cancellation is signaled by MCAN_TXBCF and interrupt MCAN_IR.TCF.
 *
 * \param[in] instancePtr  Pointer to CAN HW instance
 * \param[in] bufferIndex  TX buffer index to cancel (0 to TxBufNum+TxFifoSize-1, must not be a TX FIFO slot
 *
 * \return \ref MCAN_HAL_ERROR_NONE on success, otherwise error code \ref Mcan_Hal_ErrorType
 *         \ref MCAN_HAL_ERROR_INVALID_INSTANCE if instancePtr is NULL
 *         \ref MCAN_HAL_ERROR_INVALID_PARAMS if bufferIndex >= MCAN_HAL_TX_BUFFER_MAX or
 *              bufferIndex refers to a TX FIFO slot (not a dedicated buffer or queue buffer)
 */
sint32 Mcan_Hal_CancelTxBuffer(Mcan_Hal_InstanceType *instancePtr, uint8 bufferIndex);

/**
 * \brief Get TX FIFO Status
 *
 * Retrieves status information about the TX FIFO including free level,
 * read/write indices, and full flag from MCAN_TXFQS register.
 *
 * \param[in]  instancePtr Pointer to CAN HW instance
 * \param[out] statusPtr   Pointer to store TX FIFO status
 *
 * \return \ref MCAN_HAL_ERROR_NONE on success, otherwise error code \ref Mcan_Hal_ErrorType
 *         \ref MCAN_HAL_ERROR_INVALID_INSTANCE if instancePtr is NULL
 *         \ref MCAN_HAL_ERROR_INVALID_PARAM_POINTER if statusPtr is NULL
 */
sint32 Mcan_Hal_GetTxFifoStatus(Mcan_Hal_InstanceType *instancePtr, Mcan_Hal_TxFifoStatusType *statusPtr);

/**
 * \brief Get TX buffer transmission status bitmask (MCAN_TXBTO)
 *
 * Reads the MCAN_TXBTO (Tx Buffer Transmission Occurred) register and returns the
 * bitmask in \p txBtoMaskPtr. Each bit N corresponds to TX buffer N (0-31):
 * - Bit N = 1: buffer N has successfully transmitted a frame
 * - Bit N = 0: buffer N has not transmitted since the last CCE cycle
 *
 * \note MCAN_TXBTO bits are cleared when MCAN_CCCR.CCE is set (configuration mode).
 *       For TX FIFO operation, use Mcan_Hal_TxEventFifoDequeue() with MessageMarker
 *       instead, since FIFO buffers are reused and the buffer index is not meaningful.
 *
 * \param[in]  instancePtr  Pointer to CAN HW instance
 * \param[out] txBtoMaskPtr Pointer to receive the MCAN_TXBTO bitmask (bits 0-31,
 *                          one bit per TX buffer). Must not be NULL.
 *
 * \return \ref MCAN_HAL_ERROR_NONE on success, otherwise error code \ref Mcan_Hal_ErrorType
 *         \ref MCAN_HAL_ERROR_INVALID_INSTANCE if instancePtr is NULL
 *         \ref MCAN_HAL_ERROR_INVALID_PARAM_POINTER if txBtoMaskPtr is NULL
 */
sint32 Mcan_Hal_GetTxBufTransmissionStatus(const Mcan_Hal_InstanceType *instancePtr, uint32 *txBtoMaskPtr);

/**
 * \brief Check TX Confirmation status (polling mode)
 *
 * Checks the TX Event FIFO new entry flag (MCAN_IR.TEFN) to determine whether
 * the controller has successfully transmitted a frame. Returns MCAN_HAL_FIFO_EMPTY
 * when no transmission has completed yet.
 * Use Mcan_Hal_TxEventFifoDequeue() to retrieve the TX event details after this returns MCAN_HAL_ERROR_NONE.
 *
 * \note For dedicated TX buffer status without the TX Event FIFO, use
 *       Mcan_Hal_GetTxBufTransmissionStatus() to read MCAN_TXBTO directly.
 *
 * \param[in]  instancePtr          Pointer to CAN HW instance
 * \param[out] isTransferCompletePtr Pointer to store transfer completion status
 *                                   (TRUE if transfer completed, FALSE otherwise)
 *
 * \return \ref MCAN_HAL_ERROR_NONE if a TX confirmation is available
 * \return \ref MCAN_HAL_FIFO_EMPTY if no transmission has completed yet
 * \return \ref MCAN_HAL_ERROR_INVALID_INSTANCE if instancePtr is NULL
 * \return \ref MCAN_HAL_ERROR_INVALID_PARAM_POINTER if isTransferCompletePtr is NULL
 */
sint32 Mcan_Hal_CheckTxConfirmationPoll(const Mcan_Hal_InstanceType *instancePtr, boolean *isTransferCompletePtr);

/**
 * \brief Dequeue one TX event element and invoke the TX confirmation callback
 *
 * Reads the next element from the TX Event FIFO, advances the get index (MCAN_TXEFA),
 * and invokes the TX confirmation callback registered during Mcan_Hal_Init() when
 * the TEFN flag is set.
 *
 * \param[in]  instancePtr      Pointer to CAN HW instance
 * \param[out] txEventElemPtr   Pointer to structure to receive the TX event element fields
 *
 * \return \ref MCAN_HAL_ERROR_NONE on success, otherwise error code \ref Mcan_Hal_ErrorType
 *         \ref MCAN_HAL_ERROR_INVALID_INSTANCE if instancePtr is NULL
 *         \ref MCAN_HAL_ERROR_INVALID_PARAM_POINTER if txEventElemPtr is NULL
 *         \ref MCAN_HAL_FIFO_EMPTY if TX Event FIFO is empty
 */
sint32 Mcan_Hal_TxEventFifoDequeue(Mcan_Hal_InstanceType *instancePtr, Mcan_Hal_TxEventFifoElementType *txEventElemPtr);

/**
 * \brief Check RX FIFOs for pending received frames and invoke the RX indication callback
 *
 * Reads MCAN_IR.RF0N and MCAN_IR.RF1N. For each active FIFO (FIFO 0 checked before
 * FIFO 1), clears the interrupt flag and invokes the registered RxIndicationCb with
 * the corresponding \ref MCAN_HAL_RX_FIFO_0 or \ref MCAN_HAL_RX_FIFO_1 source.
 * The callback must call Mcan_Hal_RxFifoDequeue() to read the frame.
 * Returns \ref MCAN_HAL_FIFO_EMPTY immediately if neither FIFO has data.
 *
 * \param[in] instancePtr Pointer to CAN HW instance
 *
 * \return \ref MCAN_HAL_ERROR_NONE if at least one RX FIFO had a received frame
 * \return \ref MCAN_HAL_FIFO_EMPTY if no RX FIFO has pending data
 * \return \ref MCAN_HAL_ERROR_INVALID_INSTANCE if instancePtr is NULL
 */
sint32 Mcan_Hal_RxFifoPoll(Mcan_Hal_InstanceType *instancePtr);

/**
 * \brief Dequeue one RX frame from the specified RX FIFO
 *
 * Reads one frame from the specified RX FIFO into msgParamsPtr and transferParamsPtr,
 * and advances the FIFO get index (MCAN_RXFnA).
 *
 * \note Only \ref MCAN_HAL_RX_FIFO_0 and \ref MCAN_HAL_RX_FIFO_1 are valid for rxFifo.
 *       For dedicated RX buffers, use Mcan_Hal_RxDedicatedBufDequeue() instead.
 *
 * \param[in]    instancePtr       Pointer to CAN HW instance
 * \param[in]    rxFifo            RX FIFO to dequeue from (\ref MCAN_HAL_RX_FIFO_0 or
 *                                 \ref MCAN_HAL_RX_FIFO_1)
 * \param[inout] msgParamsPtr      Pointer to message parameters; populated with received
 *                                 frame header fields on return
 * \param[inout] transferParamsPtr Pointer to transfer parameters; DataBufferPtr must point
 *                                 to a buffer large enough to hold the received payload
 *                                 (up to MCAN_HAL_MSG_LEN_MAX_FD_BYTES)
 *
 * \return \ref MCAN_HAL_ERROR_NONE on success, otherwise error code \ref Mcan_Hal_ErrorType
 *         \ref MCAN_HAL_ERROR_INVALID_INSTANCE if instancePtr is NULL
 *         \ref MCAN_HAL_ERROR_INVALID_PARAM_POINTER if msgParamsPtr or transferParamsPtr is NULL
 *         \ref MCAN_HAL_FIFO_EMPTY if the specified RX FIFO is empty
 */
sint32 Mcan_Hal_RxFifoDequeue(Mcan_Hal_InstanceType *instancePtr, Mcan_Hal_RxFifoType rxFifo,
                              Mcan_Hal_MessageParamsType *msgParamsPtr, Mcan_Hal_TransferParamsType *transferParamsPtr);

/**
 * \brief Find the next dedicated RX buffer with new data
 *
 * Scans MCAN_NDAT1 (buffers 0-31) then MCAN_NDAT2 (buffers 32-63) and returns the
 * lowest-indexed buffer with its new-data flag set. Call this from within the
 * Mcan_Hal_RxDedicatedBufCallbackType to find which buffer indices have new data,
 * then call Mcan_Hal_RxDedicatedBufDequeue() for each set bit. Call in a loop until
 * \ref MCAN_HAL_FIFO_EMPTY when using polling mode.
 *
 * \note The buffer index returned corresponds to the RxBufferIndex configured in the
 *       filter element (Mcan_Hal_RxFilterElementType::RxBufferIndex) during
 *       Mcan_Hal_AddOrUpdateRxFilterElement().
 *
 * \param[in]  instancePtr    Pointer to CAN HW instance
 * \param[out] bufferIndexPtr Pointer to receive the buffer index (0 to
 *                            MCAN_HAL_RX_BUFFER_MAX-1) of the next buffer with new data.
 *                            Must not be NULL.
 *
 * \return \ref MCAN_HAL_ERROR_NONE if a dedicated RX buffer with new data was found
 * \return \ref MCAN_HAL_FIFO_EMPTY if no dedicated RX buffer has new data
 * \return \ref MCAN_HAL_ERROR_INVALID_INSTANCE if instancePtr is NULL
 * \return \ref MCAN_HAL_ERROR_INVALID_PARAM_POINTER if bufferIndexPtr is NULL
 */
sint32 Mcan_Hal_RxBufPoll(Mcan_Hal_InstanceType *instancePtr, uint8 *bufferIndexPtr);

/**
 * \brief Read a CAN message from a dedicated RX buffer and clear its NDAT flag
 *
 * Reads the received message from the specified dedicated RX buffer in the Message RAM,
 * populates msgParamsPtr and transferParamsPtr, and clears the corresponding MCAN_NDAT1/2
 * new-data flag.
 *
 * In polling mode, call after Mcan_Hal_RxBufPoll() returns a buffer index.
 * In interrupt mode, call for each set bit in the ndatLow/ndatHigh bitmasks passed to
 * Mcan_Hal_RxDedicatedBufCallbackType.
 *
 * \note The NDAT flag must be set before calling this function. If the NDAT flag is not
 *       set, the buffer may contain stale data and this function returns
 *       \ref MCAN_HAL_FIFO_EMPTY without reading.
 *
 * \param[in]    instancePtr       Pointer to CAN HW instance
 * \param[in]    bufferIndex       Dedicated RX buffer index (0 to MCAN_HAL_RX_BUFFER_MAX-1)
 * \param[out]   msgParamsPtr      Pointer to message parameters (filled with received message info)
 * \param[inout] transferParamsPtr Pointer to transfer parameters; DataBufferPtr must point to
 *                                 a buffer large enough to hold the received payload
 *
 * \return \ref MCAN_HAL_ERROR_NONE on success
 * \return \ref MCAN_HAL_ERROR_INVALID_INSTANCE if instancePtr is NULL
 * \return \ref MCAN_HAL_ERROR_INVALID_PARAM_POINTER if msgParamsPtr or transferParamsPtr is NULL
 * \return \ref MCAN_HAL_ERROR_INVALID_PARAMS if bufferIndex >= MCAN_HAL_RX_BUFFER_MAX
 * \return \ref MCAN_HAL_FIFO_EMPTY if the NDAT flag for bufferIndex is not set (no new data)
 */
sint32 Mcan_Hal_RxDedicatedBufDequeue(Mcan_Hal_InstanceType *instancePtr, uint8 bufferIndex,
                                      Mcan_Hal_MessageParamsType  *msgParamsPtr,
                                      Mcan_Hal_TransferParamsType *transferParamsPtr);

/**
 * \brief Add or update an RX filter element
 *
 * Writes an RX filter element at the index specified by filterElementPtr->FilterIndex.
 * This function both adds new filter elements and overwrites existing ones.
 * For standard ID filters: FilterIndex must be 0 to (MCAN_HAL_RX_STD_FILTER_ELEMENT_MAX - 1).
 * For extended ID filters (UseExtendedID=TRUE): FilterIndex must be 0 to (MCAN_HAL_RX_EXT_FILTER_ELEMENT_MAX - 1).
 *
 * Filter Type Configuration:
 * - RANGE (0): For standard ID: sfid2 >= ID >= sfid1; For extended: efid2 >= ID >= efid1
 * - DUAL (1): ID matches sfid1 OR sfid2 (default, commonly used)
 * - MASK (2): Classic mask filtering: (ID & mask) == (filter_id & mask)
 * - RANGE_NO_XIDAM (3): Range filter without XIDAM mask (extended only)
 *
 * \param[in] instancePtr      Pointer to CAN HW instance
 * \param[in] filterElementPtr Pointer to filter element configuration; FilterIndex selects
 *                             the slot to write (0 to StdFilterCount-1 for standard,
 *                             0 to ExtFilterCount-1 for extended)
 *
 * \return \ref MCAN_HAL_ERROR_NONE on success
 * \return \ref MCAN_HAL_ERROR_INVALID_INSTANCE if instancePtr is NULL
 * \return \ref MCAN_HAL_ERROR_INVALID_PARAM_POINTER if filterElementPtr is NULL
 * \return \ref MCAN_HAL_ERROR_INVALID_PARAMS if FilterIndex is out of range for the ID type
 */
sint32 Mcan_Hal_AddOrUpdateRxFilterElement(Mcan_Hal_InstanceType              *instancePtr,
                                           const Mcan_Hal_RxFilterElementType *filterElementPtr);

/**
 * \brief Clear RX filter element
 *
 * Clears/removes an RX filter element
 *
 * Filter elements can be cleared anytime while the IP is in operation.
 *
 * \param[in] instancePtr     Pointer to CAN HW instance
 * \param[in] filterElementPtr Pointer to filter element; only FilterIndex and UseExtendedID
 *                             are used to identify which filter slot to clear
 *
 * \return \ref MCAN_HAL_ERROR_NONE on success, otherwise error code \ref Mcan_Hal_ErrorType
 *         \ref MCAN_HAL_ERROR_INVALID_INSTANCE if instancePtr is NULL
 *         \ref MCAN_HAL_ERROR_INVALID_PARAM_POINTER if filterElementPtr is NULL
 *         \ref MCAN_HAL_ERROR_INVALID_PARAMS if FilterIndex is out of range for the filter list
 */
sint32 Mcan_Hal_ClearRxFilterElement(Mcan_Hal_InstanceType              *instancePtr,
                                     const Mcan_Hal_RxFilterElementType *filterElementPtr);

/**
 * \brief Enable CAN interrupts
 *
 * Enables MCAN interrupt sources and interrupt lines based on the processing modes
 * configured during Mcan_Hal_Init(). Called automatically by Mcan_Hal_Init().
 *
 * All interrupt sources are routed to interrupt Line 0
 *
 * \note MCAN0_INT_IRQn is connected to MCAN interrupt Line 0 only.
 *       Line 1 has no CPU IRQ connection on this device. All interrupt sources
 *       must therefore be routed to Line 0
 *
 * \param[in] instancePtr Pointer to CAN HW instance
 *
 * \return \ref MCAN_HAL_ERROR_NONE on success, otherwise error code \ref Mcan_Hal_ErrorType
 *         \ref MCAN_HAL_ERROR_INVALID_INSTANCE if instancePtr is NULL
 *         \ref MCAN_HAL_ERROR_INVALID_STATE if controller is in UNCONFIGURED state
 */
sint32 Mcan_Hal_EnableInterrupts(const Mcan_Hal_InstanceType *instancePtr);

/**
 * \brief Disable CAN interrupts
 *
 * Disables MCAN interrupt sources and interrupt lines that were enabled by
 * Mcan_Hal_EnableInterrupts(). Mirrors the enable logic exactly.
 *
 * \param[in] instancePtr Pointer to CAN HW instance
 *
 * \return \ref MCAN_HAL_ERROR_NONE on success, otherwise error code \ref Mcan_Hal_ErrorType
 *         \ref MCAN_HAL_ERROR_INVALID_INSTANCE if instancePtr is NULL
 *         \ref MCAN_HAL_ERROR_INVALID_STATE if controller is in UNCONFIGURED state
 */
sint32 Mcan_Hal_DisableInterrupts(const Mcan_Hal_InstanceType *instancePtr);

/**
 * \brief CAN Interrupt Handler
 *
 * Processes all pending MCAN interrupt sources routed to Line 0 and invokes the
 * registered callbacks: TX confirmation, RX indication, and error/status events.
 *
 * MCAN0_INT_IRQn is connected to Line 0 only. All interrupt sources
 * (TX, RX, error) are routed to Line 0 by Mcan_Hal_EnableInterrupts()
 *
 * \pre Must be called from the MCAN CPU interrupt service routine (ISR).
 * \pre Interrupts are enabled automatically by Mcan_Hal_Init() via Mcan_Hal_EnableInterrupts().
 * \pre Callbacks must be provided in Mcan_Hal_TxConfigType, Mcan_Hal_RxConfigType, and
 *      Mcan_Hal_InitParamsType before calling Mcan_Hal_Init().
 *
 * \param[in] instancePtr Pointer to CAN HW instance
 *
 * \note If callbacks are NULL, the corresponding events are silently discarded.
 */
void Mcan_Hal_InterruptHandler_Line0(Mcan_Hal_InstanceType *instancePtr);

#ifdef __cplusplus
}
#endif

#endif /* MCAN_HAL_H */

/** @} */
