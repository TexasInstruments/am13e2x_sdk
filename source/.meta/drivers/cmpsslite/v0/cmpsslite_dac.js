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
        name        : "cmpssInstance",
        default     : "",
        hidden      : true
    },
    {
        name        : "dacType",
        default     : "",
        hidden      : true
    },
    {
        name        : "dacOutPresent",
        default     : false,
        hidden      : true,
        onChange    : (inst, ui) => {
            ui.enableDACOUT.hidden = !inst.dacOutPresent
            ui.devicePinName_dacout.hidden = !inst.dacOutPresent || !inst.enableDACOUT
            if(!inst.dacOutPresent)
                inst.enableDACOUT = false
        }
    },
    {
        name        : "initialDacValue",
        displayName : "Set Initial DAC Value",
        description : 'Sets the initial value of the internal 12-bit DAC reference.',
        hidden      : false,
        default     : 0,
        range       : [0, 0xFFF]
    },
    {
        name        : "enableDACOUT",
        displayName : "Enable DACOUT On An External Pin",
        hidden      : true,
        default     : false,
        onChange    : (inst, ui) => {
            ui.devicePinName_dacout.hidden = !inst.enableDACOUT
        }
    },
    {
        name        : "devicePinName_dacout",
        displayName : "DACOUT Device Pin Name",
        hidden      : true,
        default     : "",
        getValue    : (inst) => {
            if(inst.enableDACOUT)
            {
                let signalName = inst.cmpssInstance.replace("CMPSS","CMP") + "_DAC" + inst.dacType
                let aioName = Common.getAnalogPinName(signalName);
                if(aioName) {
                    return aioName.name
                }

            }
            return "N/A"
        }
    }
]

function pinmuxRequirements(inst)
{
    let aioList = []
    if(inst.enableDACOUT)
    {
        let signalName = inst.cmpssInstance.replace("CMPSS","CMP") + "_DAC" + inst.dacType
        aioList.push(Common.getAnalogPinName(signalName))
    }
    return Common.getAnalogPinmuxReqs(aioList)
}

var cmpssFilterModule = {
    config,
    pinmuxRequirements
};


exports = cmpssFilterModule;
