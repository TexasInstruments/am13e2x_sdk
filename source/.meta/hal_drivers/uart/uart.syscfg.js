/*
 *  ======== UART.syscfg.js ========
 */

"use strict";

let common = system.getScript("/common");

const DEVICE_NAME = common.getSocName();

let halMetaFile = system.getScript("../../../source/hal/.meta/device_hal_peripherals/"+ DEVICE_NAME +"/uart_hal.js");

/* SOC - UART IP name mapping */
const IP_NAME_MAP = {
    "am13e230x": "unicomm",
    "am13e232x": "unicomm",
    "am2cx": "dwc",
};

let uartIp = system.getScript("./uart_" + IP_NAME_MAP[DEVICE_NAME]);

const PINMUX_INFO_MAP = {
    "am13e230x": {
        txPin: ["TX_SDA", "TX_SDA_PICO"],
        rxPin: ["RX_SCL", "RX_SCL_SCLK"],
        interfaceName: "UCx"
    },
    "am13e232x": {
        txPin: ["TX_SDA", "TX_SDA_PICO"],
        rxPin: ["RX_SCL", "RX_SCL_SCLK"],
        interfaceName: "UCx"
    },
    "am2cx": {
        txPin: ["UART#TX"],
        rxPin: ["UART#RX"],
        interfaceName: "UART",
        wakeupSS: {
            txPin: ["LPD_B_UART#TX"],
            rxPin: ["LPD_B_UART#RX"],
            interfaceName: "LPD_B_UART"
        }
    }
};

const PINMUX_INFO = PINMUX_INFO_MAP[DEVICE_NAME];

/** SOC - Clock Tree Support
 * TODO: Remove conditional logic based on this once clockTree support is added */
const HAS_CLOCK_TREE_SUPPORT = common.isClockTreeSupported();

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

if (HAS_CLOCK_TREE_SUPPORT) {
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
            return Math.round(baud) + " bps";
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

config.push(...ipConfig.config.configFlowCtrl);

let advanceConfig = [];

advanceConfig.push(...ipConfig.advanceConfig);

config.push({
    name: "AdvanceConfig",
    displayName: "Advance Config",
    config: advanceConfig
});


function validate(inst, validation) {
    if (uartIp.validate !== undefined) {
        uartIp.validate(inst, validation);
    }
}

/*  ======== pinmuxRequirements ========
 *  Returns the peripheral pin requirements for the specified instance.
 *  This resolves RX/TX pins directly on this HAL module instance and
 *  delegates any IP-specific pin requirements to the selected IP module.
 *
 *  param inst       - a fully configured module instance
 *  param isWakeupSS - when true, resolves pins against the Wakeup Domain interface
 *                     instead of the standard (main domain) UART interface
 *
 *  returns req[] - an array of pin requirements needed by inst
 */
function pinmuxRequirements(inst, isWakeupSS)
{
    let pinmuxInfo = isWakeupSS ? PINMUX_INFO.wakeupSS : PINMUX_INFO;

    let tx = {
        name              : "txPin",  /* config script name */
        displayName       : "TX Pin", /* GUI name */
        interfaceNames    : pinmuxInfo.txPin
    };
    let rx = {
        name              : "rxPin",
        displayName       : "RX Pin",
        interfaceNames    : pinmuxInfo.rxPin
    };

    let resources = [rx, tx];

    let signalTypes = {
        txPin     : pinmuxInfo.txPin,
        rxPin     : pinmuxInfo.rxPin
    };

    if (uartIp.pinmuxRequirements !== undefined) {
        uartIp.pinmuxRequirements(inst, DEVICE_NAME, resources, signalTypes);
    }

    let uart = {
        name          : "peripheral",
        displayName   : "UART Peripheral",
        interfaceName : pinmuxInfo.interfaceName,
        resources     : resources,
        signalTypes   : signalTypes
    };

    return [uart];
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
        pinmuxRequirements: (inst) => pinmuxRequirements(inst, isWakeupSS),
        /* override device-specific templates */
        templates: {
            confighalh: "/hal_drivers/uart/uart_hal_cfg.h.xdt",
            confighalc: "/hal_drivers/uart/uart_hal_cfg.c.xdt",
        },
    };
}

exports = { getModule };
