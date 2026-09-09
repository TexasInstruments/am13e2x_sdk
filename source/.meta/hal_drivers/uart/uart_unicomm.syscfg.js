/*
 *  ======== UART_UNICOMM.syscfg.js ========
 */

"use strict";

const PINMUX_INFO_FLOW_CONTROL_MAP = {
    "am13e230x": {
        ctsPin: ["CTS", "CTS_CS0"],
        rtsPin: ["RTS", "RTS_POCI"]
    },
    "am13e232x": {
        ctsPin: ["CTS", "CTS_CS0"],
        rtsPin: ["RTS", "RTS_POCI"]
    }
};

function getConfig(common, deviceName, halMetaFile)
{
    let driverlibMetaFile = system.getScript("/driverlib/device_driverlib_peripherals/" +
                                             deviceName + "/dl_unicommuart.js");

    let configClk = [
        {
            name: "halDivideRatio",
            displayName: "Clock Divide Ratio",
            description: "Hardware pre-divider applied to halInputClockHz before baud rate generation",
            longDescription: `Hardware CLKDIV pre-divider on halInputClockHz; unrelated to baud-rate oversampling.`,
            default: driverlibMetaFile.DL_UART_CLOCK_DIVIDE_RATIO[0].name,
            options: driverlibMetaFile.DL_UART_CLOCK_DIVIDE_RATIO
        },
        {
            name: "halCalculatedClockSource",
            displayName: "Calculated Clock Source",
            description: "halClkSrc-selected input clock after halDivideRatio is applied -- the actual " +
                "functional clock used for baud rate calculations",
            longDescription: `Read-only preview of halInputClockHz / halDivideRatio, in Hz.`,
            default: "0 Hz",
            getValue: (inst) => {
                let freq = getClockSourceFreq(inst);
                return (common.getUnitPrefix(freq)).str + "Hz";
            }
        }
    ];

    let configFlowCtrl = [
        {
        name: "halFlowControl",
        displayName: "Flow Control",
        default: halMetaFile.Uart_Hal_FlowControlType[0].name,
        options: halMetaFile.Uart_Hal_FlowControlType
        }
    ];

    let advanceConfig = [
        {
            name: "halRxDmaChannelSel",
            displayName: "Rx DMA Channel",
            description: "DMA channel to use for RX; select None to disable DMA for RX",
            default: common.getDmaChannelOptions(true)[0].name,
            options: common.getDmaChannelOptions(true),
        },
        {
            name: "halTxDmaChannelSel",
            displayName: "Tx DMA Channel",
            description: "DMA channel to use for TX; select None to disable DMA for TX",
            default: common.getDmaChannelOptions(true)[0].name,
            options: common.getDmaChannelOptions(true),
        },
        {
            name: "halLoopbackEnable",
            displayName: "Internal Loopback enable",
            default: false
        },
        {
            name: "halRxInterruptTimeoutTicks",
            displayName: "Rx Interrupt Timeout Ticks",
            default: 16
        }
    ];

    return {
        config: {
            configClk,
            configFlowCtrl
        },
        advanceConfig
    };
}

function pinmuxRequirements(inst, deviceName, resources, signalTypes)
{
    let pinmuxInfo = PINMUX_INFO_FLOW_CONTROL_MAP[deviceName];

    let cts = {
        name: "ctsPin",
        displayName: "CTS Pin",
        interfaceNames: pinmuxInfo.ctsPin
    };
    let rts = {
        name: "rtsPin",
        displayName: "RTS Pin",
        interfaceNames: pinmuxInfo.rtsPin
    };

    switch (inst.halFlowControl)
    {
        case 'UART_HAL_FLOWCONTROL_RTS':
            resources.push(rts);
        break;
        case 'UART_HAL_FLOWCONTROL_CTS':
            resources.push(cts);
        break;
        case 'UART_HAL_FLOWCONTROL_RTS_CTS':
            resources.push(rts);
            resources.push(cts);
        break;
    }

    signalTypes.ctsPin = pinmuxInfo.ctsPin;
    signalTypes.rtsPin = pinmuxInfo.rtsPin;
}

function getClockSourceFreq(inst)
{
    let uartClockFreq = 0;

    switch (inst.halClkSrc) {
        case "BUSCLK":
            uartClockFreq = parseFloat(inst.halInputClockHz);
            break;
    }

    return uartClockFreq / inst.halDivideRatio.slice(-1);
}

function getActualBaudRate(inst)
{
    let clockFreq = getClockSourceFreq(inst);
    let baudRate = inst.halBaudRateBps;
    let ovsRate;
    let divisor;

    if ((baudRate * 8) > clockFreq) {
        ovsRate = 3;
        divisor = Math.floor((clockFreq * 64) / (baudRate * 3));
    }
    else if ((baudRate * 16) > clockFreq) {
        ovsRate = 8;
        baudRate = Math.floor(baudRate / 2);
        divisor = (((clockFreq * 8) / baudRate) + 1) / 2;
    }
    else {
        ovsRate = 16;
        divisor = (((clockFreq * 8) / baudRate) + 1) / 2;
    }

    let ibrd = Math.floor(divisor) >> 6;
    let fbrd = Math.floor(divisor) & 0x3F;

    return clockFreq / ovsRate / (ibrd + (fbrd / 64));
}

function validate(inst, validation)
{
    if (inst.halRxDmaChannelSel !== "None" &&
        inst.halRxDmaChannelSel === inst.halTxDmaChannelSel) {
        validation.logError("Rx DMA Channel and Tx DMA Channel cannot be the same", inst, "halTxDmaChannelSel");
        validation.logError("Rx DMA Channel and Tx DMA Channel cannot be the same", inst, "halRxDmaChannelSel");
    }
}

exports = {
    getConfig: getConfig,
    getActualBaudRate: getActualBaudRate,
    getClockSourceFreq: getClockSourceFreq,
    validate: validate,
    pinmuxRequirements: pinmuxRequirements
};
