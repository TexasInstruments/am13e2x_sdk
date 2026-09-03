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
let device = Common.getSocName()
let soc = system.getScript(`/soc/${Common.getSocName()}/drivers`);
let adc_options = system.getScript(`/driverlib/device_driverlib_peripherals/${Common.getSocName()}/dl_adc.js`);

let socNames = adc_options.DL_ADC_SOC_NUMBER.map((i) => i.name.replace("DL_ADC_SOC_NUMBER","SOC"))
let socCount = Array.from(Array(socNames.length + 1).keys())
let ppbNames = adc_options.DL_ADC_PPB_NUMBER.map(i=>i.name.replace("DL_ADC_PPB_NUMBER", "PPB"))
let seqNames = adc_options.DL_ADC_SEQ_NUMBER.map(i=>i.name.replace("DL_ADC_SEQ_NUMBER", "SEQ"))
let seqCount = Array.from(Array(seqNames.length + 1).keys())
let intNames = adc_options.DL_ADC_INT_NUMBER.map(i=>i.name.replace("DL_ADC_INT_NUMBER", "INT"))
let dmaIntNames = adc_options.DL_ADC_DMAINT_NUMBER.map(i=>i.name.replace("DL_ADC_DMAINT_NUMBER", "DMAINT"))
let channelNumbers = adc_options.DL_ADC_CHANNEL.map(i => i.name.replace("DL_ADC_CHANNEL", ""))

let adcBases ={
    "am13e230x" : ["ADC0", "ADC1", "ADC2"],
    "am13e232x" : ["ADC0", "ADC1", "ADC2"]
}
let maxFreq = {
    "am13e230x" : 125000000,
    "am13e232x" : 125000000
}
let defaultPrescaler = {
    "am13e230x" : "DL_ADC_CLOCK_DIVIDE_2_0",
    "am13e232x" : "DL_ADC_CLOCK_DIVIDE_2_0"
}

let config = [
    {
        name        : "adcBase",
        displayName : "ADC Instance",
        default     : adcBases[device][0],
        options     : adcBases[device].map(x=>({name:x})),
    },
    {
        name        : "inputClock",
        displayName : "Input Clock",
        default     : "",
        getValue    : (inst) => {
            return Common.getUnitPrefix(Common.getBUSCLKFreq("ADC")).str + "Hz"
        }
    },
    {
        name        : "adcClockPrescaler",
        displayName : "ADC Clock Prescaler",
        description : 'Clock prescaler for ADC.',
        default     : defaultPrescaler[device],
        options     : adc_options.DL_ADC_CLK_PRESCALE,
    },
    {
        name        : "adcClock",
        hidden      : true,
        default     : 0,
        getValue    : (inst) => {
            let div = Number(inst.adcClockPrescaler.replace("DL_ADC_CLOCK_DIVIDE_","").replace("_","."))
            return Common.getBUSCLKFreq("ADC") / div
        }
    },
    {
        name        : "adcClock_disp",
        displayName : "ADC Clock",
        description : 'ADC Clock after prescaler',
        default     : "",
        getValue    : (inst) => {
            return Common.getUnitPrefix(inst.adcClock).str + "Hz"
        }
    },
    {
        name            : "GROUP_SOC",
        displayName     : "SOC Configurations",
        description     : "Start of Conversion Configurations",
        config          : [
            {
                name        : "numberOfSOCs",
                displayName : "Number Of SOCs To Be Configured",
                default     : 0,
                options     : socCount.map(x=>({name:x})),
            },
            {
                name        : "enabledSOCs",
                displayName : "Enable SOCs",
                default     : [],
                minSelections: 0,
                options     : socNames.map(x=>({name:x})),
                hidden      : true,
                getValue    : (inst) => {
                    let ret = []
                    for (let i = 0; i < inst.numberOfSOCs; i++) {
                        ret.push(socNames[i])
                    }
                    return ret
                }
            },
        ]
    },
    {
        name            : "GROUP_SEQ",
        displayName     : "SEQ Configurations",
        description     : "Sequencer Configurations",
        config          : [
            {
                name        : "numberOfSEQs",
                displayName : "Number Of SEQs To Be Configured",
                default     : 0,
                options     : seqCount.map(x=>({name:x})),
            },
            {
                name        : "enabledSEQs",
                displayName : "Enable SEQs",
                default     : [],
                minSelections: 0,
                options     : seqNames.map(x=>({name:x})),
                hidden      : true,
                getValue    : (inst) => {
                    let ret = []
                    for (let i = 0; i < inst.numberOfSEQs; i++) {
                        ret.push(seqNames[i])
                    }
                    return ret
                }
            },
            {
                name            : "enableSEQs",
                displayName     : "Enable SEQs",
                longDescription : "If enabled, the all the sequences will be enabled as part od Sysconfig generated Init function." +
                                  "If not, application will have to enable them manually using the driverlib function DL_ADC_enableSequencer()",
                default         : false
            },
            {
                name        : "seqPreemptMode",
                displayName : "Sequencer Preempt Mode",
                description : "Select the preemption mode between sequencers",
                default     : adc_options.DL_ADC_SEQ_PREEMPT[0].name,
                options     : adc_options.DL_ADC_SEQ_PREEMPT
            },
        ]
    },
    {
        name            : "GROUP_PPB",
        displayName     : "PPB Configurations",
        description     : "Post Processing Blocks Configurations",
        longDescription : "There is 1 PPB dedicated for each Sequencer. For example, PPB1 is dedicated for SEQ1",
        config          : [
            {
                name        : "enabledPPBs",
                displayName : "Enable PPBs",
                description : 'Select which PPBs to enable.',
                default     : [],
                minSelections: 0,
                options     : ppbNames.map(x=>({name:x})),
            }
        ]
    },
    {
        name            : "GROUP_INT",
        displayName     : "INT Configurations",
        description     : "CPU Interrupts and DMA Events Configurations",
        config          : [
            {
                name        : "interruptPulseMode",
                displayName : "ADC Interrupt Pulse Mode",
                description : 'Interrupt Pulse Mode for ADC EOC (end of conversion).',
                default     : adc_options.DL_ADC_INT_PULSE_POS[0].name,
                options     : adc_options.DL_ADC_INT_PULSE_POS,
                onChange    : (inst, ui) => {
                    ui["interruptCycleOffset"].hidden = false
                }
            },
            {
                name        : "interruptCycleOffset",
                displayName : "ADC Interrupt Cycle Offset",
                description : 'Cycle offset between the negative edge of a sample pulse and an early interrupt pulse being generated.',
                hidden      : false,
                default     : 0,
                range       : [0, 0x3F]
            },
            {
                name        : "enabledInts",
                displayName : "Enable ADC Interrupts",
                default     : [],
                minSelections: 0,
                options     : intNames.map(x=>({name:x})),
            },
            {
                name        : "enabledDMAInts",
                displayName : "Enable DMA Interrupts",
                default     : [],
                minSelections: 0,
                options     : dmaIntNames.map(x=>({name:x})),
            },
        ]
    },
    {
        name            : "GROUP_INT_REGISTER",
        displayName     : "Register Interrupts in the Core",
        config          : [
            {
                name            : "registerInterrupts",
                displayName     : "Register Interrupts",
                default         : [],
                minSelections   : 0,
                options         : intNames.concat("EVT").map(x=>({name:x})),
            }
        ]
    }
]



function onValidate(inst, validation)
{
    // Check for max ADC Frequency
    let div = Number(inst.adcClockPrescaler.replace("DL_ADC_CLOCK_DIVIDE_","").replace("_","."))
    if((Common.getBUSCLKFreq("ADC") / div) > maxFreq[device]) {
        validation.logWarning(
            "The maximum frequency of ADC for this device is " +  maxFreq[device]/1000000 + "MHz. ADC Clock Prescaler should be selected accordingly.",
            inst, "adcClock_disp");
    }

    // Check for duplicate ADC instances
    var usedInsts = inst.$module.$instances.map(x=>x.adcBase);
    if(Common.findDuplicates(usedInsts).duplicates.includes(inst.adcBase)) {
        validation.logError(
            "This instance is already in use!", inst, "adcBase");
    }
}

function moduleInstances(inst)
{
    let components = []

    for(let soc of inst.enabledSOCs) {
        components.push(
            {
                moduleName  : "/drivers/adc/v0/adc_soc.js",
                name        : soc,
                collapsed   : false,
                group       : "GROUP_SOC",
                args        : {
                    $name       : inst.$name + "_" + soc,
                    name        : soc,
                    adcBase     : inst.adcBase,
                }
            }
        )
    }

    for(let ppb of inst.enabledPPBs) {
        components.push(
            {
                moduleName  : "/drivers/adc/v0/adc_ppb.js",
                name        : ppb,
                collapsed   : false,
                group       : "GROUP_PPB",
                args        : {
                    $name       : inst.$name + "_" + ppb,
                    name        : ppb,
                }
            }
        )
    }

    for(let seq of inst.enabledSEQs) {
        components.push(
            {
                moduleName  : "/drivers/adc/v0/adc_seq.js",
                name        : seq,
                collapsed   : false,
                group       : "GROUP_SEQ",
                args        : {
                    $name       : inst.$name + "_" + seq,
                    name        : seq,
                }
            }
        )
    }

    for (let int of inst.enabledInts) {
        components.push(
            {
                moduleName  : "/drivers/adc/v0/adc_int.js",
                name        : int,
                collapsed   : true,
                group       : "GROUP_INT",
                args        : {
                    $name       : inst.$name + "_" + int,
                }
            }
        )
    }

    for (let dmaInt of inst.enabledDMAInts) {
        components.push(
            {
                moduleName  : "/drivers/adc/v0/adc_int.js",
                name        : dmaInt,
                collapsed   : true,
                group       : "GROUP_INT",
                args        : {
                    $name       : inst.$name + "_" + dmaInt,
                }
            }
        )
    }

    for(let int of inst.registerInterrupts) {
        components.push(
            {
                moduleName  : "/drivers/interrupt",
                name        : "adc_" + int,
                displayName : "ADC " + int + " Interrupt",
                collapsed   : false,
                group       : "GROUP_INT_REGISTER",
                args        : {
                    $name     : inst.$name + "_" + int + "_INT",
                },
                requiredArgs : {
                    intSource : inst.adcBase + "_" + int + "_INT"
                }
            }
        )
    }
    return components
}

function updateDotDataBase(mod, dataBase) {
    for(let inst of mod.$instances) {
        let adcName     = inst.adcBase
        let syscfgName  = inst.$name

        dataBase.addPeripheralName(adcName, syscfgName)

        for(let soc of inst.enabledSOCs) {
            let socName  = adcName + "_" + soc
            let pinName  = inst[soc].channel

            dataBase.addSignal(socName)
            if(pinName != "None") {
                if(pinName.includes("_")) {
                    dataBase.addSignal(pinName) // PGA signals
                }
                else {
                    dataBase.addGPIO(pinName)
                }
                dataBase.addConnection(pinName, socName)
            }
        }
        for(let seq of inst.enabledSEQs) {
            let seqName  = adcName + "_" + seq
            let socList  = inst[seq].socList
            let trigger  = inst[seq].triggerSel.replace("DL_ADC_TRIGGER_","")

            dataBase.addSignal(seqName, socList)
            if(trigger != "SOFTWARE") {
                dataBase.addSignal(trigger)
                dataBase.addConnection(trigger, seqName, "Trigger")
            }
        }
        for (let ppb of inst.enabledPPBs) {
            let ppbName         = adcName + "_" + ppb
            let seqName         = ppbName.replace("PPB","SEQ")
            let socList         = inst[ppb].socList
            let evtName         = ppbName.replace("PPB","EVT")
            let evtIntName      = adcName + "_EVTINT"
            let evtEnabled      = inst[ppb].eventEnable.map(x=> x.replace("DL_ADC_EVT_","")).join(" | ")
            let evtIntEnabled   = inst[ppb].eventInterruptEnable.map(x=> x.replace("DL_ADC_EVT_","")).join(" | ")
            let syncIn          = inst[ppb].syncIn.replace("DL_ADC_SYNCIN_","")

            dataBase.addSignal(ppbName)
            dataBase.addConnection(seqName, ppbName, socList)

            if(evtEnabled) {
                dataBase.addSignal(evtName)
                dataBase.addConnection(ppbName, evtName, evtEnabled)
            }
            if(evtIntEnabled) {
                dataBase.addInterrupt(evtIntName)
                dataBase.addConnection(ppbName, evtIntName, evtIntEnabled)
            }
            if(!syncIn.includes("DISABLE")) {
                dataBase.addSignal(syncIn)
                dataBase.addConnection(syncIn, ppbName)
            }
        }
        for (let interrupt of inst.enabledInts.concat(inst.enabledDMAInts)) {
            let interruptName = adcName + "_" + interrupt
            let socName       = adcName + "_" + inst[interrupt].SOCSource

            dataBase.addInterrupt(interruptName)
            dataBase.addConnection(socName, interruptName)
        }
    }
}

var adcModule = {
    displayName: "ADC",
    description: "ADC",
    defaultInstanceName: "APP_ADC_",
    longDescription: `
The ADC module is a 12-bit successive approximation (SAR) style ADC. Each ADC module consists of a single sample-and-hold (S/H) circuit.

An ADC module consists of following user-configurable blocks :

**SOC (Start of Conversion)** :
 - Each SOC is tied to an input channel.
 - Input can either be an external pin or internal signal (such as PGA output, TempSensor output etc).

**SEQ (Sequencer)** :
 - Sequencers are used to sequence the order in which ADC channels are converted.
 - Each sequencer is associated with multiple SOCs.
 - Conversion trigger and Sample Window is configured at Sequencer level.
 - Once a trigger is received for a sequencer and the ADC Wrapper is ready for arbitration,
   the sequencer starts converting in ascending order of SOCs.
 - Multiple sequencers can be configured to use the same trigger if desired. If multiple sequencers are triggered at the same time,
   the conversions within the sequence happens in the order of priority: SEQ1 followed by SEQ2, SEQ3, and SEQ4.
 - If a trigger for higher priority sequence occurs while a lower priority sequence is ongoing, the higher priority
   sequence can either be serviced as soon as the ongoing SOC conversion is complete or serviced after the lower
   priority sequence is complete. This can be configured under **SEQ Configurations**

**PPB (Post Processing Block)** :
 - A PPB block is associated with each SEQ. For example, PPB1 is dedicated for SEQ1, PPB2 for SEQ2 etc.
 - PPB can be associated with any of the SOC results within the sequencer.
 - User can configure High and low limits for the SOC results. PPB flags the following events :
    - Trip High Event (when Result > High Limit)
    - Trip Low Event (when Result < Low Limit)
    - Within Trip Limit(when Result is within the limits)
 - These events can be used to generate the events ADCEVT and ADCEVTINT. ADCEVT is routed to XBARs, and ADCEVTINT is routed as CPU interrupt.

**INT (Interrupts)**
 - Each ADC module provides 4 CPU Interrupts (in addition to EVTINT from PPB) and 4 DMA Events
 - These can be configured to be triggered by End Of Conversion (EOC) of any of the SOCs.
 - The ADC module can be configured to generate the EOC pulse either the end of the acquisition window or at the end of the voltage conversion.
`,

    maxInstances: adcBases[device].length,
    config: config,
    validate:  onValidate,

    templates: {
        configc : "/drivers/adc/"+ soc.getDriverVer("adc") + "/dl_adc_config.c.xdt",
        configh : "/drivers/adc/"+ soc.getDriverVer("adc") + "/dl_adc_config.h.xdt",
        Call: true,
        Reset: true,
        Power: true,
        Pinmux: true,
        Function: true
    },

    modules: Common.autoForceModules(["config", "sysctl"]),
    moduleInstances,
    updateDotDataBase,
};


exports = adcModule;
