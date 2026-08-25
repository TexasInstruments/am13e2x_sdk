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
let sysctl_options = system.getScript(`/driverlib/device_driverlib_peripherals/${Common.getSocName()}/dl_sysctl.js`);
let dacOutsAvailable = sysctl_options.DL_SYSCTL_DACOUTEN.map(x=>x.name.replace("DL_SYSCTL_DACOUTEN_",""))

let cmpssliteBases = {
    "am13e230x" : ["CMPSS0", "CMPSS1", "CMPSS2", "CMPSS3"],
    "am13e232x" : ["CMPSS0", "CMPSS1", "CMPSS2", "CMPSS3"]
}

let config = [{
        name        : "cmpssliteBase",
        displayName : "CMPSSLITE Instance",
        description : 'Instance of the CMPSSLITE used.',
        default     : cmpssliteBases[device][0],
        options     : cmpssliteBases[device].map(x=>({name:x})),
    },
    {
        name        : "enableModule",
        displayName : "Enable Module",
        description : 'Enables the CMPSSLITE module.',
        default     : true
    },
    {
        name        : "hysteresis",
        displayName : "Hysteresis",
        description : 'Sets the the amount of hysteresis on the comparator inputs.',
        default     : cmpsslite_options.DL_CMPSSLITE_HYSTERESIS[0].name,
        options     : cmpsslite_options.DL_CMPSSLITE_HYSTERESIS
    },
    {
        name        : "dacSwLoadSelect",
        displayName : "DAC Value Load",
        description : 'When is DAC value loaded from shadow register',
        hidden      : false,
        default     : cmpsslite_options.DL_CMPSSLITE_DACVAL[0].name,
        options     : cmpsslite_options.DL_CMPSSLITE_DACVAL
    },
    {
        name            : "GROUP_ENABLE",
        displayName     : "Add / Remove Submodules",
        longDescription : "Removing a submodule will reset all its configurations to default",
        config          : [
            {
                name        : "useHighComparator",
                displayName : "Use High Comparator",
                default     : true,
            },
            {
                name        : "useLowComparator",
                displayName : "Use Low Comparator",
                default     : true,
            },
            {
                name        : "useFilterHigh",
                displayName : "Use High Comparator Digital Filter",
                default     : true,
            },
            {
                name        : "useFilterLow",
                displayName : "Use Low Comparator Digital Filter",
                default     : true,
            },
            {
                name        : "useDACHigh",
                displayName : "Use High Comparator DAC",
                default     : true,
            },
            {
                name        : "useDACLow",
                displayName : "Use Low Comparator DAC",
                default     : true,
            },
        ]
    },
    {
        name        : "GROUP_HIGH",
        displayName : "High Comparator Subsystem",
        collapsed   : false,
        config      : [
            {
                name        : "syncSourceH",
                displayName : "Sync Source",
                description : 'Specify the number of the PWMSYNCPER source',
                longDescription : 'Sync source for DAC and Digital Filter Reset',
                hidden      : false,
                default     : cmpsslite_options.DL_CMPSSLITE_SYNCSOURCE[0].name,
                options     : cmpsslite_options.DL_CMPSSLITE_SYNCSOURCE
            },
        ]
    },
    {
        name        : "GROUP_LOW",
        displayName : "Low Comparator Subsystem",
        collapsed   : false,
        config      : [
            {
                name        : "syncSourceL",
                displayName : "Sync Source",
                description : 'Specify the number of the PWMSYNCPER source',
                longDescription : 'Sync source for DAC and Digital Filter Reset',
                hidden      : false,
                default     : cmpsslite_options.DL_CMPSSLITE_SYNCSOURCE[0].name,
                options     : cmpsslite_options.DL_CMPSSLITE_SYNCSOURCE
            },
        ]
    }
]


function onValidate(inst, validation)
{
    // Check for duplicate CMPSSLITE instances
    var usedInsts = inst.$module.$instances.map(x=>x.cmpssliteBase);
    if(Common.findDuplicates(usedInsts).duplicates.includes(inst.cmpssliteBase)) {
        validation.logError(
            "This instance is already in use!", inst, "cmpssliteBase");
    }

    if(inst.highComp){
        if((inst.highComp.nMuxSel == "DAC") && !inst.useDACHigh)
        {
            validation.logError(
                "DAC is not enabled. Enable High DAC under 'Add/Remove Submodules'",
                inst.highComp, "nMuxSel");
        }

        if(["DL_CMPSSLITE_TRIP_FILTER", "DL_CMPSSLITE_TRIP_LATCH"].includes(inst.highComp.tripSourceSelect)  && !inst.useFilterHigh)
        {
            validation.logError(
                "Digital Filter is not enabled. Enable High Comparator Digital Filter under 'Add/Remove Submodules'",
                inst.highComp, "tripSourceSelect");
        }

        if(["DL_CMPSSLITE_TRIPOUT_FILTER", "DL_CMPSSLITE_TRIPOUT_LATCH"].includes(inst.highComp.tripOutSourceSelect)  && !inst.useFilterHigh)
        {
            validation.logError(
                "Digital Filter is not enabled. Enable High Comparator Digital Filter under 'Add/Remove Submodules'",
                inst.highComp, "tripOutSourceSelect");
        }

        if((inst.highComp.nMuxSel == "DAC") && inst.highDAC && (inst.highDAC.enableDACOUT)) {
            validation.logError(
                "External DACOUT cannot be enabled if DAC is used as comparator input",
                inst.highDAC, "enableDACOUT");
        }
    }

    if(inst.lowComp) {
        if((inst.lowComp.nMuxSel == "DAC") && !inst.useDACLow)
        {
            validation.logError(
                "DAC is not enabled. Enable Low DAC under 'Add/Remove Submodules'",
                inst.lowComp, "nMuxSel");
        }

        if(["DL_CMPSSLITE_TRIP_FILTER", "DL_CMPSSLITE_TRIP_LATCH"].includes(inst.lowComp.tripSourceSelect)  && !inst.useFilterLow)
        {
            validation.logError(
                "Digital Filter is not enabled. Enable Low Comparator Digital Filter under 'Add/Remove Submodules'",
                inst.lowComp, "tripSourceSelect");
        }

        if(["DL_CMPSSLITE_TRIPOUT_FILTER", "DL_CMPSSLITE_TRIPOUT_LATCH"].includes(inst.lowComp.tripOutSourceSelect)  && !inst.useFilterLow)
        {
            validation.logError(
                "Digital Filter is not enabled. Enable Low Comparator Digital Filter under 'Add/Remove Submodules'",
                inst.lowComp, "tripOutSourceSelect");
        }

        if((inst.lowComp.nMuxSel == "DAC") && inst.lowDAC && (inst.lowDAC.enableDACOUT)) {
            validation.logError(
                "External DACOUT cannot be enabled if DAC is used as comparator input",
                inst.lowDAC, "enableDACOUT");
        }
    }
}

function moduleInstances(inst) {
    let components =[]
    let dacOutHPresent = dacOutsAvailable.includes(inst.cmpssliteBase + "_DACH")
    let dacOutLPresent = dacOutsAvailable.includes(inst.cmpssliteBase + "_DACL")

    if(inst.useHighComparator) {
        components.push(
            {
                moduleName  : "/drivers/cmpsslite/v0/cmpsslite_comp.js",
                name        : "highComp",
                displayName : "High Comparator Configuration",
                collapsed   : true,
                group       : "GROUP_HIGH",
                args        : {
                    $name : inst.$name + "_COMPH",
                    cmpssInstance : inst.cmpssliteBase,
                    compType : "H"
                }
            }
        )
    }
    if(inst.useLowComparator) {
        components.push(
            {
                moduleName  : "/drivers/cmpsslite/v0/cmpsslite_comp.js",
                name        : "lowComp",
                displayName : "Low Comparator Configuration",
                collapsed   : true,
                group       : "GROUP_LOW",
                args        : {
                    $name : inst.$name + "_COMPL",
                    cmpssInstance : inst.cmpssliteBase,
                    compType : "L"
                }
            }
        )
    }
    if(inst.useFilterHigh) {
        components.push(
            {
                moduleName  : "/drivers/cmpsslite/v0/cmpsslite_filter.js",
                name        : "highFilter",
                displayName : "High Comparator Digital Filter Configuration",
                collapsed   : true,
                group       : "GROUP_HIGH",
                args        : {
                    $name : inst.$name + "_FILTH",
                }
            }
        )
    }
    if(inst.useFilterLow) {
        components.push(
            {
                moduleName  : "/drivers/cmpsslite/v0/cmpsslite_filter.js",
                name        : "lowFilter",
                displayName : "Low Comparator Digital Filter Configuration",
                collapsed   : true,
                group       : "GROUP_LOW",
                args        : {
                    $name : inst.$name + "_FILTL",
                }
            }
        )
    }
    if(inst.useDACHigh) {
        components.push(
            {
                moduleName  : "/drivers/cmpsslite/v0/cmpsslite_dac.js",
                name        : "highDAC",
                displayName : "High DAC Configuration",
                collapsed   : true,
                group       : "GROUP_HIGH",
                args        : {
                    $name         : inst.$name + "_DACH",
                    cmpssInstance : inst.cmpssliteBase,
                    dacType       : "H",
                    dacOutPresent : dacOutHPresent
                }
            }
        )
    }
    if(inst.useDACLow) {
        components.push(
            {
                moduleName  : "/drivers/cmpsslite/v0/cmpsslite_dac.js",
                name        : "lowDAC",
                displayName : "Low DAC Configuration",
                collapsed   : true,
                group       : "GROUP_LOW",
                args        : {
                    $name         : inst.$name + "_DACL",
                    cmpssInstance : inst.cmpssliteBase,
                    dacType       : "L",
                    dacOutPresent : dacOutLPresent,
                }
            }
        )
    }
    return components
}

function updateDotDataBase(mod, dataBase) {
    for(let inst of mod.$instances) {
        let cmpssName = inst.cmpssliteBase
        dataBase.addPeripheralName(cmpssName, inst.$name)

        for(let compType of ["H", "L"]){
            let comp = (compType == "H") ? inst.highComp : inst.lowComp

            if(comp) {
                let compName            = cmpssName + "_COMP" + compType
                let trip                = cmpssName + "_CTRIP" + compType
                let tripOut             = cmpssName + "_CTRIPOUT" + compType
                let tripSourceSelect    = comp.tripSourceSelect.replace("DL_CMPSSLITE_TRIP_","")
                let tripOutSourceSelect = comp.tripOutSourceSelect.replace("DL_CMPSSLITE_TRIPOUT_","")
                let invert              = comp.invert ? ",Invert" : ""
                let pIn                 = comp.pMuxSel
                let nIn                 = comp.nMuxSel

                if(pIn != "None")
                    dataBase.addGPIO(pIn)

                if(nIn == "DAC") {
                    nIn = cmpssName + "_DAC" + compType
                    dataBase.addSignal(nIn)
                    dataBase.forceSignalsToSameRank(cmpssName, [compName, nIn])
                }
                else if(nIn != "None") {
                    nIn = comp.nMuxSel
                    dataBase.addGPIO(nIn)
                }

                dataBase.addAnalogComp(compName, "CMP", pIn, nIn)
                dataBase.addSignal(trip, tripSourceSelect + invert)
                dataBase.addSignal(tripOut, tripOutSourceSelect + invert)
                dataBase.addConnection(compName, trip)
                dataBase.addConnection(compName, tripOut)
            }
        }
        for(let dacType of ["H", "L"]){
            let dac = (dacType == "H") ? inst.highDAC : inst.lowDAC

            if(dac && dac.enableDACOUT){
                let gpioName = dac.devicePinName_dacout
                let dacName = cmpssName + "_DAC" + dacType

                dataBase.addGPIO(gpioName)
                dataBase.addSignal(dacName)
                dataBase.addConnection(dacName, gpioName)
            }
        }
    }
}

/*
 *  ======== cmpsslite_module ========
 *  Define the CMPSSLITE properties and methods
 */
let cmpsslite_module = {
    displayName: "CMPSSLITE",
    description: "Comparator Subsystem Lite",
    longDescription:`
CMPSSLITE module is used for high-speed analog monitoring for [e.g., Overcurrent/Peak Current Mode Control].

Each CMPSS block utilizes dual analog comparators (COMPH and COMPL) with integrated 12-bit DACs for
programmable reference thresholds.

The output is processed through an on-chip digital filter to prevent nuisance trips from switching
noise before being routed via the PWMBAR to trigger immediate, low-latency PWM shutdown.

The output can also be routed to an external GPIO via OUTPUTXBARs.

![an offline image](.meta/drivers/cmpsslite/v0/images/cmpssOutput.png "CMPSSLITE Output")


**User Configurations** :
 - **Comparator Settings** :
    - Configure the positive and negative inputs. Negative input can be either DAC or external pin.
    - Configure the output signals CTRIP and CTRIPOUT. CTRIP is routed to PWMXBAR and CTRIPOUT is routed to OUTPUTXBAR.
    - Ouput signals can be either the raw output from the comparator or the processed output from the digital filter.
 - **Digital Filter Settings** :
    - Configure the digital filter parameters.
    - Configure the sync source (from PWM module) for the reset.
 - **DAC Settings**:
    - Configure the initial DAC value. DAC value can be updated in the application as well
    - DACOUT for the following modules can be routed to an external pin.
        - ${dacOutsAvailable.join(", ")}
    - DACOUT can either be used as negative input to the comparator or as an external pin.
    - Configure the sync settings for the DAC value load


**How to use CMPSS output to trip PWM?**
 - Configure CTRIP as per the requirement.
 - Add a PWMXBAR instance and select CTRIP signal as input source. PWMXBARx generates the signal TZx. PWMXBAR1 generates TZ1, PWMXBAR2 generates TZ2 etc.
 - In the PWM module's Trip Zone settings, select the reuired TZx signals as the trip source

**How to route CMPSS output on an external pin?**
 - Configure CTRIPOUT as per the requirement.
 - Add an OUTPUTXBAR instance and select CTRIPOUT signal as input source.
 - Configure the external pin in the Pinmux setings
`,
    defaultInstanceName: "APP_CMPSSLITE_",
    maxInstances: cmpssliteBases[device].length,
    config: config,
    validate:  onValidate,

    modules: Common.autoForceModules(["config", "sysctl"]),
    moduleInstances,

    templates: {
        configc: "/drivers/cmpsslite/"+soc.getDriverVer("cmpsslite")+"/dl_cmpsslite_config.c.xdt",
        configh: "/drivers/cmpsslite/"+soc.getDriverVer("cmpsslite")+"/dl_cmpsslite_config.h.xdt",
        Call: true,
        Reset: true,
        Power: true,
        Pinmux: true,
        Function: true,

    },

    updateDotDataBase
};


exports = cmpsslite_module;
