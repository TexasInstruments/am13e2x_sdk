/*
 * Copyright (c) 2023 Texas Instruments Incorporated - http://www.ti.com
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
 *  ======== SYSTICK.syscfg.js ========
 */

"use strict";

let Common = system.getScript("/common");
let soc = system.getScript(`/soc/${Common.getSocName()}/drivers`);

let config = [
    {
        name            : "GROUP_SYSTICK_CONFIG",
        displayName     : "Configuration",
        description     : "",
        longDescription :
`
The system tick timer (SysTick) is a simple 24-bit down counter that is part of the Cortex-M architecture. Its
intended purpose is to provide a periodic interrupt for an RTOS, but it can
be used for other simple timing purposes.\n
The SysTick timer counts down from its reload value to zero. Upon
reaching zero, SysTick will re-load the value programmed into the reload value register on the next
clock cycle, and then again begin counting down to zero.
`,
	    collapsed       : false,
        config          : [
            {
                name        : "periodEnable",
                displayName : "Initialize Period",
                description : 'Enable setting the SysTick Period',
                longDescription:
`
Initializes the System Tick Timer by configuring the desired period. Also resets the counter so that,
once enabled, the SysTick starts counting from 0.\n
Does not start the timer or enable the interrupt.
 `,
                hidden      : false,
                default     : false,
                onChange    : (inst,ui) => {
                    ui.period.hidden = !(inst.periodEnable);
                    ui.calcPeriod.hidden = !(inst.periodEnable);
                },
            },
            {
                name        : "period",
                displayName : "Period (In MCLK Cycles)",
                description : 'The period in MCLK cycles for the SysTick to fire',
                hidden      : true,
                isInteger   : true,
                range       : [0x00000002,0x01000000],
                default     : 0x00000002,
            },
            {
                name        : "calcPeriod",
                displayName : "Calculated Period",
                hidden      : true,
                default     : "0s",
                getValue    : (inst) => {
                    let MCLK_Freq = Common.getMCLKFreq();
                    return (Common.getUnitPrefix(inst.period/MCLK_Freq)).str+"s";
                },

            },
            // DL_SYSTICK_enableInterrupt
            {
                name        : "interruptEnable",
                displayName : "Enable SysTick Interrupt",
                description : 'A SysTick interrupt is generated when the SysTick counter reaches zero.',
                hidden      : false,
                default     : false,
                onChange    : (inst, ui) => {
                    ui.registerInt.hidden = !inst.interruptEnable;
                }
            },
            {
                name        : "registerInt",
                displayName : "Register Interrupt In The Core",
                default     : false,
                hidden      : true
            },
            // DL_SYSTICK_init
            {
                name        : "systickEnable",
                displayName : "Enable SysTick And Start Counting",
                description : 'Enable SysTick and start counting when enabled',
                longDescription :
`
The SysTick is available in RUN and SLEEP modes but is not available for use in STOP, STANDBY, or
SHUTDOWN modes.\n
Once the SysTick is enabled, the SysTick will start counting from whatever value it was initialized.
It is recommended to initialize the period before enabling and starting the SysTick.
`,
                hidden      : false,
                default     : false,
            },
        ]
    },
]


function validate(inst, validation)
{
    if ((inst.systickEnable) && (!(inst.periodEnable))){
        validation.logError(
            "It is recommended to initialize the SysTick to a known value before enabling the timer.",
            inst, ["systickEnable"]
        );
    }
}

function moduleInstances(inst)
{
    let components = []
    if(inst.registerInt) {
        components.push(
            {
                moduleName  : "drivers/interrupt",
                name        : "systickInt",
                displayName : "SysTick Interrupt",
                collapsed   : false,
                requiredArgs : {
                    $name     : "Systick_INT",
                    intSource : "SysTick"
                }
            }
        )
    }
    return components
}

let sysctick_module = {
    displayName: "SYSTICK",
    description: "SYSTICK module for MSPM0",
    defaultInstanceName: "APP_SYSTICK",
    longDescription: `
The **System Tick Timer (SYSTICK) module** is a tightly-coupled timer
clocked by MCLK, which can be used for system time keeping.

The SysTick timer is a simple 24-bit down counter, which can be used in
several different ways. Examples include:

- As an RTOS timer which fires at a programmable rate (for example, 100 Hz) and invokes a SysTick routine
- A high-speed alarm timer
- A simple counter used to measure time to completion and time used in an application
- A timeout counter to check that a routine has not timed out within a specified period

Check the datasheet of your selected device for more detailed information.
    `,
    validate: validate,
    uiAdd: "staticOnly",

    moduleStatic: {
        config,
        moduleInstances,
        modules: Common.autoForceModules(["config", "sysctl"])
    },

    /* override device-specific templates */
    templates: {
        configc: "/drivers/systick/"+soc.getDriverVer("systick")+"/dl_systick_config.c.xdt",
        configh: "/drivers/systick/"+soc.getDriverVer("systick")+"/dl_systick_config.h.xdt",
        Call: true,
        Reset: true,
        Power: true,
        Pinmux: false,
        Function: true
    },
};

/*
 *  ======== exports ========
 */
exports = sysctick_module;
