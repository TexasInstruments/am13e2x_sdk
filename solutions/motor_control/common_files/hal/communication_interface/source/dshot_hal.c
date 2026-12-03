/*
 * Copyright (c) 2025 Texas Instruments Incorporated - http://www.ti.com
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

/*
 * dshot_hal.c — DShot Receiver Hardware Abstraction Layer Implementation
 *
 * Receiver-only HAL for DShot on AM13e230x.
 * Provides:
 *   - DMA0_CH2 configuration for RX (input capture) and TX (BiDShot reply)
 *   - TIMG4 timer initialization for input capture / PWM output
 *   - PA26 IOMUX configuration with pull-up
 *
 * No commander (TIMG12 / DMA CH1 / PA3) code is present in this file.
 *
 * Ported from Dshot_Standalone/hal.c (receiver portions only) and
 * Dshot_Standalone/main.c (SYSCFG_DL_APP_TIM_init, APP_TIMER_INIT).
 */

#include "dshot_hal.h"

/* ── DMA configuration: RX (peripheral → memory) ────────────────────────── */
/*
 * gAPP_DSHOT_TIMER_DMAConfigRX — DMA0_CH2 config for input capture.
 *
 * FULL_CH_REPEAT_SINGLE: the channel auto-reloads after each single transfer
 * so that every edge captured by TIMG4 triggers one 32-bit word transfer
 * from the CC register into dshotbuf1[].  The channel stays enabled until
 * HAL_DisableDSHOTTIMERDMATrigger() is called.
 *
 * Source: TIMG4 CC_01[0] — fixed (srcIncrement = UNCHANGED)
 * Dest:   dshotbuf1[]    — advances by one word per transfer (destIncrement = INCREMENT)
 * Width:  32-bit (TIMG4 CC register is 32-bit on MSPM0)
 * Trigger: TIMG4_0_GEN_EVENT1 = CC0_UP_EVENT (rising or falling edge capture)
 *
 * Adapted from Dshot_Standalone/hal.c gAPP_DSHOT_TIMER_DMAConfigRX:
 *   - transferMode changed from SINGLE to FULL_CH_REPEAT_SINGLE so the
 *     channel stays armed for all 32 half-period captures without software
 *     re-arming between edges.
 */
static const DL_DMA_Config gAPP_DSHOT_TIMER_DMAConfigRX = {
    .transferMode  = DL_DMA_FULL_CH_REPEAT_SINGLE_TRANSFER_MODE,
    .extendedMode  = DL_DMA_NORMAL_MODE,
    .destIncrement = DL_DMA_ADDR_INCREMENT,
    .srcIncrement  = DL_DMA_ADDR_UNCHANGED,
    .destWidth     = DL_DMA_WIDTH_WORD,
    .srcWidth      = DL_DMA_WIDTH_WORD,
    .trigger       = DL_DMA_TRIGGER_SOURCE_TIMG4_0_GEN_EVENT1,
    .triggerType   = DL_DMA_TRIGGER_TYPE_EXTERNAL,
};

/* ── DMA configuration: TX (memory → peripheral) ────────────────────────── */
/*
 * gAPP_DSHOT_TIMER_DMAConfigTX — DMA0_CH2 config for BiDShot reply.
 *
 * SINGLE: transfers all 23 words from dshotbuf2[] to the TIMG4 CC register
 * in one burst (one word per LOAD event), then stops and fires the DMA
 * complete interrupt so dshotdma() can call dshotreset().
 *
 * Source: dshotbuf2[] — advances by one word per transfer (srcIncrement = INCREMENT)
 * Dest:   TIMG4 CC_01[0] — fixed (destIncrement = UNCHANGED)
 * Width:  32-bit
 * Trigger: TIMG4_0_GEN_EVENT1 = LOAD_EVENT (one trigger per bit period)
 *
 * Taken verbatim from Dshot_Standalone/hal.c gAPP_DSHOT_TIMER_DMAConfigTX.
 */
static const DL_DMA_Config gAPP_DSHOT_TIMER_DMAConfigTX = {
    .transferMode  = DL_DMA_SINGLE_TRANSFER_MODE,
    .extendedMode  = DL_DMA_NORMAL_MODE,
    .destIncrement = DL_DMA_ADDR_UNCHANGED,
    .srcIncrement  = DL_DMA_ADDR_INCREMENT,
    .destWidth     = DL_DMA_WIDTH_WORD,
    .srcWidth      = DL_DMA_WIDTH_WORD,
    .trigger       = DL_DMA_TRIGGER_SOURCE_TIMG4_0_GEN_EVENT1,
    .triggerType   = DL_DMA_TRIGGER_TYPE_EXTERNAL,
};

/* ── HAL functions ───────────────────────────────────────────────────────── */

void HAL_setDSHOTTIMERDMATriggerRX(uint32_t destAddr, uint32_t transferSize)
{
    DL_DMA_initChannel(APP_DSHOT_TIMER_DMA_DMA_INST, APP_DSHOT_TIMER_DMA_CHANNEL_ID,
                       (DL_DMA_Config *)&gAPP_DSHOT_TIMER_DMAConfigRX);

    DL_DMA_setSrcAddr(APP_DSHOT_TIMER_DMA_DMA_INST, APP_DSHOT_TIMER_DMA_CHANNEL_ID,
                      (uint32_t)&TIMG4->COUNTERREGS.CC_01[0]);

    DL_DMA_setDestAddr(APP_DSHOT_TIMER_DMA_DMA_INST, APP_DSHOT_TIMER_DMA_CHANNEL_ID, destAddr);

    DL_DMA_setTransferSize(APP_DSHOT_TIMER_DMA_DMA_INST, APP_DSHOT_TIMER_DMA_CHANNEL_ID, transferSize);

    DL_DMA_enableChannel(APP_DSHOT_TIMER_DMA_DMA_INST, APP_DSHOT_TIMER_DMA_CHANNEL_ID);
}

void HAL_setDSHOTTIMERDMATriggerTX(uint32_t srcAddr, uint32_t transferSize)
{
    DL_DMA_initChannel(APP_DSHOT_TIMER_DMA_DMA_INST, APP_DSHOT_TIMER_DMA_CHANNEL_ID,
                       (DL_DMA_Config *)&gAPP_DSHOT_TIMER_DMAConfigTX);

    DL_DMA_setSrcAddr(APP_DSHOT_TIMER_DMA_DMA_INST, APP_DSHOT_TIMER_DMA_CHANNEL_ID, srcAddr);

    DL_DMA_setDestAddr(APP_DSHOT_TIMER_DMA_DMA_INST, APP_DSHOT_TIMER_DMA_CHANNEL_ID,
                       (uint32_t)&TIMG4->COUNTERREGS.CC_01[0]);

    DL_DMA_setTransferSize(APP_DSHOT_TIMER_DMA_DMA_INST, APP_DSHOT_TIMER_DMA_CHANNEL_ID, transferSize);

    DL_DMA_enableChannel(APP_DSHOT_TIMER_DMA_DMA_INST, APP_DSHOT_TIMER_DMA_CHANNEL_ID);
}

void HAL_DisableDSHOTTIMERDMATrigger(void)
{
    DL_DMA_disableChannel(APP_DSHOT_TIMER_DMA_DMA_INST, APP_DSHOT_TIMER_DMA_CHANNEL_ID);
}

bool HAL_isDSHOTTIMERDMAinTX(void)
{
    /*
     * When DMA0_CH2 is in TX mode (memory→peripheral), the destination
     * address does not increment (it always writes to the same CC register).
     * When in RX mode (peripheral→memory), the destination increments through
     * dshotbuf1[].  Checking destIncrement == UNCHANGED reliably distinguishes
     * the two directions without needing a separate flag variable.
     */
    return (DL_DMA_getDestIncrement(APP_DSHOT_TIMER_DMA_DMA_INST, APP_DSHOT_TIMER_DMA_CHANNEL_ID) ==
            DL_DMA_ADDR_UNCHANGED);
}

/* ── TIMG4 timer initialization ─────────────────────────────────────────── */

/*
 * Timer clock configuration to be sourced by BUSCLK /  (32000000 Hz)
 * timerClkFreq = (timerClkSrc / (timerClkDivRatio * (timerClkPrescale + 1)))
 *   32000000 Hz = 32000000 Hz / (1 * (0 + 1))
 */
static const DL_TimerG_ClockConfig gAPP_TIMClockConfig = {
    .clockSel = DL_TIMER_CLOCK_BUSCLK, .divideRatio = DL_TIMER_CLOCK_DIVIDE_1, .prescale = 0U};

/*
 * SYSCFG_DL_APP_TIM_init() — configure TIMG4 registers for DShot reception.
 *
 * Sets up:
 *   - Up-counting mode, repeat enabled, counter starts from 0 on enable
 *   - Load value = 0xFFFFFFFF (free-running during baud detection)
 *   - CC0 in capture mode, triggered on rising edge initially
 *     (entryirq() switches to both-edge capture after baud detection)
 *   - Counter reset on CC0 trigger (CZC = CCCTL0_ZCOND) so the timer
 *     measures the period between consecutive edges
 *   - CC0_UP_EVENT enabled as DMA trigger (route 2) and as NVIC interrupt
 *     source for entryirq() baud detection
 *   - Timer started immediately
 *
 * Adapted from Dshot_Standalone/main.c SYSCFG_DL_APP_TIM_init():
 *   - Removed the erroneous DL_TimerG_setCaptCompUpdateMethod call that
 *     referenced APP_COMMANDER_TIMER_INST instead of APP_TIMER_INST.
 *   - All other register writes are identical.
 */
static void SYSCFG_DL_APP_TIM_init(void)
{
    DL_TimerG_setClockConfig(APP_TIMER_INST, (DL_TimerG_ClockConfig *)&gAPP_TIMClockConfig);

    DL_TimerG_setLoadValue(APP_TIMER_INST, -1);

    DL_TimerG_setCounterMode(APP_TIMER_INST, DL_TIMER_COUNT_MODE_UP);

    DL_TimerG_setCounterRepeatMode(APP_TIMER_INST, DL_TIMER_REPEAT_MODE_ENABLED);

    DL_TimerG_setCounterValueAfterEnable(APP_TIMER_INST, DL_TIMER_COUNT_AFTER_EN_ZERO);

    DL_TimerG_setCaptureCompareCtl(
        APP_TIMER_INST, DL_TIMER_CC_MODE_CAPTURE,
        (DL_TIMER_CC_ZCOND_TRIG_RISE | DL_TIMER_CC_ACOND_TIMCLK | DL_TIMER_CC_CCOND_TRIG_RISE), DL_TIMER_CC_0_INDEX);

    DL_TimerG_setCaptureCompareInput(APP_TIMER_INST, DL_TIMER_CC_INPUT_INV_NOINVERT, DL_TIMER_CC_IN_SEL_CCPX,
                                     DL_TIMER_CC_0_INDEX);

    DL_TimerG_setCaptCompUpdateMethod(APP_TIMER_INST, DL_TIMER_CC_UPDATE_METHOD_ZERO_OR_LOAD_EVT,
                                      DL_TIMERG_CAPTURE_COMPARE_0_INDEX);

    DL_TimerG_setCounterControl(APP_TIMER_INST, DL_TIMER_CZC_CCCTL0_ZCOND, DL_TIMER_CAC_CCCTL0_ACOND,
                                DL_TIMER_CLC_CCCTL0_LCOND);

    DL_Timer_setCaptureCompareInputFilter(APP_TIMER_INST, DL_TIMER_CC_INPUT_FILT_CPV_CONSEC_PER,
                                          DL_TIMER_CC_INPUT_FILT_FP_PER_8, DL_TIMER_CC_0_INDEX);

    DL_Timer_enableCaptureCompareInputFilter(APP_TIMER_INST, DL_TIMER_CC_0_INDEX);

    DL_TimerG_startCounter(APP_TIMER_INST);

    DL_TimerG_clearInterruptStatus(APP_TIMER_INST, DL_TIMERG_INTERRUPT_LOAD_EVENT | DL_TIMERG_INTERRUPT_CC0_UP_EVENT);

    DL_TimerG_enableInterrupt(APP_TIMER_INST, DL_TIMERG_INTERRUPT_CC0_UP_EVENT);

    DL_TimerG_enableEvent(APP_TIMER_INST, DL_TIMERG_GEN_EVENT1, (DL_TIMER_EVENT_CC0_UP_EVENT));

    DL_TimerG_enableClock(APP_TIMER_INST);

    DL_TimerG_setCCPDirection(APP_TIMER_INST, DL_TIMER_CC0_INPUT);
}

void APP_TIMER_INIT(void)
{
    DL_TimerG_reset(APP_TIMER_INST);

    DL_TimerG_enablePower(APP_TIMER_INST);
    DL_Common_delayCycles(20000);

    SYSCFG_DL_APP_TIM_init();

    // IOMUX Setting

    /* Configuring internal pullup */
    /* note that internal pullup is not enough for high speed, still external pullup is required*/
    DL_GPIO_initPeripheralOutputFunctionFeatures(APP_RECEIVER_GPIO_PINCM, APP_RECEIVER_GPIO_PINFUNC,
                                                 DL_GPIO_INVERSION_DISABLE, DL_GPIO_RESISTOR_PULL_UP,
                                                 DL_GPIO_DRIVE_STRENGTH_LOW, DL_GPIO_HIZ_ENABLE);

    /* set pin to input */
    DL_GPIO_setInputEnableBit(APP_RECEIVER_GPIO_PINCM, DL_GPIO_INPUT_ENABLE);
}
