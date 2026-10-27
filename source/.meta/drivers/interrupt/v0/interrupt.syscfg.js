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
 *  ======== interrupt.syscfg.js ========
 */

"use strict";

let Common = system.getScript("/common");
let soc = system.getScript(`/soc/${Common.getSocName()}/drivers`);
let int_options = system.getScript(`/driverlib/device_driverlib_peripherals/${Common.getSocName()}/interrupt_map.js`);

/* Intro splash on GUI */
let longDescription =
`Configures NVIC (Nested Vectored Interrupt Controller) interrupt sources for the device.

The generated handler symbol follows the convention \`<instanceName>_Handler\` \
(e.g., \`APP_INT_0_Handler\`) and must be implemented by the application with the signature:

\`\`\`c
void APP_INT_0_Handler(void);
\`\`\`

**Note:** ARM Cortex-M system exceptions (e.g., SysTick, SVCall, PendSV) cannot be disabled.`

let config = [
    {
        name        : "pinmuxPeripheral",
        default     : false,
        hidden      : true,
        onChange    : (inst, ui) => {
            ui.intSource.hidden                 = inst.pinmuxPeripheral
            ui.intSourcePinmuxPeripheral.hidden = !inst.pinmuxPeripheral
        }
    },
    {
        name        : "pinmuxPeripheralIntName",
        default     : "",
        hidden      : true,
    },
    {
        name            : "intSource",
        displayName     : "Interrupt Source",
        description     : "Selects the interrupt source to configure.",
        default         : int_options.INT_Source[0].name,
        options         : int_options.INT_Source
    },
    {
        name        : "intSourcePinmuxPeripheral",
        displayName : "Interrupt Source",
        default     : "",
        hidden      : true,
        getValue    : (inst) => {
            if(inst.pinmuxPeripheral) {
                let periphName = inst.$ownedBy.peripheral.$solution.peripheralName
                if(periphName){
                    return inst.pinmuxPeripheralIntName.replace("#",periphName)
                }
            }
            return "NA"
        },
    },
    {
        name            : "enable",
        displayName     : "Enable Interrupt",
        description     : "Enable the selected interrupt",
        default         : true
    },
    {
        name            : "handler",
        displayName     : "Interrupt Handler",
        longDescription : "Read-only. Shows the C function symbol generated for this interrupt. The application must implement this function with the signature `void <handler>(void)` — for example, `void APP_INT_0_Handler(void)`. The generated initialization code registers this symbol in the interrupt vector table when the interrupt is enabled.",
        default         : "",
        getValue        : (inst) => {return inst.$name + "_Handler"}
    },
    {
        name            : "priority",
        displayName     : "Interrupt Priority",
        longDescription : "Sets the NVIC priority level for this interrupt. Lower numeric values indicate higher priority. 'Default' maps to priority level 0 (highest priority) as set by hardware after reset, meaning all interrupts share equal priority until explicitly configured. Set a specific level when this interrupt must preempt or be preempted by other interrupts.",
        default         : "DEFAULT",
        options         : Common.InterruptPriorityOptions
    }
]


/*
 *  ======== validate ========
 *  Validate this inst's configuration
 *
 *  param inst       - module instance to be validated
 *  param validation - object to hold detected validation issues
 */
function validate(inst, validation)
{
    // Check for duplicates
    let pinMuxInstances    = inst.$module.$instances.filter(x=>x.pinmuxPeripheral);
    let nonPinmuxInstances = inst.$module.$instances.filter(x=>!x.pinmuxPeripheral);
    let usedInsts = pinMuxInstances.map(x=>x.intSourcePinmuxPeripheral).concat(nonPinmuxInstances.map(x=>x.intSource));

    let duplicates = Common.findDuplicates(usedInsts).duplicates

    if(inst.pinmuxPeripheral && duplicates.includes(inst.intSourcePinmuxPeripheral)) {
        validation.logError("This source is already in use!", inst, "intSourcePinmuxPeripheral");
    }
    else if(!inst.pinmuxPeripheral && duplicates.includes(inst.intSource)) {
        validation.logError("This source is already in use!", inst, "intSource");
    }

    // System interrupts cannot be disabled
    if(!inst.intSource.endsWith("_INT") && !inst.enable) {
        validation.logError(
            "System interrupts cannot be disabled!", inst, "enable");
    }
}


/*
 *  ======== int_module ========
 */
let int_module = {
    displayName: "INTERRUPT",
    description: "INTERRUPT",
    defaultInstanceName: "APP_INT_",
    longDescription: longDescription,

    // Note : Using validatePinmux to ensure this is called after pinmux resolver is run
    // Else this does not get invoked if there is an update in the peripheral used
    validatePinmux: validate,
    config: config,

    templates: {
        configc: "/drivers/interrupt/"+soc.getDriverVer("interrupt")+"/dl_interrupt_config.c.xdt",
        configh: "/drivers/interrupt/"+soc.getDriverVer("interrupt")+"/dl_interrupt_config.h.xdt",
        Call: true,
        Reset: false,
        Power: false,
        Pinmux: false,
        Function: true
    },
};

/*
 *  ======== exports ========
 */
exports = int_module;
