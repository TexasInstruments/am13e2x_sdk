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
 *  ======== inputxbar.syscfg.js ========
 */
"use strict";

let Common = system.getScript("/common");
let soc = system.getScript(`/soc/${Common.getSocName()}/drivers`);
let xbar_options = system.getScript(`/driverlib/device_driverlib_peripherals/${Common.getSocName()}/dl_xbar.js`);

let extraInputOptions = [
	{name: "DL_XBAR_DRIVE_HIGH", displayName : "LOGIC HIGH ('1' selected input)"},
	{name: "DL_XBAR_DRIVE_LOW",  displayName : "LOGIC LOW ('0' selected input)"}
];
let GPIOInputOptions = Common.getGPIOs()
let inputSourceOptions = extraInputOptions.concat(GPIOInputOptions);
let inputNumOptions = xbar_options.DL_XBAR_InputNum.map(x=> ({name: x.name, displayName: x.name.replace("DL_", "")}));

let connectedPeripherals = new Map()
for (let inputNum of xbar_options.DL_XBAR_InputNum)
{
    connectedPeripherals.set(inputNum.name, inputNum.displayName)
}

/* Intro splash on GUI */
let longDescription =
`The Input X-BAR routes any GPIO signal to downstream IP blocks (ADC, eCAP, MCPWM etc). \
Each instance (INPUTx) takes a GPIO as its source and forwards the pad's input buffer signal to the connected peripherals. \
The table below lists which IP blocks each channel drives.

| X-BAR Channel | Connected Peripherals |
| --- | --- |
` + xbar_options.DL_XBAR_InputNum.map(x =>
    `| ${x.name.replace("DL_", "")} | ${x.displayName.split(" - ").slice(1).join(" - ")} |`
).join('\n')


function checkIfPinUsed(pinmuxReqs, modInstance, modName, inputxbarGpio)
{

    for (let pinmuxReq of pinmuxReqs(modInstance)) {

        //  Normal Peripheral Other than GPIO
        if (pinmuxReq.resources) {
            for (var pinmuxReqInterface of pinmuxReq.resources) {
                let solution = modInstance[pinmuxReq.name][pinmuxReqInterface.name].$solution
                if(solution == undefined || solution.devicePinName == undefined) {
                    continue  // skip to next interface
                }

                // devicePinName is of format PA0 and inputxbarGpio is of format GPIO00_PA0
                if(inputxbarGpio.endsWith(solution.devicePinName)) {
                    return (modName + " = " + solution.peripheralPinName)
                }
            }
        }
        // GPIO
        else {
            let solution = modInstance[pinmuxReq.name].$solution

            if(solution == undefined || solution.devicePinName == undefined)
                return ""

            // devicePinName is of format PA0 and inputxbarGpio is of format GPIO00_PA0
            if(inputxbarGpio.endsWith(solution.devicePinName)) {
                return ("GPIO = " + modName)
            }
        }
    }
    return ""
}

let config = [
    {
        name        : "inputxbarInput",
        displayName : "XBAR Channel",
        longDescription : 'Selects the X-BAR channel slot that routes the chosen GPIO signal to downstream peripherals. The annotation below each choice lists the IP blocks connected to that slot.',
        hidden      : false,
        default     : inputNumOptions[0].name,
        options     : inputNumOptions,
    },
    {
        name        : "inputxbarGpio",
        displayName : "Input Source",
        longDescription : 'The signal source for this X-BAR input. Select a GPIO pin to route a physical signal, or select LOGIC HIGH/LOW to force a constant logic level on the crossbar input.',
        hidden      : false,
        default     : inputSourceOptions[0].name,
        options     : inputSourceOptions
    },
    {
        name        : "inputxbarSelectedSource",
        displayName : "Used By",
        longDescription : 'Shows the peripheral or module that is consuming this X-BAR input. If no module in the current configuration references the selected GPIO source, this field indicates that the input is unused.',
        hidden      : false,
        default     : "",
        getValue    : (inst) => {
            let modNames = Object.keys(system.modules).sort();
            let pinmuxReqs = []
            for (var modName of modNames)
            {
                let mod = system.modules[modName]
                // For modules with instances
                if(mod.pinmuxRequirements) {
                    for (let modInstance of mod.$instances) {
                        let ret = checkIfPinUsed(mod.pinmuxRequirements, modInstance, modInstance.$name, inst.inputxbarGpio)
                        if(ret != "") {
                            return ret
                        }
                    }
                }
                // For modules with only moduleStatic
                else if(mod.moduleStatic && mod.moduleStatic.pinmuxRequirements) {
                    let ret = checkIfPinUsed(mod.moduleStatic.pinmuxRequirements, mod.$static, mod.displayName, inst.inputxbarGpio)
                    if(ret != "") {
                        return ret
                    }
                }

            }
            return "This source is not used by any module"
        }
    },
    {
        name        : "rawInput",
        displayName : "Enable Raw Input",
        longDescription : 'When enabled, raw input signal from selected pad is used. \nWhen disabled, input signal processed through GPIO module is selected.\nNote : This selection must be common for all XBARs for a specific GPIO.',
        default     : false
    },
    {
        name        : "inputxbarLock",
        displayName : "Input Lock",
        longDescription : 'When enabled, writes to the input source mux register for this channel are ignored. This is a hardware write-protect that cannot be cleared without a device reset.',
        hidden      : false,
        default     : false
    }
]


function onValidate(inst, validation)
{
    var usedInsts = inst.$module.$instances.map(x=>x.inputxbarInput);

    var duplicatesResult = Common.findDuplicates(usedInsts)

    if(duplicatesResult.duplicates.includes(inst.inputxbarInput)) {
        validation.logError(
            "This instance is already in use!", inst, "inputxbarInput");
    }

    let isGpioSource = inst.inputxbarGpio.startsWith("GPIO");

    if(inst.rawInput && !isGpioSource) {
        validation.logError(
            "Raw input can only be enabled when the input source is a GPIO", inst, "rawInput");
    }

    if(isGpioSource) {
        let rawInputMismatch = inst.$module.$instances.some(x =>
            x !== inst && x.inputxbarGpio === inst.inputxbarGpio && x.rawInput !== inst.rawInput);

        if(rawInputMismatch) {
            validation.logError(
                "Raw input must be the same for all XBARs using this GPIO", inst, "rawInput");
        }

        validation.logInfo(
                "The pin must be configured as input", inst, "inputxbarGpio");
    }

    validation.logInfo(connectedPeripherals.get(inst.inputxbarInput), inst, "inputxbarInput");
}


function updateDotDataBase(mod, dataBase) {
    for(let inst of mod.$instances) {
        let xbarName    = inst.inputxbarInput.replace("DL_XBAR_INPUT", "INPUTXBAR")
        let syscfgName  = inst.$name
        let gpioName    = inst.inputxbarGpio.split("_").pop()  // Convert GPIO00_PA0 to PA0

        dataBase.addXBAR(xbarName, syscfgName)
        dataBase.addGPIO(gpioName)
        dataBase.addConnection(gpioName, xbarName)

        // If the input pin is configured in GPIO module, add the connection
        if(inst.inputxbarSelectedSource.includes("GPIO")){
            let syscfgName = inst.inputxbarSelectedSource.split(" = ")[1]
            dataBase.addConnectionNonDirectional(syscfgName, gpioName)
        }
    }
}

var inputxbarModule = {
    displayName: "INPUTXBAR",
    description: "Input X-bar",
    defaultInstanceName: "APP_INPUTXBAR_",
    longDescription: longDescription,

    maxInstances: xbar_options.DL_XBAR_InputNum.length,
    config: config,
    validate:  onValidate,
    templates: {
        configc : "/drivers/inputxbar/"+ soc.getDriverVer("inputxbar") + "/dl_inputxbar_config.c.xdt",
        configh : "/drivers/inputxbar/"+ soc.getDriverVer("inputxbar") + "/dl_inputxbar_config.h.xdt",
        Call: true,
        Reset: true,
        Power: true,
        Pinmux: true,
        Function: true
    },

    updateDotDataBase,

    modules: Common.autoForceModules(["config", "sysctl"]),
};


exports = inputxbarModule;
