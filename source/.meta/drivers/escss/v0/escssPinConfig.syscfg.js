/*
 * Copyright (c) 2026 Texas Instruments Incorporated - http://www.ti.com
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
 *  ======== escssPinConfig.syscfg.js ========
 *  Digital IOMUX (PINCM) configuration for one ESCSS signal pin. Only the
 *  features taken by DL_GPIO_initPeripheral{Output,Input}FunctionFeatures()
 *  and DL_GPIO_enableHiZ() are offered; GPIO-module features (input filter,
 *  fast-wake, initial value, interrupts) do not apply to a peripheral pin.
 */

"use strict";

/*
 * SysConfig does not run onChange for values seeded through moduleInstances
 * args, so features start hidden and are revealed from Enable Pin
 * Configuration, once Direction is known.
 */
function updateUi(inst, ui) {
    let hideAll = !inst.enableConfig;
    let isInput = (inst.direction === "INPUT");

    ui.internalResistor.hidden = hideAll;
    ui.invert.hidden = hideAll;
    ui.hiZ.hidden = hideAll;
    ui.driveStrength.hidden = hideAll || isInput;
    ui.wakeupLogic.hidden = hideAll || !isInput;
}

function getPinIOStructure(inst) {
    let packagePin = inst.$ownedBy.peripheral[inst.passedResourceName].$solution.packagePinName;

    return system.deviceData.gpio.pinInfo[packagePin].devicePin.pupdStateDuringHHV;
}

let config = [
    {
        name: "direction",
        displayName: "Direction",
        default: "OUTPUT",
        options: [
            { name: "OUTPUT", displayName: "Output" },
            { name: "INPUT", displayName: "Input" },
        ],
        onChange: updateUi,
    },
    {
        name: "ioStructure",
        displayName: "IO Structure",
        description: "Required input/output structure of the pin assigned to this signal",
        longDescription: `
"Any" accepts the pin chosen by the pinmux solver. Any other value reports an
error when the assigned pin has a different IO structure.
        `,
        default: "Any",
        options: [
            { name: "Any" },
            { name: "SD", displayName: "Standard" },
            { name: "SDW", displayName: "Standard with Wake" },
            { name: "HS", displayName: "High-Speed" },
            { name: "HD", displayName: "High-Drive" },
        ],
    },
    {
        name: "enableConfig",
        displayName: "Enable Pin Configuration",
        description: "Configure the Digital IOMUX features of this pin",
        default: false,
        onChange: updateUi,
    },
    {
        name: "FEATURE_GROUP",
        displayName: "Digital IOMUX Features",
        config: [
            {
                name: "internalResistor",
                displayName: "Internal Resistor",
                description: "Optional internal resistor on the pin",
                hidden: true,
                default: "NONE",
                options: [
                    { name: "NONE", displayName: "No Resistor" },
                    { name: "PULL_UP", displayName: "Pull-Up Resistor" },
                    { name: "PULL_DOWN", displayName: "Pull-Down Resistor" },
                ],
            },
            {
                name: "invert",
                displayName: "Invert",
                description: "Invert the input/output",
                hidden: true,
                default: "DISABLE",
                options: [
                    { name: "ENABLE", displayName: "Enabled" },
                    { name: "DISABLE", displayName: "Disabled" },
                ],
            },
            {
                name: "driveStrength",
                displayName: "Drive Strength Control",
                description: "Set drive strength on high-drive and high-speed capable pins",
                hidden: true,
                default: "LOW",
                options: [
                    { name: "LOW", displayName: "Low" },
                    { name: "HIGH", displayName: "High" },
                ],
            },
            {
                name: "hiZ",
                displayName: "High-Impedance",
                description: "Open-drain (Hi-Z) mode; a high output tri-states the pin",
                longDescription: `
Generated as the hiZ argument of DL_GPIO_initPeripheralOutputFunctionFeatures()
for outputs, and as a DL_GPIO_enableHiZ() call for inputs. Offered for both
directions because ESC bus lines such as I2C SCL/SDA are open-drain.
                `,
                hidden: true,
                default: "DISABLE",
                options: [
                    { name: "ENABLE", displayName: "Enabled" },
                    { name: "DISABLE", displayName: "Disabled" },
                ],
            },
            {
                name: "wakeupLogic",
                displayName: "Wakeup Logic",
                longDescription: `
Wakeup Logic allowing a wakeup of the device when either:
* Pin changes to 0
* Pin changes to 1

Only available on Standard with Wake and High-Drive IO structures`,
                hidden: true,
                default: "DISABLE",
                options: [
                    { name: "DISABLE", displayName: "Disabled" },
                    { name: "ON_0", displayName: "Wake when 0" },
                    { name: "ON_1", displayName: "Wake when 1" },
                ],
            },
        ],
    },
    {
        name: "passedResourceName",
        default: "NONE",
        hidden: true,
    },
];

function validatePinmux(inst, validation) {
    let pinIOStructure;

    try {
        pinIOStructure = getPinIOStructure(inst);
    } catch (e) {
        pinIOStructure = undefined;
    }

    if (pinIOStructure !== undefined) {
        let sdMatch = (inst.ioStructure === "SD") && (pinIOStructure === "SDL");

        if ((inst.ioStructure !== "Any") && (pinIOStructure !== inst.ioStructure) && !sdMatch) {
            validation.logError("Assigned pin has IO structure " + pinIOStructure, inst, "ioStructure");
        }
        if (inst.enableConfig && (inst.direction === "OUTPUT") && (inst.driveStrength === "HIGH") &&
            (pinIOStructure.match(/HD|HS/) === null)) {
            validation.logError("Drive Strength not possible on selected IO Structure", inst, "driveStrength");
        }
        if (inst.enableConfig && (inst.direction === "INPUT") && (inst.wakeupLogic !== "DISABLE") &&
            (pinIOStructure.match(/SDW|HD/) === null)) {
            validation.logError("Wakeup Logic only valid on Standard with Wake or High-Drive", inst, "wakeupLogic");
        }
    }
}

exports = {
    name: "escssPinConfig",
    displayName: "ESC Pin",
    config: config,
    validatePinmux: validatePinmux,
};
