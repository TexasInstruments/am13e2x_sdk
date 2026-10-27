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

function onChangeDeadbandMode(inst, ui, mode)
{
    if (mode == "AH")
    {
        inst.inputRED = "DL_MCPWM_DB_INPUT_PWMA";
        inst.inputFED = "DL_MCPWM_DB_INPUT_PWMA";

        inst.polarityRED = "DL_MCPWM_DB_POLARITY_ACTIVE_HIGH";
        inst.polarityFED = "DL_MCPWM_DB_POLARITY_ACTIVE_HIGH";

        inst.enableRED = true;
        inst.enableFED = true;

        inst.outputSwapOutA = false;
        inst.outputSwapOutB = false;
    }
    else if (mode == "AL")
    {
        inst.inputRED = "DL_MCPWM_DB_INPUT_PWMA";
        inst.inputFED = "DL_MCPWM_DB_INPUT_PWMA";

        inst.polarityRED = "DL_MCPWM_DB_POLARITY_ACTIVE_LOW";
        inst.polarityFED = "DL_MCPWM_DB_POLARITY_ACTIVE_LOW";

        inst.enableRED = true;
        inst.enableFED = true;

        inst.outputSwapOutA = false;
        inst.outputSwapOutB = false;

    }
    else if (mode == "AHC")
    {
        inst.inputRED = "DL_MCPWM_DB_INPUT_PWMA";
        inst.inputFED = "DL_MCPWM_DB_INPUT_PWMA";

        inst.polarityRED = "DL_MCPWM_DB_POLARITY_ACTIVE_HIGH";
        inst.polarityFED = "DL_MCPWM_DB_POLARITY_ACTIVE_LOW";

        inst.enableRED = true;
        inst.enableFED = true;

        inst.outputSwapOutA = false;
        inst.outputSwapOutB = false;
    }
    else if (mode == "ALC")
    {
        inst.inputRED = "DL_MCPWM_DB_INPUT_PWMA";
        inst.inputFED = "DL_MCPWM_DB_INPUT_PWMA";

        inst.polarityRED = "DL_MCPWM_DB_POLARITY_ACTIVE_LOW";
        inst.polarityFED = "DL_MCPWM_DB_POLARITY_ACTIVE_HIGH";

        inst.enableRED = true;
        inst.enableFED = true;

        inst.outputSwapOutA = false;
        inst.outputSwapOutB = false;
    }
    else if (mode == "DUAL")
    {
        inst.inputRED = "DL_MCPWM_DB_INPUT_PWMB";
        inst.inputFED = "DL_MCPWM_DB_INPUT_DB_RED";

        inst.polarityRED = "DL_MCPWM_DB_POLARITY_ACTIVE_HIGH";
        inst.polarityFED = "DL_MCPWM_DB_POLARITY_ACTIVE_HIGH";

        inst.enableRED = false;
        inst.enableFED = true;

        inst.outputSwapOutA = false;
        inst.outputSwapOutB = false;
    }
}


let config = [
    {
        name        : "GROUP_DEADBAND_MODE",
        displayName : "Common Dead-Band Modes",
        description : 'Mode for the Dead-Band Submodule',
        config      : [
            {
                name        : "AH",
                displayName : "Active High",
                description : '',
                buttonText  : "Setup the Dead-Band Module",
                onComplete  : (inst, ui, result) => {
                    onChangeDeadbandMode(inst, ui, "AH")
                },
            },
            {
                name        : "AL",
                displayName : "Active Low",
                description : '',
                buttonText  : "Setup the Dead-Band Module",
                onComplete  : (inst, ui, result) => {
                    onChangeDeadbandMode(inst, ui, "AL")
                },
            },
            {
                name        : "AHC",
                displayName : "Active High Complementary",
                description : '',
                buttonText  : "Setup the Dead-Band Module",
                onComplete  : (inst, ui, result) => {
                    onChangeDeadbandMode(inst, ui, "AHC")
                },
            },
            {
                name        : "ALC",
                displayName : "Active Low Complementary",
                description : '',
                buttonText  : "Setup the Dead-Band Module",
                onComplete  : (inst, ui, result) => {
                    onChangeDeadbandMode(inst, ui, "ALC")
                },
            },
            {
                name        : "DUAL",
                displayName : "Dual Edge Delay Mode",
                description : '',
                buttonText  : "Setup the Dead-Band Module",
                onComplete  : (inst, ui, result) => {
                    onChangeDeadbandMode(inst, ui, "DUAL")
                },
            },
        ],
    },
    {
        name        : "GROUP_RED",
        displayName : "Rising Edge Delay (RED) Path",
        collapsed   : false,
        config      : [
            {
                name        : "inputRED",
                displayName : "Rising Edge Delay Input",
                description : 'Select the source for DBRED (Rising Edge Delay)',
                default     : "DL_MCPWM_DB_INPUT_PWMA",
                options     : [
                    {name: "DL_MCPWM_DB_INPUT_PWMA", displayName: "PWMA signal is used as input to RED"},
                    {name: "DL_MCPWM_DB_INPUT_PWMB", displayName: "PWMB signal is used as input to RED"},
                ]
            },
            {
                name        : "delayRED",
                displayName : "Rising Edge Delay Value",
                description : 'DBRED (Rising Edge Delay) delay value',
                default     : 0,
                range       : [0, 0x3FFF]
            },
            {
                name        : "delayREDTime",
                displayName : "Rising Edge Delay Time",
                default     : "",
                getValue    : (inst) => {
                    let tbclk = inst.$ownedBy.timeBase.tbClkFreq;
                    return Common.getUnitPrefix(inst.delayRED/tbclk).str+"s"
                }
            },
            {
                name        : "polarityRED",
                displayName : "Rising Edge Delay Polarity",
                description : 'Whether or not to invert RED (Rising Edge Delay)',
                default     : pwm_options.DL_MCPWM_DEADBAND_POLARITY[0].name,
                options     : pwm_options.DL_MCPWM_DEADBAND_POLARITY
            },
        ]
    },
    {
        name        : "GROUP_FED",
        displayName : "Falling Edge Delay (FED) Path",
        collapsed   : false,
        config      : [
            {
                name        : "inputFED",
                displayName : "Falling Edge Delay Input",
                description : 'Select the source for DBFED (Falling Edge Delay)',
                default     : "DL_MCPWM_DB_INPUT_PWMA",
                options     : [
                    {name: "DL_MCPWM_DB_INPUT_PWMA", displayName: "PWMA signal is used as input to FED"},
                    {name: "DL_MCPWM_DB_INPUT_PWMB", displayName: "PWMB signal is used as input to FED"},
                    {name: "DL_MCPWM_DB_INPUT_DB_RED", displayName: "RED output signal is used as input to FED"},
                ]
            },
            {
                name        : "delayFED",
                displayName : "Falling Edge Delay Value",
                description : 'DBFED (Falling Edge Delay) delay value',
                default     : 0,
                range       : [0, 0x3FFF]
            },
            {
                name        : "delayFEDTime",
                displayName : "Falling Edge Delay Time",
                default     : "",
                getValue    : (inst) => {
                    let tbclk = inst.$ownedBy.timeBase.tbClkFreq;
                    return Common.getUnitPrefix(inst.delayFED/tbclk).str+"s"
                }
            },
            {
                name        : "polarityFED",
                displayName : "Falling Edge Delay Polarity",
                description : 'Whether or not to invert FED (Falling Edge Delay)',
                default     : pwm_options.DL_MCPWM_DEADBAND_POLARITY[0].name,
                options     : pwm_options.DL_MCPWM_DEADBAND_POLARITY
            },
        ]
    },
    {
        name        : "enableRED",
        displayName : "Enable Rising Edge Delay On Path A",
        description : 'Enable DBRED (Rising Edge Delay) by choosing it as the source for the A path',
        default     : false,
    },
    {
        name        : "enableFED",
        displayName : "Enable Falling Edge Delay On Path B",
        description : 'Enable DBFED (Falling Edge Delay) by choosing it as the source for the B path',
        default     : false,
    },
    {
        name        : "outputSwapOutA",
        displayName : "Swap Output For MCPWMxA",
        description : 'Check to enable output swap. Channel A path to Out B.',
        default     : false,
    },
    {
        name        : "outputSwapOutB",
        displayName : "Swap Output For MCPWMxB",
        description : 'Check to enable output swap. Channel B path to Out A.',
        default     : false,
    },

]

var mcpwmDBModule = {
    config,
};


exports = mcpwmDBModule;
