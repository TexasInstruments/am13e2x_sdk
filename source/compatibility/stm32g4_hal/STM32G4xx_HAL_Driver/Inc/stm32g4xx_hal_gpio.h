/**
 ******************************************************************************
 * @file    stm32g4xx_hal_gpio.h
 * @author  MCD Application Team
 * @brief   Header file of GPIO HAL module.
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
  1. GPIO_InitTypeDef.Speed is not mapped. Value of this won't affect the configuration of pins. Refer to the device
  datasheet on speed aspect of the pin on the TI device.
  2. Following EXTI Interrupts of STM32:
      1. EXTI0_IRQHandler
      2. EXTI1_IRQHandler
      3. EXTI2_IRQHandler
      4. EXTI3_IRQHandler
      5. EXTI4_IRQHandler
      6. EXTI9_5_IRQHandler
      7. EXTI15_10_IRQHandler
    should be removed and the following interrupts should be used:
      1. GPIO0_IRQHandler
      2. GPIO1_IRQHandler
      3. GPIO2_IRQHandler
      4. GPIO3_IRQHandler
  3. Pin locking is not supported.
*/

/*
 * STM32G4 to TI AM13E2xx GPIO Pin Mapping
 * ========================================
 *
 * This compatibility layer maps STM32G4 GPIO ports (GPIOA-GPIOG) to TI AM13E2xx
 * GPIO ports (GPIO0-GPIO3). Each TI GPIO port has 32 pins (0-31), while STM32
 * ports have 16 pins (0-15).
 *
 * Mapping Formula:
 * ----------------
 *   TI GPIO Port   = stmGpioPortNum / 2
 *   TI Pin Index   = ((stmGpioPortNum % 2) << 4) | stmGpioPinNum
 *   PINCM Index    = ((stmGpioPortNum / 2) << 5) | TI Pin Index
 *
 * Complete Pin Mapping List:
 * ==========================
 *
 * GPIOA (Port 0) -> TI GPIO0, Pins 0-15
 * -------------------------------------
 *   STM32 Pin   | TI Port | TI Pin | TI Name | PINCM
 *   ------------|---------|--------|---------|------
 *   GPIOA_PIN_0 | GPIO0   | 0      | PA0     | 0
 *   GPIOA_PIN_1 | GPIO0   | 1      | PA1     | 1
 *   GPIOA_PIN_2 | GPIO0   | 2      | PA2     | 2
 *   GPIOA_PIN_3 | GPIO0   | 3      | PA3     | 3
 *   GPIOA_PIN_4 | GPIO0   | 4      | PA4     | 4
 *   GPIOA_PIN_5 | GPIO0   | 5      | PA5     | 5
 *   GPIOA_PIN_6 | GPIO0   | 6      | PA6     | 6
 *   GPIOA_PIN_7 | GPIO0   | 7      | PA7     | 7
 *   GPIOA_PIN_8 | GPIO0   | 8      | PA8     | 8
 *   GPIOA_PIN_9 | GPIO0   | 9      | PA9     | 9
 *   GPIOA_PIN_10| GPIO0   | 10     | PA10    | 10
 *   GPIOA_PIN_11| GPIO0   | 11     | PA11    | 11
 *   GPIOA_PIN_12| GPIO0   | 12     | PA12    | 12
 *   GPIOA_PIN_13| GPIO0   | 13     | PA13    | 13  *** JTAG: DEBUG_TMS_SWDIO ***
 *   GPIOA_PIN_14| GPIO0   | 14     | PA14    | 14  *** JTAG: DEBUG_JTCK_SWCLK ***
 *   GPIOA_PIN_15| GPIO0   | 15     | PA15    | 15  *** JTAG: DEBUG_JTDI ***
 *
 * GPIOB (Port 1) -> TI GPIO0, Pins 16-31
 * --------------------------------------
 *   STM32 Pin   | TI Port | TI Pin | TI Name | PINCM
 *   ------------|---------|--------|---------|------
 *   GPIOB_PIN_0 | GPIO0   | 16     | PA16    | 16
 *   GPIOB_PIN_1 | GPIO0   | 17     | PA17    | 17
 *   GPIOB_PIN_2 | GPIO0   | 18     | PA18    | 18
 *   GPIOB_PIN_3 | GPIO0   | 19     | PA19    | 19  *** JTAG: DEBUG_JTDO_SWO ***
 *   GPIOB_PIN_4 | GPIO0   | 20     | PA20    | 20
 *   GPIOB_PIN_5 | GPIO0   | 21     | PA21    | 21
 *   GPIOB_PIN_6 | GPIO0   | 22     | PA22    | 22
 *   GPIOB_PIN_7 | GPIO0   | 23     | PA23    | 23
 *   GPIOB_PIN_8 | GPIO0   | 24     | PA24    | 24
 *   GPIOB_PIN_9 | GPIO0   | 25     | PA25    | 25
 *   GPIOB_PIN_10| GPIO0   | 26     | PA26    | 26
 *   GPIOB_PIN_11| GPIO0   | 27     | PA27    | 27
 *   GPIOB_PIN_12| GPIO0   | 28     | PA28    | 28
 *   GPIOB_PIN_13| GPIO0   | 29     | PA29    | 29
 *   GPIOB_PIN_14| GPIO0   | 30     | PA30    | 30
 *   GPIOB_PIN_15| GPIO0   | 31     | PA31    | 31
 *
 * GPIOC (Port 2) -> TI GPIO1, Pins 0-15
 * -------------------------------------
 *   STM32 Pin   | TI Port | TI Pin | TI Name | PINCM
 *   ------------|---------|--------|---------|------
 *   GPIOC_PIN_0 | GPIO1   | 0      | PB0     | 32
 *   GPIOC_PIN_1 | GPIO1   | 1      | PB1     | 33
 *   GPIOC_PIN_2 | GPIO1   | 2      | PB2     | 34
 *   GPIOC_PIN_3 | GPIO1   | 3      | PB3     | 35
 *   GPIOC_PIN_4 | GPIO1   | 4      | PB4     | 36
 *   GPIOC_PIN_5 | GPIO1   | 5      | PB5     | 37
 *   GPIOC_PIN_6 | GPIO1   | 6      | PB6     | 38
 *   GPIOC_PIN_7 | GPIO1   | 7      | PB7     | 39
 *   GPIOC_PIN_8 | GPIO1   | 8      | PB8     | 40
 *   GPIOC_PIN_9 | GPIO1   | 9      | PB9     | 41
 *   GPIOC_PIN_10| GPIO1   | 10     | PB10    | 42
 *   GPIOC_PIN_11| GPIO1   | 11     | PB11    | 43
 *   GPIOC_PIN_12| GPIO1   | 12     | PB12    | 44
 *   GPIOC_PIN_13| GPIO1   | 13     | PB13    | 45
 *   GPIOC_PIN_14| GPIO1   | 14     | PB14    | 46
 *   GPIOC_PIN_15| GPIO1   | 15     | PB15    | 47
 *
 * GPIOD (Port 3) -> TI GPIO1, Pins 16-31
 * --------------------------------------
 *   STM32 Pin   | TI Port | TI Pin | TI Name | PINCM
 *   ------------|---------|--------|---------|------
 *   GPIOD_PIN_0 | GPIO1   | 16     | PB16    | 48
 *   GPIOD_PIN_1 | GPIO1   | 17     | PB17    | 49
 *   GPIOD_PIN_2 | GPIO1   | 18     | PB18    | 50
 *   GPIOD_PIN_3 | GPIO1   | 19     | PB19    | 51
 *   GPIOD_PIN_4 | GPIO1   | 20     | PB20    | 52
 *   GPIOD_PIN_5 | GPIO1   | 21     | PB21    | 53
 *   GPIOD_PIN_6 | GPIO1   | 22     | PB22    | 54
 *   GPIOD_PIN_7 | GPIO1   | 23     | PB23    | 55
 *   GPIOD_PIN_8 | GPIO1   | 24     | PB24    | 56
 *   GPIOD_PIN_9 | GPIO1   | 25     | PB25    | 57
 *   GPIOD_PIN_10| GPIO1   | 26     | PB26    | 58
 *   GPIOD_PIN_11| GPIO1   | 27     | PB27    | 59
 *   GPIOD_PIN_12| GPIO1   | 28     | PB28    | 60
 *   GPIOD_PIN_13| GPIO1   | 29     | PB29    | 61
 *   GPIOD_PIN_14| GPIO1   | 30     | PB30    | 62
 *   GPIOD_PIN_15| GPIO1   | 31     | PB31    | 63
 *
 * GPIOE (Port 4) -> TI GPIO2, Pins 0-15
 * -------------------------------------
 *   STM32 Pin   | TI Port | TI Pin | TI Name | PINCM
 *   ------------|---------|--------|---------|------
 *   GPIOE_PIN_0 | GPIO2   | 0      | PC0     | 64
 *   GPIOE_PIN_1 | GPIO2   | 1      | PC1     | 65
 *   GPIOE_PIN_2 | GPIO2   | 2      | PC2     | 66
 *   GPIOE_PIN_3 | GPIO2   | 3      | PC3     | 67
 *   GPIOE_PIN_4 | GPIO2   | 4      | PC4     | 68
 *   GPIOE_PIN_5 | GPIO2   | 5      | PC5     | 69
 *   GPIOE_PIN_6 | GPIO2   | 6      | PC6     | 70
 *   GPIOE_PIN_7 | GPIO2   | 7      | PC7     | 71
 *   GPIOE_PIN_8 | GPIO2   | 8      | PC8     | 72
 *   GPIOE_PIN_9 | GPIO2   | 9      | PC9     | 73
 *   GPIOE_PIN_10| GPIO2   | 10     | PC10    | 74
 *   GPIOE_PIN_11| GPIO2   | 11     | PC11    | 75
 *   GPIOE_PIN_12| GPIO2   | 12     | PC12    | 76
 *   GPIOE_PIN_13| GPIO2   | 13     | PC13    | 77
 *   GPIOE_PIN_14| GPIO2   | 14     | PC14    | 78
 *   GPIOE_PIN_15| GPIO2   | 15     | PC15    | 79
 *
 * GPIOF (Port 5) -> TI GPIO2, Pins 16-31
 * --------------------------------------
 *   STM32 Pin   | TI Port | TI Pin | TI Name | PINCM
 *   ------------|---------|--------|---------|------
 *   GPIOF_PIN_0 | GPIO2   | 16     | PC16    | 80
 *   GPIOF_PIN_1 | GPIO2   | 17     | PC17    | 81
 *   GPIOF_PIN_2 | GPIO2   | 18     | PC18    | 82
 *   GPIOF_PIN_3 | GPIO2   | 19     | PC19    | 83
 *   GPIOF_PIN_4 | GPIO2   | 20     | PC20    | 84
 *   GPIOF_PIN_5 | GPIO2   | 21     | PC21    | 85
 *   GPIOF_PIN_6 | GPIO2   | 22     | PC22    | 86
 *   GPIOF_PIN_7 | GPIO2   | 23     | PC23    | 87
 *   GPIOF_PIN_8 | GPIO2   | 24     | PC24    | 88
 *   GPIOF_PIN_9 | GPIO2   | 25     | PC25    | 89
 *   GPIOF_PIN_10| GPIO2   | 26     | PC26    | 90
 *   GPIOF_PIN_11| GPIO2   | 27     | PC27    | 91
 *   GPIOF_PIN_12| GPIO2   | 28     | PC28    | 92
 *   GPIOF_PIN_13| GPIO2   | 29     | PC29    | 93
 *   GPIOF_PIN_14| GPIO2   | 30     | PC30    | 94
 *   GPIOF_PIN_15| GPIO2   | 31     | PC31    | 95
 *
 * GPIOG (Port 6) -> TI GPIO3, Pins 0-11 (only 12 pins available)
 * --------------------------------------------------------------
 *   STM32 Pin   | TI Port | TI Pin | TI Name | PINCM
 *   ------------|---------|--------|---------|------
 *   GPIOG_PIN_0 | GPIO3   | 0      | PD0     | 96
 *   GPIOG_PIN_1 | GPIO3   | 1      | PD1     | 97
 *   GPIOG_PIN_2 | GPIO3   | 2      | PD2     | 98
 *   GPIOG_PIN_3 | GPIO3   | 3      | PD3     | 99
 *   GPIOG_PIN_4 | GPIO3   | 4      | PD4     | 100
 *   GPIOG_PIN_5 | GPIO3   | 5      | PD5     | 101
 *   GPIOG_PIN_6 | GPIO3   | 6      | PD6     | 102
 *   GPIOG_PIN_7 | GPIO3   | 7      | PD7     | 103
 *   GPIOG_PIN_8 | GPIO3   | 8      | PD8     | 104
 *   GPIOG_PIN_9 | GPIO3   | 9      | PD9     | 105
 *   GPIOG_PIN_10| GPIO3   | 10     | PD10    | 106
 *   GPIOG_PIN_11| GPIO3   | 11     | PD11    | 107
 *   GPIOG_PIN_12| N/A     | N/A    | N/A     | N/A (not available)
 *   GPIOG_PIN_13| N/A     | N/A    | N/A     | N/A (not available)
 *   GPIOG_PIN_14| N/A     | N/A    | N/A     | N/A (not available)
 *   GPIOG_PIN_15| N/A     | N/A    | N/A     | N/A (not available)
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef STM32G4xx_HAL_GPIO_H
#define STM32G4xx_HAL_GPIO_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <stm32g4xx_hal_def.h>
#include <dl_gpio.h>

/** @addtogroup STM32G4xx_HAL_Driver
 * @{
 */

/** @defgroup GPIO GPIO
 * @brief GPIO HAL module driver
 * @{
 */

/* Exported types ------------------------------------------------------------*/

/** @defgroup GPIO_Exported_Types GPIO Exported Types
 * @{
 */
/**
 * @brief   GPIO Init structure definition
 */
typedef struct
{
    uint32_t Pin; /*!< Specifies the GPIO pins to be configured.
                      This parameter can be any value of @ref GPIO_pins */

    uint32_t Mode; /*!< Specifies the operating mode for the selected pins.
                       This parameter can be a value of @ref GPIO_mode */

    uint32_t Pull; /*!< Specifies the Pull-up or Pull-Down activation for the selected pins.
                       This parameter can be a value of @ref GPIO_pull */

    uint32_t Speed; /*!< Specifies the speed for the selected pins.
                        This parameter can be a value of @ref GPIO_speed */

    uint32_t Alternate; /*!< Peripheral to be connected to the selected pins
                             This parameter can be a value of @ref GPIOEx_Alternate_function_selection */
} GPIO_InitTypeDef;

/**
 * @brief GPIO Mapping information
 * !!! ONLY USED INTERNALLY, EXPOSED FOR TESTING !!!
 */
typedef struct
{
    GPIO_Regs *port; /*!< Specifies which TI AM13E2xx port to be used.
                           this parameter can have value of from GPIO0 to GPIO3*/

    uint32_t pincm; /*!< Specifies which pincm value to be used. */

    uint32_t pinMask; /*!< Specifies which TI AM13E2xx pin mask to use.*/

    uint32_t pinIndex; /*!< Specifies which TI AM13E2xx pin number to use.*/
} TI_GPIO_MappedPinInfo;

/**
 * @brief  GPIO Bit SET and Bit RESET enumeration
 */
typedef enum
{
    GPIO_PIN_RESET = 0U,
    GPIO_PIN_SET
} GPIO_PinState;
/**
 * @}
 */

/* Exported constants --------------------------------------------------------*/
/** @defgroup GPIO_Exported_Constants GPIO Exported Constants
 * @{
 */
/** @defgroup GPIO_pins GPIO pins
 * @{
 */
#define GPIO_PIN_0   ((uint16_t)0x0001) /* Pin 0 selected    */
#define GPIO_PIN_1   ((uint16_t)0x0002) /* Pin 1 selected    */
#define GPIO_PIN_2   ((uint16_t)0x0004) /* Pin 2 selected    */
#define GPIO_PIN_3   ((uint16_t)0x0008) /* Pin 3 selected    */
#define GPIO_PIN_4   ((uint16_t)0x0010) /* Pin 4 selected    */
#define GPIO_PIN_5   ((uint16_t)0x0020) /* Pin 5 selected    */
#define GPIO_PIN_6   ((uint16_t)0x0040) /* Pin 6 selected    */
#define GPIO_PIN_7   ((uint16_t)0x0080) /* Pin 7 selected    */
#define GPIO_PIN_8   ((uint16_t)0x0100) /* Pin 8 selected    */
#define GPIO_PIN_9   ((uint16_t)0x0200) /* Pin 9 selected    */
#define GPIO_PIN_10  ((uint16_t)0x0400) /* Pin 10 selected   */
#define GPIO_PIN_11  ((uint16_t)0x0800) /* Pin 11 selected   */
#define GPIO_PIN_12  ((uint16_t)0x1000) /* Pin 12 selected   */
#define GPIO_PIN_13  ((uint16_t)0x2000) /* Pin 13 selected   */
#define GPIO_PIN_14  ((uint16_t)0x4000) /* Pin 14 selected   */
#define GPIO_PIN_15  ((uint16_t)0x8000) /* Pin 15 selected   */
#define GPIO_PIN_All ((uint16_t)0xFFFF) /* All pins selected */

#define GPIO_PIN_MASK (0x0000FFFFU) /* PIN mask for assert test */

/* Macros for compatibility to LL symbols */
#define LL_GPIO_PIN_0   (GPIO_PIN_0)
#define LL_GPIO_PIN_1   (GPIO_PIN_1)
#define LL_GPIO_PIN_2   (GPIO_PIN_2)
#define LL_GPIO_PIN_3   (GPIO_PIN_3)
#define LL_GPIO_PIN_4   (GPIO_PIN_4)
#define LL_GPIO_PIN_5   (GPIO_PIN_5)
#define LL_GPIO_PIN_6   (GPIO_PIN_6)
#define LL_GPIO_PIN_7   (GPIO_PIN_7)
#define LL_GPIO_PIN_8   (GPIO_PIN_8)
#define LL_GPIO_PIN_9   (GPIO_PIN_9)
#define LL_GPIO_PIN_10  (GPIO_PIN_10)
#define LL_GPIO_PIN_11  (GPIO_PIN_11)
#define LL_GPIO_PIN_12  (GPIO_PIN_12)
#define LL_GPIO_PIN_13  (GPIO_PIN_13)
#define LL_GPIO_PIN_14  (GPIO_PIN_14)
#define LL_GPIO_PIN_15  (GPIO_PIN_15)
#define LL_GPIO_PIN_ALL (GPIO_PIN_All)

/**
 * @}
 */

/** @defgroup GPIO_mode GPIO mode
 * @brief GPIO Configuration Mode
 *        Elements values convention: 0x00WX00YZ
 *           - W  : EXTI trigger detection on 3 bits
 *           - X  : EXTI mode (IT or Event) on 2 bits
 *           - Y  : Output type (Push Pull or Open Drain) on 1 bit
 *           - Z  : GPIO mode (Input, Output, Alternate or Analog) on 2 bits
 * @{
 */
#define GPIO_MODE_INPUT     MODE_INPUT                /*!< Input Floating Mode                   */
#define GPIO_MODE_OUTPUT_PP (MODE_OUTPUT | OUTPUT_PP) /*!< Output Push Pull Mode                 */
#define GPIO_MODE_OUTPUT_OD (MODE_OUTPUT | OUTPUT_OD) /*!< Output Open Drain Mode                */
#define GPIO_MODE_AF_PP     (MODE_AF | OUTPUT_PP)     /*!< Alternate Function Push Pull Mode     */
#define GPIO_MODE_AF_OD     (MODE_AF | OUTPUT_OD)     /*!< Alternate Function Open Drain Mode    */

#define GPIO_MODE_ANALOG MODE_ANALOG /*!< Analog Mode  */

#define GPIO_MODE_IT_RISING \
    (MODE_INPUT | EXTI_IT | TRIGGER_RISING) /*!< External Interrupt Mode with Rising edge trigger detection */
#define GPIO_MODE_IT_FALLING \
    (MODE_INPUT | EXTI_IT | TRIGGER_FALLING) /*!< External Interrupt Mode with Falling edge trigger detection */
#define GPIO_MODE_IT_RISING_FALLING          \
    (MODE_INPUT | EXTI_IT | TRIGGER_RISING | \
     TRIGGER_FALLING) /*!< External Interrupt Mode with Rising/Falling edge trigger detection  */

#define GPIO_MODE_EVT_RISING \
    (MODE_INPUT | EXTI_EVT | TRIGGER_RISING) /*!< External Event Mode with Rising edge trigger detection */
#define GPIO_MODE_EVT_FALLING \
    (MODE_INPUT | EXTI_EVT | TRIGGER_FALLING) /*!< External Event Mode with Falling edge trigger detection */
#define GPIO_MODE_EVT_RISING_FALLING          \
    (MODE_INPUT | EXTI_EVT | TRIGGER_RISING | \
     TRIGGER_FALLING) /*!< External Event Mode with Rising/Falling edge trigger detection     */
/**
 * @}
 */

/** @defgroup GPIO_speed GPIO speed
 * @brief GPIO Output Maximum frequency
 * @{
 */
#define GPIO_SPEED_FREQ_LOW       (0x00000000U) /*!< range up to 5 MHz, please refer to the product datasheet */
#define GPIO_SPEED_FREQ_MEDIUM    (0x00000001U) /*!< range  5 MHz to 25 MHz, please refer to the product datasheet */
#define GPIO_SPEED_FREQ_HIGH      (0x00000002U) /*!< range 25 MHz to 50 MHz, please refer to the product datasheet */
#define GPIO_SPEED_FREQ_VERY_HIGH (0x00000003U) /*!< range 50 MHz to 120 MHz, please refer to the product datasheet */
/**
 * @}
 */

/** @defgroup GPIO_pull GPIO pull
 * @brief GPIO Pull-Up or Pull-Down Activation
 * @{
 */
#define GPIO_NOPULL   (0x00000000U) /*!< No Pull-up or Pull-down activation  */
#define GPIO_PULLUP   (0x00000001U) /*!< Pull-up activation                  */
#define GPIO_PULLDOWN (0x00000002U) /*!< Pull-down activation                */
/**
 * @}
 */

/**
 * @}
 */

/* Exported macro ------------------------------------------------------------*/
/** @defgroup GPIO_Exported_Macros GPIO Exported Macros
 * @{
 */

/**
 * @brief  Check whether the specified EXTI line flag is set or not.
 * @param  __EXTI_LINE__ specifies the EXTI line flag to check.
 *         This parameter can be GPIO_PIN_x where x can be(0..15)
 * @retval The new state of __EXTI_LINE__ (SET or RESET).
 */
#define __HAL_GPIO_EXTI_GET_FLAG_NOTSUPPORTED(__EXTI_LINE__) (EXTI->PR1 & (__EXTI_LINE__))

/**
 * @brief  Clear the EXTI's line pending flags.
 * @param  __EXTI_LINE__ specifies the EXTI lines flags to clear.
 *         This parameter can be any combination of GPIO_PIN_x where x can be (0..15)
 * @retval None
 */
#define __HAL_GPIO_EXTI_CLEAR_FLAG_NOTSUPPORTED(__EXTI_LINE__) (EXTI->PR1 = (__EXTI_LINE__))

/**
 * @brief  Check whether the specified EXTI line is asserted or not.
 * @param  __EXTI_LINE__ specifies the EXTI line to check.
 *          This parameter can be GPIO_PIN_x where x can be(0..15)
 * @retval The new state of __EXTI_LINE__ (SET or RESET).
 */
#define __HAL_GPIO_EXTI_GET_IT_NOTSUPPORTED(__EXTI_LINE__) (EXTI->PR1 & (__EXTI_LINE__))

/**
 * @brief  Clear the EXTI's line pending bits.
 * @param  __EXTI_LINE__ specifies the EXTI lines to clear.
 *          This parameter can be any combination of GPIO_PIN_x where x can be (0..15)
 * @retval None
 */
#define __HAL_GPIO_EXTI_CLEAR_IT_NOTSUPPORTED(__EXTI_LINE__) (EXTI->PR1 = (__EXTI_LINE__))

/**
 * @brief  Generate a Software interrupt on selected EXTI line.
 * @param  __EXTI_LINE__ specifies the EXTI line to check.
 *          This parameter can be GPIO_PIN_x where x can be(0..15)
 * @retval None
 */
#define __HAL_GPIO_EXTI_GENERATE_SWIT_NOTSUPPORTED(__EXTI_LINE__) (EXTI->SWIER1 |= (__EXTI_LINE__))

/**
 * @}
 */

/* Private macros ------------------------------------------------------------*/
/** @defgroup GPIO_Private_Constants GPIO Private Constants
 * @{
 */
#define GPIO_MODE_Pos    0U
#define GPIO_MODE        (0x3UL << GPIO_MODE_Pos)
#define MODE_INPUT       (0x0UL << GPIO_MODE_Pos)
#define MODE_OUTPUT      (0x1UL << GPIO_MODE_Pos)
#define MODE_AF          (0x2UL << GPIO_MODE_Pos)
#define MODE_ANALOG      (0x3UL << GPIO_MODE_Pos)
#define OUTPUT_TYPE_Pos  4U
#define OUTPUT_TYPE      (0x1UL << OUTPUT_TYPE_Pos)
#define OUTPUT_PP        (0x0UL << OUTPUT_TYPE_Pos)
#define OUTPUT_OD        (0x1UL << OUTPUT_TYPE_Pos)
#define EXTI_MODE_Pos    16U
#define EXTI_MODE        (0x3UL << EXTI_MODE_Pos)
#define EXTI_IT          (0x1UL << EXTI_MODE_Pos)
#define EXTI_EVT         (0x2UL << EXTI_MODE_Pos)
#define TRIGGER_MODE_Pos 20U
#define TRIGGER_MODE     (0x7UL << TRIGGER_MODE_Pos)
#define TRIGGER_RISING   (0x1UL << TRIGGER_MODE_Pos)
#define TRIGGER_FALLING  (0x2UL << TRIGGER_MODE_Pos)
/**
 * @}
 */

/** @defgroup GPIO_Private_Macros GPIO Private Macros
 * @{
 */
#define IS_GPIO_PIN_ACTION(ACTION) (((ACTION) == GPIO_PIN_RESET) || ((ACTION) == GPIO_PIN_SET))

#define IS_GPIO_PIN(__PIN__) \
    ((((uint32_t)(__PIN__) & GPIO_PIN_MASK) != 0x00U) && (((uint32_t)(__PIN__) & ~GPIO_PIN_MASK) == 0x00U))

#define IS_GPIO_MODE(__MODE__)                                                                                        \
    (((__MODE__) == GPIO_MODE_INPUT) || ((__MODE__) == GPIO_MODE_OUTPUT_PP) || ((__MODE__) == GPIO_MODE_OUTPUT_OD) || \
     ((__MODE__) == GPIO_MODE_AF_PP) || ((__MODE__) == GPIO_MODE_AF_OD) || ((__MODE__) == GPIO_MODE_IT_RISING) ||     \
     ((__MODE__) == GPIO_MODE_IT_FALLING) || ((__MODE__) == GPIO_MODE_IT_RISING_FALLING) ||                           \
     ((__MODE__) == GPIO_MODE_EVT_RISING) || ((__MODE__) == GPIO_MODE_EVT_FALLING) ||                                 \
     ((__MODE__) == GPIO_MODE_EVT_RISING_FALLING) || ((__MODE__) == GPIO_MODE_ANALOG))

#define IS_GPIO_SPEED(__SPEED__)                                                        \
    (((__SPEED__) == GPIO_SPEED_FREQ_LOW) || ((__SPEED__) == GPIO_SPEED_FREQ_MEDIUM) || \
     ((__SPEED__) == GPIO_SPEED_FREQ_HIGH) || ((__SPEED__) == GPIO_SPEED_FREQ_VERY_HIGH))

#define IS_GPIO_PULL(__PULL__) \
    (((__PULL__) == GPIO_NOPULL) || ((__PULL__) == GPIO_PULLUP) || ((__PULL__) == GPIO_PULLDOWN))
/**
 * @}
 */

typedef int GPIO_TypeDef;

#define GPIOA (GPIO_TypeDef *)0x0000
#define GPIOB (GPIO_TypeDef *)0x0001
#define GPIOC (GPIO_TypeDef *)0x0002
#define GPIOD (GPIO_TypeDef *)0x0003
#define GPIOE (GPIO_TypeDef *)0x0004
#define GPIOF (GPIO_TypeDef *)0x0005
#define GPIOG (GPIO_TypeDef *)0x0006

#define IS_GPIO_ALL_INSTANCE(INSTANCE)                                                                   \
    (((INSTANCE) == GPIOA) || ((INSTANCE) == GPIOB) || ((INSTANCE) == GPIOC) || ((INSTANCE) == GPIOD) || \
     ((INSTANCE) == GPIOE) || ((INSTANCE) == GPIOF) || ((INSTANCE) == GPIOG))

/* Include GPIO HAL Extended module */
#include "stm32g4xx_hal_gpio_ex.h"

/* Exported functions --------------------------------------------------------*/
/** @defgroup GPIO_Exported_Functions GPIO Exported Functions
 *  @brief    GPIO Exported Functions
 * @{
 */

/** @defgroup GPIO_Exported_Functions_Group1 Initialization/de-initialization functions
 *  @brief    Initialization and Configuration functions
 * @{
 */

/* Initialization and de-initialization functions *****************************/
void HAL_GPIO_Init(GPIO_TypeDef *GPIOx, GPIO_InitTypeDef *GPIO_Init);
void HAL_GPIO_DeInit(GPIO_TypeDef *GPIOx, uint32_t GPIO_Pin);

/**
 * @}
 */

/** @defgroup GPIO_Exported_Functions_Group2 IO operation functions
 *  @brief    IO operation functions
 * @{
 */

/* IO operation functions *****************************************************/
GPIO_PinState     HAL_GPIO_ReadPin(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin);
void              HAL_GPIO_WritePin(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin, GPIO_PinState PinState);
void              HAL_GPIO_TogglePin(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin);
HAL_StatusTypeDef HAL_GPIO_LockPin(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin);
void              HAL_GPIO_EXTI_IRQHandler(uint16_t GPIO_Pin);
void              HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin);

/* !!! ONLY USED INTERNALLY, EXPOSED FOR TESTING !!! */
bool TI_HAL_GPIO_MapFromStm32g4Pins(GPIO_TypeDef *GPIOx, uint32_t GPIO_Pin, TI_GPIO_MappedPinInfo *mapinfo);
void TI_HAL_GPIOx_IRQHandler(GPIO_Regs *GPIOx);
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

#ifdef __cplusplus
}
#endif

#endif /* STM32G4xx_HAL_GPIO_H */
