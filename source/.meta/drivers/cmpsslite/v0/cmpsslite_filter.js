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
 *
 */

/*
 *  ======== cmpsslite.syscfg.js ========
 */

"use strict";

let Common = system.getScript("/common");
let device = Common.getSocName()
let soc = system.getScript(`/soc/${Common.getSocName()}/drivers`);
let cmpsslite_options = system.getScript(`/driverlib/device_driverlib_peripherals/${Common.getSocName()}/dl_cmpss_lite.js`);

var config = [
    {
        name        : "initFilter",
        displayName : "Initialize Digital Filter",
        default     : false
    },
    {
        name        : "filtInput",
        displayName : "Select Digital Filter Input",
        default     : cmpsslite_options.DL_CMPSSLITE_FILTER_INPUT[0].name,
        options     : cmpsslite_options.DL_CMPSSLITE_FILTER_INPUT,
    },
    {
        name        : "samplePrescale",
        displayName : "Digital Filter Sample Prescale",
        description : 'The number of system clock cycles between samples.',
        default     : 0,
        range       : [0, 0xFFFFFF]
    },
    {
        name        : "sampleWindow",
        displayName : "Digital Filter Sample Window",
        description : 'The number of FIFO samples to monitor.',
        default     : 1,
        range       : [1, 64]
    },
    {
        name        : "threshold",
        displayName : "Digital Filter Threshold",
        description : 'The majority threshold of samples to change state.',
        default     : 1,
        range       : [1, 64]
    },
    {
        name        : "asyncEnable",
        displayName : "Asynch OR Latch",
        description : 'Asynchronous comparator output is fed into an OR gate with the latched digital filter output before being made available as the CTRIP/CTRIPOUT signal.',
        default     : false
    },
    {
        name        : "latchReset",
        displayName : "Reset Output Latch On MCPWMSYNCPER",
        description : 'Enables reset of the comparator digital filter output latch on MCPWMSYNCPER',
        default     : false
    },
]

function validate(inst, validation) {
    if (!(inst.threshold > (inst.sampleWindow/2)) || !(inst.threshold <= inst.sampleWindow))
    {
        validation.logError(
            "Enter an integer for Digital Filter Threshold between "+Math.ceil((inst.sampleWindow + 1)/2)+" and "+inst.sampleWindow,
            inst, "threshold");
    }
}
var cmpssFilterModule = {
    config,
    validate
};


exports = cmpssFilterModule;
