/*
 *  ======== UART.syscfg.js ========
 */

"use strict";

let common = system.getScript("/common");
let halMetaFile = system.getScript("../../../source/hal/.meta/device_hal_peripherals/"+ common.getSocName() +"/uart_hal.js");
let driverlibMetaFile = system.getScript("/driverlib/device_driverlib_peripherals/" + common.getSocName() + "/dl_unicommuart.js");
let cpuInterrupts = system.getScript(`/driverlib/device_driverlib_peripherals/${common.getSocName()}/interrupt_map.js`);
let socCommon = system.getScript(`/soc/${common.getSocName()}/common`);

function getDmaChannelOptions() {
    let channels = [{name:"None"}];
    let dmaInfo = common.getDmaInstancesList();

    if(!!dmaInfo)
    {
        for(let inst = 0; inst < dmaInfo.length; inst++)
        {
            for(let ch = 0; ch < dmaInfo[inst].channelCount; ch++)
            {
                channels.push({name:`${dmaInfo[inst].name}_CH${ch}`});
            }
        }
    }

    return channels;
}

const DMA_CHANNELS_LIST = getDmaChannelOptions();

let config = [
    common.addNameConfig("UART", "hal"),
    {
        name: "halSelectedInstance",
        displayName: "Selected Peripheral",
        default: "",
        longDescription: `Refer to the PinMux section for peripheral selection. Chosen instance name is not indicative of active peripheral.`,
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
        name: "halClkSrc",
        displayName: "Clock Source",
        description: "Selects which clock feeds halInputClockHz",
        /* append more { name, displayName } options here directly when the device supports them -- no driverlib changes needed */
        default: "BUSCLK",
        options: [
            { name: "BUSCLK", displayName: "BUSCLK" },
        ]
    },
    {
        name: "halInputClockHz",
        displayName: "Input Clock (Hz)",
        description: "Read-only, halClkSrc-derived undivided UART peripheral input clock frequency, in Hz",
        longDescription: `Auto-derived from halClkSrc via the SoC clock tree; feeds halDivideRatio -- see halCalculatedClockSource for the resulting functional clock.`,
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
    },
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
        description: "halClkSrc-selected input clock after halDivideRatio is applied -- the actual "
            + "functional clock used for baud rate calculations",
        longDescription: `Read-only preview of halInputClockHz / halDivideRatio, in Hz.`,
        default: "0 Hz",
        getValue: (inst) => {
            let freq = getHalUARTClockSourceFreq(inst);
            return (common.getUnitPrefix(freq)).str + "Hz";
        }
    },
    {
        name: "halBaudRateBps",
        displayName: "Baud Rate (Bps)",
        default: 115200,
    },
    {
        name: "halCalculatedBaudRate",
        displayName: "Calculated Baud Rate",
        description: "Read-only preview of the actual baud rate the hardware will generate for halBaudRateBps",
        longDescription: `Mirrors DL_UART_configBaudRate's IBRD/FBRD divisor rounding, with oversampling auto-selected the same way.`,
        default: "0 bps",
        getValue: (inst) => {
            let baud = getHalUARTActualBaudRate(inst);
            return Math.round(baud) + " bps";
        }
    },
    {
        name: "halFlowControl",
        displayName: "Flow Control",
        default: halMetaFile.Uart_Hal_FlowControlType[0].name,
        options: halMetaFile.Uart_Hal_FlowControlType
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
    {
        name: "AdvanceConfig",
        displayName: "Advance Config",
        config: [
            {
                name: "halUserArgsPtr",
                displayName: "User Arguments",
                longDescription: `
Enter the name of the structure. This field is treated as a string and will
be copy pasted as it is.
        `,
                default: ""
            },
            {
                name: "halRxDmaChannelSel",
                displayName: "Rx DMA Channel",
                description: "DMA channel to use for RX; select None to disable DMA for RX",
                default: DMA_CHANNELS_LIST[0].name,
                options: DMA_CHANNELS_LIST,
            },

            {
                name: "halTxDmaChannelSel",
                displayName: "Tx DMA Channel",
                description: "DMA channel to use for TX; select None to disable DMA for TX",
                default: DMA_CHANNELS_LIST[0].name,
                options: DMA_CHANNELS_LIST,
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
            },
        ]
    }
];

/*  ======== getHalUARTClockSourceFreq ========
 *  Returns halClkSrc's frequency / halDivideRatio (Hz), the post-divide
 *  clock actually used for baud rate generation (divide ratio is a CLKDIV
 *  pre-divider, unrelated to baud-rate oversampling).
 */
function getHalUARTClockSourceFreq(inst)
{
    let uartClockFreq = 0;

    switch (inst.halClkSrc) {
        case "BUSCLK":
            uartClockFreq = parseFloat(inst.halInputClockHz);
            break;
    }

    return uartClockFreq / inst.halDivideRatio.slice(-1);
}

/*  ======== getHalUARTActualBaudRate ========
 *  Mirrors DL_UART_configBaudRate: picks oversampling (3x/8x/16x) based on
 *  clockFreq vs. halBaudRateBps, computes the rounded IBRD.FBRD divisor,
 *  then re-derives the actual achievable baud rate from that divisor.
 */
function getHalUARTActualBaudRate(inst)
{
    let clockFreq = getHalUARTClockSourceFreq(inst);
    let baudRate = inst.halBaudRateBps;
    let ovsRate;
    let divisor;

    if ((baudRate * 8) > clockFreq) {
        ovsRate = 3;
        /* C's uint32 (1/2) truncates to 0, so only the truncated division remains */
        divisor = Math.floor((clockFreq * 64) / (baudRate * 3));
    }
    else if ((baudRate * 16) > clockFreq) {
        ovsRate = 8;
        baudRate = Math.floor(baudRate / 2); /* uint32 division truncates */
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

function validate(inst, validation) {
    if (inst.halRxDmaChannelSel !== "None" && inst.halRxDmaChannelSel === inst.halTxDmaChannelSel) {
        validation.logError("Rx DMA Channel and Tx DMA Channel cannot be the same", inst, "halTxDmaChannelSel");
        validation.logError("Rx DMA Channel and Tx DMA Channel cannot be the same", inst, "halRxDmaChannelSel");
    }
}

/*  ======== pinmuxRequirements ========
 *  Returns peripheral pin requirements of the specified instance.
 *  This resolves RX/TX (and CTS/RTS, when flow control is enabled) pins
 *  directly on this HAL module instance, without depending on the
 *  lower-level driverlib UART module.
 *
 *  param inst    - a fully configured module instance
 *
 *  returns req[] - an array of pin requirements needed by inst
 */
function pinmuxRequirements(inst)
{
    let tx = {
        name              : "txPin",  /* config script name */
        displayName       : "TX Pin", /* GUI name */
        interfaceNames    : ["TX_SDA", "TX_SDA_PICO"]   /* pinmux tool name */
    };

    let rx = {
        name              : "rxPin",
        displayName       : "RX Pin",
        interfaceNames    : ["RX_SCL", "RX_SCL_SCLK"]
    };

    let cts = {
        name              : "ctsPin",
        displayName       : "CTS Pin",
        interfaceNames    : ["CTS", "CTS_CS0"]
    };

    let rts = {
        name              : "rtsPin",
        displayName       : "RTS Pin",
        interfaceNames    : ["RTS", "RTS_POCI"]
    };

    /* HAL UART is always bidirectional, so RX and TX are always required */
    let resources = [rx, tx];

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

    let uart = {
        name          : "peripheral",
        displayName   : "UART Peripheral",
        interfaceName : "UCx",
        resources     : resources,
        signalTypes   : {
            txPin     : ['TX_SDA', 'TX_SDA_PICO'],
            rxPin     : ['RX_SCL', 'RX_SCL_SCLK'],
            ctsPin    : ['CTS', 'CTS_CS0'],
            rtsPin    : ['RTS', 'RTS_POCI']
        }
    };
    return [uart];
}

let uart_module = {
    displayName: "UART",
    description: "UART HAL Driver",
    defaultInstanceName: "APP_UART_HAL_",
    longDescription: ``,
    validate: validate,
    config: config,
    pinmuxRequirements: pinmuxRequirements,
    /* override device-specific templates */
    templates: {
        confighalh: "/hal_drivers/uart/uart_hal_cfg.h.xdt",
        confighalc: "/hal_drivers/uart/uart_hal_cfg.c.xdt",
    },
};

exports = uart_module;
