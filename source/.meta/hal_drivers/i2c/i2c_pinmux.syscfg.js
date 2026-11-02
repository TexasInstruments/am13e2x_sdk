"use strict";

let common = system.getScript("/common");
let pinmuxCodegen = system.getScript("/hal_drivers/pinmux/pinmux_codegen");
let soc = system.getScript(`/soc/${common.getSocName()}/hal_drivers`);

const PIN_DIRECTION = (soc.getHalPinmuxBackend() === "GPIO_HAL") ? "IN_OUT" : "INPUT";
const OPEN_DRAIN = (soc.getHalPinmuxBackend() !== "GPIO_HAL");

const PIN_SPECS = {
    sdaPin: {
        resourceName: "sdaPin",
        pinName: "SDA",
        pinDisplayName: "SDA Pin",
        direction: PIN_DIRECTION,
        openDrain: OPEN_DRAIN,
    },
    sclPin: {
        resourceName: "sclPin",
        pinName: "SCL",
        pinDisplayName: "SCL Pin",
        direction: PIN_DIRECTION,
        openDrain: OPEN_DRAIN,
    }
};

function getPinmuxPins(inst)
{
    return pinmuxCodegen.getPinmuxPins(inst, common.getPinmuxInfo("i2c").interfaceNames, PIN_SPECS);
}

function pushPinConfigInstances(inst, components)
{
    pinmuxCodegen.pushPinConfigInstances(inst, components, common.getPinmuxInfo("i2c").interfaceNames, PIN_SPECS);
}

function getPinmuxRequirements(inst, isWakeupSS)
{
    let pinmuxInfo = isWakeupSS ? common.getPinmuxInfo("i2c").wakeupSS : common.getPinmuxInfo("i2c");
    let pinmux = pinmuxCodegen.getPinmuxRequirements(inst, pinmuxInfo, PIN_SPECS);

    return [{
        name: "peripheral",
        displayName: "I2C Peripheral",
        interfaceName: pinmux.interfaceName,
        resources: pinmux.resources,
        signalTypes: pinmux.signalTypes
    }];
}

exports = {
    getPinmuxPins,
    pushPinConfigInstances,
    getPinmuxRequirements
};
