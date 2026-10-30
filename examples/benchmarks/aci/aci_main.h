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

#ifndef _ACI_MAIN_H
#define _ACI_MAIN_H

//
// Algorithm headers
//
#include "aci.h"
#include "aci_const.h"
#include "park.h"
#include "ipark.h"
#include "aci_fe.h"
#include "aci_fe_const.h"
#include "aci_se.h"
#include "aci_se_const.h"
#include "pid_reg3.h"
#include "clarke.h"
#include "iclarke.h"
#include "svgen.h"

//
// ADC phase-current scaling
//   Ia = (raw_ADC - Ia_ADJUST_BASELINE) / Ia_ADJUST_FACTOR
//
#define Ia_ADJUST_FACTOR   1000
#define Ia_ADJUST_BASELINE 2700

#define ADJUST_Ia_OUTPUT(x) (((x) * Ia_ADJUST_FACTOR) + Ia_ADJUST_BASELINE)
#define ADJUST_Ia_INPUT(x)  (((x) - Ia_ADJUST_BASELINE) / Ia_ADJUST_FACTOR)

#define Ib_ADJUST_FACTOR   500
#define Ib_ADJUST_BASELINE 1500

#define ADJUST_Ib_OUTPUT(x) (((x) * Ib_ADJUST_FACTOR) + Ib_ADJUST_BASELINE)
#define ADJUST_Ib_INPUT(x)  (((x) - Ib_ADJUST_BASELINE) / Ib_ADJUST_FACTOR)

//
// MCPWM time-base clock divider, period and half-period used for duty-cycle scaling.
// ACI_PWM_CLOCK_DIVIDER and ACI_PWM_PERIOD must match the MCPWM time base settings
// (clockDivider, periodValue) in example.syscfg / APP_MCPWM_PERIOD in ti_sdk_dl_config.h.
// TBCLK = CPU clock / ACI_PWM_CLOCK_DIVIDER.
//
#define ACI_PWM_CLOCK_DIVIDER 4U
#define ACI_PWM_PERIOD        31249U
#define ACI_PWM_HALF_MAX      ((ACI_PWM_PERIOD + 1U) / 2U)

//
// CPU clock frequency in MHz, taken from the SDK arch configuration.
//
#define ACI_CPU_FREQ_MHZ (ARCH_CPU_CFG_FREQ_HZ / 1000000U)

//
// Data-log buffer length (number of control cycles to run before pass/fail check)
//
#define DLOG_NUMBER_SAMPLES 1024

//
// Pass/fail reference: expected speed (pu) and acceptable tolerance
//
#define ACI_SPEED_REF_PU 0.5f
#define ACI_TOLERANCE    1.0e-2f

// ==========================================================================
//  Profiling configuration
//  Comment/uncomment these two defines to select the reporting mode.
//
//  ACI_PROFILE_MODULES
//      Defined   : time every ISR step individually; per-iteration buffers
//                  are allocated and per-module averages are reported.
//      Undefined : measure and report only the total ISR time.
//
//  ACI_PROFILE_FULL_CHAIN
//      Defined   : prepend the MCPWM-event -> ADC-sample -> ISR-entry
//                  latency to the total, giving the end-to-end signal-chain
//                  cycle count.  Reads MCPWM TBCTR via
//                  DL_MCPWM_getTimeBaseCounterValue() at ISR entry (TBCLK)
//                  and multiplies by ACI_PWM_CLOCK_DIVIDER to convert to
//                  CPU cycles.
//      Undefined : report ISR work only (from first ADC read instruction to
//                  end of IClarke loopback).
//
//  Combinations:
//    ACI_PROFILE_MODULES only     -> per-module + total ISR
//    ACI_PROFILE_FULL_CHAIN only  -> total ISR + total signal chain
//    both defined                 -> per-module + total ISR + total signal chain
//    neither defined              -> total ISR only
// ==========================================================================
// #define ACI_PROFILE_MODULES
#define ACI_PROFILE_FULL_CHAIN

//
// Averaging window: 100 samples taken from steady-state region of the run.
// Samples ACI_AVG_START .. ACI_AVG_START + ACI_AVG_COUNT - 1 are averaged.
//
#define ACI_AVG_START 500U
#define ACI_AVG_COUNT 100U

#endif  //_ACI_MAIN_H
