// This file is AUTO GENERATED, DO NOT EDIT manually
/* beautify ignore:start */
let DL_ECAT_SS_GPIN_GRP_CAP_TRIGGER = [
    {name: "DL_ECAT_SS_GPIN_GRP_CAP_TRIGGER_NONE", displayName: "No capture trigger (register follows GPIN directly)"},
    {name: "DL_ECAT_SS_GPIN_GRP_CAP_TRIGGER_SYNC0", displayName: "Capture on SYNC0 pulse"},
    {name: "DL_ECAT_SS_GPIN_GRP_CAP_TRIGGER_SYNC1", displayName: "Capture on SYNC1 pulse"},
    {name: "DL_ECAT_SS_GPIN_GRP_CAP_TRIGGER_LATCH0", displayName: "Capture on LATCH0 event"},
    {name: "DL_ECAT_SS_GPIN_GRP_CAP_TRIGGER_LATCH1", displayName: "Capture on LATCH1 event"},
    {name: "DL_ECAT_SS_GPIN_GRP_CAP_TRIGGER_SOF", displayName: "Capture on SOF (Start-of-Frame)"},
    {name: "DL_ECAT_SS_GPIN_GRP_CAP_TRIGGER_EOF", displayName: "Capture on EOF (End-of-Frame)"},
]
let DL_ECAT_SS_GPOUT_GRP_CAP_TRIGGER = [
    {name: "DL_ECAT_SS_GPOUT_GRP_CAP_TRIGGER_NONE", displayName: "No capture trigger (GPO follows EtherCAT master writes directly)"},
    {name: "DL_ECAT_SS_GPOUT_GRP_CAP_TRIGGER_SYNC0", displayName: "Capture on SYNC0 pulse"},
    {name: "DL_ECAT_SS_GPOUT_GRP_CAP_TRIGGER_SYNC1", displayName: "Capture on SYNC1 pulse"},
    {name: "DL_ECAT_SS_GPOUT_GRP_CAP_TRIGGER_LATCH0", displayName: "Capture on LATCH0 event"},
]
let DL_ECAT_SS_LATCH_SOURCE = [
    {name: "DL_ECAT_SS_LATCH_SOURCE_PIN_LATCH0", displayName: "ECAT_LATCH0 physical input pad (default for LATCH0)"},
    {name: "DL_ECAT_SS_LATCH_SOURCE_PIN_LATCH1", displayName: "ECAT_LATCH1 physical input pad (default for LATCH1)"},
    {name: "DL_ECAT_SS_LATCH_SOURCE_CPU_NMI", displayName: "CPU NMI signal"},
    {name: "DL_ECAT_SS_LATCH_SOURCE_INPUTXBAR_1", displayName: "Input XBAR output 1"},
    {name: "DL_ECAT_SS_LATCH_SOURCE_INPUTXBAR_2", displayName: "Input XBAR output 2"},
    {name: "DL_ECAT_SS_LATCH_SOURCE_INPUTXBAR_3", displayName: "Input XBAR output 3"},
    {name: "DL_ECAT_SS_LATCH_SOURCE_INPUTXBAR_4", displayName: "Input XBAR output 4"},
    {name: "DL_ECAT_SS_LATCH_SOURCE_INPUTXBAR_5", displayName: "Input XBAR output 5"},
    {name: "DL_ECAT_SS_LATCH_SOURCE_INPUTXBAR_6", displayName: "Input XBAR output 6"},
    {name: "DL_ECAT_SS_LATCH_SOURCE_INPUTXBAR_7", displayName: "Input XBAR output 7"},
    {name: "DL_ECAT_SS_LATCH_SOURCE_INPUTXBAR_8", displayName: "Input XBAR output 8"},
    {name: "DL_ECAT_SS_LATCH_SOURCE_INPUTXBAR_9", displayName: "Input XBAR output 9"},
    {name: "DL_ECAT_SS_LATCH_SOURCE_INPUTXBAR_10", displayName: "Input XBAR output 10"},
    {name: "DL_ECAT_SS_LATCH_SOURCE_INPUTXBAR_11", displayName: "Input XBAR output 11"},
    {name: "DL_ECAT_SS_LATCH_SOURCE_INPUTXBAR_12", displayName: "Input XBAR output 12"},
    {name: "DL_ECAT_SS_LATCH_SOURCE_INPUTXBAR_13", displayName: "Input XBAR output 13"},
    {name: "DL_ECAT_SS_LATCH_SOURCE_INPUTXBAR_14", displayName: "Input XBAR output 14"},
    {name: "DL_ECAT_SS_LATCH_SOURCE_INPUTXBAR_15", displayName: "Input XBAR output 15"},
    {name: "DL_ECAT_SS_LATCH_SOURCE_INPUTXBAR_16", displayName: "Input XBAR output 16"},
    {name: "DL_ECAT_SS_LATCH_SOURCE_PWMXBAR_1", displayName: "PWM XBAR output 1"},
    {name: "DL_ECAT_SS_LATCH_SOURCE_PWMXBAR_2", displayName: "PWM XBAR output 2"},
    {name: "DL_ECAT_SS_LATCH_SOURCE_PWMXBAR_3", displayName: "PWM XBAR output 3"},
    {name: "DL_ECAT_SS_LATCH_SOURCE_PWMXBAR_4", displayName: "PWM XBAR output 4"},
    {name: "DL_ECAT_SS_LATCH_SOURCE_PWMXBAR_5", displayName: "PWM XBAR output 5"},
    {name: "DL_ECAT_SS_LATCH_SOURCE_PWMXBAR_6", displayName: "PWM XBAR output 6"},
    {name: "DL_ECAT_SS_LATCH_SOURCE_PWMXBAR_7", displayName: "PWM XBAR output 7"},
    {name: "DL_ECAT_SS_LATCH_SOURCE_PWMXBAR_8", displayName: "PWM XBAR output 8"},
]
let DL_ECAT_SS_EEPROM_SIZE = [
    {name: "DL_ECAT_SS_EEPROM_SIZE_LESS_THAN_16K", displayName: "EEPROM size is less than 16 Kbit"},
    {name: "DL_ECAT_SS_EEPROM_SIZE_16K_OR_GREATER", displayName: "EEPROM size is 16 Kbit or greater"},
]
let DL_ECAT_SS_INTERRUPT = [
    {name: "DL_ECAT_SS_INTERRUPT_SYNC0", displayName: "ECAT_SS SYNC0 interrupt"},
    {name: "DL_ECAT_SS_INTERRUPT_SYNC1", displayName: "ECAT_SS SYNC1 interrupt"},
    {name: "DL_ECAT_SS_INTERRUPT_PDI_IRQ", displayName: "ECAT_SS PDI/AL IRQ interrupt"},
    {name: "DL_ECAT_SS_INTERRUPT_DMA_DONE", displayName: "ECAT_SS DMA transfer complete interrupt"},
    {name: "DL_ECAT_SS_INTERRUPT_TIMEOUT_ERR", displayName: "ECAT_SS PDI bus timeout error interrupt"},
    {name: "DL_ECAT_SS_INTERRUPT_MASTER_RESET", displayName: "ECAT_SS EtherCAT master reset interrupt"},
]
let DL_ECAT_SS_RESET_DEST = [
    {name: "DL_ECAT_SS_RESET_DEST_CPU_RESET", displayName: "Route EtherCAT ResetOut to CPU reset"},
    {name: "DL_ECAT_SS_RESET_DEST_CPU_NMI", displayName: "Route EtherCAT ResetOut to CPU NMI"},
    {name: "DL_ECAT_SS_RESET_DEST_CPU_INT", displayName: "Route EtherCAT ResetOut to CPU interrupt"},
    {name: "DL_ECAT_SS_RESET_DEST_DEVICE_RESET", displayName: "Route EtherCAT ResetOut to device reset"},
]
let DL_ECAT_SS_LED_OPTION = [
    {name: "DL_ECAT_SS_LED_OPTION_STATE", displayName: "Connect the STATE LED signal to its I/O pad"},
    {name: "DL_ECAT_SS_LED_OPTION_ERR", displayName: "Connect the ERR LED signal to its I/O pad"},
    {name: "DL_ECAT_SS_LED_OPTION_RUN", displayName: "Connect the RUN LED signal to its I/O pad"},
]
let DL_ECAT_SS_GPIN_PIN = [
    {name: "DL_ECAT_SS_GPIN_PIN_0", displayName: "GPI pin 0 bitmask"},
    {name: "DL_ECAT_SS_GPIN_PIN_1", displayName: "GPI pin 1 bitmask"},
    {name: "DL_ECAT_SS_GPIN_PIN_2", displayName: "GPI pin 2 bitmask"},
    {name: "DL_ECAT_SS_GPIN_PIN_3", displayName: "GPI pin 3 bitmask"},
]
let DL_ECAT_SS_GPOUT_PIN = [
    {name: "DL_ECAT_SS_GPOUT_PIN_0", displayName: "GPO pin 0 bitmask"},
    {name: "DL_ECAT_SS_GPOUT_PIN_1", displayName: "GPO pin 1 bitmask"},
    {name: "DL_ECAT_SS_GPOUT_PIN_2", displayName: "GPO pin 2 bitmask"},
    {name: "DL_ECAT_SS_GPOUT_PIN_3", displayName: "GPO pin 3 bitmask"},
]
module.exports = {
    DL_ECAT_SS_GPIN_GRP_CAP_TRIGGER,
    DL_ECAT_SS_GPOUT_GRP_CAP_TRIGGER,
    DL_ECAT_SS_LATCH_SOURCE,
    DL_ECAT_SS_EEPROM_SIZE,
    DL_ECAT_SS_INTERRUPT,
    DL_ECAT_SS_RESET_DEST,
    DL_ECAT_SS_LED_OPTION,
    DL_ECAT_SS_GPIN_PIN,
    DL_ECAT_SS_GPOUT_PIN,
}
/* beautify ignore:end */