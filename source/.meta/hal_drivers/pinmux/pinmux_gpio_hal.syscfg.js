"use strict";

/* GPIO HAL backend: defines the "pinmuxGpioHal" submodule instantiated per pin (e.g. txPinConfig) by any
 * peripheral that needs pinmux, and generates the Gpio_Hal_PinConfigType-based pinmux code and defines. */
let gpioHalPinConfig = system.getScript("/hal_drivers/gpio/gpio_pin_config");
let gpioHalCTemplate = system.getTemplate("/hal_drivers/gpio/gpio_hal_cfg.c.xdt");
let gpioHalHTemplate = system.getTemplate("/hal_drivers/gpio/gpio_hal_cfg.h.xdt");

function getPinConfigGroup()
{
    /* UI group every per-pin submodule instance is placed under. */
    return [
        {
            name: "GROUP_GPIO_PIN_CONFIG",
            displayName: "Pin Configuration",
            description: "",
            longDescription: "",
            collapsed: true,
            config: []
        },
    ];
}

function pushPinConfigInstanceAll(modInstances, pinmuxCondition, resourceName, pinDisplayName, direction,
    onlyInternalResistor, isBidirectional = false)
{
    /* SysConfig instantiates this submodule using the schema in "exports.config" once 'pinmuxCondition' is true. */
    if (pinmuxCondition) {
        let mod = {
            name: resourceName + "Config",
            displayName: pinDisplayName,
            moduleName: '/hal_drivers/pinmux/pinmux_gpio_hal',
            group: "GROUP_GPIO_PIN_CONFIG",
            collapsed: true,
            requiredArgs: {
                direction: `GPIO_HAL_DIRECTION_${direction}`,
                onlyInternalResistor: onlyInternalResistor,
                isBidirectional: isBidirectional,
            },
            /* Input/bidirectional pins always need the input buffer; direction is fixed (requiredArgs), so
             * setting this once here is sufficient -- updateVisibility() only handles hidden/readOnly. */
            args: {
                inputBufferEnable: isBidirectional || direction === "INPUT",
            },
        };
        modInstances.push(mod);
    }
}

function pushPinConfigInstance(inst, modInstances, pinmuxCondition, resourceName, pinName, pinDisplayName, direction)
{
    /* Digital pin: full pin configuration (direction, pull, drive strength, ...) stays user-configurable. */
    pushPinConfigInstanceAll(modInstances, pinmuxCondition, resourceName, pinDisplayName, direction, false);
}

function pushPinConfigInstanceBidirectional(inst, modInstances, pinmuxCondition, resourceName, pinName,
    pinDisplayName, direction)
{
    /* Bidirectional pin (e.g. I2C SDA/SCL): same as pushPinConfigInstance, with isBidirectional set. */
    pushPinConfigInstanceAll(modInstances, pinmuxCondition, resourceName, pinDisplayName, direction, false, true);
}

function pushPinConfigInstanceOnlyIntRes(inst, modInstances, pinmuxCondition, resourceName, pinName, pinDisplayName,
    direction)
{
    /* Analog pin: only the internal resistor is configurable; other fields stay hidden. */
    pushPinConfigInstanceAll(modInstances, pinmuxCondition, resourceName, pinDisplayName, direction, true);
}

function getGpioHalPinmuxCode(inst, pins)
{
    /* Generated Gpio_Hal_PinSetConfig() calls for ti_sdk_hal_config.c. */
    return gpioHalCTemplate("PinSetConfig", inst, pins).trimEnd();
}

function getGpioHalPinmuxDefines(pins)
{
    /* Generated SYSCFG_HAL_*_PORT/_PIN/_FUNC defines for ti_sdk_hal_config.h. */
    return gpioHalHTemplate("PinDefines", pins).trimEnd();
}

exports = {
    name: "pinmuxGpioHal",
    displayName: "GPIO HAL PinMux",
    /* Field schema (direction, pull, drive strength, ...) shared by every pinmuxGpioHal submodule instance. */
    config: gpioHalPinConfig.getPinConfig(),
    getPinConfigGroup,
    pushPinConfigInstance,
    pushPinConfigInstanceBidirectional,
    pushPinConfigInstanceOnlyIntRes,
    getGpioHalPinmuxCode,
    getGpioHalPinmuxDefines,
};