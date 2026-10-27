/*
 * Copyright (c) 2021 Texas Instruments Incorporated - http://www.ti.com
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
 *
 */
#ifdef DRV8139EVM_REVA
#include "drv8139_interface.h"
#include "hal_gate_driver.h"

void HAL_DRV8139_Init(void const *handle)
{
}  // HAL_setupGate() function

void HAL_enableDRV8139(void const *handle)
{
    return;
}  // HAL_setupGate() function

const HAL_GD_vTable_t halDRV8139FnTable = {
    .initGateDriver   = HAL_DRV8139_Init,
    .enableGateDriver = HAL_enableDRV8139,
};
const HAL_GD_DATA_Obj drv8139Data_M1 = {.gdCurrOffset           = DRV8139_IDC_OFFSET_AD,
                                        .gdCurrSampDelay        = DRV8139_DCLINKSS_SAMPLE_DELAY,
                                        .gdCurrSensDelay        = DRV8139_DCLINKSS_MIN_DURATION,
                                        .gdCurrentSF            = DRV8139_CURRENT_SF,
                                        .gdMaxCurrentA          = DRV8139_ADC_FULL_SCALE_CURRENT_A,
                                        .gdVolSF                = DRV8139_VOLTAGE_SF,
                                        .gdPhVoltOffsetSF       = DRV8139_VA_OFFSET_SF,
                                        .gdVolFilterPoleFreqRPS = DRV8139_VOLTAGE_FILTER_POLE_rps,
                                        .gdOverVolVal           = DRV8139_OVER_VOLTAGE_FAULT_V,
                                        .gdUnderVolVal          = DRV8139_UNDER_VOLTAGE_FAULT_V,
                                        .gdCurrSign             = DRV8139_SIGN_CURRENT_SF};
#endif
