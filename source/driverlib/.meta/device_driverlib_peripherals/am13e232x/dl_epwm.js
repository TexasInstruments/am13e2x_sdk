// This file is AUTO GENERATED, DO NOT EDIT manually
/* beautify ignore:start */
let DL_EPWM_CLOCK_DIVIDER = [
    {name: "DL_EPWM_CLOCK_DIVIDER_1", displayName: "Divide clock by 1"},
    {name: "DL_EPWM_CLOCK_DIVIDER_2", displayName: "Divide clock by 2"},
    {name: "DL_EPWM_CLOCK_DIVIDER_4", displayName: "Divide clock by 4"},
    {name: "DL_EPWM_CLOCK_DIVIDER_8", displayName: "Divide clock by 8"},
    {name: "DL_EPWM_CLOCK_DIVIDER_16", displayName: "Divide clock by 16"},
    {name: "DL_EPWM_CLOCK_DIVIDER_32", displayName: "Divide clock by 32"},
    {name: "DL_EPWM_CLOCK_DIVIDER_64", displayName: "Divide clock by 64"},
    {name: "DL_EPWM_CLOCK_DIVIDER_128", displayName: "Divide clock by 128"},
]
let DL_EPWM_HS_CLOCK_DIVIDER = [
    {name: "DL_EPWM_HS_CLOCK_DIVIDER_1", displayName: "Divide clock by 1"},
    {name: "DL_EPWM_HS_CLOCK_DIVIDER_2", displayName: "Divide clock by 2"},
    {name: "DL_EPWM_HS_CLOCK_DIVIDER_4", displayName: "Divide clock by 4"},
    {name: "DL_EPWM_HS_CLOCK_DIVIDER_6", displayName: "Divide clock by 6"},
    {name: "DL_EPWM_HS_CLOCK_DIVIDER_8", displayName: "Divide clock by 8"},
    {name: "DL_EPWM_HS_CLOCK_DIVIDER_10", displayName: "Divide clock by 10"},
    {name: "DL_EPWM_HS_CLOCK_DIVIDER_12", displayName: "Divide clock by 12"},
    {name: "DL_EPWM_HS_CLOCK_DIVIDER_14", displayName: "Divide clock by 14"},
]
let DL_EPWM_PERIOD_LOAD_MODE = [
    {name: "DL_EPWM_PERIOD_LOAD_MODE_SHADOW_LOAD", displayName: "PWM Period register access is through shadow register"},
    {name: "DL_EPWM_PERIOD_LOAD_MODE_DIRECT_LOAD", displayName: "PWM Period register access is direct"},
]
let DL_EPWM_TIME_BASE_COUNT_MODE = [
    {name: "DL_EPWM_TIME_BASE_COUNT_MODE_UP", displayName: "Up - count mode"},
    {name: "DL_EPWM_TIME_BASE_COUNT_MODE_DOWN", displayName: "Down - count mode"},
    {name: "DL_EPWM_TIME_BASE_COUNT_MODE_UP_DOWN", displayName: "Up - down - count mode"},
    {name: "DL_EPWM_TIME_BASE_COUNT_MODE_STOP_FREEZE", displayName: "Stop - Freeze counter"},
]
let DL_EPWM_PERIOD_SHADOW_LOAD_MODE = [
    {name: "DL_EPWM_PERIOD_SHADOW_LOAD_MODE_COUNTER_ZERO", displayName: "Shadow to active load occurs when time base counter reaches 0"},
    {name: "DL_EPWM_PERIOD_SHADOW_LOAD_MODE_COUNTER_SYNC", displayName: "Shadow to active load occurs when time base counter reaches 0 and a SYNC occurs"},
    {name: "DL_EPWM_PERIOD_SHADOW_LOAD_MODE_SYNC", displayName: "Shadow to active load occurs only when a SYNC occurs"},
]
let DL_EPWM_DEAD_BAND_CLOCK_MODE = [
    {name: "DL_EPWM_DEAD_BAND_CLOCK_MODE_FULL_CYCLE", displayName: "Dead band counter runs at TBCLK rate"},
    {name: "DL_EPWM_DEAD_BAND_CLOCK_MODE_HALF_CYCLE", displayName: "Dead band counter runs at 2*TBCLK rate"},
]
let DL_EPWM_SYNC_COUNT_MODE = [
    {name: "DL_EPWM_SYNC_COUNT_MODE_DOWN_AFTER_SYNC", displayName: "Count down after sync event"},
    {name: "DL_EPWM_SYNC_COUNT_MODE_UP_AFTER_SYNC", displayName: "Count up after sync event"},
]
let DL_EPWM_SYNC_IN_PULSE_SOURCE = [
    {name: "DL_EPWM_SYNC_IN_PULSE_SOURCE_DISABLE", displayName: "Disable Sync-in"},
    {name: "DL_EPWM_SYNC_IN_PULSE_SOURCE_NONE", displayName: "No Sync-in"},
    {name: "DL_EPWM_SYNC_IN_PULSE_SOURCE_SYNCOUT_EPWM0", displayName: "Sync-in source is EPWM0 sync-out signal"},
    {name: "DL_EPWM_SYNC_IN_PULSE_SOURCE_SYNCOUT_EPWM1", displayName: "Sync-in source is EPWM1 sync-out signal"},
    {name: "DL_EPWM_SYNC_IN_PULSE_SOURCE_SYNCOUT_EPWM2", displayName: "Sync-in source is EPWM2 sync-out signal"},
    {name: "DL_EPWM_SYNC_IN_PULSE_SOURCE_SYNCOUT_EPWM3", displayName: "Sync-in source is EPWM3 sync-out signal"},
    {name: "DL_EPWM_SYNC_IN_PULSE_SOURCE_SYNCOUT_EPWM4", displayName: "Sync-in source is EPWM4 sync-out signal"},
    {name: "DL_EPWM_SYNC_IN_PULSE_SOURCE_SYNCOUT_EPWM5", displayName: "Sync-in source is EPWM5 sync-out signal"},
    {name: "DL_EPWM_SYNC_IN_PULSE_SOURCE_SYNCOUT_EPWM6", displayName: "Sync-in source is EPWM6 sync-out signal"},
    {name: "DL_EPWM_SYNC_IN_PULSE_SOURCE_SYNCOUT_EPWM7", displayName: "Sync-in source is EPWM7 sync-out signal"},
    {name: "DL_EPWM_SYNC_IN_PULSE_SOURCE_SYNCOUT_EPWM8", displayName: "Sync-in source is EPWM8 sync-out signal"},
    {name: "DL_EPWM_SYNC_IN_PULSE_SOURCE_SYNCOUT_EPWM9", displayName: "Sync-in source is EPWM9 sync-out signal"},
    {name: "DL_EPWM_SYNC_IN_PULSE_SOURCE_SYNCOUT_EPWM10", displayName: "Sync-in source is EPWM10 sync-out signal"},
    {name: "DL_EPWM_SYNC_IN_PULSE_SOURCE_SYNCOUT_EPWM11", displayName: "Sync-in source is EPWM11 sync-out signal"},
    {name: "DL_EPWM_SYNC_IN_PULSE_SOURCE_SYNCOUT_EPWM12", displayName: "Sync-in source is EPWM12 sync-out signal"},
    {name: "DL_EPWM_SYNC_IN_PULSE_SOURCE_SYNCOUT_EPWM13", displayName: "Sync-in source is EPWM13 sync-out signal"},
    {name: "DL_EPWM_SYNC_IN_PULSE_SOURCE_SYNCOUT_EPWM14", displayName: "Sync-in source is EPWM14 sync-out signal"},
    {name: "DL_EPWM_SYNC_IN_PULSE_SOURCE_SYNCOUT_EPWM15", displayName: "Sync-in source is EPWM15 sync-out signal"},
    {name: "DL_EPWM_SYNC_IN_PULSE_SOURCE_SYNCOUT_EPWM16", displayName: "Sync-in source is EPWM16 sync-out signal"},
    {name: "DL_EPWM_SYNC_IN_PULSE_SOURCE_SYNCOUT_EPWM17", displayName: "Sync-in source is EPWM17 sync-out signal"},
    {name: "DL_EPWM_SYNC_IN_PULSE_SOURCE_SYNCOUT_EPWM18", displayName: "Sync-in source is EPWM18 sync-out signal"},
    {name: "DL_EPWM_SYNC_IN_PULSE_SOURCE_SYNCOUT_EPWM19", displayName: "Sync-in source is EPWM19 sync-out signal"},
    {name: "DL_EPWM_SYNC_IN_PULSE_SOURCE_SYNCOUT_EPWM20", displayName: "Sync-in source is EPWM20 sync-out signal"},
    {name: "DL_EPWM_SYNC_IN_PULSE_SOURCE_SYNCOUT_EPWM21", displayName: "Sync-in source is EPWM21 sync-out signal"},
    {name: "DL_EPWM_SYNC_IN_PULSE_SOURCE_SYNCOUT_EPWM22", displayName: "Sync-in source is EPWM22 sync-out signal"},
    {name: "DL_EPWM_SYNC_IN_PULSE_SOURCE_SYNCOUT_EPWM23", displayName: "Sync-in source is EPWM23 sync-out signal"},
    {name: "DL_EPWM_SYNC_IN_PULSE_SOURCE_SYNCOUT_EPWM24", displayName: "Sync-in source is EPWM24 sync-out signal"},
    {name: "DL_EPWM_SYNC_IN_PULSE_SOURCE_SYNCOUT_EPWM25", displayName: "Sync-in source is EPWM25 sync-out signal"},
    {name: "DL_EPWM_SYNC_IN_PULSE_SOURCE_SYNCOUT_EPWM26", displayName: "Sync-in source is EPWM26 sync-out signal"},
    {name: "DL_EPWM_SYNC_IN_PULSE_SOURCE_SYNCOUT_EPWM27", displayName: "Sync-in source is EPWM27 sync-out signal"},
    {name: "DL_EPWM_SYNC_IN_PULSE_SOURCE_SYNCOUT_EPWM28", displayName: "Sync-in source is EPWM28 sync-out signal"},
    {name: "DL_EPWM_SYNC_IN_PULSE_SOURCE_SYNCOUT_EPWM29", displayName: "Sync-in source is EPWM29 sync-out signal"},
    {name: "DL_EPWM_SYNC_IN_PULSE_SOURCE_SYNCOUT_EPWM30", displayName: "Sync-in source is EPWM30 sync-out signal"},
    {name: "DL_EPWM_SYNC_IN_PULSE_SOURCE_SYNCOUT_EPWM31", displayName: "Sync-in source is EPWM31 sync-out signal"},
    {name: "DL_EPWM_SYNC_IN_PULSE_SOURCE_SYNCOUT_ECAP0", displayName: "Sync-in source is ECAP0 sync-out signal"},
    {name: "DL_EPWM_SYNC_IN_PULSE_SOURCE_SYNCOUT_ECAP1", displayName: "Sync-in source is ECAP1 sync-out signal"},
    {name: "DL_EPWM_SYNC_IN_PULSE_SOURCE_SYNCOUT_ECAP2", displayName: "Sync-in source is ECAP2 sync-out signal"},
    {name: "DL_EPWM_SYNC_IN_PULSE_SOURCE_SYNCOUT_ECAP3", displayName: "Sync-in source is ECAP3 sync-out signal"},
    {name: "DL_EPWM_SYNC_IN_PULSE_SOURCE_SYNCOUT_ECAP4", displayName: "Sync-in source is ECAP4 sync-out signal"},
    {name: "DL_EPWM_SYNC_IN_PULSE_SOURCE_SYNCOUT_ECAP5", displayName: "Sync-in source is ECAP5 sync-out signal"},
    {name: "DL_EPWM_SYNC_IN_PULSE_SOURCE_SYNCOUT_ECAP6", displayName: "Sync-in source is ECAP6 sync-out signal"},
    {name: "DL_EPWM_SYNC_IN_PULSE_SOURCE_SYNCOUT_ECAP7", displayName: "Sync-in source is ECAP7 sync-out signal"},
    {name: "DL_EPWM_SYNC_IN_PULSE_SOURCE_SYNCOUT_ECAP8", displayName: "Sync-in source is ECAP8 sync-out signal"},
    {name: "DL_EPWM_SYNC_IN_PULSE_SOURCE_SYNCOUT_ECAP9", displayName: "Sync-in source is ECAP9 sync-out signal"},
    {name: "DL_EPWM_SYNC_IN_PULSE_SOURCE_SYNCOUT_ECAP10", displayName: "Sync-in source is ECAP10 sync-out signal"},
    {name: "DL_EPWM_SYNC_IN_PULSE_SOURCE_SYNCOUT_ECAP11", displayName: "Sync-in source is ECAP11 sync-out signal"},
    {name: "DL_EPWM_SYNC_IN_PULSE_SOURCE_SYNCOUT_ECAP12", displayName: "Sync-in source is ECAP12 sync-out signal"},
    {name: "DL_EPWM_SYNC_IN_PULSE_SOURCE_SYNCOUT_ECAP13", displayName: "Sync-in source is ECAP13 sync-out signal"},
    {name: "DL_EPWM_SYNC_IN_PULSE_SOURCE_SYNCOUT_ECAP14", displayName: "Sync-in source is ECAP14 sync-out signal"},
    {name: "DL_EPWM_SYNC_IN_PULSE_SOURCE_SYNCOUT_ECAP15", displayName: "Sync-in source is ECAP15 sync-out signal"},
    {name: "DL_EPWM_SYNC_IN_PULSE_SOURCE_INPUTXBAR4", displayName: "Sync-in source is INPUTXBAR4 signal"},
    {name: "DL_EPWM_SYNC_IN_PULSE_SOURCE_INPUTXBAR5", displayName: "Sync-in source is INPUTXBAR5 signal"},
    {name: "DL_EPWM_SYNC_IN_PULSE_SOURCE_FSIRX0_TRIG1", displayName: "Sync-in source is FSIRX0 TRIG1 signal"},
    {name: "DL_EPWM_SYNC_IN_PULSE_SOURCE_FSIRX1_TRIG1", displayName: "Sync-in source is FSIRX1 TRIG1 signal"},
    {name: "DL_EPWM_SYNC_IN_PULSE_SOURCE_FSIRX2_TRIG1", displayName: "Sync-in source is FSIRX2 TRIG1 signal"},
    {name: "DL_EPWM_SYNC_IN_PULSE_SOURCE_FSIRX3_TRIG1", displayName: "Sync-in source is FSIRX3 TRIG1 signal"},
    {name: "DL_EPWM_SYNC_IN_PULSE_SOURCE_FSIRX4_TRIG1", displayName: "Sync-in source is FSIRX4 TRIG1 signal"},
    {name: "DL_EPWM_SYNC_IN_PULSE_SOURCE_FSIRX5_TRIG1", displayName: "Sync-in source is FSIRX5 TRIG1 signal"},
]
let DL_EPWM_ONE_SHOT_SYNC_OUT_TRIGGER = [
    {name: "DL_EPWM_ONE_SHOT_SYNC_OUT_TRIGGER_SYNC", displayName: "Trigger is OSHT sync"},
    {name: "DL_EPWM_ONE_SHOT_SYNC_OUT_TRIGGER_RELOAD", displayName: "Trigger is OSHT reload"},
]
let DL_EPWM_SYNC_PULSE_SOURCE = [
    {name: "DL_EPWM_SYNC_PULSE_SOURCE_PERIOD", displayName: "Counter equals Period"},
    {name: "DL_EPWM_SYNC_PULSE_SOURCE_ZERO", displayName: "Counter equals zero"},
    {name: "DL_EPWM_SYNC_PULSE_SOURCE_COMPC_UP", displayName: "Counter equals COMPC when counting up"},
    {name: "DL_EPWM_SYNC_PULSE_SOURCE_COMPC_DOWN", displayName: "Counter equals COMPC when counting down"},
    {name: "DL_EPWM_SYNC_PULSE_SOURCE_COMPD_UP", displayName: "Counter equals COMPD when counting up"},
    {name: "DL_EPWM_SYNC_PULSE_SOURCE_COMPD_DOWN", displayName: "Counter equals COMPD when counting down"},
]
let DL_EPWM_SYNC_OUT_PULSE_SOURCE = [
    {name: "DL_EPWM_SYNC_OUT_PULSE_ON_SOFTWARE", displayName: "Sync out pulse on software force"},
    {name: "DL_EPWM_SYNC_OUT_PULSE_ON_CNTR_ZERO", displayName: "Sync out pulse on counter equals zero"},
    {name: "DL_EPWM_SYNC_OUT_PULSE_ON_CNTR_COMPARE_B", displayName: "Sync out pulse on counter equals compare B"},
    {name: "DL_EPWM_SYNC_OUT_PULSE_ON_CNTR_COMPARE_C", displayName: "Sync out pulse on counter equals compare C"},
    {name: "DL_EPWM_SYNC_OUT_PULSE_ON_CNTR_COMPARE_D", displayName: "Sync out pulse on counter equals compare D"},
    {name: "DL_EPWM_SYNC_OUT_PULSE_ON_DCA_EVT1_SYNC", displayName: "Sync out pulse on digital compare A event 1 sync"},
    {name: "DL_EPWM_SYNC_OUT_PULSE_ON_DCB_EVT1_SYNC", displayName: "Sync out pulse on digital compare B event 1 sync"},
    {name: "DL_EPWM_SYNC_OUT_PULSE_ON_ALL", displayName: "Sync Out Pulse On All"},
]
let DL_EPWM_COUNTER_COMPARE_MODULE = [
    {name: "DL_EPWM_COUNTER_COMPARE_MODULE_A", displayName: "Counter compare A"},
    {name: "DL_EPWM_COUNTER_COMPARE_MODULE_B", displayName: "Counter compare B"},
    {name: "DL_EPWM_COUNTER_COMPARE_MODULE_C", displayName: "Counter compare C"},
    {name: "DL_EPWM_COUNTER_COMPARE_MODULE_D", displayName: "Counter compare D"},
]
let DL_EPWM_COUNTER_COMPARE_LOAD_MODE = [
    {name: "DL_EPWM_COUNTER_COMPARE_LOAD_MODE_ON_CNTR_ZERO", displayName: "Load when counter equals zero"},
    {name: "DL_EPWM_COUNTER_COMPARE_LOAD_MODE_ON_CNTR_PERIOD", displayName: "Load when counter equals period"},
    {name: "DL_EPWM_COUNTER_COMPARE_LOAD_MODE_ON_CNTR_ZERO_PERIOD", displayName: "Load when counter equals zero or period"},
    {name: "DL_EPWM_COUNTER_COMPARE_LOAD_MODE_FREEZE", displayName: "Freeze shadow to active load"},
    {name: "DL_EPWM_COUNTER_COMPARE_LOAD_MODE_ON_SYNC_CNTR_ZERO", displayName: "Load on sync or when counter equals zero"},
    {name: "DL_EPWM_COUNTER_COMPARE_LOAD_MODE_ON_SYNC_CNTR_PERIOD", displayName: "Load on sync or when counter equals period"},
    {name: "DL_EPWM_COUNTER_COMPARE_LOAD_MODE_ON_SYNC_CNTR_ZERO_PERIOD", displayName: "Load on sync or when counter equals zero or period"},
    {name: "DL_EPWM_COUNTER_COMPARE_LOAD_MODE_ON_SYNC_ONLY", displayName: "Load on sync only"},
]
let DL_EPWM_ACTION_QUALIFIER_MODULE = [
    {name: "DL_EPWM_ACTION_QUALIFIER_MODULE_A", displayName: "Action Qualifier A"},
    {name: "DL_EPWM_ACTION_QUALIFIER_MODULE_B", displayName: "Action Qualifier B"},
]
let DL_EPWM_ACTION_QUALIFIER_LOAD_MODE = [
    {name: "DL_EPWM_ACTION_QUALIFIER_LOAD_MODE_ON_CNTR_ZERO", displayName: "Load when counter equals zero"},
    {name: "DL_EPWM_ACTION_QUALIFIER_LOAD_MODE_ON_CNTR_PERIOD", displayName: "Load when counter equals period"},
    {name: "DL_EPWM_ACTION_QUALIFIER_LOAD_MODE_ON_CNTR_ZERO_PERIOD", displayName: "Load when counter equals zero or period"},
    {name: "DL_EPWM_ACTION_QUALIFIER_LOAD_MODE_FREEZE", displayName: "Freeze shadow to active load"},
    {name: "DL_EPWM_ACTION_QUALIFIER_LOAD_MODE_ON_SYNC_CNTR_ZERO", displayName: "Load on sync or when counter equals zero"},
    {name: "DL_EPWM_ACTION_QUALIFIER_LOAD_MODE_ON_SYNC_CNTR_PERIOD", displayName: "Load on sync or when counter equals period"},
    {name: "DL_EPWM_ACTION_QUALIFIER_LOAD_MODE_ON_SYNC_CNTR_ZERO_PERIOD", displayName: "Load on sync or when counter equals zero or period"},
    {name: "DL_EPWM_ACTION_QUALIFIER_LOAD_MODE_ON_SYNC_ONLY", displayName: "Load on sync only"},
]
let DL_EPWM_ACTION_QUALIFIER_TRIGGER_SOURCE = [
    {name: "DL_EPWM_ACTION_QUALIFIER_TRIGGER_SOURCE_DCA_1", displayName: "Digital compare event A 1"},
    {name: "DL_EPWM_ACTION_QUALIFIER_TRIGGER_SOURCE_DCA_2", displayName: "Digital compare event A 2"},
    {name: "DL_EPWM_ACTION_QUALIFIER_TRIGGER_SOURCE_DCB_1", displayName: "Digital compare event B 1"},
    {name: "DL_EPWM_ACTION_QUALIFIER_TRIGGER_SOURCE_DCB_2", displayName: "Digital compare event B 2"},
    {name: "DL_EPWM_ACTION_QUALIFIER_TRIGGER_SOURCE_TZ_1", displayName: "Trip zone 1"},
    {name: "DL_EPWM_ACTION_QUALIFIER_TRIGGER_SOURCE_TZ_2", displayName: "Trip zone 2"},
    {name: "DL_EPWM_ACTION_QUALIFIER_TRIGGER_SOURCE_TZ_3", displayName: "Trip zone 3"},
    {name: "DL_EPWM_ACTION_QUALIFIER_TRIGGER_SOURCE_SYNCIN", displayName: "ePWM sync"},
    {name: "DL_EPWM_ACTION_QUALIFIER_TRIGGER_SOURCE_DC_EVTFILT", displayName: "Digital compare filter event"},
]
let DL_EPWM_ACTION_QUALIFIER_OUTPUT_EVENT = [
    {name: "DL_EPWM_ACTION_QUALIFIER_OUTPUT_EVENT_TIMEBASE_ZERO", displayName: "Time base counter equals zero"},
    {name: "DL_EPWM_ACTION_QUALIFIER_OUTPUT_EVENT_TIMEBASE_PERIOD", displayName: "Time base counter equals period"},
    {name: "DL_EPWM_ACTION_QUALIFIER_OUTPUT_EVENT_TIMEBASE_UP_CMPA", displayName: "Time base counter up equals COMPA"},
    {name: "DL_EPWM_ACTION_QUALIFIER_OUTPUT_EVENT_TIMEBASE_DOWN_CMPA", displayName: "Time base counter down equals COMPA"},
    {name: "DL_EPWM_ACTION_QUALIFIER_OUTPUT_EVENT_TIMEBASE_UP_CMPB", displayName: "Time base counter up equals COMPB"},
    {name: "DL_EPWM_ACTION_QUALIFIER_OUTPUT_EVENT_TIMEBASE_DOWN_CMPB", displayName: "Time base counter down equals COMPB"},
    {name: "DL_EPWM_ACTION_QUALIFIER_OUTPUT_EVENT_T1_COUNT_UP", displayName: "T1 event on count up"},
    {name: "DL_EPWM_ACTION_QUALIFIER_OUTPUT_EVENT_T1_COUNT_DOWN", displayName: "T1 event on count down"},
    {name: "DL_EPWM_ACTION_QUALIFIER_OUTPUT_EVENT_T2_COUNT_UP", displayName: "T2 event on count up"},
    {name: "DL_EPWM_ACTION_QUALIFIER_OUTPUT_EVENT_T2_COUNT_DOWN", displayName: "T2 event on count down"},
]
let DL_EPWM_ACTION_QUALIFIER_OUTPUT = [
    {name: "DL_EPWM_ACTION_QUALIFIER_OUTPUT_NO_CHANGE", displayName: "No change in the output pins"},
    {name: "DL_EPWM_ACTION_QUALIFIER_OUTPUT_LOW", displayName: "Set output pins to low"},
    {name: "DL_EPWM_ACTION_QUALIFIER_OUTPUT_HIGH", displayName: "Set output pins to High"},
    {name: "DL_EPWM_ACTION_QUALIFIER_OUTPUT_TOGGLE", displayName: "Toggle the output pins"},
]
let DL_EPWM_ACTION_QUALIFIER_OUTPUT_MODULE = [
    {name: "DL_EPWM_ACTION_QUALIFIER_OUTPUT_MODULE_A", displayName: "ePWMxA output"},
    {name: "DL_EPWM_ACTION_QUALIFIER_OUTPUT_MODULE_B", displayName: "ePWMxB output"},
]
let DL_EPWM_ACTION_QUALIFIER_EVENT_ACTION = [
    {name: "DL_EPWM_ACTION_QUALIFIER_EVENT_ACTION_NO_CHANGE_ZERO", displayName: "Time base counter equals zero and no change in the output pins"},
    {name: "DL_EPWM_ACTION_QUALIFIER_EVENT_ACTION_LOW_ZERO", displayName: "Time base counter equals zero and set output pins to low"},
    {name: "DL_EPWM_ACTION_QUALIFIER_EVENT_ACTION_HIGH_ZERO", displayName: "Time base counter equals zero and set output pins to high"},
    {name: "DL_EPWM_ACTION_QUALIFIER_EVENT_ACTION_TOGGLE_ZERO", displayName: "Time base counter equals zero and toggle the output pins"},
    {name: "DL_EPWM_ACTION_QUALIFIER_EVENT_ACTION_NO_CHANGE_PERIOD", displayName: "Time base counter equals period and no change in the output pins"},
    {name: "DL_EPWM_ACTION_QUALIFIER_EVENT_ACTION_LOW_PERIOD", displayName: "Time base counter equals period and set output pins to low"},
    {name: "DL_EPWM_ACTION_QUALIFIER_EVENT_ACTION_HIGH_PERIOD", displayName: "Time base counter equals period and set output pins to high"},
    {name: "DL_EPWM_ACTION_QUALIFIER_EVENT_ACTION_TOGGLE_PERIOD", displayName: "Time base counter equals period and toggle the output pins"},
    {name: "DL_EPWM_ACTION_QUALIFIER_EVENT_ACTION_NO_CHANGE_UP_CMPA", displayName: "Time base counter up equals COMPA and no change in the output pins"},
    {name: "DL_EPWM_ACTION_QUALIFIER_EVENT_ACTION_LOW_UP_CMPA", displayName: "Time base counter up equals COMPA and set output pins to low"},
    {name: "DL_EPWM_ACTION_QUALIFIER_EVENT_ACTION_HIGH_UP_CMPA", displayName: "Time base counter up equals COMPA and set output pins to high"},
    {name: "DL_EPWM_ACTION_QUALIFIER_EVENT_ACTION_TOGGLE_UP_CMPA", displayName: "Time base counter up equals COMPA and toggle the output pins"},
    {name: "DL_EPWM_ACTION_QUALIFIER_EVENT_ACTION_NO_CHANGE_DOWN_CMPA", displayName: "Time base counter down equals COMPA and no change in the output pins"},
    {name: "DL_EPWM_ACTION_QUALIFIER_EVENT_ACTION_LOW_DOWN_CMPA", displayName: "Time base counter down equals COMPA and set output pins to low"},
    {name: "DL_EPWM_ACTION_QUALIFIER_EVENT_ACTION_HIGH_DOWN_CMPA", displayName: "Time base counter down equals COMPA and set output pins to high"},
    {name: "DL_EPWM_ACTION_QUALIFIER_EVENT_ACTION_TOGGLE_DOWN_CMPA", displayName: "Time base counter down equals COMPA and toggle the output pins"},
    {name: "DL_EPWM_ACTION_QUALIFIER_EVENT_ACTION_NO_CHANGE_UP_CMPB", displayName: "Time base counter up equals COMPB and no change in the output pins"},
    {name: "DL_EPWM_ACTION_QUALIFIER_EVENT_ACTION_LOW_UP_CMPB", displayName: "Time base counter up equals COMPB and set output pins to low"},
    {name: "DL_EPWM_ACTION_QUALIFIER_EVENT_ACTION_HIGH_UP_CMPB", displayName: "Time base counter up equals COMPB and set output pins to high"},
    {name: "DL_EPWM_ACTION_QUALIFIER_EVENT_ACTION_TOGGLE_UP_CMPB", displayName: "Time base counter up equals COMPB and toggle the output pins"},
    {name: "DL_EPWM_ACTION_QUALIFIER_EVENT_ACTION_NO_CHANGE_DOWN_CMPB", displayName: "Time base counter down equals COMPB and no change in the output pins"},
    {name: "DL_EPWM_ACTION_QUALIFIER_EVENT_ACTION_LOW_DOWN_CMPB", displayName: "Time base counter down equals COMPB and set output pins to low"},
    {name: "DL_EPWM_ACTION_QUALIFIER_EVENT_ACTION_HIGH_DOWN_CMPB", displayName: "Time base counter down equals COMPB and set output pins to high"},
    {name: "DL_EPWM_ACTION_QUALIFIER_EVENT_ACTION_TOGGLE_DOWN_CMPB", displayName: "Time base counter down equals COMPB and toggle the output pins"},
]
let DL_EPWM_ADDITIONAL_ACTION_QUALIFIER_EVENT_ACTION = [
    {name: "DL_EPWM_ADDITIONAL_ACTION_QUALIFIER_EVENT_ACTION_NO_CHANGE_UP_T1", displayName: "T1 event on count up and no change in the output pins"},
    {name: "DL_EPWM_ADDITIONAL_ACTION_QUALIFIER_EVENT_ACTION_LOW_UP_T1", displayName: "T1 event on count up and set output pins to low"},
    {name: "DL_EPWM_ADDITIONAL_ACTION_QUALIFIER_EVENT_ACTION_HIGH_UP_T1", displayName: "T1 event on count up and set output pins to high"},
    {name: "DL_EPWM_ADDITIONAL_ACTION_QUALIFIER_EVENT_ACTION_TOGGLE_UP_T1", displayName: "T1 event on count up and toggle the output pins"},
    {name: "DL_EPWM_ADDITIONAL_ACTION_QUALIFIER_EVENT_ACTION_NO_CHANGE_DOWN_T1", displayName: "T1 event on count down and no change in the output pins"},
    {name: "DL_EPWM_ADDITIONAL_ACTION_QUALIFIER_EVENT_ACTION_LOW_DOWN_T1", displayName: "T1 event on count down and set output pins to low"},
    {name: "DL_EPWM_ADDITIONAL_ACTION_QUALIFIER_EVENT_ACTION_HIGH_DOWN_T1", displayName: "T1 event on count down and set output pins to high"},
    {name: "DL_EPWM_ADDITIONAL_ACTION_QUALIFIER_EVENT_ACTION_TOGGLE_DOWN_T1", displayName: "T1 event on count down and toggle the output pins"},
    {name: "DL_EPWM_ADDITIONAL_ACTION_QUALIFIER_EVENT_ACTION_NO_CHANGE_UP_T2", displayName: "T2 event on count up and no change in the output pins"},
    {name: "DL_EPWM_ADDITIONAL_ACTION_QUALIFIER_EVENT_ACTION_LOW_UP_T2", displayName: "T2 event on count up and set output pins to low"},
    {name: "DL_EPWM_ADDITIONAL_ACTION_QUALIFIER_EVENT_ACTION_HIGH_UP_T2", displayName: "T2 event on count up and set output pins to high"},
    {name: "DL_EPWM_ADDITIONAL_ACTION_QUALIFIER_EVENT_ACTION_TOGGLE_UP_T2", displayName: "T2 event on count up and toggle the output pins"},
    {name: "DL_EPWM_ADDITIONAL_ACTION_QUALIFIER_EVENT_ACTION_NO_CHANGE_DOWN_T2", displayName: "T2 event on count down and no change in the output pins"},
    {name: "DL_EPWM_ADDITIONAL_ACTION_QUALIFIER_EVENT_ACTION_LOW_DOWN_T2", displayName: "T2 event on count down and set output pins to low"},
    {name: "DL_EPWM_ADDITIONAL_ACTION_QUALIFIER_EVENT_ACTION_HIGH_DOWN_T2", displayName: "T2 event on count down and set output pins to high"},
    {name: "DL_EPWM_ADDITIONAL_ACTION_QUALIFIER_EVENT_ACTION_TOGGLE_DOWN_T2", displayName: "T2 event on count down and toggle the output pins"},
]
let DL_EPWM_ACTION_QUALIFIER_CONT_FORCE = [
    {name: "DL_EPWM_ACTION_QUALIFIER_CONT_FORCE_SH_LOAD_ON_CNTR_ZERO", displayName: "Shadow mode load when counter equals zero"},
    {name: "DL_EPWM_ACTION_QUALIFIER_CONT_FORCE_SH_LOAD_ON_CNTR_PERIOD", displayName: "Shadow mode load when counter equals period"},
    {name: "DL_EPWM_ACTION_QUALIFIER_CONT_FORCE_SH_LOAD_ON_CNTR_ZERO_PERIOD", displayName: "Shadow mode load when counter equals zero or period"},
    {name: "DL_EPWM_ACTION_QUALIFIER_CONT_FORCE_IMMEDIATE_LOAD", displayName: "No shadow load mode"},
]
let DL_EPWM_ACTION_QUALIFIER_SW_OUTPUT = [
    {name: "DL_EPWM_ACTION_QUALIFIER_SW_OUTPUT_DISABLED", displayName: "Software forcing disabled"},
    {name: "DL_EPWM_ACTION_QUALIFIER_SW_OUTPUT_OUTPUT_LOW", displayName: "Set output pins to low"},
    {name: "DL_EPWM_ACTION_QUALIFIER_SW_OUTPUT_OUTPUT_HIGH", displayName: "Set output pins to High"},
]
let DL_EPWM_DEAD_BAND_OUTPUT = [
    {name: "DL_EPWM_DEAD_BAND_OUTPUT_A", displayName: "DB output is ePWMA"},
    {name: "DL_EPWM_DEAD_BAND_OUTPUT_B", displayName: "DB output is ePWMB"},
]
let DL_EPWM_DEAD_BAND_DELAY_MODE = [
    {name: "DL_EPWM_DEAD_BAND_DELAY_MODE_RED", displayName: "DB RED (Rising Edge Delay) mode"},
    {name: "DL_EPWM_DEAD_BAND_DELAY_MODE_FED", displayName: "DB FED (Falling Edge Delay) mode"},
]
let DL_EPWM_DEAD_BAND_POLARITY = [
    {name: "DL_EPWM_DEAD_BAND_POLARITY_HIGH", displayName: "DB polarity is not inverted"},
    {name: "DL_EPWM_DEAD_BAND_POLARITY_LOW", displayName: "DB polarity is inverted"},
]
let DL_EPWM_DB_INPUT = [
    {name: "DL_EPWM_DB_INPUT_EPWMA", displayName: "Dead Band Input source is EPWMA"},
    {name: "DL_EPWM_DB_INPUT_EPWMB", displayName: "Dead Band Input source is EPWMB"},
    {name: "DL_EPWM_DB_INPUT_DB_RED", displayName: "Dead Band Input source is the output of Rising Edge delay"},
]
let DL_EPWM_DEAD_BAND_CONTROL_LOAD_MODE = [
    {name: "DL_EPWM_DEAD_BAND_CONTROL_LOAD_MODE_ON_CNTR_ZERO", displayName: "Load when counter equals zero"},
    {name: "DL_EPWM_DEAD_BAND_CONTROL_LOAD_MODE_ON_CNTR_PERIOD", displayName: "Load when counter equals period"},
    {name: "DL_EPWM_DEAD_BAND_CONTROL_LOAD_MODE_ON_CNTR_ZERO_PERIOD", displayName: "Load when counter equals zero or period"},
    {name: "DL_EPWM_DEAD_BAND_CONTROL_LOAD_MODE_FREEZE", displayName: "Freeze shadow to active load"},
]
let DL_EPWM_RISING_EDGE_DELAY_LOAD_MODE = [
    {name: "DL_EPWM_RISING_EDGE_DELAY_LOAD_MODE_ON_CNTR_ZERO", displayName: "Load when counter equals zero"},
    {name: "DL_EPWM_RISING_EDGE_DELAY_LOAD_MODE_ON_CNTR_PERIOD", displayName: "Load when counter equals period"},
    {name: "DL_EPWM_RISING_EDGE_DELAY_LOAD_MODE_ON_CNTR_ZERO_PERIOD", displayName: "Load when counter equals zero or period"},
    {name: "DL_EPWM_RISING_EDGE_DELAY_LOAD_MODE_FREEZE", displayName: "Freeze shadow to active load"},
]
let DL_EPWM_FALLING_EDGE_DELAY_LOAD_MODE = [
    {name: "DL_EPWM_FALLING_EDGE_DELAY_LOAD_MODE_ON_CNTR_ZERO", displayName: "Load when counter equals zero"},
    {name: "DL_EPWM_FALLING_EDGE_DELAY_LOAD_MODE_ON_CNTR_PERIOD", displayName: "Load when counter equals period"},
    {name: "DL_EPWM_FALLING_EDGE_DELAY_LOAD_MODE_ON_CNTR_ZERO_PERIOD", displayName: "Load when counter equals zero or period"},
    {name: "DL_EPWM_FALLING_EDGE_DELAY_LOAD_MODE_FREEZE", displayName: "Freeze shadow to active load"},
]
let DL_EPWM_TZ_SIGNAL = [
    {name: "DL_EPWM_TZ_SIGNAL_CBC1", displayName: "TZ1 signal (INPUTXBAR0) as CBC trip source"},
    {name: "DL_EPWM_TZ_SIGNAL_CBC2", displayName: "TZ2 signal (INPUTXBAR1) as CBC trip source"},
    {name: "DL_EPWM_TZ_SIGNAL_CBC3", displayName: "TZ3 signal (INPUTXBAR2) as CBC trip source"},
    {name: "DL_EPWM_TZ_SIGNAL_CBC4", displayName: "TZ4 signal (INPUTXBAR49) as CBC trip source"},
    {name: "DL_EPWM_TZ_SIGNAL_CBC5", displayName: "TZ5 signal (INPUTXBAR50) as CBC trip source"},
    {name: "DL_EPWM_TZ_SIGNAL_CBC6", displayName: "TZ6 signal (DEBUG_HALT) as CBC trip source"},
    {name: "DL_EPWM_TZ_SIGNAL_DCAEVT2", displayName: "Digital compare A event 2 signal as CBC trip source"},
    {name: "DL_EPWM_TZ_SIGNAL_DCBEVT2", displayName: "Digital compare B event 2 signal as CBC trip source"},
    {name: "DL_EPWM_TZ_SIGNAL_OSHT1", displayName: "TZ1 signal (INPUTXBAR0) as one-shot trip source"},
    {name: "DL_EPWM_TZ_SIGNAL_OSHT2", displayName: "TZ2 signal (INPUTXBAR1) as one-shot trip source"},
    {name: "DL_EPWM_TZ_SIGNAL_OSHT3", displayName: "TZ3 signal (INPUTXBAR2) as one-shot trip source"},
    {name: "DL_EPWM_TZ_SIGNAL_OSHT4", displayName: "TZ4 signal (INPUTXBAR49) as one-shot trip source"},
    {name: "DL_EPWM_TZ_SIGNAL_OSHT5", displayName: "TZ5 signal (INPUTXBAR50) as one-shot trip source"},
    {name: "DL_EPWM_TZ_SIGNAL_OSHT6", displayName: "TZ6 signal (DEBUG_HALT) as one-shot trip source"},
    {name: "DL_EPWM_TZ_SIGNAL_DCAEVT1", displayName: "Digital compare A event 1 signal as one-shot trip source"},
    {name: "DL_EPWM_TZ_SIGNAL_DCBEVT1", displayName: "Digital compare B event 1 signal as one-shot trip source"},
]
let DL_EPWM_TRIP_ZONE_DIGITAL_COMPARE_OUTPUT = [
    {name: "DL_EPWM_TRIP_ZONE_DIGITAL_COMPARE_OUTPUT_A1", displayName: "Digital Compare output 1 A"},
    {name: "DL_EPWM_TRIP_ZONE_DIGITAL_COMPARE_OUTPUT_A2", displayName: "Digital Compare output 2 A"},
    {name: "DL_EPWM_TRIP_ZONE_DIGITAL_COMPARE_OUTPUT_B1", displayName: "Digital Compare output 1 B"},
    {name: "DL_EPWM_TRIP_ZONE_DIGITAL_COMPARE_OUTPUT_B2", displayName: "Digital Compare output 2 B"},
]
let DL_EPWM_TRIP_ZONE_DIGITAL_COMPARE_OUTPUT_EVENT = [
    {name: "DL_EPWM_TRIP_ZONE_DIGITAL_COMPARE_OUTPUT_EVENT_DC_DISABLED", displayName: "Event is disabled"},
    {name: "DL_EPWM_TRIP_ZONE_DIGITAL_COMPARE_OUTPUT_EVENT_DCXH_LOW", displayName: "Event when DCxH low"},
    {name: "DL_EPWM_TRIP_ZONE_DIGITAL_COMPARE_OUTPUT_EVENT_DCXH_HIGH", displayName: "Event when DCxH high"},
    {name: "DL_EPWM_TRIP_ZONE_DIGITAL_COMPARE_OUTPUT_EVENT_DCXL_LOW", displayName: "Event when DCxL low"},
    {name: "DL_EPWM_TRIP_ZONE_DIGITAL_COMPARE_OUTPUT_EVENT_DCXL_HIGH", displayName: "Event when DCxL high"},
    {name: "DL_EPWM_TRIP_ZONE_DIGITAL_COMPARE_OUTPUT_EVENT_DCXL_HIGH_DCXH_LOW", displayName: "Event when DCxL high and DCxH low"},
]
let DL_EPWM_TRIP_ZONE_EVENT = [
    {name: "DL_EPWM_TRIP_ZONE_EVENT_TZA", displayName: "TZ1 - TZ6, DCAEVT2, DCAEVT1"},
    {name: "DL_EPWM_TRIP_ZONE_EVENT_TZB", displayName: "TZ1 - TZ6, DCBEVT2, DCBEVT1"},
    {name: "DL_EPWM_TRIP_ZONE_EVENT_DCAEVT1", displayName: "DCAEVT1 (Digital Compare A event 1)"},
    {name: "DL_EPWM_TRIP_ZONE_EVENT_DCAEVT2", displayName: "DCAEVT2 (Digital Compare A event 2)"},
    {name: "DL_EPWM_TRIP_ZONE_EVENT_DCBEVT1", displayName: "DCBEVT1 (Digital Compare B event 1)"},
    {name: "DL_EPWM_TRIP_ZONE_EVENT_DCBEVT2", displayName: "DCBEVT2 (Digital Compare B event 2)"},
]
let DL_EPWM_TRIP_ZONE_ACTION = [
    {name: "DL_EPWM_TRIP_ZONE_ACTION_HIGH_Z", displayName: "High impedance output"},
    {name: "DL_EPWM_TRIP_ZONE_ACTION_HIGH", displayName: "High voltage state"},
    {name: "DL_EPWM_TRIP_ZONE_ACTION_LOW", displayName: "Low voltage state"},
    {name: "DL_EPWM_TRIP_ZONE_ACTION_DISABLE", displayName: "Disable action"},
]
let DL_EPWM_TRIP_ZONE_ADVANCED_EVENT = [
    {name: "DL_EPWM_TRIP_ZONE_ADVANCED_EVENT_TZB_D", displayName: "TZ1 - TZ6, DCBEVT2, DCBEVT1 while counting down"},
    {name: "DL_EPWM_TRIP_ZONE_ADVANCED_EVENT_TZB_U", displayName: "TZ1 - TZ6, DCBEVT2, DCBEVT1 while counting up"},
    {name: "DL_EPWM_TRIP_ZONE_ADVANCED_EVENT_TZA_D", displayName: "TZ1 - TZ6, DCAEVT2, DCAEVT1 while counting down"},
    {name: "DL_EPWM_TRIP_ZONE_ADVANCED_EVENT_TZA_U", displayName: "TZ1 - TZ6, DCAEVT2, DCAEVT1 while counting up"},
]
let DL_EPWM_TRIP_ZONE_ADVANCED_ACTION = [
    {name: "DL_EPWM_TRIP_ZONE_ADVANCED_ACTION_HIGH_Z", displayName: "High impedance output"},
    {name: "DL_EPWM_TRIP_ZONE_ADVANCED_ACTION_HIGH", displayName: "High voltage state"},
    {name: "DL_EPWM_TRIP_ZONE_ADVANCED_ACTION_LOW", displayName: "Low voltage state"},
    {name: "DL_EPWM_TRIP_ZONE_ADVANCED_ACTION_TOGGLE", displayName: "Toggle the output"},
    {name: "DL_EPWM_TRIP_ZONE_ADVANCED_ACTION_DISABLE", displayName: "Disable action"},
]
let DL_EPWM_TRIP_ZONE_ADV_DIGITAL_COMPARE_EVENT = [
    {name: "DL_EPWM_TRIP_ZONE_ADV_DIGITAL_COMPARE_EVENT_DCxEVT1_U", displayName: "Digital Compare event A/B 1 while counting up"},
    {name: "DL_EPWM_TRIP_ZONE_ADV_DIGITAL_COMPARE_EVENT_DCxEVT1_D", displayName: "Digital Compare event A/B 1 while counting down"},
    {name: "DL_EPWM_TRIP_ZONE_ADV_DIGITAL_COMPARE_EVENT_DCxEVT2_U", displayName: "Digital Compare event A/B 2 while counting up"},
    {name: "DL_EPWM_TRIP_ZONE_ADV_DIGITAL_COMPARE_EVENT_DCxEVT2_D", displayName: "Digital Compare event A/B 2 while counting down"},
]
let DL_EPWM_TZ_INTERRUPT = [
    {name: "DL_EPWM_TZ_INTERRUPT_CBC", displayName: "Trip Zones Cycle By Cycle interrupt"},
    {name: "DL_EPWM_TZ_INTERRUPT_OST", displayName: "Trip Zones One Shot interrupt"},
    {name: "DL_EPWM_TZ_INTERRUPT_DCAEVT1", displayName: "Digital Compare A Event 1 interrupt"},
    {name: "DL_EPWM_TZ_INTERRUPT_DCAEVT2", displayName: "Digital Compare A Event 2 interrupt"},
    {name: "DL_EPWM_TZ_INTERRUPT_DCBEVT1", displayName: "Digital Compare B Event 1 interrupt"},
    {name: "DL_EPWM_TZ_INTERRUPT_DCBEVT2", displayName: "Digital Compare B Event 2 interrupt"},
    {name: "DL_EPWM_TZ_INTERRUPT_CAPEVT", displayName: "Trip Zones Capture Event interrupt"},
]
let DL_EPWM_CYCLE_BY_CYCLE_TRIP_ZONE_CLEAR_MODE = [
    {name: "DL_EPWM_CYCLE_BY_CYCLE_TRIP_ZONE_CLEAR_MODE_ZERO", displayName: "Clear CBC pulse when counter equals zero"},
    {name: "DL_EPWM_CYCLE_BY_CYCLE_TRIP_ZONE_CLEAR_MODE_PERIOD", displayName: "Clear CBC pulse when counter equals period"},
    {name: "DL_EPWM_CYCLE_BY_CYCLE_TRIP_ZONE_CLEAR_MODE_ZERO_PERIOD", displayName: "Clear CBC pulse when counter equals zero or period"},
]
let DL_EPWM_TZ_FLAG = [
    {name: "DL_EPWM_TZ_FLAG_INTERRUPT", displayName: "Global Trip Zone interrupt flag"},
    {name: "DL_EPWM_TZ_FLAG_CBC", displayName: "Trip Zones Cycle By Cycle flag"},
    {name: "DL_EPWM_TZ_FLAG_OST", displayName: "Trip Zones One Shot flag"},
    {name: "DL_EPWM_TZ_FLAG_DCAEVT1", displayName: "Digital Compare A Event 1 flag"},
    {name: "DL_EPWM_TZ_FLAG_DCAEVT2", displayName: "Digital Compare A Event 2 flag"},
    {name: "DL_EPWM_TZ_FLAG_DCBEVT1", displayName: "Digital Compare B Event 1 flag"},
    {name: "DL_EPWM_TZ_FLAG_DCBEVT2", displayName: "Digital Compare B Event 2 flag"},
    {name: "DL_EPWM_TZ_FLAG_CAPEVT", displayName: "Trip Zones Capture Event flag"},
]
let DL_EPWM_TZCBC_FLAG = [
    {name: "DL_EPWM_TZ_CBC_FLAG_1", displayName: "Cycle by cycle flag 1"},
    {name: "DL_EPWM_TZ_CBC_FLAG_2", displayName: "Cycle by cycle flag 2"},
    {name: "DL_EPWM_TZ_CBC_FLAG_3", displayName: "Cycle by cycle flag 3"},
    {name: "DL_EPWM_TZ_CBC_FLAG_4", displayName: "Cycle by cycle flag 4"},
    {name: "DL_EPWM_TZ_CBC_FLAG_5", displayName: "Cycle by cycle flag 5"},
    {name: "DL_EPWM_TZ_CBC_FLAG_6", displayName: "Cycle by cycle flag 6"},
    {name: "DL_EPWM_TZ_CBC_FLAG_DCAEVT2", displayName: "Cycle by cycle flag for Digital compare event A2"},
    {name: "DL_EPWM_TZ_CBC_FLAG_DCBEVT2", displayName: "Cycle by cycle flag for Digital compare event B2"},
    {name: "DL_EPWM_TZ_CBC_FLAG_CAPEVT", displayName: "Cycle by cycle flag for capture event"},
]
let DL_EPWM_TZOST_FLAG = [
    {name: "DL_EPWM_TZ_OST_FLAG_OST1", displayName: "One shot flag for OST1"},
    {name: "DL_EPWM_TZ_OST_FLAG_OST2", displayName: "One shot flag for OST2"},
    {name: "DL_EPWM_TZ_OST_FLAG_OST3", displayName: "One shot flag for OST3"},
    {name: "DL_EPWM_TZ_OST_FLAG_OST4", displayName: "One shot flag for OST4"},
    {name: "DL_EPWM_TZ_OST_FLAG_OST5", displayName: "One shot flag for OST5"},
    {name: "DL_EPWM_TZ_OST_FLAG_OST6", displayName: "One shot flag for OST6"},
    {name: "DL_EPWM_TZ_OST_FLAG_DCAEVT1", displayName: "One shot flag for Digital compare event A1"},
    {name: "DL_EPWM_TZ_OST_FLAG_DCBEVT1", displayName: "One shot flag for Digital compare event B1"},
    {name: "DL_EPWM_TZ_OST_FLAG_CAPEVT", displayName: "One shot flag for capture event"},
]
let DL_EPWM_TZ_FORCE_EVENTS = [
    {name: "DL_EPWM_TZ_FORCE_EVENT_CBC", displayName: "Force Cycle By Cycle trip event"},
    {name: "DL_EPWM_TZ_FORCE_EVENT_OST", displayName: "Force a One-Shot Trip Event"},
    {name: "DL_EPWM_TZ_FORCE_EVENT_DCAEVT1", displayName: "Force Digital Compare Output A Event 1"},
    {name: "DL_EPWM_TZ_FORCE_EVENT_DCAEVT2", displayName: "Force Digital Compare Output A Event 2"},
    {name: "DL_EPWM_TZ_FORCE_EVENT_DCBEVT1", displayName: "Force Digital Compare Output B Event 1"},
    {name: "DL_EPWM_TZ_FORCE_EVENT_DCBEVT2", displayName: "Force Digital Compare Output B Event 2"},
    {name: "DL_EPWM_TZ_FORCE_EVENT_CAPEVT", displayName: "Force a Capture Event"},
]
let DL_EPWM_TBC_INTERRUPTS = [
    {name: "DL_EPWM_INT_TBCTR_DISABLED", displayName: "Time-base counter is disabled"},
    {name: "DL_EPWM_INT_TBCTR_ZERO", displayName: "Time-base counter equal to zero"},
    {name: "DL_EPWM_INT_TBCTR_PERIOD", displayName: "Time-base counter equal to period"},
    {name: "DL_EPWM_INT_TBCTR_ZERO_OR_PERIOD", displayName: "Time-base counter equal to zero or period"},
    {name: "DL_EPWM_INT_TBCTR_U_CMPA", displayName: "Time-base counter equal to CMPA when the timer is incrementing"},
    {name: "DL_EPWM_INT_TBCTR_U_CMPC", displayName: "Time-base counter equal to CMPC when the timer is incrementing"},
    {name: "DL_EPWM_INT_TBCTR_D_CMPA", displayName: "Time-base counter equal to CMPA when the timer is decrementing"},
    {name: "DL_EPWM_INT_TBCTR_D_CMPC", displayName: "Time-base counter equal to CMPC when the timer is decrementing"},
    {name: "DL_EPWM_INT_TBCTR_U_CMPB", displayName: "Time-base counter equal to CMPB when the timer is incrementing"},
    {name: "DL_EPWM_INT_TBCTR_U_CMPD", displayName: "Time-base counter equal to CMPD when the timer is incrementing"},
    {name: "DL_EPWM_INT_TBCTR_D_CMPB", displayName: "Time-base counter equal to CMPB when the timer is decrementing"},
    {name: "DL_EPWM_INT_TBCTR_D_CMPD", displayName: "Time-base counter equal to CMPD when the timer is decrementing"},
]
let DL_EPWM_ADC_START_OF_CONVERSION = [
    {name: "DL_EPWM_ADC_START_OF_CONVERSION_TYPE_A", displayName: "SOC A"},
    {name: "DL_EPWM_ADC_START_OF_CONVERSION_TYPE_B", displayName: "SOC B"},
]
let DL_EPWM_ADC_START_OF_CONVERSION_SOURCE = [
    {name: "DL_EPWM_ADC_START_OF_CONVERSION_SOURCE_DCxEVT1", displayName: "Event is based on DCxEVT1"},
    {name: "DL_EPWM_ADC_START_OF_CONVERSION_SOURCE_TBCTR_ZERO", displayName: "Time-base counter equal to zero"},
    {name: "DL_EPWM_ADC_START_OF_CONVERSION_SOURCE_TBCTR_PERIOD", displayName: "Time-base counter equal to period"},
    {name: "DL_EPWM_ADC_START_OF_CONVERSION_SOURCE_TBCTR_ZERO_OR_PERIOD", displayName: "Time-base counter equal to zero or period"},
    {name: "DL_EPWM_ADC_START_OF_CONVERSION_SOURCE_TBCTR_U_CMPA", displayName: "Time-base counter equal to CMPA when the timer is incrementing"},
    {name: "DL_EPWM_ADC_START_OF_CONVERSION_SOURCE_TBCTR_U_CMPC", displayName: "Time-base counter equal to CMPC when the timer is incrementing"},
    {name: "DL_EPWM_ADC_START_OF_CONVERSION_SOURCE_TBCTR_D_CMPA", displayName: "Time-base counter equal to CMPA when the timer is decrementing"},
    {name: "DL_EPWM_ADC_START_OF_CONVERSION_SOURCE_TBCTR_D_CMPC", displayName: "Time-base counter equal to CMPC when the timer is decrementing"},
    {name: "DL_EPWM_ADC_START_OF_CONVERSION_SOURCE_TBCTR_U_CMPB", displayName: "Time-base counter equal to CMPB when the timer is incrementing"},
    {name: "DL_EPWM_ADC_START_OF_CONVERSION_SOURCE_TBCTR_U_CMPD", displayName: "Time-base counter equal to CMPD when the timer is incrementing"},
    {name: "DL_EPWM_ADC_START_OF_CONVERSION_SOURCE_TBCTR_D_CMPB", displayName: "Time-base counter equal to CMPB when the timer is decrementing"},
    {name: "DL_EPWM_ADC_START_OF_CONVERSION_SOURCE_TBCTR_D_CMPD", displayName: "Time-base counter equal to CMPD when the timer is decrementing"},
]
let DL_EPWM_DIGITAL_COMPARE = [
    {name: "DL_EPWM_DIGITAL_COMPARE_TYPE_DCAH", displayName: "Digital Compare A High"},
    {name: "DL_EPWM_DIGITAL_COMPARE_TYPE_DCAL", displayName: "Digital Compare A Low"},
    {name: "DL_EPWM_DIGITAL_COMPARE_TYPE_DCBH", displayName: "Digital Compare B High"},
    {name: "DL_EPWM_DIGITAL_COMPARE_TYPE_DCBL", displayName: "Digital Compare B Low"},
]
let DL_EPWM_DIGITAL_COMPARE_TRIP_INPUT = [
    {name: "DL_EPWM_DIGITAL_COMPARE_TRIP_INPUT_TRIPIN1", displayName: "Trip 1 - EPWMXBAR0"},
    {name: "DL_EPWM_DIGITAL_COMPARE_TRIP_INPUT_TRIPIN2", displayName: "Trip 2 - EPWMXBAR1"},
    {name: "DL_EPWM_DIGITAL_COMPARE_TRIP_INPUT_TRIPIN3", displayName: "Trip 3 - EPWMXBAR2"},
    {name: "DL_EPWM_DIGITAL_COMPARE_TRIP_INPUT_TRIPIN4", displayName: "Trip 4 - EPWMXBAR3"},
    {name: "DL_EPWM_DIGITAL_COMPARE_TRIP_INPUT_TRIPIN5", displayName: "Trip 5 - EPWMXBAR4"},
    {name: "DL_EPWM_DIGITAL_COMPARE_TRIP_INPUT_TRIPIN6", displayName: "Trip 6 - EPWMXBAR5"},
    {name: "DL_EPWM_DIGITAL_COMPARE_TRIP_INPUT_TRIPIN7", displayName: "Trip 7 - EPWMXBAR6"},
    {name: "DL_EPWM_DIGITAL_COMPARE_TRIP_INPUT_TRIPIN8", displayName: "Trip 8 - EPWMXBAR7"},
    {name: "DL_EPWM_DIGITAL_COMPARE_TRIP_INPUT_TRIPIN9", displayName: "Trip 9 - EPWMXBAR8"},
    {name: "DL_EPWM_DIGITAL_COMPARE_TRIP_INPUT_TRIPIN10", displayName: "Trip 10 - EPWMXBAR9"},
    {name: "DL_EPWM_DIGITAL_COMPARE_TRIP_INPUT_TRIPIN11", displayName: "Trip 11 - EPWMXBAR10"},
    {name: "DL_EPWM_DIGITAL_COMPARE_TRIP_INPUT_TRIPIN12", displayName: "Trip 12 - EPWMXBAR11"},
    {name: "DL_EPWM_DIGITAL_COMPARE_TRIP_INPUT_TRIPIN13", displayName: "Trip 13 - EPWMXBAR12"},
    {name: "DL_EPWM_DIGITAL_COMPARE_TRIP_INPUT_TRIPIN14", displayName: "Trip 14 - EPWMXBAR13"},
    {name: "DL_EPWM_DIGITAL_COMPARE_TRIP_INPUT_TRIPIN15", displayName: "Trip 15 - EPWMXBAR14"},
    {name: "DL_EPWM_DIGITAL_COMPARE_TRIP_INPUT_COMBINATION", displayName: "All Trips (Trip 1 to Trip 15) are selected"},
]
let DL_EPWM_DIGITAL_COMPARE_BLANKING_PULSE = [
    {name: "DL_EPWM_DIGITAL_COMPARE_BLANKING_PULSE_TBCTR_PERIOD", displayName: "Time base counter equals period"},
    {name: "DL_EPWM_DIGITAL_COMPARE_BLANKING_PULSE_TBCTR_ZERO", displayName: "Time base counter equals zero"},
    {name: "DL_EPWM_DIGITAL_COMPARE_BLANKING_PULSE_TBCTR_ZERO_PERIOD", displayName: "Time base counter equals zero or period"},
    {name: "DL_EPWM_DIGITAL_COMPARE_BLANKING_PULSE_BLANK_PULSE_MIX", displayName: "Blank pulse mix"},
]
let DL_EPWM_DIGITAL_COMPARE_FILTER_INPUT = [
    {name: "DL_EPWM_DIGITAL_COMPARE_FILTER_INPUT_DCAEVT1", displayName: "DC filter signal source is DCAEVT1"},
    {name: "DL_EPWM_DIGITAL_COMPARE_FILTER_INPUT_DCAEVT2", displayName: "DC filter signal source is DCAEVT2"},
    {name: "DL_EPWM_DIGITAL_COMPARE_FILTER_INPUT_DCBEVT1", displayName: "DC filter signal source is DCBEVT1"},
    {name: "DL_EPWM_DIGITAL_COMPARE_FILTER_INPUT_DCBEVT2", displayName: "DC filter signal source is DCBEVT2"},
]
let DL_EPWM_DIGITAL_COMPARE_EDGE_FILTER_MODE = [
    {name: "DL_EPWM_DIGITAL_COMPARE_EDGE_FILTER_MODE_RISING", displayName: "Digital Compare Edge filter rising (low to high) edge mode"},
    {name: "DL_EPWM_DIGITAL_COMPARE_EDGE_FILTER_MODE_FALLING", displayName: "Digital Compare Edge filter falling (high to low) edge mode"},
    {name: "DL_EPWM_DIGITAL_COMPARE_EDGE_FILTER_MODE_BOTH", displayName: "Digital Compare Edge filter both edges mode"},
]
let DL_EPWM_DIGITAL_COMPARE_MODULE = [
    {name: "DL_EPWM_DIGITAL_COMPARE_MODULE_A", displayName: "Digital Compare Module A"},
    {name: "DL_EPWM_DIGITAL_COMPARE_MODULE_B", displayName: "Digital Compare Module B"},
]
let DL_EPWM_DIGITAL_COMPARE_EVENT = [
    {name: "DL_EPWM_DIGITAL_COMPARE_EVENT_1", displayName: "Digital Compare Event number 1"},
    {name: "DL_EPWM_DIGITAL_COMPARE_EVENT_2", displayName: "Digital Compare Event number 2"},
]
let DL_EPWM_DIGITAL_COMPARE_EVENT_SOURCE = [
    {name: "DL_EPWM_DIGITAL_COMPARE_EVENT_SOURCE_ORIG_SIGNAL", displayName: "Signal source is unfiltered (DCAEVT1/2)"},
    {name: "DL_EPWM_DIGITAL_COMPARE_EVENT_SOURCE_FILT_SIGNAL", displayName: "Signal source is filtered (DCEVTFILT)"},
]
let DL_EPWM_DIGITAL_COMPARE_SYNC_MODE = [
    {name: "DL_EPWM_DIGITAL_COMPARE_SYNC_MODE_SYNCED", displayName: "DC input signal is synced with TBCLK"},
    {name: "DL_EPWM_DIGITAL_COMPARE_SYNC_MODE_NOT_SYNCED", displayName: "DC input signal is not synced with TBCLK"},
]
let DL_EPWM_DIGITAL_COMPARE_CBC_LATCH_MODE = [
    {name: "DL_EPWM_DIGITAL_COMPARE_CBC_LATCH_MODE_DISABLED", displayName: "DC cycle-by-cycle(CBC) latch is disabled"},
    {name: "DL_EPWM_DIGITAL_COMPARE_CBC_LATCH_MODE_ENABLED", displayName: "DC cycle-by-cycle(CBC) latch is enabled"},
]
let DL_EPWM_DIGITAL_COMPARE_CBC_LATCH_CLEAR_EVENT = [
    {name: "DL_EPWM_DIGITAL_COMPARE_CBC_LATCH_CLEAR_EVENT_CNTR_ZERO", displayName: "Clear CBC latch when counter equals zero"},
    {name: "DL_EPWM_DIGITAL_COMPARE_CBC_LATCH_CLEAR_EVENT_ON_CNTR_PERIOD", displayName: "Clear CBC latch when counter equals period"},
    {name: "DL_EPWM_DIGITAL_COMPARE_CBC_LATCH_CLEAR_EVENT_ON_CNTR_ZERO_PERIOD", displayName: "Clear CBC latch when counter equals zero or period"},
]
let DL_EPWM_DC_COMBINATIONAL_TRIP_IN = [
    {name: "DL_EPWM_DC_COMBINATIONAL_TRIPIN1", displayName: "Trip 1 input - EPWMXBAR0"},
    {name: "DL_EPWM_DC_COMBINATIONAL_TRIPIN2", displayName: "Trip 2 input - EPWMXBAR1"},
    {name: "DL_EPWM_DC_COMBINATIONAL_TRIPIN3", displayName: "Trip 3 input - EPWMXBAR2"},
    {name: "DL_EPWM_DC_COMBINATIONAL_TRIPIN4", displayName: "Trip 4 input - EPWMXBAR3"},
    {name: "DL_EPWM_DC_COMBINATIONAL_TRIPIN5", displayName: "Trip 5 input - EPWMXBAR4"},
    {name: "DL_EPWM_DC_COMBINATIONAL_TRIPIN6", displayName: "Trip 6 input - EPWMXBAR5"},
    {name: "DL_EPWM_DC_COMBINATIONAL_TRIPIN7", displayName: "Trip 7 input - EPWMXBAR6"},
    {name: "DL_EPWM_DC_COMBINATIONAL_TRIPIN8", displayName: "Trip 8 input - EPWMXBAR7"},
    {name: "DL_EPWM_DC_COMBINATIONAL_TRIPIN9", displayName: "Trip 9 input - EPWMXBAR8"},
    {name: "DL_EPWM_DC_COMBINATIONAL_TRIPIN10", displayName: "Trip 10 input - EPWMXBAR9"},
    {name: "DL_EPWM_DC_COMBINATIONAL_TRIPIN11", displayName: "Trip 11 input - EPWMXBAR10"},
    {name: "DL_EPWM_DC_COMBINATIONAL_TRIPIN12", displayName: "Trip 12 input - EPWMXBAR11"},
    {name: "DL_EPWM_DC_COMBINATIONAL_TRIPIN13", displayName: "Trip 13 input - EPWMXBAR12"},
    {name: "DL_EPWM_DC_COMBINATIONAL_TRIPIN14", displayName: "Trip 14 input - EPWMXBAR13"},
    {name: "DL_EPWM_DC_COMBINATIONAL_TRIPIN15", displayName: "Trip 15 input - EPWMXBAR14"},
]
let DL_EPWM_VALLEY_TRIGGER_SOURCE = [
    {name: "DL_EPWM_VALLEY_TRIGGER_SOURCE_SOFTWARE", displayName: "Valley capture triggered by software"},
    {name: "DL_EPWM_VALLEY_TRIGGER_SOURCE_CNTR_ZERO", displayName: "Valley capture triggered when counter is equal to zero"},
    {name: "DL_EPWM_VALLEY_TRIGGER_SOURCE_CNTR_PERIOD", displayName: "Valley capture triggered when counter is equal to period"},
    {name: "DL_EPWM_VALLEY_TRIGGER_SOURCE_CNTR_ZERO_PERIOD", displayName: "Valley capture triggered when counter is equal to zero or period"},
    {name: "DL_EPWM_VALLEY_TRIGGER_SOURCE_DCAEVT1", displayName: "Valley capture triggered by DCAEVT1 (Digital Compare A event 1)"},
    {name: "DL_EPWM_VALLEY_TRIGGER_SOURCE_DCAEVT2", displayName: "Valley capture triggered by DCAEVT2 (Digital Compare A event 2)"},
    {name: "DL_EPWM_VALLEY_TRIGGER_SOURCE_DCBEVT1", displayName: "Valley capture triggered by DCBEVT1 (Digital Compare B event 1)"},
    {name: "DL_EPWM_VALLEY_TRIGGER_SOURCE_DCBEVT2", displayName: "Valley capture triggered by DCBEVT2 (Digital Compare B event 2)"},
]
let DL_EPWM_VALLEY_DELAY_MODE = [
    {name: "DL_EPWM_VALLEY_DELAY_MODE_SW_DELAY", displayName: "Delay value equals the offset value defined by software"},
    {name: "DL_EPWM_VALLEY_DELAY_MODE_VCNT_DELAY_SW_DELAY", displayName: "Delay value equals the sum of the Hardware counter value and the offset value defined by software"},
    {name: "DL_EPWM_VALLEY_DELAY_MODE_VCNT_DELAY_SHIFT_1_SW_DELAY", displayName: "Delay value equals the Hardware counter shifted by (1 + the offset value defined by software)"},
    {name: "DL_EPWM_VALLEY_DELAY_MODE_VCNT_DELAY_SHIFT_2_SW_DELAY", displayName: "Delay value equals the Hardware counter shifted by (2 + the offset value defined by software)"},
    {name: "DL_EPWM_VALLEY_DELAY_MODE_VCNT_DELAY_SHIFT_4_SW_DELAY", displayName: "Delay value equals the Hardware counter shifted by (4 + the offset value defined by software)"},
]
let DL_EPWM_VALLEY_COUNTER_EDGE = [
    {name: "DL_EPWM_VALLEY_COUNTER_EDGE_START_EDGE", displayName: "Valley count start edge"},
    {name: "DL_EPWM_VALLEY_COUNTER_EDGE_STOP_EDGE", displayName: "Valley count stop edge"},
]
let DL_EPWM_GLOBAL_LOAD_TRIGGER = [
    {name: "DL_EPWM_GLOBAL_LOAD_TRIGGER_CNTR_ZERO", displayName: "Load when counter is equal to zero"},
    {name: "DL_EPWM_GLOBAL_LOAD_TRIGGER_CNTR_PERIOD", displayName: "Load when counter is equal to period"},
    {name: "DL_EPWM_GLOBAL_LOAD_TRIGGER_CNTR_ZERO_PERIOD", displayName: "Load when counter is equal to zero or period"},
    {name: "DL_EPWM_GLOBAL_LOAD_TRIGGER_SYNC", displayName: "Load on sync event"},
    {name: "DL_EPWM_GLOBAL_LOAD_TRIGGER_SYNC_OR_CNTR_ZERO", displayName: "Load on sync event or when counter is equal to zero"},
    {name: "DL_EPWM_GLOBAL_LOAD_TRIGGER_SYNC_OR_CNTR_PERIOD", displayName: "Load on sync event or when counter is equal to period"},
    {name: "DL_EPWM_GLOBAL_LOAD_TRIGGER_SYNC_CNTR_ZERO_PERIOD", displayName: "Load on sync event or when counter is equal to period or zero"},
    {name: "DL_EPWM_GLOBAL_LOAD_TRIGGER_CNTR_U_CMPC", displayName: "Load when counter is equal to CMPC while incrementing"},
    {name: "DL_EPWM_GLOBAL_LOAD_TRIGGER_CNTR_D_CMPC", displayName: "Load when counter is equal to CMPC while decrementing"},
    {name: "DL_EPWM_GLOBAL_LOAD_TRIGGER_CNTR_U_CMPD", displayName: "Load when counter is equal to CMPD while incrementing"},
    {name: "DL_EPWM_GLOBAL_LOAD_TRIGGER_CNTR_D_CMPD", displayName: "Load when counter is equal to CMPD while decrementing"},
    {name: "DL_EPWM_GLOBAL_LOAD_TRIGGER_GLOBAL_FORCE", displayName: "Load on global force"},
]
let DL_EPWM_GLOBAL_LOAD_REGISTER = [
    {name: "DL_EPWM_GL_REGISTER_TBPRD_TBPRDHR", displayName: "Global load TBPRD:TBPRDHR"},
    {name: "DL_EPWM_GL_REGISTER_CMPA_CMPAHR", displayName: "Global load CMPA:CMPAHR"},
    {name: "DL_EPWM_GL_REGISTER_CMPB_CMPBHR", displayName: "Global load CMPB:CMPBHR"},
    {name: "DL_EPWM_GL_REGISTER_CMPC", displayName: "Global load CMPC"},
    {name: "DL_EPWM_GL_REGISTER_CMPD", displayName: "Global load CMPD"},
    {name: "DL_EPWM_GL_REGISTER_DBRED_DBREDHR", displayName: "Global load DBRED:DBREDHR"},
    {name: "DL_EPWM_GL_REGISTER_DBFED_DBFEDHR", displayName: "Global load DBFED:DBFEDHR"},
    {name: "DL_EPWM_GL_REGISTER_DBCTL", displayName: "Global load DBCTL"},
    {name: "DL_EPWM_GL_REGISTER_AQCTLA_AQCTLA2", displayName: "Global load AQCTLA/A2"},
    {name: "DL_EPWM_GL_REGISTER_AQCTLB_AQCTLB2", displayName: "Global load AQCTLB/B2"},
    {name: "DL_EPWM_GL_REGISTER_AQCSFRC", displayName: "Global load AQCSFRC"},
]
let DL_EPWM_LOCK_REGISTER_GROUP = [
    {name: "DL_EPWM_LOCK_REGISTER_GROUP_HRPWM", displayName: "HRPWM register group"},
    {name: "DL_EPWM_LOCK_REGISTER_GROUP_GLOBAL_LOAD", displayName: "Global load register group"},
    {name: "DL_EPWM_LOCK_REGISTER_GROUP_TRIP_ZONE", displayName: "Trip zone register group"},
    {name: "DL_EPWM_LOCK_REGISTER_GROUP_TRIP_ZONE_CLEAR", displayName: "Trip zone clear group"},
    {name: "DL_EPWM_LOCK_REGISTER_GROUP_DIGITAL_COMPARE", displayName: "Digital compare group"},
]
let DL_EPWM_EMULATION_MODE = [
    {name: "DL_EPWM_EMULATION_MODE_STOP_AFTER_NEXT_TB", displayName: "Stop after next Time Base counter increment or decrement"},
    {name: "DL_EPWM_EMULATION_MODE_STOP_AFTER_FULL_CYCLE", displayName: "Stop when counter completes whole cycle"},
    {name: "DL_EPWM_EMULATION_MODE_FREE_RUN", displayName: "Free run"},
]
let DL_EPWM_HRPWM_CHANNEL = [
    {name: "DL_EPWM_HRPWM_CHANNEL_A", displayName: "HRPWM Channel A"},
    {name: "DL_EPWM_HRPWM_CHANNEL_B", displayName: "HRPWM Channel B"},
]
let DL_EPWM_HRPWM_MEP_EDGE_MODE = [
    {name: "DL_EPWM_HRPWM_MEP_CTRL_DISABLE", displayName: "HRPWM MEP disabled"},
    {name: "DL_EPWM_HRPWM_MEP_CTRL_RISING_EDGE", displayName: "MEP controls rising edge"},
    {name: "DL_EPWM_HRPWM_MEP_CTRL_FALLING_EDGE", displayName: "MEP controls falling edge"},
    {name: "DL_EPWM_HRPWM_MEP_CTRL_RISING_AND_FALLING_EDGE", displayName: "MEP controls both rising and falling edge"},
]
let DL_EPWM_HRPWM_MEP_CTRL_MODE = [
    {name: "DL_EPWM_HRPWM_MEP_DUTY_PERIOD_CTRL", displayName: "CMPAHR/CMPBHR or TBPRDHR controls MEP edge"},
    {name: "DL_EPWM_HRPWM_MEP_PHASE_CTRL", displayName: "TBPHSHR controls MEP edge"},
]
let DL_EPWM_HRPWM_LOAD_MODE = [
    {name: "DL_EPWM_HRPWM_LOAD_ON_CNTR_ZERO", displayName: "Load when counter equals zero"},
    {name: "DL_EPWM_HRPWM_LOAD_ON_CNTR_PERIOD", displayName: "Load when counter equals period"},
    {name: "DL_EPWM_HRPWM_LOAD_ON_CNTR_ZERO_PERIOD", displayName: "Load when counter equals zero or period"},
    {name: "DL_EPWM_HRPWM_LOAD_ON_CMPX_EQ", displayName: "Load on translator event CMPA/B-3"},
]
let DL_EPWM_HRPWM_CHANNEL_B_OUTPUT = [
    {name: "DL_EPWM_HRPWM_OUTPUT_ON_B_NORMAL", displayName: "ePWMxB output is the normal ePWMxB signal"},
    {name: "DL_EPWM_HRPWM_OUTPUT_ON_B_INV_A", displayName: "ePWMxB output is an inverted version of ePWMxA"},
]
let DL_EPWM_HRPWM_COUNTER_COMPARE_MODULE = [
    {name: "DL_EPWM_HRPWM_COUNTER_COMPARE_A", displayName: "Counter compare A (CMPA:CMPAHR registers)"},
    {name: "DL_EPWM_HRPWM_COUNTER_COMPARE_B", displayName: "Counter compare B (CMPB:CMPBHR registers)"},
]
let DL_EPWM_HRPWM_MEP_DEAD_BAND_EDGE_MODE = [
    {name: "DL_EPWM_HRPWM_DB_MEP_CTRL_DISABLE", displayName: "HRPWM Dead Band MEP disabled"},
    {name: "DL_EPWM_HRPWM_DB_MEP_CTRL_RED", displayName: "MEP controls Rising Edge Delay"},
    {name: "DL_EPWM_HRPWM_DB_MEP_CTRL_FED", displayName: "MEP controls Falling Edge Delay"},
    {name: "DL_EPWM_HRPWM_DB_MEP_CTRL_RED_FED", displayName: "MEP controls both Rising and Falling Edge Delay"},
]
module.exports = {
    DL_EPWM_CLOCK_DIVIDER,
    DL_EPWM_HS_CLOCK_DIVIDER,
    DL_EPWM_PERIOD_LOAD_MODE,
    DL_EPWM_TIME_BASE_COUNT_MODE,
    DL_EPWM_PERIOD_SHADOW_LOAD_MODE,
    DL_EPWM_DEAD_BAND_CLOCK_MODE,
    DL_EPWM_SYNC_COUNT_MODE,
    DL_EPWM_SYNC_IN_PULSE_SOURCE,
    DL_EPWM_ONE_SHOT_SYNC_OUT_TRIGGER,
    DL_EPWM_SYNC_PULSE_SOURCE,
    DL_EPWM_SYNC_OUT_PULSE_SOURCE,
    DL_EPWM_COUNTER_COMPARE_MODULE,
    DL_EPWM_COUNTER_COMPARE_LOAD_MODE,
    DL_EPWM_ACTION_QUALIFIER_MODULE,
    DL_EPWM_ACTION_QUALIFIER_LOAD_MODE,
    DL_EPWM_ACTION_QUALIFIER_TRIGGER_SOURCE,
    DL_EPWM_ACTION_QUALIFIER_OUTPUT_EVENT,
    DL_EPWM_ACTION_QUALIFIER_OUTPUT,
    DL_EPWM_ACTION_QUALIFIER_OUTPUT_MODULE,
    DL_EPWM_ACTION_QUALIFIER_EVENT_ACTION,
    DL_EPWM_ADDITIONAL_ACTION_QUALIFIER_EVENT_ACTION,
    DL_EPWM_ACTION_QUALIFIER_CONT_FORCE,
    DL_EPWM_ACTION_QUALIFIER_SW_OUTPUT,
    DL_EPWM_DEAD_BAND_OUTPUT,
    DL_EPWM_DEAD_BAND_DELAY_MODE,
    DL_EPWM_DEAD_BAND_POLARITY,
    DL_EPWM_DB_INPUT,
    DL_EPWM_DEAD_BAND_CONTROL_LOAD_MODE,
    DL_EPWM_RISING_EDGE_DELAY_LOAD_MODE,
    DL_EPWM_FALLING_EDGE_DELAY_LOAD_MODE,
    DL_EPWM_TZ_SIGNAL,
    DL_EPWM_TRIP_ZONE_DIGITAL_COMPARE_OUTPUT,
    DL_EPWM_TRIP_ZONE_DIGITAL_COMPARE_OUTPUT_EVENT,
    DL_EPWM_TRIP_ZONE_EVENT,
    DL_EPWM_TRIP_ZONE_ACTION,
    DL_EPWM_TRIP_ZONE_ADVANCED_EVENT,
    DL_EPWM_TRIP_ZONE_ADVANCED_ACTION,
    DL_EPWM_TRIP_ZONE_ADV_DIGITAL_COMPARE_EVENT,
    DL_EPWM_TZ_INTERRUPT,
    DL_EPWM_CYCLE_BY_CYCLE_TRIP_ZONE_CLEAR_MODE,
    DL_EPWM_TZ_FLAG,
    DL_EPWM_TZCBC_FLAG,
    DL_EPWM_TZOST_FLAG,
    DL_EPWM_TZ_FORCE_EVENTS,
    DL_EPWM_TBC_INTERRUPTS,
    DL_EPWM_ADC_START_OF_CONVERSION,
    DL_EPWM_ADC_START_OF_CONVERSION_SOURCE,
    DL_EPWM_DIGITAL_COMPARE,
    DL_EPWM_DIGITAL_COMPARE_TRIP_INPUT,
    DL_EPWM_DIGITAL_COMPARE_BLANKING_PULSE,
    DL_EPWM_DIGITAL_COMPARE_FILTER_INPUT,
    DL_EPWM_DIGITAL_COMPARE_EDGE_FILTER_MODE,
    DL_EPWM_DIGITAL_COMPARE_MODULE,
    DL_EPWM_DIGITAL_COMPARE_EVENT,
    DL_EPWM_DIGITAL_COMPARE_EVENT_SOURCE,
    DL_EPWM_DIGITAL_COMPARE_SYNC_MODE,
    DL_EPWM_DIGITAL_COMPARE_CBC_LATCH_MODE,
    DL_EPWM_DIGITAL_COMPARE_CBC_LATCH_CLEAR_EVENT,
    DL_EPWM_DC_COMBINATIONAL_TRIP_IN,
    DL_EPWM_VALLEY_TRIGGER_SOURCE,
    DL_EPWM_VALLEY_DELAY_MODE,
    DL_EPWM_VALLEY_COUNTER_EDGE,
    DL_EPWM_GLOBAL_LOAD_TRIGGER,
    DL_EPWM_GLOBAL_LOAD_REGISTER,
    DL_EPWM_LOCK_REGISTER_GROUP,
    DL_EPWM_EMULATION_MODE,
    DL_EPWM_HRPWM_CHANNEL,
    DL_EPWM_HRPWM_MEP_EDGE_MODE,
    DL_EPWM_HRPWM_MEP_CTRL_MODE,
    DL_EPWM_HRPWM_LOAD_MODE,
    DL_EPWM_HRPWM_CHANNEL_B_OUTPUT,
    DL_EPWM_HRPWM_COUNTER_COMPARE_MODULE,
    DL_EPWM_HRPWM_MEP_DEAD_BAND_EDGE_MODE,
}
/* beautify ignore:end */