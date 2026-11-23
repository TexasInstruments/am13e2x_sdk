"use strict";

/* Shared pinmux codegen helpers used by peripheral-specific pinmux modules to describe pin
 * requirements, request GPIO pin-config submodules, and build SysConfig pinmuxRequirements(). */
let pinmuxWrapper = system.getScript("/hal_drivers/pinmux/pinmux_wrapper");

/* Resolve a pin spec's direction, which may be a fixed string or a function of the instance
 * (e.g. SPI pins flip direction based on Controller vs Peripheral mode). */
function getPinDirection(inst, spec)
{
    return (typeof spec.direction === "function") ? spec.direction(inst) : spec.direction;
}

/* Resolve one pin spec into the flat descriptor consumed by HAL codegen (pin.solution, pin.config, ...). */
function getPinmuxPin(inst, spec)
{
    let solution = inst.peripheral[spec.resourceName].$solution;

    return {
        solution: solution,
        instanceName: inst.$name,
        pinName: spec.pinName,
        direction: getPinDirection(inst, spec),
        peripheralType: spec.peripheralType || "Digital",
        openDrain: spec.openDrain || false,
        /* The GPIO pin-config submodule instance created by pushPinConfigInstances() below. */
        config: inst[spec.resourceName + "Config"],
    };
}

/* Resolve each configured interface name (e.g. "txPin", "rxPin") to its pin spec object. */
function getPinmuxSpecs(interfaceNames, pinSpecs)
{
    return Object.keys(interfaceNames).map((resourceName) => pinSpecs[resourceName]);
}

/* Pins currently active for this instance (condition-filtered), resolved into HAL codegen descriptors. */
function getPinmuxPins(inst, interfaceNames, pinSpecs)
{
    return getPinmuxSpecs(interfaceNames, pinSpecs)
        .filter((spec) => spec.condition === undefined || spec.condition(inst))
        .map((spec) => getPinmuxPin(inst, spec));
}

/* Request a GPIO pin-config submodule for each active pin spec, picking the push variant that matches
 * the pin's electrical nature (digital, analog-only-resistor, or hidden output inversion). */
function pushPinConfigInstances(inst, components, interfaceNames, pinSpecs)
{
    for (const spec of getPinmuxSpecs(interfaceNames, pinSpecs)) {
        let pushFn = pinmuxWrapper.pushPinConfigInstance;
        if (spec.peripheralType === "Analog") {
            pushFn = pinmuxWrapper.pushPinConfigInstanceOnlyIntRes;
        }
        else if (spec.hideOutputInversion) {
            pushFn = pinmuxWrapper.pushPinConfigInstanceHideOutInv;
        }
        pushFn(inst, components,
            spec.condition === undefined || spec.condition(inst), spec.resourceName, spec.pinName,
            spec.pinDisplayName, getPinDirection(inst, spec));
    }
}

function getPinmuxRequirements(inst, pinmuxInfo, pinSpecs)
{
    /* One resource entry per active pin spec, consumed by the module's pinmuxRequirements() hook. */
    let resources = [];
    let signalTypes = {};

    for (const spec of getPinmuxSpecs(pinmuxInfo.interfaceNames, pinSpecs)) {
        if ((spec.condition !== undefined) && !spec.condition(inst)) {
            continue;
        }

        let interfaceNames = pinmuxInfo.interfaceNames[spec.resourceName];
        resources.push({
            name: spec.resourceName,
            displayName: spec.pinDisplayName,
            interfaceNames: interfaceNames
        });
        signalTypes[spec.resourceName] = interfaceNames;
    }

    return {
        resources,
        signalTypes,
        interfaceName: pinmuxInfo.interfaceName
    };
}

exports = {
    getPinmuxPins,
    pushPinConfigInstances,
    getPinmuxRequirements,
};
