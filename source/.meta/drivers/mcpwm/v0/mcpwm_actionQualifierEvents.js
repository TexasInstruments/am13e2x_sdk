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


let config = [
    {
        name        : "actionAtZero",
        displayName : "Action When TBCTR = 0",
        default     : pwm_options.DL_MCPWM_ACTION_QUALIFIER_OUTPUT[0].name,
        options     : pwm_options.DL_MCPWM_ACTION_QUALIFIER_OUTPUT
    },
    {
        name        : "actionAtPeriod",
        displayName : "Action When TBCTR = TBPRD",
        default     : pwm_options.DL_MCPWM_ACTION_QUALIFIER_OUTPUT[0].name,
        options     : pwm_options.DL_MCPWM_ACTION_QUALIFIER_OUTPUT
    },
    {
        name        : "actionAtCountUpCmpA",
        displayName : "Action When TBCTR = PWM1_CMPA On Up Count",
        default     : pwm_options.DL_MCPWM_ACTION_QUALIFIER_OUTPUT[0].name,
        options     : pwm_options.DL_MCPWM_ACTION_QUALIFIER_OUTPUT
    },
    {
        name        : "actionAtCountDownCmpA",
        displayName : "Action When TBCTR = PWM1_CMPA On Down Count",
        default     : pwm_options.DL_MCPWM_ACTION_QUALIFIER_OUTPUT[0].name,
        options     : pwm_options.DL_MCPWM_ACTION_QUALIFIER_OUTPUT
    },
    {
        name        : "actionAtCountUpCmpB",
        displayName : "Action When TBCTR = PWM1_CMPB On Up Count",
        default     : pwm_options.DL_MCPWM_ACTION_QUALIFIER_OUTPUT[0].name,
        options     : pwm_options.DL_MCPWM_ACTION_QUALIFIER_OUTPUT
    },
    {
        name        : "actionAtCountDownCmpB",
        displayName : "Action When TBCTR = PWM1_CMPB On Down Count",
        default     : pwm_options.DL_MCPWM_ACTION_QUALIFIER_OUTPUT[0].name,
        options     : pwm_options.DL_MCPWM_ACTION_QUALIFIER_OUTPUT
    },
    {
        name        : "swForceAction",
        displayName : "Software Force Action",
        default     : pwm_options.DL_MCPWM_ACTION_QUALIFIER_SW_FORCE_OUTPUT[0].name,
        options     : pwm_options.DL_MCPWM_ACTION_QUALIFIER_SW_FORCE_OUTPUT
    }
]


var mcpwmAQEventsModule = {
    config
};


exports = mcpwmAQEventsModule;
