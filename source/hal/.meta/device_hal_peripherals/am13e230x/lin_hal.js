// This file is AUTO GENERATED, DO NOT EDIT manually
/* beautify ignore:start */
let Lin_Hal_StateType = [
    {name: "LIN_HAL_STATE_UNCONFIGURED", displayName: "LIN HAL STATE UNCONFIGURED"},
    {name: "LIN_HAL_STATE_READY", displayName: "LIN HAL STATE READY"},
    {name: "LIN_HAL_STATE_TRANSFER", displayName: "LIN HAL STATE TRANSFER"},
]
let Lin_Hal_ModeType = [
    {name: "LIN_HAL_MODE_TARGET", displayName: "LIN HAL MODE TARGET"},
    {name: "LIN_HAL_MODE_CONTROLLER", displayName: "LIN HAL MODE CONTROLLER"},
]
let Lin_Hal_HeaderStateType = [
    {name: "LIN_HAL_HEADER_STATE_WAIT_FOR_BREAK", displayName: "LIN HAL HEADER STATE WAIT FOR BREAK"},
    {name: "LIN_HAL_HEADER_STATE_BREAK_FIELD", displayName: "LIN HAL HEADER STATE BREAK FIELD"},
    {name: "LIN_HAL_HEADER_STATE_SYNC_FIELD_NEG_EDGE", displayName: "LIN HAL HEADER STATE SYNC FIELD NEG EDGE"},
    {name: "LIN_HAL_HEADER_STATE_SYNC_FIELD_POS_EDGE", displayName: "LIN HAL HEADER STATE SYNC FIELD POS EDGE"},
    {name: "LIN_HAL_HEADER_STATE_PID_FIELD", displayName: "LIN HAL HEADER STATE PID FIELD"},
    {name: "LIN_HAL_HEADER_STATE_DATA_FIELD", displayName: "LIN HAL HEADER STATE DATA FIELD"},
]
let Lin_Hal_TxPhaseType = [
    {name: "LIN_HAL_TX_PHASE_SYNC", displayName: "LIN HAL TX PHASE SYNC"},
    {name: "LIN_HAL_TX_PHASE_PID", displayName: "LIN HAL TX PHASE PID"},
    {name: "LIN_HAL_TX_PHASE_DATA", displayName: "LIN HAL TX PHASE DATA"},
    {name: "LIN_HAL_TX_PHASE_CHECKSUM", displayName: "LIN HAL TX PHASE CHECKSUM"},
    {name: "LIN_HAL_TX_PHASE_DONE", displayName: "LIN HAL TX PHASE DONE"},
]
let Lin_Hal_ErrorType = [
    {name: "LIN_HAL_ERROR_NONE", displayName: "No error"},
    {name: "LIN_HAL_ERROR_INVALID_INSTANCE", displayName: "Invalid instance pointer"},
    {name: "LIN_HAL_ERROR_INVALID_PARAMS", displayName: "Invalid parameters"},
    {name: "LIN_HAL_ERROR_UNSUPPORTED_FEATURE", displayName: "Unsupported operation"},
    {name: "LIN_HAL_ERROR_HW_BUSY", displayName: "LIN transfer fail since underlying HW was busy"},
]
let Lin_Hal_TransferErrorType = [
    {name: "LIN_HAL_TRANSFER_ERROR_BIT_ERROR", displayName: "Bit error during transmit or receive"},
    {name: "LIN_HAL_TRANSFER_ERROR_CHECKSUM_ERROR", displayName: "Error due to invalid checksum"},
    {name: "LIN_HAL_TRANSFER_ERROR_TIMEOUT_ERROR", displayName: "Error due to timeout at controller or target"},
    {name: "LIN_HAL_TRANSFER_ERROR_PARITY_ERROR", displayName: "Error due to parity error during transmit or receive (only valid for target mode)"},
    {name: "LIN_HAL_TRANSFER_ERROR_INVALID_PARAMS", displayName: "Error due to invalid transfer params being set by user"},
    {name: "LIN_HAL_TRANSFER_ERROR_INVALID_RECEIVED_LENGTH", displayName: "Error due to invalid data length"},
    {name: "LIN_HAL_TRANSFER_ERROR_INVALID_BUFFER", displayName: "Error due to invalid buffer"},
]
module.exports = {
    Lin_Hal_StateType,
    Lin_Hal_ModeType,
    Lin_Hal_HeaderStateType,
    Lin_Hal_TxPhaseType,
    Lin_Hal_ErrorType,
    Lin_Hal_TransferErrorType,
}
/* beautify ignore:end */