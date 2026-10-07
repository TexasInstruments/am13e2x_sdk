"use strict";

/* Routes per-pin GPIO submodule creation to either the GPIO HAL backend or a SoC's legacy DL_GPIO backend. */

let common = system.getScript("/common");
let soc = system.getScript(`/soc/${common.getSocName()}/hal_drivers`);
let useGpioHal = soc.getHalPinmuxBackend() === "GPIO_HAL";
/* Only loaded for GPIO HAL backends; legacy backends implement the equivalent push functions on `common`. */
let gpioHalPinMux = useGpioHal ? system.getScript("/hal_drivers/pinmux/pinmux_gpio_hal") : undefined;

function pushPinConfigInstance(inst, modInstances, pinmuxCondition, resourceName, pinName, pinDisplayName, direction)
{
    if (useGpioHal) {
        gpioHalPinMux.pushPinConfigInstance(inst, modInstances, pinmuxCondition, resourceName, pinName, pinDisplayName,
            direction);
    }
    else {
        common.pushGPIOConfigInst(inst, modInstances, pinmuxCondition, resourceName, pinName, pinDisplayName, direction);
    }
}

function pushPinConfigInstanceBidirectional(inst, modInstances, pinmuxCondition, resourceName, pinName,
    pinDisplayName, direction)
{
    if (useGpioHal) {
        gpioHalPinMux.pushPinConfigInstanceBidirectional(inst, modInstances, pinmuxCondition, resourceName, pinName,
            pinDisplayName, direction);
    }
    else {
        /* Legacy DL_GPIO backend has no bidirectional modeling; falls back to the plain push. */
        common.pushGPIOConfigInst(inst, modInstances, pinmuxCondition, resourceName, pinName, pinDisplayName, direction);
    }
}

function pushPinConfigInstanceHideOutInv(inst, modInstances, pinmuxCondition, resourceName, pinName, pinDisplayName,
    direction)
{
    if (useGpioHal) {
        /* GPIO HAL has no separate hide-output-inversion variant; the normal push covers it. */
        gpioHalPinMux.pushPinConfigInstance(inst, modInstances, pinmuxCondition, resourceName, pinName, pinDisplayName,
            direction);
    }
    else {
        common.pushGPIOConfigInstHideOutInv(inst, modInstances, pinmuxCondition, resourceName, pinName, pinDisplayName,
            direction);
    }
}

function pushPinConfigInstanceOnlyIntRes(inst, modInstances, pinmuxCondition, resourceName, pinName, pinDisplayName,
    direction)
{
    if (useGpioHal) {
        gpioHalPinMux.pushPinConfigInstanceOnlyIntRes(inst, modInstances, pinmuxCondition, resourceName, pinName,
            pinDisplayName, direction);
    }
    else {
        common.pushGPIOConfigInstOnlyIntRes(inst, modInstances, pinmuxCondition, resourceName, pinName, pinDisplayName,
            direction);
    }
}

function getPinConfigGroup()
{
    if (useGpioHal) {
        return gpioHalPinMux.getPinConfigGroup();
    }

    return common.getGPIOGroupConfig();
}

exports = {
    pushPinConfigInstance,
    pushPinConfigInstanceBidirectional,
    pushPinConfigInstanceHideOutInv,
    pushPinConfigInstanceOnlyIntRes,
    getPinConfigGroup,
};