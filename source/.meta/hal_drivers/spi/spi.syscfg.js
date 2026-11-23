/*
 *  ======== SPI.syscfg.js ========
 */

"use strict";

let common = system.getScript("/common");
let pinmuxWrapper = system.getScript("/hal_drivers/pinmux/pinmux_wrapper");
let spiPinmux = system.getScript("/hal_drivers/spi/spi_pinmux");

const DEVICE_NAME = common.getSocName();

let halMetaFile = common.getHalMetaFile("spi");

/* SOC - SPI IP name mapping */
const IP_NAME_MAP = {
    "am13e230x": "unicomm",
    "am13e232x": "unicomm",
};

let spiIp = system.getScript("./spi_" + IP_NAME_MAP[DEVICE_NAME]);

let config = [
    common.addNameConfig("SPI", "hal"),
    {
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
    },
    {
        name: "GROUP_BASIC_CLOCK_CONFIG",
        displayName: "Clock Configuration",
        description: "",
        collapsed: true,
        config: [
            ...spiIp.clockConfig,
            {
                name        : "spiClkSourceFreqDisplay",
                displayName : "Clock Source Frequency",
                description : 'SPI Clock Source in Hz',
                getValue    : (inst) => {
                    return (common.getUnitPrefix(inst.spiClkSourceFreq)).str+"Hz";
                },
                default     : "0 Hz",
            },
        ]
    },
    {
        name        : "Mode",
        displayName : "Mode",
        default     : halMetaFile.Spi_Hal_ModeType[0].name,
        options     : halMetaFile.Spi_Hal_ModeType,
        onChange    : (inst, ui) => {
            ui.RxOnly.hidden = (inst.Mode !== "SPI_HAL_MODE_PERIPHERAL");
        }
    },
    {
        name        : "RxOnly",
        displayName : "Rx Only",
        description : "Disable Tx (POCI pin); only applicable in peripheral mode",
        hidden      : true,
        default     : false
    },
    {
        name        : "DataWidth",
        displayName : "Data Width",
        default     : "SPI_HAL_DATA_WIDTH_16",
        options     : halMetaFile.Spi_Hal_DataWidthType
    },
    {
        name        : "FrameFormat",
        displayName : "Frame Format",
        default     : halMetaFile.Spi_Hal_FrameFormatType[0].name,
        options     : halMetaFile.Spi_Hal_FrameFormatType
    },
    {
        name        : "BitOrder",
        displayName : "Bit Order",
        default     : halMetaFile.Spi_Hal_BitOrderType[0].name,
        options     : halMetaFile.Spi_Hal_BitOrderType
    },
    {
        name        : "Parity",
        displayName : "Parity",
        default     : halMetaFile.Spi_Hal_ParityType[0].name,
        options     : halMetaFile.Spi_Hal_ParityType
    },
    {
        name        : "BitRateHz",
        displayName : "Bit Rate (Hz)",
        default     : 500000,
        range       : spiIp.baudRateRange
    },
    {
        name        : "CalculatedBitRate",
        displayName : "Calculated Bit Rate",
        longDescription : "This setting shows the closest calculated bit rates based on the target bit rate. The next available options are shown in drop-down for convenience purposes and can be selected if needed.",
        default     : 0,
        options     : (inst) => spiIp.getActualBitRate(inst),
    },
    {
        name        : "registerInterrupt",
        displayName : "Register Interrupt In The Core",
        default     : false
    },
    {
        name        : "TxDmaChannel",
        displayName : "Tx DMA Channel",
        default: common.getDmaChannelOptions(true)[0].name,
        options: common.getDmaChannelOptions(true),
    },
    {
        name        : "RxDmaChannel",
        displayName : "Rx DMA Channel",
        default: common.getDmaChannelOptions(true)[0].name,
        options: common.getDmaChannelOptions(true),
    },
]

config.push(...pinmuxWrapper.getPinConfigGroup());


function validate(inst, validation) {
    if (spiIp.validate !== undefined) {
        spiIp.validate(inst, validation);
    }

    if (inst.RxDmaChannel !== "None" && inst.RxDmaChannel === inst.TxDmaChannel) {
        validation.logError("Rx DMA Channel and Tx DMA Channel cannot be the same", inst, "TxDmaChannel");
        validation.logError("Rx DMA Channel and Tx DMA Channel cannot be the same", inst, "RxDmaChannel");
    }
}

function moduleInstances(inst)
{
    let components = []
    if(inst.registerInterrupt) {
        components.push(
            {
                moduleName  : "drivers/interrupt",
                name        : "ucInt",
                displayName : "UC Interrupt",
                collapsed   : false,
                requiredArgs : {
                    $name                   : inst.$name + "_INT",
                    pinmuxPeripheral        : true,
                    pinmuxPeripheralIntName : "#_INT"
                },
            }
        )
    }

    spiPinmux.pushPinConfigInstances(inst, components);

    return components
}

/*  ======== getModule ========
 *  Builds the SPI HAL module descriptor.
 *
 *  returns module - the sysconfig module descriptor
 */
function getModule()
{
    return {
        displayName: "SPI",
        description: "SPI HAL Driver",
        defaultInstanceName: "APP_SPI_HAL_",
        longDescription: ``,
        validate: validate,
        config: config,
        pinmuxRequirements: spiPinmux.getPinmuxRequirements,
        modules: common.autoForceModules(["sysctl"]),
        moduleInstances: moduleInstances,
        /* override device-specific templates */
        templates: {
            confighalh: "/hal_drivers/spi/spi_hal_cfg.h.xdt",
            confighalc: "/hal_drivers/spi/spi_hal_cfg.c.xdt",
        },
    };
}

exports = { getModule };
