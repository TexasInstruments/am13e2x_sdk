/*
 * Copyright (c) 2025 Texas Instruments Incorporated - http://www.ti.com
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
 *  ======== I2C.js ========
 */

"use strict";

let common = system.getScript("/common");
let soc = system.getScript(`/soc/${common.getSocName()}/drivers`);
let i2cControllerConfigOptions = system.getScript("/driverlib/device_driverlib_peripherals/"+common.getSocName()+"/dl_unicommi2cc.js");
let i2cTargetConfigOptions = system.getScript("/driverlib/device_driverlib_peripherals/"+common.getSocName()+"/dl_unicommi2ct.js");

let RXFIFOTRIG_options = [
    {name: "3_4_FULL", displayName: "RX FIFO >= 3/4 full"},
    {name: "1_2_FULL", displayName: "RX FIFO >= 1/2 full"},
    {name: "1_4_FULL", displayName: "RX FIFO >= 1/4 full"},
    {name: "ONE_ENTRY", displayName: "RX FIFO contains >= 1 entry"},
    {name: "FULL", displayName: "RX FIFO is full"},
    {name: "ALMOST_EMPTY", displayName: "RX FIFO is almost empty"},
    {name: "ALMOST_FULL", displayName: "RX FIFO is almost full"},
];
let TXFIFOTRIG_options = [
    {name: "3_4_EMPTY", displayName: "TX FIFO <= 3/4 empty"},
    {name: "1_2_EMPTY", displayName: "TX FIFO <= 1/2 empty"},
    {name: "1_4_EMPTY", displayName: "TX FIFO <= 1/4 empty"},
    {name: "ONE_ENTRY", displayName: "TX FIFO is not full"},
    {name: "EMPTY",   displayName: "TX FIFO is empty"},
    {name: "ALMOST_EMPTY", displayName: "TX FIFO is almost empty"},
    {name: "ALMOST_FULL", displayName: "TX FIFO is almost full"},
];

const DMAOptions = [
    { name: "None", displayName: "None", description: "No DMA trigger selected" },
    { name: "CONTROLLER_RXFIFO_TRIGGER", displayName: "Controller RX FIFO Trigger",
        description: "Controller receive FIFO trigger. Trigger when RX FIFO contains >= defined bytes" },
    { name: "CONTROLLER_TXFIFO_TRIGGER", displayName: "Controller TX FIFO Trigger",
        description: "Controller transmit FIFO trigger. Trigger when Transmit FIFO contains <= defined bytes" },
    { name: "TARGET_RXFIFO_TRIGGER", displayName: "Target RX FIFO Trigger",
        description: "Target receive FIFO trigger. Trigger when RX FIFO contains >= defined bytes" },
    { name: "TARGET_TXFIFO_TRIGGER", displayName: "Target TX FIFO Trigger",
        description: "Target transmit FIFO trigger. Trigger when Transmit FIFO contains <= defined bytes" },
];

let i2cConfig = [
    common.addNameConfig("I2C", "dl"),
    /* Show selected peripheral below instance name */
    {
        name: "selectedInstance",
        displayName: "Selected Peripheral",
        default: "",
        longDescription: `Refer to the PinMux section for peripheral selection. Chosen instance name is not indicative of active peripheral.`,
        getValue: (inst) => {
            let solution = "";
            try{
                solution = inst.peripheral.$solution.peripheralName;
            }catch (e) {
                // do nothing
            }
            return solution;
        }
    },
]

/******************** BASIC CONFIGURATIONS *************************/
let basicI2CConfig;
basicI2CConfig = [
    {
        name        : "basicEnableController",
        displayName : "Enable Controller Mode",
        description : 'Enables I2C Controller Mode',
        hidden      : false,
        default     : false,
        onChange    : onChangeEnableController

    },
    {
        name        : "basicEnableTarget",
        displayName : "Enable Target Mode",
        description : 'Enables I2C Target Mode',
        hidden      : false,
        default     : false,
        onChange    : onChangeEnableTarget
    },
    {
        name: "GROUP_BASIC_CLOCK_CONFIG",
        displayName: "Clock Configuration",
        description: "",
        collapsed: true,
        config: [
            {
                name        : "basicClockSource",
                displayName : "Clock Source",
                description : "Specifies the clock source for the I2C peripheral",
                default     : "BUSCLK",
                options     : [
                    {name: "BUSCLK"},
                ],
                getValue: (inst) => {
                    return "BUSCLK";
                }
            },
            {
                name        : "basicClockSourceDivider",
                displayName : "Clock Source Divider",
                description: "Selects the I2C module clock divide ratio",
                default: 1,
                options: [
                    { name: 1, displayName: "Divide By 1"},
                    { name: 2, displayName: "Divide by 2"},
                    { name: 3, displayName: "Divide by 3"},
                    { name: 4, displayName: "Divide by 4"},
                    { name: 5, displayName: "Divide by 5"},
                    { name: 6, displayName: "Divide by 6"},
                    { name: 7, displayName: "Divide by 7"},
                    { name: 8, displayName: "Divide by 8"}
                ],
            },
            {
                name        : "basicClockSourceCalculated",
                displayName : "Calculated Clock Source",
                description : 'Calculated I2C Clock Source in Hz',
                hidden      : false,
                getValue    : (inst) => getI2CClockSourceFreq(inst),
                default     : 0
            },
        ],
    },
    /****** Start of CONTROLLER BASIC CONFIGURATION *******/
    {
        name: "basicControllerConfig",
        displayName: "I2C Controller Basic Configuration",
        longDescription: "",
        collapsed: false,
        config: [
            {
                name        : "basicControllerStandardBusSpeed",
                displayName : "Standard Bus Speed",
                description : 'I2C Standard Bus Speed',
                longDescription: `
This I2C module supports:
* Standard speed (100kHz),
* Fast Mode (400kHz), and
* Fast Mode Plus (1Mbps).\n
However, the bitrate will depend on the module's clock source and the
calculated dividers.\n
Note that the actual bus frequency will depend on bus capacitance and loading.`,
                hidden      : true,
                default     : "Standard",
                options     : [
                    {name: "Standard", displayName: "Standard (100kHz)"},
                    {name: "Fast", displayName: "Fast Mode (400kHz)"},
                    {name: "FastPlus", displayName: "Fast Mode Plus (1MHz)"},
                ],
                onChange    : onChangebasicControllerStandardBusSpeed
            },
            {
                name        : "basicControllerBusSpeed",
                displayName : "Custom Bus Speed (Hz)",
                description : 'I2C Bus Speed in Hz',
                longDescription: `
This option allows to configure a custom frequency if desired. \n
The frequency will be adjusted to the closest value without exceeding the
specified bus speed.\n
Note that the actual bus frequency will depend on bus capacitance and loading.`,
                hidden      : true,
                default     : 100000,
                onChange    : onChangebasicControllerBusSpeed
            },
            {
                name        : "basicControllerBusSpeedArray",
                displayName : "Actual Bus Speed (Hz)",
                description : 'Actual I2C Bus Speed in Hz',
                longDescription: `
This setting shows the closest bus speeds based on the desired setting.\n
The frequency will be adjusted to the closest value without exceeding the
specified bus speed.
The next available options are shown in drop-down for convenience purposes
and can be selected if needed.\n
**A warning will be shown if the calculated bus speed differs from desired
setting. Adjust the clock source or bus frequency if needed.** \n
The frequency period is calculated as:\n
SCL_FREQ = INT_CLK_FREQ / ( (1+TPR) x (SCL_LP + SCL_HP) ), where:\n
    SCL_FREQ = Desired I2C frequency\n
    INT_CLK_FREQ = BUSCLK (MCLK if in PD1, or ULPCLK if in PD0) or MFCLK\n
    SCL_LP = 6\n
    SCL_HP = 4\n
    TPR = INT_CLK_FREQ/(SCL_FREQ x 10) - 1 \n
I.e.\n
    If SCL_FREQ = 100kHz and INT_CLK_FREQ = 32MHz\n
    TPR = ceil(32MHz/(100kHz x 10)) - 1 = 31\n
`,
                hidden      : true,
                options     : (inst) => getArrayI2CBusSpeedCalc(inst),
                default     : 0
            },
            {
                name        : "basicControllerBusSpeedSelected",
                displayName : "Selected Bus Speed (Hz)",
                description : 'Only for internal purposes',
                hidden      : true,
                getValue    : (inst) => getValueI2CBusSpeedSelection(inst),
                default     : 0
            },
            {
                name        : "basicControllerBusSpeedTPR",
                displayName : "Selected TPR",
                description : "Only for Internal purposes",
                hidden      : true,
                getValue    : (inst) => getValueI2CBusSpeedTPR(inst),
                default     : 0
            },
            {
                name        : "basicEnableController10BitAddress",
                displayName : "Enable 10-bit Addressing Mode",
                description : 'Enables 10-bit addressing mode.',
                longDescription: `
The target to communicate with should use a 10-bit address.\n
Targets using a 7-bit address will ignore any 10-bit addresses.
`,
                hidden      : true,
                default     : false,
            },
        ]
    }, /****** End  of CONTROLLER BASIC CONFIGURATION *******/
    /****** Start of TARGET BASIC CONFIGURATION *******/
    {
        name: "basicTargetConfig",
        displayName: "I2C Target Configuration",
        longDescription: "",
        collapsed: false,
        config: [
            {
                name        : "basicEnableTarget10BitAddress",
                displayName : "Enable 10-bit Addressing Mode",
                description : 'Enables 10-bit addressing mode.',
                longDescription: `
The controller to communicate with should use 10-bit addresses.
`,
                hidden      : true,
                default     : false,
            },
            {
                name        : "basicTargetOwnAddressEnable",
                displayName : "Enable Target's Own Address",
                description : `The target's own address is usually enabled
                but it can be optionally disabled.`,
                hidden      : true,
                default     : true,
                onChange    : onChangebasicTargetOwnAddressEnable
            },
            {
                name        : "basicTargetAddress",
                displayName : "Target's Own Address",
                description : `The device will respond to this address.
                            Use 7-bit address without R/W bit.`,
                longDescription: `
The target address must be defined without R/W bit in either:\n
* 7-bit format
* 10-bit format
The developer should define a valid address ensuring no conflicts.\n
Per I2C spec, the following addresses are reserved:\n
* 000 0000: General call address,
* 000 0001: CBUS address,
* 000 0010: Reserved for different bus format,
* 000 0011: Reserved for future purposes,
* 000 01xx: Hs-mode controller code,
* 111 11xx: Device ID,
* 111 10xx: 10-bit target addressing
`,
                hidden      : true,
                displayFormat: "hex",
                isInteger   : true,
                default     : 0x10,
                onChange    : onChangebasicTargetAddress
            },
            {
                name        : "basicTargetSecAddressEnable",
                displayName : "Enable Target's Secondary Address",
                description : `The secondary address is optional and allows
                the device to respond to a different address.`,
                hidden      : true,
                default     : false,
                onChange    : onChangebasicTargetSecAddressEnable
            },
            {
                name        : "basicTargetSecAddress",
                displayName : "Target's Secondary Own Address",
                description : `The device will respond to this address.
                            Use 7-bit address without R/W bit.`,
                longDescription:`
The secondary address is optional.\n
The target address must be defined without R/W bit in either:\n
* 7-bit format
* 10-bit format
The developer should define a valid address ensuring no conflicts.\n
Per I2C spec, the following addresses are reserved:\n
* 000 0000: General call address,
* 000 0001: CBUS address,
* 000 0010: Reserved for different bus format,
* 000 0011: Reserved for future purposes,
* 000 01xx: Hs-mode controller code,
* 111 11xx: Device ID,
* 111 10xx: 10-bit target addressing
`,
                hidden      : true,
                displayFormat: "hex",
                isInteger   : true,
                default     : 0x11,
            },
            {
                name        : "basicTargetSecAddressMask",
                displayName : "Target's Secondary Own Address Mask",
                description : "Set the mask for the target's secondary address",
                longDescription: `
These bits with a value of '1' in this field will make the corresponding
incoming address bits match by default regardless of the value set for
the target's secondary address, treating that bit position as a "don't care"
`,
                hidden      : true,
                displayFormat: "hex",
                isInteger   : true,
                default     : 0x00,
                range       : [0, 0x7F],
            },
            {
                name        : "basicTargetGeneralCall",
                displayName : "Enable General Call Response",
                description : `Enables/Disables the target
                functionality to respond to a General Call`,
                longDescription:`
The General Call address is defined as 0x00 in I2C specification; however,
responding to the General Call is optional.\n
This feature is used to address every device on the I2C bus at the same time
but a target can choose to ignore it.\n
Otherwise, if this feature is enabled, the target will acknowledge the call
and will behave as a receiver.
`,
                hidden      : true,
                default     : false,
            },
        ]
    }, /****** End of TARGET BASIC CONFIGURATION *******/
];

/************************* Controller functions *******************************/
/* onChange functions for Controller - Basic */
function onChangeEnableController(inst, ui) {
    updateGUIEnableController(inst, ui);
}

function updateGUIEnableController(inst, ui)
{
    if (inst.basicEnableController == false)
    {
        ui.basicControllerStandardBusSpeed.hidden = true;
        ui.basicControllerBusSpeed.hidden = true;
        ui.basicControllerBusSpeedArray.hidden = true;
        ui.basicEnableController10BitAddress.hidden = true;
        ui.advControllerRXFIFOTRIG.hidden = true;
        ui.advControllerTXFIFOTRIG.hidden = true;
        ui.advControllerLoopback.hidden = true;
        ui.advControllerMultiController.hidden = true;
        ui.advControllerClkStretch.hidden = true;
        inst.intController = [];
        if ((inst.DMAEvent1).includes("CONTROLLER"))
        {
            inst.DMAEvent1 = "None";
            inst.enableDMAEvent1 = false;
            ui.enableDMAEvent1.hidden = true;
        }
        if ((inst.DMAEvent2).includes("CONTROLLER"))
        {
            inst.DMAEvent2 = "None";
            inst.enableDMAEvent2 = false;
            ui.enableDMAEvent2.hidden = true;
        }
    }
    else
    {
        ui.basicControllerStandardBusSpeed.hidden = false;
        ui.basicControllerBusSpeed.hidden = false;
        ui.basicControllerBusSpeedArray.hidden = false;
        ui.basicEnableController10BitAddress.hidden = false;
        ui.advControllerRXFIFOTRIG.hidden = false;
        ui.advControllerTXFIFOTRIG.hidden = false;
        ui.advControllerLoopback.hidden = false;
        ui.advControllerMultiController.hidden = false;
        ui.advControllerClkStretch.hidden = false;
    }
}

function onChangebasicControllerStandardBusSpeed(inst, ui)
{
    updateGUIbasicControllerStandardBusSpeed(inst, ui);
}

function onChangebasicControllerBusSpeed(inst, ui)
{
    updateGUIbasicControllerBusSpeed(inst, ui);
}

function updateGUIbasicControllerStandardBusSpeed(inst, ui) {
    switch (inst.basicControllerStandardBusSpeed)
    {
        case "Standard":
            inst.basicControllerBusSpeed = 100000;
            break;
        case "Fast":
            inst.basicControllerBusSpeed = 400000;
            break;
        case "FastPlus":
            inst.basicControllerBusSpeed = 1000000;
                break;
    }
    updateGUIbasicControllerBusSpeed(inst, ui);
}

function updateGUIbasicControllerBusSpeed(inst, ui) {
    inst.basicControllerBusSpeedArray = 0;
}

function getArrayI2CBusSpeedCalc(inst) {
    var sourceClkFreq;
    var calcI2cFreq;
    var tpr;
    let freqArray = [];

    sourceClkFreq = getI2CClockSourceFreq(inst);

    tpr = getClosestI2CTPR(inst);

    if (tpr == 0)
    {
        return freqArray;   // Invalid settings
    }
    else
    {
        calcI2cFreq = sourceClkFreq / (10 * (1 + tpr));
        freqArray.push({name: 0, displayName: calcI2cFreq.toFixed(2)});
        if (tpr > 0)
        {
            calcI2cFreq = sourceClkFreq / (10 * (1 + (tpr-1)));
            freqArray.push({name: -1, displayName: calcI2cFreq.toFixed(2)});
        }
        if (tpr > 1)
        {
            calcI2cFreq = sourceClkFreq / (10 * (1 + (tpr-2)));
            freqArray.push({name: -2, displayName: calcI2cFreq.toFixed(2)});
        }
        if (tpr < 127)
        {
            calcI2cFreq = sourceClkFreq / (10 * (1 + (tpr+1)));
            freqArray.push({name: 1, displayName: calcI2cFreq.toFixed(2)});
        }
        if (tpr < 126)
        {
            calcI2cFreq = sourceClkFreq / (10 * (1 + (tpr+2)));
            freqArray.push({name: 2, displayName: calcI2cFreq.toFixed(2)});
        }
        return freqArray;
    }
}

function getClosestI2CTPR(inst)
{
    var sourceClkFreq;

    sourceClkFreq = getI2CClockSourceFreq(inst);

    if ((inst.basicControllerBusSpeed * 10) > sourceClkFreq)
    {
        return 0;   // Invalid frequency
    }
    else if (inst.basicControllerBusSpeed < (sourceClkFreq/(10*128)))
    {
        return 0;   // Invalid frequency, can't be achieved with TPR > 128
    }
    else
    {
        return (Math.ceil (sourceClkFreq / (inst.basicControllerBusSpeed * 10)) - 1);
    }
}

function getValueI2CBusSpeedSelection(inst){
    var sourceClkFreq;
    var calcI2cFreq;
    var tpr;

    sourceClkFreq = getI2CClockSourceFreq(inst);

    tpr = getClosestI2CTPR(inst);

    if (tpr == 0)
    {
        return 0;   // Invalid settings
    }
    else
    {
        tpr += inst.basicControllerBusSpeedArray;
        calcI2cFreq = sourceClkFreq / (10 * (1 + tpr));
        return calcI2cFreq;
    }
}

function getValueI2CBusSpeedTPR(inst)
{
    var sourceClkFreq;
    var tpr;

    sourceClkFreq = getI2CClockSourceFreq(inst);

    tpr = getClosestI2CTPR(inst);

    if (tpr == 0)
    {
        return 0;   // Invalid settings
    }
    else
    {
        tpr += inst.basicControllerBusSpeedArray;
        return tpr;
    }
}

/************************* Target functions ***********************************/
/* onChange functions for Target - Basic */
function onChangeEnableTarget(inst, ui) {
    updateGUIEnableTarget(inst, ui);
    updateGUIEnableTargetOwnAddress(inst,ui);
    updateGUIEnableTargetSecAddress(inst, ui);
}

function updateGUIEnableTarget(inst, ui) {
    if (inst.basicEnableTarget == false)
    {
        ui.basicEnableTarget10BitAddress.hidden = true;
        ui.basicTargetOwnAddressEnable.hidden = true;
        ui.basicTargetAddress.hidden = true;
        ui.basicTargetSecAddressEnable.hidden = true;
        ui.basicTargetSecAddress.hidden = true;
        ui.basicTargetGeneralCall.hidden = true;
        ui.advTargetRXFIFOTRIG.hidden = true;
        ui.advTargetTXFIFOTRIG.hidden = true;
        ui.advTargetAckOverride.hidden = true;
        ui.advTargetTXEmptyEn.hidden = true;
        ui.advTargetClkStretch.hidden = true;
        inst.intTarget = [];
        if ((inst.DMAEvent1).includes("TARGET"))
        {
            inst.DMAEvent1 = "None";
            inst.enableDMAEvent1 = false;
            ui.enableDMAEvent1.hidden = true;
        }
        if ((inst.DMAEvent2).includes("TARGET"))
        {
            inst.DMAEvent2 = "None";
            inst.enableDMAEvent2 = false;
            ui.enableDMAEvent2.hidden = true;
        }
    }
    else
    {
        ui.basicEnableTarget10BitAddress.hidden = false;
        ui.basicTargetOwnAddressEnable.hidden = false;
        if (inst.basicTargetOwnAddressEnable == true)
        {
            ui.basicTargetAddress.hidden = false;
        }
        ui.basicTargetSecAddressEnable.hidden = false;
        if (inst.basicTargetSecAddressEnable == true)
        {
            ui.basicTargetSecAddress.hidden = false;
            ui.basicTargetSecAddressMask.hidden = false;
        }
        ui.basicTargetGeneralCall.hidden = false;
        ui.advTargetRXFIFOTRIG.hidden = false;
        ui.advTargetTXFIFOTRIG.hidden = false;
        ui.advTargetAckOverride.hidden = false;
        ui.advTargetTXEmptyEn.hidden = false;
        ui.advTargetClkStretch.hidden = false;
    }
}

function updateGUIEnableTargetOwnAddress(inst, ui) {
    if (ui.basicTargetOwnAddressEnable.hidden == false)
    {
        ui.basicTargetAddress.hidden = (inst.basicTargetOwnAddressEnable === false);
    }
}

function updateGUIEnableTargetSecAddress(inst, ui) {
    if (ui.basicTargetSecAddressEnable.hidden == false)
    {
        ui.basicTargetSecAddress.hidden = (inst.basicTargetSecAddressEnable === false);
        ui.basicTargetSecAddressMask.hidden = (inst.basicTargetSecAddressEnable === false);
    }
}

function onChangebasicTargetOwnAddressEnable(inst, ui)
{
    updateGUIEnableTargetOwnAddress(inst, ui);
}

function onChangebasicTargetAddress(inst, ui)
{
    updateGUIEnableTargetSecAddress(inst, ui);
}

function onChangebasicTargetSecAddressEnable(inst, ui)
{
    updateGUIEnableTargetSecAddress(inst, ui);
}

i2cConfig = i2cConfig.concat([
    /****** Start of BASIC CONFIGURATION *******/
    {
        name: "basicConfig",
        displayName: "Basic Configuration",
        longDescription:
`Basic I2C options allow configuration of Controller and/or Target mode with the
most common options to enable basic communication, such as frequency, and
addresses.
`,
        collapsed: false,
        config: basicI2CConfig,
    }, /****** End of BASIC CONFIGURATION *******/
])

/******************** Advanced CONFIGURATION *************************/
function getAdvancedConfig(inst,ui){
    return [
            {
                name        : "advEnableAfterInit",
                displayName : "Enable I2C After Initialization",
                description : `Enables the I2C module after initialization`,
                longDescription:`
The I2C peripheral must be enabled in the application if left disabled after
initialization.`,
                default     : true,
            },
            {
                name        : "advDigitalGlitchFilter",
                displayName : "Digital Glitch Filter",
                description : `Enables and configures the digital filter`,
                longDescription:`
The digital filter is optional and it's bypassed by default.\n
This filter is based on the functional clock and provides a stable filtering
length; however, it's not available to wake-up the device from low-power mode.`,
                default     : "DISABLED",
                options     : [
                    {name: "DISABLED",  displayName: "Disabled"},
                    {name: "CLOCKS_1",         displayName: "1 clock"},
                    {name: "CLOCKS_2",         displayName: "2 clocks"},
                    {name: "CLOCKS_3",         displayName: "3 clocks"},
                    {name: "CLOCKS_4",         displayName: "4 clocks"},
                    {name: "CLOCKS_8",         displayName: "8 clocks"},
                    {name: "CLOCKS_16",        displayName: "16 clocks"},
                    {name: "CLOCKS_31",        displayName: "31 clocks"}
                ],
            },
            {
                name        : "advDigitalGlitchFilterCalc",
                displayName : "Calculated Digital Glitch Filter",
                description : 'Calculated digital glitch filter',
                hidden      : false,
                default     : "0 s",
                getValue    : (inst) => (common.getUnitPrefix((getValueI2CdigitalGlitchFilterCalc(inst))).str+'s'),
            },
            /****** Start of CONTROLLER ADVANCED CONFIGURATION *******/
            {
                name: "advControllerConfig",
                displayName: "I2C Controller Advanced Configuration",
                longDescription: "",
                collapsed: false,
                config: [
                    {
                        name        : "advControllerRXFIFOTRIG",
                        displayName : "RX FIFO Trigger Level",
                        description : 'Indicates at what fill level the RX \
                        FIFO trigger will be generated',
                        hidden      : true,
                        default     : "ONE_ENTRY",
                        options     : RXFIFOTRIG_options,
                    },
                    {
                        name        : "advControllerTXFIFOTRIG",
                        displayName : "TX FIFO Trigger Level",
                        description : 'Indicates at what fill level the TX \
                        FIFO trigger will be generated',
                        hidden      : true,
                        default     : "EMPTY",
                        options     : TXFIFOTRIG_options,
                    },
                    {
                        name        : "advControllerLoopback",
                        displayName : "Enable Loopback Mode",
                        description : 'Enable internal loopback mode',
                        longDescription: `
The I2C module can be placed into an internal loopback mode for diagnostic or
debug.\n
In loopback mode, the SDA and SCL signals from the controller part of the I2C
are tied to the SDA and SCL signals of the target part of the I2C module to
allow internal testing of the device without having to go through I/O.
    `,
                        hidden      : true,
                        default     : false,
                    },
                    {
                        name        : "advControllerMultiController",
                        displayName : "Enable Multi-Controller Mode",
                        description : 'Enables/disables multi-controller mode',
                        longDescription: `
Enable to be compliant with I2C specification when multiple controllers are
present. \n
During the arbitration procedure, the clocks from the different controllers
must be synchronized. A device that first generates a low period on SCL
overrules the other devices, forcing them to start their own low periods.
SCL is then held low by the device with the longest low period.
The other devices must wait for SCL to be released before starting their
high periods.\n
In multi-controller configuration, the clock synchronization during the
arbitration is enabled, the SCL high time counts once the SCL line has been
detected high. If not enabled the high time counts as soon as the SCL line
has been set high by the I2C module which allows the I2C to reach the maximum
speed.`,
                        hidden      : true,
                        default     : false,
                    },
                    {
                        name        : "advControllerClkStretch",
                        displayName : "Enable Controller Clock Stretching",
                        description : 'Enables/disables support for clock \
                        stretching in Controller mode.',
                        longDescription: `
Enable to be compliant with I2C specification.
Disable to reach maximum speed if no I2C target on the bus supports clock
stretching.`,
                        hidden      : true,
                        default     : true,
                    },
                    {
                        name: "i2cTimeout",
                        displayName: "Additional Timeout Configuration",
                        collapsed: false,
                        config: [
                            // DL_I2C_enableTimeoutA / DL_I2C_disableTimeoutA
                            {
                                name: "enableTimeoutA",
                                displayName: "Enable Timeout Counter A",
                                default: false,
                                onChange: (inst,ui)=> {
                                    ui.timeoutACount.hidden = !inst.enableTimeoutA;
                                }
                            },
                            // DL_I2C_setTimeoutACount
                            {
                                name: "timeoutACount",
                                displayName: "Set Timeout Counter A Value",
                                default: 0,
                                isInteger: true,
                                range: [0x0,0xFF],
                                hidden: true,
                            },
                            // DL_I2C_enableTimeoutB / DL_I2C_disableTimeoutB
                            {
                                name: "enableTimeoutB",
                                displayName: "Enable Timeout Counter B",
                                default: false,
                                onChange: (inst,ui)=> {
                                    ui.timeoutBCount.hidden = !inst.enableTimeoutB;
                                }
                            },
                            // DL_I2C_setTimeoutBCount
                            {
                                name: "timeoutBCount",
                                displayName: "Set Timeout Counter B Value",
                                default: 0,
                                isInteger: true,
                                range: [0x0,0xFF],
                                hidden: true,
                            },
                        ],
                    },
                ]
            }, /****** End of CONTROLLER ADVANCED CONFIGURATION *******/
            /****** Start of TARGET ADVANCED CONFIGURATION *******/
            {
                name: "advTargetConfig",
                displayName: "I2C Target Advanced Configuration",
                longDescription: "",
                collapsed: false,
                config: [
                    {
                        name        : "advTargetRXFIFOTRIG",
                        displayName : "RX FIFO Trigger Level",
                        description : 'Indicates at what fill level the RX \
                        FIFO trigger will be generated',
                        hidden      : true,
                        default: "ONE_ENTRY",
                        options: RXFIFOTRIG_options,
                    },
                    {
                        name        : "advTargetTXFIFOTRIG",
                        displayName : "TX FIFO Trigger Level",
                        description : 'Indicates at what fill level the TX \
                        FIFO trigger will be generated',
                        hidden      : true,
                        default     : "EMPTY",
                        options     : TXFIFOTRIG_options,
                    },
                    {
                        name        : "advTargetAckOverride",
                        displayName : "Enable ACK Override",
                        description : 'Enable Target Acknowledge override',
                        longDescription: `
When disabled, the I2C target module will acknowledge (ACK) received commands
and data automatically allowing for a more efficient use of the FIFO and faster
throughput.\n
When enabled, the I2C module will require setting ACKOVAL to either ACK or NACK
each received byte. This allows for a more reliable checking of data and
compliance with SMBus which requests NACKing on an invalid command or data.
    `,
                        hidden      : true,
                        default     : false,
                    },
                    {
                        name            : "advTargetTXEmptyEn",
                        displayName     : "Enable Target TX Empty Interrupt",
                        description     : "Enable Target TX empty interrupt on transmit request",
                        longDescription : `
When enabled, the Target's TXEMPTY event will be set when the state machine is
in the TX_WAIT state which occurs when the TX FIFO is empty AND the I2C
transaction is clock stretched waiting for the FIFO to be filled. When disabled,
 the event will be set simply by having an empty TX FIFO.`,
                        default         : false,
                        hidden          : true,
                    },
                    {
                        name        : "advTargetClkStretch",
                        displayName : "Enable Target Clock Stretching",
                        description : 'Enables/disables support for clock \
                        stretching in Target mode.',
                        longDescription: `
Enable to be compliant with I2C specification.
When enabled, the SCL will be stretched when data must be read or written from the
FIFO.\n
It can optionally be disabled if a controller does not support it or
to achieve maximum I2C frequency; however the developer should ensure that
the FIFO is written or read on time.
`,
                        hidden      : true,
                        default     : true,
                    },
                ]
            }, /****** End of TARGET ADVANCED CONFIGURATION *******/
    ];
}

/************************* Advanced onChange functions *******************************/
/* onChange functions for Advanced Configuration */
/* Target calculations  */
function getValueI2CdigitalGlitchFilterCalc(inst) {
    let sourceClkFreq;
    let filterTimeNs;

    sourceClkFreq = getI2CClockSourceFreq(inst);

    switch (inst.advDigitalGlitchFilter)
    {
        case "1":
            filterTimeNs = (1)/sourceClkFreq;
        break;
        case "2":
            filterTimeNs = (2)/sourceClkFreq;
        break;
        case "3":
            filterTimeNs = (3)/sourceClkFreq;
        break;
        case "4":
            filterTimeNs = (4)/sourceClkFreq;
        break;
        case "8":
            filterTimeNs = (8)/sourceClkFreq;
        break;
        case "16":
            filterTimeNs = (16)/sourceClkFreq;
        break;
        case "31":
            filterTimeNs = (31)/sourceClkFreq;
        break;
        case "DISABLED":
        default:
            filterTimeNs = 0;
    }

    return filterTimeNs;
}

i2cConfig = i2cConfig.concat([
    {
        name: "advancedConfig",
        displayName: "Advanced Configuration",
        longDescription:
`Advanced I2C options allow configuration of advanced features of this I2C
module, including loopback mode, clock timeout detection, glitch filters, etc. `,
        collapsed: true,
        config: getAdvancedConfig(),
    },
])

/******************** INTERRUPT CONFIGURATION *************************/
i2cConfig = i2cConfig.concat([
    /****** Start of INTERRUPT CONFIGURATION *******/
    {
        name: "interruptConfig",
        displayName: "Interrupt Configuration",
        longDescription: "This section allows enabling/disabling I2C interrupts",
        collapsed: true,
        config: [
            /****** Start of INTERRUPT CONFIGURATION FOR CONTROLLER *******/
            {
                name: "intController",
                displayName: "Controller Interrupts",
                description: "Enables/Disables controller interrupts",
                longDescription: `
Multiple interrupt events can be selected. The application can read the
interrupt status or index to detect which flag triggered the interrupt.\n
I2C Controller mode must be enabled to configure interrupts`,
                default: [],
                options: getControllerIntOptions,
                getDisabledOptions: getControllerDisabledIntOptions,
            },
            {
                name: "intTarget",
                displayName: "Target Interrupts",
                description: "Enables/Disables target interrupts",
                longDescription: `
Multiple interrupt events can be selected. The application can read the
interrupt status or index to detect which flag triggered the interrupt.\n
I2C Target mode must be enabled to configure interrupts`,
                hidden: false,
                default: [],
                options: getTargetIntOptions,
                getDisabledOptions: getTargetDisabledIntOptions,
            },
            {
                name: "intGeneric",
                displayName: "Timeout Interrupts",
                description: "Enables/Disables timeout interrupts",
                longDescription: `
Multiple interrupt events can be selected. The application can read the
interrupt status or index to detect which flag triggered the interrupt.\n
Timeouts must be enabled to configure interrupts`,
                hidden: false,
                default: [],
                options: getGenericIntOptions,
                getDisabledOptions: getGenericDisabledIntOptions,
            },
            {
                name        : "registerInterrupt",
                displayName : "Register Interrupt In The Core",
                default     : false
            },
        ]
    }, /****** End of INTERRUPT CONFIGURATION *******/
])

/************************Interrupt Functions **********************************/
/* OnChange functions for Interrupts */


function getControllerIntOptions(inst)
{
    let allOptions = [
        { name: "RX_DONE", displayName: "RX Done", description: "Controller receive transaction completed interrupt" },
        { name: "TX_DONE", displayName: "TX Done", description: "Controller transmit transaction completed interrupt" },
        { name: "RXFIFO_TRIGGER", displayName: "RX FIFO trigger" , description: "Controller receive FIFO trigger. Trigger when RX FIFO contains >= defined bytes"},
        { name: "TXFIFO_TRIGGER", displayName: "TX FIFO trigger" , description: "Controller transmit FIFO trigger. Trigger when Transmit FIFO contains <= defined bytes"},
        { name: "RXFIFO_FULL", displayName: "RX FIFO Full" , description: "Controller RXFIFO full event. This interrupt is set if an RX FIFO is full"},
        { name: "TXFIFO_EMPTY", displayName: "TX FIFO Empty" , description: "Controller transmit FIFO empty interrupt. This interrupt is set if all data in the Transmit FIFO have been shifted out and the transmit goes into idle mode."},
        { name: "NACK", displayName: "Addr/Data NACK" , description: "Address/Data NACK interrupt"},
        { name: "START", displayName: "Start detection" , description: "Controller START detection interrupt"},
        { name: "STOP", displayName: "Stop detection" , description: "Controller STOP detection interrupt"},
        { name: "ARBITRATION_LOST", displayName: "Arbitration lost" , description: "Controller arbitration lost interrupt"},
        { name: "EVENT1_DMA_DONE", displayName: "DMA Event 1" , description: "Controller DMA done signal from event 1"},
        { name: "EVENT2_DMA_DONE", displayName: "DMA Event 2" , description: "Controller DMA done signal from event 2"},
    ];

    return allOptions;
}

function getControllerDisabledIntOptions(inst)
{
    let allOptions = [
        { name: "RX_DONE", displayName: "RX Done", reason: "Controller mode is disabled"},
        { name: "TX_DONE", displayName: "TX Done", reason: "Controller mode is disabled"},
        { name: "RXFIFO_TRIGGER", displayName: "RX FIFO trigger" , reason: "Controller mode is disabled"},
        { name: "TXFIFO_TRIGGER", displayName: "TX FIFO trigger" , reason: "Controller mode is disabled"},
        { name: "RXFIFO_FULL", displayName: "RX FIFO Full" , reason: "Controller mode is disabled"},
        { name: "TXFIFO_EMPTY", displayName: "TX FIFO Empty" , reason: "Controller mode is disabled"},
        { name: "NACK", displayName: "Addr/Data NACK" , reason: "Controller mode is disabled"},
        { name: "START", displayName: "Start detection" , reason: "Controller mode is disabled"},
        { name: "STOP", displayName: "Stop detection" , reason: "Controller mode is disabled"},
        { name: "ARBITRATION_LOST", displayName: "Arbitration lost" , reason: "Controller mode is disabled"},
        { name: "EVENT1_DMA_DONE", displayName: "DMA Event 1" , reason: "Controller mode is disabled"},
        { name: "EVENT2_DMA_DONE", displayName: "DMA Event 2" , reason: "Controller mode is disabled"},
    ];

    if (inst.basicEnableController == true)
    {
        return [];
    }
    else
    {
        return allOptions;
    }
}

function getTargetIntOptions(inst)
{
    let allOptions = [
        { name: "RX_DONE", displayName: "RX Done", description: "Target receive transaction completed interrupt" },
        { name: "TX_DONE", displayName: "TX Done", description: "Target transmit transaction completed interrupt" },
        { name: "RXFIFO_TRIGGER", displayName: "RX FIFO trigger" , description: "Target receive FIFO trigger. Trigger when RX FIFO contains >= defined bytes"},
        { name: "TXFIFO_TRIGGER", displayName: "TX FIFO trigger" , description: "Target transmit FIFO trigger. Trigger when Transmit FIFO contains <= defined bytes"},
        { name: "RXFIFO_FULL", displayName: "RX FIFO Full" , description: "Target RXFIFO full event. This interrupt is set if an RX FIFO is full"},
        { name: "TXFIFO_EMPTY", displayName: "TX FIFO Empty" , description: "Target transmit FIFO empty interrupt. This interrupt is set if all data in the Transmit FIFO have been shifted out and the transmit goes into idle mode."},
        { name: "START", displayName: "Start detection" , description: "Target START detection interrupt"},
        { name: "STOP", displayName: "Stop detection" , description: "Target STOP detection interrupt"},
        { name: "GENERAL_CALL", displayName: "General call" , description: "General call interrupt"},
        { name: "EVENT1_DMA_DONE", displayName: "DMA Event 1" , description: "Target DMA done signal from event 1"},
        { name: "EVENT2_DMA_DONE", displayName: "DMA Event 2" , description: "Target DMA done signal from event 2"},
        { name: "ARBITRATION_LOST", displayName: "Target Arbitration Lost Event" , description: "Interrupt index for I2C Target arbitration lost event"},
        { name: "TXFIFO_UNDERFLOW", displayName: "TX FIFO Underflow" , description: "Interrupt index for I2C Target TX FIFO underflow event"},
        { name: "RXFIFO_OVERFLOW", displayName: "RX FIFO Overflow" , description: "Interrupt index for I2C Target RX FIFO overflow event"},
        { name: "INTERRUPT_OVERFLOW ", displayName: "Interrupt Overflow" , description: "Interrupt index for I2C interrupt overflow event"},
    ];

    return allOptions;
}

function getTargetDisabledIntOptions(inst)
{
    let allOptions = [
        { name: "RX_DONE", displayName: "RX Done", reason: "Target mode is disabled"},
        { name: "TX_DONE", displayName: "TX Done", reason: "Target mode is disabled"},
        { name: "RXFIFO_TRIGGER", displayName: "RX FIFO trigger" , reason: "Target mode is disabled"},
        { name: "TXFIFO_TRIGGER", displayName: "TX FIFO trigger" , reason: "Target mode is disabled"},
        { name: "RXFIFO_FULL", displayName: "RX FIFO Full" , reason: "Target mode is disabled"},
        { name: "TXFIFO_EMPTY", displayName: "TX FIFO Empty" , reason: "Target mode is disabled"},
        { name: "START", displayName: "Start detection" , reason: "Target mode is disabled"},
        { name: "STOP", displayName: "Stop detection" , reason: "Target mode is disabled"},
        { name: "GENERAL_CALL", displayName: "General call" , reason: "Target mode is disabled"},
        { name: "EVENT1_DMA_DONE", displayName: "DMA Event 1" , reason: "Target mode is disabled"},
        { name: "EVENT2_DMA_DONE", displayName: "DMA Event 2" , reason: "Target mode is disabled"},
        { name: "ARBITRATION_LOST", displayName: "Target Arbitration Lost Event" , reason: "Target mode is disabled"},
        { name: "TXFIFO_UNDERFLOW", displayName: "TX FIFO Underflow" , reason: "Target mode is disabled"},
        { name: "RXFIFO_OVERFLOW", displayName: "RX FIFO Overflow" , reason: "Target mode is disabled"},
        { name: "INTERRUPT_OVERFLOW ", displayName: "Interrupt Overflow" , reason: "Target mode is disabled"},
    ];

    if (inst.basicEnableTarget == true)
    {
        return [];
    }
    else
    {
        return allOptions;
    }
}

function getGenericIntOptions(inst)
{
    let allOptions = [
        { name: "TIMEOUT_A", displayName: "Timeout A Event" , description: "Interrupt index for I2C Timeout A Event"},
        { name: "TIMEOUT_B", displayName: "Timeout B Event" , description: "Interrupt index for I2C Timeout B Event"},
    ];

    return allOptions;
}

function getGenericDisabledIntOptions(inst)
{
    let disabledInts = [];
    if(!inst.enableTimeoutA){
        disabledInts.push({ name: "TIMEOUT_A", displayName: "Timeout A Event" , reason: "Timeout A is disabled"});
    }
    if(!inst.enableTimeoutB){
        disabledInts.push({ name: "TIMEOUT_B", displayName: "Timeout B Event" , reason: "Timeout B is disabled"});
    }
    return disabledInts;
}

/******************** DMA CONFIGURATION *************************/
function getDMAConfig(inst,ui){
    return [
            /****** Start of DMA CONFIGURATION FOR INT_EVENT1 *******/
            {
                name: "DMAEvent1",
                displayName: "Configure DMA Event 1 Trigger",
                description: "Configure DMA triggers for INT_EVENT1",
                longDescription: `Configure DMA triggers for INT_EVENT1`,
                default: "None",
                options: DMAOptions,
                getDisabledOptions: getDMADisabledOptions,
                onChange    : onChangeDMAEvent1
            },
            {
                name        : "enableDMAEvent1",
                displayName : "Enable DMA Event 1 Trigger",
                longDescription: `If left unchecked, the module-specific enable
                DMA API should be called in the application code.`,
                hidden      : true,
                default     : true,
            },
            {
                name: "DMAEvent2",
                displayName: "Configure DMA Event 2 Trigger",
                description: "Configure DMA triggers for INT_EVENT2",
                longDescription: `Configure DMA triggers for INT_EVENT2`,
                default: "None",
                options: DMAOptions,
                getDisabledOptions: getDMADisabledOptions,
                onChange    : onChangeDMAEvent2
            },
            {
                name        : "enableDMAEvent2",
                displayName : "Enable DMA Event 2 Trigger",
                longDescription: `If left unchecked, the module-specific enable
                DMA API should be called in the application code.`,
                hidden      : true,
                default     : true,
            },
    ];
}

i2cConfig = i2cConfig.concat([
    /****** Start of DMA CONFIGURATION *******/
    {
        name: "GROUP_DMA",
        displayName: "DMA Configuration",
        longDescription: `
This section allows configuring DMA Event triggers.\n
The I2C module provides an interface to the DMA controller with two channels.\n
When the DMA functionality is enabled, the I2C asserts a DMA request on the
selected channel when the associated FIFO can transfer or receive data.\n
Only one DMA trigger per channel must be enabled at the same time. \n
Controller and/or Target mode must be enabled to enable the corresponding DMA
triggers.
`,
        collapsed: true,
        config: getDMAConfig(),
    }, /****** End of DMA CONFIGURATION *******/
])

/* Add Pinmux Peripheral Configuration group */
i2cConfig = i2cConfig.concat(common.getGPIOGroupConfig());

/************************ DMA Functions **********************************/
/* OnChange functions for DMA */
function onChangeDMAEvent1(inst, ui)
{
    ui.enableDMAEvent1.hidden = (inst.DMAEvent1 == "None");
}

function onChangeDMAEvent2(inst, ui)
{
    ui.enableDMAEvent2.hidden = (inst.DMAEvent2 == "None");
}

function getDMADisabledOptions(inst) {
    let disabledOptions = [];
    if (!inst.basicEnableController)
    {
        disabledOptions.push({ name: "CONTROLLER_RXFIFO_TRIGGER", reason: "Controller not enabled" });
        disabledOptions.push({ name: "CONTROLLER_TXFIFO_TRIGGER", reason: "Controller not enabled" });
    }
    if (!inst.basicEnableTarget)
    {
        disabledOptions.push({ name: "TARGET_RXFIFO_TRIGGER", reason: "Target not enabled" });
        disabledOptions.push({ name: "TARGET_TXFIFO_TRIGGER", reason: "Target not enabled" });
    }
    return disabledOptions;
}
/************************* General functions **********************************/
/*
 *  ======== getI2CClockSourceFreq ========
 *  Get the I2C Clock source frequency in Hz
 *
 */
function getI2CClockSourceFreq(inst) {

    let i2CClockFreq = common.getBUSCLKFreq("I2C");

    i2CClockFreq = i2CClockFreq / inst.basicClockSourceDivider;

    return i2CClockFreq;
}

/*  ======== pinmuxRequirements ========
 *  Returns peripheral pin requirements of the specified instance
 *
 *  param inst    - a fully configured module instance
 *
 *  returns req[] - an array of pin requirements needed by inst
 */
function pinmuxRequirements(inst)
{
    let resources = [
        {
            name:"sdaPin",
            displayName:"I2C Serial Data line (SDA)",
            interfaceNames:["TX_SDA", "TX_SDA_PICO"],
        },
        {
            name:"sclPin",
            displayName:"I2C Serial Clock line (SCL)",
            interfaceNames:["RX_SCL", "RX_SCL_SCLK"],
        },
    ];

    let i2c = {
        name          : "peripheral",
        displayName   : "I2C Peripheral",
        interfaceName : "UCx",
        resources     : resources,
        signalTypes   : {
            sdaPin     : ['TX_SDA', 'TX_SDA_PICO'],
            sclPin     : ['RX_SCL', 'RX_SCL_SCLK'],
        }
    };
    return [i2c];
}


function moduleInstances(inst)
{
    let components = []
    if(inst.registerInterrupt) {
        components.push(
            {
                moduleName  : "drivers/interrupt",
                name        : "ucInt",
                displayName : "UC Interrupt",
                collapsed   : false,
                group       : "interruptConfig",
                requiredArgs : {
                    $name                   : inst.$name + "_INT",
                    pinmuxPeripheral        : true,
                    pinmuxPeripheralIntName : "#_INT"
                },
            }
        )
    }
    /*
     * Gets a Peripheral GPIO Configuration submodule
     */
    /* SDA */
    common.pushGPIOConfigInst(inst, components,   true,    "sdaPin",
    "SDA", "I2C Serial Data line (SDA)",
    "INPUT");

    /* SCL */
    common.pushGPIOConfigInst(inst, components,   true,    "sclPin",
    "SCL", "I2C Serial Clock line (SDL)",
    "INPUT");

    return components
}

/*
 *  ===================== I2C MODULE ===========================
 *  Define the I2C properties and methods
 */
let i2c_module = {
    displayName: "I2C",
    description: "I2C Module",
    //TBD: Add long description with image
    defaultInstanceName: "APP_I2C_",
    config: i2cConfig,

    pinmuxRequirements: pinmuxRequirements,
    moduleInstances: moduleInstances,

    //TBD: Add filterHardware, validate, _getPinResources

    modules: common.autoForceModules(["config", "sysctl"]),

    /* override device-specific templates */
    templates: {
        configc: "/drivers/i2c/"+soc.getDriverVer("i2c")+"/dl_i2c_config.c.xdt",
        configh: "/drivers/i2c/"+soc.getDriverVer("i2c")+"/dl_i2c_config.h.xdt",
        Call: true,
        Reset: true,
        Power: true,
        Pinmux: true,
        Function: true,
    },
    maxInstances: common.getInstanceList("UC").length
};

exports = i2c_module;