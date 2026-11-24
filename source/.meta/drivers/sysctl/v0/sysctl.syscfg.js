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
 *  ======== SYSCTL.syscfg.js ========
 */
"use strict";


let Common = system.getScript("/common");
let soc = system.getScript(`/soc/${Common.getSocName()}/drivers`);
let sysctl_options = system.getScript(`/driverlib/device_driverlib_peripherals/${Common.getSocName()}/dl_sysctl.js`);


// Default clockConfig - device specific
let defaults  = {
    "MCLKSource"    : "DL_SYSCTL_MCLK_SOURCE_HSCLK",
    "HSCLK"         : "DL_SYSCTL_HSCLK_SOURCE_SYSPLL",
    "HFCLK"         : "XTAL",
    "SYSPLLSource"  : "DL_SYSCTL_SYSPLL_REF_SYSOSC",
    "PDIV"          : "DL_SYSCTL_SYSPLL_PDIV_8",
    "QDIV"          : 125,
    "RDIVCLK0"      : "DL_SYSCTL_SYSPLL_RDIVCLK0_DIV2",
    "RDIVCLK1"      : "DL_SYSCTL_SYSPLL_RDIVCLK1_DIV2",
    "EXTDIVMCLK"    : "1",
    "CANCLK"        : "DL_SYSCTL_CANCLK_SOURCE_SYSPLL_DIV2",
};


/* QUICK CLOCK PROFILES CONFIGURATION */
let configClockProfile1 = {
    name             : "CONFIG_CLOCK_PROFILE_SYSOSC_250", /* 250MHz MCLK, SYSPLL referenced from SYSOSC */
    useHFCLK         : false,
    SYSPLLSource     : "DL_SYSCTL_SYSPLL_REF_SYSOSC",
    SYSPLL_Pdiv      : "DL_SYSCTL_SYSPLL_PDIV_8",
    SYSPLL_Qdiv      : 125,
    SYSPLL_CLK0Div   : "DL_SYSCTL_SYSPLL_RDIVCLK0_DIV2",
    SYSPLL_CLK1Div   : "DL_SYSCTL_SYSPLL_RDIVCLK1_DIV2",
    HSCLKSource      : "DL_SYSCTL_HSCLK_SOURCE_SYSPLL",
    EXTDIVMCLK       : "1",
    MCLKSource       : "DL_SYSCTL_MCLK_SOURCE_HSCLK",
};

let configClockProfile2 = {
    name             : "CONFIG_CLOCK_PROFILE_XTAL_250", /* 250MHz MCLK, SYSPLL referenced from 20MHz XTAL */
    useHFCLK         : true,
    HFCLKSource      : "XTAL",
    HFCLK_Freq_input : 20000000,
    SYSPLLSource     : "DL_SYSCTL_SYSPLL_REF_HFCLK",
    SYSPLL_Pdiv      : "DL_SYSCTL_SYSPLL_PDIV_1",
    SYSPLL_Qdiv      : 25,
    SYSPLL_CLK0Div   : "DL_SYSCTL_SYSPLL_RDIVCLK0_DIV2",
    SYSPLL_CLK1Div   : "DL_SYSCTL_SYSPLL_RDIVCLK1_DIV2",
    HSCLKSource      : "DL_SYSCTL_HSCLK_SOURCE_SYSPLL",
    EXTDIVMCLK       : "1",
    MCLKSource       : "DL_SYSCTL_MCLK_SOURCE_HSCLK",
};

let configClockProfile3 = {
    name             : "CONFIG_CLOCK_PROFILE_XTAL_SE_250", /* 250MHz MCLK, SYSPLL referenced from 25MHz Oscillator (XTAL_SE) */
    useHFCLK         : true,
    HFCLKSource      : "XTAL_SE",
    HFCLK_Freq_input : 25000000,
    SYSPLLSource     : "DL_SYSCTL_SYSPLL_REF_HFCLK",
    SYSPLL_Pdiv      : "DL_SYSCTL_SYSPLL_PDIV_1",
    SYSPLL_Qdiv      : 20,
    SYSPLL_CLK0Div   : "DL_SYSCTL_SYSPLL_RDIVCLK0_DIV2",
    SYSPLL_CLK1Div   : "DL_SYSCTL_SYSPLL_RDIVCLK1_DIV2",
    HSCLKSource      : "DL_SYSCTL_HSCLK_SOURCE_SYSPLL",
    EXTDIVMCLK       : "1",
    MCLKSource       : "DL_SYSCTL_MCLK_SOURCE_HSCLK",
};

let configClockProfile4 = {
    name             : "CONFIG_CLOCK_PROFILE_SYSOSC_200", /* 200MHz MCLK, SYSPLL referenced from SYSOSC */
    useHFCLK         : false,
    SYSPLLSource     : "DL_SYSCTL_SYSPLL_REF_SYSOSC",
    SYSPLL_Pdiv      : "DL_SYSCTL_SYSPLL_PDIV_8",
    SYSPLL_Qdiv      : 100,
    SYSPLL_CLK0Div   : "DL_SYSCTL_SYSPLL_RDIVCLK0_DIV2",
    SYSPLL_CLK1Div   : "DL_SYSCTL_SYSPLL_RDIVCLK1_DIV2",
    HSCLKSource      : "DL_SYSCTL_HSCLK_SOURCE_SYSPLL",
    EXTDIVMCLK       : "1",
    MCLKSource       : "DL_SYSCTL_MCLK_SOURCE_HSCLK",
};

let configClockProfile5 = {
    name             : "CONFIG_CLOCK_PROFILE_XTAL_200", /* 200MHz MCLK, SYSPLL referenced from 20MHz XTAL */
    useHFCLK         : true,
    HFCLKSource      : "XTAL",
    HFCLK_Freq_input : 20000000,
    SYSPLLSource     : "DL_SYSCTL_SYSPLL_REF_HFCLK",
    SYSPLL_Pdiv      : "DL_SYSCTL_SYSPLL_PDIV_1",
    SYSPLL_Qdiv      : 20,
    SYSPLL_CLK0Div   : "DL_SYSCTL_SYSPLL_RDIVCLK0_DIV2",
    SYSPLL_CLK1Div   : "DL_SYSCTL_SYSPLL_RDIVCLK1_DIV2",
    HSCLKSource      : "DL_SYSCTL_HSCLK_SOURCE_SYSPLL",
    EXTDIVMCLK       : "1",
    MCLKSource       : "DL_SYSCTL_MCLK_SOURCE_HSCLK",
};

let configClockProfile6 = {
    name             : "CONFIG_CLOCK_PROFILE_XTAL_SE_200", /* 200MHz MCLK, SYSPLL referenced from 25MHz Oscillator (XTAL_SE) */
    useHFCLK         : true,
    HFCLKSource      : "XTAL_SE",
    HFCLK_Freq_input : 25000000,
    SYSPLLSource     : "DL_SYSCTL_SYSPLL_REF_HFCLK",
    SYSPLL_Pdiv      : "DL_SYSCTL_SYSPLL_PDIV_1",
    SYSPLL_Qdiv      : 16,
    SYSPLL_CLK0Div   : "DL_SYSCTL_SYSPLL_RDIVCLK0_DIV2",
    SYSPLL_CLK1Div   : "DL_SYSCTL_SYSPLL_RDIVCLK1_DIV2",
    HSCLKSource      : "DL_SYSCTL_HSCLK_SOURCE_SYSPLL",
    EXTDIVMCLK       : "1",
    MCLKSource       : "DL_SYSCTL_MCLK_SOURCE_HSCLK",
};

const clockProfilesSYSCTL = [
    configClockProfile1,
    configClockProfile2,
    configClockProfile3,
    configClockProfile4,
    configClockProfile5,
    configClockProfile6,
];

const maxFrequencyCLKOUTDir = {
    "SD" : [ 16, 32 ],
    "SDW" : [16, 32], // same as SD simply with wake
    "SDL" : [16, 32], // same as SD simply with low leakage
    "HS_DRVLOW" : [ 16, 32 ], // LOW Drive, used later on in pinmux validation
    "HS" : [ 24, 40 ], // High drive enabled
    "HD" : [ 16, 20 ],
    "OD" : [ 1, 1 ]
};

/*
 *  ======== validate ========
 *  Validate this inst's configuration
 *
 *  param inst       - module instance to be validated
 *  param validation - object to hold detected validation issues
 */
function validate(inst, validation) {
    if(inst.SYSPLLSource == "DL_SYSCTL_SYSPLL_REF_HFCLK" && inst.useHFCLK == false)
    {
        validation.logError("HFCLK is disabled! Enable it under HFCLK Settings.", inst, 'SYSPLLSource');
    }
    if(inst.SYSPLL_InputCLKFreqRange == "DL_SYSCTL_SYSPLL_INPUT_FREQ_OUT_OF_RANGE")
    {
        validation.logError("PLL Input Frequency is out of range", inst, 'SYSPLL_InputCLK_Freq')
    }
    if(inst.useHFCLK)
    {
        if(inst.HFCLKSource == "XTAL")
        {
            let minFreq = 10000000
            let maxFreq = 20000000

            if((inst.HFCLK_Freq_input < minFreq) || (inst.HFCLK_Freq_input > maxFreq))
                validation.logWarning("Recommended range is " + minFreq + " - " + maxFreq, inst, "HFCLK_Freq_input")
        }

        validation.logInfo("Please ensure this selection matches the hardware setup", inst, "HFCLK_Freq_input")
    }
}

/*
 *  ======== onChangeSYSCTLClockProfile ========
 *  Called when the Quick Clock Profile is changed.
 *  Pre-configures the clock tree fields according to the selected profile.
 */
function onChangeSYSCTLClockProfile(inst, ui) {
    if (inst.clockProfile != "CUSTOM")
    {
        let selectedProfileArray = clockProfilesSYSCTL.filter(obj =>
                                        {return obj.name === inst.clockProfile});
        if (selectedProfileArray.length != 0)
        {
            const selectedProfile = Object.assign({}, selectedProfileArray[0]);
            delete selectedProfile.name;
            Object.assign(inst, selectedProfile);
        }
        updateSYSCTLClockProfileGUI(inst, ui);
    }
}

function onChangeSetCustomClockProfile(inst, ui) {
    inst.clockProfile = "CUSTOM";
}

/*
 *  ======== updateSYSCTLClockProfileGUI ========
 *  Refreshes the visibility of fields whose dependencies were changed by
 *  the quick clock profile selection.
 */
function updateSYSCTLClockProfileGUI(inst, ui) {
    ui.HSCLKSource.hidden     = !(inst.MCLKSource == "DL_SYSCTL_MCLK_SOURCE_HSCLK");
    ui.EXTDIVMCLK.hidden      = !((inst.MCLKSource == "DL_SYSCTL_MCLK_SOURCE_HSCLK") && (inst.HSCLKSource == "DL_SYSCTL_HSCLK_SOURCE_SYSPLL"));
    ui.HSCLK_Freq.hidden      = !(inst.MCLKSource == "DL_SYSCTL_MCLK_SOURCE_HSCLK");
    ui.XTALStartup.hidden           = inst.HFCLKSource != "XTAL";
    ui.XTALStartupCalculated.hidden = inst.HFCLKSource != "XTAL";
    ui.HFCLKMonitor.hidden          = inst.HFCLKSource != "XTAL";
    ui.SYSPLL_CLK0Div.hidden  = !inst.SYSPLL_CLK0En;
    ui.SYSPLL_CLK1Div.hidden  = !inst.SYSPLL_CLK1En;
}

function onChangeClockTree(inst, ui) {
    ui.clockProfile.hidden              = inst.clockTreeEn;
    ui.MCLKSource.hidden               = inst.clockTreeEn
    ui.MCLK_Freq.hidden                = inst.clockTreeEn
    ui.HSCLKSource.hidden              = inst.clockTreeEn || !(inst.MCLKSource == "DL_SYSCTL_MCLK_SOURCE_HSCLK");
    ui.EXTDIVMCLK.hidden               = inst.clockTreeEn || (!((inst.MCLKSource == "DL_SYSCTL_MCLK_SOURCE_HSCLK") && (inst.HSCLKSource =="DL_SYSCTL_HSCLK_SOURCE_SYSPLL")))
    ui.HSCLK_Freq.hidden               = inst.clockTreeEn || !(inst.MCLKSource == "DL_SYSCTL_MCLK_SOURCE_HSCLK");
    ui.SemiMCLKDiv.hidden              = inst.clockTreeEn
    ui.SemiMCLK_Freq.hidden            = inst.clockTreeEn
    ui.QtrMCLKDiv.hidden               = inst.clockTreeEn
    ui.QtrMCLK_Freq.hidden             = inst.clockTreeEn
    ui.useHFCLK.hidden                 = inst.clockTreeEn
    ui.HFCLKSource.hidden              = inst.clockTreeEn
    ui.XTALStartup.hidden              = inst.clockTreeEn || inst.HFCLKSource != "XTAL";
    ui.XTALStartupCalculated.hidden    = inst.clockTreeEn || inst.HFCLKSource != "XTAL";
    ui.HFCLKMonitor.hidden             = inst.clockTreeEn || inst.HFCLKSource != "XTAL";
    ui.HFCLK_Freq_input.hidden         = inst.clockTreeEn
    ui.CANCLKSource.hidden             = inst.clockTreeEn
    ui.CANCLK_Freq.hidden              = inst.clockTreeEn
    ui.enableEXCLK.hidden              = inst.clockTreeEn
    ui.clkOutPinDisplay.hidden         = inst.clockTreeEn || !inst.enableEXCLK
    ui.clkOutPinIO.hidden              = inst.clockTreeEn || !inst.enableEXCLK
    ui.EXCLKSource.hidden              = inst.clockTreeEn
    ui.EXCLKDivider.hidden             = inst.clockTreeEn
    ui.ClkOut_Freq_unit.hidden         = inst.clockTreeEn
    ui.ClkOutForceHighDrive.hidden     = inst.clockTreeEn
    ui.enableSYSOSCFCL.hidden          = inst.clockTreeEn
    ui.SYSOSC_Freq.hidden              = inst.clockTreeEn
    ui.LFOSC_Freq.hidden               = inst.clockTreeEn
    ui.SYSPLLSource.hidden             = inst.clockTreeEn
    ui.SYSPLLSource_Freq.hidden        = inst.clockTreeEn
    ui.SYSPLL_Pdiv.hidden              = inst.clockTreeEn
    ui.SYSPLL_InputCLK_Freq.hidden     = inst.clockTreeEn
    ui.SYSPLL_Qdiv.hidden              = inst.clockTreeEn
    ui.SYSPLL_VCOFreq.hidden           = inst.clockTreeEn
    ui.SYSPLL_CLK0En.hidden            = inst.clockTreeEn
    ui.SYSPLL_CLK0Div.hidden           = inst.clockTreeEn || !inst.SYSPLL_CLK0En
    ui.SYSPLL_Freq_CLK0.hidden         = inst.clockTreeEn
    ui.SYSPLL_CLK1En.hidden            = inst.clockTreeEn
    ui.SYSPLL_CLK1Div.hidden           = inst.clockTreeEn || !inst.SYSPLL_CLK1En
    ui.SYSPLL_Freq_CLK1.hidden         = inst.clockTreeEn
}

function getFlashConfig() {
    let flashConfig = [
        // DL_FLASHCTL_INTERRUPT_DONE
        {
            name: "enableIntDone",
            displayName: "Enable FlashCtl Interrupt",
            description: "Enable flash command execution is done interrupt",
            longDescription: "Enable flash command execution is done interrupt",
            default: false,
            hidden: false,
        },
        {
            name: "registerFlashInterrupt",
            displayName: "Register Interrupt In The Core",
            default: false
        }
    ]
    return flashConfig;
}

function getPowerSysIntConfig() {
    return [
        //DL_SYSCTL_enableInterrupt
        {
            name: "powerSysInterrupts",
            displayName: "Enable Interrupts",
            description: '',
            hidden: false,
            default: [],
            minSelections: 0,
            options: sysctl_options.DL_SYSCTL_INTERRUPT
        },
        {
            name: "registerSysctlInterrupt",
            displayName: "Register Interrupt In The Core",
            default: false
        }
    ]
}

function getNMIConfig() {
    let returnConfig = [
        //DL_SYSCTL_setWWDT0ErrorBehavior
        {
            name: "nmiWWDT0Behav",
            displayName: "WWDT0 Error Behavior",
            description: 'Configures whether a WWDT0 error will trigger a Reset or an NMI (non-maskable interrupt). By default, this error will trigger a BOOTRST.',
            hidden: false,
            default: "RESET",
            options: [{
                    name: "RESET"
                },
                {
                    name: "NMI"
                }
            ],
        },
        //DL_SYSCTL_setFlashDEDErrorBehavior
        {
            name: "nmiFlashDedBehav",
            displayName: "Flash DED Error Behavior",
            description: 'Configures whether a Flash DED error will trigger a SYSRST or an NMI (non-maskable interrupt). By default, this error will trigger a SYSRST.',
            hidden: false,
            default: "RESET",
            options: [{
                    name: "RESET"
                },
                {
                    name: "NMI"
                }
            ],
        },
    ]
    return returnConfig;
}

function getMCLKConfig() {
    return [
        {
            name: "MCLKSource",
            displayName: "MCLK Source",
            description: "Specifies the clock source",
            longDescription:`The frequency of the clock sources are defined in their respective configurables`,
            default: defaults["MCLKSource"],
            options: sysctl_options.DL_SYSCTL_MCLK_SOURCE,
            onChange: (inst, ui) => {
                onChangeSetCustomClockProfile(inst, ui);
                ui.HSCLKSource.hidden = !(inst.MCLKSource == "DL_SYSCTL_MCLK_SOURCE_HSCLK");
                ui.EXTDIVMCLK.hidden = !((inst.MCLKSource == "DL_SYSCTL_MCLK_SOURCE_HSCLK") && (inst.HSCLKSource =="DL_SYSCTL_HSCLK_SOURCE_SYSPLL"));
                ui.HSCLK_Freq.hidden = !(inst.MCLKSource == "DL_SYSCTL_MCLK_SOURCE_HSCLK");
            }
        },
        {
            name : "MCLK_Freq",
            displayName : "MCLK Frequency",
            default: 0,
            getValue: (inst) => {
                if(inst.clockTreeEn) {
                    return system.clockTree.MCLK_in.in * 1000000
                }
                else {
                    switch(inst.MCLKSource){
                        case "DL_SYSCTL_MCLK_SOURCE_HSCLK":
                            return inst.HSCLK_Freq;
                        case "DL_SYSCTL_MCLK_SOURCE_SYSOSC":
                            return inst.SYSOSC_Freq;
                        default:
                            return 0;
                    }
                }
            }
        },
        {
            name: "HSCLK_Config_Group",
            displayName: "HSCLK (High Speed Clock)",
            collapsed: false,
            config: [
                {
                    name        : "HSCLKSource",
                    displayName : "HSCLK Source",
                    description : "Specifies the clock source of the High Speed Clock",
                    default     : defaults["HSCLK"],
                    hidden      : defaults["MCLKSource"] != "DL_SYSCTL_MCLK_SOURCE_HSCLK",
                    options     : sysctl_options.DL_SYSCTL_HSCLK_SOURCE,
                    onChange    : (inst, ui) => {
                        onChangeSetCustomClockProfile(inst, ui);
                        ui.EXTDIVMCLK.hidden = !((inst.MCLKSource == "DL_SYSCTL_MCLK_SOURCE_HSCLK") && (inst.HSCLKSource =="DL_SYSCTL_HSCLK_SOURCE_SYSPLL"));
                    }
                },
                {
                    name            : "EXTDIVMCLK",
                    displayName     : "Main Clock Divider",
                    description     : "Clock divider if the HSCLK source is SYSPLL",
                    longDescription :`Clock divider if the HSCLK source is SYSPLL. When "1" is selected, PLL clock is not divided.`,
                    hidden          : defaults["MCLKSource"] != "DL_SYSCTL_MCLK_SOURCE_HSCLK" || defaults["HSCLK"] != "DL_SYSCTL_HSCLK_SOURCE_SYSPLL",
                    default         : defaults["EXTDIVMCLK"],
                    options         : [ { name: "1" }, { name: "2" }, { name: "4" }, { name: "6" }, { name: "8" }, { name: "10" },
                                        { name: "12" }, { name: "14" }, { name: "16" } ],
                    onChange        : onChangeSetCustomClockProfile,
                },
                {
                    name            : "HSCLK_Freq",
                    displayName     : "HSCLK Frequency",
                    default         : 0,
                    hidden          : defaults["MCLKSource"] != "DL_SYSCTL_MCLK_SOURCE_HSCLK",
                    getValue        : (inst) => {
                        if(inst.clockTreeEn) {
                            return system.clockTree.HSCLK.in * 1000000
                        }
                        else {
                            switch(inst.HSCLKSource){
                                case "DL_SYSCTL_HSCLK_SOURCE_HFCLK":
                                    return inst.HFCLK_Freq;
                                case "DL_SYSCTL_HSCLK_SOURCE_SYSPLL":
                                    return inst.SYSPLL_Freq_CLK0/ Number(inst.EXTDIVMCLK);
                                default:
                                    return 0;
                            }
                        }

                    }
                }
            ]
        }
    ]
}

function getSemiMCLKConfig() {
    return [
            {
                name: "SemiMCLKDiv",
                displayName : "Semi-MCLK Divider",
                default : "2",
                options : [
                    {name: "1"},
                    {name: "2"},
                ]
            },
            {
                name: "SemiMCLK_Freq",
                displayName : "Semi-MCLK Frequency",
                default: 0,
                getValue: (inst) => {
                    if (inst.clockTreeEn) {
                        return system.clockTree.MCLKDIV2.in * 1000000
                    }
                    else {
                        switch(inst.SemiMCLKDiv){
                            case "1":
                                return inst.MCLK_Freq;
                            case "2":
                                return inst.MCLK_Freq / 2;
                            default:
                                return 0;
                        }
                    }
                }
            }
        ]
}

function getQtrMCLKConfig()
{
    return [
            {
                name: "QtrMCLKDiv",
                displayName : "Quarter-MCLK Divider",
                default : "4",
                options : [
                    {name: "1"},
                    {name: "2"},
                    {name: "4"}
                ]
            },
            {
                name: "QtrMCLK_Freq",
                displayName : "Quarter-MCLK Frequency",
                default: 0,
                getValue: (inst) => {
                    if (inst.clockTreeEn) {
                        return system.clockTree.MCLKDIV4.in * 1000000
                    }
                    switch(inst.QtrMCLKDiv){
                        case "1":
                            return inst.MCLK_Freq;
                        case "2":
                            return inst.MCLK_Freq / 2;
                        case "4":
                            return inst.MCLK_Freq / 4;
                        default:
                            return 0;
                    }
                }
            }
        ]
}
function getHFCLKConfig() {
    return [
        {
            name        : "useHFCLK",
            displayName : "Enable HFCLK",
            hidden      : false,
            default     : false,
            onChange    : onChangeSetCustomClockProfile,
        },
        {
            name: "HFCLKSource",
            displayName: "HFCLK Source",
            default: defaults["HFCLK"],
            options: [
                {name: "XTAL", displayName: "External XTAL"},
                {name: "XTAL_SE", displayName: "External XTAL Single-ended mode"},
                {name: "HFCLK_IN", displayName: "HFCLK Digital In"}
            ],
            onChange: (inst,ui) => {
                onChangeSetCustomClockProfile(inst, ui);
                ui.XTALStartup.hidden           = inst.HFCLKSource != "XTAL";
                ui.XTALStartupCalculated.hidden = inst.HFCLKSource != "XTAL";
                ui.HFCLKMonitor.hidden          = inst.HFCLKSource != "XTAL";
            }
        },
        {
            name        : "XTALStartup",
            displayName : "XTAL Startup Time",
            description : 'Specify the XTAL startup time in 64us resolution.',
            hidden      : false,
            range       : [0,255],
            default     : 255
        },
        {
            name        : "XTALStartupCalculated",
            displayName : "Calculated XTAL Startup Time",
            description : 'Specifies the XTAL Startup time.',
            hidden      : false,
            default     : "0 s",
            getValue    : (inst) => {
                return (Common.getUnitPrefix(inst.XTALStartup * 0.000064)).str+"s";
            },
        },
        {
            name        : "HFCLKMonitor",
            displayName : "HFCLK Startup Monitor",
            description : 'Enable the HFCLK startup monitor',
            hidden      : false,
            default     : false
        },
        {
            name: "HFCLK_Freq_input",
            displayName: "External HF Clock Frequency (Hz)",
            default: 25000000,
            isInteger: true,
            range: [4000000,48000000],
            onChange: onChangeSetCustomClockProfile,
        },
        {
            name: "HFCLK_Freq",
            displayName: "External HF Clock Frequency (Hz)",
            default: 0,
            hidden : true,
            getValue: (inst) => {
                if (inst.clockTreeEn) {
                    return system.clockTree.External_Clock.in * 1000000
                }
                else{
                    return inst.HFCLK_Freq_input
                }
            }
        },
    ]
}

function getCANCLKConfig() {
    return [
        {
            name: "CANCLKSource",
            displayName: "CANCLK Source",
            description: "Specifies the clock source of the CAN Clock",
            default: defaults["CANCLK"],
            options: sysctl_options.DL_SYSCTL_CANCLK_SOURCE
        },
        {
            name: "CANCLK_Freq",
            displayName: "CANCLK Frequency",
            default: 0,
            getValue: (inst) => {
                if (inst.clockTreeEn) {
                    return system.clockTree.CANCLK.in * 1000000
                }
                else {
                    switch(inst.CANCLKSource){
                        case "DL_SYSCTL_CANCLK_SOURCE_HFCLK":
                            return inst.HFCLK_Freq;
                        case "DL_SYSCTL_CANCLK_SOURCE_SYSPLL":
                            return inst.SYSPLL_Freq_CLK0;
                        case "DL_SYSCTL_CANCLK_SOURCE_SYSPLL_DIV2":
                            return inst.SYSPLL_Freq_CLK0 / 2;
                        case "DL_SYSCTL_CANCLK_SOURCE_SYSPLL_DIV4":
                            return inst.SYSPLL_Freq_CLK0 / 4;
                        case "DL_SYSCTL_CANCLK_SOURCE_SYSPLL_DIV6":
                            return inst.SYSPLL_Freq_CLK0 / 6;
                        case "DL_SYSCTL_CANCLK_SOURCE_SYSPLL_DIV8":
                            return inst.SYSPLL_Freq_CLK0 / 8;
                        case "DL_SYSCTL_CANCLK_SOURCE_SYSPLL_DIV10":
                            return inst.SYSPLL_Freq_CLK0 / 10;
                        case "DL_SYSCTL_CANCLK_SOURCE_SYSPLL_DIV12":
                            return inst.SYSPLL_Freq_CLK0 / 12;
                        case "DL_SYSCTL_CANCLK_SOURCE_SYSPLL_DIV14":
                            return inst.SYSPLL_Freq_CLK0 / 14;
                        case "DL_SYSCTL_CANCLK_SOURCE_SYSPLL_DIV16":
                            return inst.SYSPLL_Freq_CLK0 / 16;
                        default:
                            return 0;
                    }
                }

            }
        }
    ]
}

function getExtClkOutConfig()
{
    return [
        // DL_SYSCTL_enableExternalClock()
        {
            name: "enableEXCLK",
            displayName: "Enable CLK_OUT",
            description: "",
            default: false,
            hidden: false,
            onChange: (inst,ui) => {
                ui.clkOutPinDisplay.hidden  = !inst.enableEXCLK;
                ui.clkOutPinIO.hidden       = !inst.enableEXCLK;
            }
        },
        {
            name: "clkOutPinDisplay",
            displayName: "CLK_OUT Pin",
            description: "",
            default: "N/A",
            hidden: true,
            getValue: (inst) => {
                try{
                    let value = inst.peripheral.clkOutPin.$solution.devicePinName;
                    if(value !== null){ return value};
                } catch(e){
                    return "N/A"
                }
                return "N/A"

            }
        },
        {
            name: "clkOutPinIO", //TODO: Update once this info is added in device.json
            displayName: "CLK_OUT Pin IO Structure",
            description: "",
            default: "N/A",
            hidden: true,
            options: [
                {name: "N/A", displayName: "N/A"},
                {name: "SD", displayName: "Standard"},
                {name: "SDL", displayName: "Standard"},
                {name: "SDW", displayName: "Standard with Wake"},
                {name: "HS", displayName: "High-Speed"},
                {name: "HD", displayName: "High-Drive"},
            ],
            getValue: (inst) => {
                try{
                    let value = (system.deviceData.gpio.pinInfo[inst.$ownedBy.peripheral[inst.passedResourceName].$solution.packagePinName].devicePin.pupdStateDuringHHV);
                    if(value !== null){ return value};
                } catch(e){
                    return "N/A"
                }
                return "N/A"
            }
        },
        // DL_SYSCTL_CLK_OUT_SOURCE_[...]
        {
            name: "EXCLKSource",
            displayName: "CLK_OUT Source",
            default: sysctl_options.DL_SYSCTL_CLK_OUT_SOURCE[0].name,
            options: sysctl_options.DL_SYSCTL_CLK_OUT_SOURCE,
        },
        //  DL_SYSCTL_CLK_OUT_DIVIDE_[...]
        {
            name: "EXCLKDivider",
            displayName: "CLK_OUT Divider",
            default: sysctl_options.DL_SYSCTL_CLK_OUT_DIVIDE[0].name,
            options: sysctl_options.DL_SYSCTL_CLK_OUT_DIVIDE,
        },
        {
            name: "ClkOut_Freq_unit",
            displayName: "CLK_OUT Frequency",
            default: "",
            getValue: (inst, ui) => {
                let source = inst.EXCLKSource.replace("DL_SYSCTL_CLK_OUT_SOURCE_","")
                let sourceFreq = inst[source + "_Freq"] ? inst[source + "_Freq"] : 0
                if(source == "ULPCLK") sourceFreq = inst.QtrMCLK_Freq
                if(source == "SYSPLLOUT1") sourceFreq = inst.SYSPLL_Freq_CLK1
                if(source == "LFCLK") sourceFreq = inst.LFOSC_Freq
                let div = (inst.EXCLKDivider.includes("DISABLE")) ? 1 : parseInt(inst.EXCLKDivider.replace("DL_SYSCTL_CLK_OUT_DIVIDE_",""));
                return Common.getUnitPrefix(sourceFreq / div).str + "Hz"
            }
        },
        {
            name: "ClkOutForceHighDrive",
            displayName: "Force High Drive",
            description: "Force the output pin for the CLK_OUT Pin to High Drive",
            longDescription: `
Forces the output pin to be of type HDIO or HSIO configured with High-Drive strength, useful when driving other devices.
High Drive is turned on automatically if the CLK_OUT frequency is above 32 MHz when VDD >= 2.7 or above 16 MHz otherwise.
            `,
            default: false
        },
        {
            name: "ClkOutHighDriveEn",
            default: false,
            hidden: true,
            getValue: (inst, ui) => {
                if(inst.enableEXCLK){
                    if(inst.ClkOutForceHighDrive){
                        return true;
                    } else {
                        // automatic enabling due to the frequency
                        let clkOutFreq = inst.ClkOut_Freq;
                        let index = (inst.VDD >= 2.7)?1:0;
                        if(clkOutFreq >  (maxFrequencyCLKOUTDir["SD"][index] * 1000000) &&
                           clkOutFreq <= (maxFrequencyCLKOUTDir["HS"][index] * 1000000)){
                            // in this condition, SD pins will already be filtered out
                            // so we can be certain the pin in use will be high-speed
                            return true;
                        }
                    }
                }
                return false
            }
        }
    ]
}

function getFccConfig()
{
    return  [
        {
            name        : "enableFCC",
            displayName : "Enable FCC",
            description : '',
            default     : false,
            onChange    : (inst,ui) => {
                ui.fccTrigLvl.hidden = !inst.enableFCC;
                ui.fccTrigSrc.hidden = !inst.enableFCC;
                ui.fccClkSrc.hidden = !inst.enableFCC;
                ui.fccPeriods.hidden = (!inst.enableFCC) || !(inst.fccTrigLvl == "RISE_RISE");
            }
        },
        // DL_SYSCTL_configFCC()
        // DL_SYSCTL_FCC_TRIG_TYPE_ -> if RISE selected, must set period
        {
            name        : "fccTrigLvl",
            displayName : "FCC Trigger Level",
            description : 'Determines if active high level trigger or rising-edge to rising-edge',
            hidden      : true,
            default     : "RISE_RISE",
            options     : [
                {name: "RISE_RISE", displayName: "Rising-edge to rising-edge pulse"},
                {name: "LEVEL", displayName: "Active-high pulse level"},
            ],
            onChange    : (inst,ui) => {
                ui.fccPeriods.hidden = !(inst.fccTrigLvl == "RISE_RISE");
            }
        },
        // DL_SYSCTL_setFCCPeriods()
        {
            name        : "fccPeriods",
            displayName : "FCC Periods",
            description : 'Set the number of rising-edge to rising-edge period for FCC',
            hidden      : true,
            default     : sysctl_options.DL_SYSCTL_FCC_TRIG_CNT[0].name,
            options     : sysctl_options.DL_SYSCTL_FCC_TRIG_CNT
        },
        // DL_SYSCTL_FCC_TRIG_SOURCE
        {
            name        : "fccTrigSrc",
            displayName : "FCC Trigger Source",
            description : 'Determines which clock source to trigger FCC from',
            hidden      : true,
            default     : sysctl_options.DL_SYSCTL_FCC_TRIG_SOURCE[0].name,
            options     : sysctl_options.DL_SYSCTL_FCC_TRIG_SOURCE
        },
        // DL_SYSCTL_FCC_CLOCK_SOURCE
        {
            name        : "fccClkSrc",
            displayName : "FCC Clock Source",
            description : 'Which clock source to capture and measure frequency of',
            hidden      : true,
            default     : sysctl_options.DL_SYSCTL_FCC_CLOCK_SOURCE[0].name,
            options     : sysctl_options.DL_SYSCTL_FCC_CLOCK_SOURCE
        },
    ]
}

function getSYSOSCConfig()
{
    return [
        // DL_SYSCTL_enableSYSOSCFCL [!]
        {
            name: "enableSYSOSCFCL",
            displayName: "Enable Frequency Correction Loop",
            description: "Used to increase SYSOSC accuracy.",
            longDescription:
`
The SYSOSC frequency accuracy can be improved through the use of the SYSOSC frequency correction
loop (FCL) feature.The FCL circuit utilizes either an internal resistor or external resistor,
to stabilize the SYSOSC frequency by providing a precise reference current for the SYSOSC.

By default, this configuration enables the internal resistor FCL mode for supported devices.
`,
            default: true,
            hidden: false,
        },
        {
            name: "SYSOSC_Freq",
            displayName: "SYSOSC Frequency",
            default: 32000000,
            readOnly: true,
        }
    ]
}

function getLFOSCConfig()
{
    return [
        {
            name: "LFOSC_Freq",
            displayName: "LFOSC Frequency",
            default: 32768,
            readOnly: true,
        }
    ]
}

function getSYSPLLConfig()
{
    return [
        // DL_SYSCTL_configSYSPLL
        {
            name: "SYSPLLSource",
            displayName: "SYSPLL Reference Clock (SYSPLLREF)",
            description : "The available reference clocks for the SYSPLL include SYSOSC and HFCLK.",
            longDescription : "The available reference clocks for the SYSPLL include SYSOSC and HFCLK.",
            default: defaults["SYSPLLSource"],
            options: sysctl_options.DL_SYSCTL_SYSPLL_REF,
            onChange: onChangeSetCustomClockProfile,
        },
        {
            name        : "SYSPLLSource_Freq",
            displayName : "SYSPLL Reference Clock Frequency",
            default     : 0,
            getValue    : (inst) => {
                switch (inst.SYSPLLSource){
                    case "DL_SYSCTL_SYSPLL_REF_SYSOSC":
                        return inst.SYSOSC_Freq;
                    case "DL_SYSCTL_SYSPLL_REF_HFCLK":
                        return inst.HFCLK_Freq;
                    default:
                        return 0;
                }
            }
        },
        {
            name: "SYSPLL_Pdiv",
            displayName: "SYSPLL Predivider (PDIV)",
            description: "Scales the selected input reference clock ahead of the feedback loop",
            longDescription:
`
The predivider PDIV scales the selected input reference clock ahead of the PLL feedback loop.\n
This scaled input reference clock fed into the PLL feedback loop is fLOOPIN, and is calculated as:\n
fLOOPIN = SYSPLLREF / PDIV \n

For example, if the input SYSPLL reference is 32MHz, and PDIV is set to Divide by 2, then fLOOPIN is 16MHz:
fLOOPIN = fSYSPLLREF / PDIV \n
fLOOPIN = 32MHz / 2 \n
fLOOPIN = 16MHz \n
`,
            default: defaults["PDIV"],
            options: sysctl_options.DL_SYSCTL_SYSPLL_PDIV,
            onChange: onChangeSetCustomClockProfile,
        },
        {
            name: "SYSPLL_InputCLK_Freq",
            displayName: "SYSPLL Input Freq (fLOOPIN)",
            default: 0,
            getValue: (inst) => {
                let pdiv = Number(inst.SYSPLL_Pdiv.replace("DL_SYSCTL_SYSPLL_PDIV_", ""));
                return inst.SYSPLLSource_Freq/pdiv;
            }
        },
        {
            name: "SYSPLL_InputCLKFreqRange",
            displayName: "SYSPLL Input Clock Frequency Range",
            default: "DL_SYSCTL_SYSPLL_INPUT_FREQ_32_48_MHZ",
            hidden: true,
            options: [
                {name: "DL_SYSCTL_SYSPLL_INPUT_FREQ_4_8_MHZ", displayName: "4 MHz to 8 MHz"},
                {name: "DL_SYSCTL_SYSPLL_INPUT_FREQ_8_16_MHZ", displayName: "8 MHz to 16 MHz"},
                {name: "DL_SYSCTL_SYSPLL_INPUT_FREQ_16_32_MHZ", displayName: "16 MHz to 32 MHz"},
                {name: "DL_SYSCTL_SYSPLL_INPUT_FREQ_32_48_MHZ", displayName: "32 MHz to 48 MHz"},
                /* special case for when out of range */
                {name: "DL_SYSCTL_SYSPLL_INPUT_FREQ_OUT_OF_RANGE", displayName: "OUT OF RANGE"}
            ],
            getValue: (inst) => {
                let floopin = inst.SYSPLL_InputCLK_Freq;
                if(inst.clockTreeEn)
                {
                    floopin = system.clockTree.INTCLK.in * 1000000
                }
                if (floopin > 48000000)
                {
                    return "DL_SYSCTL_SYSPLL_INPUT_FREQ_OUT_OF_RANGE";
                }
                else if (floopin >= 32000000)
                {
                    return "DL_SYSCTL_SYSPLL_INPUT_FREQ_32_48_MHZ";
                }
                else if (floopin >= 16000000)
                {
                    return "DL_SYSCTL_SYSPLL_INPUT_FREQ_16_32_MHZ";
                }
                else if (floopin >= 8000000)
                {
                    return "DL_SYSCTL_SYSPLL_INPUT_FREQ_8_16_MHZ";
                }
                else if (floopin >= 4000000)
                {
                    return "DL_SYSCTL_SYSPLL_INPUT_FREQ_4_8_MHZ";
                }
                else
                {
                    return "DL_SYSCTL_SYSPLL_INPUT_FREQ_OUT_OF_RANGE";
                }
            }
        },
        // DL_SYSCTL_configSYSPLL
        {
            name: "SYSPLL_Qdiv",
            displayName: "SYSPLL Feedback Divider (QDIV)",
            description: "Multiplied with the divided input reference clock",
            longDescription:
`
The PLL feedback loop sets the VCO output, fVCO, equal to the divided input reference clock fLOOPIN multiplied by
the QDIV feedback divider. The QDIV divider is an integer divider with a valid range of /2 to /127.

The output frequency of the VCO, fVCO is calculated as:\n

fVCO = fSYSPLLREF / PDIV * QDIV\n

For example, if fSYSPLL is 32MHz, PDIV is set to /2, and QDIV is set to 10, then fVCO is calculated to be 160MHz.\n
fVCO = fSYSPLLREF / PDIV * QDIV\n
fVCO = 32MHz / 2 * 10 \n
fVCO = 160MHz \n
`,
            isInteger: true,
            default: defaults["QDIV"],
            range: [2, 127],
            onChange: onChangeSetCustomClockProfile,
        },
        {
            name: "SYSPLL_VCOFreq",
            displayName: "Calculated PLL VCO Freq (Hz)",
            description: "VCO output frequency that is set by the SYSPLL feedback loop",
            default: 0,
            getValue: (inst) => {
                return inst.SYSPLL_InputCLK_Freq * inst.SYSPLL_Qdiv;
            }
        },
        // DL_SYSCTL_configSYSPLL
        {
            name: "SYSPLL_CLK0En",
            displayName: "Enable SYSPLLCLK0",
            description: "Enables SYSPLL output clock SYSPLLCLK0",
            longDescription:
`
The VCO output sources two separate SYSPLL outputs (SYSPLLCLK0, SYSPLLCLK1).
Each output has its own divider unit to enable generation of up to 2 different output frequencies for use by
different modules in the device.
`,
            default: true,
            onChange: (inst, ui) => {
                onChangeSetCustomClockProfile(inst, ui);
                ui.SYSPLL_CLK0Div.hidden = !inst.SYSPLL_CLK0En;
            }
        },
        // DL_SYSCTL_configSYSPLL
        {
            name: "SYSPLL_CLK0Div",
            displayName: "SYSPLLCLK0 Divider",
            description: "Scales the output frequency of SYSPLLCLK0",
            longDescription:
`
For SYSPLLCLK1 and SYSPLLCLK0, the output dividers can be set from /2 to /32 in steps of 2.
The SYSPLL output clock frequencies are thus set by the combination of fVCO and the respective dividers.\n
`,
            default: defaults["RDIVCLK0"],
            options: sysctl_options.DL_SYSCTL_SYSPLL_RDIVCLK0,
            onChange: onChangeSetCustomClockProfile,
        },
        {
            name: "SYSPLL_Freq_CLK0",
            displayName: "SYSPLLCLK0 Output Freq (Hz)",
            description: "Clock frequency that is output by the SYSPLLCLK0",
            default: 0,
            getValue: (inst) => {
                let outputFreq = 0;
                let div = Number(inst.SYSPLL_CLK0Div.replace("DL_SYSCTL_SYSPLL_RDIVCLK0_DIV",""));

                if (inst.SYSPLL_CLK0En == true)
                {
                    outputFreq = inst.SYSPLL_VCOFreq / div;
                }

                return outputFreq;
            }
        },
        // DL_SYSCTL_configSYSPLL
        {
            name: "SYSPLL_CLK1En",
            displayName: "Enable SYSPLLCLK1",
            description: "Enables SYSPLL output clock SYSPLLCLK1",
            longDescription:
`
The VCO output sources two separate SYSPLL outputs (SYSPLLCLK0, SYSPLLCLK1).
Each output has its own divider unit to enable generation of up to 2 different output frequencies for use by
different modules in the device.
`,
            default: true,
            onChange: (inst, ui) => {
                onChangeSetCustomClockProfile(inst, ui);
                ui.SYSPLL_CLK1Div.hidden = !inst.SYSPLL_CLK1En;
            }
        },
        // DL_SYSCTL_configSYSPLL
        {
            name: "SYSPLL_CLK1Div",
            displayName: "SYSPLLCLK1 Divider",
            description: "Scales the output frequency of SYSPLLCLK1",
            longDescription:
`
For SYSPLLCLK1 and SYSPLLCLK0, the output dividers can be set from /2 to /32 in steps of 2.
The SYSPLL output clock frequencies are thus set by the combination of fVCO and the respective dividers.\n
`,
            default: defaults["RDIVCLK1"],
            options: sysctl_options.DL_SYSCTL_SYSPLL_RDIVCLK1,
            onChange: onChangeSetCustomClockProfile,
        },
        {
            name: "SYSPLL_Freq_CLK1",
            displayName: "SYSPLLCLK1 Output Freq (Hz)",
            description: "Clock frequency that is output by the SYSPLLCLK1",
            default: 0,
            getValue: (inst) => {
                let outputFreq = 0;
                let div = Number(inst.SYSPLL_CLK1Div.replace("DL_SYSCTL_SYSPLL_RDIVCLK1_DIV",""));

                if (inst.SYSPLL_CLK1En == true)
                {
                    outputFreq = inst.SYSPLL_VCOFreq / div;
                }

                return outputFreq;
            }
        },
    ]
}

function getClkOutFreqConfig(){
    return [
        {
            name: "CPUCLK_Freq_unit",
            displayName : "CPUCLK",
            default: "",
            getValue: (inst)=>{return (Common.getUnitPrefix(inst.MCLK_Freq)).str+"Hz"}
        },
        {
            name: "MCLK_Freq_unit",
            displayName : "MCLK",
            default: "",
            getValue: (inst)=>{return (Common.getUnitPrefix(inst.MCLK_Freq)).str+"Hz"}
        },
        {
            name: "SemiMCLK_Freq_unit",
            displayName : "Semi-MCLK",
            default: "",
            getValue: (inst)=>{return (Common.getUnitPrefix(inst.SemiMCLK_Freq)).str+"Hz"}
        },
        {
            name: "QtrMCLK_Freq_unit",
            displayName : "Quarter-MCLK",
            default: "",
            getValue: (inst)=>{return (Common.getUnitPrefix(inst.QtrMCLK_Freq)).str+"Hz"}
        },
        {
            name: "CANCLK_Freq_unit",
            displayName : "CANCLK",
            default: "",
            getValue: (inst)=>{return (Common.getUnitPrefix(inst.CANCLK_Freq)).str+"Hz"}
        },
        {
            name: "SYSOSC_Freq_unit",
            displayName : "SYSOSC",
            default: "",
            getValue: (inst)=>{return (Common.getUnitPrefix(inst.SYSOSC_Freq)).str+"Hz"}
        },
        {
            name: "LFOSC_Freq_unit",
            displayName : "LFOSC",
            default: "",
            getValue: (inst)=>{return (Common.getUnitPrefix(inst.LFOSC_Freq)).str+"Hz"}
        },
        {
            name: "HFCLK_Freq_unit",
            displayName : "HFCLK",
            default: "",
            getValue: (inst)=>{return (Common.getUnitPrefix(inst.HFCLK_Freq)).str+"Hz"}
        },
    ]
}

function moduleInstances(inst)
{
    let components = []
    if(inst.registerSysctlInterrupt) {
        components.push(
            {
                moduleName  : "drivers/interrupt",
                name        : "sysctlInt",
                displayName : "PMCU Interrupt",
                collapsed   : false,
                group       : "GROUP_PWR_SYS_Interrupts",
                args        : {
                    $name     : "PMCU_INT",
                },
                requiredArgs : {
                    intSource : "PMCU_INT"
                }
            }
        )
    }
    if(inst.registerFlashInterrupt) {
        components.push(
            {
                moduleName  : "drivers/interrupt",
                name        : "flashInt",
                displayName : "Flash Interrupt",
                collapsed   : false,
                group       : "GROUP_FLASH_CONFIG",
                args        : {
                    $name     : "Flash_INT",
                },
                requiredArgs : {
                    intSource : "Flash_INT"
                }
            }
        )
    }
    return components
}

let config = [
    {
        name: "GRAPHICAL_CLOCK_TREE",
        displayName: "Graphical Clock Configuration",
        description: "",
        longDescription: "",
        collapsed: false,
        config: [
            {
                name: "clockTreeEn",
                displayName: "Use Clock Tree",
                description: "Use the graphical Clock Tree to configure clocking",
                longDescription: `
Clock Tree is a feature supported by SysConfig that allows a graphical configuration of all clocks present in the system.
The Clock Tree window can be accessed by clicking on the following signal icon in the top left:

![Clock Tree Icon](.meta/drivers/sysctl/v0/images/clock_tree.png "Clock Tree Icon")

This view allows the user to configure clocks graphically and easily see signal flows and
connections rather than using menus. Code generation is supported and validation of clock configurations is also checked.

To get started:
* Enable Clock Tree using this button
* Click the signal icon on the top left of the sysconfig window
* Begin to click blocks of interest in order to manipulate the clock values
                `,
                default: false,
                onChange: onChangeClockTree
            },
        ]
    },
    {
        name: "GROUP_PWR_SYS",
        displayName: "Power & Systems Configuration",
        description: "",
        longDescription: "",
        collapsed: false,
        config: [
        // DL_SYSCTL_setPowerPolicy[...]
        {
            name: "runPowerPolicy",
            displayName: "Run Power Policy",
            description: `Set power policy during runtime (CPU up). Defined by clock configuration`,
            longDescription: `
The run power policy of the device is set by the clocks that are enabled and how they are configured.
This configurable cannot be set but rather is a product of the clock configuration.
There is no ULPCLK in RUN mode.

* **RUN**: MCLK and CPUCLK can run from a fast clock source (SYSOSC, HFCLK or SYSPLL)

                `,
            default: "RUN",
            options: [{
                    name: "RUN"
                },
                // { name: "RUN1" },
                // { name: "RUN2" },
            ],
            getValue: (inst) => {
                let policy = "RUN";
                // if (inst.clockTreeEn) {
                //     let mod = system.modules["/ti/clockTree/mux.js"];
                //     let mclkSrcInst = _.find(mod.$instances, ['$name', 'SYSCTLMUX']);
                //     mod = system.modules["/ti/clockTree/oscillator.js"];
                //     let sysoscInst = _.find(mod.$instances, ['$name', 'SYSOSC']);
                //     if (_.isUndefined(mclkSrcInst) || _.isUndefined(sysoscInst)) {
                //         throw "runPowerPolicy cannot find appropriate modules";
                //     }
                // }
                return policy;
            }

        },
        {
            name: "powerPolicy",
            displayName: "Low Power Policy",
            description: `Set the low power state of the device when _WFI() called`,
            longDescription: `
The low power state of the device is entered when _WFI() is called from the main function.
In each of these, the CPU will turn off but some subset of peripherals can remain active.
The severity of the power state goes:
* **SLEEP**: Same as corresponding run mode but CPU disabled
* **STOP**: SLEEP plus PD1 peripherals are disabled and in retention max PD0 frequency is 4MHz
* **STANDBY**: STOP plus max PD0 frequency (now LFCLK frequency) and SYSOSC always disabled.
Additionally, higher numbers save more power by disabling more features`,
            default: "SLEEP",
            options: [{
                    name: "SLEEP"
                },
                {
                    name: "STOP"
                },
                {
                    name: "STANDBY0"
                },
                {
                    name: "STANDBY1"
                },
                {
                    name: "SHUTDOWN"
                },
            ]
        },
        // DL_SYSCTL_enableSleepOnExit
        {
            name: "enableSleepOnExit",
            displayName: "Enable Sleep On Exit",
            description: '',
            longDescription: `Enables sleep on exit when the CPU moves from handler mode to thread mode.
                By enabling, allows an interrupt driven application to avoid returning to an empty main application.
                `,
            hidden: false,
            default: false
        },
        // DL_SYSCTL_enableEventOnPend
        {
            name: "enableEventOnPending",
            displayName: "Enable Event On Pending",
            description: 'Enable send event on pending bit',
            longDescription: `When enabled, any enabled event and all interrupts (including disabled
                interrupts) can wakeup the processor.
                `,
            hidden: false,
            default: false
        },
        // DL_SYSCTL_disableNRSTPin
        {
            name: "disableNRSTPin",
            displayName: "Disable NRST Pin",
            description: 'Disable the functionality of the NRST pin',
            longDescription: `When disabled, the NRST pin becomes free to use as a GPIO. This
                can be advantageous for lower pin count devices.
                **NOTE:** Once disabled, it can only be re-enabled by a POR.
                `,
            hidden: false,
            default: false
        },
        // This does not invoke any functions. But will block the JTAG pins
        {
            name: "disableDebugPins",
            displayName: "Disable Debug Pins",
            longDescription: `By default all Debug pins are blocked in the PinMux section,
            hence cannot be used by any other peripheral. Checking this option will unblock the Debug pins.`,
            default: false
        },
        // DL_SYSCTL_setVREF
        {
            name: "VREFSource",
            displayName: "Analog Voltage Reference (VREF)",
            description: 'Set the analog voltage reference selection to external / internal',
            longDescription:
`
External VREF, full-scale (2.5V/3.3V range, no ADC scaling). Apply 2.5V or 3.3V to VREFHI; whatever voltage applied will be used as reference.

External VREF, half-scale (3.3V range, ADC scales 2x). Apply 1.65V to VREFHI.

Internal VREF, 3.3V range (1.65V generated, ADC scales 2x). Internal reference voltage of 1.65V gets generated.

Internal VREF, 2.5V range (2.5V generated, no ADC scaling). Internal reference voltage of 2.5V gets generated.
`,
            default: sysctl_options.DL_SYSCTL_VREF_MODE[0].name,
            options: sysctl_options.DL_SYSCTL_VREF_MODE
        },
        // DL_SYSCTL_enableTempSensor
        {
            name: "enableTempSensor",
            displayName: "Enable Temperature Sensor",
            description: 'Enable the internal Temperature Sensor connected to the ADC',
            default: false
        },
        {
            name: "GROUP_FLASH_CONFIG",
            displayName: "Flash Controller (FlashCtl) Configuration",
            description: "",
            longDescription: "",
            collapsed: false,
            config: getFlashConfig(),
        },
        {
            name: "GROUP_PWR_SYS_Interrupts",
            displayName: "Power & Systems Interrupts",
            description: "",
            longDescription: "",
            collapsed: false,
            config: getPowerSysIntConfig()
        },
        {
            name: "GROUP_NMI_Interrupts",
            displayName: "Non-Maskable Interrupt (NMI) Configuration",
            description: "",
            longDescription: `
The SYSCTL module supports generation of a non-maskable interrupt (NMI) to the CPU for some system error conditions.
The default behavior for some system error conditions can be configured.
`,
            collapsed: false,
            config: getNMIConfig(),
        }
        ]
    },
    {
        name: "GROUP_CLK",
        displayName: "Clock Configuration",
        description: "",
        longDescription: "", //TODO : getClockTreeDesc(),
        collapsed: false,
        config: [
            // TODO: Add this incase this is not part of setClock function
            // {
            //     name: "validateClkStatus",
            //     displayName: "Enable Check for Clock Stabilization",
            //     description: "Waits for clocks to return correct status",
            //     longDescription: "Check For Clock Stabilization from an external source, must be on for external crystal",
            //     default: false,
            //     readOnly: false
            // },
            {
                name: "GROUP_CLK_PROFILE",
                displayName: "Quick Profiles",
                description: "",
                longDescription: "",
                collapsed: false,
                config: [
                    {
                        name        : "clockProfile",
                        displayName : "Clock Profiles",
                        description : 'Pre-defined profiles for typical clock configurations',
                        longDescription: `
The Quick Clock Profile Options are:
* **250MHz MCLK using SYSOSC**:
    * SYSPLL referenced from SYSOSC (32MHz)
    * SYSPLL PDIV /8, QDIV x125, SYSPLLCLK0/SYSPLLCLK1 divided by 2 (fVCO = 500MHz)
    * HSCLK sourced from SYSPLL, MCLK sourced from HSCLK
    * Resulting MCLK = 250MHz
* **250MHz MCLK using 20Mhz XTAL**:
    * HFCLK enabled, sourced from an external XTAL (default 20MHz)
    * SYSPLL referenced from HFCLK
    * SYSPLL PDIV /1, QDIV x25, SYSPLLCLK0/SYSPLLCLK1 divided by 2 (fVCO = 500MHz)
    * HSCLK sourced from SYSPLL, MCLK sourced from HSCLK
    * Resulting MCLK = 250MHz
* **250MHz MCLK using 25Mhz Oscillator (XTAL Single-ended mode)**:
    * HFCLK enabled, sourced from an external single-ended oscillator (default 25MHz)
    * SYSPLL referenced from HFCLK
    * SYSPLL PDIV /1, QDIV x20, SYSPLLCLK0/SYSPLLCLK1 divided by 2 (fVCO = 500MHz)
    * HSCLK sourced from SYSPLL, MCLK sourced from HSCLK
    * Resulting MCLK = 250MHz
* **200MHz MCLK using SYSOSC**:
    * SYSPLL referenced from SYSOSC (32MHz)
    * SYSPLL PDIV /8, QDIV x100, SYSPLLCLK0/SYSPLLCLK1 divided by 2 (fVCO = 400MHz)
    * HSCLK sourced from SYSPLL, MCLK sourced from HSCLK
    * Resulting MCLK = 200MHz
* **200MHz MCLK using 20Mhz XTAL**:
    * HFCLK enabled, sourced from an external XTAL (default 20MHz)
    * SYSPLL referenced from HFCLK
    * SYSPLL PDIV /1, QDIV x20, SYSPLLCLK0/SYSPLLCLK1 divided by 2 (fVCO = 400MHz)
    * HSCLK sourced from SYSPLL, MCLK sourced from HSCLK
    * Resulting MCLK = 200MHz
* **200MHz MCLK using 25Mhz Oscillator (XTAL Single-ended mode)**:
    * HFCLK enabled, sourced from an external single-ended oscillator (default 25MHz)
    * SYSPLL referenced from HFCLK
    * SYSPLL PDIV /1, QDIV x16, SYSPLLCLK0/SYSPLLCLK1 divided by 2 (fVCO = 400MHz)
    * HSCLK sourced from SYSPLL, MCLK sourced from HSCLK
    * Resulting MCLK = 200MHz
* **Custom**:
    * Allows custom configuration.`,
                        hidden      : false,
                        default     : "CUSTOM",
                        options     : [
                            {name: "CONFIG_CLOCK_PROFILE_SYSOSC_250", displayName: "250MHz MCLK using SYSOSC"},
                            {name: "CONFIG_CLOCK_PROFILE_XTAL_250", displayName: "250MHz MCLK using 20Mhz XTAL"},
                            {name: "CONFIG_CLOCK_PROFILE_XTAL_SE_250", displayName: "250MHz MCLK using 25Mhz Oscillator (XTAL_SE)"},
                            {name: "CONFIG_CLOCK_PROFILE_SYSOSC_200", displayName: "200MHz MCLK using SYSOSC"},
                            {name: "CONFIG_CLOCK_PROFILE_XTAL_200", displayName: "200MHz MCLK using 20Mhz XTAL"},
                            {name: "CONFIG_CLOCK_PROFILE_XTAL_SE_200", displayName: "200MHz MCLK using 25Mhz Oscillator (XTAL_SE)"},
                            {name: "CUSTOM", displayName: "Custom"},
                        ],
                        onChange    : onChangeSYSCTLClockProfile,
                    },
                ],
            },
            {
                name: "OSC_NAME",
                displayName: "Oscillators",
                description: "",
                longDescription: "",
                collapsed: true,
                config: [
                    {
                        name: "SYSOSC_Config_Group",
                        displayName: "SYSOSC (Internal System Oscillator)",
                        collapsed: true,
                        config: getSYSOSCConfig(),
                    },
                    {
                        name: "LFOSC_Config_Group",
                        displayName: "LFOSC (Internal Low-Frequency Oscillator)",
                        collapsed: true,
                        config: getLFOSCConfig(),
                    },
                    {
                        name: "HFCLK_Config_Group",
                        displayName: "HFCLK (High-Frequency External Clock)",
                        collapsed: true,
                        config: getHFCLKConfig(),
                    },
                    {
                        name: "SYSPLL_Config_Group",
                        displayName: "SYSPLL (System Phase-Locked Loop)",
                        longDescription:
`
The system phase locked loop (SYSPLL) takes an input reference clock SYSPLLREF and scales the input
frequency to produce user-specified high frequency clocks (SYSPLLCLK0, SYSPLLCLK1)
for use by the device. Specifically, the SYSPLL clock outputs can be used as sources to MCLK and CANCLK.
![SYSPLL Diagram](.meta/drivers/sysctl/v0/images/pllDiagram.png "SYSPLL Diagram")
`,
                        collapsed: true,
                        config: getSYSPLLConfig(),
                    },
                ]
            },
            {
                name: "MCLK_Config_Group",
                displayName: "MCLK (Main Clock)",
                collapsed: true,
                config: getMCLKConfig()
            },
            {
                name: "SemiMCLK_Config_Group",
                displayName: "Semi-MCLK",
                collapsed: true,
                config: getSemiMCLKConfig()
            },
            {
                name: "QtrMCLK_Config_Group",
                displayName: "Quarter-MCLK",
                collapsed: true,
                config: getQtrMCLKConfig()
            },
            {
                name: "CANCLK_Config_Group",
                displayName: "CANCLK (CAN Clock)",
                description: "",
                longDescription: "",
                collapsed: true,
                config: getCANCLKConfig(),
            },
            {
                name: "EXCLK_Config_Group",
                displayName: "Clock Output (CLK_OUT)",
                collapsed: true,
                config: getExtClkOutConfig()
            },
            {
                name: "GROUP_FCC_CONFIG",
                displayName: "FCC Configuration",
                description: "",
                longDescription: `
Configure the Frequency Clock Counter (FCC).
FCC enables flexible in-system testing and calibration of a variety of oscillators
and clocks on the device. The FCC counts the number of clock periods seen on the
selected clock source within a known fixed trigger period (derived from a secondary
reference source) to provide an estimation of the frequency of the source clock.
                `,
                collapsed: true,
                config: getFccConfig()
            },
            {
                name: "Clock_Output_Group",
                displayName: "Clock Output Frequencies",
                collapsed: true,
                config: getClkOutFreqConfig(),
            },
        ]
    },
];

/*  ======== pinmuxRequirements ========
 *  Returns peripheral pin requirements of the specified instance
 *
 *  param inst    - a fully configured sysctl instance
 *
 *  returns req[] - an array of pin requirements needed by inst
 */
function pinmuxRequirements(inst)
{
    /* Regular Pinmux Requirements for SysCtl */
    let resources = [];
    if(inst.useHFCLK && inst.HFCLKSource === "XTAL"){
        resources.push({
            name            : "x1Pin",
            displayName     : "X1",
            interfaceNames  : ["SYSCTL_X1"],
        },
        {
            name            : "x2Pin",
            displayName     : "X2",
            interfaceNames  : ["SYSCTL_X2"],
        });
    }
    else if(inst.useHFCLK && inst.HFCLKSource === "XTAL_SE"){
        resources.push({
            name            : "x1Pin",
            displayName     : "X1",
            interfaceNames  : ["SYSCTL_X1"],
        });
    }
    else if(inst.useHFCLK && inst.HFCLKSource === "HFCLK_IN"){
        resources.push({
            name            : "hfclkInPin",
            displayName     : "HFCLK In",
            interfaceNames  : ["SYSCTL_HFCLKIN"],
        });
    }
    if(inst.fccTrigSrc == "FCC_IN" && inst.enableFCC){
        resources.push({
            name            : "fccInPin",
            displayName     : "FCC IN",
            interfaceNames  : ["SYSCTL_FCC-IN"],
        });
    }
    if(inst.enableEXCLK){
        resources.push({
            name            : "clkOutPin",
            displayName     : "CLK OUT",
            interfaceNames  : ["SYSCTL_XCLKOUT"],
        });
    }

    let sysctl = {
        name          : "peripheral",
        displayName   : "SYSCTL Peripheral",
        interfaceName : "SYSCTL",
        canShareWith  : "CLOCK_TREE",
        resources     : resources,
    };

    let debug = {
        name          : "debugPeripheral",
        displayName   : "DEBUG Peripheral",
        interfaceName : "DEBUG",
    }

    if(inst.clockTreeEn){
        return inst.disableDebugPins ? [] : [debug];
    } else {
        return inst.disableDebugPins ? [sysctl] : [sysctl, debug]
    }
}


/*
 *  ======== base ========
 *  Define the base SYSCTL properties and methods
 */
let base = {
    displayName: "SYSCTL",
    description: "System Control Module. Controls Power and Clocking",
    defaultInstanceName: "APP_SYSCTL",
    longDescription: `
The **SYSCTL (System Control) module** allows you to configure power and clocking
for your specific application.

Under *Power & Systems Configuration* users can:
- Specify what power policy the device will use
- Enable/Disable:
    - Sleep on exit
    - processor wakeup on pending events
    - NRST pin functionality
- Enable and configure frequency clock counter (FCC)
- Enable FlashCtl and power/system interrupts

Under *Clock Configuration* users can:
- Configure clocks:
    - Main Clock (MCLK)
    - Semi and Quarter MCLK (ULPCLK)
    - High Frequency Clock (HFCLK)
- Configure oscillators
    - Internal Oscillators (SYSOSC, SYSPLL)
    - External Oscillators
- View all clock output frequencies

Check the datasheet of your selected device for more detailed information.
    `,
    initPriority: -1,
    uiAdd: "staticOnly",

    moduleStatic: {
        config,
        modules: Common.autoForceModules(["config"]),
        validate,
        moduleInstances,
        pinmuxRequirements

    },

    /* override device-specific templates */
    templates: {
        configc: "/drivers/sysctl/"+soc.getDriverVer("sysctl")+"/dl_sysctl_config.c.xdt",
        configh: "/drivers/sysctl/"+soc.getDriverVer("sysctl")+"/dl_sysctl_config.h.xdt",
        Call: true,
        Reset: false,
        Power: false,
        Pinmux: true,
        Function: true
    },

};

exports = base;
