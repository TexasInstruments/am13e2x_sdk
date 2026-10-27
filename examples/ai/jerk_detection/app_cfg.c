/*
 *  Copyright (C) 2026 Texas Instruments Incorporated
 *
 *  Redistribution and use in source and binary forms, with or without
 *  modification, are permitted provided that the following conditions
 *  are met:
 *
 *    Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *
 *    Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the
 *    distribution.
 *
 *    Neither the name of Texas Instruments Incorporated nor the names of
 *    its contributors may be used to endorse or promote products derived
 *    from this software without specific prior written permission.
 *
 *  THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 *  "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 *  LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
 *  A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
 *  OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
 *  SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
 *  LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
 *  DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
 *  THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 *  (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 *  OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/* App includes */
#include "app_cfg.h"

/* SDK includes */
#include "Bmi270_Hal.h"

/* ========================================================================== */
/*                 Public Functions                                           */
/* ========================================================================== */

sint32 App_Dap_UartInit(Uart_Hal_InstanceType *instancePtr)
{
    sint32                  status;
    Uart_Hal_InitParamsType initParams;

    Uart_Hal_InitParamsSetDefault(&initParams);
    initParams.BaudRateBps = APP_DAP_UART_BAUDRATE_BPS;
    initParams.HwRegsPtr   = APP_DAP_UART_INSTANCE;

    status = Uart_Hal_Init(instancePtr, &initParams);

    if (UART_HAL_ERROR_NONE == status)
    {
        /* Register and enable UART interrupt */
        Arch_Interrupt_Disable(APP_DAP_UART_IRQ);
        Arch_Interrupt_Clear(APP_DAP_UART_IRQ);
        Arch_Interrupt_Enable(APP_DAP_UART_IRQ);
    }

    return status;
}

sint32 App_Bmi270_SpiInit(Spi_Hal_InstanceType *instancePtr)
{
    sint32                 status;
    Spi_Hal_InitParamsType initParams;

    Spi_Hal_InitParamsSetDefault(&initParams);
    initParams.HwRegsPtr   = APP_BMI270_SPI_INSTANCE;
    initParams.Mode        = SPI_HAL_MODE_CONTROLLER;
    initParams.DataWidth   = SPI_HAL_DATA_WIDTH_8;
    initParams.FrameFormat = SPI_HAL_FRAMEFORMAT_MOTO_4WIRE_POL0_PHA1;
    initParams.BitRateHz   = APP_BMI270_SPI_BITRATE_HZ;

    status = Spi_Hal_Init(instancePtr, &initParams);

    if (SPI_HAL_ERROR_NONE == status)
    {
        /* Register and enable SPI interrupt */
        Arch_Interrupt_Disable(APP_BMI270_SPI_IRQ);
        Arch_Interrupt_Clear(APP_BMI270_SPI_IRQ);
        Arch_Interrupt_Enable(APP_BMI270_SPI_IRQ);
    }

    return status;
}

void App_Pin_Init(void)
{
    /* Configure UART pins */
    DL_GPIO_initPeripheralOutputFunction(APP_DAP_UART_IOMUX_TX, APP_DAP_UART_IOMUX_TX_FUNC);
    DL_GPIO_initPeripheralInputFunction(APP_DAP_UART_IOMUX_RX, APP_DAP_UART_IOMUX_RX_FUNC);

    /* Configure SPI pins */
    DL_GPIO_initPeripheralOutputFunction(APP_BMI270_PICO_PINCM, APP_BMI270_PICO_IOMUX_FUNC);
    DL_GPIO_initPeripheralInputFunctionFeatures(APP_BMI270_POCI_PINCM, APP_BMI270_POCI_IOMUX_FUNC,
                                                DL_GPIO_INVERSION_DISABLE, DL_GPIO_RESISTOR_NONE,
                                                DL_GPIO_WAKEUP_DISABLE);
    DL_GPIO_initPeripheralOutputFunction(APP_BMI270_SCLK_PINCM, APP_BMI270_SCLK_IOMUX_FUNC);

    /* Configure CS pin as digital output (active low, start high) */
    DL_GPIO_initDigitalOutput(APP_BMI270_CS_PINCM);
    DL_GPIO_setPins(APP_BMI270_CS_PIN_PORT, APP_BMI270_CS_PIN_MASK);
    DL_GPIO_enableOutput(APP_BMI270_CS_PIN_PORT, APP_BMI270_CS_PIN_MASK);
}

void Bmi270_Hal_CsAssert(void)
{
    DL_GPIO_clearPins(APP_BMI270_CS_PIN_PORT, APP_BMI270_CS_PIN_MASK);
}

void Bmi270_Hal_CsDeassert(void)
{
    DL_GPIO_setPins(APP_BMI270_CS_PIN_PORT, APP_BMI270_CS_PIN_MASK);
}
