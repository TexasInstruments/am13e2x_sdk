// This file is AUTO GENERATED, DO NOT EDIT manually
/* beautify ignore:start */
let DL_EPI_MODE = [
    {name: "DL_EPI_MODE_GENERAL_PURPOSE", displayName: "General-Purpose mode- wide parallel interface to CPLDs/FPGAs"},
    {name: "DL_EPI_MODE_SDRAM", displayName: "SDRAM mode- x16 single data rate SDRAM up to 50 MHz"},
    {name: "DL_EPI_MODE_HB8", displayName: "Host-Bus 8-bit mode- 8-bit MCU-style bus"},
    {name: "DL_EPI_MODE_HB16", displayName: "Host-Bus 16-bit mode- standard SRAM-style 16-bit bus"},
]
let DL_EPI_RAM_ADDR = [
    {name: "DL_EPI_RAM_ADDR_NOT_MAPPED", displayName: "External RAM area not mapped"},
    {name: "DL_EPI_RAM_ADDR_0x60000000", displayName: "External RAM mapped at 0x60000000"},
    {name: "DL_EPI_RAM_ADDR_0x80000000", displayName: "External RAM mapped at 0x80000000 (0x8000_0000 – 0x9FFF_FFFF)"},
    {name: "DL_EPI_RAM_ADDR_QUAD", displayName: "Quad chip select- CS0n not supported on AM13E2x; CS1n at 0x80000000"},
]
let DL_EPI_PER_ADDR = [
    {name: "DL_EPI_PER_ADDR_NOT_MAPPED", displayName: "External peripheral area not mapped"},
    {name: "DL_EPI_PER_ADDR_0xA0000000", displayName: "External peripheral mapped at 0xA0000000"},
    {name: "DL_EPI_PER_ADDR_0xC0000000", displayName: "External peripheral mapped at 0xC0000000"},
    {name: "DL_EPI_PER_ADDR_QUAD", displayName: "Quad chip select- CS2n at 0xA0000000, CS3n at 0xC0000000"},
]
let DL_EPI_ADDR_SIZE = [
    {name: "DL_EPI_ADDR_SIZE_256B", displayName: "256 bytes"},
    {name: "DL_EPI_ADDR_SIZE_64KB", displayName: "64 KB"},
    {name: "DL_EPI_ADDR_SIZE_16MB", displayName: "16 MB"},
    {name: "DL_EPI_ADDR_SIZE_256MB", displayName: "256 MB"},
]
let DL_EPI_NBR_SIZE = [
    {name: "DL_EPI_NBR_SIZE_BYTE", displayName: "Byte (8-bit) transactions"},
    {name: "DL_EPI_NBR_SIZE_HWORD", displayName: "Half-word (16-bit) transactions"},
    {name: "DL_EPI_NBR_SIZE_WORD", displayName: "Word (32-bit) transactions"},
]
let DL_EPI_RD_FIFO_TRIG = [
    {name: "DL_EPI_RD_FIFO_TRIG_1", displayName: "Trigger when NBRFIFO has >= 1 entry"},
    {name: "DL_EPI_RD_FIFO_TRIG_2", displayName: "Trigger when NBRFIFO has >= 2 entries"},
    {name: "DL_EPI_RD_FIFO_TRIG_4", displayName: "Trigger when NBRFIFO has >= 4 entries"},
    {name: "DL_EPI_RD_FIFO_TRIG_6", displayName: "Trigger when NBRFIFO has >= 6 entries"},
    {name: "DL_EPI_RD_FIFO_TRIG_7", displayName: "Trigger when NBRFIFO has >= 7 entries"},
    {name: "DL_EPI_RD_FIFO_TRIG_8", displayName: "Trigger when NBRFIFO has 8 entries (full)"},
]
let DL_EPI_WR_FIFO_TRIG = [
    {name: "DL_EPI_WR_FIFO_TRIG_EMPTY", displayName: "Trigger while WFIFO is empty (optimized for burst of 4)"},
    {name: "DL_EPI_WR_FIFO_TRIG_2SLOTS", displayName: "Trigger until 2 slots available (optimized for burst of 2)"},
    {name: "DL_EPI_WR_FIFO_TRIG_1SLOT", displayName: "Trigger until 1 slot available (for single writes)"},
    {name: "DL_EPI_WR_FIFO_TRIG_NOTFULL", displayName: "Trigger while WFIFO is not full"},
]
let DL_EPI_GP_DSIZE = [
    {name: "DL_EPI_GP_DSIZE_8", displayName: "8-bit data bus (EPI0S0-EPI0S7)"},
    {name: "DL_EPI_GP_DSIZE_16", displayName: "16-bit data bus (EPI0S0-EPI0S15)"},
    {name: "DL_EPI_GP_DSIZE_24", displayName: "24-bit data bus (EPI0S0-EPI0S23)"},
    {name: "DL_EPI_GP_DSIZE_32", displayName: "32-bit data bus (EPI0S0-EPI0S31) - cannot use with clock/frame/address"},
]
let DL_EPI_GP_ASIZE = [
    {name: "DL_EPI_GP_ASIZE_NONE", displayName: "No address bus"},
    {name: "DL_EPI_GP_ASIZE_4", displayName: "Up to 4-bit address (EPI0S[27-24])"},
    {name: "DL_EPI_GP_ASIZE_12", displayName: "Up to 12-bit address (EPI0S[27-16]) - cannot use with 24-bit data"},
    {name: "DL_EPI_GP_ASIZE_20", displayName: "Up to 20-bit address (EPI0S[27-8]) - only with 8-bit data"},
]
let DL_EPI_SDRAM_SIZE = [
    {name: "DL_EPI_SDRAM_SIZE_64M", displayName: "64 megabits (8 MB)"},
    {name: "DL_EPI_SDRAM_SIZE_128M", displayName: "128 megabits (16 MB)"},
    {name: "DL_EPI_SDRAM_SIZE_256M", displayName: "256 megabits (32 MB)"},
    {name: "DL_EPI_SDRAM_SIZE_512M", displayName: "512 megabits (64 MB)"},
]
let DL_EPI_SDRAM_FREQ = [
    {name: "DL_EPI_SDRAM_FREQ_15M", displayName: "EPI clock 0 to 15 MHz"},
    {name: "DL_EPI_SDRAM_FREQ_30M", displayName: "EPI clock 15 to 30 MHz"},
    {name: "DL_EPI_SDRAM_FREQ_50M", displayName: "EPI clock 30 to 50 MHz"},
    {name: "DL_EPI_SDRAM_FREQ_100M", displayName: "EPI clock 50 to 100 MHz"},
]
let DL_EPI_INTERRUPT = [
    {name: "DL_EPI_INTERRUPT_ERROR", displayName: "EPI error interrupt (WFIFO full, read stall, or timeout)"},
    {name: "DL_EPI_INTERRUPT_RD_FIFO", displayName: "EPI NBRFIFO at or above read trigger level interrupt"},
    {name: "DL_EPI_INTERRUPT_WR_FIFO", displayName: "EPI WFIFO at or below write trigger level interrupt"},
    {name: "DL_EPI_INTERRUPT_DMA_RD", displayName: "EPI read DMA done interrupt"},
    {name: "DL_EPI_INTERRUPT_DMA_WR", displayName: "EPI write DMA done interrupt"},
]
let DL_EPI_STATUS = [
    {name: "DL_EPI_STATUS_ACTIVE", displayName: "EPI is active (WFIFO not empty or write/NBR read in progress)"},
    {name: "DL_EPI_STATUS_NBRBUSY", displayName: "EPI non-blocking read is busy"},
    {name: "DL_EPI_STATUS_WBUSY", displayName: "EPI write is busy"},
    {name: "DL_EPI_STATUS_INITSEQ", displayName: "SDRAM initialization sequence in progress"},
    {name: "DL_EPI_STATUS_XFEMPTY", displayName: "External FIFO is signaling empty"},
    {name: "DL_EPI_STATUS_XFFULL", displayName: "External FIFO is signaling full"},
]
let DL_EPI_SDRAM_INIT_TIMEOUT = [
    {name: "DL_EPI_SDRAM_INIT_TIMEOUT_COUNT", displayName: "Timeout iteration count for SDRAM initialization spin-wait"},
]
let DL_EPI_ERROR = [
    {name: "DL_EPI_ERROR_TIMEOUT", displayName: "XFIFO timeout error occurred"},
    {name: "DL_EPI_ERROR_READ_STALL", displayName: "Read stalled error- read attempted while WFIFO not empty"},
    {name: "DL_EPI_ERROR_WRITE_FULL", displayName: "Write FIFO full error"},
]
let DL_EPI_SDRAM_FIXED_PARAMS = [
    {name: "DL_EPI_SDRAM_CAS_LATENCY", displayName: "SDRAM CAS latency programmed by EPI hardware (not user-configurable)"},
    {name: "DL_EPI_SDRAM_LOAD_MODE_REG_VAL", displayName: "LOAD MODE REGISTER value sent by EPI hardware during SDRAM init"},
]
module.exports = {
    DL_EPI_MODE,
    DL_EPI_RAM_ADDR,
    DL_EPI_PER_ADDR,
    DL_EPI_ADDR_SIZE,
    DL_EPI_NBR_SIZE,
    DL_EPI_RD_FIFO_TRIG,
    DL_EPI_WR_FIFO_TRIG,
    DL_EPI_GP_DSIZE,
    DL_EPI_GP_ASIZE,
    DL_EPI_SDRAM_SIZE,
    DL_EPI_SDRAM_FREQ,
    DL_EPI_INTERRUPT,
    DL_EPI_STATUS,
    DL_EPI_SDRAM_INIT_TIMEOUT,
    DL_EPI_ERROR,
    DL_EPI_SDRAM_FIXED_PARAMS,
}
/* beautify ignore:end */