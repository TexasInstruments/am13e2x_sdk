// This file is AUTO GENERATED, DO NOT EDIT manually
/* beautify ignore:start */
let Uart_Hal_FlowControlType = [
    {name: "UART_HAL_FLOWCONTROL_NONE", displayName: "No flow control"},
    {name: "UART_HAL_FLOWCONTROL_RTS", displayName: "RTS for flow control"},
    {name: "UART_HAL_FLOWCONTROL_CTS", displayName: "CTS for flow control"},
    {name: "UART_HAL_FLOWCONTROL_RTS_CTS", displayName: "RTS and CTS for flow control"},
]
let Uart_Hal_ParityType = [
    {name: "UART_HAL_PARITY_NONE", displayName: "None Parity"},
    {name: "UART_HAL_PARITY_EVEN", displayName: "Even Parity"},
    {name: "UART_HAL_PARITY_ODD", displayName: "Odd Parity"},
    {name: "UART_HAL_PARITY_STICK_ONE", displayName: "Sticky One Parity"},
    {name: "UART_HAL_PARITY_STICK_ZERO", displayName: "Sticky Zero Parity"},
]
let Uart_Hal_DataSizeType = [
    {name: "UART_HAL_DATASIZE_5_BITS", displayName: "5 Data Bits"},
    {name: "UART_HAL_DATASIZE_6_BITS", displayName: "6 Data Bits"},
    {name: "UART_HAL_DATASIZE_7_BITS", displayName: "7 Data Bits"},
    {name: "UART_HAL_DATASIZE_8_BITS", displayName: "8 Data Bits"},
]
let Uart_Hal_StopBitsType = [
    {name: "UART_HAL_STOPBITS_ONE", displayName: "1 Stop Bits"},
    {name: "UART_HAL_STOPBITS_TWO", displayName: "2 Stop Bits"},
]
let Uart_Hal_StateType = [
    {name: "UART_HAL_STATE_UNCONFIGURED", displayName: "UART Module is unconfigured"},
    {name: "UART_HAL_STATE_READY", displayName: "UART Module is initialized and ready for use"},
    {name: "UART_HAL_STATE_TRANSMIT", displayName: "UART Module is transmitting out the data"},
    {name: "UART_HAL_STATE_RECEIVE", displayName: "UART Module is receiving data"},
]
let Uart_Hal_ErrorType = [
    {name: "UART_HAL_ERROR_NONE", displayName: "No error"},
    {name: "UART_HAL_ERROR_INVALID_INSTANCE", displayName: "Invalid instance pointer"},
    {name: "UART_HAL_ERROR_INVALID_PARAMS", displayName: "Invalid parameters"},
    {name: "UART_HAL_ERROR_UNSUPPORTED_FEATURE", displayName: "Unsupported feature"},
    {name: "UART_HAL_ERROR_HW_BUSY", displayName: "Hardware busy"},
]
module.exports = {
    Uart_Hal_FlowControlType,
    Uart_Hal_ParityType,
    Uart_Hal_DataSizeType,
    Uart_Hal_StopBitsType,
    Uart_Hal_StateType,
    Uart_Hal_ErrorType,
}
/* beautify ignore:end */