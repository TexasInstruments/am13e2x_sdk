// This file is AUTO GENERATED, DO NOT EDIT manually
/* beautify ignore:start */
let Mcan_Hal_StateType = [
    {name: "MCAN_HAL_STATE_UNCONFIGURED", displayName: "Instance is not configured"},
    {name: "MCAN_HAL_STATE_INITIALIZED", displayName: "Instance is initialized but not yet started on the bus"},
    {name: "MCAN_HAL_STATE_STOP", displayName: "Instance is stopped (SW_INIT mode, not on bus)"},
    {name: "MCAN_HAL_STATE_START", displayName: "Instance is started and actively communicating on the bus"},
]
let Mcan_Hal_ProcessingModeType = [
    {name: "MCAN_HAL_PROCESSING_MODE_POLLING", displayName: "Polling mode — application calls the Poll API to check for events"},
    {name: "MCAN_HAL_PROCESSING_MODE_INTERRUPT", displayName: "Interrupt mode — hardware interrupt triggers the registered callback"},
]
let Mcan_Hal_MsgFormatType = [
    {name: "MCAN_HAL_MSG_FORMAT_CLASSIC", displayName: "Classic CAN message format (up to 8 bytes)"},
    {name: "MCAN_HAL_MSG_FORMAT_FD", displayName: "CAN FD message format (up to 64 bytes)"},
]
let Mcan_Hal_MsgDirectionType = [
    {name: "MCAN_HAL_MSG_DIRECTION_RX", displayName: "Receive direction"},
    {name: "MCAN_HAL_MSG_DIRECTION_TX", displayName: "Transmit direction"},
]
let Mcan_Hal_RxFifoType = [
    {name: "MCAN_HAL_RX_FIFO_0", displayName: "RX FIFO 0"},
    {name: "MCAN_HAL_RX_FIFO_1", displayName: "RX FIFO 1"},
    {name: "MCAN_HAL_RX_DEDICATED_BUF", displayName: "Dedicated RX buffer — new message stored (MCAN_IR.DRX)"},
    {name: "MCAN_HAL_RX_HIGH_PRIORITY", displayName: "High Priority Message (MCAN_IR.HPM) — a frame matching a high-priority filter has been received"},
]
let Mcan_Hal_RxFifoModeType = [
    {name: "MCAN_HAL_RX_FIFO_MODE_BLOCKING", displayName: "Blocking mode (default): new messages are rejected when FIFO is full"},
    {name: "MCAN_HAL_RX_FIFO_MODE_OVERWRITE", displayName: "Overwrite mode: oldest message is overwritten when FIFO is full"},
]
let Mcan_Hal_TxBufferType = [
    {name: "MCAN_HAL_TX_BUFFER_FIFO", displayName: "TX FIFO — messages transmitted in FIFO order (MCAN_TXBC.TFQM=0)"},
    {name: "MCAN_HAL_TX_BUFFER_QUEUE", displayName: "TX Queue — messages transmitted in priority order, lowest ID first (MCAN_TXBC.TFQM=1)"},
    {name: "MCAN_HAL_TX_BUFFER_DEDICATED", displayName: "TX Dedicated Buffer — message placed in a specific numbered buffer"},
]
let Mcan_Hal_RxFilterActionType = [
    {name: "MCAN_HAL_RX_FILTER_ACTION_DISABLE", displayName: "Disable filter element — no action (SFEC/EFEC = 0x0)"},
    {name: "MCAN_HAL_RX_FILTER_ACTION_ACCEPT_FIFO0", displayName: "Accept the message into RX FIFO 0 on filter match (SFEC/EFEC = 0x1)"},
    {name: "MCAN_HAL_RX_FILTER_ACTION_ACCEPT_FIFO1", displayName: "Accept the message into RX FIFO 1 on filter match (SFEC/EFEC = 0x2)"},
    {name: "MCAN_HAL_RX_FILTER_ACTION_REJECT", displayName: "Reject the message on filter match (SFEC/EFEC = 0x3)"},
    {name: "MCAN_HAL_RX_FILTER_ACTION_HIGH_PRIORITY", displayName: "Set High Priority Message interrupt (MCAN_IR.HPM) on filter match (SFEC/EFEC = 0x4)"},
    {name: "MCAN_HAL_RX_FILTER_ACTION_HIGH_PRIORITY_FIFO0", displayName: "Set HPM interrupt and store in RX FIFO 0 on filter match (SFEC/EFEC = 0x5)"},
    {name: "MCAN_HAL_RX_FILTER_ACTION_HIGH_PRIORITY_FIFO1", displayName: "Set HPM interrupt and store in RX FIFO 1 on filter match (SFEC/EFEC = 0x6)"},
    {name: "MCAN_HAL_RX_FILTER_ACTION_STORE_RX_BUFFER", displayName: "Store into dedicated Rx Buffer (SFEC/EFEC = 0x7, SFT/EFT ignored)"},
]
let Mcan_Hal_ProtocolErrorType = [
    {name: "MCAN_HAL_PROTOCOL_ERROR_NO_ERROR", displayName: "No error - LEC has been reset by successful reception/transmission"},
    {name: "MCAN_HAL_PROTOCOL_ERROR_STUFF_ERROR", displayName: "Bit stuffing error - more than 5 equal bits in a sequence"},
    {name: "MCAN_HAL_PROTOCOL_ERROR_FORM_ERROR", displayName: "Form error - fixed format part has wrong format"},
    {name: "MCAN_HAL_PROTOCOL_ERROR_ACK_ERROR", displayName: "ACK error - message was not acknowledged by another node"},
    {name: "MCAN_HAL_PROTOCOL_ERROR_BIT1_ERROR", displayName: "Bit 1 error - recessive bit was transmitted but dominant was monitored"},
    {name: "MCAN_HAL_PROTOCOL_ERROR_BIT0_ERROR", displayName: "Bit 0 error - dominant bit was transmitted but recessive was monitored"},
    {name: "MCAN_HAL_PROTOCOL_ERROR_CRC_ERROR", displayName: "CRC error - received CRC does not match calculated CRC"},
    {name: "MCAN_HAL_PROTOCOL_ERROR_NO_CHANGE", displayName: "No change - no CAN bus event detected since last read"},
]
let Mcan_Hal_ActivityStateType = [
    {name: "MCAN_HAL_ACTIVITY_STATE_SYNCHRONIZING", displayName: "Synchronizing - controller is synchronizing on CAN communication"},
    {name: "MCAN_HAL_ACTIVITY_STATE_IDLE", displayName: "Idle - controller is neither transmitting nor receiving"},
    {name: "MCAN_HAL_ACTIVITY_STATE_RECEIVER", displayName: "Receiver - controller is operating as receiver"},
    {name: "MCAN_HAL_ACTIVITY_STATE_TRANSMITTER", displayName: "Transmitter - controller is operating as transmitter"},
]
let Mcan_Hal_NonMatchingFrameHandlingType = [
    {name: "MCAN_HAL_NON_MATCHING_ACCEPT_FIFO0", displayName: "Accept non-matching frames into RX FIFO 0"},
    {name: "MCAN_HAL_NON_MATCHING_ACCEPT_FIFO1", displayName: "Accept non-matching frames into RX FIFO 1"},
    {name: "MCAN_HAL_NON_MATCHING_REJECT", displayName: "Reject non-matching frames"},
]
let Mcan_Hal_LoopbackModeType = [
    {name: "MCAN_HAL_LOOPBACK_NONE", displayName: "No loopback — normal bus operation"},
    {name: "MCAN_HAL_LOOPBACK_INTERNAL", displayName: "Internal loopback — TX connected to RX internally"},
    {name: "MCAN_HAL_LOOPBACK_EXTERNAL", displayName: "External loopback — TX connected to RX via bus; frames visible on bus"},
]
let Mcan_Hal_RxFilterType = [
    {name: "MCAN_HAL_RX_FILTER_TYPE_RANGE", displayName: "Range filter: sfid2 >= ID >= sfid1 for standard, efid2 >= ID >= efid1 for extended"},
    {name: "MCAN_HAL_RX_FILTER_TYPE_DUAL", displayName: "Dual filter: ID matches sfid1 OR sfid2"},
    {name: "MCAN_HAL_RX_FILTER_TYPE_MASK", displayName: "Mask filter: (ID & mask) == (filter_id & mask)"},
    {name: "MCAN_HAL_RX_FILTER_TYPE_RANGE_NO_XIDAM", displayName: "Range filter without XIDAM mask (extended only, EFT = 11)"},
]
let Mcan_Hal_ErrorType = [
    {name: "MCAN_HAL_ERROR_NONE", displayName: "No error"},
    {name: "MCAN_HAL_ERROR_INVALID_INSTANCE", displayName: "Invalid instance pointer"},
    {name: "MCAN_HAL_ERROR_INVALID_PARAM_POINTER", displayName: "Invalid parameter pointer"},
    {name: "MCAN_HAL_ERROR_INVALID_PARAMS", displayName: "Invalid parameters"},
    {name: "MCAN_HAL_ERROR_UNSUPPORTED_FEATURE", displayName: "Unsupported operation"},
    {name: "MCAN_HAL_ERROR_HW_BUSY", displayName: "CAN transfer fail since underlying HW was busy"},
    {name: "MCAN_HAL_ERROR_INVALID_STATE", displayName: "Invalid state for the requested operation"},
    {name: "MCAN_HAL_FIFO_EMPTY", displayName: "FIFO/Event FIFO is empty — no message available to read"},
]
let Mcan_Hal_MsgLenLimits = [
    {name: "MCAN_HAL_MSG_LEN_MAX_CLASSIC_BYTES", displayName: "Maximum data length for Classic CAN (8 bytes)"},
    {name: "MCAN_HAL_MSG_LEN_MAX_FD_BYTES", displayName: "Maximum data length for CAN FD (64 bytes)"},
]
let MCAN_HAL_INTR_SRC_TX = [
    {name: "MCAN_HAL_INTR_SRC_TX_EVENT_FIFO_NEW_ENTRY", displayName: "TX Event FIFO New Entry"},
    {name: "MCAN_HAL_INTR_SRC_TX_EVENT_FIFO_WATERMARK", displayName: "TX Event FIFO Watermark Reached"},
    {name: "MCAN_HAL_INTR_SRC_TX_EVENT_FIFO_FULL", displayName: "TX Event FIFO Full"},
    {name: "MCAN_HAL_INTR_SRC_TX_EVENT_FIFO_ELEM_LOST", displayName: "TX Event FIFO Element Lost"},
    {name: "MCAN_HAL_INTR_SRC_TX_FIFO_EMPTY", displayName: "TX FIFO Empty"},
    {name: "MCAN_HAL_INTR_SRC_TX_COMPLETE", displayName: "Transmission Completed"},
    {name: "MCAN_HAL_INTR_SRC_TX_CANCEL_FINISH", displayName: "Transmission Cancellation Finished"},
    {name: "MCAN_HAL_INTR_SRC_TX_DEFAULT", displayName: "Default TX interrupt mask"},
]
let MCAN_HAL_INTR_SRC_RX = [
    {name: "MCAN_HAL_INTR_SRC_RX_FIFO0_NEW_MSG", displayName: "RX FIFO 0 New Message"},
    {name: "MCAN_HAL_INTR_SRC_RX_FIFO0_WATERMARK", displayName: "RX FIFO 0 Watermark Reached"},
    {name: "MCAN_HAL_INTR_SRC_RX_FIFO0_FULL", displayName: "RX FIFO 0 Full"},
    {name: "MCAN_HAL_INTR_SRC_RX_FIFO0_MSG_LOST", displayName: "RX FIFO 0 Message Lost"},
    {name: "MCAN_HAL_INTR_SRC_RX_FIFO1_NEW_MSG", displayName: "RX FIFO 1 New Message"},
    {name: "MCAN_HAL_INTR_SRC_RX_FIFO1_WATERMARK", displayName: "RX FIFO 1 Watermark Reached"},
    {name: "MCAN_HAL_INTR_SRC_RX_FIFO1_FULL", displayName: "RX FIFO 1 Full"},
    {name: "MCAN_HAL_INTR_SRC_RX_FIFO1_MSG_LOST", displayName: "RX FIFO 1 Message Lost"},
    {name: "MCAN_HAL_INTR_SRC_RX_HIGH_PRIORITY_MSG", displayName: "High Priority Message"},
    {name: "MCAN_HAL_INTR_SRC_RX_DEDICATED_BUF", displayName: "Message Stored to Dedicated RX Buffer"},
    {name: "MCAN_HAL_INTR_SRC_RX_DEFAULT", displayName: "Default RX interrupt mask"},
]
let MCAN_HAL_INTR_SRC_ERR = [
    {name: "MCAN_HAL_INTR_SRC_ERR_ERROR_PASSIVE", displayName: "Error Passive state change"},
    {name: "MCAN_HAL_INTR_SRC_ERR_WARNING", displayName: "Warning Status change"},
    {name: "MCAN_HAL_INTR_SRC_ERR_BUS_OFF", displayName: "Bus Off state change"},
    {name: "MCAN_HAL_INTR_SRC_ERR_WATCHDOG", displayName: "Watchdog Interrupt"},
    {name: "MCAN_HAL_INTR_SRC_ERR_PROTOCOL_ARB", displayName: "Protocol Error in Arbitration Phase"},
    {name: "MCAN_HAL_INTR_SRC_ERR_PROTOCOL_DATA", displayName: "Protocol Error in Data Phase"},
    {name: "MCAN_HAL_INTR_SRC_ERR_RESERVED_ADDR", displayName: "Access to Reserved Address"},
    {name: "MCAN_HAL_INTR_SRC_ERR_MSG_RAM_ACCESS", displayName: "Message RAM Access Failure"},
    {name: "MCAN_HAL_INTR_SRC_ERR_TIMEOUT", displayName: "Timeout Occurred"},
    {name: "MCAN_HAL_INTR_SRC_ERR_TIMESTAMP_WRAP", displayName: "Timestamp Wraparound"},
    {name: "MCAN_HAL_INTR_SRC_ERR_LOGGING_OVERFLOW", displayName: "Error Logging Overflow"},
    {name: "MCAN_HAL_INTR_SRC_ERR_BIT_ERR_UNCORRECTED", displayName: "Bit Error Uncorrected"},
    {name: "MCAN_HAL_INTR_SRC_ERR_DEFAULT", displayName: "Default error interrupt mask"},
]
let Mcan_Hal_RxFilterElementLimits = [
    {name: "MCAN_HAL_RX_STD_FILTER_ELEMENT_MAX", displayName: "Maximum number of standard ID RX filter elements supported by MCAN FD"},
    {name: "MCAN_HAL_RX_EXT_FILTER_ELEMENT_MAX", displayName: "Maximum number of extended ID RX filter elements supported by MCAN FD"},
    {name: "MCAN_HAL_RX_FILTER_ELEMENT_MAX", displayName: "Maximum number of RX filter elements supported by MCAN FD"},
]
let MCAN_HAL_PROTOCOL_CONTROLLER_STATUS = [
    {name: "MCAN_HAL_PROTOCOL_CONTROLLER_STATUS_ACT_SYNCHRONIZING", displayName: "ACT == 0b00: Controller is synchronizing (bus integration)"},
    {name: "MCAN_HAL_PROTOCOL_CONTROLLER_STATUS_ACT_IDLE", displayName: "ACT == 0b01: Controller is idle on the CAN bus"},
    {name: "MCAN_HAL_PROTOCOL_CONTROLLER_STATUS_ACT_RECEIVER", displayName: "ACT == 0b10: Controller is currently receiving a frame"},
    {name: "MCAN_HAL_PROTOCOL_CONTROLLER_STATUS_ACT_TRANSMITTER", displayName: "ACT == 0b11: Controller is currently transmitting a frame"},
    {name: "MCAN_HAL_PROTOCOL_CONTROLLER_STATUS_ACT_MASK", displayName: "Mask to extract the ACT field from the status value"},
    {name: "MCAN_HAL_PROTOCOL_CONTROLLER_STATUS_ERROR_PASSIVE", displayName: "Error Passive flag (MCAN_PSR.EP == 1)"},
    {name: "MCAN_HAL_PROTOCOL_CONTROLLER_STATUS_WARNING", displayName: "Warning Status flag (MCAN_PSR.EW == 1)"},
    {name: "MCAN_HAL_PROTOCOL_CONTROLLER_STATUS_BUS_OFF", displayName: "Bus Off flag (MCAN_PSR.BO == 1)"},
]
module.exports = {
    Mcan_Hal_StateType,
    Mcan_Hal_ProcessingModeType,
    Mcan_Hal_MsgFormatType,
    Mcan_Hal_MsgDirectionType,
    Mcan_Hal_RxFifoType,
    Mcan_Hal_RxFifoModeType,
    Mcan_Hal_TxBufferType,
    Mcan_Hal_RxFilterActionType,
    Mcan_Hal_ProtocolErrorType,
    Mcan_Hal_ActivityStateType,
    Mcan_Hal_NonMatchingFrameHandlingType,
    Mcan_Hal_LoopbackModeType,
    Mcan_Hal_RxFilterType,
    Mcan_Hal_ErrorType,
    Mcan_Hal_MsgLenLimits,
    MCAN_HAL_INTR_SRC_TX,
    MCAN_HAL_INTR_SRC_RX,
    MCAN_HAL_INTR_SRC_ERR,
    Mcan_Hal_RxFilterElementLimits,
    MCAN_HAL_PROTOCOL_CONTROLLER_STATUS,
}
/* beautify ignore:end */