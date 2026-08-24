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
    timerPeriod: "0 ms",
    timerStartTimer: false,
    interrupts: [],
    genEvent0: [],
    genEvent1: [],
};

const TimerProfiles = [
    {
        name                : "duty_cycle_period",
        timerClkSrc         : "BUSCLK",
        timerClkPrescale    : 1,
        // Period = 2000
        timerPeriod         : "62.52 us",
        captureInputMode    : "single",
        captMode            : "DL_TIMER_CAPTURE_COMBINED_MODE_PULSE_WIDTH_AND_PERIOD",
        ccIndex             : 0,
        captInputInvMode    : false,
        timerStartTimer     : false,
        interrupts          : ["DL_TIMER_INTERRUPT_CC0_DN_EVENT"],
    },
];

let ccIndexOptions = [
    { name: 0, displayName: "Capture Channel 0" },
    { name: 1, displayName: "Capture Channel 1" },
];

let ccIndexOptionsZero = [
    { name: -1, displayName: "None" },
    { name: 0,  displayName: "Capture Channel 0" },
    { name: 1,  displayName: "Capture Channel 1" },
]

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
that can be used to generate capture events and record time signals. Capture
mode can be used for speed computation or time measurements.
The module allows the use of TIMG4 and TIMG12 instances. A specific
instance can be selected in the PinMux Section, or one can be solved for based
on the given capabilities
* **TIMG4**:
    * 16-bit counter with 8-bit prescaler
* **TIMG12**:
    * 32-bit counter without a prescaler

The Quick Profile Options are:
* **Capture Duty Cycle and Period**:
    * Configures timer in combined capture mode to measure a PWM
      signal's period and duty cycle
    * Uses BUSCLK/1/1
    * Timer period 62.52 us
    * Input capture mode set to single
    * Input channel set to capture channel 0
    * Channel 0 compare down event interrupt enabled
* **Custom**:
    * Allows custom configuration
`,
                default: "CUSTOM",
                options: [
                    { name: "CUSTOM", displayName: "Custom" },
                    { name: "duty_cycle_period", displayName: "Capture Duty Cycle and Period"}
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
        ]
    },
    {
        name        : "timerPeriod",
        displayName : 'Desired Timer Period',
        description : 'Desired Timer Period in seconds',
        longDescription: `The desired timer period is an input string that can set the period of the timer.
                            Expected units (s). Valid formats:
* Units with supported prefixes (G, M, k, c, m, u, n):
* 234.56 ms, 150ns
* Units without a prefix:
* 0.0123 s, 1.0 s
* Exponential form with units
* 123.45e-8 s
* No units or prefix (interpreted as seconds):
* 1.234`,
        hidden      : false,
        default     : "0 ms",
        onChange    : onChangeSetCustomProfile
    },
    {
        name        : "timerPeriodActualTicks",
        displayName : 'hidden-actualTimerTicks',
        description : 'hidden-actualTimerTicks',
        hidden      : true,
        default     : 0,
        getValue    : getActualTimerPeriodTicks,
    },
    {
        name        : "timerPeriodActual",
        displayName : 'Actual Timer Period',
        description : 'Actual Timer Period',
        hidden      : false,
        default     : "0 s",
        getValue    : getActualTimerPeriod,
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
        onChange    : onChangeSetCustomProfile
    },
    {
        name: "GROUP_CAPTURE_CONFIG",
        displayName: "Capture Configuration",
        description: "",
        longDescription: "",
        collapsed: false,
        config:
        [
            {
                name        : "captureInputMode",
                displayName : 'Input Capture Mode',
                description : 'Input Capture Mode',
                longDescription: `Selects between Single or Multi Input mode`,
                hidden      : false,
                default     : "single",
                options     : [
                    {name: "single", displayName: "Single"},
                    {name: "multi",  displayName: "Multi"},
                ],
                onChange    : (inst,ui) => {
                    onChangeSetInputMode(inst,ui);
                },

            },
            {
                name: "GROUP_CAPTURE_SINGLE_CONFIG",
                displayName: "Single Capture Configuration",
                description: "",
                longDescription: "",
                collapsed: false,
                config: [
                    // DL_Timer_setCaptureCompareInputFilter / enableCaptureCompareInputFilter
                    {
                        name        : "captFilter",
                        displayName : "Enable Capture Compare Filtering",
                        description : '',
                        hidden      : false,
                        default     : false,
                        onChange    : (inst,ui) => {
                            ui.filteringMode.hidden = (!inst.captFilter);
                            ui.filterPeriod.hidden = (!inst.captFilter);
                            onChangeSetCustomProfile(inst,ui);
                        },
                    },
                    {
                        name: "GROUP_CAPT_FILTER",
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
                    // DL_TIMER_CAPTURE_MODE captureMode
                    {
                        name        : "captMode",
                        displayName : "Capture Mode",
                        description : 'Selects capture mode.',
                        hidden      : false,
                        default     : "DL_TIMER_CAPTURE_MODE_EDGE_TIME",
                        longDescription: `
Up/down counting mode is currently not supported in capture mode.\n
Users can still override the default counting mode by calling
DL_Timer_setCounterMode API after SYSCFG_DL_init in the application to configure
custom capture mode.\n`,
                        options     : timerConfigOptions.DL_TIMER_CAPTURE_MODE.concat(timerConfigOptions.DL_TIMER_CAPTURE_COMBINED_MODE),
                        onChange    : (inst,ui) => {
                            /* Capture Edge Detection Mode selection not available for combined mode */
                            ui.captEdgeDetection.hidden = inst.captMode.includes("COMBINED");
                            onChangeSetCustomProfile(inst,ui);
                        }
                    },
                    // DL_TIMER_EDGE_DETECTION_MODE edgeCaptMode
                    {
                        name        : "captEdgeDetection",
                        displayName : "Capture Edge Detection Mode",
                        description : 'Edge detection modes supported in capture mode.',
                        hidden      : false,
                        default     : "DL_TIMER_CAPTURE_EDGE_DETECTION_MODE_RISING",
                        options     : timerConfigOptions.DL_TIMER_CAPTURE_EDGE_DETECTION_MODE,
                        onChange    : onChangeSetCustomProfile,
                    },
                    // DL_TIMER_INPUT_CHAN inputChan
                    {
                        name        : "ccIndex",
                        displayName : "Input Channel",
                        description : 'Selects input channel used for capture mode',
                        hidden      : false,
                        default: 0,
                        options: ccIndexOptions,
                        onChange    : onChangeSetCustomProfile,
                    },
                    // DL_TIMER_CC_INPUT_INV inputInvMode
                    {
                        name        : "captInputInvMode",
                        displayName : "Invert Input",
                        description : 'Specifies if input should be inverted',
                        hidden      : false,
                        default     : false,
                        onChange    : onChangeSetCustomProfile,
                    },
                ]
            },
            {
                name: "GROUP_CAPTURE_MULTI_CONFIG",
                displayName: "Capture Multi Input Configuration",
                description: "",
                longDescription: "",
                collapsed: false,
                config:
                [
                    // DL_TIMER_INPUT_CHAN inputChan
                    {
                        name        : "ccIndexMulti",
                        displayName : "Input Channel(s)",
                        description : 'Selects input channels used for capture mode',
                        hidden      : true,
                        default: [],
                        minSelections: 0,
                        options: ccIndexOptions,
                        onChange : (inst,ui) => {
                            onChangeSetInputMode(inst,ui);
                        },
                    },
                    {
                        name        : "multi_countMode",
                        displayName : "Counting Mode",
                        description : 'Select between down or up/down mode',
                        longDescription: `
Timer can be configured to run in DOWN, UP/DOWN or UP mode`,
                        hidden      : true,
                        default     : "DL_TIMER_COUNT_MODE_DOWN",
                        options     : timerConfigOptions.DL_TIMER_COUNT_MODE,
                    },
                    {
                        name        : "multi_countRep",
                        displayName : "Repeat Mode",
                        description : 'Timer counter behavior when reaching Zero event',
                        longDescription: `
Timer counter behavior when reaching the following zero event:\n\n
- DISABLED: Does not automatically advance following a zero event.\n
- ENABLED: Continues to advance following a zero event.\n
- ENABLED DEBUG: Continues to advance following a zero event if the debug mode is not
in effect, or following the release of the debug mode.\n`,
                        hidden      : true,
                        default     : "DL_TIMER_REPEAT_MODE_DISABLED",
                        options     : timerConfigOptions.DL_TIMER_REPEAT_MODE,
                    },
                    {
                        name        : "multi_cvae",
                        displayName : "Counter Value After Enabled",
                        description : 'Counter Value Efter Enabled',
                        longDescription: `
Specifies the initialization condition of the counter when timer is started.`,
                        hidden      : true,
                        default     : "DL_TIMER_COUNT_AFTER_EN_LOAD_VAL",
                        options     : timerConfigOptions.DL_TIMER_COUNT_AFTER_EN,
                    },
                    {
                        name: "multi_ch_zero",
                        displayName: "Timer Channel Generating Zero Event",
                        description : 'Timer channel which generates zero event',
                        longDescription: `
when the selected capture channel detects a capture event the timer count will
be set to zero.`,
                        hidden      : true,
                        default     : -1,
                        options: ccIndexOptionsZero,
                    },
                    /* Multi channel configuration */
                    {
                        name: "GROUP_CAPTURE_MULTI_CONFIG",
                        displayName: "Capture channel configuration",
                        description: "",
                        longDescription: "",
                        collapsed: false,
                        config:
                        [
                            {
                                name: "GROUP_MULTI_CHAN_0",
                                displayName: "CHANNEL 0 configuration",
                                collapsed: false,
                                config:
                                [
                                    {
                                        name: "multi_ch0_input_mode",
                                        displayName: "Input Mode",
                                        description : '',
                                        longDescription: ``,
                                        hidden      : true,
                                        default     : "DL_TIMER_CC_IN_SEL_CCPX",
                                        options     : timerConfigOptions.DL_TIMER_CC_IN_SEL
                                    },
                                    {
                                        name        : "multi_ch0_input_filter",
                                        displayName : "Enable Input Filtering",
                                        description : '',
                                        hidden      : true,
                                        default     : false,
                                        onChange    : (inst,ui) => {
                                            ui.multi_ch0_filteringMode.hidden = (!inst.multi_ch0_input_filter);
                                            ui.multi_ch0_filterPeriod.hidden = (!inst.multi_ch0_input_filter);
                                            onChangeSetCustomProfile(inst,ui);
                                        },
                                    },
                                    {
                                        name: "GROUP_MULTI_CH0_CAPT_FILTER",
                                        displayName: "Input Filter Configuration",
                                        description: "",
                                        longDescription: "",
                                        collapsed: false,
                                        config: [
                                            // cpv - DL_TIMER_CC_INPUT_FILT_CPV
                                            {
                                                name        : "multi_ch0_filteringMode",
                                                displayName : "Filtering Mode",
                                                description : '',
                                                hidden      : true,
                                                default     : "DL_TIMER_CC_INPUT_FILT_CPV_CONSEC_PER",
                                                options     : timerConfigOptions.DL_TIMER_CC_INPUT_FILT_CPV,
                                                onChange    : onChangeSetCustomProfile,
                                            },
                                            // fp - DL_TIMER_CC_INPUT_FILT_FP
                                            {
                                                name        : "multi_ch0_filterPeriod",
                                                displayName : "Filter Period",
                                                description : '',
                                                hidden      : true,
                                                default     : "DL_TIMER_CC_INPUT_FILT_FP_PER_3",
                                                options     : timerConfigOptions.DL_TIMER_CC_INPUT_FILT_FP,
                                                onChange    : onChangeSetCustomProfile,
                                            },
                                        ]
                                    },
                                    {
                                        // DL_TIMER_EDGE_DETECTION_MODE edgeCaptMode
                                        name        : "multi_ch0_captEdgeDetection",
                                        displayName : "Capture Edge Detection Mode",
                                        description : 'Edge detection modes supported in capture mode.',
                                        hidden      : true,
                                        default     : "DL_TIMER_CC_CCOND_TRIG_RISE",
                                        options     : timerConfigOptions.DL_TIMER_CC_CCOND,
                                        onChange    : onChangeSetCustomProfile,
                                    },
                                    {
                                        name        : "multi_ch0_InputInvMode",
                                        displayName : "Invert Input",
                                        description : 'Specifies if input should be inverted',
                                        hidden      : true,
                                        default     : false,
                                        onChange    : onChangeSetCustomProfile,
                                    },
                                ]
                            },
                            {
                                name: "GROUP_MULTI_CHAN_1",
                                displayName: "CHANNEL 1 configuration",
                                collapsed: false,
                                config:
                                [
                                    {
                                        name: "multi_ch1_input_mode",
                                        displayName: "Input Mode",
                                        description : '',
                                        longDescription: ``,
                                        hidden      : true,
                                        default     : "DL_TIMER_CC_IN_SEL_CCPX",
                                        options     : timerConfigOptions.DL_TIMER_CC_IN_SEL
                                    },
                                    {
                                        name        : "multi_ch1_input_filter",
                                        displayName : "Enable Input Filtering",
                                        description : '',
                                        hidden      : true,
                                        default     : false,
                                        onChange    : (inst,ui) => {
                                            ui.multi_ch1_filteringMode.hidden = (!inst.multi_ch1_input_filter);
                                            ui.multi_ch1_filterPeriod.hidden = (!inst.multi_ch1_input_filter);
                                            onChangeSetCustomProfile(inst,ui);
                                        },
                                    },
                                    {
                                        name: "GROUP_MULTI_CH1_CAPT_FILTER",
                                        displayName: "Input Filter Configuration",
                                        description: "",
                                        longDescription: "",
                                        collapsed: false,
                                        config: [
                                            // cpv - DL_TIMER_CC_INPUT_FILT_CPV
                                            {
                                                name        : "multi_ch1_filteringMode",
                                                displayName : "Filtering Mode",
                                                description : '',
                                                hidden      : true,
                                                default     : "DL_TIMER_CC_INPUT_FILT_CPV_CONSEC_PER",
                                                options     : timerConfigOptions.DL_TIMER_CC_INPUT_FILT_CPV,
                                                onChange    : onChangeSetCustomProfile,
                                            },
                                            // fp - DL_TIMER_CC_INPUT_FILT_FP
                                            {
                                                name        : "multi_ch1_filterPeriod",
                                                displayName : "Filter Period",
                                                description : '',
                                                hidden      : true,
                                                default     : "DL_TIMER_CC_INPUT_FILT_FP_PER_3",
                                                options     : timerConfigOptions.DL_TIMER_CC_INPUT_FILT_FP,
                                                onChange    : onChangeSetCustomProfile,
                                            },
                                        ]
                                    },
                                    {
                                        // DL_TIMER_EDGE_DETECTION_MODE edgeCaptMode
                                        name        : "multi_ch1_captEdgeDetection",
                                        displayName : "Capture Edge Detection Mode",
                                        description : 'Edge detection modes supported in capture mode.',
                                        hidden      : true,
                                        default     : "DL_TIMER_CC_CCOND_TRIG_RISE",
                                        options     : timerConfigOptions.DL_TIMER_CC_CCOND,
                                        onChange    : onChangeSetCustomProfile,
                                    },
                                    {
                                        name        : "multi_ch1_InputInvMode",
                                        displayName : "Invert Input",
                                        description : 'Specifies if input should be inverted',
                                        hidden      : true,
                                        default     : false,
                                        onChange    : onChangeSetCustomProfile,
                                    },
                                ]
                            },
                            {
                                name: "GROUP_MULTI_CHAN_2",
                                displayName: "CHANNEL 2 configuration",
                                collapsed: false,
                                config:
                                [
                                    {
                                        name: "multi_ch2_input_mode",
                                        displayName: "Input Mode",
                                        description : '',
                                        longDescription: ``,
                                        hidden      : true,
                                        default     : "DL_TIMER_CC_IN_SEL_CCPX",
                                        options     : timerConfigOptions.DL_TIMER_CC_IN_SEL,
                                    },
                                    {
                                        name        : "multi_ch2_input_filter",
                                        displayName : "Enable Input Filtering",
                                        description : '',
                                        hidden      : true,
                                        default     : false,
                                        onChange    : (inst,ui) => {
                                            ui.multi_ch2_filteringMode.hidden = (!inst.multi_ch2_input_filter);
                                            ui.multi_ch2_filterPeriod.hidden = (!inst.multi_ch2_input_filter);
                                            onChangeSetCustomProfile(inst,ui);
                                        },
                                    },
                                    {
                                        name: "GROUP_MULTI_CH2_CAPT_FILTER",
                                        displayName: "Input Filter Configuration",
                                        description: "",
                                        longDescription: "",
                                        collapsed: false,
                                        config: [
                                            // cpv - DL_TIMER_CC_INPUT_FILT_CPV
                                            {
                                                name        : "multi_ch2_filteringMode",
                                                displayName : "Filtering Mode",
                                                description : '',
                                                hidden      : true,
                                                default     : "DL_TIMER_CC_INPUT_FILT_CPV_CONSEC_PER",
                                                options     : timerConfigOptions.DL_TIMER_CC_INPUT_FILT_CPV,
                                                onChange    : onChangeSetCustomProfile,
                                            },
                                            // fp - DL_TIMER_CC_INPUT_FILT_FP
                                            {
                                                name        : "multi_ch2_filterPeriod",
                                                displayName : "Filter Period",
                                                description : '',
                                                hidden      : true,
                                                default     : "DL_TIMER_CC_INPUT_FILT_FP_PER_3",
                                                options     : timerConfigOptions.DL_TIMER_CC_INPUT_FILT_FP,
                                                onChange    : onChangeSetCustomProfile,
                                            },
                                        ]
                                    },
                                    {
                                        // DL_TIMER_EDGE_DETECTION_MODE edgeCaptMode
                                        name        : "multi_ch2_captEdgeDetection",
                                        displayName : "Capture Edge Detection Mode",
                                        description : 'Edge detection modes supported in capture mode.',
                                        hidden      : true,
                                        default     : "DL_TIMER_CC_CCOND_TRIG_RISE",
                                        options     : timerConfigOptions.DL_TIMER_CC_CCOND,
                                        onChange    : onChangeSetCustomProfile,
                                    },
                                    {
                                        name        : "multi_ch2_InputInvMode",
                                        displayName : "Invert Input",
                                        description : 'Specifies if input should be inverted',
                                        hidden      : true,
                                        default     : false,
                                        onChange    : onChangeSetCustomProfile,
                                    },
                                ]
                            },
                            {
                                name: "GROUP_MULTI_CHAN_3",
                                displayName: "CHANNEL 3 configuration",
                                collapsed: false,
                                config:
                                [
                                    {
                                        name: "multi_ch3_input_mode",
                                        displayName: "Input Mode",
                                        description : '',
                                        longDescription: ``,
                                        hidden      : true,
                                        default     : "DL_TIMER_CC_IN_SEL_CCPX",
                                        options     : timerConfigOptions.DL_TIMER_CC_IN_SEL,
                                    },
                                    {
                                        name        : "multi_ch3_input_filter",
                                        displayName : "Enable Input Filtering",
                                        description : '',
                                        hidden      : true,
                                        default     : false,
                                        onChange    : (inst,ui) => {
                                            ui.multi_ch3_filteringMode.hidden = (!inst.multi_ch3_input_filter);
                                            ui.multi_ch3_filterPeriod.hidden = (!inst.multi_ch3_input_filter);
                                            onChangeSetCustomProfile(inst,ui);
                                        },
                                    },
                                    {
                                        name: "GROUP_MULTI_CH3_CAPT_FILTER",
                                        displayName: "Input Filter Configuration",
                                        description: "",
                                        longDescription: "",
                                        collapsed: false,
                                        config: [
                                            // cpv - DL_TIMER_CC_INPUT_FILT_CPV
                                            {
                                                name        : "multi_ch3_filteringMode",
                                                displayName : "Filtering Mode",
                                                description : '',
                                                hidden      : true,
                                                default     : "DL_TIMER_CC_INPUT_FILT_CPV_CONSEC_PER",
                                                options     : timerConfigOptions.DL_TIMER_CC_INPUT_FILT_CPV,
                                                onChange    : onChangeSetCustomProfile,
                                            },
                                            // fp - DL_TIMER_CC_INPUT_FILT_FP
                                            {
                                                name        : "multi_ch3_filterPeriod",
                                                displayName : "Filter Period",
                                                description : '',
                                                hidden      : true,
                                                default     : "DL_TIMER_CC_INPUT_FILT_FP_PER_3",
                                                options     : timerConfigOptions.DL_TIMER_CC_INPUT_FILT_FP,
                                                onChange    : onChangeSetCustomProfile,
                                            },
                                        ]
                                    },
                                    {
                                        // DL_TIMER_EDGE_DETECTION_MODE edgeCaptMode
                                        name        : "multi_ch3_captEdgeDetection",
                                        displayName : "Capture Edge Detection Mode",
                                        description : 'Edge detection modes supported in capture mode.',
                                        hidden      : true,
                                        default     : "DL_TIMER_CC_CCOND_TRIG_RISE",
                                        options     : timerConfigOptions.DL_TIMER_CC_CCOND,
                                        onChange    : onChangeSetCustomProfile,
                                    },
                                    {
                                        name        : "multi_ch3_InputInvMode",
                                        displayName : "Invert Input",
                                        description : 'Specifies if input should be inverted',
                                        hidden      : true,
                                        default     : false,
                                        onChange    : onChangeSetCustomProfile,
                                    },
                                ]
                            }
                        ]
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
        updateGUI_Profile(inst,ui);
    }
}

// Updates the entire UI state based on a profile change
function updateGUI_Profile(inst, ui)
{
    onChangeSetInputMode(inst,ui);
}

function onChangeSetInputMode(inst,ui){
    let isMultiInput = (inst.captureInputMode == "multi");
    let isFilteringDisabled = (inst.captFilter == false);

    // Single channel options
    ui.captFilter.hidden = isMultiInput;
    ui.filteringMode.hidden = (isMultiInput || isFilteringDisabled);
    ui.filterPeriod.hidden = (isMultiInput || isFilteringDisabled);
    ui.captMode.hidden = isMultiInput;
    ui.captEdgeDetection.hidden = isMultiInput || inst.captMode.includes("COMBINED");
    ui.ccIndex.hidden = isMultiInput;
    ui.captInputInvMode.hidden = isMultiInput;

    // Multi channel options
    ui.ccIndexMulti.hidden = !isMultiInput;
    ui.multi_cvae.hidden = !isMultiInput;
    ui.multi_countMode.hidden = !isMultiInput;
    ui.multi_countRep.hidden = !isMultiInput;
    ui.multi_ch_zero.hidden = !isMultiInput;


    for(let channels = 0; channels < 4; channels++)
    {
        let groupName = "GROUP_MULTI_CHAN_" + channels;
        let inFiltGrpName = "GROUP_MULTI_CH" + channels +"_CAPT_FILTER"
        system.utils.hideGroupConfig(groupName, inst, ui);
        system.utils.hideGroupConfig(inFiltGrpName, inst, ui);
    }

    if(isMultiInput)
    {
        let enabledCh = [];
        for(let channel of inst.ccIndexMulti)
        {
            enabledCh.push(channel);
        }

        for(let channel of enabledCh)
        {
            let groupName = "GROUP_MULTI_CHAN_" + channel;
            let inFiltGrpName = "GROUP_MULTI_CH" + channel +"_CAPT_FILTER"
            let inputFiltMode = inst["multi_ch"+ channel +"_input_filter"]
            system.utils.showGroupConfig(groupName, inst, ui);
            if(inputFiltMode)
            {
                system.utils.showGroupConfig(inFiltGrpName, inst, ui);
            }else{
                system.utils.hideGroupConfig(inFiltGrpName, inst, ui);
            }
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

/************************* General functions **********************************/
function getTimerClockSourceFreq(inst) {

    let timerClockFreq = 0

    switch (inst.timerClkSrc){
        case "BUSCLK":
            timerClockFreq = common.getBUSCLKFreq("TIMER");
            break;

        case "LFCLK":
            timerClockFreq = common.getLFCLKFreq()
            break;

    }

    timerClockFreq = timerClockFreq / inst.timerClkDiv.slice(-1);

    return timerClockFreq;
}

function getActualTimerPeriodTicks(inst)
{
    let desiredPeriod = common.parseFloatUnitInput(inst.timerPeriod,"s");
    if(desiredPeriod === NaN){
        return "NaN";
    }
    let timerFreq = getTimerClockFreq(inst);

    return (Math.round(desiredPeriod * timerFreq));

}

function getActualTimerPeriod(inst)
{
    let timerFreq = getTimerClockFreq(inst);
    let maxTimerTicks = Math.pow(2,getTimerCountBitRes(inst));
    let timerTicks;
    let actualStr;


    timerTicks = getActualTimerPeriodTicks(inst);

    if(timerTicks > maxTimerTicks)
    {
        actualStr = 'Desired Timer Period is out of range'
    }else{
        let result = getScaledPeriod(timerTicks / timerFreq);
        actualStr = result[0] + result[1];
    }
    return actualStr;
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
                name        : "timerCaptureInt",
                displayName : "Timer Capture Interrupt",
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

    /*
     * Gets a Peripheral GPIO Configuration submodule
     */
        if(inst.captureInputMode == "multi")
        {
            for (let cc of inst.ccIndexMulti) {
                let multiCCName = "multi_ch"+ cc.toString() +"_input_mode"
                switch (inst[multiCCName] ) {
                    case "DL_TIMER_CC_IN_SEL_CCPX":
                    case "DL_TIMER_CC_IN_SEL_CCP_XOR":
                        timerConfig[cc] = true;
                        break;
                    case "DL_TIMER_CC_IN_SEL_CCPX_PAIR":
                        let pairCh;
                        switch (cc) {
                            case 0:
                                pairCh = 1;
                                break;
                            case 1:
                                pairCh = 0;
                                break;
                            default:
                                break;
                        }
                        timerConfig[pairCh] = true;
                        break;
                    case "DL_TIMER_CC_IN_SEL_CCP0":
                        timerConfig[0] = true;
                        break;
                    default:
                        break;
                }
            }
        }
        else
        {
            timerConfig[inst.ccIndex] = true;
        }

    /* CCP0 */
    common.pushGPIOConfigInstAlt(inst, components,   timerConfig[0],    "ccp0Pin",
    "C0", "Capture/Compare Pin 0",
    "INPUT");
    /* CCP1 */
    common.pushGPIOConfigInstAlt(inst, components,   timerConfig[1],    "ccp1Pin",
    "C1", "Capture/Compare Pin 1",
    "INPUT");

    return components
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
    if((inst.ccIndexMulti.includes(inst.multi_ch_zero) == false) && (inst.multi_ch_zero != -1 )){
        validation.logError("Selected channel is not currently configured.",
            inst, ["ccIndexMulti", "multi_ch_zero"])
    }
}

function validatePinmux(inst, validation)
{
    let solution = inst.peripheral.$solution.peripheralName;

    if(inst.timerPeriodActual == 'Desired Timer Period is out of range')
        validation.logError("Desired Timer Period is out of range", inst, "timerPeriodActual")

    /* timerClkPrescale validation */
    if(isHighResolutionCapable(inst) && (inst.timerClkPrescale !== 1))
        validation.logError("Prescaler is not available for 32-bit Timers. Select a prescale value of 1, or a different peripheral in PinMux section", inst, "timerClkPrescale");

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
        displayName: "Capture Timer Peripheral",
        interfaceName: "TIMER",
        resources: [],
        signalTypes: {
            ccp0Pin: ["CCP0"],
            ccp1Pin: ["CCP1"],
        },
    };

        if(inst.captureInputMode == "multi")
        {
            for (let cc of inst.ccIndexMulti) {
                let multiCCName = "multi_ch"+ cc.toString() +"_input_mode"
                switch (inst[multiCCName] ) {
                    case "DL_TIMER_CC_IN_SEL_CCPX":
                    case "DL_TIMER_CC_IN_SEL_CCP_XOR":
                        if(!timer.resources.includes(allResources[cc]))
                            timer.resources.push(allResources[cc]);
                        break;
                    case "DL_TIMER_CC_IN_SEL_CCPX_PAIR":
                        let pairCh;
                        switch (cc) {
                            case 0:
                                pairCh = 1;
                                break;
                            case 1:
                                pairCh = 0;
                                break;
                            default:
                                break;
                        }
                        if(!timer.resources.includes(allResources[pairCh]))
                            timer.resources.push(allResources[pairCh]);
                        break;
                    case "DL_TIMER_CC_IN_SEL_CCP0":
                        if(!timer.resources.includes(allResources[0]))
                            timer.resources.push(allResources[0]);
                        break;
                    default:
                        break;
                }
            }
        }else{
            timer.resources.push(allResources[inst.ccIndex]);
        }

    return ([timer]);
}


function updateDotDataBase(mod, dataBase) {
    for(let inst of mod.$instances) {
        let timerName   = inst.peripheral.$solution.peripheralName
        let syscfgName  = inst.$name
        let counterName = timerName + "_CTR"
        let timerMode   = "UP"
        let period      = inst.timerPeriodActual

        if (inst.captureInputMode == "single")
            timerMode = inst.captMode.includes("UP") ? "UP" : "DOWN"
        else
            timerMode = inst.multi_countMode.replace("DL_TIMER_COUNT_MODE_", "")

        dataBase.addPeripheralName(timerName, syscfgName)

        // Counter block, INT and GEN_EVENT blocks
        dataBase.addSignal(counterName, timerMode + " Counter,\nPeriod = " + period.trim())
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
        if (inst.captureInputMode == "single")
        {
            let gpioName = ""
            let cc0Name  = timerName + "_CC0"
            let cc1Name  = timerName + "_CC1"
            let invert   = inst.captInputInvMode ? "Invert" : ""
            if(inst.ccIndex == 0) {
                gpioName = inst.peripheral["ccp0Pin"].$solution.devicePinName
            }
            else {
                gpioName = inst.peripheral["ccp1Pin"].$solution.devicePinName
            }

            dataBase.addGPIO(gpioName)

            if(inst.captMode.includes("COMBINED"))
            {
                if(inst.ccIndex == 0) {
                    dataBase.addSignal(cc0Name, "falling edge")
                    dataBase.addSignal(cc1Name, "rising edge")
                }
                else {
                    dataBase.addSignal(cc0Name, "rising edge")
                    dataBase.addSignal(cc1Name, "falling edge")
                }
                dataBase.addConnection(gpioName, cc0Name, invert)
                dataBase.addConnection(gpioName, cc1Name, invert)
            }
            else
            {
                let edgeCaptMode = inst.captEdgeDetection.replace("DL_TIMER_CAPTURE_EDGE_DETECTION_MODE_", "").toLowerCase()

                if(inst.captMode.includes("EDGE_TIME")) {
                    dataBase.addSignal(cc0Name, edgeCaptMode)
                }
                else if(inst.captMode.includes("PERIOD_CAPTURE")) {
                    dataBase.addConnection(gpioName, counterName, "Load on " + edgeCaptMode)
                    dataBase.addSignal(cc0Name, edgeCaptMode)
                }
                else if (inst.captMode.includes("PULSE_WIDTH")) {
                    dataBase.addConnection(gpioName, counterName, "Load on " + edgeCaptMode)
                    dataBase.addSignal(cc0Name, edgeCaptMode == "rising" ? "falling" : "rising")
                }
                dataBase.addConnection(gpioName, cc0Name, invert)
            }
        }
        else
        {
            for(let ccIndex of inst.ccIndexMulti) {
                let ccName       = timerName + "_CC" + ccIndex
                let input        = inst["multi_ch" + ccIndex + "_input_mode"]
                let invert       = inst["multi_ch" + ccIndex + "_InputInvMode"]
                let edgeCaptMode = inst["multi_ch" + ccIndex + "_captEdgeDetection"].replace("DL_TIMER_CC_CCOND_TRIG_", "").toLowerCase()
                let gpioName     = ""
                if(input == "DL_TIMER_CC_IN_SEL_CCPX")
                    gpioName = inst.peripheral["ccp" + ccIndex + "Pin"].$solution.devicePinName
                else if(input == "DL_TIMER_CC_IN_SEL_CCPX")
                    gpioName = inst.peripheral["ccp" + (1-ccIndex) + "Pin"].$solution.devicePinName
                else if(input == "DL_TIMER_CC_IN_SEL_CCP0")
                    gpioName = gpioName = inst.peripheral["ccp0Pin"].$solution.devicePinName

                dataBase.addGPIO(gpioName)
                dataBase.addSignal(ccName, edgeCaptMode)
                dataBase.addConnection(gpioName, ccName, invert)
            }
        }

    }
}

/*
 *  ===================== Timer Capture MODULE ===========================
 *  Define the Timer Capture properties and methods
 */
let timer_capture_module = {
    displayName: "TIMER-CAPTURE",
    description: "Timer Capture Module",
    //TBD: Add long description with image
    defaultInstanceName: "APP_TIMER_CAPTURE_",
    config: config,

    pinmuxRequirements: pinmuxRequirements,

    validate: validate,
    validatePinmux: validatePinmux,

    modules: common.autoForceModules(["config", "sysctl"]),

    /* override device-specific templates */
    templates: {
        configc: "/drivers/timer/"+soc.getDriverVer("timer")+"/dl_timer_capture_config.c.xdt",
        configh: "/drivers/timer/"+soc.getDriverVer("timer")+"/dl_timer_capture_config.h.xdt",
        Call: true,
        Reset: true,
        Power: true,
        Pinmux: true,
        Function: true,
    },

    moduleInstances,
    updateDotDataBase,
    maxInstances: common.getInstanceList("TIM").length
};

exports = timer_capture_module;