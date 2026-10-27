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
#include "motorvision_hash.h"
#include <stdint.h>
#include <stdbool.h>

#include "motor_common.h"
#include "foc.h"
#include "mtr1_init.h"

int16_t MVHASH_uint16_t_startIndex = 0;
int16_t MVHASH_uint32_t_startIndex = 5;
int16_t MVHASH_int16_t_startIndex  = -1;
int16_t MVHASH_int32_t_startIndex  = -1;
int16_t MVHASH_bool_startIndex     = 6;
int16_t MVHASH_float_startIndex    = 13;

volatile void* MVHASH_hash_table[MVHASH_NUMBER_OF_VARIABLES] = {
    &motorVars_M1.outVars.motorState,                  // uint16
    &motorVars_M1.outVars.faultMtrNow,                 // uint16
    &motorVars_M1.inputCtrl.startupMode,               // uint16
    &motorVars_M1.inputCtrl.estimatorMode,             // uint16
    &motorVars_M1.inputCtrl.svmMode,                   // uint16
    &motorVars_M1.ISRCount,                            // uint32
    &motorVars_M1.statusVars.flagMotorIdentified,      // bool
    &motorVars_M1.inputCtrl.flagEnableRunAndIdentify,  // bool
    &motorVars_M1.inputCtrl.flagClearFaults,           // bool
    &motorVars_M1.inputCtrl.flagEnableFlyingStart,     // bool
    &motorVars_M1.inputCtrl.flagEnableDTC,             // bool
    &motorVars_M1.inputCtrl.flagEnableFWC,             // bool
    &motorVars_M1.inputCtrl.flagEnableMTPA,            // bool
    &motorVars_M1.outVars.speed_Hz,                    // float
    &motorVars_M1.outVars.Is_A,                        // float
    &motorVars_M1.statusVars.Irms_A[0],                // float
    &motorVars_M1.outVars.Idq_in_A.value[1],           // float
    &motorVars_M1.outVars.Idq_in_A.value[0],           // float
    &motorVars_M1.statusVars.angleObs_rad,             // float
    &motorVars_M1.inputCtrl.speedRef_Hz,               // float
    &motorSetVars_M1.Kp_spd,                           // float
    &motorSetVars_M1.Ki_spd,                           // float
    &motorSetVars_M1.overVoltageFault_V,               // float
    &motorSetVars_M1.underVoltageFault_V,              // float
    &motorSetVars_M1.Kp_fwc,                           // float
    &motorSetVars_M1.Ki_fwc,                           // float
    &motorSetVars_M1.Kp_Id,                            // float
    &motorSetVars_M1.Ki_Id,                            // float
    &motorSetVars_M1.Kp_Iq,                            // float
    &motorSetVars_M1.Ki_Iq,                            // float
    &motorSetVars_M1.maxCurrent_A,                     // float
    &motorSetVars_M1.overCurrent_A,                    // float
    &motorSetVars_M1.accelerationMax_Hzps,             // float
    &hal1SFOCDataObj_M1.adcData.VdcBus_V,              // float
    &hal1SFOCDataObj_M1.adcData.VdcBus_V,              // float
    &hal1SFOCDataObj_M1.adcData.VdcBus_V,              // float
    &hal1SFOCDataObj_M1.adcData.I_A.value[0],          // float
    &hal1SFOCDataObj_M1.adcData.I_A.value[1],          // float
    &hal1SFOCDataObj_M1.adcData.I_A.value[2],          // float
    &hal1SFOCDataObj_M1.adcData.V_V.value[0],          // float
    &hal1SFOCDataObj_M1.adcData.V_V.value[1],          // float
    &hal1SFOCDataObj_M1.adcData.V_V.value[2],          // float

    &motorSetVars_M1.olSpeedThr,
    &motorSetVars_M1.accelerationStart_Hzps,
    &motorSetVars_M1.startCurrent_A,

};
