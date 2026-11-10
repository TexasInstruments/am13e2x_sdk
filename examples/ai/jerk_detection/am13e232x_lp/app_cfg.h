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

#ifndef APP_CFG_H
#define APP_CFG_H

/* SDK includes */
#include "arch_interrupt.h"
#include <driverlib.h>
#include "Spi_Hal.h"
#include "Uart_Hal.h"

/* ========================================================================== */
/*                 UART Configuration (DAP)                                   */
/* ========================================================================== */

/* UC4 UART is used as it routes to the USB-UART bridge */
#define APP_DAP_UART_INSTANCE      (UC4_INST_PTR)
#define APP_DAP_UART_IRQ           (UC4_INT_IRQn)
#define APP_DAP_UART_IOMUX_TX      (IOMUX_PINCM_PA0)
#define APP_DAP_UART_IOMUX_TX_FUNC (IOMUX_PA0_UC4_TX_SDA_PICO)
#define APP_DAP_UART_IOMUX_RX      (IOMUX_PINCM_PA1)
#define APP_DAP_UART_IOMUX_RX_FUNC (IOMUX_PA1_UC4_RX_SCL_SCLK)
#define APP_DAP_UART_BAUDRATE_BPS  (921600U)

#define App_Dap_Uart_IRQHandler(void) UC4_IRQHandler(void)

/* ========================================================================== */
/*                 SPI Configuration (BMI270)                                 */
/* ========================================================================== */

#define APP_BMI270_SPI_INSTANCE    (UC3_INST_PTR)
#define APP_BMI270_SPI_IRQ         (UC3_INT_IRQn)
#define APP_BMI270_PICO_PINCM      IOMUX_PINCM_PB10
#define APP_BMI270_PICO_IOMUX_FUNC IOMUX_PB10_UC3_TX_SDA_PICO
#define APP_BMI270_POCI_PINCM      IOMUX_PINCM_PA20
#define APP_BMI270_POCI_IOMUX_FUNC IOMUX_PA20_UC3_RTS_POCI
#define APP_BMI270_SCLK_PINCM      IOMUX_PINCM_PB5
#define APP_BMI270_SCLK_IOMUX_FUNC IOMUX_PB5_UC3_RX_SCL_SCLK
#define APP_BMI270_SPI_BITRATE_HZ  (2000000U)

#define App_Bmi270_Spi_IRQHandler(void) UC3_IRQHandler(void)

/* ========================================================================== */
/*                 GPIO CS Configuration (BMI270)                             */
/* ========================================================================== */

#define APP_BMI270_CS_PINCM    IOMUX_PINCM_PB15
#define APP_BMI270_CS_PIN_MASK DL_GPIO_PIN(15)
#define APP_BMI270_CS_PIN_PORT GPIO1

/* ========================================================================== */
/*                        Function Prototypes                                 */
/* ========================================================================== */

/**
 *  @brief Initialize UART for DAP communication
 *
 *  @param[in,out] instancePtr Pointer to UART instance handle
 *
 *  @return UART_HAL_ERROR_NONE on success, non-zero error code on failure
 */
sint32 App_Dap_UartInit(Uart_Hal_InstanceType *instancePtr);

/**
 *  @brief Initialize SPI for BMI270 communication
 *
 *  @param[in,out] instancePtr Pointer to SPI instance handle
 *
 *  @return SPI_HAL_ERROR_NONE on success, non-zero error code on failure
 */
sint32 App_Bmi270_SpiInit(Spi_Hal_InstanceType *instancePtr);

/**
 *  @brief Initialize GPIO pins for application (SPI and CS pin for BMI270)
 */
void App_Pin_Init(void);

#endif /* APP_CFG_H */
