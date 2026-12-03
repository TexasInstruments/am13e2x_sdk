/*
 * Copyright (c) 2018-2019, Texas Instruments Incorporated - http://www.ti.com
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

/*
 *  ======== mcpwm.syscfg.js ========
 */
"use strict";


let Common = system.getScript("/common");
let pwm_options = system.getScript(`/driverlib/device_driverlib_peripherals/${Common.getSocName()}/dl_mcpwm.js`);

let compareNames = ["PWM1_CMPA", "PWM1_CMPB", "PWM2_CMPA", "PWM2_CMPB", "PWM3_CMPA", "PWM3_CMPB", "CMPC", "CMPD"]
let presetCmpNames = ["PWM1_CMPA", "PWM1_CMPB", "PWM2_CMPA", "PWM2_CMPB", "PWM3_CMPA", "PWM3_CMPB"]

/* Map CMP field names to the parent's duty-cycle config names */
let cmpToDutyField = {
    PWM1_CMPA: "PWM1_dutyCycleA", PWM1_CMPB: "PWM1_dutyCycleB",
    PWM2_CMPA: "PWM2_dutyCycleA", PWM2_CMPB: "PWM2_dutyCycleB",
    PWM3_CMPA: "PWM3_dutyCycleA", PWM3_CMPB: "PWM3_dutyCycleB",
};

function computeCmpFromDuty(inst, cmpName) {
    let parent = inst.$ownedBy;
    if (!parent || !(parent.targetFrequencyKHz > 0)) return 0;
    let freqHz    = parent.targetFrequencyKHz * 1e3;
    let tbClkFreq = parent.timeBase.tbClkFreq;
    let isCenter  = parent.quickPreset.startsWith("CENTER");
    let period    = isCenter
        ? Math.round(tbClkFreq / freqHz / 2)
        : Math.round(tbClkFreq / freqHz) - 1;
    if (period < 0 || period > 0xFFFF) return 0;
    let duty = parent[cmpToDutyField[cmpName]];
    return isCenter
        ? Math.round(period * (1 - duty / 100))
        : Math.round(period * duty / 100);
}

let config = [
    {
        name     : "presetActive",
        hidden   : true,
        default  : false,
        onChange : (inst, ui) => {
            for (let name of presetCmpNames) {
                ui[name].hidden              = inst.presetActive;
                ui[name + "_display"].hidden = !inst.presetActive;
            }
        }
    },
    ...compareNames.map(x => ({
        name        : x,
        displayName : x + " Value",
        default     : 0,
        range       : [0, 0xFFFF]
    })),
    ...presetCmpNames.map(x => ({
        name        : x + "_display",
        displayName : x + " Value",
        description : "Computed from duty cycle. Select CUSTOM preset to edit manually.",
        hidden      : true,
        default     : 0,
        getValue    : (inst) => computeCmpFromDuty(inst, x),
    })),
]

var mcpwmCCModule = {
    config,
};


exports = mcpwmCCModule;
