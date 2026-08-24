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
let device = Common.getSocName()

let socNames = adc_options.DL_ADC_SOC_NUMBER.map((i) => i.name.replace("DL_ADC_SOC_NUMBER","SOC"))
let socCount = Array.from(Array(socNames.length + 1).keys())

let sampleWindowOptions =[]
for(let i=0; i< 64; i ++)
{
    sampleWindowOptions.push(i+1)
    sampleWindowOptions.push(64 + (i + 1) * 2)
    sampleWindowOptions.push(192 + (i + 1) * 4)
    sampleWindowOptions.push(448 + (i + 1) * 16)
}
sampleWindowOptions =sampleWindowOptions.sort((a,b)=>a-b)

let minSampleWindow_ns = {
    "am13e230x" : 75,
    "am13e232x" : 75
}

let conversionCycles = {
    "am13e230x" : 11,
    "am13e232x" : 11
}

function getSOCList(inst)
{
    let socList = []
    let socStart = Number(inst.startSOC.replace("SOC",""))
    let socEnd   = Number(inst.endSOC.replace("SOC",""))

    for(let i = socStart; i <= socEnd; i++) {
        socList.push("SOC" + i)
    }

    return socList
}


let config = [
    {
        name        : "name",
        displayName : "SEQ Name",
        description : 'Select the application name of the channel for this SEQ',
        default     : ""
    },
    {
        name        : "independentNameMode",
        displayName : "Independent Name Mode",
        description : 'Select the application name of the SEQ and do not append the ADC instance name.',
        longDescription : 'When this option is checked, the #define generated for this SEQ name will not include the ADC instance name prepend. Instead it will be a unique name. ' +
                            'The following additional #defines are also generated: ' +
                            '"SEQx Name"_ADC_INST, "SEQx Name"_ADC_BASE, "SEQx Name"_ADC_RESULT_INST, "SEQx Name"_ADC_RESULT_BASE ',
        default     : false,
    },
    {
        name        : "numberOfSOCs",
        displayName : "Number of SOCs",
        default     : 1,
        options     : socCount.slice(1).map(x=>({name:x})),
    },
    {
        name        : "startSOC",
        displayName : "Starting SOC",
        default     : "",
        hidden      : true,
        getValue    : (inst) => {
            let adc      = inst.$ownedBy
            let index    = adc.enabledSEQs.indexOf(inst.$name.replace(adc.$name + "_",""))

            if(index == 0)
                return "SOC0"
            else
            {
                let prevSeq  = adc.enabledSEQs[index - 1]
                let prevSeqEndSOC = Number(adc[prevSeq].endSOC.replace("SOC",""))
                return "SOC" + (prevSeqEndSOC + 1)
            }
        }
    },
    {
        name        : "endSOC",
        displayName : "End SOC",
        default     : "",
        hidden      : true,
        getValue    : (inst) => {
            let socStart = Number(inst.startSOC.replace("SOC",""))
            let socEnd   = socStart + inst.numberOfSOCs - 1
            return "SOC" + socEnd
        }
    },
    {
        name        : "socList",
        displayName : "SOC List",
        default     :"",
        getValue    : (inst) => {
            return getSOCList(inst).join("->")
        }
    },
    {
        name        : "triggerSel",
        displayName : "Trigger Source",
        description : 'Select the trigger source for this Sequencer',
        default     : adc_options.DL_ADC_TRIGGER[0].name,
        options     : adc_options.DL_ADC_TRIGGER.map((x) => {return {name:x.name, displayName:x.name.replace("DL_ADC_TRIGGER_","")}}),
    },
    {
        name        : "enableSampleCAPReset",
        displayName : "Enable Sample Capacitor Reset",
        description : 'Enable the sample capacitor to reset after each conversion.',
        default     : false,
        onChange    : (inst, ui) => {
            ui.sampleCAPResetSelect.hidden = !inst.enableSampleCAPReset
        }
    },
    {
        name        : "sampleCAPResetSelect",
        displayName : "Sample Cap Reset Select",
        description : "Reset Sample capacitor to either vrefhi/2 or vreflo",
        hidden      : true,
        default     : adc_options.DL_ADC_SAMPLE_CAP_RESET_SELECT[0].name,
        options     : adc_options.DL_ADC_SAMPLE_CAP_RESET_SELECT
    },
    {
        name            : "sampleWindow",
        displayName     : "Sample Window [SYSCLK Counts]",
        description     : "Number of SYSCLK cycles to hold the input signal before conversion. See tooltip for valid values).",
        longDescription :
`The sample window specifies how many SYSCLK (MCLK) cycles the ADC holds the input signal
for sampling before conversion begins. Longer windows improve accuracy for high-impedance
sources at the cost of throughput.

Valid values are drawn from four discrete ranges based on the hardware encoding:

| Range | Step | Example values |
|-------|------|----------------|
| 1 - 64 | 1 | 1, 2, 3, … 64 |
| 66 - 192 | 2 | 66, 68, 70, … 192 |
| 196 - 448 | 4 | 196, 200, 204, … 448 |
| 464 - 1472 | 16 | 464, 480, 496, … 1472 |

If a value outside these ranges is entered, the validator will report the nearest valid value.
The **Sample Window Time** field shows the resulting sampling duration at the current MCLK frequency.`,
        default     : 15,
    },
    {
        name        : "conversionCycles",
        displayName : "Conversion Cycles [ADCCLK Counts]",
        default     : conversionCycles[device],
        readOnly    : true
    },
    {
        name        : "sampleWindow_disp",
        displayName : "Sample Window Time [Per SOC]",
        default     : "",
        getValue    : (inst) => {
            return Common.getUnitPrefix(inst.sampleWindow / Common.getMCLKFreq()).str + "s"
        }
    },
    {
        name        : "conversionCycles_disp",
        displayName : "Conversion Time [Per SOC]",
        default     : "0",
        getValue    : (inst) => {
            let adcClk = inst.$ownedBy.adcClock
            return Common.getUnitPrefix(inst.conversionCycles / adcClk).str + "s"
        }
    },
    {
        name        : "totalTime",
        displayName : "Total Time [All SOCs]",
        default     : "0",
        getValue    : (inst) => {
            let adcClk = inst.$ownedBy.adcClock
            let samplingTime = inst.sampleWindow / Common.getMCLKFreq()
            let conversionTime = inst.conversionCycles / adcClk
            let totalSOCs = getSOCList(inst).length
            return Common.getUnitPrefix((samplingTime + conversionTime) * totalSOCs).str + "s"
        }
    },
]

function validate(inst, validation)
{
    var adc = inst.$ownedBy

    // Check if endSOC is out of bounds
    if(!socNames.includes(inst.endSOC))
    {
        validation.logError(
            "Number of SOCs exceeds the limit!",
            inst, "numberOfSOCs"
        )
    }

    // Check if all SOC inputs are defined
    for(var soc of getSOCList(inst))
    {
        if(!adc[soc]) {
            validation.logError(
                soc + " is not added! Please add under 'SOC Configurations'",
                inst, "socList"
            )
        }
        else if(adc[soc].channel == "None") {
            validation.logError(
                soc + " Input Channel is not defined! Please add the SOC channel under 'SOC Configurations'",
                inst, "socList"
            )
        }
    }

    let sampleWindow = inst.sampleWindow / Common.getMCLKFreq()
    let adcClk = adc.adcClock

    // Minimum sampling window as per datasheet
    if(1000000000 * sampleWindow < minSampleWindow_ns[device]) {
        validation.logError(
            "Sample Window must be greater than " + minSampleWindow_ns[device] + "ns",
            inst, "sampleWindow_disp"
        )
    }

    // The sample window must also be at least as long as 1 ADCCLK cycle for correct ADC operation.
    if(sampleWindow < 1/adcClk)
    {
        validation.logError(
            "Sample Window must be at least 1 ADCCLK cycle",
            inst, "sampleWindow_disp"
        )
    }

    // Check for valid sample window values
    if(!sampleWindowOptions.includes(inst.sampleWindow)) {
        // find closest valid value
        const closest = sampleWindowOptions.reduce((prev, curr) => {
            return (Math.abs(curr - inst.sampleWindow) < Math.abs(prev - inst.sampleWindow) ? curr : prev);
          })

        validation.logError(
            "Sample Window is not valid. Use " + closest + " instead.\n" +
            "Valid ranges: 1-64 (step 1), 66-192 (step 2), 196-448 (step 4), 464-1472 (step 16).",
            inst, "sampleWindow"
        )
    }
}

var adcSeqModule = {
    config,
    validate
};


exports = adcSeqModule;
