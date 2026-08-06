// This file is AUTO GENERATED, DO NOT EDIT manually
/* beautify ignore:start */
let DL_ECAP_EMULATION_MODE = [
    {name: "DL_ECAP_EMULATION_STOP", displayName: "TSCTR is stopped on emulation suspension"},
    {name: "DL_ECAP_EMULATION_RUN_TO_ZERO", displayName: "TSCTR runs until 0 before stopping on emulation suspension"},
    {name: "DL_ECAP_EMULATION_FREE_RUN", displayName: "TSCTR is not affected by emulation suspension"},
]
let DL_ECAP_CAPTURE_MODE = [
    {name: "DL_ECAP_CONTINUOUS_CAPTURE_MODE", displayName: "eCAP operates in continuous capture mode"},
    {name: "DL_ECAP_ONE_SHOT_CAPTURE_MODE", displayName: "eCAP operates in one shot capture mode"},
]
let DL_ECAP_EVENT = [
    {name: "DL_ECAP_EVENT_1", displayName: "eCAP event 1"},
    {name: "DL_ECAP_EVENT_2", displayName: "eCAP event 2"},
    {name: "DL_ECAP_EVENT_3", displayName: "eCAP event 3"},
    {name: "DL_ECAP_EVENT_4", displayName: "eCAP event 4"},
]
let DL_ECAP_SYNC_OUT_MODE = [
    {name: "DL_ECAP_SYNC_OUT_SYNCI", displayName: "Sync out on the sync in signal and software force"},
    {name: "DL_ECAP_SYNC_OUT_COUNTER_PRD", displayName: "Sync out on counter equals period"},
    {name: "DL_ECAP_SYNC_OUT_DISABLED", displayName: "Disable sync out signal"},
]
let DL_ECAP_APWM_POLARITY = [
    {name: "DL_ECAP_APWM_ACTIVE_HIGH", displayName: "APWM is active high"},
    {name: "DL_ECAP_APWM_ACTIVE_LOW", displayName: "APWM is active low"},
]
let DL_ECAP_EVENT_POLARITY = [
    {name: "DL_ECAP_EVENT_RISING_EDGE", displayName: "Rising edge polarity"},
    {name: "DL_ECAP_EVENT_FALLING_EDGE", displayName: "Falling edge polarity"},
]
let DL_ECAP_INPUT = [
    {name: "DL_ECAP_INPUT_INPUTXBAR1", displayName: "Input signal from INPUTXBAR1"},
    {name: "DL_ECAP_INPUT_INPUTXBAR2", displayName: "Input signal from INPUTXBAR2"},
    {name: "DL_ECAP_INPUT_INPUTXBAR3", displayName: "Input signal from INPUTXBAR3"},
    {name: "DL_ECAP_INPUT_INPUTXBAR4", displayName: "Input signal from INPUTXBAR4"},
    {name: "DL_ECAP_INPUT_INPUTXBAR5", displayName: "Input signal from INPUTXBAR5"},
    {name: "DL_ECAP_INPUT_INPUTXBAR6", displayName: "Input signal from INPUTXBAR6"},
    {name: "DL_ECAP_INPUT_INPUTXBAR7", displayName: "Input signal from INPUTXBAR7"},
    {name: "DL_ECAP_INPUT_INPUTXBAR8", displayName: "Input signal from INPUTXBAR8"},
    {name: "DL_ECAP_INPUT_INPUTXBAR9", displayName: "Input signal from INPUTXBAR9"},
    {name: "DL_ECAP_INPUT_INPUTXBAR10", displayName: "Input signal from INPUTXBAR10"},
    {name: "DL_ECAP_INPUT_INPUTXBAR11", displayName: "Input signal from INPUTXBAR11"},
    {name: "DL_ECAP_INPUT_INPUTXBAR12", displayName: "Input signal from INPUTXBAR12"},
    {name: "DL_ECAP_INPUT_INPUTXBAR13", displayName: "Input signal from INPUTXBAR13"},
    {name: "DL_ECAP_INPUT_INPUTXBAR14", displayName: "Input signal from INPUTXBAR14"},
    {name: "DL_ECAP_INPUT_INPUTXBAR15", displayName: "Input signal from INPUTXBAR15"},
    {name: "DL_ECAP_INPUT_INPUTXBAR16", displayName: "Input signal from INPUTXBAR16"},
    {name: "DL_ECAP_INPUT_MCAN_INT0", displayName: "Input signal from MCAN_INT0"},
    {name: "DL_ECAP_INPUT_OUTPUTXBAR1", displayName: "Input signal from OUTPUTXBAR1"},
    {name: "DL_ECAP_INPUT_OUTPUTXBAR2", displayName: "Input signal from OUTPUTXBAR2"},
    {name: "DL_ECAP_INPUT_OUTPUTXBAR3", displayName: "Input signal from OUTPUTXBAR3"},
    {name: "DL_ECAP_INPUT_OUTPUTXBAR4", displayName: "Input signal from OUTPUTXBAR4"},
    {name: "DL_ECAP_INPUT_OUTPUTXBAR5", displayName: "Input signal from OUTPUTXBAR5"},
    {name: "DL_ECAP_INPUT_OUTPUTXBAR6", displayName: "Input signal from OUTPUTXBAR6"},
    {name: "DL_ECAP_INPUT_OUTPUTXBAR7", displayName: "Input signal from OUTPUTXBAR7"},
    {name: "DL_ECAP_INPUT_OUTPUTXBAR8", displayName: "Input signal from OUTPUTXBAR8"},
    {name: "DL_ECAP_INPUT_ADC0_EVT1", displayName: "Input signal from ADC0_EVT1"},
    {name: "DL_ECAP_INPUT_ADC0_EVT2", displayName: "Input signal from ADC0_EVT2"},
    {name: "DL_ECAP_INPUT_ADC0_EVT3", displayName: "Input signal from ADC0_EVT3"},
    {name: "DL_ECAP_INPUT_ADC0_EVT4", displayName: "Input signal from ADC0_EVT4"},
    {name: "DL_ECAP_INPUT_ADC1_EVT1", displayName: "Input signal from ADC1_EVT1"},
    {name: "DL_ECAP_INPUT_ADC1_EVT2", displayName: "Input signal from ADC1_EVT2"},
    {name: "DL_ECAP_INPUT_ADC1_EVT3", displayName: "Input signal from ADC1_EVT3"},
    {name: "DL_ECAP_INPUT_ADC1_EVT4", displayName: "Input signal from ADC1_EVT4"},
    {name: "DL_ECAP_INPUT_ADC2_EVT1", displayName: "Input signal from ADC2_EVT1"},
    {name: "DL_ECAP_INPUT_ADC2_EVT2", displayName: "Input signal from ADC2_EVT2"},
    {name: "DL_ECAP_INPUT_ADC2_EVT3", displayName: "Input signal from ADC2_EVT3"},
    {name: "DL_ECAP_INPUT_ADC2_EVT4", displayName: "Input signal from ADC2_EVT4"},
    {name: "DL_ECAP_INPUT_CMPSS0_CTRIPL", displayName: "Input signal from CMPSS0_CTRIPL"},
    {name: "DL_ECAP_INPUT_CMPSS1_CTRIPL", displayName: "Input signal from CMPSS1_CTRIPL"},
    {name: "DL_ECAP_INPUT_CMPSS2_CTRIPL", displayName: "Input signal from CMPSS2_CTRIPL"},
    {name: "DL_ECAP_INPUT_CMPSS3_CTRIPL", displayName: "Input signal from CMPSS3_CTRIPL"},
    {name: "DL_ECAP_INPUT_CMPSS0_CTRIPH", displayName: "Input signal from CMPSS0_CTRIPH"},
    {name: "DL_ECAP_INPUT_CMPSS1_CTRIPH", displayName: "Input signal from CMPSS1_CTRIPH"},
    {name: "DL_ECAP_INPUT_CMPSS2_CTRIPH", displayName: "Input signal from CMPSS2_CTRIPH"},
    {name: "DL_ECAP_INPUT_CMPSS3_CTRIPH", displayName: "Input signal from CMPSS3_CTRIPH"},
    {name: "DL_ECAP_INPUT_CMPSS0_CTRIPH_OR_CTRIPL", displayName: "Input signal from CMPSS0_CTRIPH_OR_CTRIPL"},
    {name: "DL_ECAP_INPUT_CMPSS1_CTRIPH_OR_CTRIPL", displayName: "Input signal from CMPSS1_CTRIPH_OR_CTRIPL"},
    {name: "DL_ECAP_INPUT_CMPSS2_CTRIPH_OR_CTRIPL", displayName: "Input signal from CMPSS2_CTRIPH_OR_CTRIPL"},
    {name: "DL_ECAP_INPUT_CMPSS3_CTRIPH_OR_CTRIPL", displayName: "Input signal from CMPSS3_CTRIPH_OR_CTRIPL"},
    {name: "DL_ECAP_INPUT_INPUTXBARX", displayName: "Input signal from INPUTXBARX"},
]
let DL_ECAP_SYNC_IN_PULSE_SRC = [
    {name: "DL_ECAP_SYNC_IN_PULSE_SRC_DISABLE", displayName: "Disable Sync-in"},
    {name: "DL_ECAP_SYNC_IN_PULSE_SRC_INPUTXBAR5", displayName: "Sync-in source is Input Xbar 5 sync-out signal"},
    {name: "DL_ECAP_SYNC_IN_PULSE_SRC_INPUTXBAR6", displayName: "Sync-in source is Input Xbar 6 sync-out signal"},
    {name: "DL_ECAP_SYNC_IN_PULSE_SRC_ECAP0_SYNCOUT", displayName: "Sync-in source is ECAP0 sync-out signal"},
    {name: "DL_ECAP_SYNC_IN_PULSE_SRC_ECAP1_SYNCOUT", displayName: "Sync-in source is ECAP1 sync-out signal"},
    {name: "DL_ECAP_SYNC_IN_PULSE_SRC_PWM0_SYNCOUT", displayName: "Sync-in source is PWM0 sync-out signal"},
    {name: "DL_ECAP_SYNC_IN_PULSE_SRC_PWM1_SYNCOUT", displayName: "Sync-in source is PWM1 sync-out signal"},
    {name: "DL_ECAP_SYNC_IN_PULSE_SRC_PWM2_SYNCOUT", displayName: "Sync-in source is PWM2 sync-out signal"},
    {name: "DL_ECAP_SYNC_IN_PULSE_SRC_PWM3_SYNCOUT", displayName: "Sync-in source is PWM3 sync-out signal"},
    {name: "DL_ECAP_SYNC_IN_PULSE_SRC_PWM4_SYNCOUT", displayName: "Sync-in source is PWM4 sync-out signal"},
]
let DL_ECAP_OPERATING_MODE = [
    {name: "DL_ECAP_OPERATING_MODE_CAPTURE", displayName: "Capture mode"},
    {name: "DL_ECAP_OPERATING_MODE_APWM", displayName: "APWM mode"},
]
let DL_ECAP_MAX_PRESCALER_VALUE = [
    {name: "DL_ECAP_MAX_PRESCALER_VALUE", displayName: "eCAP minimum and maximum values"},
]
let DL_ECAP_ISR_SOURCE = [
    {name: "DL_ECAP_ISR_SOURCE_CEVT1", displayName: "Capture Event 1 ISR source"},
    {name: "DL_ECAP_ISR_SOURCE_CEVT2", displayName: "Capture Event 2 ISR source"},
    {name: "DL_ECAP_ISR_SOURCE_CEVT3", displayName: "Capture Event 3 ISR source"},
    {name: "DL_ECAP_ISR_SOURCE_CEVT4", displayName: "Capture Event 4 ISR source"},
    {name: "DL_ECAP_ISR_SOURCE_CTROVF", displayName: "Counter Overflow ISR source"},
    {name: "DL_ECAP_ISR_SOURCE_CTR_PRD", displayName: "Counter Equal Period ISR source"},
    {name: "DL_ECAP_ISR_SOURCE_CTR_CMP", displayName: "Counter Equal Compare ISR source"},
]
module.exports = {
    DL_ECAP_EMULATION_MODE,
    DL_ECAP_CAPTURE_MODE,
    DL_ECAP_EVENT,
    DL_ECAP_SYNC_OUT_MODE,
    DL_ECAP_APWM_POLARITY,
    DL_ECAP_EVENT_POLARITY,
    DL_ECAP_INPUT,
    DL_ECAP_SYNC_IN_PULSE_SRC,
    DL_ECAP_OPERATING_MODE,
    DL_ECAP_MAX_PRESCALER_VALUE,
    DL_ECAP_ISR_SOURCE,
}
/* beautify ignore:end */