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

var longDescriptionDAC = `
The negative input can be driven by either an external pin or an internal programmable 12-bit digital-to-analog (DAC) as a reference voltage.

![an offline image](.meta/drivers/cmpsslite/v0/images/cmpssRefDAC.png "Reference DAC Block Diagram")

The output of the reference 12-bit DAC can be calculated as:

![an offline image](.meta/drivers/cmpsslite/v0/images/cmpssDACOUT.png "CMPSS DACOUT")

`
let pMuxCount = 6
let nMuxCount = 2

function getAIOName(inst, input, channel)
{
    var signalName = inst.cmpssInstance.replace("CMPSS","CMP") + "_" + inst.compType + input + channel
    var aioName = Common.getAnalogPinName(signalName)
    return aioName
}

var config = [
    {
        name            : "cmpssInstance",
        default         : "",
        hidden          : true
    },
    {
        name            : "compType",
        default         : "",
        hidden          : true
    },
    {
        name            : "pMuxSel",
        displayName     : "Positive Input Source",
        default         : "None",
        options         : (inst) => {
            var options = [{name:"None"}]
            for(var i=0; i<pMuxCount; i++) {
                var aioName = getAIOName(inst, "P", i)
                if(aioName) {
                    options.push({name:aioName.name, displayName:"Input " + i + " / " + aioName.name})
                }
            }
            return options
        }
    },
    {
        name            : "nMuxSel",
        displayName     : "Negative Input Source",
        longDescription : longDescriptionDAC,
        default         : "None",
        options         : (inst) => {
            var options = [{name:"None"},{name:"DAC"}]
            for(var i=0; i<nMuxCount; i++) {
                var aioName = getAIOName(inst, "N", i)
                if(aioName) {
                    options.push({name:aioName.name, displayName:"Input " + i + " / " + aioName.name})
                }
            }
            return options
        }
    },
    {
        name        : "pMuxSelValue",
        default     : "",
        hidden      : true,
        getValue    : (inst) =>{
            var options = inst.$module.$configByName.pMuxSel.options(inst)
            var displayName = options.find((x) => x.name == inst.pMuxSel)?.displayName
            if(displayName)
                return displayName.split(" / ")[0].split(" ")[1]
            else
                return ""
        }
    },
    {
        name        : "nMuxSelValue",
        default     : "",
        hidden      : true,
        getValue    : (inst) =>{
            var options = inst.$module.$configByName.nMuxSel.options(inst)
            var displayName = options.find((x) => x.name == inst.nMuxSel)?.displayName
            if(displayName)
                return displayName.split(" / ")[0].split(" ")[1]
            else
                return ""
        }
    },
    {
        name            : "invert",
        displayName     : "Output Is Inverted",
        description     : 'Comparator output is inverted',
        default         : false
    },
    {
        name            : "tripSourceSelect",
        displayName     : "Signal Driving CTRIP",
        description     : 'Specify which signal drives CTRIP',
        default         : cmpsslite_options.DL_CMPSSLITE_TRIP[0].name,
        options         : cmpsslite_options.DL_CMPSSLITE_TRIP,
    },
    {
        name            : "tripOutSourceSelect",
        displayName     : "Signal Driving CTRIPOUT",
        description     : 'Specify which signal drives CTRIPOUT',
        default         : cmpsslite_options.DL_CMPSSLITE_TRIPOUT[0].name,
        options         : cmpsslite_options.DL_CMPSSLITE_TRIPOUT,
    },
]

function pinmuxRequirements(inst)
{
    let aioList   = []

    aioList.push(getAIOName(inst, "P", inst.pMuxSelValue))
    aioList.push(getAIOName(inst, "N", inst.nMuxSelValue))

    return Common.getAnalogPinmuxReqs(aioList)
}

function validate(inst, validation) {
    Common.validateDynamicEnum(inst, "pMuxSel", validation);
    Common.validateDynamicEnum(inst, "nMuxSel", validation);
}

var cmpssCompModule = {
    config,
    pinmuxRequirements,
    validate
};


exports = cmpssCompModule;
