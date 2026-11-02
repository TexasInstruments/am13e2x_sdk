/*
 *  ======== UART_UNICOMM.syscfg.js ========
 */

"use strict";

function getConfig(common, deviceName, halMetaFile)
{
    let driverlibMetaFile = system.getScript("/driverlib/device_driverlib_peripherals/" +
                                             deviceName + "/dl_unicommuart.js");

    let configClk = [
        {
            name: "DivideRatio",
            displayName: "Clock Divide Ratio",
            description: "Hardware pre-divider applied to InputClockHz before baud rate generation",
            longDescription: `Hardware CLKDIV pre-divider on InputClockHz; unrelated to baud-rate oversampling.`,
            default: driverlibMetaFile.DL_UART_CLOCK_DIVIDE_RATIO[0].name,
            options: driverlibMetaFile.DL_UART_CLOCK_DIVIDE_RATIO
        },
        {
            name: "CalculatedClockSource",
            displayName: "Calculated Clock Source",
            description: "ClkSrc-selected input clock after DivideRatio is applied -- the actual " +
                "functional clock used for baud rate calculations",
            longDescription: `Read-only preview of InputClockHz / DivideRatio, in Hz.`,
            default: "0 Hz",
            getValue: (inst) => {
                let freq = getClockSourceFreq(inst);
                return (common.getUnitPrefix(freq)).str + "Hz";
            }
        }
    ];

    let advanceConfig = [
        {
            name: "RxDmaChannelSel",
            displayName: "Rx DMA Channel",
            description: "DMA channel to use for RX; select None to disable DMA for RX",
            default: common.getDmaChannelOptions(true)[0].name,
            options: common.getDmaChannelOptions(true),
        },
        {
            name: "TxDmaChannelSel",
            displayName: "Tx DMA Channel",
            description: "DMA channel to use for TX; select None to disable DMA for TX",
            default: common.getDmaChannelOptions(true)[0].name,
            options: common.getDmaChannelOptions(true),
        },
        {
            name: "LoopbackEnable",
            displayName: "Internal Loopback Enable",
            default: false
        },
        {
            name: "RxInterruptTimeoutTicks",
            displayName: "Rx Interrupt Timeout Ticks",
            default: 16
        }
    ];

    return {
        config: {
            configClk
        },
        advanceConfig
    };
}

function getClockSourceFreq(inst)
{
    let uartClockFreq = 0;

    switch (inst.ClkSrc) {
        case "BUSCLK":
            uartClockFreq = parseFloat(inst.InputClockHz);
            break;
    }

    return uartClockFreq / inst.DivideRatio.slice(-1);
}

function getActualBaudRate(inst)
{
    let clockFreq = getClockSourceFreq(inst);
    let baudRate = inst.BaudRateBps;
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
    if (inst.RxDmaChannelSel !== "None" &&
        inst.RxDmaChannelSel === inst.TxDmaChannelSel) {
        validation.logError("Rx DMA Channel and Tx DMA Channel cannot be the same", inst, "TxDmaChannelSel");
        validation.logError("Rx DMA Channel and Tx DMA Channel cannot be the same", inst, "RxDmaChannelSel");
    }
}

exports = {
    getConfig: getConfig,
    getActualBaudRate: getActualBaudRate,
    getClockSourceFreq: getClockSourceFreq,
    validate: validate,
};
