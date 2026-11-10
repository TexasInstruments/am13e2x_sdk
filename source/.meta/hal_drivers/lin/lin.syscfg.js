/*
 *  ======== LIN.syscfg.js ========
 */

"use strict";

let common = system.getScript("/common");
let pinmuxWrapper = system.getScript("/hal_drivers/pinmux/pinmux_wrapper");
let linPinmux = system.getScript("/hal_drivers/lin/lin_pinmux");

let halMetaFile = common.getHalMetaFile("lin");

/* Limits from Lin_Hal.c (LIN_HAL_MAX_BAUD_RATE_BPS) and the LIN 2.x specification */
const LIN_HAL_MAX_BAUD_RATE_BPS = 115200;
const LIN_SPEC_MAX_BAUD_RATE_BPS = 20000;

let config = [common.addNameConfig("LIN", "hal")];

config.push(
    {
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
    },
    {
        name: "OperatingMode",
        displayName: "Operating Mode",
        description: "Selects whether this LIN node acts as the bus controller or as a target",
        default: halMetaFile.Lin_Hal_ModeType[1].name,
        options: halMetaFile.Lin_Hal_ModeType
    },
    {
        name: "ClkSrc",
        displayName: "Clock Source",
        description: "Selects which clock feeds InputClockHz",
        default: "BUSCLK",
        options: [
            { name: "BUSCLK", displayName: "BUSCLK" },
        ]
    },
    {
        name: "InputClockHz",
        displayName: "Input Clock (Hz)",
        description: "Read-only, ClkSrc-derived LIN peripheral input clock frequency, in Hz",
        longDescription: `Auto-derived from ClkSrc via the SoC clock tree.`,
        default: 0,
        getValue: (inst) => {
            let freq = 0;
            try {
                switch (inst.ClkSrc) {
                    case "BUSCLK":
                        freq = common.getBUSCLKFreq("UNICOMM");
                        break;
                }
            }
            catch (e) {
                // sysctl module not available/solved yet, fall back to 0
            }
            return freq;
        }
    },
    {
        name: "BaudRateBps",
        displayName: "Baud Rate (Bps)",
        description: "LIN bus baud rate, in bits per second",
        default: 19200,
    },
);

config.push(...pinmuxWrapper.getPinConfigGroup());

function moduleInstances(inst)
{
    let components = [];

    linPinmux.pushPinConfigInstances(inst, components);

    return components;
}

function validate(inst, validation)
{
    if ((inst.BaudRateBps < 1) || (inst.BaudRateBps > LIN_HAL_MAX_BAUD_RATE_BPS)) {
        validation.logError("Baud rate must be between 1 and " + LIN_HAL_MAX_BAUD_RATE_BPS + " bps", inst,
            "BaudRateBps");
    }
    else if (inst.BaudRateBps > LIN_SPEC_MAX_BAUD_RATE_BPS) {
        validation.logWarning("Baud rate is above the " + LIN_SPEC_MAX_BAUD_RATE_BPS +
            " bps maximum of the LIN specification", inst, "BaudRateBps");
    }
}

/*  ======== getModule ========
 *  Builds the LIN HAL module descriptor.
 *
 *  returns module - the sysconfig module descriptor
 */
function getModule()
{
    return {
        displayName: "LIN",
        description: "LIN HAL Driver",
        defaultInstanceName: "APP_LIN_HAL_",
        longDescription: ``,
        validate: validate,
        config: config,
        moduleInstances: moduleInstances,
        pinmuxRequirements: linPinmux.getPinmuxRequirements,
        /* override device-specific templates */
        templates: {
            confighalh: "/hal_drivers/lin/lin_hal_cfg.h.xdt",
            confighalc: "/hal_drivers/lin/lin_hal_cfg.c.xdt",
        },
    };
}

exports = { getModule };
