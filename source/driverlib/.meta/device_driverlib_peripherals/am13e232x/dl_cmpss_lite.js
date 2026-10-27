// This file is AUTO GENERATED, DO NOT EDIT manually
/* beautify ignore:start */
let DL_CMPSSLITE_SYNCSOURCE = [
    {name: "DL_CMPSSLITE_SYNCSOURCE_MCPWM0_SYNCPER", displayName: "Sync source is MCPWM0_SYNCPER"},
    {name: "DL_CMPSSLITE_SYNCSOURCE_MCPWM1_SYNCPER", displayName: "Sync source is MCPWM1_SYNCPER"},
    {name: "DL_CMPSSLITE_SYNCSOURCE_MCPWM2_SYNCPER", displayName: "Sync source is MCPWM2_SYNCPER"},
    {name: "DL_CMPSSLITE_SYNCSOURCE_EPWM0_SYNCPER", displayName: "Sync source is EPWM0_SYNCPER"},
    {name: "DL_CMPSSLITE_SYNCSOURCE_EPWM1_SYNCPER", displayName: "Sync source is EPWM1_SYNCPER"},
    {name: "DL_CMPSSLITE_SYNCSOURCE_EPWM2_SYNCPER", displayName: "Sync source is EPWM2_SYNCPER"},
    {name: "DL_CMPSSLITE_SYNCSOURCE_EPWM3_SYNCPER", displayName: "Sync source is EPWM3_SYNCPER"},
    {name: "DL_CMPSSLITE_SYNCSOURCE_EPWM4_SYNCPER", displayName: "Sync source is EPWM4_SYNCPER"},
    {name: "DL_CMPSSLITE_SYNCSOURCE_EPWM5_SYNCPER", displayName: "Sync source is EPWM5_SYNCPER"},
]
let DL_CMPSSLITE_FILTER_INPUT = [
    {name: "DL_CMPSSLITE_FILTIN_COMPOUT", displayName: "Filter input driven by comparator output"},
    {name: "DL_CMPSSLITE_FILTIN_EXT_H1", displayName: "Filter input driven by EXT_FILTIN_H[1]"},
    {name: "DL_CMPSSLITE_FILTIN_EXT_H2", displayName: "Filter input driven by EXT_FILTIN_H[2]"},
    {name: "DL_CMPSSLITE_FILTIN_EXT_H3", displayName: "Filter input driven by EXT_FILTIN_H[3]"},
    {name: "DL_CMPSSLITE_FILTIN_EXT_H4", displayName: "Filter input driven by EXT_FILTIN_H[4]"},
    {name: "DL_CMPSSLITE_FILTIN_EXT_H5", displayName: "Filter input driven by EXT_FILTIN_H[5]"},
    {name: "DL_CMPSSLITE_FILTIN_EXT_H6", displayName: "Filter input driven by EXT_FILTIN_H[6]"},
    {name: "DL_CMPSSLITE_FILTIN_EXT_H7", displayName: "Filter input driven by EXT_FILTIN_H[7]"},
]
let DL_CMPSSLITE_HYSTERESIS = [
    {name: "DL_CMPSSLITE_HYSTERESIS_NONE", displayName: "No hysteresis"},
    {name: "DL_CMPSSLITE_HYSTERESIS_TYPICAL", displayName: "Typical hysteresis level"},
    {name: "DL_CMPSSLITE_HYSTERESIS_2X", displayName: "2x typical hysteresis"},
    {name: "DL_CMPSSLITE_HYSTERESIS_3X", displayName: "3x typical hysteresis"},
    {name: "DL_CMPSSLITE_HYSTERESIS_4X", displayName: "4x typical hysteresis"},
]
let DL_CMPSSLITE_INSRC = [
    {name: "DL_CMPSSLITE_INSRC_DAC", displayName: "Input driven by internal DAC"},
    {name: "DL_CMPSSLITE_INSRC_PIN", displayName: "Input driven by external pin"},
]
let DL_CMPSSLITE_CONFIG = [
    {name: "DL_CMPSSLITE_CONFIG_INVERT", displayName: "Comparator output is inverted"},
    {name: "DL_CMPSSLITE_CONFIG_ASYNCH_ENABLE", displayName: "Asynch comparator output feeds into OR gate with latched digital filter output"},
]
let DL_CMPSSLITE_TRIPOUT = [
    {name: "DL_CMPSSLITE_TRIPOUT_ASYNC_COMP", displayName: "Asynchronous comparator output drives CTRIPOUT"},
    {name: "DL_CMPSSLITE_TRIPOUT_SYNC_COMP", displayName: "Synchronous comparator output drives CTRIPOUT"},
    {name: "DL_CMPSSLITE_TRIPOUT_FILTER", displayName: "Filter output drives CTRIPOUT"},
    {name: "DL_CMPSSLITE_TRIPOUT_LATCH", displayName: "Latched filter output drives CTRIPOUT"},
]
let DL_CMPSSLITE_TRIP = [
    {name: "DL_CMPSSLITE_TRIP_ASYNC_COMP", displayName: "Asynchronous comparator output drives CTRIP"},
    {name: "DL_CMPSSLITE_TRIP_SYNC_COMP", displayName: "Synchronous comparator output drives CTRIP"},
    {name: "DL_CMPSSLITE_TRIP_FILTER", displayName: "Filter output drives CTRIP"},
    {name: "DL_CMPSSLITE_TRIP_LATCH", displayName: "Latched filter output drives CTRIP"},
]
let DL_CMPSSLITE_STATUS = [
    {name: "DL_CMPSSLITE_STS_HI_FILOUT", displayName: "High digital filter output"},
    {name: "DL_CMPSSLITE_STS_HI_LATCHFILOUT", displayName: "Latched value of high digital filter output"},
    {name: "DL_CMPSSLITE_STS_LO_FILOUT", displayName: "Low digital filter output"},
    {name: "DL_CMPSSLITE_STS_LO_LATCHFILOUT", displayName: "Latched value of low digital filter output"},
]
let DL_CMPSSLITE_DACVAL = [
    {name: "DL_CMPSSLITE_DACVAL_MCLK", displayName: "DAC value register updated on MCLK"},
    {name: "DL_CMPSSLITE_DACVAL_PWMSYNC", displayName: "DAC value register updated on PWM sync"},
]
module.exports = {
    DL_CMPSSLITE_SYNCSOURCE,
    DL_CMPSSLITE_FILTER_INPUT,
    DL_CMPSSLITE_HYSTERESIS,
    DL_CMPSSLITE_INSRC,
    DL_CMPSSLITE_CONFIG,
    DL_CMPSSLITE_TRIPOUT,
    DL_CMPSSLITE_TRIP,
    DL_CMPSSLITE_STATUS,
    DL_CMPSSLITE_DACVAL,
}
/* beautify ignore:end */