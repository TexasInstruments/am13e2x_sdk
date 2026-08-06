// This file is AUTO GENERATED, DO NOT EDIT manually
/* beautify ignore:start */
let DL_GPIO_INVERSION = [
    {name: "DL_GPIO_INVERSION_ENABLE", displayName: "Enable Inversion"},
    {name: "DL_GPIO_INVERSION_DISABLE", displayName: "Disable Inversion"},
]
let DL_GPIO_DRIVE_STRENGTH = [
    {name: "DL_GPIO_DRIVE_STRENGTH_LOW", displayName: "Disable High-Drive Strength"},
    {name: "DL_GPIO_DRIVE_STRENGTH_HIGH", displayName: "Enable High-Drive (where allowed)"},
]
let DL_GPIO_RESISTOR = [
    {name: "DL_GPIO_RESISTOR_NONE", displayName: "Use no pull up/pull down resistors on pin"},
    {name: "DL_GPIO_RESISTOR_PULL_UP", displayName: "Use a pull up resistor on the pin"},
    {name: "DL_GPIO_RESISTOR_PULL_DOWN", displayName: "Use a pull down resistor on the pin"},
]
let DL_GPIO_INPUTENABLE = [
    {name: "DL_GPIO_INPUT_ENABLE", displayName: "Enable Input block on pin"},
    {name: "DL_GPIO_INPUT_DISABLE", displayName: "Disable Input block on pin"},
]
let DL_GPIO_WAKEUP = [
    {name: "DL_GPIO_WAKEUP_ENABLE", displayName: "Wakeup enabled"},
    {name: "DL_GPIO_WAKEUP_DISABLE", displayName: "Wakeup disabled"},
    {name: "DL_GPIO_WAKEUP_ON_0", displayName: "Wakeup when pin changes to 0"},
    {name: "DL_GPIO_WAKEUP_ON_1", displayName: "Wakeup when pin changes to 1"},
]
let DL_GPIO_WAKEUP_COMPARE_VALUE = [
    {name: "DL_GPIO_WAKEUP_COMPARE_VALUE_0", displayName: "Wakeup compare value of 0"},
    {name: "DL_GPIO_WAKEUP_COMPARE_VALUE_1", displayName: "Wakeup compare value of 1"},
]
let DL_GPIO_HIZ = [
    {name: "DL_GPIO_HIZ_ENABLE", displayName: "Enable Hi-Z on pin"},
    {name: "DL_GPIO_HIZ_DISABLE", displayName: "Disable Hi-Z on pin"},
]
let DL_GPIO_EVENT_ROUTE = [
    {name: "DL_GPIO_GEN_EVENT0", displayName: "GPIO GEN_EVENT0"},
    {name: "DL_GPIO_GEN_EVENT1", displayName: "GPIO GEN_EVENT1"},
]
let DL_GPIO_IIDX = [
    {name: "DL_GPIO_IIDX_NO_INTR", displayName: "Interrupt index for no interrupt"},
    {name: "DL_GPIO_IIDX_DIO0", displayName: "Interrupt index for GPIO DIO0"},
    {name: "DL_GPIO_IIDX_DIO1", displayName: "Interrupt index for GPIO DIO1"},
    {name: "DL_GPIO_IIDX_DIO2", displayName: "Interrupt index for GPIO DIO2"},
    {name: "DL_GPIO_IIDX_DIO3", displayName: "Interrupt index for GPIO DIO3"},
    {name: "DL_GPIO_IIDX_DIO4", displayName: "Interrupt index for GPIO DIO4"},
    {name: "DL_GPIO_IIDX_DIO5", displayName: "Interrupt index for GPIO DIO5"},
    {name: "DL_GPIO_IIDX_DIO6", displayName: "Interrupt index for GPIO DIO6"},
    {name: "DL_GPIO_IIDX_DIO7", displayName: "Interrupt index for GPIO DIO7"},
    {name: "DL_GPIO_IIDX_DIO8", displayName: "Interrupt index for GPIO DIO8"},
    {name: "DL_GPIO_IIDX_DIO9", displayName: "Interrupt index for GPIO DIO9"},
    {name: "DL_GPIO_IIDX_DIO10", displayName: "Interrupt index for GPIO DIO10"},
    {name: "DL_GPIO_IIDX_DIO11", displayName: "Interrupt index for GPIO DIO11"},
    {name: "DL_GPIO_IIDX_DIO12", displayName: "Interrupt index for GPIO DIO12"},
    {name: "DL_GPIO_IIDX_DIO13", displayName: "Interrupt index for GPIO DIO13"},
    {name: "DL_GPIO_IIDX_DIO14", displayName: "Interrupt index for GPIO DIO14"},
    {name: "DL_GPIO_IIDX_DIO15", displayName: "Interrupt index for GPIO DIO15"},
    {name: "DL_GPIO_IIDX_DIO16", displayName: "Interrupt index for GPIO DIO16"},
    {name: "DL_GPIO_IIDX_DIO17", displayName: "Interrupt index for GPIO DIO17"},
    {name: "DL_GPIO_IIDX_DIO18", displayName: "Interrupt index for GPIO DIO18"},
    {name: "DL_GPIO_IIDX_DIO19", displayName: "Interrupt index for GPIO DIO19"},
    {name: "DL_GPIO_IIDX_DIO20", displayName: "Interrupt index for GPIO DIO20"},
    {name: "DL_GPIO_IIDX_DIO21", displayName: "Interrupt index for GPIO DIO21"},
    {name: "DL_GPIO_IIDX_DIO22", displayName: "Interrupt index for GPIO DIO22"},
    {name: "DL_GPIO_IIDX_DIO23", displayName: "Interrupt index for GPIO DIO23"},
    {name: "DL_GPIO_IIDX_DIO24", displayName: "Interrupt index for GPIO DIO24"},
    {name: "DL_GPIO_IIDX_DIO25", displayName: "Interrupt index for GPIO DIO25"},
    {name: "DL_GPIO_IIDX_DIO26", displayName: "Interrupt index for GPIO DIO26"},
    {name: "DL_GPIO_IIDX_DIO27", displayName: "Interrupt index for GPIO DIO27"},
    {name: "DL_GPIO_IIDX_DIO28", displayName: "Interrupt index for GPIO DIO28"},
    {name: "DL_GPIO_IIDX_DIO29", displayName: "Interrupt index for GPIO DIO29"},
    {name: "DL_GPIO_IIDX_DIO30", displayName: "Interrupt index for GPIO DIO30"},
    {name: "DL_GPIO_IIDX_DIO31", displayName: "Interrupt index for GPIO DIO31"},
]
let DL_GPIO_PERIPHERAL_CONNECTION_VALUE = [
    {name: "DL_GPIO_PERIPHERAL_CONNECTED", displayName: "GPIO PERIPHERAL CONNECTED"},
    {name: "DL_GPIO_PERIPHERAL_UNCONNECTED", displayName: "GPIO PERIPHERAL UNCONNECTED"},
]
let DL_GPIO_PULLUP_VALUE = [
    {name: "DL_GPIO_PULLUP_ENABLE", displayName: "GPIO PULLUP ENABLE"},
    {name: "DL_GPIO_PULLUP_DISABLE", displayName: "GPIO PULLUP DISABLE"},
]
let DL_GPIO_PULLDOWN_VALUE = [
    {name: "DL_GPIO_PULLDOWN_ENABLE", displayName: "GPIO PULLDOWN ENABLE"},
    {name: "DL_GPIO_PULLDOWN_DISABLE", displayName: "GPIO PULLDOWN DISABLE"},
]
let DL_GPIO_EDGE_POLARITY = [
    {name: "DL_GPIO_PIN_EDGE_DISABLE", displayName: "Disable edge detection for a GPIO Pin"},
    {name: "DL_GPIO_PIN_EDGE_RISE", displayName: "Enable detection on rising edge for a GPIO Pin"},
    {name: "DL_GPIO_PIN_EDGE_FALL", displayName: "Enable detection on falling edge for a GPIO Pin"},
    {name: "DL_GPIO_PIN_EDGE_RISE_FALL", displayName: "Enable detection on both rising and falling edge for a GPIO Pin"},
]
let DL_GPIO_INPUT_FILTER = [
    {name: "DL_GPIO_PIN_INPUT_FILTER_DISABLE", displayName: "Disable input filter for a GPIO Pin"},
    {name: "DL_GPIO_PIN_INPUT_FILTER_1_CYCLE", displayName: "Enable input filter to 1 ulpclk period for a GPIO Pin"},
    {name: "DL_GPIO_PIN_INPUT_FILTER_3_CYCLES", displayName: "Enable input filter to 3 ulpclk periods for a GPIO Pin"},
    {name: "DL_GPIO_PIN_INPUT_FILTER_8_CYCLES", displayName: "Enable input filter to 8 ulpclk periods for a GPIO Pin"},
]
module.exports = {
    DL_GPIO_INVERSION,
    DL_GPIO_DRIVE_STRENGTH,
    DL_GPIO_RESISTOR,
    DL_GPIO_INPUTENABLE,
    DL_GPIO_WAKEUP,
    DL_GPIO_WAKEUP_COMPARE_VALUE,
    DL_GPIO_HIZ,
    DL_GPIO_EVENT_ROUTE,
    DL_GPIO_IIDX,
    DL_GPIO_PERIPHERAL_CONNECTION_VALUE,
    DL_GPIO_PULLUP_VALUE,
    DL_GPIO_PULLDOWN_VALUE,
    DL_GPIO_EDGE_POLARITY,
    DL_GPIO_INPUT_FILTER,
}
/* beautify ignore:end */