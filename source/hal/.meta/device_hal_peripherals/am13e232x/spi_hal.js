// This file is AUTO GENERATED, DO NOT EDIT manually
/* beautify ignore:start */
let Spi_Hal_ModeType = [
    {name: "SPI_HAL_MODE_CONTROLLER", displayName: "Controller mode"},
    {name: "SPI_HAL_MODE_PERIPHERAL", displayName: "Peripheral mode"},
]
let Spi_Hal_DataWidthType = [
    {name: "SPI_HAL_DATA_WIDTH_4", displayName: "4-bit data width"},
    {name: "SPI_HAL_DATA_WIDTH_5", displayName: "5-bit data width"},
    {name: "SPI_HAL_DATA_WIDTH_6", displayName: "6-bit data width"},
    {name: "SPI_HAL_DATA_WIDTH_7", displayName: "7-bit data width"},
    {name: "SPI_HAL_DATA_WIDTH_8", displayName: "8-bit data width"},
    {name: "SPI_HAL_DATA_WIDTH_9", displayName: "9-bit data width"},
    {name: "SPI_HAL_DATA_WIDTH_10", displayName: "10-bit data width"},
    {name: "SPI_HAL_DATA_WIDTH_11", displayName: "11-bit data width"},
    {name: "SPI_HAL_DATA_WIDTH_12", displayName: "12-bit data width"},
    {name: "SPI_HAL_DATA_WIDTH_13", displayName: "13-bit data width"},
    {name: "SPI_HAL_DATA_WIDTH_14", displayName: "14-bit data width"},
    {name: "SPI_HAL_DATA_WIDTH_15", displayName: "15-bit data width"},
    {name: "SPI_HAL_DATA_WIDTH_16", displayName: "16-bit data width"},
]
let Spi_Hal_FrameFormatType = [
    {name: "SPI_HAL_FRAMEFORMAT_MOTO_4WIRE_POL0_PHA0", displayName: "Motorola 4-wire frame format, clock polarity 0, clock phase 0"},
    {name: "SPI_HAL_FRAMEFORMAT_MOTO_4WIRE_POL0_PHA1", displayName: "Motorola 4-wire frame format, clock polarity 0, clock phase 1"},
    {name: "SPI_HAL_FRAMEFORMAT_MOTO_4WIRE_POL1_PHA0", displayName: "Motorola 4-wire frame format, clock polarity 1, clock phase 0"},
    {name: "SPI_HAL_FRAMEFORMAT_MOTO_4WIRE_POL1_PHA1", displayName: "Motorola 4-wire frame format, clock polarity 1, clock phase 1"},
    {name: "SPI_HAL_FRAMEFORMAT_MOTO_3WIRE_POL0_PHA0", displayName: "Motorola 3-wire (no CS pin) frame format, clock polarity 0, clock phase 0"},
    {name: "SPI_HAL_FRAMEFORMAT_MOTO_3WIRE_POL0_PHA1", displayName: "Motorola 3-wire (no CS pin) frame format, clock polarity 0, clock phase 1"},
    {name: "SPI_HAL_FRAMEFORMAT_MOTO_3WIRE_POL1_PHA0", displayName: "Motorola 3-wire (no CS pin) frame format, clock polarity 1, clock phase 0"},
    {name: "SPI_HAL_FRAMEFORMAT_MOTO_3WIRE_POL1_PHA1", displayName: "Motorola 3-wire (no CS pin) frame format, clock polarity 1, clock phase 1"},
    {name: "SPI_HAL_FRAMEFORMAT_TI", displayName: "TI synchronous serial frame format"},
]
let Spi_Hal_BitOrderType = [
    {name: "SPI_HAL_BITORDER_MSB_FIRST", displayName: "MSB transferred first"},
    {name: "SPI_HAL_BITORDER_LSB_FIRST", displayName: "LSB transferred first"},
]
let Spi_Hal_ParityType = [
    {name: "SPI_HAL_PARITY_NONE", displayName: "No parity"},
    {name: "SPI_HAL_PARITY_ODD", displayName: "Odd parity"},
    {name: "SPI_HAL_PARITY_EVEN", displayName: "Even parity"},
]
let Spi_Hal_StateType = [
    {name: "SPI_HAL_STATE_UNCONFIGURED", displayName: "SPI instance has not been initialized/configured"},
    {name: "SPI_HAL_STATE_READY", displayName: "SPI instance is initialized and ready for a transfer"},
    {name: "SPI_HAL_STATE_TRANSFER", displayName: "SPI instance has an ongoing transfer"},
]
let Spi_Hal_ErrorType = [
    {name: "SPI_HAL_ERROR_NONE", displayName: "No error"},
    {name: "SPI_HAL_ERROR_INVALID_INSTANCE", displayName: "Invalid instance pointer"},
    {name: "SPI_HAL_ERROR_INVALID_PARAMS", displayName: "Invalid parameters"},
    {name: "SPI_HAL_ERROR_UNSUPPORTED_FEATURE", displayName: "Unsupported feature"},
    {name: "SPI_HAL_ERROR_HW_BUSY", displayName: "Transfer fail since underlying HW was busy"},
    {name: "SPI_HAL_ERROR_TIMEOUT", displayName: "Timeout while doing operation"},
]
module.exports = {
    Spi_Hal_ModeType,
    Spi_Hal_DataWidthType,
    Spi_Hal_FrameFormatType,
    Spi_Hal_BitOrderType,
    Spi_Hal_ParityType,
    Spi_Hal_StateType,
    Spi_Hal_ErrorType,
}
/* beautify ignore:end */