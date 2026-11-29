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

let oneShotSources = pwm_options.DL_MCPWM_TZ_SIGNAL.filter(x => x.name.includes("OST"))
let CBCSources     = pwm_options.DL_MCPWM_TZ_SIGNAL.filter(x => x.name.includes("CBC"))

let config = [
    {
        name            : "oneShotSource",
        displayName     : "One Shot Source",
        longDescription : "When a Quick PWM Trip preset is active on the parent MCPWM instance, this field is automatically driven by the GPIO/CMPSS Trip OST Signal selections and updates reactively when those fields change.",
        default         : [],
        minSelections   : 0,
        options         : oneShotSources,
    },
    {
        name            : "CBCSource",
        displayName     : "CBC Source",
        default         : [],
        minSelections   : 0,
        options         : CBCSources
    },
    {
        name            : "cbcClearEvent",
        displayName     : "CBC Latch Clear Signal",
        description     : 'Select the CBC Trip Zone Latch Clear Signal (TZCLR[CBCPULSE])',
        default         : pwm_options.DL_MCPWM_TRIP_ZONE_CBC_MODE[0].name,
        options         : pwm_options.DL_MCPWM_TRIP_ZONE_CBC_MODE
    },
    {
        name            : "actionOnA",
        displayName     : "Trip Zone Action For A",
        default         : pwm_options.DL_MCPWM_TRIP_ZONE_ACTION[0].name,
        options         : pwm_options.DL_MCPWM_TRIP_ZONE_ACTION
    },
    {
        name            : "actionOnB",
        displayName     : "Trip Zone Action For B",
        default         : pwm_options.DL_MCPWM_TRIP_ZONE_ACTION[0].name,
        options         : pwm_options.DL_MCPWM_TRIP_ZONE_ACTION
    }
]

var mcpwmTZModule = {
    config,
};


exports = mcpwmTZModule;
