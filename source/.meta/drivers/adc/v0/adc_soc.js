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

let Common = system.getScript("/common");
let adc_options = system.getScript(`/driverlib/device_driverlib_peripherals/${Common.getSocName()}/dl_adc.js`);
let channelNumbers = adc_options.DL_ADC_CHANNEL.map(i => i.name.replace("DL_ADC_CHANNEL", ""))

let config = [
    {
        name    : "adcBase",
        hidden  : true,
        default : ""
    },
    {
        name        : "name",
        displayName : "SOC Name",
        description : 'Select the application name of the channel for this SOC',
        default     : ""
    },
    {
        name        : "independentNameMode",
        displayName : "Independent Name Mode",
        description : 'Select the application name of the channel for this SOC and do not append the ADC instance name.',
        longDescription : 'When this option is checked, the #define generated for this SOC name will not include the ADC instance name prepend. Instead it will be a unique name. ' +
                            'The following additional #defines are also generated: ' +
                            '"SOCx Name"_ADC_INST, "SOCx Name"_ADC_BASE, "SOCx Name"_ADC_RESULT_INST, "SOCx Name"_ADC_RESULT_BASE, "SOCx Name"_CHANNEL ',
        default     : false,
    },
    {
        name        : "channel",
        displayName : "Channel",
        description : 'Select the channel for this SOC',
        default     : "None",
        options     : (inst) => {
            var options = [{name:"None"}]
            for(var i in channelNumbers) {
                var signalName = inst.adcBase.replace("ADC","A") + "_" + i
                var aioName = Common.getAnalogPinName(signalName)
                if(aioName) {
                    options.push({name:aioName.name, displayName:"Channel " + i + " / " + aioName.name})
                }
            }
            return options
        },
    },
    {
        name        : "channelNumber",
        default     : "",
        hidden      : true,
        getValue    : (inst) =>{
            var options = inst.$module.$configByName.channel.options(inst)
            var displayName = options.find((x) => x.name == inst.channel)?.displayName
            if(displayName)
                return displayName.split(" / ")[0].split(" ")[1]
            else
                return ""
        }
    },
]


function pinmuxRequirements(inst)
{
    let aioList = []

    var signalName = inst.adcBase.replace("ADC","A") + "_" + inst.channelNumber
    aioList.push(Common.getAnalogPinName(signalName))

    return Common.getAnalogPinmuxReqs(aioList)
}

function validate(inst, validation) {
    Common.validateDynamicEnum(inst, "channel", validation);
}

var adcSocModule = {
    config,
    validate,
    pinmuxRequirements
};


exports = adcSocModule;
