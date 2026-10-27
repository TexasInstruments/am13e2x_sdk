/**
 ******************************************************************************
 * @file    stm32g4xx_hal_spi.h
 * @author  MCD Application Team
 * @brief   Header file of SPI HAL module.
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

/* NOTES on compatibility
   1.   SPI output clock is not one-to-one compatible hence TI_SPI_MCLKDIV2_FREQUENCY_HZ
        STM_SPI_PERIPHERAL_CLOCK_FREQUENCY_HZ needs to be defined
        in the application. The value of this macro should be same
        as that defined in the STM clock tree.
        In TI controller, SPI_SCK = MCLK_DIV2_FREQ / (2 * (1 + CLKDIV) * (1 + SCR))
        CLKDIV = [1, 4] and SCR = [0, 1023].
        Here, MCLK_DIV2_FREQ is specified using TI_SPI_MCLKDIV2_FREQUENCY_HZ
        CLKDIV = (TI_SPI_MCLKDIV2_FREQUENCY_HZ / STM_SPI_PERIPHERAL_CLOCK_FREQUENCY_HZ - 1)
        SCR    = STM_SPI_PERIPHERAL_CLOCK_FREQUENCY_HZ / stm_prescalar - 1
        stm_prescalar is provided at init time.
    2.  SPI_DIRECTION_2LINES_RXONLY value for SPI_InitTypeDef.Direction
        can be used where RX is only required. However, unlike STM, data
        won't be recieved on both the lines.
    3.  Error codes returned from HAL_SPI_GetError will be TI Errors and
        not STM errors.
*/

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef STM32G4xx_HAL_SPI_H
#define STM32G4xx_HAL_SPI_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32g4xx_hal_def.h"
#include "Spi_Hal.h"

#ifndef TI_SPI_MCLKDIV2_FREQUENCY_HZ
#define TI_SPI_MCLKDIV2_FREQUENCY_HZ (100U * 1000U * 1000U)
#endif

#ifndef STM_SPI_PERIPHERAL_CLOCK_FREQUENCY_HZ
#define STM_SPI_PERIPHERAL_CLOCK_FREQUENCY_HZ (25U * 1000U * 1000U)
#endif

typedef uint32_t SPI_TypeDef;

/**
 * @brief  SPI Configuration Structure definition
 */
typedef struct
{
    uint32_t Mode; /*!< Specifies the SPI operating mode.
                        This parameter can be a value of @ref SPI_Mode */

    uint32_t Direction; /*!< Specifies the SPI bidirectional mode state.
                             This parameter can be a value of @ref SPI_Direction */

    uint32_t DataSize; /*!< Specifies the SPI data size.
                            This parameter can be a value of @ref SPI_Data_Size */

    uint32_t CLKPolarity; /*!< Specifies the serial clock steady state.
                               This parameter can be a value of @ref SPI_Clock_Polarity */

    uint32_t CLKPhase; /*!< Specifies the clock active edge for the bit capture.
                            This parameter can be a value of @ref SPI_Clock_Phase */

    uint32_t BaudRatePrescaler; /*!< Specifies the Baud Rate prescaler value which will be
                                     used to configure the transmit and receive SCK clock.
                                     This parameter can be a value of @ref SPI_BaudRate_Prescaler
                                     @note The communication clock is derived from the master
                                     clock. The slave clock does not need to be set. */
    uint32_t TIMode;            /*!< Specifies if the TI mode is enabled or not.
                                   This parameter can be a value of @ref SPI_TI_mode */

    uint32_t FirstBit; /*!< Specifies whether data transfers start from MSB or LSB bit.
                            This parameter can be a value of @ref SPI_MSB_LSB_transmission */
} SPI_InitTypeDef;

/**
 * @brief  HAL SPI State structure definition
 */
typedef enum
{
    HAL_SPI_STATE_RESET      = 0x00U, /*!< Peripheral not Initialized                         */
    HAL_SPI_STATE_READY      = 0x01U, /*!< Peripheral Initialized and ready for use           */
    HAL_SPI_STATE_BUSY       = 0x02U, /*!< an internal process is ongoing                     */
    HAL_SPI_STATE_BUSY_TX    = 0x03U, /*!< Data Transmission process is ongoing               */
    HAL_SPI_STATE_BUSY_RX    = 0x04U, /*!< Data Reception process is ongoing                  */
    HAL_SPI_STATE_BUSY_TX_RX = 0x05U, /*!< Data Transmission and Reception process is ongoing */
    HAL_SPI_STATE_ERROR      = 0x06U, /*!< SPI error state                                    */
    HAL_SPI_STATE_ABORT      = 0x07U  /*!< SPI abort is ongoing                               */
} HAL_SPI_StateTypeDef;

/**
 * @brief  SPI handle Structure definition
 */
typedef struct __SPI_HandleTypeDef
{
    SPI_TypeDef Instance; /*!< SPI registers base address               */

    SPI_InitTypeDef Init; /*!< SPI communication parameters             */

    Spi_Hal_InstanceType TiInstance; /*!< TI Instance             */

    HAL_LockTypeDef Lock; /*!< Locking object                           */

    volatile HAL_SPI_StateTypeDef State; /*!< SPI communication state                  */

    volatile uint32_t ErrorCode; /*!< SPI Error code                           */

#if (USE_HAL_SPI_REGISTER_CALLBACKS == 1U)
    void (*TxCpltCallback)(struct __SPI_HandleTypeDef *hspi);    /*!< SPI Tx Completed callback          */
    void (*RxCpltCallback)(struct __SPI_HandleTypeDef *hspi);    /*!< SPI Rx Completed callback          */
    void (*TxRxCpltCallback)(struct __SPI_HandleTypeDef *hspi);  /*!< SPI TxRx Completed callback        */
    void (*ErrorCallback)(struct __SPI_HandleTypeDef *hspi);     /*!< SPI Error callback                 */
    void (*AbortCpltCallback)(struct __SPI_HandleTypeDef *hspi); /*!< SPI Abort callback                 */
    void (*MspInitCallback)(struct __SPI_HandleTypeDef *hspi);   /*!< SPI Msp Init callback              */
    void (*MspDeInitCallback)(struct __SPI_HandleTypeDef *hspi); /*!< SPI Msp DeInit callback            */
#endif                                                           /* USE_HAL_SPI_REGISTER_CALLBACKS */
} SPI_HandleTypeDef;

#if (USE_HAL_SPI_REGISTER_CALLBACKS == 1U)
/**
 * @brief  HAL SPI Callback ID enumeration definition
 */
typedef enum
{
    HAL_SPI_TX_COMPLETE_CB_ID    = 0x00U, /*!< SPI Tx Completed callback ID         */
    HAL_SPI_RX_COMPLETE_CB_ID    = 0x01U, /*!< SPI Rx Completed callback ID         */
    HAL_SPI_TX_RX_COMPLETE_CB_ID = 0x02U, /*!< SPI TxRx Completed callback ID       */
    HAL_SPI_ERROR_CB_ID          = 0x06U, /*!< SPI Error callback ID                */
    HAL_SPI_ABORT_CB_ID          = 0x07U, /*!< SPI Abort callback ID                */
    HAL_SPI_MSPINIT_CB_ID        = 0x08U, /*!< SPI Msp Init callback ID             */
    HAL_SPI_MSPDEINIT_CB_ID      = 0x09U  /*!< SPI Msp DeInit callback ID           */

} HAL_SPI_CallbackIDTypeDef;

/**
 * @brief  HAL SPI Callback pointer definition
 */
typedef void (*pSPI_CallbackTypeDef)(SPI_HandleTypeDef *hspi); /*!< pointer to an SPI callback function */

#endif /* USE_HAL_SPI_REGISTER_CALLBACKS */

#define HAL_SPI_ERROR_NONE  (0x00000000U) /*!< No error                               */
#define HAL_SPI_ERROR_MODF  (0x00000001U) /*!< MODF error                             */
#define HAL_SPI_ERROR_CRC   (0x00000002U) /*!< CRC error                              */
#define HAL_SPI_ERROR_OVR   (0x00000004U) /*!< OVR error                              */
#define HAL_SPI_ERROR_FRE   (0x00000008U) /*!< FRE error                              */
#define HAL_SPI_ERROR_DMA   (0x00000010U) /*!< DMA transfer error                     */
#define HAL_SPI_ERROR_FLAG  (0x00000020U) /*!< Error on RXNE/TXE/BSY/FTLVL/FRLVL Flag */
#define HAL_SPI_ERROR_ABORT (0x00000040U) /*!< Error during SPI Abort procedure       */
#if (USE_HAL_SPI_REGISTER_CALLBACKS == 1U)
#define HAL_SPI_ERROR_INVALID_CALLBACK (0x00000080U) /*!< Invalid Callback error                 */
#endif                                               /* USE_HAL_SPI_REGISTER_CALLBACKS */

/** @defgroup SPI_Mode SPI Mode
 * @{
 */
#define SPI_MODE_SLAVE  (0x00000000U)
#define SPI_MODE_MASTER (0x00000001U)
/**
 * @}
 */

/** @defgroup SPI_Direction SPI Direction Mode
 * @{
 */
#define SPI_DIRECTION_2LINES        (0x00000000U)
#define SPI_DIRECTION_2LINES_RXONLY (0x00000001U)
#define SPI_DIRECTION_1LINE         (0x00000002U)
/**
 * @}
 */

/** @defgroup SPI_Data_Size SPI Data Size
 * @{
 */
#define SPI_DATASIZE_4BIT  (4U)
#define SPI_DATASIZE_5BIT  (5U)
#define SPI_DATASIZE_6BIT  (6U)
#define SPI_DATASIZE_7BIT  (7U)
#define SPI_DATASIZE_8BIT  (8U)
#define SPI_DATASIZE_9BIT  (9U)
#define SPI_DATASIZE_10BIT (10U)
#define SPI_DATASIZE_11BIT (11U)
#define SPI_DATASIZE_12BIT (12U)
#define SPI_DATASIZE_13BIT (13U)
#define SPI_DATASIZE_14BIT (14U)
#define SPI_DATASIZE_15BIT (15U)
#define SPI_DATASIZE_16BIT (16U)
/**
 * @}
 */

/** @defgroup SPI_Clock_Polarity SPI Clock Polarity
 * @{
 */
#define SPI_POLARITY_LOW  (0x00000000U)
#define SPI_POLARITY_HIGH (0x00000001U)
/**
 * @}
 */

/** @defgroup SPI_Clock_Phase SPI Clock Phase
 * @{
 */
#define SPI_PHASE_1EDGE (0x00000000U)
#define SPI_PHASE_2EDGE (0x00000001U)
/**
 * @}
 */

/** @defgroup SPI_MSB_LSB_transmission SPI MSB LSB Transmission
 * @{
 */
#define SPI_FIRSTBIT_MSB (0x00000000U)
#define SPI_FIRSTBIT_LSB (0x00000001U)
/**
 * @}
 */

/** @defgroup SPI_BaudRate_Prescaler SPI BaudRate Prescaler
 * @{
 * Note: These values are used as direct integer divisors:
 *   SPI_SCK = STM_SPI_PERIPHERAL_CLOCK_FREQUENCY_HZ / BaudRatePrescaler
 * With STM_SPI_PERIPHERAL_CLOCK_FREQUENCY_HZ = 25 MHz:
 *   SPI_BAUDRATEPRESCALER_2    → 12.500 MHz
 *   SPI_BAUDRATEPRESCALER_256  →    ~41.8 kHz
 *   SPI_BAUDRATEPRESCALER_2048 →    ~12.2 kHz  (minimum, SCR = 1023)
 */
#define SPI_BAUDRATEPRESCALER_2    (0x00000002U)
#define SPI_BAUDRATEPRESCALER_4    (0x00000004U)
#define SPI_BAUDRATEPRESCALER_8    (0x00000008U)
#define SPI_BAUDRATEPRESCALER_16   (0x00000016U)
#define SPI_BAUDRATEPRESCALER_32   (0x00000032U)
#define SPI_BAUDRATEPRESCALER_64   (0x00000064U)
#define SPI_BAUDRATEPRESCALER_128  (0x00000128U)
#define SPI_BAUDRATEPRESCALER_256  (0x00000256U)
#define SPI_BAUDRATEPRESCALER_2048 (0x00000800U) /* TI-only extension: ~12.2 kHz @ 25 MHz, SCR=1023 */
/**
 * @}
 */

/** @defgroup SPI_TI_mode SPI TI Mode
 * @{
 */
#define SPI_TIMODE_DISABLE (0x00000000U)
#define SPI_TIMODE_ENABLE  (0x00000001U)
/**
 * @}
 */

#define SPI1 (0x1U)
#define SPI2 (0x2U)
#define SPI3 (0x3U)
#define SPI4 (0x4U)

/** @brief  Checks if SPI Mode parameter is in allowed range.
 * @param  __MODE__ specifies the SPI Mode.
 *         This parameter can be a value of @ref SPI_Mode
 * @retval None
 */
#define IS_SPI_MODE(__MODE__) (((__MODE__) == SPI_MODE_SLAVE) || ((__MODE__) == SPI_MODE_MASTER))

/** @brief  Checks if SPI Direction Mode parameter is in allowed range.
 * @param  __MODE__ specifies the SPI Direction Mode.
 *         This parameter can be a value of @ref SPI_Direction
 * @retval None
 */
#define IS_SPI_DIRECTION(__MODE__)                                                          \
    (((__MODE__) == SPI_DIRECTION_2LINES) || ((__MODE__) == SPI_DIRECTION_2LINES_RXONLY) || \
     ((__MODE__) == SPI_DIRECTION_1LINE))

/** @brief  Checks if SPI Data Size parameter is in allowed range.
 * @param  __DATASIZE__ specifies the SPI Data Size.
 *         This parameter can be a value of @ref SPI_Data_Size
 * @retval None
 */
#define IS_SPI_DATASIZE(__DATASIZE__)                                                    \
    (((__DATASIZE__) == SPI_DATASIZE_16BIT) || ((__DATASIZE__) == SPI_DATASIZE_15BIT) || \
     ((__DATASIZE__) == SPI_DATASIZE_14BIT) || ((__DATASIZE__) == SPI_DATASIZE_13BIT) || \
     ((__DATASIZE__) == SPI_DATASIZE_12BIT) || ((__DATASIZE__) == SPI_DATASIZE_11BIT) || \
     ((__DATASIZE__) == SPI_DATASIZE_10BIT) || ((__DATASIZE__) == SPI_DATASIZE_9BIT) ||  \
     ((__DATASIZE__) == SPI_DATASIZE_8BIT) || ((__DATASIZE__) == SPI_DATASIZE_7BIT) ||   \
     ((__DATASIZE__) == SPI_DATASIZE_6BIT) || ((__DATASIZE__) == SPI_DATASIZE_5BIT) ||   \
     ((__DATASIZE__) == SPI_DATASIZE_4BIT))

/** @brief  Checks if SPI Serial clock steady state parameter is in allowed range.
 * @param  __CPOL__ specifies the SPI serial clock steady state.
 *         This parameter can be a value of @ref SPI_Clock_Polarity
 * @retval None
 */
#define IS_SPI_CPOL(__CPOL__) (((__CPOL__) == SPI_POLARITY_LOW) || ((__CPOL__) == SPI_POLARITY_HIGH))

/** @brief  Checks if SPI Clock Phase parameter is in allowed range.
 * @param  __CPHA__ specifies the SPI Clock Phase.
 *         This parameter can be a value of @ref SPI_Clock_Phase
 * @retval None
 */
#define IS_SPI_CPHA(__CPHA__) (((__CPHA__) == SPI_PHASE_1EDGE) || ((__CPHA__) == SPI_PHASE_2EDGE))

/** @brief  Checks if SPI Baudrate prescaler parameter is in allowed range.
 * @param  __PRESCALER__ specifies the SPI Baudrate prescaler.
 *         This parameter can be a value of @ref SPI_BaudRate_Prescaler
 * @retval None
 */
#define IS_SPI_BAUDRATE_PRESCALER(__PRESCALER__)                                                         \
    (((__PRESCALER__) == SPI_BAUDRATEPRESCALER_2) || ((__PRESCALER__) == SPI_BAUDRATEPRESCALER_4) ||     \
     ((__PRESCALER__) == SPI_BAUDRATEPRESCALER_8) || ((__PRESCALER__) == SPI_BAUDRATEPRESCALER_16) ||    \
     ((__PRESCALER__) == SPI_BAUDRATEPRESCALER_32) || ((__PRESCALER__) == SPI_BAUDRATEPRESCALER_64) ||   \
     ((__PRESCALER__) == SPI_BAUDRATEPRESCALER_128) || ((__PRESCALER__) == SPI_BAUDRATEPRESCALER_256) || \
     ((__PRESCALER__) == SPI_BAUDRATEPRESCALER_2048))

/** @brief  Checks if SPI MSB LSB transmission parameter is in allowed range.
 * @param  __BIT__ specifies the SPI MSB LSB transmission (whether data transfer starts from MSB or LSB bit).
 *         This parameter can be a value of @ref SPI_MSB_LSB_transmission
 * @retval None
 */
#define IS_SPI_FIRST_BIT(__BIT__) (((__BIT__) == SPI_FIRSTBIT_MSB) || ((__BIT__) == SPI_FIRSTBIT_LSB))

/******************************** SPI Instances *******************************/
#define IS_SPI_ALL_INSTANCE(INSTANCE) \
    (((INSTANCE) == SPI1) || ((INSTANCE) == SPI2) || ((INSTANCE) == SPI3) || ((INSTANCE) == SPI4))

HAL_StatusTypeDef HAL_SPI_Init(SPI_HandleTypeDef *hspi);
HAL_StatusTypeDef HAL_SPI_DeInit(SPI_HandleTypeDef *hspi);

void HAL_SPI_MspInit(SPI_HandleTypeDef *hspi);
void HAL_SPI_MspDeInit(SPI_HandleTypeDef *hspi);

/* Callbacks Register/UnRegister functions  ***********************************/
#if (USE_HAL_SPI_REGISTER_CALLBACKS == 1U)
HAL_StatusTypeDef HAL_SPI_RegisterCallback(SPI_HandleTypeDef *hspi, HAL_SPI_CallbackIDTypeDef CallbackID,
                                           pSPI_CallbackTypeDef pCallback);
HAL_StatusTypeDef HAL_SPI_UnRegisterCallback(SPI_HandleTypeDef *hspi, HAL_SPI_CallbackIDTypeDef CallbackID);
#endif /* USE_HAL_SPI_REGISTER_CALLBACKS */

HAL_StatusTypeDef HAL_SPI_Transmit(SPI_HandleTypeDef *hspi, const uint8_t *pData, uint16_t Size, uint32_t Timeout);
HAL_StatusTypeDef HAL_SPI_Receive(SPI_HandleTypeDef *hspi, uint8_t *pData, uint16_t Size, uint32_t Timeout);
HAL_StatusTypeDef HAL_SPI_TransmitReceive(SPI_HandleTypeDef *hspi, const uint8_t *pTxData, uint8_t *pRxData,
                                          uint16_t Size, uint32_t Timeout);
HAL_StatusTypeDef HAL_SPI_Transmit_IT(SPI_HandleTypeDef *hspi, const uint8_t *pData, uint16_t Size);
HAL_StatusTypeDef HAL_SPI_Receive_IT(SPI_HandleTypeDef *hspi, uint8_t *pData, uint16_t Size);
HAL_StatusTypeDef HAL_SPI_TransmitReceive_IT(SPI_HandleTypeDef *hspi, const uint8_t *pTxData, uint8_t *pRxData,
                                             uint16_t Size);
/* TODO */
HAL_StatusTypeDef HAL_SPI_Transmit_DMA(SPI_HandleTypeDef *hspi, const uint8_t *pData, uint16_t Size);
/* TODO */
HAL_StatusTypeDef HAL_SPI_Receive_DMA(SPI_HandleTypeDef *hspi, uint8_t *pData, uint16_t Size);
/* TODO */
HAL_StatusTypeDef HAL_SPI_TransmitReceive_DMA(SPI_HandleTypeDef *hspi, const uint8_t *pTxData, uint8_t *pRxData,
                                              uint16_t Size);
/* TODO */
HAL_StatusTypeDef HAL_SPI_DMAPause(SPI_HandleTypeDef *hspi);
/* TODO */
HAL_StatusTypeDef HAL_SPI_DMAResume(SPI_HandleTypeDef *hspi);
/* TODO */
HAL_StatusTypeDef HAL_SPI_DMAStop(SPI_HandleTypeDef *hspi);

HAL_StatusTypeDef HAL_SPI_Abort(SPI_HandleTypeDef *hspi);
HAL_StatusTypeDef HAL_SPI_Abort_IT(SPI_HandleTypeDef *hspi);

void HAL_SPI_IRQHandler(SPI_HandleTypeDef *hspi);
void HAL_SPI_TxCpltCallback(SPI_HandleTypeDef *hspi);
void HAL_SPI_RxCpltCallback(SPI_HandleTypeDef *hspi);
void HAL_SPI_TxRxCpltCallback(SPI_HandleTypeDef *hspi);
void HAL_SPI_ErrorCallback(SPI_HandleTypeDef *hspi);
void HAL_SPI_AbortCpltCallback(SPI_HandleTypeDef *hspi);

HAL_SPI_StateTypeDef HAL_SPI_GetState(const SPI_HandleTypeDef *hspi);
uint32_t             HAL_SPI_GetError(const SPI_HandleTypeDef *hspi);

#ifdef __cplusplus
}
#endif

#endif /* STM32G4xx_HAL_SPI_H */
