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

#include "app_cfg.h"
#include "arch_interrupt.h"

void App_Lin_BoardInit(void)
{
    /* SYSOSC 32 MHz / 8 * 125 / 2 = 250 MHz CPU; BUSCLK is 125 MHz.
     * qDiv stores the multiplier minus one. Configure flash before raising the clock. */
    DL_SYSCTL_SYSPLLConfig pllConfig = {
        .sysPLLRef  = DL_SYSCTL_SYSPLL_REF_SYSOSC,
        .inputFreq  = DL_SYSCTL_SYSPLL_INPUT_FREQ_4_8_MHZ,
        .pDiv       = DL_SYSCTL_SYSPLL_PDIV_8,
        .qDiv       = 124U,
        .enableCLK1 = DL_SYSCTL_SYSPLL_CLK1_ENABLE,
        .enableCLK0 = DL_SYSCTL_SYSPLL_CLK0_ENABLE,
        .rDivClk1   = DL_SYSCTL_SYSPLL_RDIVCLK1_DIV2,
        .rDivClk0   = DL_SYSCTL_SYSPLL_RDIVCLK0_DIV2,
    };

    Arch_Interrupt_Disable(APP_LIN_CONTROLLER_IRQ);
    Arch_Interrupt_Disable(APP_LIN_TARGET_IRQ);
    DL_FRI_disableDLB();
    DL_FRI_disableCache();
    DL_FRI_setReadWaitStates(4U);
    DL_FRI_enableDLB();
    DL_FRI_enableCache();

    DL_SYSCTL_configSYSPLL(&pllConfig);
    DL_SYSCTL_enablePLLDivider(DL_SYSCTL_PLL_DIVIDER_DIV4);
    DL_SYSCTL_switchMCLKfromSYSOSCtoHSCLK(DL_SYSCTL_HSCLK_SOURCE_SYSPLL);
    DL_SYSCTL_enablePLLDivider(DL_SYSCTL_PLL_DIVIDER_DIV2);
    DL_Common_delayCycles(20U);
    while ((DL_SYSCTL_getClockStatus() & SYSCTL_CLKSTATUS_HSCLKMUX_MASK) != DL_SYSCTL_CLK_STATUS_MCLK_SOURCE_HSCLK)
    {
        /* Wait for the startup clock switch, before starting any LIN transfer. */
    }
    DL_SYSCTL_disablePLLDivider();
    DL_Common_delayCycles(20U);
    while ((DL_SYSCTL_getClockStatus() & SYSCTL_CLKSTATUS_HSCLKMUX_MASK) != DL_SYSCTL_CLK_STATUS_MCLK_SOURCE_HSCLK)
    {
        /* Complete clock startup before peripheral configuration. */
    }
    DL_SYSCTL_setMCLKDivider(DL_SYSCTL_MCLK_DIV_2_DIV_4);

    DL_GPIO_reset(GPIO0);
    DL_GPIO_reset(GPIO1);
    DL_GPIO_enablePower(GPIO0);
    DL_GPIO_enablePower(GPIO1);
    DL_UART_reset(APP_LIN_CONTROLLER_INST);
    DL_UART_reset(APP_LIN_TARGET_INST);
    DL_UART_enablePower(APP_LIN_CONTROLLER_INST);
    DL_UART_enablePower(APP_LIN_TARGET_INST);

    /* Board logic-level loopback: TX releases high; all four pins have pull-ups. */
    DL_GPIO_initPeripheralOutputFunctionFeatures(IOMUX_PINCM_PA22, IOMUX_PA22_UC2_TX_SDA, DL_GPIO_INVERSION_DISABLE,
                                                 DL_GPIO_RESISTOR_PULL_UP, DL_GPIO_DRIVE_STRENGTH_LOW,
                                                 DL_GPIO_HIZ_ENABLE);
    DL_GPIO_initPeripheralInputFunctionFeatures(IOMUX_PINCM_PA23, IOMUX_PA23_UC2_RX_SCL, DL_GPIO_INVERSION_DISABLE,
                                                DL_GPIO_RESISTOR_PULL_UP, DL_GPIO_WAKEUP_DISABLE);
    DL_GPIO_initPeripheralOutputFunctionFeatures(IOMUX_PINCM_PA11, IOMUX_PA11_UC5_TX_SDA, DL_GPIO_INVERSION_DISABLE,
                                                 DL_GPIO_RESISTOR_PULL_UP, DL_GPIO_DRIVE_STRENGTH_LOW,
                                                 DL_GPIO_HIZ_ENABLE);
    DL_GPIO_initPeripheralInputFunctionFeatures(IOMUX_PINCM_PB11, IOMUX_PB11_UC5_RX_SCL, DL_GPIO_INVERSION_DISABLE,
                                                DL_GPIO_RESISTOR_PULL_UP, DL_GPIO_WAKEUP_DISABLE);
}
