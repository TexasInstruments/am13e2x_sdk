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

#include "driverlib.h"
#include "ti_sdk_sysconfig.h"
#include "device.h"

static inline void App_Init(void)
{
    (void)Device_Init();
    (void)SYSCFG_Init();
}

/* UART hardware register base — used for MPU region config in user1 task */
#define APP_MPU_DEMO_CFG_UART_BASE ((uintptr_t)((const DL_UNICOMM_Inst_Regs *)SYSCFG_HAL_APP_UART_HWREGPTR)->uart)

/* GPIO hardware register base and LED pin — used for MPU region config in user2 task */
#define APP_MPU_DEMO_CFG_LED_GPIO_BASE (GPIO_LEDS_PORT_BASE)
#define APP_MPU_DEMO_CFG_LED_GPIO_PIN  (GPIO_LEDS_LED1_PIN)

/* Round up to the nearest multiple of 32 (ARMv8-M MPU region granularity). */
#define APP_MPU_DEMO_CFG_ALIGN_UP_32(x) (((uint32_t)(x) + 31U) & ~31U)

/* MPU region sizes — sized to cover the full hardware register struct, rounded up to the
 * 32-byte alignment required by the ARMv8-M MPU. */
#define APP_MPU_DEMO_CFG_UART_REGION_SIZE_BYTES APP_MPU_DEMO_CFG_ALIGN_UP_32(sizeof(UNICOMMUART_Regs))
#define APP_MPU_DEMO_CFG_GPIO_REGION_SIZE_BYTES APP_MPU_DEMO_CFG_ALIGN_UP_32(sizeof(GPIO_Regs))

#endif /* APP_CFG_H */
