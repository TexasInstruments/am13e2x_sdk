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
 *  ======== eqep.syscfg.js ========
 */
"use strict";

let Common = system.getScript("/common");
let soc = system.getScript(`/soc/${Common.getSocName()}/drivers`);
let device = Common.getSocName()
let eqep_options = system.getScript(`/driverlib/device_driverlib_peripherals/${Common.getSocName()}/dl_eqep.js`);
let xbar_options = system.getScript(`/driverlib/device_driverlib_peripherals/${Common.getSocName()}/dl_xbar.js`);


let eqepBases = {
    "am13e230x" : ["EQEP0", "EQEP1", "EQEP2"],
    "am13e232x" : ["EQEP0", "EQEP1"]
}


let config = [
    {
        name        : "eqepBase",
        displayName : "EQEP Instance",
        default     : eqepBases[device][0],
        options     : eqepBases[device].map(x=>({name:x})),
    },
    {
        name        : "emulationMode",
        displayName : "Emulation Mode",
        default     : eqep_options.DL_EQEP_EMULATION_MODE[0].name,
        options     : eqep_options.DL_EQEP_EMULATION_MODE,
    },
    {
        name        : "GROUP_Input_Config",
        displayName : "Input Configuration",
        config      : [
            {
                name        : "qepASrc",
                displayName : "QEPA Source",
                description : "Selects the source for QEPA signal.",
                default     : eqep_options.DL_EQEP_SOURCE[0].name,
                options     : eqep_options.DL_EQEP_SOURCE
            },
            {
                name        : "qepBSrc",
                displayName : "QEPB Source",
                description : "Selects the source for QEPB signal.",
                default     : eqep_options.DL_EQEP_SOURCE[0].name,
                options     : eqep_options.DL_EQEP_SOURCE
            },
            {
                name        : "qepIndexSrc",
                displayName : "QEPI/Index Source",
                description : "Selects the source for Index signal.",
                default     : eqep_options.DL_EQEP_SOURCE[0].name,
                options     : eqep_options.DL_EQEP_SOURCE
            },
            {
                name        : "qepStrobeSrc",
                displayName : "Strobe Source",
                description : "Set the strobe input source of the eQEP module.",
                default     : eqep_options.DL_EQEP_STROBE_SOURCE[0].name,
                options     : eqep_options.DL_EQEP_STROBE_SOURCE
            },
        ]
    },
    {
        name        : "GROUP_Qma_Config",
        displayName : "Quadrature Mode Adapter (QMA)",
        config      : [
            {
                name        : "qmaMode",
                displayName : "QMA Mode",
                description : "Mode select for QMA.",
                default     : eqep_options.DL_EQEP_QMA_MODE[0].name,
                options     : eqep_options.DL_EQEP_QMA_MODE
            },

        ]
    },
    {
        name            : "GROUP_DECODER",
        displayName     : "Quadrature Decoder Unit (QDU)",
        config          : [
            // setInputPolarity
            {
                name         : "inputPolarity",
                displayName  : "Input Polarity",
                description  : "Sets the polarity of the eQEP module's input signals.",
                default      : [],
                minSelections: 0,
                options      :
                [
                    {name: "invertQEPA", displayName: "Invert QEPA"},
                    {name: "invertQEPB", displayName: "Invert QEPB"},
                    {name: "invertIndex", displayName: "Invert Index"},
                    {name: "invertStrobe", displayName: "Invert Strobe"},
                ]
            },
            // setDecoderConfig
            {
                name            : "positionCounterSource",
                displayName     : "Position Counter Source (QSRC)",
                description     : "Select the source for the position counter.",
                longDescription : `Specify if quadrature signals are being provided on QEPA and QEPB,
                                if a direction signal and a clock are being provided, or if the direction
                                should be hard-wired for a single direction with QEPA used for input.`,
                default         : eqep_options.DL_EQEP_OPEARTION_MODE[0].name,
                options         : eqep_options.DL_EQEP_OPEARTION_MODE
            },
            {
                name        : "externalClockRate",
                displayName : "Resolution",
                description : "Specify if both rising and falling edges should be counted or just rising edges",
                default     : eqep_options.DL_EQEP_RESOLUTION[0].name,
                options     : eqep_options.DL_EQEP_RESOLUTION.map(x=> ({name:x.name, displayName:x.name.replace("DL_EQEP_CONFIG_","") + " : " + x.displayName}))
            },
            {
                name        : "eqepSwap",
                displayName : "Swap QEPA And QEPB",
                description : `Specify if the signals provided on QEPA and QEPB should be swapped
                                before being processed.`,
                default     : eqep_options.DL_EQEP_SWAP[0].name,
                options     : eqep_options.DL_EQEP_SWAP
            },
            {
                name        : "indexGate",
                displayName : "Index Pulse Gating",
                description : `Specify if the gating of the index pulse should be enabled or disabled.`,
                default     : eqep_options.DL_EQEP_IGATE[0].name,
                options     : eqep_options.DL_EQEP_IGATE
            },
            {
                name        : "enableDirectionChangeDuringIndex",
                displayName : "Enable Direction Change During Index",
                description : "Enable direction change during index",
                default     : false
            }
        ]
    },
    {
        name            : "GROUP_POSITION",
        displayName     : "Position Counter and Control Unit (PCCU)",
        description     : "",
        longDescription : "",
        config          : [
            // enableModule / disableModule
            {
                name        : "enablePositionCounterOrReset",
                displayName : "Enable Position Counter",
                description : 'Enables the eQEP module.',
                default     : false
            },
            // setPositionCounterConfig
            {
                name        : "positionCounterResetMode",
                displayName : "Position Counter Reset Mode",
                description : "Configuration for the eQEP module position counter.",
                default     : eqep_options.DL_EQEP_POSITION_RESET_MODE[0].name,
                options     : eqep_options.DL_EQEP_POSITION_RESET_MODE
            },
            {
                name        : "maxPositionCount",
                displayName : "Maximum Position",
                description : "Specifies the maximum position value.",
                default     : 0,
                range       : [0, 0xFFFFFFFF]
            },
            // setPosition
            {
                name        : "positionCount",
                displayName : "Position Counter (QPOSCNT)",
                description : "Sets the current encoder position.",
                default     : 0,
                range       : [0, 0xFFFFFFFF]
            },
            {
                name: "GROUP_LATCH",
                displayName: "Latch Mode Configuration",
                description: "",
                longDescription: "",
                config: [
                    // setLatchMode
                    {
                        name        : "latchModeConfig",
                        displayName : "QEP Capture Latch Mode (QCLM)",
                        description : "Specify the event that latches the position counter.",
                        default     : "DL_EQEP_LATCH_CNT_READ_BY_CPU",
                        options     :
                        [
                            {name: "DL_EQEP_LATCH_CNT_READ_BY_CPU",    displayName: "On position counter read"},
                            {name: "DL_EQEP_LATCH_UNIT_TIME_OUT",      displayName: "On unit time-out event"},
                        ]
                    },
                    {
                        name        : "strobeEventLatchConfig",
                        displayName : "Strobe Event Latch (SEL)",
                        description : "Specify which strobe event will latch the position counter into the strobe position latch register. ",
                        default     : "DL_EQEP_LATCH_RISING_STROBE",
                        options     :
                        [
                            {name: "DL_EQEP_LATCH_RISING_STROBE",      displayName: "On rising edge of strobe"},
                            {name: "DL_EQEP_LATCH_EDGE_DIR_STROBE",    displayName: "On rising edge when clockwise, on falling when counter clockwise"},
                        ]
                    },
                    {
                        name        : "indexEventLatchConfig",
                        displayName : "Index Event Latch (IEL)",
                        description : "Specify which index event will latch the position counter into the index position latch register.",
                        default     : "DL_EQEP_LATCH_RISING_INDEX",
                        options     :
                        [
                            {name: "DL_EQEP_LATCH_RISING_INDEX",       displayName: "On rising edge of index"},
                            {name: "DL_EQEP_LATCH_FALLING_INDEX",      displayName: "On falling edge of index"},
                            {name: "DL_EQEP_LATCH_SW_INDEX_MARKER",    displayName: "On software index marker"},
                        ]
                    },
                ]
            },
            {
                name: "GROUP_INITIALIZATION",
                displayName: "Position Initialization Configuration",
                description: "",
                longDescription: "",
                config: [
                    // setPositionInitMode
                    {
                        name        : "positionInitModeOnStrobe",
                        displayName : "Position Strobe Events (SEI)",
                        description : "Specify which strobe event will initialize the position counter.",
                        default     : "DL_EQEP_INIT_DO_NOTHING",
                        options     :
                        [
                            {name: "DL_EQEP_INIT_DO_NOTHING",   displayName: "Action is disabled"},
                            {name: "DL_EQEP_INIT_RISING_STROBE",   displayName: "On rising edge of strobe"},
                            {name: "DL_EQEP_INIT_EDGE_DIR_STROBE",   displayName: "On rising edge when clockwise, on falling when counter clockwise"},
                        ]
                    },
                    {
                        name        : "positionInitModeOnIndex",
                        displayName : "Position Index Events (IEI)",
                        description : "Specify which index event will initialize the position counter.",
                        default     : "DL_EQEP_INIT_DO_NOTHING",
                        options     :
                        [
                            {name: "DL_EQEP_INIT_DO_NOTHING",   displayName: "Action is disabled"},
                            {name: "DL_EQEP_INIT_RISING_INDEX",   displayName: "On rising edge of index"},
                            {name: "DL_EQEP_INIT_FALLING_INDEX",   displayName: "On falling edge of index"},
                        ]
                    },
                    // setSWPositionInit
                    {
                        name        : "swInitializePositionCounter",
                        displayName : "Software Init Position Counter",
                        description : 'Sets the software initialization of the encoder position counter.',
                        default     : false
                    },
                    // setInitialPosition
                    {
                        name        : "initialPositionCount",
                        displayName : "Position Counter Init Value",
                        description : 'Sets the init value for the encoder position counter.',
                        default     : 0,
                        range       : [0, 0xFFFFFFFF]

                    },
                ]
            },
            {
                name: "GROUP_COMPARE",
                displayName: "Compare Configuration",
                description: "",
                longDescription: "",
                config: [
                    // enableCompare / disableCompare
                    {
                        name        : "enablePositionCompare",
                        displayName : "Enable Position-Compare Unit",
                        description : 'Enables the eQEP module position-compare unit.',
                        default     : false
                    },
                    // setCompareConfig
                    {
                        name        : "positionCompare",
                        displayName : "Compare Value",
                        description : 'The value to which the position count value is compared for a position-compare event.',
                        default     : 0,
                        range       : [0, 0xFFFFFFFF]
                    },
                    {
                        name        : "shadowLoadConfig",
                        displayName : "Shadow Load Config (PCLOAD)",
                        description : "Specify if a shadow is enabled and when should the load should occur.",
                        hidden      : false,
                        default     : "DL_EQEP_COMPARE_NO_SHADOW",
                        options     :
                        [
                            {name: "DL_EQEP_COMPARE_NO_SHADOW",        displayName: "Disable shadow of QPOSCMP"},
                            {name: "DL_EQEP_COMPARE_LOAD_ON_ZERO",     displayName: "Load on QPOSCNT = 0"},
                            {name: "DL_EQEP_COMPARE_LOAD_ON_MATCH",    displayName: "Load on QPOSCNT = QPOSCMP"},
                        ]
                    },
                    {
                        name        : "syncOutConfig",
                        displayName : "Sync Out",
                        description : "Specify if there is a sync output pulse and which pin should be used.",
                        default     : eqep_options.DL_EQEP_SYNCOUT[0].name,
                        options     : eqep_options.DL_EQEP_SYNCOUT
                    },
                    {
                        name        : "syncOutPulseWidthcycles",
                        displayName : "Sync Out Pulse Width Cycles",
                        description : 'The width of the pulse that can be generated on a position-compare event.  It is in units of 4 SYSCLKOUT cycles.',
                        default     : 0,
                        range       : [0, 0xFFFFFFFF]
                    },
                ]
            },
        ]
    },
    {
        name            : "GROUP_EDGE_CAPTURE",
        displayName     : "Edge Capture Unit (QCAP)",
        config          : [
            // enableCapture / disableCapture
            {
                name        : "enableCapture",
                displayName : "Enable Edge-Capture Unit",
                description : 'Enables the eQEP module edge-capture unit.',
                default     : false
            },
            // setCaptureConfig
            {
                name        : "capPrescale",
                displayName : "Capture Prescaler (QC Timer)",
                description : "Prescaler setting of the eQEP capture timer clk.",
                default     : eqep_options.DL_EQEP_CAP_CLK_PRESCALE[0].name,
                options     : eqep_options.DL_EQEP_CAP_CLK_PRESCALE
            },
            {
                name: "qcTimeFreq",
                displayName : "QC Timer Frequency",
                default : "",
                getValue    : (inst) => {
                    let div = Number(inst.capPrescale.replace("DL_EQEP_CAPTURE_CLK_DIV_", ""))
                    return Common.getUnitPrefix(Common.getBUSCLKFreq("EQEP") / div).str + "Hz"
                }
            },
            {
                name        : "evntPrescale",
                displayName : "Unit Position Event Prescaler",
                description : "Prescaler setting of the unit position event.",
                default     : eqep_options.DL_EQEP_UPEVNT_PRESCALE[0].name,
                options     : eqep_options.DL_EQEP_UPEVNT_PRESCALE
            },
            // enableUnitTimer / disableUnitTimer
            {
                name        : "enableUnitTimer",
                displayName : "Enable Unit Timer",
                description : 'Enables the eQEP module unit timer.',
                default     : false
            },
            {
                name        : "unitTimerPeriod",
                displayName : "Unit Timer Period",
                description : "Period value at which a unit time-out interrupt is set.",
                default     : 0,
                range       : [0, 0xFFFFFFFF]
            },
            {
                name        : "unitTimerValNS",
                displayName : "Unit Timer Period[Nanosec]",
                description : "Value of Unit Timer in nanoseconds.",
                default     : "",
                getValue    : (inst) =>
                {
                    return (Common.getUnitPrefix(inst.unitTimerPeriod / Common.getBUSCLKFreq("EQEP")).str + "s")
                },
            },
        ]
    },
    {
        name            : "GROUP_WATCHDOG",
        displayName     : "Watchdog Timer (QWDOG)",
        description     : "",
        longDescription : "The watchdog timer is clocked from MCLK/64",
        config          : [
            // enableWatchDog / disableWatchdog
            {
                name        : "enableWatchdog",
                displayName : "Enable EQEP Watchdog",
                description : "Enables the eQEP module watchdog timer.",
                default     : false
            },
            {
                name        : "watchdogTimerPeriod",
                displayName : "EQEP Watchdog Timer Period [Cycles]",
                description : "Watchdog period value at which a time-out will occur if no quadrature-clock event is detected.",
                default     : 0,
                range       : [0, 0xFFFF]

            },
            {
                name        : "watchdogTimerPeriodTime",
                displayName : "EQEP Watchdog Timer Period",
                description : "EQEP Watchdog Timer Period.",
                default     : "",
                getValue    : (inst) =>
                {
                    return Common.getUnitPrefix((64 * inst.watchdogTimerPeriod) / Common.getBUSCLKFreq("EQEP")).str + "s";
                },
            },
            // setWatchdogTimerValue
            {
                name        : "watchdogTimerValue",
                displayName : "EQEP Watchdog Timer Initial Value",
                description : "Sets the eQEP module watchdog timer value.",
                default     : 0,
                range       : [0, 0xFFFF]
            },
        ]
    },
    {
        name        : "GROUP_Interrupt",
        displayName : "Interrupt Configuration",
        config      : [
            {
                name        : "intFlags",
                displayName : "Interrupt Sources",
                description : "The interrupt sources to be enabled.",
                default     : [],
                minSelections: 0,
                options     : eqep_options.DL_EQEP_INT.filter(x => !x.name.includes("GLOBAL"))
            },
            {
                name        : "registerInterrupt",
                displayName : "Register Interrupt In The Core",
                default     : false
            }
        ]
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
                displayName : "EQEP Interrupt",
                group       : "GROUP_Interrupt",
                collapsed   : false,
                requiredArgs : {
                    $name     : inst.$name + "_INT",
                    intSource : inst.eqepBase + "_INT"
                }
            }
        )
    }
    return components
}

function onValidate(inst, validation)
{
    // Check for duplicate EQEP instances
    var usedInsts = inst.$module.$instances.map(x=>x.eqepBase);
    if(Common.findDuplicates(usedInsts).duplicates.includes(inst.eqepBase)) {
        validation.logError(
            "This instance is already in use!", inst, "eqepBase");
    }
}

function updateDotDataBase(mod, dataBase) {
    for(let inst of mod.$instances) {
        let eqepName = inst.eqepBase
        let eqepASrc = inst.qepASrc.replace("DL_EQEP_SOURCE_","")
        let eqepBSrc = inst.qepBSrc.replace("DL_EQEP_SOURCE_","")
        let eqepISrc = inst.qepIndexSrc.replace("DL_EQEP_SOURCE_","")
        let eqepSSrc = ""
        let intName  = eqepName + "_INT"
        let intSources = inst.intFlags.map(x => x.replace("DL_EQEP_INT_",""))

        if(eqepASrc == "INPUTXBAR") {
            if(eqepName == "EQEP0") eqepASrc = "INPUTXBAR17"
            if(eqepName == "EQEP1") eqepASrc = "INPUTXBAR21"
            if(eqepName == "EQEP2") eqepASrc = "INPUTXBAR25"
        }
        if(eqepBSrc == "INPUTXBAR") {
            if(eqepName == "EQEP0") eqepBSrc = "INPUTXBAR18"
            if(eqepName == "EQEP1") eqepBSrc = "INPUTXBAR22"
            if(eqepName == "EQEP2") eqepBSrc = "INPUTXBAR26"
        }
        if(eqepISrc == "INPUTXBAR") {
            if(eqepName == "EQEP0") eqepISrc = "INPUTXBAR19"
            if(eqepName == "EQEP1") eqepISrc = "INPUTXBAR23"
            if(eqepName == "EQEP2") eqepISrc = "INPUTXBAR27"
        }
        if(eqepName == "EQEP0") eqepSSrc = "INPUTXBAR20"
        if(eqepName == "EQEP1") eqepSSrc = "INPUTXBAR24"
        if(eqepName == "EQEP2") eqepSSrc = "INPUTXBAR28"

        dataBase.addSignal(eqepName + "_A")
        dataBase.addSignal(eqepName + "_B")
        dataBase.addSignal(eqepName + "_I")
        dataBase.addSignal(eqepName + "_S")
        dataBase.addConnection(eqepASrc, eqepName + "_A", inst.inputPolarity.includes("invertQEPA") ? "Invert" : "")
        dataBase.addConnection(eqepBSrc, eqepName + "_B", inst.inputPolarity.includes("invertQEPB") ? "Invert" : "")
        dataBase.addConnection(eqepISrc, eqepName + "_I", inst.inputPolarity.includes("invertIndex") ? "Invert" : "")
        dataBase.addConnection(eqepSSrc, eqepName + "_S", inst.inputPolarity.includes("invertStrobe") ? "Invert" : "")

        if(intSources.length > 0) {
            dataBase.addInterrupt(intName, intSources.join("|"))
        }
    }
}

let longDescription = `The Enhanced Quadrature Encoder Pulse (eQEP) module is used for direct interface with a linear or rotary
incremental encoder to get position, direction, and speed information from a rotating machine for use in a
high-performance motion and position-control system`

var eqepModule = {
    displayName: "EQEP",
    description: "EQEP",
    defaultInstanceName: "APP_EQEP_",
    longDescription: longDescription,

    maxInstances: eqepBases[device].length,
    config: config,
    validate:  onValidate,
    moduleInstances: moduleInstances,
    templates: {
        configc: "/drivers/eqep/"+soc.getDriverVer("ecap")+"/dl_eqep_config.c.xdt",
        configh: "/drivers/eqep/"+soc.getDriverVer("ecap")+"/dl_eqep_config.h.xdt",
        Call: true,
        Reset: true,
        Power: true,
        Pinmux: true,
        Function: true,
    },
    modules: Common.autoForceModules(["config", "sysctl"]),
    updateDotDataBase
};


exports = eqepModule;
