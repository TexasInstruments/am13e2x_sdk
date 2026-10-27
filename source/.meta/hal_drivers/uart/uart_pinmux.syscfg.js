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
    rtsPin: {
        resourceName: "rtsPin",
        pinName: "RTS",
        pinDisplayName: "RTS Pin",
        direction: "OUTPUT",
        condition: (inst) => inst.halFlowControl === "UART_HAL_FLOWCONTROL_RTS" ||
                             inst.halFlowControl === "UART_HAL_FLOWCONTROL_RTS_CTS"
    },
    ctsPin: {
        resourceName: "ctsPin",
        pinName: "CTS",
        pinDisplayName: "CTS Pin",
        direction: "INPUT",
        condition: (inst) => inst.halFlowControl === "UART_HAL_FLOWCONTROL_CTS" ||
                             inst.halFlowControl === "UART_HAL_FLOWCONTROL_RTS_CTS"
    }
};

function getPinmuxPins(inst)
{
    return pinmuxCodegen.getPinmuxPins(inst, common.getPinmuxInfo("uart").interfaceNames, PIN_SPECS);
}

function pushPinConfigInstances(inst, components)
{
    pinmuxCodegen.pushPinConfigInstances(inst, components, common.getPinmuxInfo("uart").interfaceNames, PIN_SPECS);
}

function getPinmuxRequirements(inst, isWakeupSS)
{
    let pinmuxInfo = isWakeupSS ? common.getPinmuxInfo("uart").wakeupSS : common.getPinmuxInfo("uart");
    let pinmux = pinmuxCodegen.getPinmuxRequirements(inst, pinmuxInfo, PIN_SPECS);

    return [{
        name: "peripheral",
        displayName: "UART Peripheral",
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
