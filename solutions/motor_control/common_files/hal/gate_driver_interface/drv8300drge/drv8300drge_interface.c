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
/* Ported by Andre Tseng (2026-05-18) from DRV8323RH reference project.
 * DRV8300DRGE powers on immediately with no GPIO handshake; both Init and
 * Enable are intentional no-ops.  OST2 (nFAULT trip) is disabled via
 * GateDriverFaultTZSource=0 in drv8300drge_3sh_config.c.
 */
#ifdef BSXL8300DRGE_REVA
#include "drv8300drge_interface.h"
#include "hal_gate_driver.h"

void HAL_DRV8300_Init(void const *handle)
{
}

void HAL_enableDRV8300(void const *handle)
{
    // DRV8300DRGE has no GPIO control pins — no action needed
}  // HAL_enableDRV8300()

const HAL_GD_vTable_t halDRV8300FnTable = {
    .initGateDriver   = HAL_DRV8300_Init,
    .enableGateDriver = HAL_enableDRV8300,
};
const HAL_GD_DATA_Obj drv8300Data_M1 = {.gdCurrOffset           = DRV8300_IDC_OFFSET_AD,
                                        .gdCurrSampDelay        = 0,
                                        .gdCurrSensDelay        = 0,
                                        .gdCurrentSF            = DRV8300_CURRENT_SF,
                                        .gdMaxCurrentA          = DRV8300_ADC_FULL_SCALE_CURRENT_A,
                                        .gdVolSF                = DRV8300_VOLTAGE_SF,
                                        .gdPhVoltOffsetSF       = DRV8300_VA_OFFSET_SF,
                                        .gdVolFilterPoleFreqRPS = DRV8300_VOLTAGE_FILTER_POLE_rps,
                                        .gdOverVolVal           = DRV8300_OVER_VOLTAGE_FAULT_V,
                                        .gdUnderVolVal          = DRV8300_UNDER_VOLTAGE_FAULT_V,
                                        .gdCurrSign             = DRV8300_SIGN_CURRENT_SF};
#endif
