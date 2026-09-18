/**
 ******************************************************************************
 * @file    stm32g4xx_hal_uart.h
 * @author  MCD Application Team
 * @brief   Header file of UART HAL module.
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2019 STMicroelectronics.
 * All rights reserved.
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 * If no LICENSE file comes with this software, it is provided AS-IS.
 *
 ******************************************************************************
 */

/*
 * Copyright (c) 2025, Texas Instruments Incorporated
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

/*
    Notes on compatibility:
        - HAL_UART_ErrorCallback is not supported.
*/

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef STM32G4xx_HAL_UART_H
#define STM32G4xx_HAL_UART_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32g4xx_hal_def.h"
#include "Uart_Hal.h"

#define USART1 ((USART_TypeDef)0x1)
#define USART2 ((USART_TypeDef)0x2)
#define USART3 ((USART_TypeDef)0x3)
#define UART4  ((USART_TypeDef)0x4)
#define UART5  ((USART_TypeDef)0x5)

/** @defgroup UART_State_Definition UART State Code Definition
 * @{
 */
#define HAL_UART_STATE_RESET                         \
    (0x00000000U) /*!< Peripheral is not initialized \
                     Value is allowed for gState and RxState */
#define HAL_UART_STATE_READY                                    \
    (0x00000020U) /*!< Peripheral Initialized and ready for use \
                     Value is allowed for gState and RxState */
#define HAL_UART_STATE_BUSY                           \
    (0x00000024U) /*!< an internal process is ongoing \
                     Value is allowed for gState only */
#define HAL_UART_STATE_BUSY_TX                              \
    (0x00000021U) /*!< Data Transmission process is ongoing \
                     Value is allowed for gState only */
#define HAL_UART_STATE_BUSY_RX                           \
    (0x00000022U) /*!< Data Reception process is ongoing \
                     Value is allowed for RxState only */
#define HAL_UART_STATE_BUSY_TX_RX                                                  \
    (0x00000023U) /*!< Data Transmission and Reception process is ongoing          \
                     Not to be used for neither gState nor RxState.Value is result \
                     of combination (Or) between gState and RxState values */
#define HAL_UART_STATE_TIMEOUT       \
    (0x000000A0U) /*!< Timeout state \
                     Value is allowed for gState only */
#define HAL_UART_STATE_ERROR \
    (0x000000E0U) /*!< Error \
                     Value is allowed for gState only */
/**
 * @}
 */

/** @defgroup UARTEx_Word_Length UARTEx Word Length
 * @{
 */
#define UART_WORDLENGTH_7B 0x00000001U /*!< 7-bit long UART frame */
#define UART_WORDLENGTH_8B 0x00000002U /*!< 8-bit long UART frame */
/**
 * @}
 */

/** @defgroup UART_Stop_Bits   UART Number of Stop Bits
 * @{
 */
#define UART_STOPBITS_1 0x00000001U /*!< UART frame with 1 stop bit    */
#define UART_STOPBITS_2 0x00000002U /*!< UART frame with 2 stop bits   */
/**
 * @}
 */

/** @defgroup UART_Parity  UART Parity
 * @{
 */
#define UART_PARITY_NONE 0x00000000U /*!< No parity   */
#define UART_PARITY_EVEN 0x00000001U /*!< Even parity */
#define UART_PARITY_ODD  0x00000002U /*!< Odd parity  */
/**
 * @}
 */

/** @defgroup UART_Mode UART Transfer Mode
 * @{
 */
#define UART_MODE_TX_RX 0x00000000U /*!< RX and TX mode */
#define UART_MODE_RX    0x00000001U /*!< RX mode        */
#define UART_MODE_TX    0x00000002U /*!< TX mode        */
/**
 * @}
 */

/** @defgroup UART_Over_Sampling UART Over Sampling
 * @{
 */
#define UART_OVERSAMPLING_16 0x00000000U /*!< Oversampling by 16 */
#define UART_OVERSAMPLING_8  0x00000001U /*!< Oversampling by 8  */
/**
 * @}
 */

/** @defgroup UART_OneBit_Sampling UART One Bit Sampling Method
 * @{
 */
#define UART_ONE_BIT_SAMPLE_DISABLE 0x00000000U /*!< One-bit sampling disable */
#define UART_ONE_BIT_SAMPLE_ENABLE  0x00000001U /*!< One-bit sampling enable  */
/**
 * @}
 */

/** @defgroup UARTEx_FIFO_mode UARTEx FIFO mode
 * @brief    UART FIFO mode
 * @{
 */
#define UART_FIFOMODE_DISABLE 0x00000000U /*!< FIFO mode disable */
#define UART_FIFOMODE_ENABLE  0x00000001U /*!< FIFO mode enable  */
/**
 * @}
 */

/** @defgroup UART_Error_Definition   UART Error Definition
 * @{
 */
#define HAL_UART_ERROR_NONE (0x00000000U) /*!< No error                */
#define HAL_UART_ERROR_PE   (0x00000001U) /*!< Parity error            */
#define HAL_UART_ERROR_NE   (0x00000002U) /*!< Noise error             */
#define HAL_UART_ERROR_FE   (0x00000004U) /*!< Frame error             */
#define HAL_UART_ERROR_ORE  (0x00000008U) /*!< Overrun error           */
#define HAL_UART_ERROR_DMA  (0x00000010U) /*!< DMA transfer error      */
#define HAL_UART_ERROR_RTO  (0x00000020U) /*!< Receiver Timeout error  */

#if (USE_HAL_UART_REGISTER_CALLBACKS == 1)
#define HAL_UART_ERROR_INVALID_CALLBACK (0x00000040U) /*!< Invalid Callback error  */
#endif                                                /* USE_HAL_UART_REGISTER_CALLBACKS */
/**
 * @}
 */

#define IS_UART_INSTANCE(__INSTANCE__)                                                         \
    (((__INSTANCE__) == USART1) || ((__INSTANCE__) == USART2) || ((__INSTANCE__) == USART3) || \
     ((__INSTANCE__) == UART4) || ((__INSTANCE__) == UART5))

/** @brief  Check UART Baud rate.
 * @param  __BAUDRATE__ Baudrate specified by the user.
 * @retval SET (__BAUDRATE__ is valid) or RESET (__BAUDRATE__ is invalid)
 */
#define IS_UART_BAUDRATE(__BAUDRATE__) ((__BAUDRATE__) < 18750001U)

/**
 * @brief Ensure that UART frame length is valid.
 * @param __LENGTH__ UART frame length.
 * @retval SET (__LENGTH__ is valid) or RESET (__LENGTH__ is invalid)
 */
#define IS_UART_WORD_LENGTH(__LENGTH__) (((__LENGTH__) == UART_WORDLENGTH_7B) || ((__LENGTH__) == UART_WORDLENGTH_8B))

/**
 * @brief Ensure that UART frame number of stop bits is valid.
 * @param __STOPBITS__ UART frame number of stop bits.
 * @retval SET (__STOPBITS__ is valid) or RESET (__STOPBITS__ is invalid)
 */
#define IS_UART_STOPBITS(__STOPBITS__) (((__STOPBITS__) == UART_STOPBITS_1) || ((__STOPBITS__) == UART_STOPBITS_2))

/**
 * @brief Ensure that UART frame sampling is valid.
 * @param __ONEBIT__ UART frame sampling.
 * @retval SET (__ONEBIT__ is valid) or RESET (__ONEBIT__ is invalid)
 */
#define IS_UART_ONE_BIT_SAMPLE(__ONEBIT__) \
    (((__ONEBIT__) == UART_ONE_BIT_SAMPLE_DISABLE) || ((__ONEBIT__) == UART_ONE_BIT_SAMPLE_ENABLE))

/**
 * @brief Ensure that UART frame parity is valid.
 * @param __PARITY__ UART frame parity.
 * @retval SET (__PARITY__ is valid) or RESET (__PARITY__ is invalid)
 */
#define IS_UART_PARITY(__PARITY__) \
    (((__PARITY__) == UART_PARITY_NONE) || ((__PARITY__) == UART_PARITY_EVEN) || ((__PARITY__) == UART_PARITY_ODD))

/**
 * @brief Ensure that UART communication mode is valid.
 * @param __MODE__ UART communication mode.
 * @retval SET (__MODE__ is valid) or RESET (__MODE__ is invalid)
 */
#define IS_UART_MODE(__MODE__) \
    (((__MODE__) == UART_MODE_TX_RX) || ((__MODE__) == UART_MODE_RX) || ((__MODE__) == UART_MODE_TX))

/**
 * @brief Ensure that UART oversampling is valid.
 * @param __SAMPLING__ UART oversampling.
 * @retval SET (__SAMPLING__ is valid) or RESET (__SAMPLING__ is invalid)
 */
#define IS_UART_OVERSAMPLING(__SAMPLING__) \
    (((__SAMPLING__) == UART_OVERSAMPLING_16) || ((__SAMPLING__) == UART_OVERSAMPLING_8))

typedef uint32_t USART_TypeDef;

/**
 * @brief HAL UART State definition
 * @note  HAL UART State value is a combination of 2 different substates:
 *        gState and RxState (see @ref UART_State_Definition).
 *        - gState contains UART state information related to global Handle management
 *          and also information related to Tx operations.
 *          gState value coding follow below described bitmap :
 *          b7-b6  Error information
 *             00 : No Error
 *             01 : (Not Used)
 *             10 : Timeout
 *             11 : Error
 *          b5     Peripheral initialization status
 *             0  : Reset (Peripheral not initialized)
 *             1  : Init done (Peripheral initialized. HAL UART Init function already called)
 *          b4-b3  (not used)
 *             xx : Should be set to 00
 *          b2     Intrinsic process state
 *             0  : Ready
 *             1  : Busy (Peripheral busy with some configuration or internal operations)
 *          b1     (not used)
 *             x  : Should be set to 0
 *          b0     Tx state
 *             0  : Ready (no Tx operation ongoing)
 *             1  : Busy (Tx operation ongoing)
 *        - RxState contains information related to Rx operations.
 *          RxState value coding follow below described bitmap :
 *          b7-b6  (not used)
 *             xx : Should be set to 00
 *          b5     Peripheral initialization status
 *             0  : Reset (Peripheral not initialized)
 *             1  : Init done (Peripheral initialized)
 *          b4-b2  (not used)
 *            xxx : Should be set to 000
 *          b1     Rx state
 *             0  : Ready (no Rx operation ongoing)
 *             1  : Busy (Rx operation ongoing)
 *          b0     (not used)
 *             x  : Should be set to 0.
 */
typedef uint32_t HAL_UART_StateTypeDef;

typedef struct
{
    uint32_t BaudRate; /*!< This member configures the UART communication baud rate. */

    uint32_t WordLength; /*!< Specifies the number of data bits transmitted or received in a frame.
                              This parameter can be a value of @ref UARTEx_Word_Length. */

    uint32_t StopBits; /*!< Specifies the number of stop bits transmitted.
                            This parameter can be a value of @ref UART_Stop_Bits. */

    uint32_t Parity; /*!< Specifies the parity mode.
                          This parameter can be a value of @ref UART_Parity
                          @note When parity is enabled, the computed parity is inserted
                                at the MSB position of the transmitted data (9th bit when
                                the word length is set to 9 data bits; 8th bit when the
                                word length is set to 8 data bits). */

    uint32_t Mode; /*!< Specifies whether the Receive or Transmit mode is enabled or disabled.
                        This parameter can be a value of @ref UART_Mode. */

    uint32_t OverSampling; /*!< Specifies whether the Over sampling 8 is enabled or disabled,
                                to achieve higher speed (up to f_PCLK/8).
                                This parameter can be a value of @ref UART_Over_Sampling. */

    uint32_t OneBitSampling; /*!< Specifies whether a single sample or three samples' majority vote is selected.
                                  Selecting the single sample method increases the receiver tolerance to clock
                                  deviations. This parameter can be a value of @ref UART_OneBit_Sampling. */
} UART_InitTypeDef;

/**
 * @brief  UART handle Structure definition
 */
typedef struct __UART_HandleTypeDef
{
    USART_TypeDef Instance; /*!< UART registers base address        */

    UART_InitTypeDef Init; /*!< UART communication parameters      */

    Uart_Hal_InstanceType TiUartInstanceHandle;

    HAL_LockTypeDef Lock; /*!< Locking object                     */

    volatile HAL_UART_StateTypeDef gState; /*!< UART state information related to global Handle management
                                            and also related to Tx operations. This parameter
                                            can be a value of @ref HAL_UART_StateTypeDef */

    volatile HAL_UART_StateTypeDef RxState; /*!< UART state information related to Rx operations. This
                                             parameter can be a value of @ref HAL_UART_StateTypeDef */

    volatile uint32_t ErrorCode; /*!< UART Error code                    */

#if (USE_HAL_UART_REGISTER_CALLBACKS == 1)
    void (*TxCpltCallback)(struct __UART_HandleTypeDef *huart);            /*!< UART Tx Complete Callback             */
    void (*RxCpltCallback)(struct __UART_HandleTypeDef *huart);            /*!< UART Rx Complete Callback             */
    void (*ErrorCallback)(struct __UART_HandleTypeDef *huart);             /*!< UART Error Callback                   */
    void (*AbortCpltCallback)(struct __UART_HandleTypeDef *huart);         /*!< UART Abort Complete Callback          */
    void (*AbortTransmitCpltCallback)(struct __UART_HandleTypeDef *huart); /*!< UART Abort Transmit Complete Callback */
    void (*AbortReceiveCpltCallback)(struct __UART_HandleTypeDef *huart);  /*!< UART Abort Receive Complete Callback  */
    void (*MspInitCallback)(struct __UART_HandleTypeDef *huart);           /*!< UART Msp Init callback                */
    void (*MspDeInitCallback)(struct __UART_HandleTypeDef *huart);         /*!< UART Msp DeInit callback              */
#endif                                                                     /* USE_HAL_UART_REGISTER_CALLBACKS */

} UART_HandleTypeDef;

#if (USE_HAL_UART_REGISTER_CALLBACKS == 1)
/**
 * @brief  HAL UART Callback ID enumeration definition
 */
typedef enum
{
    HAL_UART_TX_COMPLETE_CB_ID             = 0x01U, /*!< UART Tx Complete Callback ID             */
    HAL_UART_RX_COMPLETE_CB_ID             = 0x03U, /*!< UART Rx Complete Callback ID             */
    HAL_UART_ERROR_CB_ID                   = 0x04U, /*!< UART Error Callback ID                   */
    HAL_UART_ABORT_COMPLETE_CB_ID          = 0x05U, /*!< UART Abort Complete Callback ID          */
    HAL_UART_ABORT_TRANSMIT_COMPLETE_CB_ID = 0x06U, /*!< UART Abort Transmit Complete Callback ID */
    HAL_UART_ABORT_RECEIVE_COMPLETE_CB_ID  = 0x07U, /*!< UART Abort Receive Complete Callback ID  */

    HAL_UART_MSPINIT_CB_ID   = 0x0BU, /*!< UART MspInit callback ID                 */
    HAL_UART_MSPDEINIT_CB_ID = 0x0CU  /*!< UART MspDeInit callback ID               */

} HAL_UART_CallbackIDTypeDef;

/**
 * @brief  HAL UART Callback pointer definition
 */
typedef void (*pUART_CallbackTypeDef)(UART_HandleTypeDef *huart); /*!< pointer to an UART callback function */
typedef void (*pUART_RxEventCallbackTypeDef)(
    struct __UART_HandleTypeDef *huart, uint16_t Pos); /*!< pointer to a UART Rx Event specific callback function */

#endif /* USE_HAL_UART_REGISTER_CALLBACKS */

HAL_StatusTypeDef HAL_UART_Init(UART_HandleTypeDef *huart);
HAL_StatusTypeDef HAL_UART_DeInit(UART_HandleTypeDef *huart);
void              HAL_UART_MspInit(UART_HandleTypeDef *huart);
void              HAL_UART_MspDeInit(UART_HandleTypeDef *huart);

/* Callbacks Register/UnRegister functions  ***********************************/
#if (USE_HAL_UART_REGISTER_CALLBACKS == 1)
HAL_StatusTypeDef HAL_UART_RegisterCallback(UART_HandleTypeDef *huart, HAL_UART_CallbackIDTypeDef CallbackID,
                                            pUART_CallbackTypeDef pCallback);
HAL_StatusTypeDef HAL_UART_UnRegisterCallback(UART_HandleTypeDef *huart, HAL_UART_CallbackIDTypeDef CallbackID);

#endif /* USE_HAL_UART_REGISTER_CALLBACKS */

/* IO operation functions *****************************************************/
HAL_StatusTypeDef HAL_UART_Transmit(UART_HandleTypeDef *huart, const uint8_t *pData, uint16_t Size, uint32_t Timeout);
HAL_StatusTypeDef HAL_UART_Receive(UART_HandleTypeDef *huart, uint8_t *pData, uint16_t Size, uint32_t Timeout);
HAL_StatusTypeDef HAL_UART_Transmit_IT(UART_HandleTypeDef *huart, const uint8_t *pData, uint16_t Size);
HAL_StatusTypeDef HAL_UART_Receive_IT(UART_HandleTypeDef *huart, uint8_t *pData, uint16_t Size);
HAL_StatusTypeDef HAL_UART_Transmit_DMA(UART_HandleTypeDef *huart, const uint8_t *pData, uint16_t Size);
HAL_StatusTypeDef HAL_UART_Receive_DMA(UART_HandleTypeDef *huart, uint8_t *pData, uint16_t Size);

HAL_StatusTypeDef HAL_UART_Abort(UART_HandleTypeDef *huart);
HAL_StatusTypeDef HAL_UART_AbortTransmit(UART_HandleTypeDef *huart);
HAL_StatusTypeDef HAL_UART_AbortReceive(UART_HandleTypeDef *huart);
HAL_StatusTypeDef HAL_UART_Abort_IT(UART_HandleTypeDef *huart);
HAL_StatusTypeDef HAL_UART_AbortTransmit_IT(UART_HandleTypeDef *huart);
HAL_StatusTypeDef HAL_UART_AbortReceive_IT(UART_HandleTypeDef *huart);

void HAL_UART_IRQHandler(UART_HandleTypeDef *huart);
void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart);
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart);
void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart);
void HAL_UART_AbortCpltCallback(UART_HandleTypeDef *huart);
void HAL_UART_AbortTransmitCpltCallback(UART_HandleTypeDef *huart);
void HAL_UART_AbortReceiveCpltCallback(UART_HandleTypeDef *huart);

HAL_UART_StateTypeDef HAL_UART_GetState(const UART_HandleTypeDef *huart);
uint32_t              HAL_UART_GetError(const UART_HandleTypeDef *huart);

#ifdef __cplusplus
}
#endif

#endif /* STM32G4xx_HAL_UART_H */
