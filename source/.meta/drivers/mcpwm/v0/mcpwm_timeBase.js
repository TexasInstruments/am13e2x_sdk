/*
 * Copyright (c) 2018-2019, Texas Instruments Incorporated - http://www.ti.com
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * *  Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *
 * *  Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * *  Neither the name of Texas Instruments Incorporated nor the names of
 *    its contributors may be used to endorse or promote products derived
 *    from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 * THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR
 * CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS;
 * OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 * WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR
 * OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
 * EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 *
 */

/*
 *  ======== mcpwm.syscfg.js ========
 */
"use strict";


let Common = system.getScript("/common");
let pwm_options = system.getScript(`/driverlib/device_driverlib_peripherals/${Common.getSocName()}/dl_mcpwm.js`);


let config = [
    {
        name        : "clockDivider",
        displayName : "Time Base Clock Divider",
        description : 'CLKDIV: These bits select the time base clock pre-scale value, TBCLK = MCPWMCLK/(CLKDIV)',
        default     : pwm_options.DL_MCPWM_CLOCK_DIVIDER[0].name,
        options     : pwm_options.DL_MCPWM_CLOCK_DIVIDER,
    },
    {
        name        : "tbClkFreq",
        default     : 0,
        hidden      : true,
        getValue    : (inst) => {
            let div = Number(inst.clockDivider.replace("DL_MCPWM_CLOCK_DIVIDER_",""));
            return Common.getBUSCLKFreq("MCPWM") / div
        }
    },
    {
        name        : "tbClkFreq_display",
        displayName : "Time Base Clock Frequency",
        default     : "",
        getValue    : (inst) => {
            let div = Number(inst.clockDivider.replace("DL_MCPWM_CLOCK_DIVIDER_",""));
            return Common.getUnitPrefix(inst.tbClkFreq).str+"Hz"
        }
    },
    {
        name        : "counterMode",
        displayName : "Counter Mode",
        description : 'Mode of the Counter value for the Time Base Counter Submodule',
        default     : "DL_MCPWM_COUNTER_MODE_STOP_FREEZE",
        options     : pwm_options.DL_MCPWM_TIME_BASE_COUNT_MODE,
        onChange    : (inst, ui) => {
            ui.counterDirectionAfterSync.hidden = (inst.counterMode != "DL_MCPWM_COUNTER_MODE_UP_DOWN");
        }
    },
    {
        name        : "counterDirectionAfterSync",
        displayName : 'Counter Direction After Sync',
        description : 'The direction the time-base counter (TBCTR) will count after a synchronization event occurs',
        hidden      : true,
        default     : pwm_options.DL_MCPWM_SYNC_COUNT_MODE[0].name,
        options     : pwm_options.DL_MCPWM_SYNC_COUNT_MODE,
    },
    {
        name        : "presetActive",
        hidden      : true,
        default     : false,
        onChange    : (inst, ui) => {
            ui.periodValue.hidden           = inst.presetActive;
            ui.periodValueFromPreset.hidden = !inst.presetActive;
            ui.clockDivider.readOnly        = inst.presetActive;
        }
    },
    {
        name        : "periodValue",
        displayName : "Time Base Period",
        description : 'Period for the Time Base Counter Submodule',
        default     : 0,
        range       : [0, 0xFFFF]
    },
    {
        name        : "periodValueFromPreset",
        displayName : "Time Base Period",
        description : "Computed automatically from Target PWM Frequency. Select CUSTOM preset to edit manually.",
        hidden      : true,
        default     : 0,
        getValue    : (inst) => {
            let parent = inst.$ownedBy;
            if (!parent || !(parent.targetFrequencyKHz > 0)) return 0;
            let freqHz   = parent.targetFrequencyKHz * 1e3;
            let isCenter = inst.counterMode === "DL_MCPWM_COUNTER_MODE_UP_DOWN";
            let period   = isCenter
                ? Math.round(inst.tbClkFreq / freqHz / 2)
                : Math.round(inst.tbClkFreq / freqHz) - 1;
            return (period >= 0 && period <= 0xFFFF) ? period : 0;
        }
    },
    {
        name        : "pwmFreq",
        displayName : "PWM Frequency",
        default     : "",
        getValue    : (inst) => {
            let div    = Number(inst.clockDivider.replace("DL_MCPWM_CLOCK_DIVIDER_",""));
            let tbClk  = Common.getBUSCLKFreq("MCPWM") / div;
            let parent = inst.$ownedBy;
            let isPreset = parent && parent.quickPreset !== "NONE" && parent.quickPreset !== "CUSTOM";
            let pv = isPreset ? inst.periodValueFromPreset : inst.periodValue;
            if(inst.counterMode == "DL_MCPWM_COUNTER_MODE_UP") {
                return Common.getUnitPrefix(tbClk / (pv + 1)).str+"Hz"
            }
            else if(inst.counterMode == "DL_MCPWM_COUNTER_MODE_UP_DOWN" && pv != 0) {
                return Common.getUnitPrefix(tbClk / (pv * 2)).str+"Hz"
            }
            else {
                return "NA"
            }
        }
    },
    {
        name        : "initialCounterValue",
        displayName : "Time Base Counter Initial Value",
        default     : 0,
        range       : [0, 0xFFFF]
    },
    {
        name        : "enablePhaseShift",
        displayName : "Enable Phase Shift Load",
        description : 'Enable phase shift load for the Time Base Counter Submodule',
        default     : false,
        onChange    : (inst, ui) => {
            ui.phaseShiftValue.hidden = !inst.enablePhaseShift
        }
    },
    {
        name        : "phaseShiftValue",
        displayName : 'Phase Shift Value',
        description : 'Phase Shift Value for the Time Base Counter Submodule',
        hidden      : true,
        default     : 0,
    },
    {
        name        : "syncInSource",
        displayName : "Sync In Pulse Source",
        description : 'Sync in Pulse for the Time Base Counter Submodule',
        default     : pwm_options.DL_MCPWM_SYNC_IN_PULSE_SOURCE[0].name,
        options     : pwm_options.DL_MCPWM_SYNC_IN_PULSE_SOURCE,
    },
    {
        name        : "syncPerSource",
        displayName : "SYNCPER Source Select",
        description : 'Selects the source of the MCPWMSYNCPER signal that goes to the CMPSS',
        default     : pwm_options.DL_MCPWM_SYNCPERSEL_SOURCE[0].name,
        options     : pwm_options.DL_MCPWM_SYNCPERSEL_SOURCE
    },
    {
        name        : "syncOutPulseMode",
        displayName : "Sync Out Pulse",
        description : 'Sync Out Pulse for the Time Base Counter Submodule',
        default     : pwm_options.DL_MCPWM_SYNC_OUT_PULSE_MODE[0].name,
        options     : pwm_options.DL_MCPWM_SYNC_OUT_PULSE_MODE
    },
    {
        name        : "emulationMode",
        displayName : "Emulation Mode",
        description : 'Behavior of the PWM time-base counter during emulation events',
        default     : pwm_options.DL_MCPWM_EMULATION_MODE[0].name,
        options     : pwm_options.DL_MCPWM_EMULATION_MODE
    },
]

var mcpwmTimeBaseModule = {
    config,
};


exports = mcpwmTimeBaseModule;
