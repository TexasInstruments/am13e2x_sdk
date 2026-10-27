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
 *  ======== pwmxbar.syscfg.js ========
 */
"use strict";

let Common = system.getScript("/common");
let soc = system.getScript(`/soc/${Common.getSocName()}/drivers`);
let xbar_options = system.getScript(`/driverlib/device_driverlib_peripherals/${Common.getSocName()}/dl_xbar.js`);

/* Intro splash on GUI */
let longDescription =
`The PWM X-BAR routes device signals to the Trip Zone (TZ) inputs of the MCPWM module, enabling hardware-level PWM tripping \
based on events such as comparator outputs, ADC events, or fault signals. Each instance of this module configures one Trip Zone \
channel (TZ1-TZ8); the selected source signals are OR-combined and the result drives the corresponding TZ input (TZ1-TZ8) \
of the MCPWM peripheral. An optional output inversion allows the trip polarity to be adjusted without modifying the source signal.

![an offline image](.meta/drivers/pwmxbar/v0/images/pwmxbar_pipeline.svg "PWM X-BAR Signal Pipeline")`

let noPrefixOptions = xbar_options.DL_XBAR_PWMXBARSource.map(x=> ({name: x.name, displayName: x.name.replace("DL_XBAR_PWM_", "")}));

let config = [
    {
        name        : "tripInput",
        displayName : "Trip Input",
        longDescription : "Selects the PWM X-BAR channel to configure. The Trip Zone signal (TZn) driven by this channel is automatically derived from this selection and shown in the read-only TZ Signal Connected field.",
        default     : xbar_options.DL_XBAR_TripNum[0].name,
        options     : xbar_options.DL_XBAR_TripNum,
    },
    {
        name        : "tzNum",
        displayName : "TZ Signal Connected",
        longDescription : "Read-only. Shows the Trip Zone signal number (TZn) that corresponds to the selected tripInput — for example, if tripInput is TRIP3, this field displays TZ3.",
        default     : "",
        getValue    : (inst) => {
            return inst.tripInput.replace("DL_XBAR_TRIP","TZ")
        }
    },
    {
        name         : "sourceSignals",
        displayName  : "Input Source Signals",
        default      : [],
        minSelections: 0,
        options      : noPrefixOptions,
        longDescription  : "Selects one or more input signals that are OR-combined to form the XBAR output. Multiple signals can be selected; the output is asserted if any selected signal is active.",
    },
    {
        name        : "invertMode",
        displayName : "Invert XBAR Output",
        longDescription : "When enabled, inverts the polarity of the XBAR output signal before it drives the Trip Zone input.",
        default     : false,
    }
]

let globalConfig = [
    {
        name        : "lockConfiguration",
        displayName : "Lock XBAR Configuration",
        description : "When enabled, locks all PWM XBAR configuration registers after initialization, preventing further software writes until the next device reset.",
        default     : false,
    }
]

function onValidate(inst, validation)
{
    var usedInsts = inst.$module.$instances.map(x=>x.tripInput);

    var duplicatesResult = Common.findDuplicates(usedInsts)

    if(duplicatesResult.duplicates.includes(inst.tripInput)) {
        validation.logError(
            "This instance is already in use!", inst, "tripInput");
    }
}

function updateDotDataBase(mod, dataBase) {
    for(let inst of mod.$instances) {
        let xbarName      = inst.tripInput.replace("DL_XBAR_TRIP","PWMXBAR")
        let syscfgName    = inst.$name
        let sourceSignals = inst.sourceSignals.map(x=> x.replace("DL_XBAR_PWM_",""))
        let invert        = inst.invertMode
        let tzName        = inst.tripInput.replace("DL_XBAR_TRIP","TZ")

        dataBase.addXBAR(xbarName, syscfgName)
        for(let signal of sourceSignals){
            dataBase.addSignal(signal)
        }
        dataBase.addConnection("{" + sourceSignals.join(" ") + "}", xbarName)
        dataBase.addConnection(xbarName, tzName, invert ? "Invert" : "")
    }
}

function pinmuxRequirements(inst)
{
}

var pwmxbarModule = {
    displayName: "PWMXBAR",
    description: "PWM XBAR",
    defaultInstanceName: "APP_PWMXBAR_",
    longDescription: longDescription,

    maxInstances: xbar_options.DL_XBAR_TripNum.length,
    config: config,
    validate:  onValidate,
    templates: {
        configc : "/drivers/pwmxbar/"+ soc.getDriverVer("pwmxbar") + "/dl_pwmxbar_config.c.xdt",
        configh : "/drivers/pwmxbar/"+ soc.getDriverVer("pwmxbar") + "/dl_pwmxbar_config.h.xdt",
        Call: true,
        Reset: true,
        Power: true,
        Pinmux: true,
        Function: true
    },

    moduleStatic: {
        config: globalConfig,
    },

    updateDotDataBase,
    modules: Common.autoForceModules(["config", "sysctl"]),
};


exports = pwmxbarModule;
