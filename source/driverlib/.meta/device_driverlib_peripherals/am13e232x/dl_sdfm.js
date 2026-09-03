// This file is AUTO GENERATED, DO NOT EDIT manually
/* beautify ignore:start */
let DL_SDFM_FILTER_NUMBER = [
    {name: "DL_SDFM_FILTER_1", displayName: "Digital filter 1"},
    {name: "DL_SDFM_FILTER_2", displayName: "Digital filter 2"},
    {name: "DL_SDFM_FILTER_3", displayName: "Digital filter 3"},
    {name: "DL_SDFM_FILTER_4", displayName: "Digital filter 4"},
]
let DL_SDFM_FILTER_TYPE = [
    {name: "DL_SDFM_FILTER_SINC_FAST", displayName: "Digital filter with SincFast structure"},
    {name: "DL_SDFM_FILTER_SINC_1", displayName: "Digital filter with Sinc1 structure"},
    {name: "DL_SDFM_FILTER_SINC_2", displayName: "Digital filter with Sinc3 structure"},
    {name: "DL_SDFM_FILTER_SINC_3", displayName: "Digital filter with Sinc4 structure"},
]
let DL_SDFM_MODULATOR_CLOCK_MODE = [
    {name: "DL_SDFM_MODULATOR_CLK_EQUAL_DATA_RATE", displayName: "Modulator clock is identical to the data rate"},
]
let DL_SDFM_OUTPUT_DATA_FORMAT = [
    {name: "DL_SDFM_DATA_FORMAT_16_BIT", displayName: "Filter output is in 16 bits 2's complement format"},
    {name: "DL_SDFM_DATA_FORMAT_32_BIT", displayName: "Filter output is in 32 bits 2's complement format"},
]
let DL_SDFM_CLOCK_SOURCE = [
    {name: "DL_SDFM_CHANNEL_CLK", displayName: "Source is respective channel clock"},
    {name: "DL_SDFM_SD1_CLK", displayName: "Source is SD1 channel clock"},
]
let DL_SDFM_FIFO_CLEAR_SYNC_MODE = [
    {name: "DL_SDFM_FIFO_NOT_CLEARED_ON_SYNC", displayName: "SDFM FIFO buffer is not cleared on Sync signal"},
    {name: "DL_SDFM_FIFO_CLEARED_ON_SYNC", displayName: "SDFM FIFO buffer is cleared on Sync signal"},
]
let DL_SDFM_OUTPUT_THRESHOLD_STATUS = [
    {name: "DL_SDFM_OUTPUT_THRESHOLD_STATUS_WITHIN_THRESHOLD", displayName: "SDFM output is within threshold"},
    {name: "DL_SDFM_OUTPUT_THRESHOLD_STATUS_ABOVE_THRESHOLD", displayName: "SDFM output is above threshold"},
    {name: "DL_SDFM_OUTPUT_THRESHOLD_STATUS_BELOW_THRESHOLD", displayName: "SDFM output is below threshold"},
]
let DL_SDFM_COMP_EVENT_NUMBER = [
    {name: "DL_SDFM_COMP_EVENT_1", displayName: "Selects CEVT1"},
    {name: "DL_SDFM_COMP_EVENT_2", displayName: "Selects CEVT2"},
]
let DL_SDFM_COMP_EVENT_SOURCE = [
    {name: "DL_SDFM_COMP_EVENT_SRC_COMPH1", displayName: "COMPH1 event is the source"},
    {name: "DL_SDFM_COMP_EVENT_SRC_COMPH1_L1", displayName: "Either of COMPH1 or COMPL1 event can be the source"},
    {name: "DL_SDFM_COMP_EVENT_SRC_COMPH2", displayName: "COMPH2 event is the source"},
    {name: "DL_SDFM_COMP_EVENT_SRC_COMPH2_L2", displayName: "Either of COMPH2 or COMPL2 event can be the source"},
    {name: "DL_SDFM_COMP_EVENT_SRC_COMPL1", displayName: "COMPL1 event is the source"},
    {name: "DL_SDFM_COMP_EVENT_SRC_COMPL2", displayName: "COMPL2 event is the source"},
]
let DL_SDFM_COMP_EVENT_HIGH_SOURCE = [
    {name: "DL_SDFM_COMPHOUT_SOURCE_COMPHIN", displayName: "Comparator event high source is unfiltered event"},
    {name: "DL_SDFM_COMPHOUT_SOURCE_FILTER", displayName: "Comparator event high source is filtered event"},
]
let DL_SDFM_COMP_EVENT_LOW_SOURCE = [
    {name: "DL_SDFM_COMPLOUT_SOURCE_COMPLIN", displayName: "Comparator event low source is unfiltered event"},
    {name: "DL_SDFM_COMPLOUT_SOURCE_FILTER", displayName: "Comparator event low source is filtered event"},
]
let DL_SDFM_PWM_SYNC_SOURCE = [
    {name: "DL_SDFM_SYNC_MCPWM0_SOCA", displayName: "SDFM sync source is MCPWM0 SOCA"},
    {name: "DL_SDFM_SYNC_MCPWM0_SOCB", displayName: "SDFM sync source is MCPWM0 SOCB"},
    {name: "DL_SDFM_SYNC_MCPWM0_SOCC", displayName: "SDFM sync source is MCPWM0 SOCC"},
    {name: "DL_SDFM_SYNC_MCPWM0_SOCD", displayName: "SDFM sync source is MCPWM0 SOCD"},
    {name: "DL_SDFM_SYNC_MCPWM1_SOCA", displayName: "SDFM sync source is MCPWM1 SOCA"},
    {name: "DL_SDFM_SYNC_MCPWM1_SOCB", displayName: "SDFM sync source is MCPWM1 SOCB"},
    {name: "DL_SDFM_SYNC_MCPWM1_SOCC", displayName: "SDFM sync source is MCPWM1 SOCC"},
    {name: "DL_SDFM_SYNC_MCPWM1_SOCD", displayName: "SDFM sync source is MCPWM1 SOCD"},
    {name: "DL_SDFM_SYNC_MCPWM2_SOCA", displayName: "SDFM sync source is MCPWM2 SOCA"},
    {name: "DL_SDFM_SYNC_MCPWM2_SOCB", displayName: "SDFM sync source is MCPWM2 SOCB"},
    {name: "DL_SDFM_SYNC_MCPWM2_SOCC", displayName: "SDFM sync source is MCPWM2 SOCC"},
    {name: "DL_SDFM_SYNC_MCPWM2_SOCD", displayName: "SDFM sync source is MCPWM2 SOCD"},
    {name: "DL_SDFM_SYNC_EPWM0_SOCA", displayName: "SDFM sync source is EPWM0 SOCA"},
    {name: "DL_SDFM_SYNC_EPWM0_SOCB", displayName: "SDFM sync source is EPWM0 SOCB"},
    {name: "DL_SDFM_SYNC_EPWM1_SOCA", displayName: "SDFM sync source is EPWM1 SOCA"},
    {name: "DL_SDFM_SYNC_EPWM1_SOCB", displayName: "SDFM sync source is EPWM1 SOCB"},
    {name: "DL_SDFM_SYNC_EPWM2_SOCA", displayName: "SDFM sync source is EPWM2 SOCA"},
    {name: "DL_SDFM_SYNC_EPWM2_SOCB", displayName: "SDFM sync source is EPWM2 SOCB"},
    {name: "DL_SDFM_SYNC_EPWM3_SOCA", displayName: "SDFM sync source is EPWM3 SOCA"},
    {name: "DL_SDFM_SYNC_EPWM3_SOCB", displayName: "SDFM sync source is EPWM3 SOCB"},
    {name: "DL_SDFM_SYNC_EPWM4_SOCA", displayName: "SDFM sync source is EPWM4 SOCA"},
    {name: "DL_SDFM_SYNC_EPWM4_SOCB", displayName: "SDFM sync source is EPWM4 SOCB"},
    {name: "DL_SDFM_SYNC_EPWM5_SOCA", displayName: "SDFM sync source is EPWM5 SOCA"},
    {name: "DL_SDFM_SYNC_EPWM5_SOCB", displayName: "SDFM sync source is EPWM5 SOCB"},
    {name: "DL_SDFM_SYNC_EPWM5_CTR_CMP", displayName: "SDFM sync source is EPWM5 CTR=CMP (SDSYNC1/SDSYNC2 use CMPC, SDSYNC3/SDSYNC4 use CMPD)"},
]
let DL_SDFM_WAIT_FOR_SYNC_CLEAR_MODE = [
    {name: "DL_SDFM_MANUAL_CLEAR_WAIT_FOR_SYNC", displayName: "Wait for sync cleared using software"},
    {name: "DL_SDFM_AUTO_CLEAR_WAIT_FOR_SYNC", displayName: "Wait for sync cleared automatically"},
]
let DL_SDFM_DATA_READY_INTERRUPT_SOURCE = [
    {name: "DL_SDFM_DATA_READY_SOURCE_DIRECT", displayName: "Data ready interrupt source is direct (non-FIFO)"},
    {name: "DL_SDFM_DATA_READY_SOURCE_FIFO", displayName: "Data ready interrupt source is FIFO"},
]
module.exports = {
    DL_SDFM_FILTER_NUMBER,
    DL_SDFM_FILTER_TYPE,
    DL_SDFM_MODULATOR_CLOCK_MODE,
    DL_SDFM_OUTPUT_DATA_FORMAT,
    DL_SDFM_CLOCK_SOURCE,
    DL_SDFM_FIFO_CLEAR_SYNC_MODE,
    DL_SDFM_OUTPUT_THRESHOLD_STATUS,
    DL_SDFM_COMP_EVENT_NUMBER,
    DL_SDFM_COMP_EVENT_SOURCE,
    DL_SDFM_COMP_EVENT_HIGH_SOURCE,
    DL_SDFM_COMP_EVENT_LOW_SOURCE,
    DL_SDFM_PWM_SYNC_SOURCE,
    DL_SDFM_WAIT_FOR_SYNC_CLEAR_MODE,
    DL_SDFM_DATA_READY_INTERRUPT_SOURCE,
}
/* beautify ignore:end */