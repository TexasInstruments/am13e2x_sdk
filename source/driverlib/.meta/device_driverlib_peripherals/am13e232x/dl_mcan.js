// This file is AUTO GENERATED, DO NOT EDIT manually
/* beautify ignore:start */
let DL_MCAN_INSTANCE = [
    {name: "DL_MCAN_INSTANCE_0", displayName: "Selects CANFD instance 0 of device"},
]
let DL_MCAN_FCLK_DIV = [
    {name: "DL_MCAN_FCLK_DIV_1", displayName: "Clock divider 1"},
    {name: "DL_MCAN_FCLK_DIV_2", displayName: "Clock divider 2"},
    {name: "DL_MCAN_FCLK_DIV_4", displayName: "Clock divider 4"},
]
let DL_MCAN_INTR_LINE_NUM = [
    {name: "DL_MCAN_INTR_LINE_NUM_0", displayName: "MCAN interrupt line 0"},
    {name: "DL_MCAN_INTR_LINE_NUM_1", displayName: "MCAN interrupt line 1"},
]
let DL_MCAN_ID_TYPE = [
    {name: "DL_MCAN_ID_TYPE_11_BIT", displayName: "11bit MCAN Identifier"},
    {name: "DL_MCAN_ID_TYPE_29_BIT", displayName: "29bit MCAN Identifier"},
]
let DL_MCAN_OPERATION_MODE = [
    {name: "DL_MCAN_OPERATION_MODE_NORMAL", displayName: "MCAN normal mode"},
    {name: "DL_MCAN_OPERATION_MODE_SW_INIT", displayName: "MCAN SW initialization mode"},
]
let DL_MCAN_MEM_TYPE = [
    {name: "DL_MCAN_MEM_TYPE_BUF", displayName: "MCAN Msg RAM buffers"},
    {name: "DL_MCAN_MEM_TYPE_FIFO", displayName: "MCAN Msg RAM FIFO/Queue"},
]
let DL_MCAN_RX_FIFO_NUM = [
    {name: "DL_MCAN_RX_FIFO_NUM_0", displayName: "MCAN Rx FIFO 0"},
    {name: "DL_MCAN_RX_FIFO_NUM_1", displayName: "MCAN Rx FIFO 1"},
]
let DL_MCAN_PIN_TYPE = [
    {name: "DL_MCAN_PIN_TYPE_RX", displayName: "MCAN Rx Pin"},
    {name: "DL_MCAN_PIN_TYPE_TX", displayName: "MCAN Tx Pin"},
]
let DL_MCAN_ELEM_SIZE = [
    {name: "DL_MCAN_ELEM_SIZE_8BYTES", displayName: "8 byte data field"},
    {name: "DL_MCAN_ELEM_SIZE_12BYTES", displayName: "12 byte data field"},
    {name: "DL_MCAN_ELEM_SIZE_16BYTES", displayName: "16 byte data field"},
    {name: "DL_MCAN_ELEM_SIZE_20BYTES", displayName: "20 byte data field"},
    {name: "DL_MCAN_ELEM_SIZE_24BYTES", displayName: "24 byte data field"},
    {name: "DL_MCAN_ELEM_SIZE_32BYTES", displayName: "32 byte data field"},
    {name: "DL_MCAN_ELEM_SIZE_48BYTES", displayName: "48 byte data field"},
    {name: "DL_MCAN_ELEM_SIZE_64BYTES", displayName: "64 byte data field"},
]
let DL_MCAN_TIMEOUT_SELECT = [
    {name: "DL_MCAN_TIMEOUT_SELECT_CONT", displayName: "Continuous operation Mode"},
    {name: "DL_MCAN_TIMEOUT_SELECT_TX_EVENT_FIFO", displayName: "Timeout controlled by Tx Event FIFO"},
    {name: "DL_MCAN_TIMEOUT_SELECT_RX_FIFO0", displayName: "Timeout controlled by Rx FIFO 0"},
    {name: "DL_MCAN_TIMEOUT_SELECT_RX_FIFO1", displayName: "Timeout controlled by Rx FIFO 1"},
]
let DL_MCAN_INTR_SRC_MCAN = [
    {name: "DL_MCAN_INTR_SRC_MCAN_EXT_TS", displayName: "MCAN interrupt source was triggered by external time stamp"},
    {name: "DL_MCAN_INTR_SRC_MCAN_LINE_0", displayName: "MCAN interrupt source was triggered by Line 0"},
    {name: "DL_MCAN_INTR_SRC_MCAN_LINE_1", displayName: "MCAN interrupt source was triggered by Line 1"},
]
let DL_MCAN_ECC_ERR_TYPE = [
    {name: "DL_MCAN_ECC_ERR_TYPE_SEC", displayName: "ECC Single Error Correction"},
    {name: "DL_MCAN_ECC_ERR_TYPE_DED", displayName: "ECC Double Error Detection"},
]
let DL_MCAN_LPBK_MODE = [
    {name: "DL_MCAN_LPBK_MODE_INTERNAL", displayName: "Internal Loop Back Mode This mode can be used for hot self-test and this mode will not affect bus state"},
    {name: "DL_MCAN_LPBK_MODE_EXTERNAL", displayName: "External Loop Back Mode In this mode, MCAN the M_CAN treats its own transmitted messages as received messages and stores them (if they pass acceptance filtering) into an Rx Buffer or an Rx FIFO"},
]
let DL_MCAN_COM_STATE = [
    {name: "DL_MCAN_COM_STATE_SYNCHRONIZING", displayName: "MCAN is synchronizing on CAN communication"},
    {name: "DL_MCAN_COM_STATE_IDLE", displayName: "MCAN is neither receiver nor transmitter"},
    {name: "DL_MCAN_COM_STATE_RECEIVER", displayName: "MCAN is operating as receiver"},
    {name: "DL_MCAN_COM_STATE_TRANSMITTER", displayName: "MCAN is operating as transmitter"},
]
let DL_MCAN_ERR_CODE = [
    {name: "DL_MCAN_ERR_CODE_NO_ERROR", displayName: "No error occurred since LEC has been reset by successful reception or transmission"},
    {name: "DL_MCAN_ERR_CODE_STUFF_ERROR", displayName: "More than 5 equal bits in a sequence have occurred in a part of a received message where this is not allowed"},
    {name: "DL_MCAN_ERR_CODE_FORM_ERROR", displayName: "A fixed format part of a received frame has the wrong format"},
    {name: "DL_MCAN_ERR_CODE_ACK_ERROR", displayName: "The message transmitted by the M_CAN was not acknowledged by another node"},
    {name: "DL_MCAN_ERR_CODE_BIT1_ERROR", displayName: "During the transmission of a message (with the exception of the arbitration field), the device wanted to send a recessive level (bit of logical value 1), but the monitored bus value was dominant"},
    {name: "DL_MCAN_ERR_CODE_BIT0_ERROR", displayName: "During the transmission of a message (or acknowledge bit, or active error flag, or overload flag), the device wanted to send a dominant level (data or identifier bit logical value 0), but the monitored bus value was recessive"},
    {name: "DL_MCAN_ERR_CODE_CRC_ERROR", displayName: "The CRC check sum of a received message was incorrect"},
    {name: "DL_MCAN_ERR_CODE_NO_CHANGE", displayName: "Any read access to the Protocol Status Register re-initializes the LEC to 7"},
]
let DL_MCAN_CLOCK_DIVIDE = [
    {name: "DL_MCAN_CLOCK_DIVIDE_1", displayName: "Divide MCAN clock by 1"},
    {name: "DL_MCAN_CLOCK_DIVIDE_2", displayName: "Divide MCAN clock by 2"},
    {name: "DL_MCAN_CLOCK_DIVIDE_4", displayName: "Divide MCAN clock by 4"},
]
let DL_MCAN_IIDX = [
    {name: "DL_MCAN_IIDX_WAKEUP", displayName: "Interrupt index for MCAN clock stop wake up interrupt pending"},
    {name: "DL_MCAN_IIDX_TIMESTAMP_OVERFLOW", displayName: "Interrupt index for MCAN external timestamp counter overflow interrupt pending"},
    {name: "DL_MCAN_IIDX_DOUBLE_ERROR_DETECTION", displayName: "Interrupt index for MCAN message RAM double error detection interrupt pending"},
    {name: "DL_MCAN_IIDX_SINGLE_ERROR_CORRECTION", displayName: "Interrupt index for MCAN message RAM single error correction interrupt pending"},
    {name: "DL_MCAN_IIDX_LINE1", displayName: "Interrupt index for MCAN interrupt line 1 interrupt pending"},
    {name: "DL_MCAN_IIDX_LINE0", displayName: "Interrupt index for MCAN interrupt line 0 interrupt pending"},
]
let DL_MCAN_INTERRUPT = [
    {name: "DL_MCAN_INTERRUPT_ARA", displayName: "Access to Reserved Address interrupt"},
    {name: "DL_MCAN_INTERRUPT_PED", displayName: "Protocol Error in Data Phase interrupt"},
    {name: "DL_MCAN_INTERRUPT_PEA", displayName: "Protocol Error in Arbitration Phase interrupt"},
    {name: "DL_MCAN_INTERRUPT_WDI", displayName: "Watchdog interrupt"},
    {name: "DL_MCAN_INTERRUPT_BO", displayName: "Bus_Off Status interrupt"},
    {name: "DL_MCAN_INTERRUPT_EW", displayName: "Warning Status interrupt"},
    {name: "DL_MCAN_INTERRUPT_EP", displayName: "Error Passive interrupt"},
    {name: "DL_MCAN_INTERRUPT_ELO", displayName: "Error Logging Overflow interrupt"},
    {name: "DL_MCAN_INTERRUPT_BEU", displayName: "Bit Error Uncorrected"},
    {name: "DL_MCAN_INTERRUPT_DRX", displayName: "Message Stored to Dedicated Rx Buffer interrupt"},
    {name: "DL_MCAN_INTERRUPT_TOO", displayName: "Timeout Occurred interrupt"},
    {name: "DL_MCAN_INTERRUPT_MRAF", displayName: "Message RAM Access Failure interrupt"},
    {name: "DL_MCAN_INTERRUPT_TSW", displayName: "Timestamp Wraparound interrupt"},
    {name: "DL_MCAN_INTERRUPT_TEFL", displayName: "Tx Event FIFO Element Lost interrupt"},
    {name: "DL_MCAN_INTERRUPT_TEFF", displayName: "Tx Event FIFO Full interrupt"},
    {name: "DL_MCAN_INTERRUPT_TEFW", displayName: "Tx Event FIFO Watermark Reached interrupt"},
    {name: "DL_MCAN_INTERRUPT_TEFN", displayName: "Tx Event FIFO New Entry interrupt"},
    {name: "DL_MCAN_INTERRUPT_TFE", displayName: "Tx FIFO Empty interrupt"},
    {name: "DL_MCAN_INTERRUPT_TCF", displayName: "Transmission Cancellation Finished interrupt"},
    {name: "DL_MCAN_INTERRUPT_TC", displayName: "Transmission Completed interrupt"},
    {name: "DL_MCAN_INTERRUPT_HPM", displayName: "High Priority Message interrupt"},
    {name: "DL_MCAN_INTERRUPT_RF1L", displayName: "Rx FIFO 1 Message Lost interrupt"},
    {name: "DL_MCAN_INTERRUPT_RF1F", displayName: "Rx FIFO 1 Full interrupt"},
    {name: "DL_MCAN_INTERRUPT_RF1W", displayName: "Rx FIFO 1 Watermark Reached interrupt"},
    {name: "DL_MCAN_INTERRUPT_RF1N", displayName: "Rx FIFO 1 New Message interrupt"},
    {name: "DL_MCAN_INTERRUPT_RF0L", displayName: "Rx FIFO 0 Message Lost interrupt"},
    {name: "DL_MCAN_INTERRUPT_RF0F", displayName: "Rx FIFO 0 Full interrupt"},
    {name: "DL_MCAN_INTERRUPT_RF0W", displayName: "Rx FIFO 0 Watermark interrupt"},
    {name: "DL_MCAN_INTERRUPT_RF0N", displayName: "Rx FIFO 0 New Message interrupt"},
]
let DL_MCAN_INTERRUPT_IMASK = [
    {name: "DL_MCAN_INTERRUPT_WAKEUP", displayName: "Clock Stop Wake Up interrupt"},
    {name: "DL_MCAN_INTERRUPT_TIMESTAMP_OVERFLOW", displayName: "External Timestamp Counter Overflow interrupt"},
    {name: "DL_MCAN_INTERRUPT_DOUBLE_ERROR_DETECTION", displayName: "Message RAM Double Error Detection interrupt"},
    {name: "DL_MCAN_INTERRUPT_SINGLE_ERROR_CORRECTION", displayName: "Message RAM Single Error Correction interrupt"},
    {name: "DL_MCAN_INTERRUPT_LINE1", displayName: "MCAN Interrupt Line 1"},
    {name: "DL_MCAN_INTERRUPT_LINE0", displayName: "MCAN Interrupt Line 0"},
]
let DL_MCAN_INTR_SRC = [
    {name: "DL_MCAN_INTR_SRC_RX_FIFO0_NEW_MSG", displayName: "Rx FIFO 0 New Message interrupt"},
    {name: "DL_MCAN_INTR_SRC_RX_FIFO0_WATERMARK", displayName: "Rx FIFO 0 Watermark Reached interrupt"},
    {name: "DL_MCAN_INTR_SRC_RX_FIFO0_FULL", displayName: "Rx FIFO 0 Full interrupt"},
    {name: "DL_MCAN_INTR_SRC_RX_FIFO0_MSG_LOST", displayName: "Rx FIFO 0 Message Lost interrupt"},
    {name: "DL_MCAN_INTR_SRC_RX_FIFO1_NEW_MSG", displayName: "Rx FIFO 1 New Message interrupt"},
    {name: "DL_MCAN_INTR_SRC_RX_FIFO1_WATERMARK", displayName: "Rx FIFO 1 Watermark Reached interrupt"},
    {name: "DL_MCAN_INTR_SRC_RX_FIFO1_FULL", displayName: "Rx FIFO 1 Full interrupt"},
    {name: "DL_MCAN_INTR_SRC_RX_FIFO1_MSG_LOST", displayName: "Rx FIFO 1 Message Lost interrupt"},
    {name: "DL_MCAN_INTR_SRC_HIGH_PRIO_MSG", displayName: "High Priority Message interrupt"},
    {name: "DL_MCAN_INTR_SRC_TRANS_COMPLETE", displayName: "Transmission Completed interrupt"},
    {name: "DL_MCAN_INTR_SRC_TRANS_CANCEL_FINISH", displayName: "Transmission Cancellation Finished interrupt"},
    {name: "DL_MCAN_INTR_SRC_TX_FIFO_EMPTY", displayName: "Tx FIFO Empty interrupt"},
    {name: "DL_MCAN_INTR_SRC_TX_EVT_FIFO_NEW_ENTRY", displayName: "Tx Event FIFO New Entry interrupt"},
    {name: "DL_MCAN_INTR_SRC_TX_EVT_FIFO_WATERMARK", displayName: "Tx Event FIFO Watermark Reached interrupt"},
    {name: "DL_MCAN_INTR_SRC_TX_EVT_FIFO_FULL", displayName: "Tx Event FIFO Full interrupt"},
    {name: "DL_MCAN_INTR_SRC_TX_EVT_FIFO_ELEM_LOST", displayName: "Tx Event FIFO Element Lost interrupt"},
    {name: "DL_MCAN_INTR_SRC_TIMESTAMP_WRAPAROUND", displayName: "Timestamp Wraparound interrupt"},
    {name: "DL_MCAN_INTR_SRC_MSG_RAM_ACCESS_FAILURE", displayName: "Message RAM Access Failure interrupt"},
    {name: "DL_MCAN_INTR_SRC_TIMEOUT", displayName: "Timeout Occurred interrupt"},
    {name: "DL_MCAN_INTR_SRC_DEDICATED_RX_BUFF_MSG", displayName: "Message stored to Dedicated Rx Buffer interrupt"},
    {name: "DL_MCAN_INTR_SRC_BIT_ERR_UNCORRECTED", displayName: "Bit Error Uncorrected interrupt"},
    {name: "DL_MCAN_INTR_SRC_ERR_LOG_OVRFLW", displayName: "Error Logging Overflow interrupt"},
    {name: "DL_MCAN_INTR_SRC_ERR_PASSIVE", displayName: "Error Passive interrupt"},
    {name: "DL_MCAN_INTR_SRC_WARNING_STATUS", displayName: "Warning Status interrupt"},
    {name: "DL_MCAN_INTR_SRC_BUS_OFF_STATUS", displayName: "Bus_Off Status interrupt"},
    {name: "DL_MCAN_INTR_SRC_WATCHDOG", displayName: "Watchdog Interrupt interrupt"},
    {name: "DL_MCAN_INTR_SRC_PROTOCOL_ERR_ARB", displayName: "Protocol Error in Arbitration Phase interrupt"},
    {name: "DL_MCAN_INTR_SRC_PROTOCOL_ERR_DATA", displayName: "Protocol Error in Data Phase interrupt"},
    {name: "DL_MCAN_INTR_SRC_RES_ADDR_ACCESS", displayName: "Access to Reserved Address interrupt"},
]
module.exports = {
    DL_MCAN_INSTANCE,
    DL_MCAN_FCLK_DIV,
    DL_MCAN_INTR_LINE_NUM,
    DL_MCAN_ID_TYPE,
    DL_MCAN_OPERATION_MODE,
    DL_MCAN_MEM_TYPE,
    DL_MCAN_RX_FIFO_NUM,
    DL_MCAN_PIN_TYPE,
    DL_MCAN_ELEM_SIZE,
    DL_MCAN_TIMEOUT_SELECT,
    DL_MCAN_INTR_SRC_MCAN,
    DL_MCAN_ECC_ERR_TYPE,
    DL_MCAN_LPBK_MODE,
    DL_MCAN_COM_STATE,
    DL_MCAN_ERR_CODE,
    DL_MCAN_CLOCK_DIVIDE,
    DL_MCAN_IIDX,
    DL_MCAN_INTERRUPT,
    DL_MCAN_INTERRUPT_IMASK,
    DL_MCAN_INTR_SRC,
}
/* beautify ignore:end */