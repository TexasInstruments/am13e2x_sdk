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

let ccRegs = ["PWM1_CMPA", "PWM1_CMPB", "PWM2_CMPA", "PWM2_CMPB", "PWM3_CMPA", "PWM3_CMPB", "CMPC", "CMPD"]
let aqRegs = ["PWM1A_AQ", "PWM1B_AQ", "PWM2A_AQ", "PWM2B_AQ", "PWM3A_AQ", "PWM3B_AQ"]

let config = [
    ...ccRegs.map(x => ({
        name        : x + "_loadMode",
        displayName : "Load Mode For " + x,
        description : "Shadow To Active Load Mode For " + x,
        default     : pwm_options.DL_MCPWM_COUNTER_COMPARE_LOAD_MODE[0].name,
        options     : pwm_options.DL_MCPWM_COUNTER_COMPARE_LOAD_MODE
    })),

    ...aqRegs.map(x => ({
        name        : x + "_loadMode",
        displayName : "Load Mode For " + x,
        description : "Shadow To Active Load Mode For " + x,
        default     : pwm_options.DL_MCPWM_ACTION_QUALIFIER_LOAD_MODE[0].name,
        options     : pwm_options.DL_MCPWM_ACTION_QUALIFIER_LOAD_MODE
    })),

    {
        name        : "period_loadMode",
        displayName : "Load Mode For Time Base Period",
        description : "Shadow To Active Load Mode For Time Base Period",
        default     : pwm_options.DL_MCPWM_PERIOD_LOAD_MODE[0].name,
        options     : pwm_options.DL_MCPWM_PERIOD_LOAD_MODE
    },
    {
        name        : "FED_loadMode",
        displayName : "Load Mode For Dead-Band FED",
        description : "Shadow To Active Load Mode For Dead-Band Falling Edge Delay",
        default     : pwm_options.DL_MCPWM_FALLING_EDGE_DELAY_LOAD_MODE[0].name,
        options     : pwm_options.DL_MCPWM_FALLING_EDGE_DELAY_LOAD_MODE
    },
    {
        name        : "RED_loadMode",
        displayName : "Load Mode For Dead-Band RED",
        description : "Shadow To Active Load Mode For Dead-Band Rising Edge Delay",
        default     : pwm_options.DL_MCPWM_RISING_EDGE_DELAY_LOAD_MODE[0].name,
        options     : pwm_options.DL_MCPWM_RISING_EDGE_DELAY_LOAD_MODE
    },
    {
        name        : "GROUP_GLOBAL_LOAD",
        displayName : "Global Load",
        config      : [
            {
                name        : "enableGlobalLoad",
                displayName : "Enable Global Load",
                default     : false,
                onChange    : (inst, ui) => {
                    ui.enableOneShotMode.hidden = !inst.enableGlobalLoad
                    ui.triggerEvent.hidden      = !inst.enableGlobalLoad
                }
            },
            {
                name        : "triggerEvent",
                displayName : "Global Load Trigger Event",
                hidden      : true,
                default     : pwm_options.DL_MCPWM_GLOBAL_LOAD_TRIGGER[0].name,
                options     : pwm_options.DL_MCPWM_GLOBAL_LOAD_TRIGGER,
                hidden      : true
            },
            {
                name        : "enableOneShotMode",
                displayName : "Enable One Shot Mode",
                hidden      : true,
                default     : false,
                onChange    : (inst, ui) => {
                    ui.enableOneShotLatch.hidden = !inst.enableOneShotMode
                    ui.forceLoadEvent.hidden     = !inst.enableOneShotMode
                }
            },
            {
                name        : "enableOneShotLatch",
                displayName : "Enable Reload Event in One Shot Mode",
                description : 'Upon occurrence of a chosen load strobe, one shadow to active reload occurs',
                hidden      : true,
                default     : false,
            },
            {
                name        : "forceLoadEvent",
                displayName : "Force Load Event",
                description : 'Force a load event at the end of the Init function',
                hidden      : true,
                default     : false,
            },
        ]
    }
]

var mcpwmTZModule = {
    config,
};


exports = mcpwmTZModule;
