/*
 *  ======== UART.syscfg.js ========
 */

"use strict";

let common = system.getScript("/common");
let pinmuxWrapper = system.getScript("/hal_drivers/pinmux/pinmux_wrapper");
let uartPinmux = system.getScript("/hal_drivers/uart/uart_pinmux");

const DEVICE_NAME = common.getSocName();

let halMetaFile = common.getHalMetaFile("uart");

let uartIp = system.getScript("./uart_" + common.getHalIpName("uart"));

let ipConfig = uartIp.getConfig(common, DEVICE_NAME, halMetaFile);

let config = [common.addNameConfig("UART", "hal")];

    config.push({
        name: "halSelectedInstance",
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

if (common.getBUSCLKFreq !== undefined) {
    config.push({
        name: "halClkSrc",
        displayName: "Clock Source",
        description: "Selects which clock feeds halInputClockHz",
        /* append more { name, displayName } options here directly when the device supports them */
        default: "BUSCLK",
        options: [
            { name: "BUSCLK", displayName: "BUSCLK" },
        ]
    },
    {
        name: "halInputClockHz",
        displayName: "Input Clock (Hz)",
        description: "Read-only, halClkSrc-derived undivided UART peripheral input clock frequency, in Hz",
        longDescription: `Auto-derived from halClkSrc via the SoC clock tree; feeds the IP-specific baud-rate logic.`,
        default: 0,
        getValue: (inst) => {
            let freq = 0;
            try {
                switch (inst.halClkSrc) {
                    case "BUSCLK":
                        freq = common.getBUSCLKFreq("UART");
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
    config.push({
        name: "halInputClockHz",
        displayName: "Input Clock (Hz)",
        description: "Enter the UART peripheral input clock frequency, in Hz",
        default: 10000000
    });
}

config.push(...ipConfig.config.configClk);

config.push(
    {
        name: "halBaudRateBps",
        displayName: "Baud Rate (Bps)",
        default: 115200,
    },
    {
        name: "halCalculatedBaudRate",
        displayName: "Calculated Baud Rate",
        description: "Read-only preview of the actual baud rate the hardware will generate for halBaudRateBps",
        longDescription: `Based on actual baud rate computation logic of IBRD/FBRD divisor rounding, with oversampling.`,
        default: "0 bps",
        getValue: (inst) => {
            let baud = uartIp.getActualBaudRate(inst);
            let diffPercent = (baud - inst.halBaudRateBps) / inst.halBaudRateBps * 100;
            return Math.round(baud) + " bps (" + diffPercent.toFixed(2) + "% diff)";
        }
    },
    {
        name: "halParity",
        displayName: "Parity",
        default: halMetaFile.Uart_Hal_ParityType[0].name,
        options: halMetaFile.Uart_Hal_ParityType
    },
    {
        name: "halWordLength",
        displayName: "WordLength",
        default: halMetaFile.Uart_Hal_DataSizeType[3].name,
        options: halMetaFile.Uart_Hal_DataSizeType
    },
    {
        name: "halStopBits",
        displayName: "StopBits",
        default: halMetaFile.Uart_Hal_StopBitsType[0].name,
        options: halMetaFile.Uart_Hal_StopBitsType
    },
);

let advanceConfig = [];

advanceConfig.push(...ipConfig.advanceConfig);

config.push({
    name: "AdvanceConfig",
    displayName: "Advance Config",
    config: advanceConfig
});

config.push(...pinmuxWrapper.getPinConfigGroup());

function moduleInstances(inst)
{
    let components = [];

    uartPinmux.pushPinConfigInstances(inst, components);

    return components;
}

function validate(inst, validation) {
    if (uartIp.validate !== undefined) {
        uartIp.validate(inst, validation);
    }
}


/*  ======== getModule ========
 *  Builds the UART HAL module descriptor.
 *
 *  param isWakeupSS - when true resolves pins against the Wakeup Domain interface
 *                     instead of the standard (main domain) UART interface
 *
 *  returns module - the sysconfig module descriptor
 */
function getModule(isWakeupSS = false)
{
    return {
        displayName: isWakeupSS ? "UART (Wakeup Domain)" : "UART",
        description: "UART HAL Driver",
        defaultInstanceName: isWakeupSS ? "APP_UART_WKUP_HAL_" : "APP_UART_HAL_",
        longDescription: ``,
        validate: validate,
        config: config,
        moduleInstances: moduleInstances,
        pinmuxRequirements: (inst) => uartPinmux.getPinmuxRequirements(inst, isWakeupSS),
        /* override device-specific templates */
        templates: {
            confighalh: "/hal_drivers/uart/uart_hal_cfg.h.xdt",
            confighalc: "/hal_drivers/uart/uart_hal_cfg.c.xdt",
        },
    };
}

exports = { getModule };
