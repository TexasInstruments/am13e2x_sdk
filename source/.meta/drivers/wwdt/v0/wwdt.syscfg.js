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
 *  ======== wwdt.syscfg.js ========
 */
"use strict";

let Common = system.getScript("/common");
let soc = system.getScript(`/soc/${Common.getSocName()}/drivers`);
let wwdt_options = system.getScript(`/driverlib/device_driverlib_peripherals/${Common.getSocName()}/dl_wwdt.js`);
let device = Common.getSocName()

let wwdtBases = {
    "am13e230x" : ["WWDT0"],
    "am13e232x" : ["WWDT0"]
}

const profilesWWDT = [
    {
        /* Watchdog Mode, 250ms period */
        name                    : "CONFIG_PROFILE_1",
        clockDivider            : "DL_WWDT_CLOCK_DIVIDE_8",
        wwdtMode                : "WATCHDOG",
        periodCount             : "DL_WWDT_TIMER_PERIOD_10_BITS",
        activeWindow            : "DL_WWDT_WINDOW0",
        window0ClosedPeriod     : "DL_WWDT_WINDOW_PERIOD_0",
        window1ClosedPeriod     : "DL_WWDT_WINDOW_PERIOD_0",
        sleepMode               : true,
        enabledInterrupts       : false,
    },
    {
        /* Watchdog Mode, 500ms period, Window0 25% closed, Window1 0% closed */
        name                    : "CONFIG_PROFILE_2",
        clockDivider            : "DL_WWDT_CLOCK_DIVIDE_4",
        wwdtMode                : "WATCHDOG",
        periodCount             : "DL_WWDT_TIMER_PERIOD_12_BITS",
        activeWindow            : "DL_WWDT_WINDOW0",
        window0ClosedPeriod     : "DL_WWDT_WINDOW_PERIOD_25",
        window1ClosedPeriod     : "DL_WWDT_WINDOW_PERIOD_0",
        sleepMode               : true,
        enabledInterrupts       : false,
    },
    {
        /* Interval Timer Mode, 1s period */
        name                    : "CONFIG_PROFILE_3",
        clockDivider            : "DL_WWDT_CLOCK_DIVIDE_1",
        wwdtMode                : "INTERVAL",
        periodCount             : "DL_WWDT_TIMER_PERIOD_15_BITS",
        activeWindow            : "DL_WWDT_WINDOW0",
        window0ClosedPeriod     : "DL_WWDT_WINDOW_PERIOD_0",
        window1ClosedPeriod     : "DL_WWDT_WINDOW_PERIOD_0",
        sleepMode               : true,
        enabledInterrupts       : true,
    },
];


let longDescription =
`The Window Watchdog Timer (WWDT) monitors correct software execution by requiring the application to \
periodically restart the timer within a defined time window. If the timer is not restarted in time — or \
is restarted too early during the closed window — the WWDT issues a system reset (SYSRST).

The WWDT supports two operating modes:
- **Watchdog Mode:** The application must restart the counter within the open window period. Restarting \
too early, too late, or not at all triggers a system reset.
- **Interval Timer Mode:** The WWDT acts as a periodic interval timer, triggering an interrupt at each \
expiration. No restart is required.

The source clock is fixed to LFCLK.`

let longDescriptionProfiles = `
The primary function of the window watchdog timer (WWDT) is to initiate a system restart (SYSRST) when
correct operation of the device has failed due to an unexpected software or system delay. The WWDT can
be programmed with a predefined time window within which the application software must restart the timer,
indicating that application execution is proceeding normally. If application software fails to restart the timer within
the specified window, the WWDT will issue an error signal to SYSCTL to generate a SYSRST, resetting the CPU
and peripheral state.

![WWDT Block Diagram](.meta/drivers/wwdt/v0/images/wwdtBlockDiagram.png)

The Quick Profile Options are:
* **Watchdog Mode, 250ms period**:
    * Mode: Watchdog Mode
    * Clock Divider: Divide by 8
    * Period Count: 2^10
    * Active Window: Window0
    * Window0 Period: 0% Closed, 100% Open (Window0 Disabled)
    * Window1 Period: 0% Closed, 100% Open (Window1 Disabled)
    * Run in Sleep Mode: Enabled
    * Watchdog Interrupt: Disabled
* **Watchdog Mode, 500ms period, Window0 25% closed, Window1 disabled**:
    * Mode: Watchdog Mode
    * Clock Divider: Divide by 4
    * Period Count: 2^12
    * Active Window: Window0
    * Window0 Period: 25% Closed, 75% Open
    * Window1 Period: 0% Closed, 100% Open (Window1 Disabled)
    * Run in Sleep Mode: Enabled
    * Watchdog Interrupt: Disabled
* **Interval Timer Mode, 1s period**:
    * Mode: Interval Timer Mode
    * Clock Divider: Divide by 1
    * Period Count: 2^15
    * Run in Sleep Mode: Enabled
    * Watchdog Interrupt: Enabled
* **Custom**:
    * Allows custom configuration.`


function onChangeWWDTProfile(inst, ui) {
    if (inst.profile != "CUSTOM")
    {
        let selectedProfileArray = profilesWWDT.filter(obj =>
                                        {return obj.name === inst.profile});
        if (selectedProfileArray.length != 0)
        {
            const selectedProfile = Object.assign({}, selectedProfileArray[0]);
            delete selectedProfile.name;
            Object.assign(inst, selectedProfile)
        }
    }
    updateWWDTMode(inst, ui);
}

function updateWWDTMode(inst, ui)
{
    ui.activeWindow.hidden                  = inst.wwdtMode == "INTERVAL";
    ui.window0ClosedPeriod.hidden           = inst.wwdtMode == "INTERVAL";
    ui.window1ClosedPeriod.hidden           = inst.wwdtMode == "INTERVAL";
    ui.window0ClosedPeriodCalculated.hidden = inst.wwdtMode == "INTERVAL";
    ui.window1ClosedPeriodCalculated.hidden = inst.wwdtMode == "INTERVAL";
}

function onChangeSetCustomProfile(inst,ui){
    inst.profile = "CUSTOM";
}

function getWWDTPeriod(inst) {
    let clockDiv = Number(inst.clockDivider.replace("DL_WWDT_CLOCK_DIVIDE_",""))
    let perCount = Number(inst.periodCount.replace("DL_WWDT_TIMER_PERIOD_","").replace("_BITS",""))
    perCount = 2**perCount;

    let wwdtPer = (clockDiv * perCount) / 32768;

   return wwdtPer;
}

let config = [
    {
        name        : "wwdtBase",
        displayName : "WWDT Instance",
        default     : wwdtBases[device][0],
        options     : wwdtBases[device].map(x=>({name:x})),
    },
    {
        name        : "GROUP_PROFILE",
        displayName : "Quick Profiles",
        longDescription : longDescriptionProfiles,
        collapsed   : false,
        config      : [
            {
                name        : "profile",
                displayName : "WWDT Profiles",
                description : 'Pre-defined profiles for typical WWDT configurations',
                default     : "CUSTOM",
                options     : [
                    {name: "CONFIG_PROFILE_1", displayName: "Watchdog Mode, 250ms period"},
                    {name: "CONFIG_PROFILE_2", displayName: "Watchdog Mode, 500ms period, Window0 25% closed, Window1 disabled"},
                    {name: "CONFIG_PROFILE_3", displayName: "Interval Timer Mode, 1s period"},
                    {name: "CUSTOM", displayName: "Custom"},
                ],
                onChange    : onChangeWWDTProfile,
            },
        ],
    },
    {
        name        : "GROUP_BASIC",
        displayName : "Configuration",
        collapsed   : false,
        config      : [
            {
                name        : "sourceClock",
                displayName : "WWDT Source Clock",
                default     : "LFCLK",
                readOnly    : true
            },
            {
                name        : "clockDivider",
                displayName : "WWDT Clock Divider",
                default     : "DL_WWDT_CLOCK_DIVIDE_4",
                options     : wwdt_options.DL_WWDT_CLOCK_DIVIDE,
                onChange    : onChangeSetCustomProfile,
            },
            {
                name        : "clockSourceCalculated",
                displayName : "Calculated WWDT Source Frequency",
                default     : "0Hz",
                getValue    : (inst) => {
                    let lfClk = Common.getLFCLKFreq()
                    let div   = Number(inst.clockDivider.replace("DL_WWDT_CLOCK_DIVIDE_",""))
                    return Common.getUnitPrefix(lfClk/div).str+'Hz'
                }
            },
            {
                name        : "wwdtMode",
                displayName : "WWDT Mode",
                description : 'Select the operating mode for the WWDT',
                longDescription:
`
The WWDT can be set to one of two modes:
* **Watchdog Mode:**
When the WWDT is in watchdog mode, the WWDT counter must be restarted within the open window period by
writing the RESTART value (0x000000A7) to the WWDTCNTRST register. After a reset or restart, the WWDT
counter will restart from zero. A failure to restart the WWDT within the open window or an attempt to restart the
WWDT counter during the closed window will generate a WWDT violation to SYSCTL, resulting in a SYSRST.
Writing any value other than the RESTART value to the WWDTCNTRST register also generates a WWDT
violation and a SYSRST.\n
* **Interval Timer Mode:**
When the WWDT is in interval mode, the timer acts as an interval timer, generating WWDT interrupts to the CPU
as specified by the WWDT period. As soon as the WWDT is enabled in interval mode, the WWDT interval timer interrupt will be asserted after the expiration of the timer. It is not necessary to restart the WWDT in interval timer
mode.
`,
                default     : "WATCHDOG",
                options     : [
                    {name: "WATCHDOG", displayName: "Watchdog Mode"},
                    {name: "INTERVAL", displayName: "Interval Timer Mode"},
                ],
                onChange    : (inst,ui) => {
                    onChangeSetCustomProfile(inst, ui);
                    updateWWDTMode(inst,ui);
                }
            },
            {
                name        : "periodCount",
                displayName : "WWDT Period Count",
                description : 'Period Count for the WWDT timer',
                longDescription:
`The WWDT has a 25-bit counter which is initially stopped after a SYSRST.
The total timer count is selected to be one of 8 possible period count values. \n
The total WWDT period is calculated as follows:\n
TWWDT = (CLKDIV + 1) * PERCOUNT / 32768 Hz
`,
                default     : "DL_WWDT_TIMER_PERIOD_12_BITS",
                options     : wwdt_options.DL_WWDT_TIMER_PERIOD,
                onChange    : onChangeSetCustomProfile,
            },
            {
                name        : "periodCalculated",
                displayName : "Calculated WWDT Period",
                description : 'The calculated total WWDT period in seconds',
                default     : "",
                getValue    : (inst) => {
                    let wwdtPer = getWWDTPeriod(inst);
                    if(wwdtPer < 100) {
                        return (Common.getUnitPrefix(wwdtPer).str+'s')
                    } else {
                        return ((wwdtPer / 60).toFixed(2) +' min')
                    }
                }
            },
            {
                name        : "activeWindow",
                displayName : "Active Window",
                description : 'Select which window, Window0 or Window1, is active. The active window can be changed after the WWDT has been enabled.',
                longDescription:
`
The window watchdog timer supports detecting both a "too late" response as well as a "too early" response
through the use of an optional closed window. The WWDT period consists of a closed
window period and an open window period. The closed window period begins first, followed by the open window
period. The WWDT can only be restarted during the open window period. An attempt to restart the WWDT
during the closed window period results in a SYSRST. Following the closed window, if the WWDT is not restarted
before the end of the open window, the WWDT period expires and a SYSRST is also generated.\n
If the closed window functionality is not desired, it can be disabled (set to 0%), giving traditional watchdog timer
functionality where the WWDT can be reset any time before the WWDT period expires.\n
The active window selection can be changed after the WWDT has been enabled.\n
![WWDT Window Functionality](.meta/drivers/wwdt/v0/images/wwdtWindowFunc.png "WWDT Window Functionality")
`,
                default     : wwdt_options.DL_WWDT_WINDOW[0].name,
                options     : wwdt_options.DL_WWDT_WINDOW,
                onChange    : onChangeSetCustomProfile,
            },
            {
                name        : "window0ClosedPeriod",
                displayName : "Window 0 Closed Period",
                description : 'The percentage of the total period that Reset Window 0 should be closed',
                longDescription:
`
Either window can be set to one of 8 possible window settings.\n
Setting a WINDOWx value to 0% closed, 100% open is equivalent to disabling the window function of the
WWDT. In this configuration, the WWDT can be restarted at any point during the WWDT period.
`,
                default     : wwdt_options.DL_WWDT_WINDOW_PERIOD[0].name,
                options     : wwdt_options.DL_WWDT_WINDOW_PERIOD,
                onChange    : onChangeSetCustomProfile,
            },
            {
                name        : "window0ClosedPeriodCalculated",
                displayName : "Calculated Window 0 Period",
                description : 'The calculated closed period of Window 0',
                default     : "0s",
                getValue    : (inst) => {
                    let winPercent = wwdt_options.DL_WWDT_WINDOW_PERIOD.find(x => x.name == inst.window0ClosedPeriod).displayName.split("%")[0]
                    let window = winPercent * getWWDTPeriod(inst) / 100;
                    if(window < 100) {
                        return (Common.getUnitPrefix(window).str+'s')
                    } else {
                        return ((window / 60).toFixed(2) +' min')
                    }
                }
            },
            {
                name        : "window1ClosedPeriod",
                displayName : "Window 1 Closed Period",
                description : 'The percentage of the total period that Reset Window 1 should be closed',
                default     : wwdt_options.DL_WWDT_WINDOW_PERIOD[0].name,
                options     : wwdt_options.DL_WWDT_WINDOW_PERIOD,
                onChange    : onChangeSetCustomProfile,
            },
            {
                name        : "window1ClosedPeriodCalculated",
                displayName : "Calculated Window 1 Period",
                description : 'The calculated closed period of Window 1',
                default     : "0s",
                getValue    : (inst) => {
                    let winPercent = wwdt_options.DL_WWDT_WINDOW_PERIOD.find(x => x.name == inst.window1ClosedPeriod).displayName.split("%")[0]
                    let window = winPercent * getWWDTPeriod(inst) / 100;
                    if(window < 100) {
                        return (Common.getUnitPrefix(window).str+'s')
                    } else {
                        return ((window / 60).toFixed(2) +' min')
                    }
                }
            },
            {
                name        : "sleepMode",
                displayName : "Enable WWDT Running During Sleep",
                description : 'Enable or disable the WWDT timer running while the device is in a low-power mode',
                longDescription:
`
When enabled, the WWDT counter is configured to continue counting when the device is in a low-power mode (CPU is disabled).
When disabled, the WWDT will not count in low-power modes. In this case, when the low-power mode is exited and the CPU returns to operation, the WWDT
counter will resume counting from the same value it was stopped at before entering the low-power mode.
`,
                default     : false,
                onChange    : onChangeSetCustomProfile,
            },
            {
                name: "GROUP_INTERRUPTS",
                displayName: "Interrupt Configuration",
                longDescription: "This section allows enabling/disabling of the WWDT interval timer interrupt",
                collapsed: false,
                config: [
                    {
                        name        : "enabledInterrupts",
                        displayName : "Enable WWDT Interval Timer Interrupt",
                        description : 'Enable WWDT Interval Timer interrupt',
                        default     : false,
                        onChange    : (inst,ui) => {
                            onChangeSetCustomProfile(inst, ui);
                        }
                    },
                    {
                        name        : "registerInterrupt",
                        displayName : "Register Interrupt In The Core",
                        default     : false
                    },
                ]
            },
        ]
    }
]


function onValidate(inst, validation)
{
    if(inst.wwdtMode == "INTERVAL" && !(inst.enabledInterrupts)){
        validation.logInfo(
            "The WWDT Interval Timer will not trigger an interrupt unless the WWDT Interval Timer Interrupt is enabled",
            inst, ["enabledInterrupts"]
        );
    }

    if(inst.wwdtMode == "WATCHDOG" && inst.enabledInterrupts){
        validation.logInfo(
            "The WWDT Interval Timer Interrupt will not trigger unless the WWDT mode is set to Interval Timer",
            inst, ["wwdtMode"]
        );
    }
}

function moduleInstances(inst)
{
    let components = []

    if(inst.registerInterrupt) {
        components.push(
            {
                moduleName  : "/drivers/interrupt",
                name        : "INT",
                displayName : "WWDT Interrupt",
                group       : "GROUP_INTERRUPTS",
                collapsed   : true,
                requiredArgs : {
                    $name     : inst.$name + "_INT",
                    intSource : inst.wwdtBase + "_INT"
                }
            }
        )
    }
    return components
}

var wwdtModule = {
    displayName: "WWDT",
    description: "WWDT",
    defaultInstanceName: "APP_WWDT_",
    longDescription: longDescription,

    maxInstances: wwdtBases[device].length,
    config: config,
    validate:  onValidate,
    moduleInstances: moduleInstances,

    templates: {
        configc : "/drivers/wwdt/"+ soc.getDriverVer("wwdt") + "/dl_wwdt_config.c.xdt",
        configh : "/drivers/wwdt/"+ soc.getDriverVer("wwdt") + "/dl_wwdt_config.h.xdt",
        Call: true,
        Reset: true,
        Power: true,
        Pinmux: true,
        Function: true
    },

    modules: Common.autoForceModules(["config", "sysctl"]),
};


exports = wwdtModule;
