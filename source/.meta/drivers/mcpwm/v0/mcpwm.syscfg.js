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
 *  ======== mcpwm.syscfg.js ========
 */
"use strict";


let Common = system.getScript("/common");
let device = Common.getSocName()
let soc    = system.getScript(`/soc/${Common.getSocName()}/drivers`);
let pwm_options = system.getScript(`/driverlib/device_driverlib_peripherals/${Common.getSocName()}/dl_mcpwm.js`);

let pinNames = ["1A", "1B", "2A", "2B", "3A", "3B"]
let aqNames  = ["PWM1A","PWM1B","PWM2A","PWM2B","PWM3A","PWM3B"]

let mcpwmBases = Object.keys(system.deviceData.peripherals).filter(x => x.startsWith("MCPWM"))

let config = [
    {
        name        : "mcpwmBase",
        displayName : "MCPWM Instance",
        default     : "Any",
        options     : ["Any", ...mcpwmBases].map(x=>({name:x})),
        onChange    : (inst, ui) => {
            ui.selectedInstance.hidden = (inst.mcpwmBase != "Any");
        }
    },
    {
        name        : "selectedInstance",
        displayName : "Selected Instance",
        description : "Instance can be selected under Pinmux",
        default     : "",
        getValue    : (inst) => {
            let solution = "";
            try{
                solution = inst.peripheral.$solution.peripheralName;
            }catch (e) {
                // do nothing
            }
            return solution;
        }
    },
    {
        name        : "pinList",
        displayName : "Add External Pins",
        hidden      : false,
        default     : pinNames,
        minSelections: 0,
        options     : pinNames.map(x => ({name: x, displayName:"MCPWMx_" + x})),
    },
    {
        name        : "registerInterrupt",
        displayName : "Register Interrupt In The Core",
        default     : false
    },
    {
        name        : "GROUP_MODULES",
        displayName : "MCPWM Submodules",
        collapsed   : false,
        config      : [
            {
                name            : "GROUP_ENABLE",
                displayName     : "Add / Remove Submodules",
                collapsed       : false,
                longDescription : "Removing a submodule will reset all its configurations to default",
                config          :[
                    ...aqNames.map(x => {
                        return {
                            name        : "enable" + x,
                            displayName : "Add Action Qualifiers for " + x,
                            default     : true,
                        }
                    }),
                    {
                        name        : "enableDeadBand",
                        displayName : "Add Dead Band Submodule",
                        default     : false,
                    },
                    {
                        name        : "enableTripZone",
                        displayName : "Add Trip Zone Submodule",
                        default     : false,
                    },
                    {
                        name        : "enableEventTrigger",
                        displayName : "Add Event Trigger Submodule",
                        default     : false,
                    },
                ]
            },
        ]
    }
]

const memoizedMCPWMFilter = _.memoize(
    (mcpwmBase) => (peripheral) => mcpwmBase == "Any" || mcpwmBase == peripheral.name,
    (mcpwmBase) => mcpwmBase
);

function onValidate(inst, validation)
{

}

function moduleInstances(inst){
    let components = [
        {
            moduleName  : "drivers/mcpwm/v0/mcpwm_timeBase.js",
            name        : "timeBase",
            displayName : "MCPWM Time Base",
            group       : "GROUP_MODULES",
            collapsed   : true,
        },
        {
            moduleName  : "drivers/mcpwm/v0/mcpwm_counterCompare.js",
            name        : "counterCompare",
            displayName : "MCPWM Counter Compare",
            group       : "GROUP_MODULES",
            collapsed   : true,
        },
        {
            moduleName  : "drivers/mcpwm/v0/mcpwm_actionQualifier.js",
            name        : "actionQualifier",
            displayName : "MCPWM Action Qualifier",
            group       : "GROUP_MODULES",
            collapsed   : true,
            requiredArgs: {
                aqList  : aqNames.filter(x => inst["enable" + x]),
            }
        },
    ]

    if(inst.enableDeadBand){
        components.push(
            {
                moduleName  : "drivers/mcpwm/v0/mcpwm_deadBand.js",
                name        : "deadBand",
                displayName : "MCPWM Dead-Band",
                group       : "GROUP_MODULES",
                collapsed   : true,
            }
        )
    }

    if(inst.enableTripZone){
        components.push(
            {
                moduleName  : "drivers/mcpwm/v0/mcpwm_tripZone.js",
                name        : "tripZone",
                displayName : "MCPWM Trip Zone",
                group       : "GROUP_MODULES",
                collapsed   : true,
            }
        )
    }

    if(inst.enableEventTrigger){
        components.push(
            {
                moduleName  : "drivers/mcpwm/v0/mcpwm_eventTrigger.js",
                name        : "eventTrigger",
                displayName : "MCPWM Event Trigger Configuration",
                group       : "GROUP_MODULES",
                collapsed   : true,
            }
        )
    }

    components.push(
        {
            moduleName  : "drivers/mcpwm/v0/mcpwm_loadMode.js",
            name        : "loadMode",
            displayName : "MCPWM Register Load Mode Configuration",
            group       : "GROUP_MODULES",
            collapsed   : true,
        }
    )

    if(inst.registerInterrupt) {
        components.push(
            {
                moduleName  : "/drivers/interrupt",
                name        : "INT",
                displayName : "PWM Interrupt",
                collapsed   : false,
                requiredArgs : {
                    $name                   : inst.$name + "_INT",
                    pinmuxPeripheral        : true,
                    pinmuxPeripheralIntName : "#_INT"
                }
            }
        )
    }
    return components
}

function pinmuxRequirements(inst) {

    let resources = []

    for(let pin of inst.pinList) {
        resources.push({
            name            : pin,
            displayName     : pin + " Pin",
            interfaceNames  : [pin],
        });
    }

    let mcpwm = {
        name          : "peripheral",
        displayName   : "MCPWM Peripheral",
        interfaceName : "MCPWM",
        filter        : memoizedMCPWMFilter(inst.mcpwmBase),
        resources     : resources,
    };
    return [mcpwm];
}

function MCPWM_AQ_Label(aq) {
    if (!aq) return ""

    let aqConfigs   = []

    aqConfigs = Object.keys(aq).filter(x=> x.startsWith("actionAt"))
    aqConfigs = aqConfigs.map(x => x + ":" + aq[x])
    aqConfigs = aqConfigs.map(x => x.replace("actionAt","").replace("DL_MCPWM_AQ_OUTPUT_",""))
    aqConfigs = aqConfigs.filter(x=> !x.includes("NO_CHANGE"))

    return aqConfigs.join("\\n")
}

function MCPWM_AQ_DB_Connections(pwmName, aq, db, pin, dbOut, dataBase) {
    let channel     = pin[0]
    let dbIn        = ""
    let APath       = "PWM" + channel + "A"
    let BPath       = "PWM" + channel + "B"
    let APathLabels = []
    let BPathLabels = []
    let labels      = []

    if(db.enableRED) {
        APath = db.inputRED.endsWith("PWMA") ? "PWM" + channel + "A":
                db.inputRED.endsWith("PWMB") ? "PWM" + channel + "B": ""

        APathLabels.push("RED")
        if(db.polarityRED.endsWith("LOW"))
            APathLabels.push("Inverted")
    }
    if(db.enableFED) {
        BPath = db.inputFED.endsWith("PWMA") ? "PWM" + channel + "A":
                db.inputFED.endsWith("PWMB") ? "PWM" + channel + "B": ""
        if(db.inputFED.endsWith("RED")){
            BPath = APath
            BPathLabels.push("RED")
        }
        BPathLabels.push("FED")
        if(db.polarityFED.endsWith("LOW"))
            BPathLabels.push("Inverted")
    }

    if(pin.endsWith("A")){
        dbIn   = db.outputSwapOutA ? BPath : APath
        labels = db.outputSwapOutA ? BPathLabels : APathLabels
    }
    else if(pin.endsWith("B")){
        dbIn   = db.outputSwapOutB ? APath : BPath
        labels = db.outputSwapOutB ? APathLabels : BPathLabels
    }

    let aqConfig = MCPWM_AQ_Label(aq[dbIn])
    dbIn = pwmName + "_AQ_" + dbIn.replace("PWM","")
    dataBase.addSignal(dbIn,  aqConfig)
    dataBase.addConnection(dbIn, dbOut,  labels.join(","))
}
function updateDotDataBase(mod, dataBase)
{
    for(let pwm of mod.$instances) {
        let pwmName   = pwm.peripheral.$solution.peripheralName.replace("MCPWM","PWM")

        dataBase.addPeripheralName(pwmName, pwm.$name, "TB Freq=" + pwm.timeBase.tbClkFreq_display + ", PWM Freq=" + pwm.timeBase.pwmFreq)
        for(let pin of pwm.pinList) {
            let gpioName = pwm.peripheral[pin].$solution.devicePinName
            let pinName  = pwmName + "_" + pin
            let dbOut    = pwmName + "_DB_" + pin

            dataBase.addGPIO(gpioName)
            dataBase.addSignal(pinName)
            dataBase.addSignal(dbOut)
            dataBase.addConnection(dbOut, pinName, pwm.enableTripZone ? "TripLogic" : "")
            dataBase.addConnection(pinName, gpioName)

            if(pwm.enableDeadBand) {
                MCPWM_AQ_DB_Connections(pwmName, pwm.actionQualifier, pwm.deadBand, pin, dbOut, dataBase)
            }
            else {
                let dbIn     = pwmName + "_AQ_" + pin
                let aqConfig = MCPWM_AQ_Label(pwm.actionQualifier["PWM"+pin])

                dataBase.addSignal(dbIn, aqConfig)
                dataBase.addConnection(dbIn, dbOut)
            }
        }
        if(pwm.enableTripZone){
            let tripLogic   = pwmName + "_TripZone"
            let tripSources = pwm.tripZone.oneShotSource.map(x=> x.replace("DL_MCPWM_TZ_SIGNAL_OST","TZ"))
            tripSources     = tripSources.concat(pwm.tripZone.CBCSource.map(x=> x.replace("DL_MCPWM_TZ_SIGNAL_CBC","TZ")))
            tripSources     = [...new Set(tripSources)]

            dataBase.addSignal(tripLogic)
            dataBase.addConnection("{" + tripSources.join(" ") + "}", tripLogic)
        }
        if(pwm.enableEventTrigger){
            let timeBase = pwmName + "_TBCTR"

            let events   = Object.keys(pwm.eventTrigger).filter(x=> x.endsWith("_eventSource")) // events includes SOC and ET
            events       = events.filter(x=> !pwm.eventTrigger[x].includes("DISABLE"))

            for (let x of events) {
                let eventName   = pwmName + "_" + x.replace("_eventSource","")
                let eventSource = pwm.eventTrigger[x].replace("DL_MCPWM_SOC_","").replace("DL_MCPWM_EVT_","").replace("TBCTR_","TBCTR=")

                dataBase.addSignal(eventName, eventSource)
            }

            let intName    = pwmName + "_INT"
            let intSources = pwm.eventTrigger.intSources.map(x => x.replace("DL_MCPWM_INT_",""))
            let etSources  = intSources.filter(x => x.startsWith("ET"))

            if(intSources.length > 0) {
                dataBase.addInterrupt(intName, intSources.join("|"))

                for (let i of etSources) {
                    let eventName = pwmName + "_" + i.replace("ET_", "ET")
                    dataBase.addSignal(eventName)
                    dataBase.addConnection(eventName, intName)
                }
                if(intSources.includes("TZ_CBC") || intSources.includes("TZ_OST")) {
                    let tripLogic   = pwmName + "_TripZone"
                    dataBase.addSignal(tripLogic)
                    dataBase.addConnection(tripLogic, intName)
                }
            }

        }
    }
}

var mcpwmModule = {
    displayName: "MCPWM",
    description: "MCPWM",
    defaultInstanceName: "APP_MCPWM_",
    // longDescription: longDescription,
    maxInstances: mcpwmBases.length,

    config: config,
    validate:  onValidate,
    pinmuxRequirements: pinmuxRequirements,

    moduleInstances,
    modules: Common.autoForceModules(["config", "sysctl"]),

    templates: {
        configc : "/drivers/mcpwm/"+ soc.getDriverVer("mcpwm") + "/dl_mcpwm_config.c.xdt",
        configh : "/drivers/mcpwm/"+ soc.getDriverVer("mcpwm") + "/dl_mcpwm_config.h.xdt",
        Call: true,
        Reset: true,
        Power: true,
        Pinmux: true,
        Function: true
    },

    updateDotDataBase
};


exports = mcpwmModule;
