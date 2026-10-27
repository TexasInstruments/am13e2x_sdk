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
 *  ======== ecap.syscfg.js ========
 */
"use strict";

let Common = system.getScript("/common");
let soc = system.getScript(`/soc/${Common.getSocName()}/drivers`);
let device = Common.getSocName()
let ecap_options = system.getScript(`/driverlib/device_driverlib_peripherals/${Common.getSocName()}/dl_ecap.js`);

let ecapBases = {
    "am13e230x" : ["ECAP0", "ECAP1"],
    "am13e232x" : ["ECAP0", "ECAP1", "ECAP2"]
}

let capIntSrc  = ecap_options.DL_ECAP_ISR_SOURCE.filter((i) => !(i.name.includes("CMP") || i.name.includes("PRD")) || i.name.includes("CTROVF"));
let apwmIntSrc = ecap_options.DL_ECAP_ISR_SOURCE.filter((i) => i.name.includes("CMP") || i.name.includes("PRD") || i.name.includes("CTROVF"));


let config = [
    {
        name        : "ecapBase",
        displayName : "ECAP Instance",
        default     : ecapBases[device][0],
        options     : ecapBases[device].map(x=>({name:x})),
    },
    {
        name        : "ecapMode",
        displayName : "ECAP Mode",
        default     : "CAPTURE",
        options     : [
            {name: "CAPTURE", displayName: "Capture"},
            {name: "APWM", displayName: "APWM"},
        ],
        onChange    : (inst, ui) => {
            ui.ecapInput.hidden           = inst.ecapMode != "CAPTURE";
            ui.captureMode.hidden         = inst.ecapMode != "CAPTURE";
            ui.eventStop.hidden           = inst.ecapMode != "CAPTURE";
            ui.eventPrescaler.hidden      = inst.ecapMode != "CAPTURE";
            ui.event1Polarity.hidden      = inst.ecapMode != "CAPTURE";
            ui.event2Polarity.hidden      = inst.ecapMode != "CAPTURE";
            ui.event3Polarity.hidden      = inst.ecapMode != "CAPTURE";
            ui.event4Polarity.hidden      = inst.ecapMode != "CAPTURE";
            ui.counterResetOnEvent.hidden = inst.ecapMode != "CAPTURE";
            ui.resetCounters.hidden       = inst.ecapMode != "CAPTURE";
            ui.reArm.hidden               = inst.ecapMode != "CAPTURE";

            ui.apwmPolarity.hidden   = inst.ecapMode != "APWM";
            ui.apwmPeriod.hidden     = inst.ecapMode != "APWM";
            ui.apwmCompare.hidden    = inst.ecapMode != "APWM";
            ui.apwmFreq.hidden       = inst.ecapMode != "APWM";
            ui.apwmDuty.hidden       = inst.ecapMode != "APWM";

            ui.interruptSourceCapture.hidden = inst.ecapMode != "CAPTURE";
            ui.interruptSourceAPWM.hidden    = inst.ecapMode != "APWM";
        }
    },
    {
        name        : "GROUP_CAPTURE",
        displayName : "Capture Configuration",
        config      : [
            {
                name        : "ecapInput",
                displayName : "ECAP Input",
                description : 'Select ECAP input.',
                hidden      : false,
                default     : ecap_options.DL_ECAP_INPUT[0].name,
                options     : ecap_options.DL_ECAP_INPUT
            },
            {
                name        : "captureMode",
                displayName : "Capture Mode",
                description : 'Sets the capture mode.',
                default     : ecap_options.DL_ECAP_CAPTURE_MODE[0].name,
                options     : ecap_options.DL_ECAP_CAPTURE_MODE
            },
            {
                name        : "eventStop",
                displayName : "Capture Stops At Event",
                description : 'Select the event number at which the counter stops or wraps',
                default     : ecap_options.DL_ECAP_EVENT[0].name,
                options     : ecap_options.DL_ECAP_EVENT
            },
            {
                name        : "eventPrescaler",
                displayName : "Event Prescaler",
                description : 'Sets the input prescaler.',
                default     : 0,
                range       : [0, 32]
            },
            ...[1,2,3,4].map(x=> {
                return {
                    name        : `event${x}Polarity`,
                    displayName : `Event ${x} Polarity`,
                    description : `Sets the Capture event polarity for Event ${x}.`,
                    default     : ecap_options.DL_ECAP_EVENT_POLARITY[0].name,
                    options     : ecap_options.DL_ECAP_EVENT_POLARITY
                };
            }),
            {
                name        : "counterResetOnEvent",
                displayName : "Enable Counter Reset",
                description : 'Enables counter reset on an event.',
                default     : [],
                minSelections: 0,
                options     : ecap_options.DL_ECAP_EVENT
            },
            {
                name        : "resetCounters",
                displayName : "Reset Counters",
                description : 'Resets ECAP counters and flags.',
                default     : false
            },
            {
                name        : "reArm",
                displayName : "Re-arm ECAP",
                description : 'Re-arms the ECAP module.',
                default     : true
            },
        ]
    },
    {
        name        : "GROUP_APWM",
        displayName : "APWM Configuration",
        config      : [
            {
                name        : "apwmPolarity",
                displayName : "APWM Polarity",
                description : 'Set ECAP APWM polarity.',
                hidden      : true,
                default     : ecap_options.DL_ECAP_APWM_POLARITY[0].name,
                options     : ecap_options.DL_ECAP_APWM_POLARITY
            },
            {
                name        : "apwmPeriod",
                displayName : "APWM Period [In Cycles]",
                description : 'Set ECAP APWM period in cycles.',
                hidden      : true,
                default     : 0,
                range       : [0, 0xFFFFFFFF]
            },
            {
                name        : "apwmCompare",
                displayName : "APWM Compare",
                description : 'Set ECAP APWM on or off time count.',
                hidden      : true,
                default     : 0,
                range       : [0, 0xFFFFFFFF]
            },
            {
                name        : "apwmFreq",
                displayName : "APWM Frequency",
                hidden      : true,
                default     : "",
                getValue    : (inst) => {
                    return Common.getUnitPrefix(Common.getBUSCLKFreq("ECAP") / (inst.apwmPeriod + 1)).str + "Hz"
                }
            },
            {
                name        : "apwmDuty",
                displayName : "APWM Duty Cycle",
                hidden      : true,
                default     : 0,
                getValue    : (inst) => {
                    return inst.apwmCompare / (inst.apwmPeriod + 1)
                }
            }
        ]
    },
    {
        name        : "interruptSourceCapture",
        displayName : "Interrupt Source",
        description : 'Select interrupt source.',
        hidden      : false,
        default     : [],
        minSelections: 0,
        options     : capIntSrc
    },
    {
        name        : "interruptSourceAPWM",
        displayName : "Interrupt Source",
        description : 'Select interrupt source.',
        hidden      : true,
        default     : [],
        minSelections: 0,
        options     : apwmIntSrc
    },
    {
        name        : "registerInterrupt",
        displayName : "Register Interrupt In The Core",
        default     : false,
    },
    {
        name        : "dmaSource",
        displayName : "DMA Source",
        description : 'Sets the ECAP DMA source.',
        hidden      : false,
        default     : ecap_options.DL_ECAP_EVENT[0].name,
        options     : ecap_options.DL_ECAP_EVENT
    },
    {
        name        : "phaseShiftCount",
        displayName : "Phase Shift Count",
        description : 'Sets a phase shift value count.',
        default     : 0,
        range       : [0, 0xFFFFFFFF]
    },
    {
        name        : "enableLoadCounter",
        displayName : "Enable Load Counter",
        description : 'Enable counter loading with phase shift value.',
        default     : false
    },
    {
        name        : "loadCounter",
        displayName : "Load Counter",
        description : 'Load the time stamp counter with phase shift value.',
        default     : false
    },
    {
        name        : "syncOutMode",
        displayName : "Sync Out Mode",
        description : 'Configures Sync out signal mode.',
        hidden      : false,
        default     : ecap_options.DL_ECAP_SYNC_OUT_MODE[0].name,
        options     : ecap_options.DL_ECAP_SYNC_OUT_MODE
    },
    {
        name        : "syncInPulseSource",
        displayName : "Sync-In Pulse Source",
        description : 'Set up the source for sync-in pulse.',
        default     : ecap_options.DL_ECAP_SYNC_IN_PULSE_SRC[0].name,
        options     : ecap_options.DL_ECAP_SYNC_IN_PULSE_SRC
    },
    {
        name        : "emulationMode",
        displayName : "Emulation Mode",
        description : 'Configures emulation mode.',
        default     : ecap_options.DL_ECAP_EMULATION_MODE[0].name,
        options     : ecap_options.DL_ECAP_EMULATION_MODE
    },
]

function moduleInstances(inst)
{
    let components = []

    if(inst.registerInterrupt) {
        components.push(
            {
                moduleName  : "/drivers/interrupt",
                name        : "INT",
                displayName : "ECAP Interrupt",
                collapsed   : true,
                requiredArgs : {
                    $name     : inst.$name + "_INT",
                    intSource : inst.ecapBase + "_INT"
                }
            }
        )
    }
    return components
}

function onValidate(inst, validation)
{
    // Check for duplicate ECAP instances
    var usedInsts = inst.$module.$instances.map(x=>x.ecapBase);
    if(Common.findDuplicates(usedInsts).duplicates.includes(inst.ecapBase)) {
        validation.logError(
            "This instance is already in use!", inst, "ecapBase");
    }

    /* Warn user if attempting to Load Counter without Enabling Load Counter */
    if ((inst.enableLoadCounter == false) && (inst.loadCounter == true)){
        validation.logWarning(
            "Enable Load Counter option is not set, code won't be generated for Load Counter.",
            inst, "loadCounter")
    }
}


function updateDotDataBase(mod, dataBase) {
    for(let inst of mod.$instances) {
        let ecapName    = inst.ecapBase
        let ecapInput   = inst.ecapInput.replace("DL_ECAP_INPUT_","")
        let syncIn      = inst.syncInPulseSource.replace("DL_ECAP_SYNC_IN_PULSE_SRC_","")
        let syncOut     = inst.syncOutMode.replace("DL_ECAP_SYNC_OUT_","")
        let intName     = ecapName + "_INT"
        let intSources  = inst.ecapMode == "CAPTURE" ? inst.interruptSourceCapture : inst.interruptSourceAPWM
        intSources      = intSources.map(x=> x.replace("DL_ECAP_ISR_SOURCE_",""))

        dataBase.addPeripheralName(ecapName, inst.$name, inst.ecapMode)

        if(ecapInput == "INPUTXBARX") {
            if(ecapName == "ECAP0") ecapInput = "INPUTXBAR7"
            if(ecapName == "ECAP1") ecapInput = "INPUTXBAR8"
        }
        if(inst.ecapMode == "CAPTURE") {
            let ecapIn = ecapName + "_IN"
            dataBase.addSignal(ecapIn)
            dataBase.addSignal(ecapInput)
            dataBase.addConnection(ecapInput, ecapIn)
        }
        if(!syncIn.includes("DISABLE")) {
            dataBase.addSignal(ecapName + "_SYNCIN")
            dataBase.addSignal(syncIn)
            dataBase.addConnection(syncIn, ecapName + "_SYNCIN")
        }
        if(!syncOut.includes("DISABLE")) {
            dataBase.addSignal(ecapName + "_SYNCOUT", syncOut)
        }
        if(intSources.length > 0) {
            dataBase.addInterrupt(intName, intSources.join("|"))
        }
    }
}

let longDescription = `The Enhanced Capture (ECAP) module is essential in systems where accurate timing of external events is
important. Uses for ECAP include:
*   Speed measurements of rotating machinery (for example, toothed sprockets sensed via Hall sensors)
*   Elapsed time measurements between position sensor triggers
*   Period and duty cycle measurements of pulse train signals
*   Decoding current or voltage amplitude derived from duty cycle encoded current/voltage sensors
`

var ecapModule = {
    displayName: "ECAP",
    description: "ECAP",
    defaultInstanceName: "APP_ECAP_",
    longDescription: longDescription,

    maxInstances: ecapBases[device].length,
    config: config,
    validate:  onValidate,
    moduleInstances: moduleInstances,

    templates: {
        configc: "/drivers/ecap/"+soc.getDriverVer("ecap")+"/dl_ecap_config.c.xdt",
        configh: "/drivers/ecap/"+soc.getDriverVer("ecap")+"/dl_ecap_config.h.xdt",
        Call: true,
        Reset: true,
        Power: true,
        Pinmux: true,
        Function: true,
    },

    modules: Common.autoForceModules(["config", "sysctl"]),
    updateDotDataBase
};


exports = ecapModule;
