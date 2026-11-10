"use strict";

let common = system.getScript("/common");
let pinmuxCodegen = system.getScript("/hal_drivers/pinmux/pinmux_codegen");

const PIN_SPECS = {
    txPin: {
        resourceName: "txPin",
        pinName: "TX",
        pinDisplayName: "TX Pin",
        direction: "OUTPUT",
    },
    rxPin: {
        resourceName: "rxPin",
        pinName: "RX",
        pinDisplayName: "RX Pin",
        direction: "INPUT",
    },
};

function getPinmuxPins(inst)
{
    return pinmuxCodegen.getPinmuxPins(inst, common.getPinmuxInfo("lin").interfaceNames, PIN_SPECS);
}

function pushPinConfigInstances(inst, components)
{
    pinmuxCodegen.pushPinConfigInstances(inst, components, common.getPinmuxInfo("lin").interfaceNames, PIN_SPECS);
}

function getPinmuxRequirements(inst)
{
    let pinmuxInfo = common.getPinmuxInfo("lin");
    let pinmux = pinmuxCodegen.getPinmuxRequirements(inst, pinmuxInfo, PIN_SPECS);

    return [{
        name: "peripheral",
        displayName: "LIN Peripheral",
        interfaceName: pinmux.interfaceName,
        resources: pinmux.resources,
        signalTypes: pinmux.signalTypes,
        /* LIN is supported only on a subset of Unicomm instances */
        filter: common.linInstanceFilter
    }];
}

exports = {
    getPinmuxPins,
    pushPinConfigInstances,
    getPinmuxRequirements
};
