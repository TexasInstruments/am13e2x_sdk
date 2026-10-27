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
 *  ======== adc.syscfg.js ========
 */
"use strict";

let Common  = system.getScript("/common");
let pga_options = system.getScript(`/driverlib/device_driverlib_peripherals/${Common.getSocName()}/dl_pga.js`);
let pgaCommon = system.getScript(`pga_common.js`);

let config = [
    {
        name        : "pgaBase",
        default     : "",
        hidden      : true
    },
    {
        name        : "gain",
        displayName : "PGA Gain",
        default     : pga_options.DL_PGA_GAIN_VALUE[0].name,
        options     : pga_options.DL_PGA_GAIN_VALUE
    },
    {
        name        : "pgaOutFormula",
        displayName : "PGA Out Formula",
        default     : "",
        getValue    : (inst) => {
            let gain = inst.gain.replace("DL_PGA_GAIN_","")
            return "V(PGA_OUT) = " + gain + " * V(PGA_INP)"
        }
    },
    ...pgaCommon.getGainResistors(),
    {
        name        : "GROUP_CUTOFF_FREQ",
        displayName : "CutOff Frequency Calculator",
        collapsed   : false,
        config      : [
            {
                name        : "filterResistance",
                displayName : "Filtering Resistance (kΩ)",
                default     : 0,
                getValue    : (inst) => {
                    return inst.Rib
                },
            },
            {
                name        : "filterCapacitance",
                displayName : "Filtering Capacitance (pF)",
                default     : 10,
            },
            {
                name        : "calculatedCutoffFreq",
                displayName : "Cutoff Frequency (kHz)",
                default     : 0,
                getValue    : (inst) => {
                    var Rfilt = inst.filterResistance; //KOhms
                    var Cfilt = inst.filterCapacitance; //pF (10^-12)
                    var unrounded = 1/(2 * Math.PI * Rfilt * Cfilt) * Math.pow(10, 6) //convert THz to kHz
                    return Math.round(unrounded * 1000) / 1000
                }
            },
        ]
    }
]

var pgaModule = {
    config,
};


exports = pgaModule;
