/**
 ******************************************************************************
 * @file    stm32g4xx_nucleo.c
 * @author  MCD Application Team
 * @brief   This file provides set of firmware functions to manage:
 *          - LEDs and push-button available on STM32G4xx-Nucleo Kit
 *            from STMicroelectronics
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

/* Includes ------------------------------------------------------------------*/
#include "stm32g4xx_nucleo.h"
#include "arch_interrupt.h"

/** @addtogroup BSP
 * @{
 */

/** @addtogroup STM32G4XX_NUCLEO
 * @{
 */

/** @addtogroup STM32G4XX_NUCLEO_LOW_LEVEL
 * @brief This file provides set of firmware functions to manage Leds and push-button
 *        available on STM32G4xx-Nucleo Kit from STMicroelectronics.
 * @{
 */

/** @defgroup STM32G4XX_NUCLEO_LOW_LEVEL_Exported_Variables LOW LEVEL Exported Variables
 * @{
 */
#if (USE_BSP_COM_FEATURE > 0)
UART_HandleTypeDef hcom_uart[COMn];
#endif /* (USE_BSP_COM_FEATURE > 0) */
/**
 * @}
 */

/** @defgroup STM32G4XX_NUCLEO_LOW_LEVEL_Private_Defines LOW LEVEL Private Defines
 * @{
 */

/**
 * @}
 */

/** @defgroup STM32G4XX_NUCLEO_LOW_LEVEL_Private_TypesDefinitions LOW LEVEL Private Typedef
 * @{
 */
typedef void (*BSP_EXTI_LineCallback)(void);
/**
 * @}
 */

/** @defgroup STM32G4XX_NUCLEO_LOW_LEVEL_Private_Variables LOW LEVEL Private Variables
 * @{
 */
static GPIO_TypeDef *LED_PORT[LEDn] = {LED2_GPIO_PORT};

static const uint16_t LED_PIN[LEDn] = {LED2_PIN};

static GPIO_TypeDef *BUTTON_PORT[BUTTONn] = {USER_BUTTON_GPIO_PORT};

static const uint16_t BUTTON_PIN[BUTTONn] = {USER_BUTTON_PIN};

static const IRQn_Type BUTTON_IRQn[BUTTONn] = {USER_BUTTON_EXTI_IRQn};

#if (USE_BSP_COM_FEATURE > 0)
static USART_TypeDef *COM_USART[COMn] = {COM1_UART};

#if (USE_COM_LOG > 0)
static COM_TypeDef COM_ActiveLogPort = COM1;
#endif

#if (USE_HAL_UART_REGISTER_CALLBACKS == 1)
static uint32_t IsComMspCbValid[COMn] = {0};
#endif
#endif /* (USE_BSP_COM_FEATURE > 0) */

/**
 * @}
 */

/** @defgroup STM32G4XX_NUCLEO_LOW_LEVEL_Private_Functions LOW LEVEL Private Functions
 * @{
 */
static void BUTTON_USER_EXTI_Callback(void);

#if (USE_BSP_COM_FEATURE > 0)
static void COM1_MspInit(UART_HandleTypeDef *huart);
static void COM1_MspDeInit(UART_HandleTypeDef *huart);
#endif /* (USE_BSP_COM_FEATURE > 0) */

/**
 * @}
 */

/** @addtogroup STM32G4XX_NUCLEO_LOW_LEVEL_Exported_Functions
 * @{
 */

/**
 * @brief  This method returns the STM32G4xx NUCLEO BSP Driver revision
 * @retval version 0xXYZR (8bits for each decimal, R for RC)
 */
int32_t BSP_GetVersion(void)
{
    return (int32_t)STM32G4XX_NUCLEO_BSP_VERSION;
}

/**
 * @brief  This method returns the board name
 * @retval pointer to the board name string
 */
const uint8_t *BSP_GetBoardName(void)
{
    return (const uint8_t *)STM32G4XX_NUCLEO_BSP_BOARD_NAME;
}

/**
 * @brief  This method returns the board ID
 * @retval pointer to the board ID string
 */
const uint8_t *BSP_GetBoardID(void)
{
    return (const uint8_t *)STM32G4XX_NUCLEO_BSP_BOARD_ID;
}

/**
 * @brief  Configures LED GPIO.
 * @param  Led Specifies the Led to be configured.
 *         This parameter can be one of following parameters:
 *           @arg  LED2
 * @retval BSP status
 */
int32_t BSP_LED_Init(Led_TypeDef Led)
{
    GPIO_InitTypeDef gpio_init_structure;

    /* Configure the GPIO_LED pin.
     * Note: On this TI device, the LED is active-high (GPIO HIGH = LED ON).
     * Use push-pull output; initialise LOW (LED off). */
    gpio_init_structure.Pin   = LED_PIN[Led];
    gpio_init_structure.Mode  = GPIO_MODE_OUTPUT_PP;
    gpio_init_structure.Pull  = GPIO_NOPULL;
    gpio_init_structure.Speed = GPIO_SPEED_FREQ_VERY_HIGH;

    HAL_GPIO_Init(LED_PORT[Led], &gpio_init_structure);
    HAL_GPIO_WritePin(LED_PORT[Led], LED_PIN[Led], GPIO_PIN_RESET); /* LED off at init */

    return BSP_ERROR_NONE;
}

/**
 * @brief  DeInit LEDs.
 * @param  Led Specifies the Led to be de-init.
 *         This parameter can be one of the following values:
 *           @arg  LED2
 * @note Led DeInit does not disable the GPIO clock
 * @retval BSP status
 */
int32_t BSP_LED_DeInit(Led_TypeDef Led)
{
    /* Turn off LED */
    HAL_GPIO_WritePin(LED_PORT[Led], LED_PIN[Led], GPIO_PIN_RESET);

    /* DeInit the GPIO_LED pin */
    HAL_GPIO_DeInit(LED_PORT[Led], LED_PIN[Led]);

    return BSP_ERROR_NONE;
}

/**
 * @brief  Turns selected LED On.
 * @param  Led Specifies the Led to be set on.
 *         This parameter can be one of following parameters:
 *           @arg  LED2
 * @retval BSP status
 */
int32_t BSP_LED_On(Led_TypeDef Led)
{
    HAL_GPIO_WritePin(LED_PORT[Led], LED_PIN[Led], GPIO_PIN_SET);

    return BSP_ERROR_NONE;
}

/**
 * @brief  Turns selected LED Off.
 * @param  Led Specifies the Led to be set off.
 *         This parameter can be one of following parameters:
 *           @arg  LED2
 * @retval BSP status
 */
int32_t BSP_LED_Off(Led_TypeDef Led)
{
    HAL_GPIO_WritePin(LED_PORT[Led], LED_PIN[Led], GPIO_PIN_RESET);

    return BSP_ERROR_NONE;
}

/**
 * @brief  Toggles the selected LED.
 * @param  Led Specifies the Led to be toggled.
 *         This parameter can be one of following parameters:
 *           @arg  LED2
 * @retval BSP status
 */
int32_t BSP_LED_Toggle(Led_TypeDef Led)
{
    HAL_GPIO_TogglePin(LED_PORT[Led], LED_PIN[Led]);

    return BSP_ERROR_NONE;
}

/**
 * @brief  Get the status of the selected LED.
 * @param  Led Specifies the Led to get its state.
 *         This parameter can be one of following parameters:
 *           @arg  LED2
 * @retval LED status
 */
int32_t BSP_LED_GetState(Led_TypeDef Led)
{
    return (int32_t)HAL_GPIO_ReadPin(LED_PORT[Led], LED_PIN[Led]);
}

/**
 * @brief  Configures Button GPIO and EXTI Line.
 * @param  Button Button to be configured.
 *         This parameter can be one of the following values:
 *           @arg  BUTTON_USER: User Push Button
 * @param  ButtonMode Button mode.
 *         This parameter can be one of following parameters:
 *           @arg BUTTON_MODE_GPIO: Button will be used as simple IO
 *           @arg BUTTON_MODE_EXTI: Button will be connected to EXTI line
 *                                  with interrupt generation capability
 * @retval BSP status
 */
int32_t BSP_PB_Init(Button_TypeDef Button, ButtonMode_TypeDef ButtonMode)
{
    GPIO_InitTypeDef             gpio_init_structure;
    static BSP_EXTI_LineCallback ButtonCallback[BUTTONn]  = {BUTTON_USER_EXTI_Callback};
    static uint32_t              BSP_BUTTON_PRIO[BUTTONn] = {BSP_BUTTON_USER_IT_PRIORITY};

    gpio_init_structure.Pin   = BUTTON_PIN[Button];
    gpio_init_structure.Pull  = GPIO_NOPULL;
    gpio_init_structure.Speed = GPIO_SPEED_FREQ_HIGH;

    if (ButtonMode == BUTTON_MODE_GPIO)
    {
        /* Configure Button pin as input */
        gpio_init_structure.Mode = GPIO_MODE_INPUT;
        HAL_GPIO_Init(BUTTON_PORT[Button], &gpio_init_structure);
    }
    else /* (ButtonMode == BUTTON_MODE_EXTI) */
    {
        /* Configure Button pin as input with External interrupt */
        gpio_init_structure.Mode = GPIO_MODE_IT_RISING;

        HAL_GPIO_Init(BUTTON_PORT[Button], &gpio_init_structure);

        Arch_Interrupt_Disable(BUTTON_IRQn[Button]);
        Arch_Interrupt_Clear(BUTTON_IRQn[Button]);
        Arch_Interrupt_RegisterHandler(BUTTON_IRQn[Button], ButtonCallback[Button]);
        Arch_Interrupt_SetPriority((BUTTON_IRQn[Button]), BSP_BUTTON_PRIO[Button]);
        Arch_Interrupt_Enable(BUTTON_IRQn[Button]);
    }

    return BSP_ERROR_NONE;
}

/**
 * @brief  Push Button DeInit.
 * @param  Button Button to be configured
 *          This parameter can be one of the following values:
 *            @arg  BUTTON_USER: User Push Button
 * @note PB DeInit does not disable the GPIO clock
 * @retval BSP status
 */
int32_t BSP_PB_DeInit(Button_TypeDef Button)
{
    Arch_Interrupt_Disable(BUTTON_IRQn[Button]);
    HAL_GPIO_DeInit(BUTTON_PORT[Button], BUTTON_PIN[Button]);

    return BSP_ERROR_NONE;
}

/**
 * @brief  Returns the selected Button state.
 * @param  Button Button to be checked.
 *          This parameter can be one of the following values:
 *            @arg  BUTTON_USER: User Push Button
 * @retval The Button GPIO pin value
 */
int32_t BSP_PB_GetState(Button_TypeDef Button)
{
    return (int32_t)HAL_GPIO_ReadPin(BUTTON_PORT[Button], BUTTON_PIN[Button]);
}

/**
 * @brief  BSP Push Button callback
 * @param  Button Specifies the pin connected EXTI line
 * @retval None.
 */
__weak void BSP_PB_Callback(Button_TypeDef Button)
{
    /* Prevent unused argument(s) compilation warning */
    UNUSED(Button);

    /* This function should be implemented by the user application.
       It is called into this driver when an event on Button is triggered. */
}

/**
 * @}
 */

/** @addtogroup STM32G4XX_NUCLEO_LOW_LEVEL_Private_Functions
 * @{
 */
/**
 * @brief  Key EXTI line detection callbacks.
 * @retval BSP status
 */
static void BUTTON_USER_EXTI_Callback(void)
{
    BSP_PB_Callback(BUTTON_USER);
}

/**
 * @}
 */

/**
 * @}
 */

/**
 * @}
 */

/**
 * @}
 */
