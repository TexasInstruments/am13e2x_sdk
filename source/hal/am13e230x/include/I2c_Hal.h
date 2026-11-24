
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
 * \defgroup I2C_HAL_AM13E230X I2C HAL API
 * \ingroup HAL_AM13E230X
 *
 * For a given I2C instance, the APIs to use depends on the operation mode - controller or target that
 * is needed. Only APIs valid in a operation mode should be used by the application,
 * else behavior is undefined.
 *
 * \note All transfer APIs are non-blocking unless specified otherwise, i.e they
 * dont wait for the RX/TX operation to complete.
 *
 * I2C transfer APIs can be used in below operation modes
 * - Polling mode
 *   - APIs to use for controller data transfer \ref I2c_Hal_ControllerTransferPolling.
 *   - Polling mode is not supported, when I2C is operating as a Target
 *   - APIs to use to check for transfer completion,
 *     - \ref I2c_Hal_ControllerTransferContinuePolling is called to wait for the transaction to complete
 *   - \ref I2c_Hal_ControllerInterruptHandler must not be registered to CPU interrupt line
 *   - \ref I2c_Hal_ControllerTransferCompleteCallback and, \ref I2c_Hal_ControllerErrorCallback are not called
 *     in this mode
 *
 * - Interrupt mode
 *   - APIs to use for data transfer \ref I2c_Hal_ControllerTransferInterrupt, \ref I2c_Hal_TargetTransferStart
 *   - \ref I2c_Hal_ControllerTransferCompleteCallback, \ref I2c_Hal_TargetTxCompleteCallback or
 *     \ref I2c_Hal_TargetRxCompleteCallback is called when the transfer completes
 *   - \ref I2c_Hal_ControllerErrorCallback, \ref I2c_Hal_TargetErrorCallback are called in case of any error during
 *     transfer
 *   - \ref I2c_Hal_ControllerInterruptHandler or \ref I2c_Hal_TargetInterruptHandler must be called as part of the
 *     ISR registered to CPU interrupt line
 *   - \ref I2c_Hal_ControllerTransferContinuePolling should NOT be used
 *
 * @{
 */

#ifndef I2C_HAL_H
#define I2C_HAL_H

#ifdef __cplusplus
extern "C" {
#endif

#include "I2c_Hal_Cfg.h"
#include "Std_Types.h"
#include "dl_unicomm.h"
#include "dl_unicommi2cc.h"
#include "dl_unicommi2ct.h"

/* ========================================================================== */
/*                 Public Definitions and Macros                              */
/* ========================================================================== */

/**
 *
 * \anchor I2c_Hal_ErrorType
 * \name I2C HAL API error codes
 *
 * All APIs in this module return below error codes
 *
 * @{
 */
/** \brief No error */
#define I2C_HAL_ERROR_NONE                (0)
/** \brief Invalid instance pointer */
#define I2C_HAL_ERROR_INVALID_INSTANCE    (1)
/** \brief Invalid parameters */
#define I2C_HAL_ERROR_INVALID_PARAMS      (2)
/** \brief Unsupported Feature (e.g., target API in controller mode) */
#define I2C_HAL_ERROR_UNSUPPORTED_FEATURE (3)
/** \brief HW Busy Error */
#define I2C_HAL_ERROR_HW_BUSY             (4)
/** \brief API Transfer Error */
#define I2C_HAL_ERROR_TRANSFER            (5)
/** @} */

/**
 *
 * \anchor I2c_Hal_TransferErrorType
 * \name I2C transfer error code bit mask values
 *
 * @{
 */

/** \brief No error during transfer */
#define I2C_HAL_TRANSFER_ERROR_NONE (0x00000000U)

/** \brief Controller operation timed out */
#define I2C_HAL_TRANSFER_ERROR_CONTROLLER_TIMEOUT (0x00000001U)

/** \brief Serial Clock Low Timeout Error*/
#define I2C_HAL_TRANSFER_ERROR_CLOCK_LOW_TIMEOUT (0x00000002U)

/** \brief Transfer Abort/ Terminate Error */
#define I2C_HAL_TRANSFER_ERROR_ABORT (0x00000004U)

/** \brief Target Receive FIFO Overflow Error*/
#define I2C_HAL_TRANSFER_ERROR_TARGET_RXFIFO_OVERFLOW (0x00000008U)

/** \brief Target NACKed the data from controller */
#define I2C_HAL_TRANSFER_ERROR_CONTROLLER_NACK_DATA (0x00000010U)

/** \brief Target NACKed the address from controller */
#define I2C_HAL_TRANSFER_ERROR_CONTROLLER_NACK_ADDR (0x00000020U)

/** \brief Controller lost arbitration in multi-master mode */
#define I2C_HAL_TRANSFER_ERROR_CONTROLLER_ARB_LOST (0x00000040U)

/** \brief Bus is busy, cannot initiate transfer */
#define I2C_HAL_TRANSFER_ERROR_BUS_BUSY (0x00000080U)

/** \brief Target NACK Error */
#define I2C_HAL_TRANSFER_ERROR_TARGET_NACK (0x00000100U)

/** \brief Bus Error */
#define I2C_HAL_TRANSFER_ERROR_BUS_ERROR (0x00000200U)

/** \brief Target Transmit FIFO Underflow Error */
#define I2C_HAL_TRANSFER_ERROR_TARGET_TXFIFO_UNDERFLOW (0x00000400U)

/** \brief Target has no RX buffer to store received data */
#define I2C_HAL_TRANSFER_ERROR_TARGET_NO_RX_BUFFER (0x00000800U)

/** \brief Target has no TX buffer to transmit data */
#define I2C_HAL_TRANSFER_ERROR_TARGET_NO_TX_BUFFER (0x00001000U)

/** \brief Unspecified error */
#define I2C_HAL_TRANSFER_ERROR_UNSPECIFIED (0x08000000U)

/** @} */

/**
 *
 * \anchor I2c_Hal_TransferOptionsType
 * \name I2C transfer options
 *
 * @{
 */
/** \brief None specified */
#define I2C_HAL_TRANSFER_OPTION_NONE (0x00000000U)

/** \brief Enable START condition */
#define I2C_HAL_TRANSFER_OPTION_START_ENABLE (0x00000001U)

/** \brief Enable STOP condition */
#define I2C_HAL_TRANSFER_OPTION_STOP_ENABLE (0x00000002U)

/** \brief Write operation */
#define I2C_HAL_TRANSFER_OPTION_WRITE (0x00000004U)

/** \brief Read operation */
#define I2C_HAL_TRANSFER_OPTION_READ (0x00000008U)

/** \brief Enable clock stretching */
#define I2C_HAL_TRANSFER_OPTION_CLOCK_STRETCH_ENABLE (0x00000010U)

/** \brief Enable Packet Error Checking (PEC) */
#define I2C_HAL_TRANSFER_OPTION_PEC_ENABLE (0x00000020U)
/** @} */

/**
 *
 * \anchor I2c_Hal_TargetTransferOptionsType
 * \name I2C Target transfer options
 *
 * @{
 */
/** \brief Transmit operation */
#define I2C_HAL_TARGET_TRANSFER_OPTION_TX (0x00000040U)

/** \brief Receive operation */
#define I2C_HAL_TARGET_TRANSFER_OPTION_RX (0x00000080U)
/** @} */

/**
 *
 * \anchor I2c_Hal_ClockPeriodType
 * \name I2C Clock Low/High Period in I2C clock cycles
 *
 * @{
 */

/** \brief SCL low period in I2C clock cycles */
#define I2C_HAL_SCL_LOW_PERIOD (6U)

/** \brief SCL high period in I2C clock cycles */
#define I2C_HAL_SCL_HIGH_PERIOD (4U)

/** @} */

/** \brief Controller transmit transfer options */
#define I2C_HAL_TRANSFER_OPTION_CONTROLLER_TX_DEFAULT \
    (I2C_HAL_TRANSFER_OPTION_START_ENABLE | I2C_HAL_TRANSFER_OPTION_STOP_ENABLE | I2C_HAL_TRANSFER_OPTION_WRITE)

/** \brief Controller receive transfer options */
#define I2C_HAL_TRANSFER_OPTION_CONTROLLER_RX_DEFAULT \
    (I2C_HAL_TRANSFER_OPTION_START_ENABLE | I2C_HAL_TRANSFER_OPTION_STOP_ENABLE | I2C_HAL_TRANSFER_OPTION_READ)

/** \brief Target transmit transfer options */
#define I2C_HAL_TRANSFER_OPTION_TARGET_TX_DEFAULT (I2C_HAL_TARGET_TRANSFER_OPTION_TX)

/** \brief Target receive transfer options */
#define I2C_HAL_TRANSFER_OPTION_TARGET_RX_DEFAULT (I2C_HAL_TARGET_TRANSFER_OPTION_RX)

/* ========================================================================== */
/*                 Public Typedefs                                            */
/* ========================================================================== */

/**
 * \brief I2C instance states
 */
typedef enum
{
    I2C_HAL_STATE_UNCONFIGURED = 0U, /**< Instance not initialized or disabled */
    I2C_HAL_STATE_READY        = 1U, /**< Instance initialized and ready for use */
    I2C_HAL_STATE_RX           = 2U, /**< I2C instance is receiving data */
    I2C_HAL_STATE_TX           = 3U, /**< I2C instance is transmitting data */
    I2C_HAL_STATE_TRANSFER     = 4U, /**< I2C instance is performing some transfer */
} I2c_Hal_StateType;

/**
 * \brief I2C speed modes
 */
typedef enum
{
    I2C_HAL_SPEED_STANDARD  = 0U, /**< Standard mode (100 kHz) */
    I2C_HAL_SPEED_FAST      = 1U, /**< Fast mode (400 kHz) */
    I2C_HAL_SPEED_FAST_PLUS = 2U, /**< Fast mode plus (1 MHz) */
} I2c_Hal_SpeedType;

/**
 * \brief I2C addressing modes
 */
typedef enum
{
    I2C_HAL_ADDRESSING_MODE_7BIT, /**< 7-bit addressing mode */
    I2C_HAL_ADDRESSING_MODE_10BIT /**< 10-bit addressing mode */
} I2c_Hal_AddressingModeType;

/**
 * \brief  I2C Operational Modes
 *
 */
typedef enum
{
    I2C_HAL_OPERATING_MODE_NONE,     /**< I2C Operating Mode is not set yet */
    I2C_HAL_OPERATING_MODE_TRANSMIT, /**< I2C Transmit Mode */
    I2C_HAL_OPERATING_MODE_RECEIVE   /**< I2C Receive Mode */
} I2c_Hal_OperatingModeType;

/**
 * \brief I2C Target completion event types
 */
typedef enum
{
    I2C_HAL_TARGET_COMPLETE_EVENT_STOP = 0U,   /**< Completion due to STOP condition detected */
    I2C_HAL_TARGET_COMPLETE_EVENT_RX_OVERFLOW, /**< Completion due to RX overflow (buffer full) */
    I2C_HAL_TARGET_COMPLETE_EVENT_TX_UNDERFLOW /**< Completion due to TX underflow (buffer empty) */
} I2c_Hal_TargetCompleteEventType;

/**
 * \brief I2C Controller initialization parameters
 */
typedef struct
{
    DL_UNICOMM_Inst_Regs *HwRegsPtr;        /**< Pointer to I2C HW registers */
    DL_I2CC_ClockConfig   ClockConfig;      /**< Clock configuration */
    I2c_Hal_SpeedType     Speed;            /**< Desired Speed mode */
    uint32                InputClockFreqHz; /**< Clock frequency in Hz */
    void                 *UserArgsPtr;      /**< Pointer to custom user Argument */
} I2c_Hal_ControllerInitParamsType;

/**
 * \brief I2C Controller instance
 *
 * This maintain state of the I2C instance in controller mode. Application
 * should not dereference and read/write fields in this structure.
 */
typedef struct
{
    /** \brief Pointer to I2C HW registers */
    DL_UNICOMM_Inst_Regs     *HwRegsPtr;
    /** \brief Pointer to custom user Argument */
    void                     *UserArgsPtr;
    /** \brief  Current state of I2C Instance */
    I2c_Hal_StateType         CurrentState;
    /** \brief  Current Mode of I2C Instance */
    I2c_Hal_OperatingModeType CurrentMode;
    /** \brief Holds pointer to the Transfer buffer */
    uint8                    *BufferPtr;
    /** \brief Size of data that needs to be Transfered */
    uint32                    SizeInBytes;
    /** \brief Holds the remaining bytes to be Transfered */
    uint32                    RemainingSizeInBytes;

} I2c_Hal_ControllerInstanceType;

/**
 * \brief  I2C Controller transaction parameters
 */
typedef struct
{
    uint16                     TargetAddress;   /**< Target address for the transaction */
    I2c_Hal_AddressingModeType AddressingMode;  /**< Addressing mode (7-bit or 10-bit) */
    uint32                     TransferOptions; /**< Transfer options, see \ref I2c_Hal_TransferOptionsType */
    uint8                     *BufferPtr;       /**< Pointer to data buffer */
    uint32                     SizeInBytes;     /**< Size of the buffer in bytes */

} I2c_Hal_ControllerTransactionType;

/**
 * \brief  I2C Target transaction parameters
 */
typedef struct
{
    uint32 TransferOptions; /**< Target Transfer options, see I2c_Hal_TargetTransferOptionsType */
    uint8 *BufferPtr;       /**< Pointer to data buffer */
    uint32 SizeInBytes;     /**< Size of the buffer in bytes */
} I2c_Hal_TargetTransactionType;

/**
 * \brief I2C Target initialization parameters
 */
typedef struct
{
    DL_UNICOMM_Inst_Regs      *HwRegsPtr; /**< Pointer to I2C HW registers */
    /** \brief Timeout Count A value. Timeout period = TcntA * (1 / I2C clock frequency). Unit: I2C clock cycles. */
    uint8_t                    TcntA;
    DL_I2CT_ClockConfig        ClockConfig;    /**< Clock configuration */
    uint16                     OwnAddress;     /**< Own address (for target mode) */
    I2c_Hal_AddressingModeType AddressingMode; /**< Addressing mode (7-bit or 10-bit) */
    void                      *UserArgsPtr;    /**< Pointer to custom user Argument */
} I2c_Hal_TargetInitParamsType;

/**
 * \brief I2C Target instance
 *
 * This maintain state of the I2C instance in target mode. Application
 * should not dereference and read/write fields in this structure.
 */
typedef struct
{
    /** \brief Pointer to I2C HW registers */
    DL_UNICOMM_Inst_Regs *HwRegsPtr;
    /** \brief Pointer to custom user Argument */
    void                 *UserArgsPtr;
    /** \brief Current state of I2C HAL */
    I2c_Hal_StateType     CurrentState;
    /** \brief Holds pointer to the Transmit buffer */
    const uint8          *TxBufferPtr;
    /** \brief Size of data that needs to be Transfered */
    uint32                TxSizeInBytes;
    /** \brief Holds the remaining bytes to be Transfered  */
    uint32                TxRemainingSizeInBytes;
    /** \brief TX underflow notification enable
        \note This is set to TRUE initially. When a callback occurs on TX underflow in target
        mode, the flag is set to FALSE. If buffer is updated in the callback, the transfer
        continues; otherwise 0x00 bytes are sent. The notification is re-enabled by calling
        I2c_Hal_TargetSubmitTxBuffer() for the next transfer. */
    boolean               TxUnderflowNotify;
    /** \brief Holds pointer to the Receive buffer */
    uint8                *RxBufferPtr;
    /** \brief Size of data that needs to be Transfered */
    uint32                RxSizeInBytes;
    /** \brief Holds the remaining bytes to be Transfered  */
    uint32                RxRemainingSizeInBytes;
    /** \brief RX overflow notification enable
        \note This is set to TRUE initially. When a callback occurs on RX overflow in target
        mode, the flag is set to FALSE. If buffer is updated in the callback, the transfer
        continues; otherwise received data is discarded. The notification is re-enabled by calling
        I2c_Hal_TargetSubmitRxBuffer() for the next transfer. */
    boolean               RxOverflowNotify;
    /** \brief Timeout Count A value */
    uint8_t               TcntA;
} I2c_Hal_TargetInstanceType;

/**
 * \brief Transfer status, used by both controller and target APIs
 */
typedef struct
{
    /** \brief Active Buffer */
    uint8  *BufferPtr;
    /** \brief Size of data to transfer */
    uint32  SizeInBytes;
    /** \brief Size of data pending to be transferred */
    uint32  RemainingSizeInBytes;
    /** \brief Transfer Complete Status */
    boolean IsTransferComplete;
    /** \brief Error code, this is a bit mask of errors defined by \ref I2c_Hal_TransferErrorType */
    uint32  ErrorCodeMask;
} I2c_Hal_TransactionStatusType;

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

/**
 * \brief Initializes the I2C Controller Parameters with default values
 *
 * \param[out] paramsPtr  Pointer to controller initialization parameters
 *
 * \return I2C_HAL_ERROR_NONE if successful, otherwise an error code
 */

sint32 I2c_Hal_ControllerInitParamsSetDefault(I2c_Hal_ControllerInitParamsType *paramsPtr);

/**
 * \brief Initializes the I2C Target Parameters with default values
 *
 * \param[out] paramsPtr  Pointer to target initialization parameters
 *
 * \return I2C_HAL_ERROR_NONE if successful, otherwise an error code
 */

sint32 I2c_Hal_TargetInitParamsSetDefault(I2c_Hal_TargetInitParamsType *paramsPtr);

/**
 * \brief Initializes the I2C controller hardware
 *
 * This function initializes the I2C controller mode hardware instance with the
 * provided configuration parameters. The function configures clock settings,
 * operating parameters, and prepares the hardware for data transfer operations.
 *
 * \param[out] controllerInstancePtr Pointer to the controller instance
 * \param[in]  paramsPtr  Pointer to controller initialization parameters
 *
 * \return I2C_HAL_ERROR_NONE if successful, otherwise an error code
 */
sint32 I2c_Hal_ControllerInit(I2c_Hal_ControllerInstanceType         *controllerInstancePtr,
                              const I2c_Hal_ControllerInitParamsType *paramsPtr);

/**
 * \brief Performs a transfer operation in controller mode using polling
 *
 * This function executes a transfer operation to an I2C target device in controller mode using polling.
 * Depending on the transfer options, it can perform:
 * - Writing data to the target
 * - Reading data from the target
 * - Combining write and read operations
 *
 * The function:
 * - Generates START condition
 * - Transmits target address
 * - Performs data transfer (TX and/or RX)
 * - Optionally generates STOP condition
 *
 * \param[in] controllerInstancePtr  Pointer to the controller instance (must be initialized)
 * \param[in] controllerTransactionPtr  Pointer to transaction parameters (address, buffer, size, options)
 *
 * For multi-byte transfers, call \ref I2c_Hal_ControllerTransferContinuePolling repeatedly
 * until transfer is complete.
 *
 * \return I2C_HAL_ERROR_NONE if operation completed successfully, otherwise an appropriate error code
 */
sint32 I2c_Hal_ControllerTransferPolling(I2c_Hal_ControllerInstanceType          *controllerInstancePtr,
                                         const I2c_Hal_ControllerTransactionType *controllerTransactionPtr);

/**
 * \brief Initiates a transfer operation in controller mode using interrupts
 *
 * This function initiates an asynchronous transfer operation to an I2C target device in controller mode.
 * Depending on the transfer options, it can perform:
 * - Writing data to the target
 * - Reading data from the target
 * - Combining write and read operations
 *
 * The function configures the controller to:
 * - Generate START condition
 * - Transmit target address
 * - Perform data transfer (TX and/or RX)
 * - Optionally generate STOP condition
 *
 * The function returns immediately, and the transfer is handled asynchronously
 * through interrupts. When the transfer is complete, the configured callback
 * function will be invoked.
 *
 * See also \ref I2c_Hal_ControllerTransferCompleteCallback, \ref I2c_Hal_ControllerErrorCallback
 *
 * \param[in] controllerInstancePtr  Pointer to the controller instance
 * \param[in] controllerTransactionPtr  Pointer to transaction parameters
 *
 * \return I2C_HAL_ERROR_NONE if operation initiated successfully, otherwise an appropriate error code
 */
sint32 I2c_Hal_ControllerTransferInterrupt(I2c_Hal_ControllerInstanceType          *controllerInstancePtr,
                                           const I2c_Hal_ControllerTransactionType *controllerTransactionPtr);

/**
 * \brief Continue I2C Controller transfer in polling mode
 *
 * This function continues an ongoing controller transfer operation by checking hardware
 * interrupt status flags and performing the appropriate actions. Call this function
 * repeatedly in a loop after \ref I2c_Hal_ControllerTransferPolling until the transfer
 * is complete.
 *
 * \param[in]  controllerInstancePtr  Pointer to the controller instance
 * \param[out] transferStatusPtr  Pointer to transfer status structure
 *
 * \return I2C_HAL_ERROR_NONE if operation completed successfully, otherwise an appropriate error code
 */
sint32 I2c_Hal_ControllerTransferContinuePolling(I2c_Hal_ControllerInstanceType *controllerInstancePtr,
                                                 I2c_Hal_TransactionStatusType  *transferStatusPtr);

/**
 * \brief Get I2C Controller Current State.
 *
 * This function returns the current state of the controller state machine.
 *
 * \param[in]  controllerInstancePtr  Pointer to the controller instance
 * \param[out] statePtr  Pointer to store the current state
 *
 * \return I2C_HAL_ERROR_NONE if successful, otherwise an appropriate error code
 */
sint32 I2c_Hal_GetControllerCurrentState(const I2c_Hal_ControllerInstanceType *controllerInstancePtr,
                                         I2c_Hal_StateType                    *statePtr);

/**
 * \brief I2C Controller transfer complete callback (interrupt mode only)
 *
 * This callback is invoked by \ref I2c_Hal_ControllerInterruptHandler when a transfer
 * completes successfully in interrupt mode. The callback is called when:
 * - All data has been transmitted/received
 * - STOP condition has been detected
 *
 * \note This callback must be implemented by the application, otherwise a linker error will occur.
 *
 * \param[in] controllerInstancePtr  Pointer to the controller instance
 * \param[in] transferStatusPtr  Transfer status with completion details
 * \param[in] userArgsPtr  User-defined argument pointer
 */
void I2c_Hal_ControllerTransferCompleteCallback(I2c_Hal_ControllerInstanceType *controllerInstancePtr,
                                                I2c_Hal_TransactionStatusType *transferStatusPtr, void *userArgsPtr);

/**
 * \brief I2C Controller error callback (interrupt mode only)
 *
 * This callback is invoked by \ref I2c_Hal_ControllerInterruptHandler when an error
 * occurs during a transfer in interrupt mode. Error code bits can be checked using
 * \ref I2c_Hal_TransferErrorType masks. Multiple error bits may be set simultaneously.
 *
 * \note This callback must be implemented by the application, otherwise a linker error will occur.
 *
 * \param[in] controllerInstancePtr  Pointer to the controller instance
 * \param[in] transferStatusPtr  Transfer status with error details
 * \param[in] userArgsPtr  User-defined argument pointer (from init params)
 */
void I2c_Hal_ControllerErrorCallback(I2c_Hal_ControllerInstanceType *controllerInstancePtr,
                                     I2c_Hal_TransactionStatusType *transferStatusPtr, void *userArgsPtr);

/** \brief I2C Controller interrupt handler
 *
 * Interrupt handler. Needs to be called from the ISR registered in the device's interrupt controller
 * Application must register an ISR against the appropriate CPU interrupt number after \ref I2c_Hal_ControllerInit
 *
 * In controller mode, if controller is initialized in polling mode, then interrupt handler should not be
 * registered.
 *
 *
 * The interrupt handler will call one of below callbacks, depending on the conditions detected
 * within the interrupt handler. The interrupt handler will also clear status and interrupt bits
 * as needed for correct operation.
 *
 * In each of the callbacks, user arguments passed during initialization are passed back to the
 * user. The callbacks need to be implemented by the application else there will be a linker error.
 *
 * The supported callbacks are,
 * - \ref I2c_Hal_ControllerTransferCompleteCallback
 * - \ref I2c_Hal_ControllerErrorCallback
 *
 * \param[in] controllerInstancePtr  Pointer to the controller instance
 */
void I2c_Hal_ControllerInterruptHandler(I2c_Hal_ControllerInstanceType *controllerInstancePtr);

/**
 * \brief De-initializes an I2C controller instance
 *
 * This function disables the I2C controller hardware and releases any resources
 * associated with it. After this call, the I2C controller hardware will be in
 * a reset state and must be re-initialized before being used again.
 *
 * \param[in] controllerInstancePtr Pointer to the I2C HAL Controller instance
 *
 * \return I2C_HAL_ERROR_NONE if successful, otherwise an error code
 */
sint32 I2c_Hal_ControllerDeInit(I2c_Hal_ControllerInstanceType *controllerInstancePtr);

/**
 * \brief Aborts an ongoing Controller transaction
 *
 * \return I2C_HAL_ERROR_NONE if successful, otherwise an error code
 */
sint32 I2c_Hal_ControllerTransferAbort(I2c_Hal_ControllerInstanceType *targetInstancePtr, uint32 timeoutCount,
                                       I2c_Hal_TransactionStatusType *transferStatusPtr);

/**
 * \brief Initializes the I2C target hardware
 *
 * This function initializes the I2C target mode hardware instance with the
 * provided configuration parameters. The function sets up the target address,
 * clock settings, and prepares the hardware to respond to controller requests.
 *
 * \param[out] targetInstancePtr Pointer to the target instance
 * \param[in]  paramsPtr  Pointer to target initialization parameters
 *
 * \return I2C_HAL_ERROR_NONE if successful, otherwise an error code
 */
sint32 I2c_Hal_TargetInit(I2c_Hal_TargetInstanceType *targetInstancePtr, const I2c_Hal_TargetInitParamsType *paramsPtr);

/**
 * \brief Get I2C Target Current State.
 *
 * \param[in]  targetInstancePtr  Pointer to the target instance
 * \param[out] statePtr  Pointer to store the current state
 *
 * \return I2C_HAL_ERROR_NONE if operation completed successfully, otherwise an appropriate error code
 */
sint32 I2c_Hal_GetTargetCurrentState(const I2c_Hal_TargetInstanceType *targetInstancePtr, I2c_Hal_StateType *statePtr);

/**
 * \brief Setup the Target transmit buffer
 *
 * This function configures the transmit buffer for the I2C target. The target will use this buffer
 * to send data when the controller performs a read operation. This function should be called:
 * - Within I2c_Hal_TargetTxCompleteCallback() to provide additional data when buffer is exhausted
 * - To update TX buffer between transactions
 *
 * \param[in] targetInstancePtr Pointer to the I2C target instance
 * \param[in] bufferPtr Pointer to the transmit data buffer
 * \param[in] sizeInBytes Size of the transmit buffer in bytes
 *
 * \return I2C_HAL_ERROR_NONE if successful, otherwise an error code
 *
 * \note If controller requests more bytes than available in buffer and no new buffer is provided,
 *       dummy 0x00 bytes will be transmitted and I2c_Hal_TargetErrorCallback() will be called
 */
sint32 I2c_Hal_TargetSubmitTxBuffer(I2c_Hal_TargetInstanceType *targetInstancePtr, const uint8 *bufferPtr,
                                    uint32 sizeInBytes);

/**
 * \brief Setup the Target receive buffer
 *
 * This function configures the receive buffer for the I2C target. The target will use this buffer
 * to store data when the controller performs a write operation. This function should be called:
 * - Before calling I2c_Hal_TargetTransferStart() to prepare initial RX buffer
 * - Within I2c_Hal_TargetRxCompleteCallback() to provide additional buffer when previous buffer is full
 *
 * \param[in] targetInstancePtr Pointer to the I2C target instance
 * \param[in] bufferPtr Pointer to the receive data buffer
 * \param[in] sizeInBytes Size of the receive buffer in bytes
 *
 * \return I2C_HAL_ERROR_NONE if successful, otherwise an error code
 *
 * \note If controller sends more bytes than buffer can hold and no additional buffer is provided,
 *       excess data will be discarded and I2c_Hal_TargetErrorCallback() will be called with RX_OVERFLOW error.
 */
sint32 I2c_Hal_TargetSubmitRxBuffer(I2c_Hal_TargetInstanceType *targetInstancePtr, uint8 *bufferPtr,
                                    uint32 sizeInBytes);

/**
 * \brief Setup the Target
 *
 * This function enables interrupts making the Target ready to respond to any Controller request.
 * The application must select the transfer direction by setting either:
 *   - I2C_HAL_TARGET_TRANSFER_OPTION_TX for transmit (target sends data to controller)
 *   - I2C_HAL_TARGET_TRANSFER_OPTION_RX for receive (target receives data from controller)
 * The default behavior (if neither option is specified) is to not participate in data transfer.
 *
 * \param[in] targetInstancePtr  Pointer to the target instance
 * \param[in] targetTransactionPtr  Pointer to the target transaction parameters
 *
 * \return I2C_HAL_ERROR_NONE if operation completed successfully, otherwise an appropriate error code
 * \retval I2C_HAL_ERROR_HW_BUSY if the target instance is not in READY state
 */
sint32 I2c_Hal_TargetTransferStart(I2c_Hal_TargetInstanceType    *targetInstancePtr,
                                   I2c_Hal_TargetTransactionType *targetTransactionPtr);
/**
 * \brief Stop the Target transfer
 *
 * This function disables all the enabled interrupts and puts the
 * state to ready.
 *
 * \param[in] targetInstancePtr  Pointer to the I2C target instance
 *
 * \return I2C_HAL_ERROR_NONE if successful, otherwise an error code
 */
sint32 I2c_Hal_TargetTransferStop(I2c_Hal_TargetInstanceType *targetInstancePtr);

/**
 * \brief I2C Target interrupt handler
 *
 * Interrupt handler. Needs to be called from the ISR registered in the device's interrupt controller
 * Application must register an ISR against the appropriate CPU interrupt number after \ref I2c_Hal_TargetInit
 * This function must be called as part  of the ISR with the right params
 *
 * In target mode, interrupt handler must always be registered.
 *
 * The interrupt handler will call one of below callbacks, depending on the conditions detected
 * within the interrupt handler. The interrupt handler will also clear status and interrupt bits
 * as needed for correct operation.
 *
 * \note The target hardware disables the interrupt lines internally when the ISR is invoked.
 * The interrupt handler must clear the interrupt status before returning.
 *
 * In each of the callbacks, user arguments passed during initialization are passed back to the
 * user.
 *
 * The Supported callbacks are,
 *
 * - \ref I2c_Hal_TargetRxStartCallback
 * - \ref I2c_Hal_TargetRxCompleteCallback
 * - \ref I2c_Hal_TargetTxStartCallback
 * - \ref I2c_Hal_TargetTxCompleteCallback
 * - \ref I2c_Hal_TargetErrorCallback
 *
 * \param[in] targetInstancePtr  Pointer to the target instance
 */
void I2c_Hal_TargetInterruptHandler(I2c_Hal_TargetInstanceType *targetInstancePtr);

/**
 * \brief De-initializes an I2C target instance
 *
 * This function disables the I2C target hardware and releases any resources
 * associated with it. After this call, the I2C target hardware will be in
 * a reset state and must be re-initialized before being used again.
 *
 * \param[in] targetInstancePtr  Pointer to the target instance
 *
 * \return I2C_HAL_ERROR_NONE if successful, otherwise an error code
 */
sint32 I2c_Hal_TargetDeInit(I2c_Hal_TargetInstanceType *targetInstancePtr);

/**
 * \brief Aborts an ongoing Target transaction
 *
 * This API aborts an ongoing transaction by disabling all the enabled interrupts,
 * flushing TX and RX FIFO, reseting the fields in the handle and setting the state
 * to ready state.
 *
 * The status of the current transfer is populated in transferStatusPtr.
 *
 * NOTE: no completion callbacks are called and remaining bytes is sum of TX and RX
 * remaining bytes.
 *
 * \param[in] targetInstancePtr  Pointer to the target instance
 * \param[out] transferStatusPtr  Pointer to transfer status structure
 *
 * \return I2C_HAL_ERROR_NONE if successful, otherwise an error code
 */
sint32 I2c_Hal_TargetTransferAbort(I2c_Hal_TargetInstanceType    *targetInstancePtr,
                                   I2c_Hal_TransactionStatusType *transferStatusPtr);

/* ========================================================================== */
/*                       User Callback Functions                              */
/* ========================================================================== */

/**
 * \note These callbacks must be implemented by the application.
 * Weak implementations are provided to avoid linker errors.
 */

/**
 * \brief I2C Target RX start callback.
 *
 * This function is called when target RX operation starts (controller writing to target).
 * Called on first RX_FULL interrupt after STOP condition.
 * Application can prepare for incoming data if needed.
 *
 * \param[in] targetInstancePtr Pointer to the I2C target instance
 * \param[in] userArgsPtr User-provided argument pointer
 */
void I2c_Hal_TargetRxStartCallback(I2c_Hal_TargetInstanceType *targetInstancePtr, void *userArgsPtr);

/**
 * \brief I2C Target RX complete callback.
 *
 * This function is called when target RX operation completes.
 * Called in two scenarios:
 * 1. On STOP condition - RX transfer completed normally (event = I2C_HAL_TARGET_COMPLETE_EVENT_STOP)
 *    This event can also occur as a consequence of a Repeat Start condition when the direction changes.
 * 2. On RX buffer overflow - all bytes received, buffer full (event = I2C_HAL_TARGET_COMPLETE_EVENT_RX_OVERFLOW)
 *
 * Application should process received data and optionally call I2c_Hal_TargetSubmitRxBuffer()
 * to provide new buffer for continued reception.
 *
 * \param[in] targetInstancePtr Pointer to the I2C target instance
 * \param[in] rxBufferPtr Pointer to RX data buffer containing received data
 * \param[in] rxSizeBytes Number of bytes actually received
 * \param[in] event Completion event type (see \ref I2c_Hal_TargetCompleteEventType)
 * \param[in] userArgsPtr User-provided argument pointer
 */
void I2c_Hal_TargetRxCompleteCallback(I2c_Hal_TargetInstanceType *targetInstancePtr, uint8 *rxBufferPtr,
                                      uint32 rxSizeBytes, I2c_Hal_TargetCompleteEventType event, void *userArgsPtr);

/**
 * \brief I2C Target TX start callback.
 *
 * This function is called when target TX operation is about to start.
 * Application can use this callback to prepare for transmitting data.
 *
 * \param[in] targetInstancePtr Pointer to the I2C target instance
 * \param[in] userArgsPtr User-provided argument pointer
 */
void I2c_Hal_TargetTxStartCallback(I2c_Hal_TargetInstanceType *targetInstancePtr, void *userArgsPtr);

/**
 * \brief I2C Target TX complete callback.
 *
 * This function is called when target TX operation completes.
 * Called in two scenarios:
 * 1. On STOP condition - TX transfer completed normally (event = I2C_HAL_TARGET_COMPLETE_EVENT_STOP)
 * 2. On TX buffer underflow - controller requests more data but TX FIFO is empty and no new buffer
 *    has been provided (event = I2C_HAL_TARGET_COMPLETE_EVENT_TX_UNDERFLOW)
 *    In this case, 0x00 bytes are transmitted until a new buffer is submitted or STOP is received.
 *
 * Application can process completion, reuse TX buffer, and optionally call
 * I2c_Hal_TargetSubmitTxBuffer() to provide new buffer for continued transmission.
 *
 * \param[in] targetInstancePtr Pointer to the I2C target instance
 * \param[in] txBufferPtr Pointer to TX data buffer that was transmitted
 * \param[in] txSizeBytes Number of bytes actually transmitted
 * \param[in] event Completion event type (see \ref I2c_Hal_TargetCompleteEventType)
 * \param[in] userArgsPtr User-provided argument pointer
 */
void I2c_Hal_TargetTxCompleteCallback(I2c_Hal_TargetInstanceType *targetInstancePtr, const uint8 *txBufferPtr,
                                      uint32 txSizeBytes, I2c_Hal_TargetCompleteEventType event, void *userArgsPtr);

/**
 * \brief I2C Target error callback.
 *
 * This function is called when an error occurs during target operation.
 * When this callback is invoked:
 * 1. No completion callbacks (TX or RX) are issued for the aborted transfer
 * 2. Both TX and RX FIFOs are flushed
 * 3. The remainingSizeBytes parameter in the transfer status gives the combined
 *    TX + RX count of bytes that were not transferred
 *
 * \param[in] targetInstancePtr Pointer to the I2C target instance
 * \param[in] errorCodeMask Error code bitmask (see \ref I2c_Hal_TransferErrorType)
 * \param[in] userArgsPtr User-provided argument pointer
 */
void I2c_Hal_TargetErrorCallback(I2c_Hal_TargetInstanceType *targetInstancePtr, uint32 errorCodeMask,
                                 void *userArgsPtr);

#ifdef __cplusplus
}
#endif

#endif /* I2C_HAL_H */

/** @} */
