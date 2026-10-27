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

/**
 * \file DRV8139_Interface.h
 * \brief DRV8139 Gate Driver Interface definitions
 *
 * \defgroup DRV8139_MODULE DRV8139 Gate Driver Module
 * \brief Hardware interface definitions for DRV8139 gate driver
 * @{
 */

#ifndef DRV8139_INTERFACE_H
#define DRV8139_INTERFACE_H

#ifdef __cplusplus
extern "C" {
#endif

#ifdef DRV8139EVM_REVA
#include "stdint.h"
#include "hal.h"

//! \brief Defines the maximum voltage at the AD converter
#define DRV8139_ADC_FULL_SCALE_VOLTAGE_V (18.83)  // 24K/5.1K

//! \brief Defines the analog voltage filter pole location, Hz
#define DRV8139_VOLTAGE_FILTER_POLE_Hz (326.6255675f)  // 110k/4.99k/100nF

//! \brief Defines the maximum current at the AD converter
//! Set the gain of the CSA, the value should be set accordingly.
//! CSAGAIN=20V/V
#define DRV8139_ADC_FULL_SCALE_CURRENT_A (23.57f)  // Rs=0.007/gain=20

//! \brief Defines the voltage scale factor for the system
//!
#define DRV8139_VOLTAGE_SF (DRV8139_ADC_FULL_SCALE_VOLTAGE_V / 4096.0f)

//! \brief Defines the current scale factor for the system
//!
#define DRV8139_CURRENT_SF (DRV8139_ADC_FULL_SCALE_CURRENT_A / 4096.0f)

//! \brief Defines the current scale invert factor for the system
//!
#define DRV8139_CURRENT_INV_SF (4096.0f / DRV8139_ADC_FULL_SCALE_CURRENT_A)

//! \brief Defines the analog voltage filter pole location, rad/s
//!
#define DRV8139_VOLTAGE_FILTER_POLE_rps (MATH_TWO_PI * DRV8139_VOLTAGE_FILTER_POLE_Hz)

//! \brief Defines the sign of the current_sf based on
//!        the polarity of the current feedback circuit
//!
//!        the "sign" = -1.0f if the current feedback polarity is positive that
//!        means the same pin of the shunt resistor is connected to ground and
//!        is also connected to the noninverting pin (+) of the operational amplifier
//!
//!        the "sign" = 1.0f if the current feedback polarity is negative that
//!        means the same pin of the shunt resistor is connected to ground and
//!        is also connected to the inverting pin (-) of the operational amplifier
#define DRV8139_SIGN_CURRENT_SF (1.0f)

//! \brief ADC current offsets for dc-link
#define DRV8139_IDC_OFFSET_AD (0.0f)  // Open

//! \brief ADC current offset for CMPSS
#define DRV8139_IDC_OFFSET_CMPSS (uint16_t)(DRV8139_IDC_OFFSET_AD)

#define DRV8139_IDC_OFFSET_AD_MAX (DRV8139_IDC_OFFSET_AD + 100.0f)
#define DRV8139_IDC_OFFSET_AD_MIN (DRV8139_IDC_OFFSET_AD - 100.0f)

//! \brief ADC voltage offsets for A, B, and C phases
#define DRV8139_VA_OFFSET_SF (0.0f)
#define DRV8139_VB_OFFSET_SF (0.0f)
#define DRV8139_VC_OFFSET_SF (0.0f)

//! \brief ADC voltage offsets for A, B, and C phases
#define DRV8139_VA_OFFSET_SF_MAX (DRV8139_VA_OFFSET_SF + 0.05)
#define DRV8139_VB_OFFSET_SF_MAX (DRV8139_VB_OFFSET_SF + 0.05)
#define DRV8139_VC_OFFSET_SF_MAX (DRV8139_VC_OFFSET_SF + 0.05)

#define DRV8139_VA_OFFSET_SF_MIN (DRV8139_VA_OFFSET_SF - 0.05)
#define DRV8139_VB_OFFSET_SF_MIN (DRV8139_VB_OFFSET_SF - 0.05)
#define DRV8139_VC_OFFSET_SF_MIN (DRV8139_VC_OFFSET_SF - 0.05)

//! \brief DC bus over voltage threshold
#define DRV8139_OVER_VOLTAGE_FAULT_V (17.5f)

//! \brief DC bus over voltage threshold
#define DRV8139_OVER_VOLTAGE_NORM_V (16.0f)

//! \brief DC bus under voltage threshold
#define DRV8139_UNDER_VOLTAGE_FAULT_V (8.0f)

//! \brief DC bus under voltage threshold
#define DRV8139_UNDER_VOLTAGE_NORM_V (9.0f)

// Tdt  =  55 ns (Dead-time between top and bottom switch)
// Tpd  = 140 ns (Gate driver propagation delay)
// Tr   = 136 ns (Rise time of amplifier including power switches turn on time)
// Ts   = 800 ns (Settling time of amplifier)
// Ts&h = 100 ns (ADC sample&holder = 1+(9)+2 = 12 SYSCLK)
// T_MinAVDuration = Tdt+Tr+Tpd+Ts+Ts&h
//                 = 55+140+136+800+100 = 1231(ns) => 148 SYSCLK cycles

//! \brief Defines the minimum duration, Clock Cycle - Dead Time + Propagation Delay + Amplifier Settling Time + ADC
//! Sampling Time + Rise Time
#define DRV8139_DCLINKSS_MIN_DURATION 2.625f  // 525@200M - 2.625uS

// T_SampleDelay   = Tdt+Tpd+Tr+Ts
//                 = 55+140+136+800     = 1131(ns) => 136 SYSCLK cycles

//! \brief Defines the sample delay, Clock Cycle : DRV8139_DCLINKSS_SAMPLE_DELAY - ADC Sampling Time.

#define DRV8139_DCLINKSS_SAMPLE_DELAY 2.45f  // 490@200M  //(280)      //

//! \brief Defines the Propagation Delay of Gate Driver in uS
//!
#define DRV8139_GD_PROP_DELAY (0.25f)

/* ADC Interrupt configurations for Single Shunt - To be Moved to the Common Interface*/

typedef struct _HAL_MTR_Obj_ *HAL_MTR_Handle;

/**
 * \brief HAL Gate Driver object for DRV8139
 *
 * Contains GPIO configuration for gate driver sleep and enable pins.
 */
typedef struct _HAL_DRV8139_Obj_
{
    uint32_t gateSlew_0;         //!< GPIO port base address for nSLEEP pin
    uint32_t gateSlew_0GPIONum;  //!< GPIO pin number for nSLEEP

    uint32_t gateSlew_1;         //!< GPIO port base address for driver off pin
    uint32_t gateSlew_1GPIONum;  //!< GPIO pin number for driver off

} HAL_DRV8139_Obj;

#ifdef __cplusplus
}
#endif

#endif /* DRV8139EVM_REVA */

#endif /* DRV8139_INTERFACE_H */

/** @} */
