"use strict";

let common = system.getScript("/common");
let pinmuxCodegen = system.getScript("/hal_drivers/pinmux/pinmux_codegen");


function isPeripheralMode(inst)
{
    return inst.Mode === "SPI_HAL_MODE_PERIPHERAL";
}

const PIN_SPECS = {
    sclkPin: {
        resourceName: "sclkPin",
        pinName: "SCLK",
        pinDisplayName: "SPI SCLK (Clock)",
        direction: (inst) => isPeripheralMode(inst) ? "INPUT" : "OUTPUT",
    },
    mosiPin: {
        resourceName: "mosiPin",
        pinName: "MOSI",
        pinDisplayName: "SPI PICO (Peripheral In, Controller Out)",
        direction: (inst) => isPeripheralMode(inst) ? "INPUT" : "OUTPUT",
    },
    misoPin: {
        resourceName: "misoPin",
        pinName: "MISO",
        pinDisplayName: "SPI POCI (Peripheral Out, Controller In)",
        direction: (inst) => isPeripheralMode(inst) ? "OUTPUT" : "INPUT",
        condition: (inst) => !(isPeripheralMode(inst) && inst.RxOnly)
    },
    cs0Pin: {
        resourceName: "cs0Pin",
        pinName: "CS0",
        pinDisplayName: "SPI CS0 (Chip Select 0)",
        direction: (inst) => isPeripheralMode(inst) ? "INPUT" : "OUTPUT",
        condition: (inst) => !inst.FrameFormat.includes("3WIRE")
    }
};

function getPinmuxPins(inst)
{
    return pinmuxCodegen.getPinmuxPins(inst, common.getPinmuxInfo("spi").interfaceNames, PIN_SPECS);
}

function pushPinConfigInstances(inst, components)
{
    pinmuxCodegen.pushPinConfigInstances(inst, components, common.getPinmuxInfo("spi").interfaceNames, PIN_SPECS);
}

function getPinmuxRequirements(inst)
{
    let pinmuxInfo = common.getPinmuxInfo("spi");
    let pinmux = pinmuxCodegen.getPinmuxRequirements(inst, pinmuxInfo, PIN_SPECS);

    return [{
        name: "peripheral",
        displayName: "SPI Peripheral",
        interfaceName: pinmux.interfaceName,
        resources: pinmux.resources,
        signalTypes: pinmux.signalTypes,
        filter: common.spiInstanceFilter
    }];
}

exports = {
    getPinmuxPins,
    pushPinConfigInstances,
    getPinmuxRequirements
};
