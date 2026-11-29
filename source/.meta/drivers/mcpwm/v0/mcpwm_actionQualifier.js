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

let aqs = ["PWM1A","PWM1B","PWM2A","PWM2B","PWM3A","PWM3B"]


/* Compute requiredArgs for a single AQ channel based on the global preset string.
 * Returns {} when preset is "NONE" or "CUSTOM" (no locking). */
function getAQPresetArgs(preset, channelName) {
    if (preset === "NONE" || preset === "CUSTOM") return {};

    let parts    = preset.split("_");
    let isCenter = (parts[0] === "CENTER");
    let hasDb    = (parts[1] === "DB");
    /* For no-deadband presets, Active Low means AQ actions are inverted (HIGH↔LOW).
     * For deadband presets, AQ stays standard — polarityRED/FED handles the active sense. */
    let isAL     = !hasDb && (parts[2] === "AL");
    let isChA    = channelName.endsWith("A");

    let HIGH = isAL ? "DL_MCPWM_AQ_OUTPUT_LOW"  : "DL_MCPWM_AQ_OUTPUT_HIGH";
    let LOW  = isAL ? "DL_MCPWM_AQ_OUTPUT_HIGH" : "DL_MCPWM_AQ_OUTPUT_LOW";
    let NC   = "DL_MCPWM_AQ_OUTPUT_NO_CHANGE";

    let args = {
        actionAtZero: NC, actionAtPeriod: NC,
        actionAtCountUpCmpA: NC, actionAtCountDownCmpA: NC,
        actionAtCountUpCmpB: NC, actionAtCountDownCmpB: NC,
    };
    if (isCenter) {
        if (isChA) { args.actionAtCountUpCmpA = HIGH; args.actionAtCountDownCmpA = LOW; }
        else       { args.actionAtCountUpCmpB = HIGH; args.actionAtCountDownCmpB = LOW; }
    } else {
        args.actionAtZero = HIGH;
        if (isChA) args.actionAtCountUpCmpA = LOW;
        else       args.actionAtCountUpCmpB = LOW;
    }
    return args;
}


let config = [
    {
        name            : "aqList",
        displayName     : "Add signals to be configured",
        default         : aqs,
        hidden          : true,
        minSelections   : 0,
        options         : aqs.map(x=>({name:x}))
    },
    {
        name    : "aqPreset",
        default : "NONE",
        hidden  : true,
    },
]

function moduleInstances(inst) {
    let components = []

    for(let i of inst.aqList){
        components.push({
            moduleName  : "/drivers/mcpwm/v0/mcpwm_actionQualifierEvents.js",
            name        : i,
            displayName : i + " Actions",
            collapsed   : true,
            requiredArgs: getAQPresetArgs(inst.aqPreset, i),
        })
    }
    return components
}
var mcpwmAQEventsModule = {
    config,
    moduleInstances
};


exports = mcpwmAQEventsModule;
