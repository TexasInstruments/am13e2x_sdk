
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
 * \defgroup LIN_HAL_AM13E230X LIN HAL API
 * \ingroup HAL_AM13E230X
 *
 * For a given LIN instance, the APIs to use depends on the operation mode - controller or target that
 * is needed. Only APIs valid in a operation mode should be used by the application,
 * else behavior is undefined.
 *
 * \note All transfer APIs are non-blocking unless specified otherwise, i.e they
 * dont wait for the RX/TX operation to complete.
 *
 * Target is only supported in interrupt mode, transfer from target side is invoked
 * within \ref Lin_Hal_InterruptHandler after a header frame is received from Controller.
 * \ref Lin_Hal_TargetHeaderReceivedCallback is used to fill the transfer parameter that is
 * used during transfer.
 *
 * For Controller the below two modes are used for transfer using LIN transfer APIs
 * - Polling mode
 *   - APIs to use for data transfer \ref Lin_Hal_ControllerTransferPolling
 *   - APIs to use to continue transfer of remaining data in polling mode and check transfer status
 *     - \ref Lin_Hal_ControllerContinuePolling is called in polling mode
 *     to wait for completion of the transaction
 *   - \ref Lin_Hal_InterruptHandler MUST not be registered to CPU interrupt line
 *   - \ref Lin_Hal_TxCompleteCallback, is not called in this mode
 *
 * - Interrupt mode
 *   - APIs to use for data transfer \ref Lin_Hal_ControllerTransferInterrupt
 *   - APIs to use to check for transfer completion,
 *     - \ref Lin_Hal_TxCompleteCallback is called when the transmit completes
 *     - \ref Lin_Hal_RxCompleteCallback is called when the receive completes
 *   - \ref Lin_Hal_ErrorCallback is called in case of any error during transfer
 *   - Additional callbacks that can get called are \ref Lin_Hal_TargetHeaderReceivedCallback
 *   - \ref Lin_Hal_InterruptHandler MUST be called as part of the ISR registered to CPU interrupt line
 *   - \ref Lin_Hal_ControllerContinuePolling should NOT be used
 *
 * \note On this device, LIN uses the UART/UNICOMM peripheral. Break generation and detection,
 * protected-ID validation, checksum handling, and target header parsing are handled by the HAL
 * using edge-capture and UART interrupts. LIN bit timing uses the UART baud-rate mechanism and
 * is configured using BaudRateBps and InputClockHz. Received data is written directly to the
 * buffer provided in \ref Lin_Hal_TransferParamsType.
 *
 * @{
 */

#ifndef LIN_HAL_H
#define LIN_HAL_H

#ifdef __cplusplus
extern "C" {
#endif

#include "dl_unicommuart.h"
#include "Std_Types.h"

/* ========================================================================== */
/*                 Public Definitions and Macros                              */
/* ========================================================================== */

/** \brief Default LIN baud rate in bits per second */
#define LIN_HAL_DEFAULT_BAUD_RATE_BPS  (19200U)
/** \brief Default UART input clock frequency in Hz */
#define LIN_HAL_DEFAULT_INPUT_CLOCK_HZ (100000000U)

/**
 * \anchor Lin_Hal_ErrorType
 * \name LIN HAL module error codes
 *
 * All APIs in this module return below error codes
 *
 * @{
 */
/** \brief No error */
#define LIN_HAL_ERROR_NONE                (0)
/** \brief Invalid instance pointer */
#define LIN_HAL_ERROR_INVALID_INSTANCE    (1)
/** \brief Invalid parameters */
#define LIN_HAL_ERROR_INVALID_PARAMS      (2)
/** \brief Unsupported operation
 *
 * e.g. Target mode API called in controller mode or vice versa
 */
#define LIN_HAL_ERROR_UNSUPPORTED_FEATURE (3)
/** \brief LIN transfer fail since underlying HW was busy */
#define LIN_HAL_ERROR_HW_BUSY             (4)
/** @} */

/**
 * \anchor Lin_Hal_TransferErrorType
 * \name Bit mask of LIN transfer error bits
 *
 * When no bits are set, there is no error.
 *
 * Refer LIN HW specification for more details
 *
 * @{
 */

/** \brief Bit error during transmit or receive  */
#define LIN_HAL_TRANSFER_ERROR_BIT_ERROR               (0x01U)
/** \brief Error due to invalid checksum */
#define LIN_HAL_TRANSFER_ERROR_CHECKSUM_ERROR          (0x02U)
/** \brief Error due to timeout at controller or target */
#define LIN_HAL_TRANSFER_ERROR_TIMEOUT_ERROR           (0x04U)
/** \brief Error due to parity error during transmit or receive (only valid for target mode) */
#define LIN_HAL_TRANSFER_ERROR_PARITY_ERROR            (0x08U)
/** \brief Error due to invalid transfer params being set by user */
#define LIN_HAL_TRANSFER_ERROR_INVALID_PARAMS          (0x10U)
/** \brief Error due to invalid data length */
#define LIN_HAL_TRANSFER_ERROR_INVALID_RECEIVED_LENGTH (0x20U)
/** \brief Error due to invalid buffer */
#define LIN_HAL_TRANSFER_ERROR_INVALID_BUFFER          (0x40U)

/** @} */

/* ========================================================================== */
/*                 Public Typedefs                                            */
/* ========================================================================== */

/**
 * \brief LIN instance states
 */
typedef enum
{
    LIN_HAL_STATE_UNCONFIGURED = 0U,
    LIN_HAL_STATE_READY,
    LIN_HAL_STATE_TRANSFER,
} Lin_Hal_StateType;

/**
 * \brief LIN checksum type: Classic or Enhanced
 *
 */
typedef enum
{
    LIN_HAL_CHECKSUM_CLASSIC = 0U,
    LIN_HAL_CHECKSUM_ENHANCED
} Lin_Hal_ChecksumType;

/** \brief Number of values in Lin_Hal_ChecksumType */
#define LIN_HAL_CHECKSUM_TYPE_COUNT ((uint32)LIN_HAL_CHECKSUM_ENHANCED + 1U)

/**
 * \brief LIN operational mode
 *
 */
typedef enum
{
    LIN_HAL_MODE_TARGET = 0U,
    LIN_HAL_MODE_CONTROLLER
} Lin_Hal_ModeType;

/** \brief Number of values in Lin_Hal_ModeType */
#define LIN_HAL_MODE_TYPE_COUNT ((uint32)LIN_HAL_MODE_CONTROLLER + 1U)

/**
 * \brief Transfer status type (polling mode)
 */
typedef enum
{
    LIN_HAL_STATUS_TRANSFER_IN_PROGRESS = 0U,
    LIN_HAL_STATUS_TRANSFER_COMPLETE,
    LIN_HAL_STATUS_TRANSFER_ABORTED
} Lin_Hal_TransferStatusType;

/**
 * \brief Target-mode header detection state
 *
 * LIN header detection is implemented in software by monitoring RXD transitions.
 * A valid LIN header consists of: BREAK field (RXD low for >= 9.5 Tbit), SYNC byte
 * (validates bit timing), and PID.
 */
typedef enum
{
    LIN_HAL_HEADER_STATE_WAIT_FOR_BREAK = 0U,
    LIN_HAL_HEADER_STATE_BREAK_FIELD,
    LIN_HAL_HEADER_STATE_SYNC_FIELD_NEG_EDGE,
    LIN_HAL_HEADER_STATE_SYNC_FIELD_POS_EDGE,
    LIN_HAL_HEADER_STATE_PID_FIELD,
    LIN_HAL_HEADER_STATE_DATA_FIELD
} Lin_Hal_HeaderStateType;

/** \brief LIN HW initialization parameters */
typedef struct
{
    /** \brief Pointer to LIN HW registers */
    DL_UNICOMM_Inst_Regs *HwRegsPtr;
    /** \brief Pointer to user arguments, returned back to user when any LIN callback is called */
    void                 *UserArgsPtr;
    /** \brief LIN operating mode: Controller or Target  */
    Lin_Hal_ModeType      OperatingMode;
    /** \brief LIN baud rate in bits per second */
    uint32                BaudRateBps;
    /** \brief Input clock frequency in Hz */
    uint32                InputClockHz;

} Lin_Hal_InitParamsType;

/** \brief LIN HW transfer parameters */
typedef struct
{
    /** \brief Checksum Type */
    Lin_Hal_ChecksumType ChecksumType;
    /** \brief TRUE to enable transmit, FALSE to enable receive */
    boolean              EnableTransmit;
    /** \brief Size of data to send, valid values 0..8, when value is 0xFF the data length is
     * derived from Lin_Hal_TransferParamsType.FrameId */
    uint8                DataLenBytes;
    /** \brief LIN frame ID, valid values 0..63 */
    uint8                FrameId;
    /** \brief Pointer to data buffer to transmit or receive data */
    uint8               *DataBufferPtr;
    /** \brief Decision on received header frame: valid only for target */
    boolean              ContinueProcessing;
} Lin_Hal_TransferParamsType;

/** \brief LIN HW instance structure. Should not be modified by application directly */
typedef struct
{
    /** \brief Pointer to LIN HW registers */
    DL_UNICOMM_Inst_Regs *HwRegsPtr;
    /** \brief Pointer to user arguments, returned back to user when any LIN callback is called */
    void                 *UserArgsPtr;
    /** \brief Current state of LIN HAL*/
    Lin_Hal_StateType     CurrentState;
    /** \brief LIN operating mode: Controller or Target  */
    Lin_Hal_ModeType      OperatingMode;
    /** \brief TRUE to enable transmit, FALSE to enable receive */
    boolean               EnableTransmit;
    /** \brief Pointer to data buffer to transmit or receive data */
    uint8                *BufferPtr;
    /** \brief Size of data to transmit or receive */
    uint8                 SizeInBytes;

} Lin_Hal_InstanceType;

/** \brief LIN Transfer status*/
typedef struct
{
    /** \brief  Transaction buffer*/
    uint8  *BufferPtr;
    /** \brief Size of data to transfer or receive */
    uint8   SizeInBytes;
    /** \brief Transfer status */
    boolean IsTransferComplete;
    /** \brief Error code, this is a bit mask of errors, 0 means no error */
    uint32  ErrorCodeMask;
} Lin_Hal_TransactionStatusType;

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

/**
 * \brief Initializes the LIN module with Default Parameters
 *
 * \param[out] paramsPtr Pointer to LIN HW initialization parameters
 *
 * \return \ref LIN_HAL_ERROR_NONE on success, otherwise error code \ref Lin_Hal_ErrorType
 */
sint32 Lin_Hal_InitParamsSetDefault(Lin_Hal_InitParamsType *paramsPtr);

/**
 * \brief Initializes the transfer params structure with Default Parameters
 *
 * \param[out] paramsPtr Pointer to LIN transfer parameters
 *
 * \return \ref LIN_HAL_ERROR_NONE on success, otherwise error code \ref Lin_Hal_ErrorType
 */
sint32 Lin_Hal_TransferParamsSetDefault(Lin_Hal_TransferParamsType *paramsPtr);

/**
 * \brief Initialize a LIN HW instance
 *
 * Initializes the LIN hardware instance with the provided configuration parameters.
 * The function configures timing parameters, operating parameters and prepares hardware for transmission.
 *
 * For target mode, make sure to register interrupt handler \ref Lin_Hal_InterruptHandler after
 * \ref Lin_Hal_Init
 *
 * \param[inout] instancePtr Pointer to LIN HW instance
 * \param[in]  paramsPtr Pointer to LIN HW initialization parameters
 *
 * \return \ref LIN_HAL_ERROR_NONE on success, otherwise error code \ref Lin_Hal_ErrorType
 */
sint32 Lin_Hal_Init(Lin_Hal_InstanceType *instancePtr, const Lin_Hal_InitParamsType *paramsPtr);

/**
 * \brief In controller mode, transfer a frame of LIN data in Polling mode
 *
 * This function executes a transfer operation to a LIN target device in controller mode.
 * Depending on the transfer options, it can perform:
 * - Writing data to the target
 * - Reading data from the target
 *
 * The function:
 * - Sets identifier field needed for LIN target
 * - Transmits header field consisting of ID, Break, Sync.
 * - Performs data transfer (TX and/or RX)
 *
 * \param[in] instancePtr Pointer to LIN HW instance
 * \param[in] paramsPtr Pointer to transfer parameters
 *
 * \return \ref LIN_HAL_ERROR_NONE on success, otherwise error code \ref Lin_Hal_ErrorType
 */
sint32 Lin_Hal_ControllerTransferPolling(Lin_Hal_InstanceType             *instancePtr,
                                         const Lin_Hal_TransferParamsType *paramsPtr);

/**
 * \brief Continues the transfer of remaining bytes and gets controller transfer status in polling mode.
 * Can be called only when interrupt mode is disabled.
 *
 * In case of receive, application should copy data from the buffer pointed by \ref
 * Lin_Hal_TransactionStatusType::BufferPtr into its local buffer. In case of transmit, \ref
 * Lin_Hal_TransactionStatusType::BufferPtr is ignored.
 *
 * In case of receive mode, the size of data to be copied is the amount of data recived into LIN data buffers.
 * This value is deduced from the Data Length bits of the register TYPE and stored in \ref
 * Lin_Hal_TransactionStatusType::SizeInBytes
 *
 * \param[in] instancePtr Pointer to LIN HW instance
 * \param[inout] statusPtr Pointer that stores the status of current transfer
 *
 * \return \ref LIN_HAL_ERROR_NONE on success, otherwise error code \ref Lin_Hal_ErrorType
 */
sint32 Lin_Hal_ControllerContinuePolling(Lin_Hal_InstanceType *instancePtr, Lin_Hal_TransactionStatusType *statusPtr);

/**
 * \brief In controller mode, transfer a frame of LIN data in Interrupt mode
 *
 * This function executes a transfer operation to a LIN target device in controller mode.
 * Depending on the transfer options, it can perform:
 * - Writing data to the target
 * - Reading data from the target
 *
 * The function:
 * - Sets identifier field needed for LIN target
 * - Transmits header field consisting of ID, Break, Sync.
 * - Performs data transfer (TX and/or RX)
 *
 * The function returns immediately, and the transfer is handled asynchronously
 * through interrupts. When the transfer is complete, the configured callback
 * function will be invoked.
 *
 * See also \ref Lin_Hal_TxCompleteCallback
 *
 * \param[in] instancePtr Pointer to LIN HW instance
 * \param[in] paramsPtr Pointer to transfer parameters
 *
 * \return \ref LIN_HAL_ERROR_NONE on success, otherwise error code \ref Lin_Hal_ErrorType
 */
sint32 Lin_Hal_ControllerTransferInterrupt(Lin_Hal_InstanceType             *instancePtr,
                                           const Lin_Hal_TransferParamsType *paramsPtr);

/**
 * \brief LIN interrupt handler
 *
 * The interrupt handler MUST be registered by the application against the appropiate CPU interrupt
 * number.
 *
 * In controller mode, if controller is initialized in polling mode, then interrupt handler should not be
 * registered.
 *
 * In target mode, interrupt handler MUST always be registered. Target in polling mode is
 * not supported.
 *
 * The interrupt handler will call one of below callbacks, depending on the conditions detected
 * within the interrupt handler. The interrupt handler will also clear status and interrupt bits
 * as needed for correct operation.
 *
 * In each of the callbacks, user arguments passed during initialization are passed back to the
 * user.
 *
 * The callbacks need to be implemented by the application else there will be a linker error.
 *
 * The supported callbacks are,
 * - \ref Lin_Hal_TxCompleteCallback
 * - \ref Lin_Hal_RxCompleteCallback
 * - \ref Lin_Hal_TargetHeaderReceivedCallback
 * - \ref Lin_Hal_ErrorCallback
 *
 * \param[in] instancePtr Pointer to LIN HW instance
 */
void Lin_Hal_InterruptHandler(Lin_Hal_InstanceType *instancePtr);

/**
 * \brief Transmit complete callback
 *
 * \param[in] instancePtr Pointer to LIN HW instance
 * \param[in] statusPtr Pointer to store status of current transfer
 * \param[in] userArgsPtr Pointer to user arguments passed during initialization
 */
void Lin_Hal_TxCompleteCallback(Lin_Hal_InstanceType *instancePtr, Lin_Hal_TransactionStatusType *statusPtr,
                                void *userArgsPtr);

/**
 * \brief Receive complete callback
 *
 * \param[in] instancePtr Pointer to LIN HW instance
 * \param[in] statusPtr Pointer to store status of current transfer
 * \param[in] userArgsPtr Pointer to user arguments passed during initialization
 */
void Lin_Hal_RxCompleteCallback(Lin_Hal_InstanceType *instancePtr, Lin_Hal_TransactionStatusType *statusPtr,
                                void *userArgsPtr);

/**
 * \brief Target header received callback
 *
 * User should process \p paramsPtr.FrameId and update and fill \p paramsPtr to respond (either
 * transmit or receive) to the received header.
 *
 * Once the callback exits, the interrupt handler will initiate the transfer based on values updated
 * in \p paramsPtr.
 *
 * \param[in] instancePtr Pointer to LIN HW instance
 * \param[in] paramsPtr Pointer to transfer parameters
 * \param[in] userArgsPtr Pointer to user arguments passed during initialization
 */
void Lin_Hal_TargetHeaderReceivedCallback(Lin_Hal_InstanceType *instancePtr, Lin_Hal_TransferParamsType *paramsPtr,
                                          void *userArgsPtr);

/**
 * \brief Error in transmit or receive callback
 *
 * \param[in] instancePtr Pointer to LIN HW instance
 * \param[in] errorCode See \ref Lin_Hal_TransferErrorType
 * \param[in] userArgsPtr Pointer to user arguments passed during initialization
 */
void Lin_Hal_ErrorCallback(Lin_Hal_InstanceType *instancePtr, uint32 errorCode, void *userArgsPtr);

/**
 * \brief Stop LIN transfer in target mode
 *
 * Typically after header is received at target, target can decide to stop further transfer by calling
 * this API
 * \note This resets the internal header state machine and re-arms detection for the
 * next BREAK field, ignoring the current frame.
 *
 * \param[in] instancePtr Pointer to LIN HW instance
 *
 * \return \ref LIN_HAL_ERROR_NONE on success, otherwise error code \ref Lin_Hal_ErrorType
 */
sint32 Lin_Hal_TargetSetStop(Lin_Hal_InstanceType *instancePtr);

/**
 * \brief Is LIN bus active
 *
 * \param[in] instancePtr Pointer to LIN HW instance
 * \param[out] isBusActivePtr TRUE: bus active, FALSE: bus not active
 *
 * \return \ref LIN_HAL_ERROR_NONE on success, otherwise error code \ref Lin_Hal_ErrorType
 */
sint32 Lin_Hal_IsBusActive(const Lin_Hal_InstanceType *instancePtr, boolean *isBusActivePtr);

/**
 * \brief Is LIN transfer aborted
 *
 * \param[in] instancePtr Pointer to LIN HW instance
 * \param[out] isTransferAbortPtr TRUE: transfer aborted, FALSE: transfer not aborted
 *
 * \return \ref LIN_HAL_ERROR_NONE on success, otherwise error code \ref Lin_Hal_ErrorType

 */
sint32 Lin_Hal_IsTransferAbort(const Lin_Hal_InstanceType *instancePtr, boolean *isTransferAbortPtr);

/**
 * \brief De-initialize a LIN HW instance
 *
 * Disable the HW and any enabled interrupts at the LIN HW.
 * Interrupts at CPU should be disabled by the application before calling this API.
 *
 * \param[in] instancePtr Pointer to LIN HW instance
 *
 * \return \ref LIN_HAL_ERROR_NONE on success, otherwise error code \ref Lin_Hal_ErrorType
 */
sint32 Lin_Hal_DeInit(Lin_Hal_InstanceType *instancePtr);

#ifdef __cplusplus
}
#endif

#endif /* LIN_HAL_H */

/** @} */
