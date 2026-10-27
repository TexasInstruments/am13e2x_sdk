let BCR_CONFIG_ID = "05000000"
let BSL_CONFIG_ID = "05000000"

let DEBUG_ACCESS = [
    {name: "BC_CFG_DEBUG_EN",    value: "AABB", displayName: "Enabled"},
    {name: "BC_CFG_DEBUG_EN_PW", value: "CCDD", displayName: "Enabled With Password"},
    {name: "BC_CFG_DEBUG_DIS",   value: "5522", displayName: "Disabled"},
]

let SWDP_MODE = [
    {name: "BC_CFG_SW_DP_EN",  value: "AABB", displayName: "Enabled"},
    {name: "BC_CFG_SW_DP_DIS", value: "5522", displayName: "Disabled"},
]

let BSL_PIN_INVOKE = [
    {name: "BC_CFG_BSL_PIN_INVOKE_EN",  value: "AABB", displayName: "Enabled"},
    {name: "BC_CFG_BSL_PIN_INVOKE_DIS", value: "5522", displayName: "Disabled"},
]

let DEBUG_HOLD = [
    {name: "BC_CFG_DEBUG_HOLD_DIS", value: "AABB", displayName: "Disabled"},
    {name: "BC_CFG_DEBUG_HOLD_EN",  value: "FFFF", displayName: "Enabled"},
]

let CSC_EXISTS = [
    {name: "BC_CFG_CSC_DIS", value: "AABB", displayName: "Disabled"},
    {name: "BC_CFG_CSC_EN",  value: "FFFF", displayName: "Enabled"},
]

let FLASH_BANK_SWAP_POLICY = [
    {name: "BC_CFG_FLASH_BANK_SWAP_POLICY_DIS", value: "AABB", displayName: "Disabled"},
    {name: "BC_CFG_FLASH_BANK_SWAP_POLICY_EN",  value: "FFFF", displayName: "Enabled"},
]

let FAST_BOOT_MODE = [
    {name: "BC_CFG_FAST_BOOT_EN",   value: "AABB", displayName: "Enabled"},
    {name: "BC_CFG_FAST_BOOT_DIS",  value: "FFFF", displayName: "Disabled"},
]

let BOOTLOADER_MODE = [
    {name: "BC_CFG_BOOTLOADER_MODE_EN",   value: "AABB", displayName: "Enabled"},
    {name: "BC_CFG_BOOTLOADER_MODE_DIS",  value: "FFFF", displayName: "Disabled"},
]

let MASS_ERASE_MODE = [
    {name: "BC_CFG_MASS_ERASE_EN",    value: "AABB", displayName: "Enabled"},
    {name: "BC_CFG_MASS_ERASE_EN_PW", value: "CCDD", displayName: "Enabled With Password"},
    {name: "BC_CFG_MASS_ERASE_DIS",   value: "5522", displayName: "Disabled"},
]

let FACTORY_RESET_MODE = [
    {name: "BC_CFG_FACTORY_RESET_EN",    value: "AABB", displayName: "Enabled"},
    {name: "BC_CFG_FACTORY_RESET_EN_PW", value: "CCDD", displayName: "Enabled With Password"},
    {name: "BC_CFG_FACTORY_RESET_DIS",   value: "5522", displayName: "Disabled"},
]

let SECURE_BOOT_MODE = [
    { name: "BC_CFG_SECURE_BOOT_CRC_EN",  value: "AABB", displayName: "CRC Check"},
    // { name: "BC_CFG_SECURE_BOOT_HASH_EN", value: "CCDD", displayName: "Hash Check"}, Not supported
    { name: "BC_CFG_SECURE_BOOT_DIS",     value: "FFFF", displayName: "Disabled"},
]

let BANK0_NM_USER_CONFIG = [
    {name: "BC_CFG_NONMAIN_WRITE_PROTECT_DIS", value: "AABB", displayName: "Disabled"},
    {name: "BC_CFG_NONMAIN_WRITE_PROTECT_EN",  value: "FFFF", displayName: "Enabled - Protect BCR/BSL Config"},
]

let SYSPLL_CONFIG = [
    { name: "BC_CFG_PLL_NOPLL",  value: "FF", displayName: "No PLL"},
    { name: "BC_CFG_PLL_80MHZ",  value: "AA", displayName: "PLL enabled at 80MHz"},
    { name: "BC_CFG_PLL_CUSTOM", value: "BB", displayName: "Custom PLL Frequency"}
]

let SYSPLL_SOURCE = [
    { name: "BC_CFG_PLL_SOURCE_XTAL_20MHZ", value: "AA", displayName: "XTAL (20MHz)"},
    { name: "BC_CFG_PLL_SOURCE_SYSOSC",     value: "FF", displayName: "SYSOSC (32MHz)"},
]

let READOUT = [
    {name:"BL_CFG_READBACK_EN",  value: "AABB", displayName: "Enabled"},
    {name:"BL_CFG_READBACK_DIS", value: "FFFF", displayName: "Disabled"},
]

let SECURITY_ALERT_LEVEL = [
    {name:"BL_CFG_SECURITY_FACTORY_RESET", value: "AABB", displayName: "Trigger a Factory Reset"},
    {name:"BL_CFG_SECURITY_DISABLE_BSL",   value: "CCDD", displayName: "Disable BSL"},
    {name:"BL_CFG_SECURITY_IGNORE",        value: "FFFF", displayName: "Ignore security alert"},
]

let UART_BAUD_RATE = [
    {name:"BL_CFG_UART_BAUDRATE_4800",    value: "0001", displayName: "4800"},
    {name:"BL_CFG_UART_BAUDRATE_9600",    value: "0002", displayName: "9600"},
    {name:"BL_CFG_UART_BAUDRATE_19200",   value: "0003", displayName: "19200"},
    {name:"BL_CFG_UART_BAUDRATE_38400",   value: "0004", displayName: "38400"},
    {name:"BL_CFG_UART_BAUDRATE_57600",   value: "0005", displayName: "57600"},
    {name:"BL_CFG_UART_BAUDRATE_115200",  value: "0006", displayName: "115200"},
    {name:"BL_CFG_UART_BAUDRATE_1000000", value: "0007", displayName: "1000000"},
    {name:"BL_CFG_UART_BAUDRATE_2000000", value: "0008", displayName: "2000000"},
    {name:"BL_CFG_UART_BAUDRATE_3000000", value: "0009", displayName: "3000000"},
]


let DEFAULT_BSL_INVOKE_PIN_NUM = "PA6"
let DEFAULT_BSL_INVOKE_PIN_LVL = 1

let DEFAULT_BSL_UART_INST      = "UC4"
let DEFAULT_BSL_UART_RX_PIN    = "PA1"
let DEFAULT_BSL_UART_TX_PIN    = "PA0"
let BSL_UART_RX_PINMUX_NAME    = "UC4_RX_SCL_SCLK"
let BSL_UART_TX_PINMUX_NAME    = "UC4_TX_SDA_PICO"

let DEFAULT_BSL_I2C_INST       = "UC2"
let DEFAULT_BSL_I2C_SDA_PIN    = "PA22"
let DEFAULT_BSL_I2C_SCL_PIN    = "PA23"
let BSL_I2C_SDA_PINMUX_NAME    = "UC2_TX_SDA"
let BSL_I2C_SCL_PINMUX_NAME    = "UC2_RX_SCL"

let DEFAULT_BSL_MCAN_INST      = "MCAN0"
let DEFAULT_BSL_MCAN_RX_PIN    = "PA11"
let DEFAULT_BSL_MCAN_TX_PIN    = "PA12"
let BSL_MCAN_RX_PINMUX_NAME    = "MCAN0_RX"
let BSL_MCAN_TX_PINMUX_NAME    = "MCAN0_TX"

exports = {
    BCR_CONFIG_ID,
    BSL_CONFIG_ID,
    DEBUG_ACCESS,
    SWDP_MODE,
    BSL_PIN_INVOKE,
    DEBUG_HOLD,
    CSC_EXISTS,
    FLASH_BANK_SWAP_POLICY,
    FAST_BOOT_MODE,
    BOOTLOADER_MODE,
    MASS_ERASE_MODE,
    FACTORY_RESET_MODE,
    SECURE_BOOT_MODE,
    BANK0_NM_USER_CONFIG,
    SYSPLL_CONFIG,
    SYSPLL_SOURCE,
    READOUT,
    SECURITY_ALERT_LEVEL,
    UART_BAUD_RATE,
    DEFAULT_BSL_INVOKE_PIN_NUM,
    DEFAULT_BSL_INVOKE_PIN_LVL,
    DEFAULT_BSL_UART_INST,
    DEFAULT_BSL_UART_RX_PIN,
    DEFAULT_BSL_UART_TX_PIN,
    BSL_UART_RX_PINMUX_NAME,
    BSL_UART_TX_PINMUX_NAME,
    DEFAULT_BSL_I2C_INST,
    DEFAULT_BSL_I2C_SDA_PIN,
    DEFAULT_BSL_I2C_SCL_PIN,
    BSL_I2C_SDA_PINMUX_NAME,
    BSL_I2C_SCL_PINMUX_NAME,
    DEFAULT_BSL_MCAN_INST,
    DEFAULT_BSL_MCAN_RX_PIN,
    DEFAULT_BSL_MCAN_TX_PIN,
    BSL_MCAN_RX_PINMUX_NAME,
    BSL_MCAN_TX_PINMUX_NAME,
}