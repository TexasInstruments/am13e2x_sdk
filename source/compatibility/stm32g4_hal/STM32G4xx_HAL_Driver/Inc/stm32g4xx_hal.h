/**
 ******************************************************************************
 * @file    stm32g4xx_hal.h
 * @author  MCD Application Team
 * @brief   This file contains all the functions prototypes for the HAL
 *          module driver.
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

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef STM32G4xx_HAL_H
#define STM32G4xx_HAL_H

#include "stm32g4xx_hal_def.h"

#ifdef __cplusplus
extern "C" {
#endif

/** @addtogroup STM32G4xx_HAL_Driver
 * @{
 */

/** @addtogroup HAL HAL
 * @{
 */

/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/

/** @defgroup HAL_Exported_Constants HAL Exported Constants
 * @{
 */

/** @defgroup HAL_TICK_FREQ Tick Frequency
 * @{
 */
#define HAL_TICK_FREQ_10HZ    100U
#define HAL_TICK_FREQ_100HZ   10U
#define HAL_TICK_FREQ_1KHZ    1U
#define HAL_TICK_FREQ_DEFAULT HAL_TICK_FREQ_1KHZ

/**
 * @}
 */

/* Exported macros -----------------------------------------------------------*/

/** @defgroup HAL_Private_Macros HAL Private Macros
 * @{
 */
#define IS_TICKFREQ(FREQ) \
    (((FREQ) == HAL_TICK_FREQ_10HZ) || ((FREQ) == HAL_TICK_FREQ_100HZ) || ((FREQ) == HAL_TICK_FREQ_1KHZ))
/**
 * @}
 */

/** @addtogroup HAL_Exported_Functions_Group1
 * @{
 */

// TODO: implement and fill in these functions

/* Initialization and Configuration functions  ******************************/
HAL_StatusTypeDef HAL_Init(void);
HAL_StatusTypeDef HAL_DeInit(void);
void              HAL_MspInit(void);
void              HAL_MspDeInit(void);
HAL_StatusTypeDef HAL_InitTick(uint32_t TickPriority);

/**
 * @}
 */

/** @addtogroup HAL_Exported_Functions_Group2 HAL Control functions
 * @{
 */

// TODO: implement and fill in these functions

/* Peripheral Control functions  ************************************************/
void              HAL_IncTick(void);
void              HAL_Delay(uint32_t Delay);
uint32_t          HAL_GetTick(void);
uint32_t          HAL_GetTickPrio(void);
HAL_StatusTypeDef HAL_SetTickFreq(uint32_t Freq);
uint32_t          HAL_GetTickFreq(void);
void              HAL_SuspendTick(void);
void              HAL_ResumeTick(void);
uint32_t          HAL_GetHalVersion(void);
uint32_t          HAL_GetREVID(void);
uint32_t          HAL_GetDEVID(void);
uint32_t          HAL_GetUIDw0(void);
uint32_t          HAL_GetUIDw1(void);
uint32_t          HAL_GetUIDw2(void);

/**
 * @}
 */

/* Exported variables ---------------------------------------------------------*/
/** @addtogroup HAL_Exported_Variables
 * @{
 */

// TODO: implement and fill in these variables

extern volatile uint32_t uwTick;
extern uint32_t          uwTickPrio;
extern uint32_t          uwTickFreq;
/**
 * @}
 */

/**
 * @}
 */

/**
 * @}
 */

#ifdef __cplusplus
}
#endif

#endif /* STM32G4xx_HAL_H */
