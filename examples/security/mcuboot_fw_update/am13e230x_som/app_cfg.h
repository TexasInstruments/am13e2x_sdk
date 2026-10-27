/*
 * Copyright (C) 2026 Texas Instruments Incorporated
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * Redistributions of source code must retain the above copyright
 * notice, this list of conditions and the following disclaimer.
 *
 * Redistributions in binary form must reproduce the above copyright
 * notice, this list of conditions and the following disclaimer in the
 * documentation and/or other materials provided with the distribution.
 *
 * Neither the name of Texas Instruments Incorporated nor the names of
 * its contributors may be used to endorse or promote products derived
 * from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 * "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 * LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
 * A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
 * OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
 * SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
 * LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
 * DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
 * THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#ifndef APP_CFG_H
#define APP_CFG_H

/* SDK includes */
#include "device.h"

/* SysConfig-generated includes */
#include "ti_sdk_dl_config.h"
#include "ti_sdk_hal_config.h"

/* ========================================================================== */
/*                 Global variables                                           */
/* ========================================================================== */

#ifdef ENABLE_SIGNING_ROM
static const uint8_t App_McubootSignatureHeader[128] __attribute__((section(".header"), used)) = {
    0x00U /* Dummy initialization — will be updated with actual header binary */
};

static const uint8_t App_McubootSignatureTrailer[44] __attribute__((section(".trailer"), used)) = {
    0x00U /* Dummy initialization — will be updated with actual trailer binary */
};
#endif

#ifdef ENABLE_SIGNING_MCUBOOT
static const uint8_t App_McubootSignatureHeader[32] __attribute__((section(".header"), used)) = {
    0x00U /* Dummy initialization — will be updated with actual header binary */
};

static const uint8_t App_McubootSignatureTrailer[24] __attribute__((section(".trailer"), used)) = {
    0x00U /* Dummy initialization — will be updated with actual trailer binary */
};
#endif

/* ========================================================================== */
/*                 AM13E230X Flash Layout                                     */
/* ========================================================================== */

/*
 * Target flash address for the new firmware image.
 * MCUBoot occupies the first 0x10000 bytes (64 KB) for its
 * header and trailer metadata. The application image for bank 1 begins at
 * 0x50000 (bank 1 physical start 0x40000 + 0x10000 MCUBoot offset).
 */
#define APP_FW_UPDATE_BANK_ADDRESS (0x50000U)

/* ========================================================================== */
/*                 Timer LED Blink Config                                     */
/* ========================================================================== */

/* APP_TIMER_0 ISR fires every 50 us on this board (SysConfig) */
#define APP_TIMER_ISR_PERIOD_US (50U)

/* Desired LED toggle period */
#define APP_TIMER_LED_TOGGLE_PERIOD_MS (500U)

/* ISR ticks between LED toggles: 500 ms / 50 us = 10000 */
#define APP_TIMER_LED_TOGGLE_TICKS ((uint32)((APP_TIMER_LED_TOGGLE_PERIOD_MS * 1000U) / APP_TIMER_ISR_PERIOD_US))

/* ========================================================================== */
/*                 LED Pin Aliases                                            */
/* ========================================================================== */

/* PIN_0/PIN_1 are both on GPIO3 on this board (PD5/PD6), so SysConfig shares
 * one port macro across the whole GPIO_GRP_0 group. */
#define APP_HEARTBEAT_LED_PORT GPIO_GRP_0_PORT
#define APP_HEARTBEAT_LED_PIN  GPIO_GRP_0_PIN_0_PIN

#define APP_STATUS_LED_PORT GPIO_GRP_0_PORT
#define APP_STATUS_LED_PIN  GPIO_GRP_0_PIN_1_PIN

/* ========================================================================== */
/*                 Status LED Blink Config                                    */
/* ========================================================================== */

/* Toggle period while an update is in progress (READY/DOWNLOADING) */
#define APP_STATUS_LED_SLOW_BLINK_PERIOD_MS (250U)

/* Toggle period while in ERROR state */
#define APP_STATUS_LED_FAST_BLINK_PERIOD_MS (50U)

/* Ticks per toggle; clamped to a minimum of 1 in case the desired period is
 * finer than what APP_TIMER_ISR_PERIOD_US can resolve on a given board. */
#define APP_STATUS_LED_SLOW_BLINK_TICKS                                                       \
    ((uint32)(((APP_STATUS_LED_SLOW_BLINK_PERIOD_MS * 1000U) / APP_TIMER_ISR_PERIOD_US) > 0U  \
                  ? ((APP_STATUS_LED_SLOW_BLINK_PERIOD_MS * 1000U) / APP_TIMER_ISR_PERIOD_US) \
                  : 1U))
#define APP_STATUS_LED_FAST_BLINK_TICKS                                                       \
    ((uint32)(((APP_STATUS_LED_FAST_BLINK_PERIOD_MS * 1000U) / APP_TIMER_ISR_PERIOD_US) > 0U  \
                  ? ((APP_STATUS_LED_FAST_BLINK_PERIOD_MS * 1000U) / APP_TIMER_ISR_PERIOD_US) \
                  : 1U))

/* ========================================================================== */
/*                 MCUBoot Signing Support                                    */
/* ========================================================================== */

/*
 * When built with ENABLE_SIGNING (signed target), reserve flash sections for
 * the MCUBoot image header and trailer. These placeholders are replaced with
 * the actual signature data by the post-build signing step.
 */
#ifdef ENABLE_SIGNING
static const uint8_t App_SignatureHeader[128] __attribute__((section(".header"), used)) = {
    0x00U /* Placeholder — replaced by post-build signing */
};

static const uint8_t App_SignatureTrailer[44] __attribute__((section(".trailer"), used)) = {
    0x00U /* Placeholder — replaced by post-build signing */
};
#endif

/* ========================================================================== */
/*                 Common Function Prototypes                                 */
/* ========================================================================== */

static inline void App_Init(void)
{
    Device_Init();
    SYSCFG_DL_init();
    (void)SYSCFG_HAL_Init();
}

#endif /* APP_CFG_H */
