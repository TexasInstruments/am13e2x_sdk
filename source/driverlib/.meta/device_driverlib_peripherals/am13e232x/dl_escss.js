// This file is AUTO GENERATED, DO NOT EDIT manually
/* beautify ignore:start */
let DL_ESCSS_GPIN_GRP_CAP_TRIGGER = [
    {name: "DL_ESCSS_GPIN_GRP_CAP_TRIGGER_NONE", displayName: "No capture trigger (register follows GPIN directly)"},
    {name: "DL_ESCSS_GPIN_GRP_CAP_TRIGGER_SYNC0", displayName: "Capture on SYNC0 pulse"},
    {name: "DL_ESCSS_GPIN_GRP_CAP_TRIGGER_SYNC1", displayName: "Capture on SYNC1 pulse"},
    {name: "DL_ESCSS_GPIN_GRP_CAP_TRIGGER_LATCH0", displayName: "Capture on LATCH0 event"},
    {name: "DL_ESCSS_GPIN_GRP_CAP_TRIGGER_LATCH1", displayName: "Capture on LATCH1 event"},
    {name: "DL_ESCSS_GPIN_GRP_CAP_TRIGGER_SOF", displayName: "Capture on SOF (Start-of-Frame)"},
    {name: "DL_ESCSS_GPIN_GRP_CAP_TRIGGER_EOF", displayName: "Capture on EOF (End-of-Frame)"},
]
let DL_ESCSS_GPOUT_GRP_CAP_TRIGGER = [
    {name: "DL_ESCSS_GPOUT_GRP_CAP_TRIGGER_NONE", displayName: "No capture trigger (GPO follows EtherCAT master writes directly)"},
    {name: "DL_ESCSS_GPOUT_GRP_CAP_TRIGGER_SYNC0", displayName: "Capture on SYNC0 pulse"},
    {name: "DL_ESCSS_GPOUT_GRP_CAP_TRIGGER_SYNC1", displayName: "Capture on SYNC1 pulse"},
    {name: "DL_ESCSS_GPOUT_GRP_CAP_TRIGGER_LATCH0", displayName: "Capture on LATCH0 event"},
]
let DL_ESCSS_GPIN_GRP_CAP_GROUP = [
    {name: "DL_ESCSS_GPIN_GRP_CAP_GROUP_0", displayName: "Configure capture trigger for GPI[7:0] (SEL0, bits[2:0])"},
    {name: "DL_ESCSS_GPIN_GRP_CAP_GROUP_1", displayName: "Configure capture trigger for GPI[15:8] (SEL1, bits[6:4])"},
    {name: "DL_ESCSS_GPIN_GRP_CAP_GROUP_2", displayName: "Configure capture trigger for GPI[23:16] (SEL2, bits[10:8])"},
    {name: "DL_ESCSS_GPIN_GRP_CAP_GROUP_3", displayName: "Configure capture trigger for GPI[31:24] (SEL3, bits[14:12])"},
]
let DL_ESCSS_GPOUT_GRP_CAP_GROUP = [
    {name: "DL_ESCSS_GPOUT_GRP_CAP_GROUP_0", displayName: "Configure capture trigger for GPO[7:0] (SEL0, bits[1:0])"},
    {name: "DL_ESCSS_GPOUT_GRP_CAP_GROUP_1", displayName: "Configure capture trigger for GPO[15:8] (SEL1, bits[5:4])"},
    {name: "DL_ESCSS_GPOUT_GRP_CAP_GROUP_2", displayName: "Configure capture trigger for GPO[23:16] (SEL2, bits[9:8])"},
    {name: "DL_ESCSS_GPOUT_GRP_CAP_GROUP_3", displayName: "Configure capture trigger for GPO[31:24] (SEL3, bits[13:12])"},
]
let DL_ESCSS_LATCH_SOURCE = [
    {name: "DL_ESCSS_LATCH_SOURCE_PIN_LATCH0", displayName: "ECAT_LATCH0 physical input pad"},
    {name: "DL_ESCSS_LATCH_SOURCE_PIN_LATCH1", displayName: "ECAT_LATCH1 physical input pad"},
    {name: "DL_ESCSS_LATCH_SOURCE_CPU_NMI", displayName: "CPU NMI signal"},
    {name: "DL_ESCSS_LATCH_SOURCE_INPUTXBAR_1", displayName: "Input XBAR output 1"},
    {name: "DL_ESCSS_LATCH_SOURCE_INPUTXBAR_2", displayName: "Input XBAR output 2"},
    {name: "DL_ESCSS_LATCH_SOURCE_INPUTXBAR_3", displayName: "Input XBAR output 3"},
    {name: "DL_ESCSS_LATCH_SOURCE_INPUTXBAR_4", displayName: "Input XBAR output 4"},
    {name: "DL_ESCSS_LATCH_SOURCE_INPUTXBAR_5", displayName: "Input XBAR output 5"},
    {name: "DL_ESCSS_LATCH_SOURCE_INPUTXBAR_6", displayName: "Input XBAR output 6"},
    {name: "DL_ESCSS_LATCH_SOURCE_INPUTXBAR_7", displayName: "Input XBAR output 7"},
    {name: "DL_ESCSS_LATCH_SOURCE_INPUTXBAR_8", displayName: "Input XBAR output 8"},
    {name: "DL_ESCSS_LATCH_SOURCE_INPUTXBAR_9", displayName: "Input XBAR output 9"},
    {name: "DL_ESCSS_LATCH_SOURCE_INPUTXBAR_10", displayName: "Input XBAR output 10"},
    {name: "DL_ESCSS_LATCH_SOURCE_INPUTXBAR_11", displayName: "Input XBAR output 11"},
    {name: "DL_ESCSS_LATCH_SOURCE_INPUTXBAR_12", displayName: "Input XBAR output 12"},
    {name: "DL_ESCSS_LATCH_SOURCE_INPUTXBAR_13", displayName: "Input XBAR output 13"},
    {name: "DL_ESCSS_LATCH_SOURCE_INPUTXBAR_14", displayName: "Input XBAR output 14"},
    {name: "DL_ESCSS_LATCH_SOURCE_INPUTXBAR_15", displayName: "Input XBAR output 15"},
    {name: "DL_ESCSS_LATCH_SOURCE_INPUTXBAR_16", displayName: "Input XBAR output 16"},
    {name: "DL_ESCSS_LATCH_SOURCE_PWMXBAR_1", displayName: "PWM XBAR output 1"},
    {name: "DL_ESCSS_LATCH_SOURCE_PWMXBAR_2", displayName: "PWM XBAR output 2"},
    {name: "DL_ESCSS_LATCH_SOURCE_PWMXBAR_3", displayName: "PWM XBAR output 3"},
    {name: "DL_ESCSS_LATCH_SOURCE_PWMXBAR_4", displayName: "PWM XBAR output 4"},
    {name: "DL_ESCSS_LATCH_SOURCE_PWMXBAR_5", displayName: "PWM XBAR output 5"},
    {name: "DL_ESCSS_LATCH_SOURCE_PWMXBAR_6", displayName: "PWM XBAR output 6"},
    {name: "DL_ESCSS_LATCH_SOURCE_PWMXBAR_7", displayName: "PWM XBAR output 7"},
    {name: "DL_ESCSS_LATCH_SOURCE_PWMXBAR_8", displayName: "PWM XBAR output 8"},
]
let DL_ESCSS_EEPROM_SIZE = [
    {name: "DL_ESCSS_EEPROM_SIZE_LESS_THAN_16K", displayName: "EEPROM size is less than 16 Kbit"},
    {name: "DL_ESCSS_EEPROM_SIZE_16K_OR_GREATER", displayName: "EEPROM size is 16 Kbit or greater"},
]
let DL_ESCSS_PHY_PORT_COUNT = [
    {name: "DL_ESCSS_PHY_PORT_COUNT_ONE", displayName: "One port operation (Port0)"},
    {name: "DL_ESCSS_PHY_PORT_COUNT_TWO", displayName: "Two port operation (Port0, Port1)"},
]
let DL_ESCSS_INTERRUPT = [
    {name: "DL_ESCSS_INTERRUPT_SYNC0", displayName: "ESCSS SYNC0 interrupt"},
    {name: "DL_ESCSS_INTERRUPT_SYNC1", displayName: "ESCSS SYNC1 interrupt"},
    {name: "DL_ESCSS_INTERRUPT_PDI_IRQ", displayName: "ESCSS PDI/AL IRQ interrupt"},
    {name: "DL_ESCSS_INTERRUPT_DMA_DONE", displayName: "ESCSS DMA transfer complete interrupt"},
    {name: "DL_ESCSS_INTERRUPT_TIMEOUT_ERR", displayName: "ESCSS PDI bus timeout error interrupt"},
    {name: "DL_ESCSS_INTERRUPT_MASTER_RESET", displayName: "ESCSS EtherCAT master reset interrupt"},
    {name: "DL_ESCSS_INTERRUPT_ALL", displayName: "Bitmask of all ESCSS interrupt sources"},
]
let DL_ESCSS_RESET_DEST = [
    {name: "DL_ESCSS_RESET_DEST_CPU_RESET", displayName: "Route EtherCAT ResetOut to CPU reset"},
    {name: "DL_ESCSS_RESET_DEST_CPU_NMI", displayName: "Route EtherCAT ResetOut to CPU NMI"},
    {name: "DL_ESCSS_RESET_DEST_CPU_INT", displayName: "Route EtherCAT ResetOut to CPU interrupt"},
    {name: "DL_ESCSS_RESET_DEST_DEVICE_RESET", displayName: "Route EtherCAT ResetOut to device reset"},
]
let DL_ESCSS_GPIN_PIN = [
    {name: "DL_ESCSS_GPIN_PIN_0", displayName: "GPI pin 0 bitmask"},
    {name: "DL_ESCSS_GPIN_PIN_1", displayName: "GPI pin 1 bitmask"},
    {name: "DL_ESCSS_GPIN_PIN_2", displayName: "GPI pin 2 bitmask"},
    {name: "DL_ESCSS_GPIN_PIN_3", displayName: "GPI pin 3 bitmask"},
    {name: "DL_ESCSS_GPIN_PIN_ALL", displayName: "Bitmask of all GPI pins allocated on this device"},
]
let DL_ESCSS_GPOUT_PIN = [
    {name: "DL_ESCSS_GPOUT_PIN_0", displayName: "GPO pin 0 bitmask"},
    {name: "DL_ESCSS_GPOUT_PIN_1", displayName: "GPO pin 1 bitmask"},
    {name: "DL_ESCSS_GPOUT_PIN_2", displayName: "GPO pin 2 bitmask"},
    {name: "DL_ESCSS_GPOUT_PIN_3", displayName: "GPO pin 3 bitmask"},
    {name: "DL_ESCSS_GPOUT_PIN_ALL", displayName: "Bitmask of all GPO pins allocated on this device"},
]
module.exports = {
    DL_ESCSS_GPIN_GRP_CAP_TRIGGER,
    DL_ESCSS_GPOUT_GRP_CAP_TRIGGER,
    DL_ESCSS_GPIN_GRP_CAP_GROUP,
    DL_ESCSS_GPOUT_GRP_CAP_GROUP,
    DL_ESCSS_LATCH_SOURCE,
    DL_ESCSS_EEPROM_SIZE,
    DL_ESCSS_PHY_PORT_COUNT,
    DL_ESCSS_INTERRUPT,
    DL_ESCSS_RESET_DEST,
    DL_ESCSS_GPIN_PIN,
    DL_ESCSS_GPOUT_PIN,
}
/* beautify ignore:end */