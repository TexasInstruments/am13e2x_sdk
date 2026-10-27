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
let device = Common.getSocName();
let adc_options = system.getScript(`/driverlib/device_driverlib_peripherals/${Common.getSocName()}/dl_adc.js`);

let socNames = adc_options.DL_ADC_SOC_NUMBER.map((i) => i.name.replace("DL_ADC_SOC_NUMBER","SOC"))

let ppbLimits = {
    "am13e230x" : [0,0xFFFF],
    "am13e232x" : [0,0xFFFF]
}


let config = [
    {
        name        : "name",
        displayName : "PPB Name",
        description : 'Select the application name of the PPB',
        default     : ""
    },
    {
        name        : "independentNameMode",
        displayName : "Independent Name Mode",
        description : 'Select the application name of the PPB and do not append the ADC instance name.',
        longDescription : 'When this option is checked, the #define generated for this PPB name will not include the ADC instance name prepend. Instead it will be a unique name. ' +
                          'The following additional #defines are also generated: ' +
                          '"PPBx Name"_ADC_INST, "PPBx Name"_ADC_BASE, "PPBx Name"_ADC_RESULT_INST, "PPBx Name"_ADC_RESULT_BASE ',
        default     : false,
    },
    {
        name        : "seqNumber",
        displayName : "SEQ Number",
        default     : "",
        getValue    : (inst) => {
            return inst.$name.replace("PPB","SEQ").replace(inst.$ownedBy.$name + "_", "")
        }
    },
    {
        name        : "socList",
        displayName : "SOCs For Threshold Comparison",
        default     : [],
        options     : (inst) => {
            if(inst.$ownedBy[inst.seqNumber])
                return inst.$ownedBy[inst.seqNumber].socList.split("->").map(x => ({name:x}))
            else
                return []
        }
    },
    {
        name        : "eventEnable",
        displayName : "Enable Events (ADCEVT)",
        longDescription : "ADCx_EVTy signals are routed to XBARs",
        minSelections: 0,
        default     : [],
        options     : adc_options.DL_ADC_EVT.map(x => ({name:x.name, displayName:x.displayName.replace("ADC PPB","")}))
    },
    {
        name        : "eventInterruptEnable",
        displayName : "Enable Interrupt Events (ADCEVTINT)",
        longDescription : "ADCx_EVT_INTy events across all PPBs are ORed together to generate the ADCx_EVT_INT Interrupt signal",
        minSelections: 0,
        default     : [],
        options     : adc_options.DL_ADC_EVT.map(x => ({name:x.name, displayName:x.displayName.replace("ADC PPB","")}))
    },
    {
        name        : "HighTripLimit",
        displayName : "High Trip Limit",
        displayFormat: "hex",
        default     : 0,
        range       : ppbLimits[device]
    },
    {
        name        : "LowTripLimit",
        displayName : "Low Trip Limit",
        displayFormat: "hex",
        default     : 0,
        range       : ppbLimits[device]
    },
    {
        name        : "enablePPBEventCBCClear",
        displayName : "Enable PPB Event CBC Clear",
        longDescription : `Enables the automatic cycle-by-cycle clear of ADC PPB event flags.
When enabled, the desired PPB event flags (ADCEVTSTAT) are automatically cleared
on the next PPBxRESULT load, unless a set condition is also occurring at
the same time, in which case the set takes precedence.`,
        default     : false
    },
    {
        name        : "overSamplingLimit",
        displayName : "Over Sampling Limit",
        description : 'Number of conversions to accumulate before PSUM is automatically loaded into SUM.',
        default     : adc_options.DL_ADC_PPB_LIMIT[0].name,
        options     : adc_options.DL_ADC_PPB_LIMIT
    },
    {
        name        : "shiftValue",
        displayName : "PPB SUM Shift Value",
        description : 'Shift value required to right shift the PPB PSUM before loading into the final PPB SUM.',
        default     : adc_options.DL_ADC_PPB_SHIFT[0].name,
        options     : adc_options.DL_ADC_PPB_SHIFT
    },
    {
        name        : "compSel",
        displayName : "Compare Source",
        default     : adc_options.DL_ADC_PPB_COMPSOURCE[0].name,
        options     : adc_options.DL_ADC_PPB_COMPSOURCE
    },
    {
        name        : "syncIn",
        displayName : "Sync Input",
        description : "On a sync event, all partial registers transfer to the final registers and are then reset",
        default     : adc_options.DL_ADC_PPB_SYNC_INPUT[0].name,
        options     : adc_options.DL_ADC_PPB_SYNC_INPUT.map(x => ({name:x.name, displayName:x.displayName.replace("DL_ADC_SYNCIN_","")}))
    },
]

function validate(inst, validation) {
    if(!inst.$ownedBy[inst.seqNumber])
    {
        validation.logError(
            inst.seqNumber + " is not configured! Add the Sequencer under 'SEQ Configurations'",
            inst, "seqNumber"
        )
    }
}
var adcSocModule = {
    config,
    validate
};


exports = adcSocModule;
