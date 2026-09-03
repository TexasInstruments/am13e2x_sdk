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


/* This is a frequency changed exception dependent on if the
   frequency is changed when deadband is enabled, changing rise and fall delays */
let gClkFrequencyChanged = false;
let gClkFrequencyRevert = 0x0; /* Gives persistence to rise and fall if necessary*/
let gDeadBandRiseDelayChanged = false;
let gDeadBandFallDelayChanged = false

let profileOptions = [
    { name: "basic_single_channel_center_align", displayName: "Basic Single Channel Center Align using BUSCLK" },
    { name: "basic_dual_channel_edge_align", displayName: "Basic Two-Channel Edge Align using BUSCLK"},
    // { name: "deadband_insertion_center_aligned", displayName: "Dead Band Insertion Center Aligned"},
    { name: "CUSTOM", displayName: "Custom" }
];

/* PROFILES */
const EmptyPWMProfile = {
    // clockSource: "BUSCLK", TODO: Revert after adding this config
    clockDivider: "DL_TIMER_CLOCK_DIVIDE_1",
    clockPrescale: 1,
    timerCount: 1000,
    pwmMode: "EDGE_ALIGN",
    ccIndex: [0,1],
    timerStartTimer: false,
    interrupts: [],
    genEvent0: [],
    genEvent1: [],
    dutyArgs: "[0,0]"
};

const PWMProfiles = [
    {
        name: "basic_single_channel_center_align",
        clockPrescale: 256,
        timerCount: 100,
        pwmMode: "CENTER_ALIGN",
        ccIndex: [0],
        dutyArgs: "[50,0]"
    },
    // TODO : Add LFCLK config once clock Source config is added
    {
        name: "basic_dual_channel_edge_align",
        // clockSource: "LFCLK",
        clockPrescale: 1,
        timerCount: 32,
        ccIndex: [0,1],
        dutyArgs: "[25,75]"
    },
    // TODO : As per MSP TRM, deadband is not supported in TIMG4
    // {
    //     name: "deadband_insertion_center_aligned",
    //     clockPrescale: 256,
    //     pwmMode: "CENTER_ALIGN",
    //     ccIndex: [0],
    //     ccIndexCmpl: [0],
    //     dutyArgs: "[50,0]",
    //     deadBandEn: true,
    //     dbRiseDelayTimerCount: 15
    // },
];

let ccIndexOptions = [
    { name: 0, displayName: "PWM Channel 0" },
    { name: 1, displayName: "PWM Channel 1" },
];

let config = [
    common.addNameConfig("TIMER", "dl"),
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
        name: "QUICK_PROFILE_GROUP",
        displayName: "Quick Profiles",
        collapsed: false,
        config: [
            {
                name: "profile",
                displayName: "PWM Profiles",
                description: "Pre-defined profiles for typical PWM configurations",
                longDescription: `
The TIMER module is a set of general purpose timers
that can be configured to generate output waveforms.
The module allows the use of TIMG4 and TIMG12 instances. A specific
instance can be selected in the PinMux Section, or one can be solved for based
on the given capabilities
* **TIMG4**:
* 16-bit counter with 8-bit prescaler
* **TIMG12**:
* 32-bit counter without a prescaler

The Quick Profile Options are:
* **Basic Single Channel Center Align using BUSCLK**:
* Outputs a 1.25kHz center aligned PWM at a 50% duty cycle
* **Basic Dual Channel Edge Aligned using LFCLK**:
* Outputs a pair of 1kHz edge aligned PWM signal at 25% and 75% duty cycle
* **Dead Band Insertion Center Aligned**:
* Configures TIMA in PWM center align mode and outputs 2 PWM signals at 50% duty cycles
* Signals on C0 and C1 are complementary signals with deadband insertion
* **Only available on TIMA (MSPM0Gxx-only)**
* Dead band insertion mode 0
* Rise delay timer counts: 15
* **Custom**:
* Allows custom configuration
`,
                default: "CUSTOM",
                options: profileOptions,
                onChange: onChangePWMProfile
            }
        ]
    },
    {
        name: "basicConfig",
        displayName: "Basic Configuration",
        longDescription: "Configure the timer and the PWM channels that will be used",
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
                name: "timerCount",
                displayName: "PWM Period Count",
                description: "Value loaded into timer during a load event",
                longDescription: `This is the value put into the timer on a load event.
                It will require this many ticks + 1 for the device to complete a counting cycle.
                The PWM compare value, used for duty cycle, must be smaller than this period.
                This value will be loaded and counted down from in the event of the edge-align mode, or
                will be counted up to and then down from in the center-align mode`,
                isInteger: true,
                default: 1000,
                range: [1, 4294967295],
                onChange: onChangeResetProfile
            },
            {
                name: "timer_Freq",
                displayName: "Calculated PWM Frequency (Hz)",
                description: "The frequency at which the clock will complete a counting cycle",
                longDescription: `This is the frequency at which the clock will complete one counting iteration.
                \n Edge-Align Mode: This frequency is for the timer to count down from the loaded value.
                It is equal to the Timer Clock Frequency divided by the count.
                \n Center-Align: This is the frequency that it takes for the timer to count up to the load value and back down.
                It is equal to the Clock Frequency divided by the count.`,
                default: 0,
                getValue: (inst) => {
                    /* Note: for center align the frequency is divided by 2 as part of the initPWM function */
                    return inst.timerClk_Freq / (inst.timerCount);
                }
            },
            {
                name        : "timerStartTimer",
                displayName : 'Start Timer',
                description : 'Start Timer',
                longDescription: `When selected, the timer starts counting
                after the Timer is initialized. Otherwise the timer will start
                counting after the application calls DL_TimerX_startCounter.`,
                hidden      : false,
                default     : false,
                onChange    : onChangeResetProfile
            },
            {
                name: "GROUP_PWM_CONFIG",
                displayName: "PWM Configuration",
                description: "",
                longDescription: "",
                collapsed: false,
                config: [
                    {
                        name: "pwmMode",
                        displayName: "PWM Mode",
                        description: "Specifies the PWM alignment",
                        longDescription: `Specifies how the PWM form is aligned with the timer.
                        \nEdge-aligned Down Counting: The Timer is configured as count down. On each load, the output signal is set high.
                        Once the compare value is met (which will specify the duty cycle), the corresponding output signal is set low.
                        Therefore, each pwm channel will have the same rise time and different fall times.
                        \nEdge-aligned Up Counting: The Timer is configured as count up. On each zero, the output signal is set high.
                        Once the compare value is met (which will specify the duty cycle), the corresponding output signal is set high.
                        Therefore, each pwm channel will have the same rise time and different fall times.
                        \nCenter-Aligned: The Timer is configured as count up/down. When ascending past the compare value, the
                        ouput will be set to high. When descending past the same compare value, the output will be set to low. Thus,
                        the center of each pwm channel will be when the timer's LOAD value is in the counter.`,
                        default: "EDGE_ALIGN",
                        options: [
                            { name: "EDGE_ALIGN", displayName: "Edge-aligned Down Counting" },
                            { name: "EDGE_ALIGN_UP", displayName: "Edge-aligned Up Counting" },
                            { name: "CENTER_ALIGN", displayName: "Center-aligned" },
                        ],
                        onChange: (inst, ui) => {
                            updateGUI_PWMMode(inst, ui);
                            onChangeResetProfile(inst, ui);
                        }
                    },
                    {
                        name: "ccIndex",
                        displayName: "PWM Channel(s)",
                        description: "Specifies which Channels are Active",
                        longDescription: `Determine which PWM output channels are in use.
                        For certain advanced functionality such as dead band, complementary
                        channels such as 0 and 1 must both be active
                        \n **NOTE:** Channels 2 and 3 are only available on TIMA0`,
                        default: [0,1],
                        minSelections: 0,
                        options: ccIndexOptions,
                        onChange: onChangeCCIndex
                    }
                ],
            },
        ]
    },

    {
        name: "advancedConfig",
        displayName: "Advanced Configuration",
        collapsed: true,
        config: [
            {
                name            : "enableShadowLoad",
                displayName     : "Enable Shadow Load",
                description     : "Enables Shadow Load",
                longDescription : `Enables shadow load feature. Only supported in TIMG4 instance.
                \n When enabled updates to the timer's LOAD register are synchronized with the timer's ZERO event`,
                default         : false,
                onChange        : onChangeEnableShadowLoad
            },
        ],
    },
    interruptConfig,
    genEventConfig,
    {
        /* used by onChangePWMProfile to pass a value to CCValue */
        name: "dutyArgs",
        hidden: true,
        default: "[0,0]",
    }
]

/* Add Pinmux Peripheral Configuration group */
config = config.concat(common.getGPIOGroupConfig());

/************************* Profile functions *******************************/
function onChangePWMProfile(inst, ui){
    if(inst.profile !== "CUSTOM") {

        inst.ccIndex = []; // force to re-run moduleInstances and pass args
        let selectedProfile = _.filter(PWMProfiles, ['name', inst.profile])[0];
        if(selectedProfile === undefined) throw 'bad profiles';
        Object.assign(inst, EmptyPWMProfile,
            _.pickBy(selectedProfile, (_,key) => key !== 'name'));

        // reset global validation variables
        gClkFrequencyChanged = false;
        gClkFrequencyRevert = 0x0; /* Gives persistence to rise and fall if necessary*/
        gDeadBandRiseDelayChanged = false;
        gDeadBandFallDelayChanged = false;

        updateGUI_Profile(inst, ui);
    }
}

function updateGUI_Profile(inst, ui) {
    updateGUI_PWMMode(inst, ui);
}

function updateGUI_PWMMode(inst, ui){

}

/************************* Basic onChange functions *******************************/
function onChangeCLK(inst, ui) {
    gClkFrequencyChanged = true; // useful for validation
    onChangeResetProfile(inst, ui);
}

function onChangeResetProfile(inst, ui) {
    inst.profile = "CUSTOM";
}

function onChangeCCIndex(inst,ui){
    onChangeResetProfile(inst, ui);
    updateGUI_SecondCompare(inst, ui);
}

function updateGUI_SecondCompare(inst, ui){
    for(let pwmChannel of ccIndexOptions){
        let channelEnabled = inst.ccIndex.includes(pwmChannel.name);
        let upCountingEn = (inst["secondCompDirectionCH"+pwmChannel.name.toString()]).includes("UP");
        let downCountingEn = (inst["secondCompDirectionCH"+pwmChannel.name.toString()]).includes("DOWN");

        ui["secondCompDirectionCH"+pwmChannel.name.toString()].hidden = !channelEnabled || !inst.secondCompEn;
        ui["secondCompUpSourceCH"+pwmChannel.name.toString()].hidden =  !channelEnabled || !upCountingEn || !inst.secondCompEn;
        ui["secondCompUpActionCH"+pwmChannel.name.toString()].hidden =  !channelEnabled || !upCountingEn || !inst.secondCompEn;
        ui["secondCompDownSourceCH"+pwmChannel.name.toString()].hidden =   !channelEnabled || !downCountingEn || !inst.secondCompEn;
        ui["secondCompDownActionCH"+pwmChannel.name.toString()].hidden =   !channelEnabled || !downCountingEn || !inst.secondCompEn;
    }
};
/************************* Advanced onChange functions *******************************/
function onChangeEnableShadowLoad(inst,ui)
{
    onChangeResetProfile(inst, ui);
}

/************************* Interrupt onChange functions *******************************/

/************************* General functions **********************************/
function getTimerClockSourceFreq(inst) {

    let timerClockFreq = common.getBUSCLKFreq("TIMER");

    timerClockFreq = timerClockFreq / inst.clockDivider.slice(-1);

    return timerClockFreq;
}

function moduleInstances(inst)
{
    let modInstances = [];
    let firstCollapse = false;
    // gets all numbers out of the string array
    let dutyVals = inst.dutyArgs.match(/[\d.]+/g);

    for(let i in inst.ccIndex){
        let cc = inst.ccIndex[i];
        let str = "PWM_CHANNEL_"+ cc;
        let displayStr = "PWM Channel "+ cc;
        let desc = "Channel Specific Configurables for PWM Channel "+cc;
        let longDescription = `Calculates the configurables for PWM Channel ` + cc + ` and the actual duty cycle on the device. Only Counter Compare value
            or Desired Duty Cycle will need to be entered. Actual Duty Cycle is based off of the counter compare value.`;
        let mod = {
            name: str,
            displayName: displayStr,
            description: desc,
            longDescription: longDescription,
            group: "GROUP_PWM_CONFIG",
            collapsed: firstCollapse,
            moduleName: "/drivers/timer/"+soc.getDriverVer("timer")+"/timerPwmCC",
            hidden: false,
            args: {
                passedCount: inst.timerCount,
                passedPwmMode: inst.pwmMode
            }
        };

        if(dutyVals !== null && !_.isUndefined(dutyVals[cc])) {
            // this signifies a new profile with a duty argument. Reset the
            // channel to the default state here
            let ccValue = 0;
            let dutyCycle = parseFloat(dutyVals[cc]);

            mod.args.initVal = "LOW";
            mod.args.dutyCycle = dutyCycle;
            mod.args.invert = false;
            mod.args.shadowUpdateMode = "IMMEDIATE";
        }

        modInstances.push(mod);

        firstCollapse = true; // subsequent modules are not collapsed
    }

    /*
     * Gets a Peripheral GPIO Configuration submodule
     */
    // ccp0, ccp1
    let pwmConfig = [false, false];
    for (let cc of inst.ccIndex) {
        pwmConfig[cc] = true;
    }

    /* CCP0 */
    common.pushGPIOConfigInstAlt(inst, modInstances,   pwmConfig[0],    "ccp0Pin",
    "C0", "Capture/Compare Pin 0",
    "OUTPUT");
    /* CCP1 */
    common.pushGPIOConfigInstAlt(inst, modInstances,   pwmConfig[1],    "ccp1Pin",
    "C1", "Capture/Compare Pin 1",
    "OUTPUT");

    if(inst.registerInterrupt) {
        modInstances.push(
            {
                moduleName  : "drivers/interrupt",
                name        : "timerPwmInt",
                displayName : "Timer PWM Interrupt",
                collapsed   : false,
                group       : "GROUP_INTERRUPTS",
                requiredArgs : {
                    $name                   : inst.$name + "_INT",
                    pinmuxPeripheral        : true,
                    pinmuxPeripheralIntName : "#_INT"
                },
            }
        )
    }
    return modInstances
}

/*
 *  ======== validate ========
 *  Validate this inst's configuration
 *
 *  param inst       - PWM instance to be validated
 *  param validation - object to hold detected validation issues
 */
function validate(inst, validation)
{
    /* Validate the timer count based on the presence of TIMG12 */
    if(inst.peripheral === undefined){
        throw 'peripheral undefined';
    }
    let assignment = inst.peripheral.$assign;
    let chanEnabled = [false, false];
    for (let cc of inst.ccIndex) {
        chanEnabled[cc] = true;
    }

    /* Make sure clocks are initialized properly */
    if(inst.inputClock_Freq == 0)
    {
        let str = "Clock Source " + inst.clockSource + " not properly initialized in SYSCTL";
        validation.logError(str, inst, "clockSource");
    }

    /* Second Capture Compare Validation */
    if(inst.secondCompEn){
        if((inst.ccIndex.length == 0)){
            validation.logError("Cannot configure Second Capture Compare if no PWM Channels are enabled.", inst, ["ccIndex", "secondCompEn"]);
        }
        /* Validate user does not select a disabled PWM Channel for Second Compare */
        for(let pwmChannel in inst.ccIndex){
            if(inst["secondCompDirectionCH"+pwmChannel].includes("UP")){
                if( !inst.ccIndex.includes(inst["secondCompUpSourceCH"+pwmChannel]) && !(Common.isInternalTimerChannel(inst["secondCompUpSourceCH"+pwmChannel]))) {
                    validation.logError(
                        "Selected source must be an enabled PWM Channel or valid Internal Channel",
                        inst, ["secondCompUpSourceCH"+pwmChannel,"ccIndex"]
                    );
                }
            }
            if(inst["secondCompDirectionCH"+pwmChannel].includes("DOWN")){
                if( !inst.ccIndex.includes(inst["secondCompDownSourceCH"+pwmChannel]) && !(Common.isInternalTimerChannel(inst["secondCompDownSourceCH"+pwmChannel]))) {
                    validation.logError(
                        "Selected source must be an enabled PWM Channel or valid Internal Channel",
                        inst, ["secondCompDownSourceCH"+pwmChannel,"ccIndex"]
                    );
                }
            }
        }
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

    for (let cc of inst.ccIndex) {
        timer.resources.push(allResources[cc]);
    }

    return ([timer]);
}

/*
 *  ===================== Timer PWM MODULE ===========================
 *  Define the Timer PWM properties and methods
 */
let timer_pwm_module = {
    displayName: "TIMER-PWM",
    description: "Timer PWM Module",
    //TBD: Add long description with image
    defaultInstanceName: "APP_TIMER_PWM_",
    config: config,

    pinmuxRequirements: pinmuxRequirements,

    validate: validate,

    modules: common.autoForceModules(["config", "sysctl"]),

    /* override device-specific templates */
    templates: {
        configc: "/drivers/timer/"+soc.getDriverVer("timer")+"/dl_timer_pwm_config.c.xdt",
        configh: "/drivers/timer/"+soc.getDriverVer("timer")+"/dl_timer_pwm_config.h.xdt",
        Call: true,
        Reset: true,
        Power: true,
        Pinmux: true,
        Function: true,
    },

    moduleInstances
};

exports = timer_pwm_module;