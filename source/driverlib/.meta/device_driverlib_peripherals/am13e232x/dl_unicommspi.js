// This file is AUTO GENERATED, DO NOT EDIT manually
/* beautify ignore:start */
let DL_SPI_PARITY = [
    {name: "DL_SPI_PARITY_EVEN", displayName: "Use Even parity"},
    {name: "DL_SPI_PARITY_ODD", displayName: "Use Odd parity"},
    {name: "DL_SPI_PARITY_NONE", displayName: "Disable receive and transmit parity"},
]
let DL_SPI_FRAME_FORMAT = [
    {name: "DL_SPI_FRAME_FORMAT_MOTO3_POL0_PHA0", displayName: "Motorola 3 Wire with Polarity 0, Phase 0"},
    {name: "DL_SPI_FRAME_FORMAT_MOTO3_POL0_PHA1", displayName: "Motorola 3 Wire with Polarity 0, Phase 1"},
    {name: "DL_SPI_FRAME_FORMAT_MOTO3_POL1_PHA0", displayName: "Motorola 3 Wire with Polarity 1, Phase 0"},
    {name: "DL_SPI_FRAME_FORMAT_MOTO3_POL1_PHA1", displayName: "Motorola 3 Wire with Polarity 1, Phase 1"},
    {name: "DL_SPI_FRAME_FORMAT_MOTO4_POL0_PHA0", displayName: "Motorola 4 Wire with Polarity 0, Phase 0"},
    {name: "DL_SPI_FRAME_FORMAT_MOTO4_POL0_PHA1", displayName: "Motorola 4 Wire with Polarity 0, Phase 1"},
    {name: "DL_SPI_FRAME_FORMAT_MOTO4_POL1_PHA0", displayName: "Motorola 4 Wire with Polarity 1, Phase 0"},
    {name: "DL_SPI_FRAME_FORMAT_MOTO4_POL1_PHA1", displayName: "Motorola 4 Wire with Polarity 1, Phase 1"},
    {name: "DL_SPI_FRAME_FORMAT_TI_SYNC", displayName: "TI Sync Frame Format"},
]
let DL_SPI_MODE = [
    {name: "DL_SPI_MODE_CONTROLLER", displayName: "Controller mode"},
    {name: "DL_SPI_MODE_PERIPHERAL", displayName: "Peripheral mode"},
]
let DL_SPI_BIT_ORDER = [
    {name: "DL_SPI_BIT_ORDER_MSB_FIRST", displayName: "MSB First"},
    {name: "DL_SPI_BIT_ORDER_LSB_FIRST", displayName: "LSB First"},
]
let DL_SPI_DATA_SIZE = [
    {name: "DL_SPI_DATA_SIZE_4", displayName: "Data size 4 bits"},
    {name: "DL_SPI_DATA_SIZE_5", displayName: "Data size 5 bits"},
    {name: "DL_SPI_DATA_SIZE_6", displayName: "Data size 6 bits"},
    {name: "DL_SPI_DATA_SIZE_7", displayName: "Data size 7 bits"},
    {name: "DL_SPI_DATA_SIZE_8", displayName: "Data size 8 bits"},
    {name: "DL_SPI_DATA_SIZE_9", displayName: "Data size 9 bits"},
    {name: "DL_SPI_DATA_SIZE_10", displayName: "Data size 10 bits"},
    {name: "DL_SPI_DATA_SIZE_11", displayName: "Data size 11 bits"},
    {name: "DL_SPI_DATA_SIZE_12", displayName: "Data size 12 bits"},
    {name: "DL_SPI_DATA_SIZE_13", displayName: "Data size 13 bits"},
    {name: "DL_SPI_DATA_SIZE_14", displayName: "Data size 14 bits"},
    {name: "DL_SPI_DATA_SIZE_15", displayName: "Data size 15 bits"},
    {name: "DL_SPI_DATA_SIZE_16", displayName: "Data size 16 bits"},
]
let DL_SPI_TX_FIFO_LEVEL = [
    {name: "DL_SPI_TX_FIFO_LEVEL_3_4_EMPTY", displayName: "Interrupt triggers when TX FIFO <= 3/4 empty"},
    {name: "DL_SPI_TX_FIFO_LEVEL_1_2_EMPTY", displayName: "Interrupt triggers when TX FIFO <= 1/2 empty (default)"},
    {name: "DL_SPI_TX_FIFO_LEVEL_1_4_EMPTY", displayName: "Interrupt triggers when TX FIFO <= 1/4 empty"},
    {name: "DL_SPI_TX_FIFO_LEVEL_NOT_FULL", displayName: "Interrupt triggers when TX FIFO is not totally full"},
    {name: "DL_SPI_TX_FIFO_LEVEL_EMPTY", displayName: "Interrupt triggers when TX FIFO is empty"},
    {name: "DL_SPI_TX_FIFO_LEVEL_ALMOST_EMPTY", displayName: "Interrupt triggers when TX FIFO <= 1"},
    {name: "DL_SPI_TX_FIFO_LEVEL_ALMOST_FULL", displayName: "Interrupt triggers when TX FIFO >= (MAX FIFO LEN) - 1"},
]
let DL_SPI_RX_FIFO_LEVEL = [
    {name: "DL_SPI_RX_FIFO_LEVEL_FULL", displayName: "Interrupt triggers when RX FIFO is full"},
    {name: "DL_SPI_RX_FIFO_LEVEL_3_4_FULL", displayName: "Interrupt triggers when RX FIFO >= 3/4 full"},
    {name: "DL_SPI_RX_FIFO_LEVEL_1_2_FULL", displayName: "Interrupt triggers when RX FIFO >= 1/2 full (default)"},
    {name: "DL_SPI_RX_FIFO_LEVEL_1_4_FULL", displayName: "Interrupt triggers when RX FIFO >= 1/4 full"},
    {name: "DL_SPI_RX_FIFO_LEVEL_NOT_EMPTY", displayName: "Interrupt triggers when RX FIFO is not empty"},
    {name: "DL_SPI_RX_FIFO_LEVEL_ALMOST_FULL", displayName: "Interrupt triggers when RX FIFO >= (MAX FIFO LEN) - 1"},
    {name: "DL_SPI_RX_FIFO_LEVEL_ALMOST_EMPTY", displayName: "Interrupt triggers when RX FIFO <= 1"},
]
let DL_SPI_IIDX = [
    {name: "DL_SPI_IIDX_DMA_DONE_TX", displayName: "SPI interrupt index for DMA Done 1 event for transmit"},
    {name: "DL_SPI_IIDX_DMA_DONE_RX", displayName: "SPI interrupt index for DMA Done 1 event for receive"},
    {name: "DL_SPI_IIDX_IDLE", displayName: "SPI interrupt index for SPI to signal it has finished transfers and changed into idle mode"},
    {name: "DL_SPI_IIDX_TX_EMPTY", displayName: "SPI interrupt index for transmit FIFO empty"},
    {name: "DL_SPI_IIDX_TX", displayName: "SPI interrupt index for transmit FIFO"},
    {name: "DL_SPI_IIDX_RX", displayName: "SPI interrupt index for receive FIFO"},
    {name: "DL_SPI_IIDX_RX_FULL", displayName: "SPI interrupt index for receive FIFO full"},
    {name: "DL_SPI_IIDX_TX_UNDERFLOW", displayName: "SPI interrupt index for transmit FIFO underflow"},
    {name: "DL_SPI_IIDX_PARITY_ERROR", displayName: "SPI interrupt index for parity error"},
    {name: "DL_SPI_IIDX_RX_OVERFLOW", displayName: "SPI interrupt index for receive FIFO overflow"},
    {name: "DL_SPI_IIDX_PREIRQ_RX", displayName: "SPI interrupt index for PREIRQ RX"},
    {name: "DL_SPI_IIDX_PREIRQ_TX", displayName: "SPI interrupt index for PREIRQ TX"},
]
let DL_SPI_CLOCK_DIVIDE_RATIO = [
    {name: "DL_SPI_CLOCK_DIVIDE_RATIO_1", displayName: "Divide ratio set to 1"},
    {name: "DL_SPI_CLOCK_DIVIDE_RATIO_2", displayName: "Divide ratio set to 2"},
    {name: "DL_SPI_CLOCK_DIVIDE_RATIO_3", displayName: "Divide ratio set to 3"},
    {name: "DL_SPI_CLOCK_DIVIDE_RATIO_4", displayName: "Divide ratio set to 4"},
    {name: "DL_SPI_CLOCK_DIVIDE_RATIO_5", displayName: "Divide ratio set to 5"},
    {name: "DL_SPI_CLOCK_DIVIDE_RATIO_6", displayName: "Divide ratio set to 6"},
    {name: "DL_SPI_CLOCK_DIVIDE_RATIO_7", displayName: "Divide ratio set to 7"},
    {name: "DL_SPI_CLOCK_DIVIDE_RATIO_8", displayName: "Divide ratio set to 8"},
]
let DL_SPI_CLOCK = [
    {name: "DL_SPI_CLOCK_BUSCLK", displayName: "BUSCLK"},
]
let DL_SPI_INTERRUPT = [
    {name: "DL_SPI_INTERRUPT_DMA_DONE_TX", displayName: "DMA done 1 event for transmit interrupt"},
    {name: "DL_SPI_INTERRUPT_DMA_DONE_RX", displayName: "DMA done 1 event for receive interrupt"},
    {name: "DL_SPI_INTERRUPT_DMA_PREIRQ_RX", displayName: "DMA done 1 event for PREIRQ RX interrupt"},
    {name: "DL_SPI_INTERRUPT_DMA_PREIRQ_TX", displayName: "DMA done 1 event for PREIRQ TX interrupt"},
    {name: "DL_SPI_INTERRUPT_IDLE", displayName: "SPI has finished transfers and changed into idle mode interrupt"},
    {name: "DL_SPI_INTERRUPT_TX_EMPTY", displayName: "Transmit FIFO empty interrupt"},
    {name: "DL_SPI_INTERRUPT_TX", displayName: "Transmit FIFO interrupt"},
    {name: "DL_SPI_INTERRUPT_RX", displayName: "Receive FIFO interrupt"},
    {name: "DL_SPI_INTERRUPT_RX_FULL", displayName: "Receive FIFO full interrupt"},
    {name: "DL_SPI_INTERRUPT_TX_UNDERFLOW", displayName: "Transmit FIFO underflow interrupt"},
    {name: "DL_SPI_INTERRUPT_PARITY_ERROR", displayName: "Parity error"},
    {name: "DL_SPI_INTERRUPT_RX_OVERFLOW", displayName: "Receive FIFO overflow interrupt"},
]
let DL_SPI_DMA_INTERRUPT_RX = [
    {name: "DL_SPI_DMA_INTERRUPT_RX", displayName: "SPI interrupt for enabling SPI receive as DMA trigger"},
]
module.exports = {
    DL_SPI_PARITY,
    DL_SPI_FRAME_FORMAT,
    DL_SPI_MODE,
    DL_SPI_BIT_ORDER,
    DL_SPI_DATA_SIZE,
    DL_SPI_TX_FIFO_LEVEL,
    DL_SPI_RX_FIFO_LEVEL,
    DL_SPI_IIDX,
    DL_SPI_CLOCK_DIVIDE_RATIO,
    DL_SPI_CLOCK,
    DL_SPI_INTERRUPT,
    DL_SPI_DMA_INTERRUPT_RX,
}
/* beautify ignore:end */