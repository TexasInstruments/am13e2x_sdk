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

let socNames    = ["SOCA", "SOCB", "SOCC", "SOCD"];
let etNames     = ["ET1", "ET2"];
let socConfigs  = []
let etConfigs   = []

for(let soc of socNames) {
    socConfigs = socConfigs.concat([
        {
            name        : soc + "_enable",
            displayName : soc + " Enable",
            default     : false,
            onChange    : (inst, ui) => {
                ui[soc + "_eventSource"].hidden = !inst[soc + "_enable"];
                ui[soc + "_eventPeriod"].hidden = !inst[soc + "_enable"];
            }
        },
        {
            name        : soc + "_eventSource",
            displayName : soc + " Event Source",
            hidden      : true,
            default     : pwm_options.DL_MCPWM_SOC_SOURCE[0].name,
            options     : pwm_options.DL_MCPWM_SOC_SOURCE
        },
        {
            name        : soc + "_eventPeriod",
            displayName : soc + " Event Period",
            hidden      : true,
            default     : 1,
            options     : [
                {name : 0, displayName: "0 - No Event"},
                {name : 1, displayName: "1 - Every Event"},
                {name : 2, displayName: "2 - Every Second Event"},
                {name : 3, displayName: "3 - Every Third Event"},
                {name : 4, displayName: "4 - Every Fourth Event"},
                {name : 5, displayName: "5 - Every Fifth Event"},
                {name : 6, displayName: "6 - Every Sixth Event"},
                {name : 7, displayName: "7 - Every Seventh Event"},
            ]
        }
    ])
}

for(let et of etNames) {
    etConfigs = etConfigs.concat([
        {
            name        : et + "_eventSource",
            displayName : et + " Event Source",
            default     : pwm_options.DL_MCPWM_EVENT_TRIGGER_SOURCE[0].name,
            options     : pwm_options.DL_MCPWM_EVENT_TRIGGER_SOURCE
        },
        {
            name        : et + "_eventPeriod",
            displayName : et + " Event Period",
            default     : 1,
            options     : [
                {name : 0, displayName: "0 - No Event"},
                {name : 1, displayName: "1 - Every Event"},
                {name : 2, displayName: "2 - Every Second Event"},
                {name : 3, displayName: "3 - Every Third Event"},
                {name : 4, displayName: "4 - Every Fourth Event"},
                {name : 5, displayName: "5 - Every Fifth Event"},
                {name : 6, displayName: "6 - Every Sixth Event"},
                {name : 7, displayName: "7 - Every Seventh Event"},
            ]
        }
    ])
}


let config = [
    {
        name        : "GROUP_SOC",
        displayName : "ADC SOC Trigger Configuration",
        config      : socConfigs
    },
    {
        name        : "GROUP_ET",
        displayName : "ET Trigger Configuration",
        config      : etConfigs
    },
    {
        name        : "GROUP_INT",
        displayName : "Interrupt Configuration",
        config      : [
            {
                name            : "intSources",
                displayName     : "Interrupt Sources",
                default         : [],
                minSelections   : 0,
                options         : pwm_options.DL_MCPWM_INT.filter(x=>!x.name.includes("_ALL"))
            }
        ]
    }
]

var mcpwmETModule = {
    config,
};


exports = mcpwmETModule;
