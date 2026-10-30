/**
 ******************************************************************************
 * @file    stm32g4xx_hal_dma.h
 * @author  MCD Application Team
 * @brief   Header file of DMA HAL module.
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

/* Notes on compatibility with TI AM13E2xx:

- MACRO value have been changed to not tie them to STM32G4 HW specific values
- DMA_InitTypeDef::Priority is not used
- DMA2 does not support circular mode, it is only supported in DMA1.
- HAL_DMA_Init can return error for TI AM13E2xx unsupported config.
- DMAMUX is not supported
    -  DMA_HandleTypeDef::DMAmuxChannel, DMA_HandleTypeDef::DMAmuxChannelStatus,
        DMA_HandleTypeDef::DMAmuxChannelStatusMask, DMA_HandleTypeDef::DMAmuxRequestGen,
        DMA_HandleTypeDef::DMAmuxRequestGenStatus and DMA_HandleTypeDef::DMAmuxRequestGenStatusMask
        are not used.
- For TI AM13E2xx devices, there is only one interrupt for the DMA. Application should call
  TI_HAL_DMAx_IRQHandler instead of calling HAL_DMA_IRQHandler.
- Request must match the trigger defined by the TI AM13E2xx device and this is not compatible to STM32G4.
*/

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __STM32G4xx_HAL_DMA_H
#define __STM32G4xx_HAL_DMA_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32g4xx_hal_def.h"
#include "dl_dma.h"

/** @addtogroup STM32G4xx_HAL_Driver
 * @{
 */

/** @addtogroup DMA
 * @{
 */

/* Exported types ------------------------------------------------------------*/
/** @defgroup DMA_Exported_Types DMA Exported Types
 * @{
 */

/**
 * @brief  DMA Configuration Structure definition
 */
typedef uint32_t DMA_Channel_TypeDef;

typedef struct
{
    uint32_t Request; /*!< Specifies the request selected for the specified channel.
                           This parameter can be a value of @ref DMA_request */

    uint32_t Direction; /*!< Specifies if the data will be transferred from memory to peripheral,
                             from memory to memory or from peripheral to memory.
                             This parameter can be a value of @ref DMA_Data_transfer_direction */

    uint32_t PeriphInc; /*!< Specifies whether the Peripheral address register should be incremented or not.
                             This parameter can be a value of @ref DMA_Peripheral_incremented_mode */

    uint32_t MemInc; /*!< Specifies whether the memory address register should be incremented or not.
                          This parameter can be a value of @ref DMA_Memory_incremented_mode */

    uint32_t PeriphDataAlignment; /*!< Specifies the Peripheral data width.
                                       This parameter can be a value of @ref DMA_Peripheral_data_size */

    uint32_t MemDataAlignment; /*!< Specifies the Memory data width.
                                    This parameter can be a value of @ref DMA_Memory_data_size */

    uint32_t Mode; /*!< Specifies the operation mode of the DMAy Channelx.
                        This parameter can be a value of @ref DMA_mode
                        @note The circular buffer mode cannot be used if the memory-to-memory
                              data transfer is configured on the selected Channel */

    uint32_t Priority; /*!< Specifies the software priority for the DMAy Channelx.
                            This parameter can be a value of @ref DMA_Priority_level */
} DMA_InitTypeDef;

/**
 * @brief  HAL DMA State structures definition
 */
typedef enum
{
    HAL_DMA_STATE_RESET   = 0x00U, /*!< DMA not yet initialized or disabled    */
    HAL_DMA_STATE_READY   = 0x01U, /*!< DMA initialized and ready for use      */
    HAL_DMA_STATE_BUSY    = 0x02U, /*!< DMA process is ongoing                 */
    HAL_DMA_STATE_TIMEOUT = 0x03U, /*!< DMA timeout state                     */
} HAL_DMA_StateTypeDef;

/**
 * @brief  HAL DMA Error Code structure definition
 */
typedef enum
{
    HAL_DMA_FULL_TRANSFER = 0x00U, /*!< Full transfer     */
    HAL_DMA_HALF_TRANSFER = 0x01U, /*!< Half Transfer     */
    HAL_DMA_NONE          = 0x02U
} HAL_DMA_LevelCompleteTypeDef;

/**
 * @brief  HAL DMA Callback ID structure definition
 */
typedef enum
{
    HAL_DMA_XFER_CPLT_CB_ID     = 0x00U, /*!< Full transfer     */
    HAL_DMA_XFER_HALFCPLT_CB_ID = 0x01U, /*!< Half transfer     */
    HAL_DMA_XFER_ERROR_CB_ID    = 0x02U, /*!< Error             */
    HAL_DMA_XFER_ABORT_CB_ID    = 0x03U, /*!< Abort             */
    HAL_DMA_XFER_ALL_CB_ID      = 0x04U  /*!< All               */

} HAL_DMA_CallbackIDTypeDef;

/**
 * @brief  DMA handle Structure definition
 */
typedef struct __DMA_HandleTypeDef
{
    DMA_Channel_TypeDef *Instance; /*!< Register base address                */

    DMA_InitTypeDef Init; /*!< DMA communication parameters         */

    HAL_LockTypeDef Lock; /*!< DMA locking object                   */

    volatile HAL_DMA_StateTypeDef State; /*!< DMA transfer state                   */

    void (*XferCpltCallback)(struct __DMA_HandleTypeDef *hdma); /*!< DMA transfer complete callback       */

    void (*XferHalfCpltCallback)(struct __DMA_HandleTypeDef *hdma); /*!< DMA Half transfer complete callback  */

    void (*XferErrorCallback)(struct __DMA_HandleTypeDef *hdma); /*!< DMA transfer error callback          */

    void (*XferAbortCallback)(struct __DMA_HandleTypeDef *hdma); /*!< DMA transfer abort callback          */

    volatile uint32_t ErrorCode; /*!< DMA Error code                       */

} DMA_HandleTypeDef;
/**
 * @}
 */

/* Exported constants --------------------------------------------------------*/

/** @defgroup DMA_Exported_Constants DMA Exported Constants
 * @{
 */

/** @defgroup DMA_Error_Code DMA Error Code
 * @{
 */
#define HAL_DMA_ERROR_NONE          0x00000000U /*!< No error                              */
#define HAL_DMA_ERROR_TE            0x00000001U /*!< Transfer error                        */
#define HAL_DMA_ERROR_NO_XFER       0x00000004U /*!< Abort requested with no Xfer ongoing  */
#define HAL_DMA_ERROR_TIMEOUT       0x00000020U /*!< Timeout error                         */
#define HAL_DMA_ERROR_NOT_SUPPORTED 0x00000100U /*!< Not supported mode                    */
#define HAL_DMA_ERROR_SYNC          0x00000200U /*!< DMAMUX sync overrun  error              */
#define HAL_DMA_ERROR_REQGEN        0x00000400U /*!< DMAMUX request generator overrun  error */
/**
 * @}
 */

/** @defgroup DMA_request DMA request
 * @{
 */
#define DMA_REQUEST_MEM2MEM 0U /*!< memory to memory transfer   */

/**
 * @}
 */

/** @defgroup DMA_Data_transfer_direction DMA Data transfer direction
 * @{
 */
#define DMA_PERIPH_TO_MEMORY 0x00000000U /*!< Peripheral to memory direction */
#define DMA_MEMORY_TO_PERIPH 0x00000001U /*!< Memory to peripheral direction */
#define DMA_MEMORY_TO_MEMORY 0x00000002U /*!< Memory to memory direction     */
/**
 * @}
 */

/** @defgroup DMA_Peripheral_incremented_mode DMA Peripheral incremented mode
 * @{
 */
#define DMA_PINC_ENABLE  0x00000001U /*!< Peripheral increment mode Enable */
#define DMA_PINC_DISABLE 0x00000000U /*!< Peripheral increment mode Disable */
/**
 * @}
 */

/** @defgroup DMA_Memory_incremented_mode DMA Memory incremented mode
 * @{
 */
#define DMA_MINC_ENABLE  0x00000001U /*!< Memory increment mode Enable  */
#define DMA_MINC_DISABLE 0x00000000U /*!< Memory increment mode Disable */
/**
 * @}
 */

/** @defgroup DMA_Peripheral_data_size DMA Peripheral data size
 * @{
 */
#define DMA_PDATAALIGN_BYTE     DL_DMA_WIDTH_BYTE      /*!< Peripheral data alignment : Byte     */
#define DMA_PDATAALIGN_HALFWORD DL_DMA_WIDTH_HALF_WORD /*!< Peripheral data alignment : HalfWord */
#define DMA_PDATAALIGN_WORD     DL_DMA_WIDTH_WORD      /*!< Peripheral data alignment : Word     */
/**
 * @}
 */

/** @defgroup DMA_Memory_data_size DMA Memory data size
 * @{
 */
#define DMA_MDATAALIGN_BYTE     DL_DMA_WIDTH_BYTE      /*!< Memory data alignment : Byte     */
#define DMA_MDATAALIGN_HALFWORD DL_DMA_WIDTH_HALF_WORD /*!< Memory data alignment : HalfWord */
#define DMA_MDATAALIGN_WORD     DL_DMA_WIDTH_WORD      /*!< Memory data alignment : Word     */
/**
 * @}
 */

/** @defgroup DMA_mode DMA mode
 * @{
 */
#define DMA_NORMAL   0x00000000U /*!< Normal mode                  */
#define DMA_CIRCULAR 0x00000001U /*!< Circular mode                */
/**
 * @}
 */

/** @defgroup DMA_Priority_level DMA Priority level
 * @{
 */
#define DMA_PRIORITY_LOW       0x00000000U /*!< Priority level : Low       */
#define DMA_PRIORITY_MEDIUM    0x00000001U /*!< Priority level : Medium    */
#define DMA_PRIORITY_HIGH      0x00000002U /*!< Priority level : High      */
#define DMA_PRIORITY_VERY_HIGH 0x00000003U /*!< Priority level : Very_High */
/**
 * @}
 */

/**
 * @}
 */

/* Exported functions --------------------------------------------------------*/

/** @addtogroup DMA_Exported_Functions
 * @{
 */

/** @addtogroup DMA_Exported_Functions_Group1
 * @{
 */
/* Initialization and de-initialization functions *****************************/
HAL_StatusTypeDef HAL_DMA_Init(DMA_HandleTypeDef *hdma);
HAL_StatusTypeDef HAL_DMA_DeInit(DMA_HandleTypeDef *hdma);
/**
 * @}
 */

/** @addtogroup DMA_Exported_Functions_Group2
 * @{
 */
/* IO operation functions *****************************************************/
HAL_StatusTypeDef HAL_DMA_Start(DMA_HandleTypeDef *hdma, uint32_t SrcAddress, uint32_t DstAddress, uint32_t DataLength);
HAL_StatusTypeDef HAL_DMA_Start_IT(DMA_HandleTypeDef *hdma, uint32_t SrcAddress, uint32_t DstAddress,
                                   uint32_t DataLength);
HAL_StatusTypeDef HAL_DMA_Abort(DMA_HandleTypeDef *hdma);
HAL_StatusTypeDef HAL_DMA_Abort_IT(DMA_HandleTypeDef *hdma);
HAL_StatusTypeDef HAL_DMA_PollForTransfer(DMA_HandleTypeDef *hdma, HAL_DMA_LevelCompleteTypeDef CompleteLevel,
                                          uint32_t Timeout);
HAL_StatusTypeDef HAL_DMA_RegisterCallback(DMA_HandleTypeDef *hdma, HAL_DMA_CallbackIDTypeDef CallbackID,
                                           void (*pCallback)(DMA_HandleTypeDef *_hdma));
HAL_StatusTypeDef HAL_DMA_UnRegisterCallback(DMA_HandleTypeDef *hdma, HAL_DMA_CallbackIDTypeDef CallbackID);

/**
 * @}
 */

/** @addtogroup DMA_Exported_Functions_Group3
 * @{
 */
/* Peripheral State and Error functions ***************************************/
HAL_DMA_StateTypeDef HAL_DMA_GetState(DMA_HandleTypeDef *hdma);
uint32_t             HAL_DMA_GetError(DMA_HandleTypeDef *hdma);
/**
 * @}
 */

void TI_HAL_DMAx_IRQHandler();

/**
 * @}
 */

/* Private macros ------------------------------------------------------------*/
/** @defgroup DMA_Private_Macros DMA Private Macros
 * @{
 */
#define DMA_CHANNEL_COUNT (12U)

#define DMA1_Channel1 ((DMA_Channel_TypeDef *)0x0)
#define DMA1_Channel2 ((DMA_Channel_TypeDef *)0x1)
#define DMA1_Channel3 ((DMA_Channel_TypeDef *)0x2)
#define DMA1_Channel4 ((DMA_Channel_TypeDef *)0x3)
#define DMA1_Channel5 ((DMA_Channel_TypeDef *)0x4)
#define DMA1_Channel6 ((DMA_Channel_TypeDef *)0x5)
/*
 There are only 6 channels

#define DMA1_Channel7       (0xXX)
#define DMA1_Channel8       (0xXX)
*/
#define DMA2_Channel1 ((DMA_Channel_TypeDef *)0x6)
#define DMA2_Channel2 ((DMA_Channel_TypeDef *)0x7)
#define DMA2_Channel3 ((DMA_Channel_TypeDef *)0x8)
#define DMA2_Channel4 ((DMA_Channel_TypeDef *)0x9)
#define DMA2_Channel5 ((DMA_Channel_TypeDef *)0xA)
#define DMA2_Channel6 ((DMA_Channel_TypeDef *)0xB)
/*
 There are only 6 channels

#define DMA2_Channel7       (0xXX)
#define DMA2_Channel8       (0xXX)
*/

#define IS_DMA_DIRECTION(DIRECTION)                                                    \
    (((DIRECTION) == DMA_PERIPH_TO_MEMORY) || ((DIRECTION) == DMA_MEMORY_TO_PERIPH) || \
     ((DIRECTION) == DMA_MEMORY_TO_MEMORY))

#define IS_DMA_BUFFER_SIZE(SIZE) (((SIZE) >= 0x1U) && ((SIZE) < 0x40000U))

#define IS_DMA_PERIPHERAL_INC_STATE(STATE) (((STATE) == DMA_PINC_ENABLE) || ((STATE) == DMA_PINC_DISABLE))

#define IS_DMA_MEMORY_INC_STATE(STATE) (((STATE) == DMA_MINC_ENABLE) || ((STATE) == DMA_MINC_DISABLE))

#define IS_DMA_ALL_REQUEST(REQUEST) ((REQUEST) < DL_DMA_TRIGGER_SOURCE_LENGTH)

#define IS_DMA_PERIPHERAL_DATA_SIZE(SIZE) \
    (((SIZE) == DMA_PDATAALIGN_BYTE) || ((SIZE) == DMA_PDATAALIGN_HALFWORD) || ((SIZE) == DMA_PDATAALIGN_WORD))

#define IS_DMA_MEMORY_DATA_SIZE(SIZE) \
    (((SIZE) == DMA_MDATAALIGN_BYTE) || ((SIZE) == DMA_MDATAALIGN_HALFWORD) || ((SIZE) == DMA_MDATAALIGN_WORD))

#define IS_DMA_MODE(MODE) (((MODE) == DMA_NORMAL) || ((MODE) == DMA_CIRCULAR))

#define IS_DMA_PRIORITY(PRIORITY)                                                                                    \
    (((PRIORITY) == DMA_PRIORITY_LOW) || ((PRIORITY) == DMA_PRIORITY_MEDIUM) || ((PRIORITY) == DMA_PRIORITY_HIGH) || \
     ((PRIORITY) == DMA_PRIORITY_VERY_HIGH))

/******************************** DMA Instances *******************************/
#define IS_DMA_ALL_INSTANCE(INSTANCE)                                                                   \
    (((INSTANCE) == DMA1_Channel1) || ((INSTANCE) == DMA1_Channel2) || ((INSTANCE) == DMA1_Channel3) || \
     ((INSTANCE) == DMA1_Channel4) || ((INSTANCE) == DMA1_Channel5) || ((INSTANCE) == DMA1_Channel6) || \
     ((INSTANCE) == DMA2_Channel1) || ((INSTANCE) == DMA2_Channel2) || ((INSTANCE) == DMA2_Channel3) || \
     ((INSTANCE) == DMA2_Channel4) || ((INSTANCE) == DMA2_Channel5) || ((INSTANCE) == DMA2_Channel6))

/**
 * @}
 */

/* Private functions ---------------------------------------------------------*/

/**
 * @}
 */

/**
 * @}
 */

#ifdef __cplusplus
}
#endif

#endif /* __STM32G4xx_HAL_DMA_H */
