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
 *  ======== Timer.js ========
 */

"use strict";

let common = system.getScript("/common");
let soc = system.getScript(`/soc/${common.getSocName()}/drivers`);
let timerConfigOptions = system.getScript("/driverlib/device_driverlib_peripherals/"+common.getSocName()+"/dl_timer.js");

let {
  clockConfig,
  interruptConfig,
  genEventConfig,
  isHighResolutionCapable,
  getScaledPeriod,
  getTimerClockFreq,
  getTimerCountBitRes
} = system.getScript("timerCommon.js");

const EmptyTimerProfile = {
    timerClkDiv: "DL_TIMER_CLOCK_DIVIDE_1",
    timerClkPrescale: 1,
    timerPeriod: 0,
    timerStartTimer: false,
    interrupts: [],
    genEvent0: [],
    genEvent1: [],
};

const TimerProfiles = [
    {
        name                : "count_rising_edges",
        timerClkPrescale    : 1,
        // Period = 9
        timerPeriod         : 10,
        edgeDetection       : "DL_TIMER_COMPARE_EDGE_DETECTION_MODE_RISING",
        ccIndex             : 0,
        inputInvMode        : false,
        timerStartTimer     : false,
        interrupts          : ["DL_TIMER_INTERRUPT_CC0_DN_EVENT"],
    },
];

let ccIndexOptions = [
    { name: 0, displayName: "Compare Channel 0" },
    { name: 1, displayName: "Compare Channel 1" },
];

let config = [
    common.addNameConfig("/drivers/timer", "TIMER_"),
    /* Show selected peripheral below instance name */
    {
        name: "selectedInstance",
        displayName: "Selected Peripheral",
        default: "",
        longDescription: `Refer to the PinMux section for peripheral selection. Chosen instance name is not indicative of active peripheral.`,
        getValue: (inst) => {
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
        name: "GROUP_QUICK_PROFILE",
        displayName: "Quick Profiles",
        description: "",
        collapsed: false,
        config: [
            {
                name: "profile",
                displayName: "Timer Profiles",
                description: "Pre-defined profiles for typical TIMER configurations",
                longDescription: `
The TIMER module is a set of general purpose timers
that can be used to generate events or PWM output signals at specific time
intervals. The module allows the use of TIMG4 and TIMG12 instances. A
specific instance can be selected in the PinMux Section, or one can be solved
for based on the given capabilities
* **TIMG4**:
    * 16-bit counter with 8-bit prescaler
* **TIMG12**:
    * 32-bit counter without a prescaler

The Quick Profile Options are:
* **Count 10 Rising Edges**:
    * Configures timer in edge count mode to detect 10 rising edges
    * Using BUSCLK/1/1
    * Number of edges to detect set to 10
    * Edge detection mode set to rising
    * Input channel set to compare channel 0
    * Channel 0 compare down event interrupt enabled
* **Custom**:
    * Allows custom configuration
`,
                default: "CUSTOM",
                options: [
                    { name: "CUSTOM", displayName: "Custom" },
                    { name: "count_rising_edges", displayName: "Count 10 rising edges"}
                ],
                onChange: onChangeTimerProfile
            }
        ]
    },
    {
        name: "GROUP_BASIC",
        displayName: "Basic Configuration",
        description: "",
        longDescription: "",
        collapsed: false,
        config: [
            {
                name: "GROUP_CLOCK",
                displayName: "Clock Configuration",
                description: "",
                longDescription: "Configures Timer clock source, divider and prescaler",
                collapsed: false,
                config: clockConfig
            },
            {
                name        : "timerPeriod",
                displayName : 'Number of Edges to Detect',
                description : 'Number of Edges to Detect',
                longDescription: ``,
                hidden      : false,
                default     : 0,
                onChange    : onChangeSetCustomProfile
            },
            {
                name        : "timerStartTimer",
                displayName : 'Start Timer',
                description : 'Start Timer',
                longDescription: `When selected, the timer starts detecting
                edges after timer is initialized. Otherwise, the timer will start
                detecting edges after the application calls DL_TimerX_startCounter.`,
                hidden      : false,
                default     : false,
                onChange    : onChangeSetCustomProfile
            },
            {
                name: "GROUP_COMPARE_CONFIG",
                displayName: "Compare Configuration",
                description: "",
                longDescription: "",
                collapsed: false,
                config: [
                    {
                        name        : "inputFilter",
                        displayName : "Enable Input Glitch Filtering",
                        description : `Allows Consecutive period or Voting input glitch filter`,
                        longDescription : `\n
Allows user to enable input glitch filter options:\n
* **Consecutive period count:** The input must be at a specific logic level for
the period defined by \"Filter Period\" before it is passed to the filter output.\n
* **Voting:** The filter ignores one clock of opposite logic over the selected
\"Filter Period\".`,
                        hidden      : false,
                        default     : false,
                        onChange    : (inst,ui) => {
                            ui.filteringMode.hidden = (!inst.inputFilter);
                            ui.filterPeriod.hidden = (!inst.inputFilter);
                            onChangeSetCustomProfile(inst,ui);
                        },
                    },
                    {
                        name: "GROUP_INPUT_FILTER",
                        displayName: "Input Filter Configuration",
                        description: "",
                        longDescription: "",
                        collapsed: false,
                        config: [
                            // cpv - DL_TIMER_CC_INPUT_FILT_CPV
                            {
                                name        : "filteringMode",
                                displayName : "Filtering Mode",
                                description : '',
                                hidden      : true,
                                default     : "DL_TIMER_CC_INPUT_FILT_CPV_CONSEC_PER",
                                options     : timerConfigOptions.DL_TIMER_CC_INPUT_FILT_CPV,
                                onChange    : onChangeSetCustomProfile,
                            },
                            // fp - DL_TIMER_CC_INPUT_FILT_FP
                            {
                                name        : "filterPeriod",
                                displayName : "Filter Period",
                                description : '',
                                hidden      : true,
                                default     : "DL_TIMER_CC_INPUT_FILT_FP_PER_3",
                                options     : timerConfigOptions.DL_TIMER_CC_INPUT_FILT_FP,
                                onChange    : onChangeSetCustomProfile,
                            },
                        ]
                    },
                    // DL_TIMER_COMPARE_MODE compareMode
                    {
                        name        : "compareMode",
                        displayName : "Compare Mode",
                        description : 'Selects compare mode.',
                        hidden      : false,
                        default     : "DL_TIMER_COMPARE_MODE_EDGE_COUNT",
                        options     : timerConfigOptions.DL_TIMER_COMPARE_MODE,
                    },
                    // DL_TIMER_EDGE_DETECTION_MODE edgeCaptMode
                    {
                        name        : "edgeDetection",
                        displayName : "Edge Detection Mode",
                        description : 'Edge detection modes supported in compare mode.',
                        hidden      : false,
                        default     : "DL_TIMER_COMPARE_EDGE_DETECTION_MODE_RISING",
                        options     : timerConfigOptions.DL_TIMER_COMPARE_EDGE_DETECTION_MODE,
                        onChange    : onChangeSetCustomProfile,
                    },
                    // DL_TIMER_INPUT_CHAN inputChan
                    {
                        name        : "ccIndex",
                        displayName : "Input Channel",
                        description : 'Selects timer input channel used for compare mode',
                        hidden      : false,
                        default     : 0,
                        options     : ccIndexOptions,
                        onChange    : onChangeSetCustomProfile,
                    },
                    // DL_TIMER_CC_INPUT_INV inputInvMode
                    {
                        name        : "inputInvMode",
                        displayName : "Invert Input",
                        description : 'Specifies if timer input should be inverted',
                        hidden      : false,
                        default     : false,
                        onChange    : onChangeSetCustomProfile,
                    },
                ]
            },
        ]
    },
    interruptConfig,
    genEventConfig
]

/* Add Pinmux Peripheral Configuration group */
config = config.concat(common.getGPIOGroupConfig());

/************************* Profile functions *******************************/
function onChangeTimerProfile(inst, ui) {
    if(inst.profile !== "CUSTOM") {
        // matches name shorthand
        let selectedProfile = _.filter(TimerProfiles, ['name', inst.profile]);
        if(selectedProfile.length === 1){
            // assigns the empty profile with the selected profile on top
            Object.assign(inst, EmptyTimerProfile,
                _.pickBy(selectedProfile[0], (_,key) => key !== 'name'));

        } else {
            throw `profileError`;
        }
    }
}

/************************* Basic onChange functions *******************************/
function onChangeSetCustomProfile(inst, ui) {
    inst.profile = "CUSTOM";
}

/************************* Interrupt onChange functions *******************************/
function onChangeInterrupts(inst,ui)
{
    onChangeSetCustomProfile(inst, ui);
}


function moduleInstances(inst)
{
    let pinmuxPeripheralIntName = "#_INT"
    if(common.getSocName() == "am13e232x") {
        pinmuxPeripheralIntName = "#_0_INT"
    }

    let components = [];
    let timerConfig = [false, false];

    if(inst.registerInterrupt) {
        components.push(
            {
                moduleName  : "drivers/interrupt",
                name        : "timerCompareInt",
                displayName : "Timer Compare Interrupt",
                collapsed   : false,
                group       : "GROUP_INTERRUPTS",
                requiredArgs : {
                    $name                   : inst.$name + "_INT",
                    pinmuxPeripheral        : true,
                    pinmuxPeripheralIntName : pinmuxPeripheralIntName
                },
            }
        )
    }

    timerConfig[inst.ccIndex] = true;

    /* CCP0 */
    common.pushGPIOConfigInstAlt(inst, components,   timerConfig[0],    "ccp0Pin",
    "C0", "Capture/Compare Pin 0",
    "INPUT");
    /* CCP1 */
    common.pushGPIOConfigInstAlt(inst, components,   timerConfig[1],    "ccp1Pin",
    "C1", "Capture/Compare Pin 1",
    "INPUT");

    return components;
}

/*
 *  ======== validate ========
 *  Validate this inst's configuration
 *
 *  param inst       - module instance to be validated
 *  param validation - object to hold detected validation issues
 */
function validate(inst, validation)
{
    if(inst.timerClockFreq == 0)
    {
        let str = "Clock Source not properly initialized in SYSCTL";
        validation.logError(str, inst, "timerClockFreq");
    }

    // Validate number of edges
    if(inst.timerPeriod > (Math.pow(2,getTimerCountBitRes(inst)))){
        validation.logError("Valid number of edge is between [0,"+(Math.pow(2,getTimerCountBitRes(inst)) - 1).toString()+"]", inst,"timerPeriod")
    }
}

/*  ======== pinmuxRequirements ========
 *  Returns peripheral pin requirements of the specified instance
 *
 *  param inst    - a fully configured PWM instance
 *
 *  returns req[] - an array of pin requirements needed by inst
 */
function pinmuxRequirements(inst)
{
    let allResources = [
        {
            name: "ccp0Pin",
            displayName: "Capture/Compare Pin 0",
            interfaceNames: ["CCP0"],
        },
        {
            name: "ccp1Pin",
            displayName: "Capture/Compare Pin 1",
            interfaceNames: ["CCP1"],
        }
    ];

    let timer = {
        name: "peripheral",
        displayName: "Compare Timer Peripheral",
        interfaceName: "TIMER",
        resources: [],
        signalTypes: {
            ccp0Pin: ["CCP0"],
            ccp1Pin: ["CCP1"],
        },
    };

    timer.resources.push(allResources[inst.ccIndex]);

    return ([timer]);
}

function updateDotDataBase(mod, dataBase) {
    for(let inst of mod.$instances) {
        let timerName   = inst.peripheral.$solution.peripheralName
        let syscfgName  = inst.$name
        let counterName = timerName + "_CTR"
        let timerMode   = "UP"
        let period      = inst.timerPeriod

        // Counter block, INT and GEN_EVENT blocks
        dataBase.addSignal(counterName, timerMode + " Counter,\nPeriod = " + period)
        if(inst.interrupts.length > 0) {
            let intName   = timerName + "_INT"
            let intEvents = inst.interrupts.map(x => x.replace("DL_TIMER_INTERRUPT_","").replace("_EVENT","")).join(' | ')

            dataBase.addInterrupt(intName)
            dataBase.addConnection(counterName, intName, intEvents)
        }
        if(inst.genEvent0.length > 0) {
            let intName = timerName + "_GEN_EVENT0"
            let intEvents = inst.genEvent0.map(x => x.replace("DL_TIMER_EVENT_","").replace("_EVENT","")).join(' | ')

            dataBase.addSignal(intName)
            dataBase.addConnection(counterName, intName, intEvents)
        }
        if(inst.genEvent1.length > 0) {
            let intName = timerName + "_GEN_EVENT1"
            let intEvents = inst.genEvent1.map(x => x.replace("DL_TIMER_EVENT_","").replace("_EVENT","")).join(' | ')

            dataBase.addSignal(intName)
            dataBase.addConnection(counterName, intName, intEvents)
        }

        // CC blocks
        let ccIndex  = inst.ccIndex
        let ccName   = timerName + "_CC" + ccIndex
        let invert   = inst.InputInvMode
        let gpioName = inst.peripheral["ccp" + ccIndex + "Pin"].$solution.devicePinName
        let edge     = inst.edgeDetection.replace("DL_TIMER_COMPARE_EDGE_DETECTION_MODE_", "").toLowerCase()

        dataBase.addGPIO(gpioName)
        dataBase.addConnection(gpioName, counterName, "Advance on " + edge)
    }
}
/*
 *  ===================== Timer Compare MODULE ===========================
 *  Define the Timer Compare properties and methods
 */
let timer_compare_module = {
    displayName: "TIMER-COMPARE",
    description: "Timer Compare Module",
    //TBD: Add long description with image
    defaultInstanceName: "APP_TIMER_COMPARE_",
    config: config,

    pinmuxRequirements: pinmuxRequirements,

    validate: validate,

    modules: common.autoForceModules(["config", "sysctl"]),

    /* override device-specific templates */
    templates: {
        configc: "/drivers/timer/"+soc.getDriverVer("timer")+"/dl_timer_compare_config.c.xdt",
        configh: "/drivers/timer/"+soc.getDriverVer("timer")+"/dl_timer_compare_config.h.xdt",
        Call: true,
        Reset: true,
        Power: true,
        Pinmux: true,
        Function: true,
    },

    moduleInstances,
    updateDotDataBase
};

exports = timer_compare_module;