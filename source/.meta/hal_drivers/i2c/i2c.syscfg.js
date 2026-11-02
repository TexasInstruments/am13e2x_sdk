/*
 *  ======== I2C.syscfg.js ========
 */

"use strict";

let common = system.getScript("/common");
let pinmuxWrapper = system.getScript("/hal_drivers/pinmux/pinmux_wrapper");
let i2cPinmux = system.getScript("/hal_drivers/i2c/i2c_pinmux");

const DEVICE_NAME = common.getSocName();

let halMetaFile = common.getHalMetaFile("i2c");

let i2cIp = system.getScript("./i2c_" + common.getHalIpName("i2c"));

let ipConfig = i2cIp.getConfig(common, DEVICE_NAME, halMetaFile);

let config = [common.addNameConfig("I2C", "hal")];

config.push({
    name: "SelectedInstance",
    displayName: "Selected Peripheral",
    default: "",
    longDescription: `Refer to the PinMux section for peripheral selection.`,
    getValue: (inst) => {
        let solution = "";
        try {
            solution = inst.peripheral.$solution.peripheralName;
        }
        catch (e) {
            // do nothing
        }
        return solution;
    }
});

config.push({
    name: "OperationMode",
    displayName: "Operation Mode",
    description: "Selects whether the I2C instance operates as Controller or Target",
    longDescription: `I2C Controller and Target modes share the same hardware operating-mode
select, so only one mode can be active on a given instance at a time.`,
    default: "CONTROLLER",
    options: [
        { name: "CONTROLLER", displayName: "Controller" },
        { name: "TARGET", displayName: "Target" }
    ],
    onChange: (inst, ui) => {
        updateModeVisibility(inst, ui);
    }
});

let targetConfig = [
    {
        name: "OwnAddress",
        displayName: "Own Address",
        description: "The device will respond to this address",
        longDescription: `The target address must be defined without the R/W bit, in either 7-bit or
10-bit format, depending on AddressingMode.`,
        displayFormat: "hex",
        isInteger: true,
        range: [0, 0x3FF],
        default: 0x55
    },
    ...ipConfig.targetConfig,
];

let controllerConfig = [
    {
        name: "ControllerSpeed",
        displayName: "Speed",
        description: "I2C bus speed used when operating as Controller",
        default: halMetaFile.I2c_Hal_SpeedType[0].name,
        options: halMetaFile.I2c_Hal_SpeedType,
        onChange: (inst, ui) => {
            updateModeVisibility(inst, ui);
        }
    },
];

if (common.getBUSCLKFreq !== undefined) {
    controllerConfig.push({
        name: "ClkSrc",
        displayName: "Clock Source",
        description: "Selects which clock feeds InputClockFreqHz",
        /* append more { name, displayName } options here directly when the device supports them */
        default: "BUSCLK",
        options: [
            { name: "BUSCLK", displayName: "BUSCLK" },
        ]
    },
    {
        name: "InputClockFreqHz",
        displayName: "Input Clock (Hz)",
        description: "Read-only, ClkSrc-derived undivided I2C peripheral input clock frequency, in Hz",
        longDescription: `Auto-derived from ClkSrc via the SoC clock tree. Only used in Controller mode.`,
        default: 0,
        getValue: (inst) => {
            let freq = 0;
            try {
                switch (inst.ClkSrc) {
                    case "BUSCLK":
                        freq = common.getBUSCLKFreq("I2C");
                        break;
                }
            }
            catch (e) {
                // sysctl module not available/solved yet, fall back to 0
            }
            return freq;
        }
    });
}
else {
    controllerConfig.push({
        name: "InputClockFreqHz",
        displayName: "Input Clock (Hz)",
        description: "Enter the I2C peripheral input clock frequency, in Hz",
        longDescription: `Only used in Controller mode.`,
        default: 100000000 // 100 MHz
    });
}

controllerConfig.push(...ipConfig.controllerConfigClk);
controllerConfig.push(...ipConfig.controllerConfig);

let controllerAdvanceConfig = [];

controllerAdvanceConfig.push(...ipConfig.controllerAdvanceConfig);

controllerConfig.push({
    name: "ControllerAdvanceConfig",
    displayName: "Advance Config",
    config: controllerAdvanceConfig
});

let targetAdvanceConfig = [];

targetAdvanceConfig.push(...ipConfig.targetAdvanceConfig.map((field) => ({ hidden: true, ...field })));

targetConfig.push({
    name: "TargetAdvanceConfig",
    displayName: "Advance Config",
    config: targetAdvanceConfig
});

config.push({
    name: "Target",
    displayName: "Target Config",
    collapsed: false,
    /* OperationMode defaults to CONTROLLER, so Target fields start hidden until updateModeVisibility
     * runs on an OperationMode change; each field's static default must match that initial state. */
    config: targetConfig.map((field) => (field.config !== undefined) ? field : { hidden: true, ...field })
});

config.push({
    name: "Controller",
    displayName: "Controller Config",
    collapsed: false,
    config: controllerConfig
});

config.push(...pinmuxWrapper.getPinConfigGroup());

function updateModeVisibility(inst, ui) {
    let isController = (inst.OperationMode === "CONTROLLER");

    common.setConfigGroupHidden(targetConfig, ui, isController);
    common.setConfigGroupHidden(controllerConfig, ui, !isController);

    if (i2cIp.updateVisibility !== undefined) {
        i2cIp.updateVisibility(inst, ui);
    }
}

function moduleInstances(inst)
{
    let components = [];

    i2cPinmux.pushPinConfigInstances(inst, components);

    return components;
}

function validate(inst, validation) {
    if (i2cIp.validate !== undefined) {
        i2cIp.validate(inst, validation);
    }
}

/*  ======== getModule ========
 *  Builds the I2C HAL module descriptor.
 *
 *  param isWakeupSS - when true resolves pins against the Wakeup Domain interface
 *                     instead of the standard (main domain) I2C interface
 *
 *  returns module - the sysconfig module descriptor
 */
function getModule(isWakeupSS = false)
{
    return {
        displayName: isWakeupSS ? "I2C (Wakeup Domain)" : "I2C",
        description: "I2C HAL Driver",
        defaultInstanceName: isWakeupSS ? "APP_I2C_WKUP_HAL_" : "APP_I2C_HAL_",
        longDescription: ``,
        config: config,
        validate: validate,
        moduleInstances: moduleInstances,
        pinmuxRequirements: (inst) => i2cPinmux.getPinmuxRequirements(inst, isWakeupSS),
        /* override device-specific templates */
        templates: {
            confighalh: "/hal_drivers/i2c/i2c_hal_cfg.h.xdt",
            confighalc: "/hal_drivers/i2c/i2c_hal_cfg.c.xdt",
        },
    };
}

exports = { getModule };
