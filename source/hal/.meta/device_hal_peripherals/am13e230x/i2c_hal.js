// This file is AUTO GENERATED, DO NOT EDIT manually
/* beautify ignore:start */
let I2c_Hal_StateType = [
    {name: "I2C_HAL_STATE_UNCONFIGURED", displayName: "Instance not initialized or disabled"},
    {name: "I2C_HAL_STATE_READY", displayName: "Instance initialized and ready for use"},
    {name: "I2C_HAL_STATE_RX", displayName: "I2C instance is receiving data"},
    {name: "I2C_HAL_STATE_TX", displayName: "I2C instance is transmitting data"},
    {name: "I2C_HAL_STATE_TRANSFER", displayName: "I2C instance is performing some transfer"},
]
let I2c_Hal_SpeedType = [
    {name: "I2C_HAL_SPEED_STANDARD", displayName: "Standard mode (100 kHz)"},
    {name: "I2C_HAL_SPEED_FAST", displayName: "Fast mode (400 kHz)"},
    {name: "I2C_HAL_SPEED_FAST_PLUS", displayName: "Fast mode plus (1 MHz)"},
]
let I2c_Hal_AddressingModeType = [
    {name: "I2C_HAL_ADDRESSING_MODE_7BIT", displayName: "7-bit addressing mode"},
    {name: "I2C_HAL_ADDRESSING_MODE_10BIT", displayName: "10-bit addressing mode"},
]
let I2c_Hal_OperatingModeType = [
    {name: "I2C_HAL_OPERATING_MODE_NONE", displayName: "I2C Operating Mode is not set yet"},
    {name: "I2C_HAL_OPERATING_MODE_TRANSMIT", displayName: "I2C Transmit Mode"},
    {name: "I2C_HAL_OPERATING_MODE_RECEIVE", displayName: "I2C Receive Mode"},
]
let I2c_Hal_TargetCompleteEventType = [
    {name: "I2C_HAL_TARGET_COMPLETE_EVENT_STOP", displayName: "Completion due to STOP condition detected"},
    {name: "I2C_HAL_TARGET_COMPLETE_EVENT_RX_OVERFLOW", displayName: "Completion due to RX overflow (buffer full)"},
    {name: "I2C_HAL_TARGET_COMPLETE_EVENT_TX_UNDERFLOW", displayName: "Completion due to TX underflow (buffer empty)"},
]
let I2c_Hal_ErrorType = [
    {name: "I2C_HAL_ERROR_NONE", displayName: "No error"},
    {name: "I2C_HAL_ERROR_INVALID_INSTANCE", displayName: "Invalid instance pointer"},
    {name: "I2C_HAL_ERROR_INVALID_PARAMS", displayName: "Invalid parameters"},
    {name: "I2C_HAL_ERROR_UNSUPPORTED_FEATURE", displayName: "Unsupported Feature (e.g., target API in controller mode)"},
    {name: "I2C_HAL_ERROR_HW_BUSY", displayName: "HW Busy Error"},
    {name: "I2C_HAL_ERROR_TRANSFER", displayName: "API Transfer Error"},
]
let I2c_Hal_TransferErrorType = [
    {name: "I2C_HAL_TRANSFER_ERROR_NONE", displayName: "No error during transfer"},
    {name: "I2C_HAL_TRANSFER_ERROR_CONTROLLER_TIMEOUT", displayName: "Controller operation timed out"},
    {name: "I2C_HAL_TRANSFER_ERROR_CLOCK_LOW_TIMEOUT", displayName: "Serial Clock Low Timeout Error"},
    {name: "I2C_HAL_TRANSFER_ERROR_ABORT", displayName: "Transfer Abort/ Terminate Error"},
    {name: "I2C_HAL_TRANSFER_ERROR_TARGET_RXFIFO_OVERFLOW", displayName: "Target Receive FIFO Overflow Error"},
    {name: "I2C_HAL_TRANSFER_ERROR_CONTROLLER_NACK_DATA", displayName: "Target NACKed the data from controller"},
    {name: "I2C_HAL_TRANSFER_ERROR_CONTROLLER_NACK_ADDR", displayName: "Target NACKed the address from controller"},
    {name: "I2C_HAL_TRANSFER_ERROR_CONTROLLER_ARB_LOST", displayName: "Controller lost arbitration in multi-master mode"},
    {name: "I2C_HAL_TRANSFER_ERROR_BUS_BUSY", displayName: "Bus is busy, cannot initiate transfer"},
    {name: "I2C_HAL_TRANSFER_ERROR_TARGET_NACK", displayName: "Target NACK Error"},
    {name: "I2C_HAL_TRANSFER_ERROR_BUS_ERROR", displayName: "Bus Error"},
    {name: "I2C_HAL_TRANSFER_ERROR_TARGET_TXFIFO_UNDERFLOW", displayName: "Target Transmit FIFO Underflow Error"},
    {name: "I2C_HAL_TRANSFER_ERROR_TARGET_NO_RX_BUFFER", displayName: "Target has no RX buffer to store received data"},
    {name: "I2C_HAL_TRANSFER_ERROR_TARGET_NO_TX_BUFFER", displayName: "Target has no TX buffer to transmit data"},
    {name: "I2C_HAL_TRANSFER_ERROR_UNSPECIFIED", displayName: "Unspecified error"},
]
let I2c_Hal_TransferOptionsType = [
    {name: "I2C_HAL_TRANSFER_OPTION_NONE", displayName: "None specified"},
    {name: "I2C_HAL_TRANSFER_OPTION_START_ENABLE", displayName: "Enable START condition"},
    {name: "I2C_HAL_TRANSFER_OPTION_STOP_ENABLE", displayName: "Enable STOP condition"},
    {name: "I2C_HAL_TRANSFER_OPTION_WRITE", displayName: "Write operation"},
    {name: "I2C_HAL_TRANSFER_OPTION_READ", displayName: "Read operation"},
    {name: "I2C_HAL_TRANSFER_OPTION_CLOCK_STRETCH_ENABLE", displayName: "Enable clock stretching"},
    {name: "I2C_HAL_TRANSFER_OPTION_PEC_ENABLE", displayName: "Enable Packet Error Checking (PEC)"},
]
let I2c_Hal_TargetTransferOptionsType = [
    {name: "I2C_HAL_TARGET_TRANSFER_OPTION_TX", displayName: "Transmit operation"},
    {name: "I2C_HAL_TARGET_TRANSFER_OPTION_RX", displayName: "Receive operation"},
]
let I2c_Hal_ClockPeriodType = [
    {name: "I2C_HAL_SCL_LOW_PERIOD", displayName: "SCL low period in I2C clock cycles"},
    {name: "I2C_HAL_SCL_HIGH_PERIOD", displayName: "SCL high period in I2C clock cycles"},
]
module.exports = {
    I2c_Hal_StateType,
    I2c_Hal_SpeedType,
    I2c_Hal_AddressingModeType,
    I2c_Hal_OperatingModeType,
    I2c_Hal_TargetCompleteEventType,
    I2c_Hal_ErrorType,
    I2c_Hal_TransferErrorType,
    I2c_Hal_TransferOptionsType,
    I2c_Hal_TargetTransferOptionsType,
    I2c_Hal_ClockPeriodType,
}
/* beautify ignore:end */