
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

#include <soc.h>
#include <stm32g4xx_hal_gpio.h>
/*
  +---------------+------------------+
  | STM Pin Name  | AM13x Pin Name   |
  +---------------+------------------+
  | PA0           | PA0              |
  | PA1           | PA1              |
  | PA10          | PA10             |
  | PA11          | PA11             |
  | PA12          | PA12             |
  | PA13          | PA13             |
  | PA14          | PA14             |
  | PA15          | PA15             |
  | PA2           | PA2              |
  | PA3           | PA3              |
  | PA4           | PA4              |
  | PA5           | PA5              |
  | PA6           | PA6              |
  | PA7           | PA7              |
  | PA8           | PA8              |
  | PA9           | PA9              |
  | PB0           | PA16             |
  | PB1           | PA17             |
  | PB10          | PA26             |
  | PB11          | PA27             |
  | PB12          | PA28             |
  | PB13          | PA29             |
  | PB14          | PA30             |
  | PB15          | PA31             |
  | PB2           | PA18             |
  | PB3           | PA19             |
  | PB4           | PA20             |
  | PB5           | PA21             |
  | PB6           | PA22             |
  | PB7           | PA23             |
  | PB8-BOOT0     | PA24 - BOOT0     |
  | PB9           | PA25             |
  | PC0           | PB0              |
  | PC1           | PB1              |
  | PC10          | PB10             |
  | PC11          | PB11             |
  | PC12          | PB12             |
  | PC13          | PB13             |
  | PC14-OSC32_IN | PB14             |
  | PC15-OSC32_OUT| PB15             |
  | PC2           | PB2              |
  | PC3           | PB3              |
  | PC4           | PB4              |
  | PC5           | PB5              |
  | PC6           | PB6              |
  | PC7           | PB7              |
  | PC8           | PB8              |
  | PC9           | PB9              |
  | PD0           | PB16             |
  | PD1           | PB17             |
  | PD10          | PB26             |
  | PD11          | PB27             |
  | PD12          | PB28             |
  | PD13          | PB29             |
  | PD14          | PB30             |
  | PD15          | PB31             |
  | PD2           | PB18             |
  | PD3           | PB19             |
  | PD4           | PB20             |
  | PD5           | PB21             |
  | PD6           | PB22             |
  | PD7           | PB23             |
  | PD8           | PB24             |
  | PD9           | PB25             |
  | PE0           | PC0              |
  | PE1           | PC1              |
  | PE10          | PC10             |
  | PE11          | PC11             |
  | PE12          | PC12             |
  | PE13          | PC13             |
  | PE14          | PC14             |
  | PE15          | PC15             |
  | PE2           | PC2              |
  | PE3           | PC3              |
  | PE4           | PC4              |
  | PE5           | PC5              |
  | PE6           | PC6              |
  | PE7           | PC7              |
  | PE8           | PC8              |
  | PE9           | PC9              |
  +---------------+------------------+
*/
#define POWER_STARTUP_DELAY (16)

bool TI_HAL_GPIO_MapFromStm32g4Pins(GPIO_TypeDef *GPIOx, uint32_t stm32GpioPinIndex, TI_GPIO_MappedPinInfo *mapinfo)
{
    bool     retval;
    uint32_t stmGpioPortNum;
    uint32_t stmGpioPinNum;
    uint32_t tiGpioPinIndex;

    retval = false;
    if (NULL != mapinfo)
    {
        stmGpioPortNum = (((uint32_t)GPIOx) & 0x0000ffff);
        stmGpioPinNum  = (stm32GpioPinIndex & 0xf);

        if (stmGpioPortNum <= (uint32_t)GPIOG && stm32GpioPinIndex < 16)
        {
            retval            = true;
            tiGpioPinIndex    = ((stmGpioPortNum % 2) << 4) | stmGpioPinNum;
            mapinfo->pincm    = ((uint8_t)(stmGpioPortNum / 2) << 5) | tiGpioPinIndex;
            mapinfo->pinMask  = DL_GPIO_PIN(tiGpioPinIndex);
            mapinfo->port     = (GPIO_Regs *)(GPIO0_BASE + 0x2000U * (unsigned)(stmGpioPortNum / 2));
            mapinfo->pinIndex = tiGpioPinIndex;
        }
    }

    return retval;
}

static bool TI_HAL_GPIO_GetPinMask(GPIO_TypeDef *GPIOx, uint32_t GPIO_Pin, GPIO_Regs **tiGpioPort, uint32_t *tiMask)
{
    uint32_t stmGpio;
    bool     retval;

    retval = false;
    if ((NULL != tiGpioPort) && (NULL != tiMask))
    {
        retval  = true;
        stmGpio = (uint32_t)GPIOx;
        switch (stmGpio)
        {
            case (uint32_t)(GPIOA):
                *tiGpioPort = GPIO0;
                *tiMask     = GPIO_Pin;
                break;
            case (uint32_t)(GPIOB):
                *tiGpioPort = GPIO0;
                *tiMask     = GPIO_Pin << 16;
                break;
            case (uint32_t)(GPIOC):
                *tiGpioPort = GPIO1;
                *tiMask     = GPIO_Pin;
                break;
            case (uint32_t)(GPIOD):
                *tiGpioPort = GPIO1;
                *tiMask     = GPIO_Pin << 16;
                break;
            case (uint32_t)(GPIOE):
                *tiGpioPort = GPIO2;
                *tiMask     = GPIO_Pin;
                break;
            case (uint32_t)(GPIOF):
                *tiGpioPort = GPIO2;
                *tiMask     = GPIO_Pin << 16;
                break;
            case (uint32_t)(GPIOG):
                *tiGpioPort = GPIO3;
                *tiMask     = GPIO_Pin;
                break;
            default:
                retval = false;
                break;
        }
    }
    return retval;
}

static bool HAL_GPIO_ResetTiPinConfiguration(TI_GPIO_MappedPinInfo *tiPinInfo)
{
    bool retVal;

    retVal = false;
    if (NULL != tiPinInfo)
    {
        retVal = true;
        DL_GPIO_resetPincmRegister(tiPinInfo->pincm);
        DL_GPIO_disableInterrupt(tiPinInfo->port, tiPinInfo->pinMask);
        DL_GPIO_disableEvents(tiPinInfo->port, DL_GPIO_GEN_EVENT0, tiPinInfo->pinMask);
        DL_GPIO_disableEvents(tiPinInfo->port, DL_GPIO_GEN_EVENT1, tiPinInfo->pinMask);
        DL_GPIO_setPinsPolarity(tiPinInfo->port, DL_GPIO_PIN_EDGE_DISABLE(tiPinInfo->pinIndex),
                                DL_GPIO_BIT_MASK(tiPinInfo->pinIndex));
        DL_GPIO_disableOutput(tiPinInfo->port, tiPinInfo->pinMask);
    }
    return retVal;
}

void HAL_GPIO_Init(GPIO_TypeDef *GPIOx, GPIO_InitTypeDef *GPIO_Init)
{
    TI_GPIO_MappedPinInfo tiPinInfo;
    uint32_t              stm32PinMask;
    uint32_t              stm32PinIndex;
    uint32_t              stm32TriggerPolarity;
    uint64_t              tiTriggerPolarity;

    ASSERT(IS_GPIO_ALL_INSTANCE(GPIOx));

    if (NULL != GPIO_Init)
    {
        ASSERT(IS_GPIO_PIN(GPIO_Init->Pin));
        ASSERT(IS_GPIO_MODE(GPIO_Init->Mode));

        stm32PinMask = GPIO_Init->Pin;
        while (stm32PinMask != 0)
        {
            stm32PinIndex  = GPIO_PIN_GET_INDEX(stm32PinMask);
            stm32PinMask  &= ~(1 << stm32PinIndex);

            ASSERT(TI_HAL_GPIO_MapFromStm32g4Pins(GPIOx, stm32PinIndex, &tiPinInfo));

            if (false == DL_GPIO_isPowerEnabled(tiPinInfo.port))
            {
                DL_GPIO_enablePower(tiPinInfo.port);
                DL_Common_delayCycles(POWER_STARTUP_DELAY);
            }

            /* Put bits manipulated by this function in known states */
            ASSERT(HAL_GPIO_ResetTiPinConfiguration(&tiPinInfo));

            DL_GPIO_connectPeripheral(tiPinInfo.pincm, DL_GPIO_PERIPHERAL_CONNECTED);
            if ((GPIO_Init->Mode & GPIO_MODE) != MODE_ANALOG)
            {
                DL_GPIO_setPeripheralFunctionBits(tiPinInfo.pincm, 0x1);
            }

            if (((GPIO_Init->Mode & GPIO_MODE) == MODE_OUTPUT) || ((GPIO_Init->Mode & GPIO_MODE) == MODE_AF))
            {
                if (OUTPUT_OD == (OUTPUT_TYPE & GPIO_Init->Mode))
                {
                    DL_GPIO_setOpenDrain(tiPinInfo.pincm, DL_GPIO_HIZ_ENABLE);
                }
                else
                {
                    DL_GPIO_setOpenDrain(tiPinInfo.pincm, DL_GPIO_HIZ_DISABLE);
                }
            }

            if (((GPIO_Init->Mode & GPIO_MODE) != MODE_ANALOG) ||
                (((GPIO_Init->Mode & GPIO_MODE) == MODE_ANALOG) && (GPIO_Init->Pull != GPIO_PULLUP)))
            {
                /* Activate the Pull-up or Pull down resistor for the current IO */
                if (GPIO_PULLUP == GPIO_Init->Pull)
                {
                    DL_GPIO_setPullUpBit(tiPinInfo.pincm, DL_GPIO_PULLUP_ENABLE);
                    DL_GPIO_setPullDownBit(tiPinInfo.pincm, DL_GPIO_PULLDOWN_DISABLE);
                }
                else if (GPIO_PULLDOWN == GPIO_Init->Pull)
                {
                    DL_GPIO_setPullUpBit(tiPinInfo.pincm, DL_GPIO_PULLUP_DISABLE);
                    DL_GPIO_setPullDownBit(tiPinInfo.pincm, DL_GPIO_PULLDOWN_ENABLE);
                }
                else
                {
                    DL_GPIO_setPullUpBit(tiPinInfo.pincm, DL_GPIO_PULLUP_DISABLE);
                    DL_GPIO_setPullDownBit(tiPinInfo.pincm, DL_GPIO_PULLDOWN_DISABLE);
                }
            }

            /* Enable input for all cases except ANALOG mode.
             *
             * IMPORTANT: On this TI device (AM13E230x), the input and output
             * functional blocks operate in parallel, unlike some other MCU
             * architectures where the input buffer is disabled when output is
             * enabled. This design choice provides the following benefits:
             *
             * 1. HAL_GPIO_ReadPin() can read the actual pin state even when
             * configured as an output, enabling feedback/readback functionality.
             * 2. Open-drain outputs can properly sense when an external device is
             *    pulling the line low.
             * 3. Consistent behavior across all GPIO modes (except ANALOG).
             *
             * For ANALOG mode, input is disabled as the pin is typically connected
             * to an ADC or other analog peripheral where digital input sensing is
             * not required and could cause unnecessary power consumption.
             */
            if ((GPIO_Init->Mode & GPIO_MODE) != MODE_ANALOG)
            {
                DL_GPIO_setInputEnableBit(tiPinInfo.pincm, DL_GPIO_INPUT_ENABLE);
            }

            /* In case of Alternate function mode selection */
            if ((GPIO_Init->Mode & GPIO_MODE) == MODE_AF)
            {
                DL_GPIO_setPeripheralFunctionBits(tiPinInfo.pincm, GPIO_Init->Alternate);
            }
            else if ((GPIO_Init->Mode & GPIO_MODE) == MODE_INPUT)
            {
                /* all required bits are already programmed at this point */
            }
            else if ((GPIO_Init->Mode & GPIO_MODE) == MODE_OUTPUT)
            {
                /* all required bits are already programmed at this point */
            }
            else
            {
                DL_GPIO_connectPeripheral(tiPinInfo.pincm, DL_GPIO_PERIPHERAL_UNCONNECTED);
            }

            /*--------------------- EXTI Mode Configuration ------------------------*/
            /* Configure the External Interrupt or event for the current IO */
            if ((GPIO_Init->Mode & EXTI_MODE) != 0x00u)
            {
                stm32TriggerPolarity = TRIGGER_MODE & GPIO_Init->Mode;
                tiTriggerPolarity    = DL_GPIO_PIN_EDGE_DISABLE(0);

                if (0 != (TRIGGER_RISING & stm32TriggerPolarity))
                {
                    tiTriggerPolarity |= DL_GPIO_PIN_EDGE_RISE(tiPinInfo.pinIndex);
                }

                if (0 != (TRIGGER_FALLING & stm32TriggerPolarity))
                {
                    tiTriggerPolarity |= DL_GPIO_PIN_EDGE_FALL(tiPinInfo.pinIndex);
                }

                DL_GPIO_setPinsPolarity(tiPinInfo.port, tiTriggerPolarity, DL_GPIO_BIT_MASK(tiPinInfo.pinIndex));

                if (EXTI_IT == (GPIO_Init->Mode & EXTI_MODE))
                {
                    DL_GPIO_enableInterrupt(tiPinInfo.port, tiPinInfo.pinMask);
                }
                else if (EXTI_EVT == (GPIO_Init->Mode & EXTI_MODE))
                {
                    DL_GPIO_enableEvents(tiPinInfo.port, DL_GPIO_GEN_EVENT0, tiPinInfo.pinMask);
                    DL_GPIO_enableEvents(tiPinInfo.port, DL_GPIO_GEN_EVENT1, tiPinInfo.pinMask);
                }
                else
                {
                    DL_GPIO_disableInterrupt(tiPinInfo.port, tiPinInfo.pinMask);
                    DL_GPIO_disableEvents(tiPinInfo.port, DL_GPIO_GEN_EVENT0, tiPinInfo.pinMask);
                    DL_GPIO_disableEvents(tiPinInfo.port, DL_GPIO_GEN_EVENT1, tiPinInfo.pinMask);
                }
            }

            if (((GPIO_Init->Mode & GPIO_MODE) == MODE_OUTPUT) || ((GPIO_Init->Mode & GPIO_MODE) == MODE_AF))
            {
                DL_GPIO_enableOutput(tiPinInfo.port, tiPinInfo.pinMask);
            }
        }
    }
    else
    {
        /* do nothing */
    }
}

void HAL_GPIO_DeInit(GPIO_TypeDef *GPIOx, uint32_t GPIO_Pin)
{
    TI_GPIO_MappedPinInfo tiPinInfo;
    uint32_t              stm32PinMask;
    uint32_t              stm32PinIndex;

    ASSERT(IS_GPIO_ALL_INSTANCE(GPIOx));
    ASSERT(IS_GPIO_PIN(GPIO_Pin));

    stm32PinMask = GPIO_Pin;
    while (stm32PinMask != 0)
    {
        stm32PinIndex  = GPIO_PIN_GET_INDEX(stm32PinMask);
        stm32PinMask  &= ~(1 << stm32PinIndex);

        ASSERT(TI_HAL_GPIO_MapFromStm32g4Pins(GPIOx, stm32PinIndex, &tiPinInfo));
        ASSERT(HAL_GPIO_ResetTiPinConfiguration(&tiPinInfo));
    }
}

GPIO_PinState HAL_GPIO_ReadPin(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin)
{
    GPIO_Regs    *tiPort;
    uint32_t      readMask;
    GPIO_PinState pinStatus;

    ASSERT(IS_GPIO_PIN(GPIO_Pin));

    ASSERT(TI_HAL_GPIO_GetPinMask(GPIOx, GPIO_Pin, &tiPort, &readMask));
    if (0x0 != DL_GPIO_readPins(tiPort, readMask))
    {
        pinStatus = GPIO_PIN_SET;
    }
    else
    {
        pinStatus = GPIO_PIN_RESET;
    }
    return pinStatus;
}

void HAL_GPIO_WritePin(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin, GPIO_PinState PinState)
{
    GPIO_Regs *tiPort;
    uint32_t   tiPinMask;

    ASSERT(IS_GPIO_PIN(GPIO_Pin));
    ASSERT(IS_GPIO_PIN_ACTION(PinState));

    ASSERT(TI_HAL_GPIO_GetPinMask(GPIOx, GPIO_Pin, &tiPort, &tiPinMask));
    if (GPIO_PIN_SET == PinState)
    {
        DL_GPIO_setPins(tiPort, tiPinMask);
    }
    else
    {
        DL_GPIO_clearPins(tiPort, tiPinMask);
    }
}

void HAL_GPIO_TogglePin(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin)
{
    GPIO_Regs *tiPort;
    uint32_t   tiPinMask;

    ASSERT(IS_GPIO_PIN(GPIO_Pin));

    ASSERT(TI_HAL_GPIO_GetPinMask(GPIOx, GPIO_Pin, &tiPort, &tiPinMask));
    DL_GPIO_togglePins(tiPort, tiPinMask);
}

HAL_StatusTypeDef HAL_GPIO_LockPin(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin)
{
    UNUSED(GPIOx);
    UNUSED(GPIO_Pin);

    return HAL_OK;
}

void TI_HAL_GPIOx_IRQHandler(GPIO_Regs *GPIOx)
{
    uint8_t  tiPinIndex;
    uint32_t stm32PinMask;

    tiPinIndex = DL_GPIO_getPendingInterrupt(GPIOx);
    if (0 != tiPinIndex)
    {
        stm32PinMask = 1 << ((tiPinIndex - 1) & 0xf);
        HAL_GPIO_EXTI_IRQHandler(stm32PinMask);
    }
}

void HAL_GPIO_EXTI_IRQHandler(uint16_t GPIO_Pin)
{
    HAL_GPIO_EXTI_Callback(GPIO_Pin);
}

/**
 * @brief  EXTI line detection callback.
 * @param  GPIO_Pin: Specifies the port pin connected to corresponding EXTI
 * line.
 * @retval None
 */
__attribute__((weak)) void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    /* Prevent unused argument(s) compilation warning */
    UNUSED(GPIO_Pin);

    /* NOTE: This function should not be modified, when the callback is needed,
             the HAL_GPIO_EXTI_Callback could be implemented in the user file
     */
}
