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
 *  ======== SPI.js ========
 */

"use strict";

let common = system.getScript("/common");
let soc = system.getScript(`/soc/${common.getSocName()}/drivers`);
let spiConfigOptions = system.getScript("/driverlib/device_driverlib_peripherals/"+common.getSocName()+"/dl_unicommspi.js");

/* PROFILES CONFIGURATION */
let defaultDMAConfig = {
    enabledDMAEvent1Triggers : "None",
    enabledDMAEvent2Triggers : "None",
    enableDMAEvent1 : false,
    enableDMAEvent2 : false,
}
let configProfile1 = {
    name : "CONFIG_PROFILE_1", /* Controller 4-Wire Mode at Maximum Frequency */
    mode : "DL_SPI_MODE_CONTROLLER",
    spiClkSrc      : "DL_SPI_CLOCK_BUSCLK",
    targetBitRate : 16000000,
    calculatedBitRate: 0,
    frameFormat : "MOTO4",
    polarity : "0",
    phase : "0",
    dataSize: "DL_SPI_DATA_SIZE_8",
    bitOrder: "DL_SPI_BIT_ORDER_MSB_FIRST",
    rxFifoThreshold: "DL_SPI_RX_FIFO_LEVEL_1_2_FULL",
    txFifoThreshold: "DL_SPI_TX_FIFO_LEVEL_1_2_EMPTY",
    direction: "PICO_POCI",
    parity: "DL_SPI_PARITY_NONE",
    parityDirection: "TX_RX",
    rxTimeoutValue: 0,
    enableInternalLoopback: false,
    delayedSampling: 0,
    clearRXCounterOnCSIdle: false,
    enabledInterrupts : [],
};
configProfile1 = {...configProfile1, ...defaultDMAConfig};

let configProfile2 = {
    name : "CONFIG_PROFILE_2", /* Controller 3-Wire Mode at 1 MHZ */
    mode : "DL_SPI_MODE_CONTROLLER",
    spiClkSrc      : "DL_SPI_CLOCK_BUSCLK",
    targetBitRate : 1000000,
    calculatedBitRate: 0,
    frameFormat : "MOTO3",
    polarity : "0",
    phase : "0",
    dataSize: "DL_SPI_DATA_SIZE_8",
    bitOrder: "DL_SPI_BIT_ORDER_MSB_FIRST",
    rxFifoThreshold: "DL_SPI_RX_FIFO_LEVEL_1_2_FULL",
    txFifoThreshold: "DL_SPI_TX_FIFO_LEVEL_1_2_EMPTY",
    direction: "PICO_POCI",
    parity: "DL_SPI_PARITY_NONE",
    parityDirection: "TX_RX",
    rxTimeoutValue: 0,
    enableInternalLoopback: false,
    delayedSampling: 0,
    clearRXCounterOnCSIdle: false,
    enabledInterrupts : [],
};
configProfile2 = {...configProfile2, ...defaultDMAConfig};

let configProfile3 = {
    name : "CONFIG_PROFILE_3", /* Peripheral 4-Wire Mode */
    mode : "DL_SPI_MODE_PERIPHERAL",
    spiClkSrc      : "DL_SPI_CLOCK_BUSCLK",
    frameFormat : "MOTO4",
    polarity : "0",
    phase : "0",
    dataSize: "DL_SPI_DATA_SIZE_8",
    bitOrder: "DL_SPI_BIT_ORDER_MSB_FIRST",
    rxFifoThreshold: "DL_SPI_RX_FIFO_LEVEL_1_2_FULL",
    txFifoThreshold: "DL_SPI_TX_FIFO_LEVEL_1_2_EMPTY",
    direction: "PICO_POCI",
    parity: "DL_SPI_PARITY_NONE",
    parityDirection: "TX_RX",
    rxTimeoutValue: 0,
    enableInternalLoopback: false,
    delayedSampling: 0,
    clearRXCounterOnCSIdle: false,
    enabledInterrupts : [],
};
configProfile3 = {...configProfile3, ...defaultDMAConfig};

const profilesSPI = [
configProfile1,
configProfile2,
configProfile3,
];

function getIntOptions(inst)
{
    return spiConfigOptions.DL_SPI_INTERRUPT;
}

/* DL_SPI_DMA_INTERRUPT_RX */
let dmaEvt1Options = [
    {name: "None", displayName: "None"},
    {name: "DL_SPI_DMA_INTERRUPT_RX", displayName: "SPI RX interrupt"},
    {name: "DL_SPI_DMA_INTERRUPT_RX_TIMEOUT", displayName: "SPI RX Timeout interrupt"},
]
/* DL_SPI_DMA_INTERRUPT_TX */
let dmaEvt2Options = [
    {name: "None", displayName: "None"},
    {name: "DL_SPI_DMA_INTERRUPT_TX", displayName: "SPI TX interrupt"},
]

let config = [
    common.addNameConfig("SPI", "dl"),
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
    /****** PROFILES CONFIGURATION *******/
    {
        name: "GROUP_PROFILE",
        displayName: "Quick Profiles",
        description: "",
        collapsed: false,
        config: [
            {
                name        : "profile",
                displayName : "SPI Profiles",
                description : 'Pre-defined profiles for typical SPI configurations',
                longDescription: `
The serial peripheral interface (SPI) module provides a standardized serial interface to transfer data between
MSPM0 devices and other external devices with SPI interface.

The Quick Profile Options are:
* **Controller 4-Wire Mode at Maximum Frequency**:
    * Enables Controller mode
    * Maximum frequency using BUSCLK
    * Motorola 4-wire frame format
    * Clock polarity is low (SPO = 0)
    * Phase bit is cleared, data captured on first clock edge transition (SPH = 0)
    * Frame size is 8 bits
    * Bit order is MSB
    * CS0 selected
    * RX FIFO level at >= 1 entries
    * TX FIFO level at FIFO empty
    * No interrupts enabled by default
* **Controller 3-Wire Mode at 1 MHz**:
    * Enables Controller mode
    * 1 MHZ using BUSCLK
    * Motorola 3-wire frame format
    * Phase bit is cleared, data captured on first clock edge transition (SPH = 0)
    * Frame size is 8 bits
    * Bit order is MSB
    * RX FIFO level at >= 1 entries
    * TX FIFO level at FIFO empty
    * No interrupts enabled by default
* **Peripheral 4-Wire Mode**:
    * Enables Peripheral mode
    * Clock is BUSCLK
    * Motorola 4-wire frame format
    * Phase bit is cleared, data captured on first clock edge transition (SPH = 0)
    * Frame size is 8 bits
    * Bit order is MSB
    * RX FIFO level at >= 1 entries
    * TX FIFO level at FIFO empty
    * No interrupts enabled by default
* **Custom**:
    * Allows custom configuration.`,
                hidden      : false,
                default     : "CUSTOM",
                options     : [
                    {name: "CONFIG_PROFILE_1", displayName: "Controller 4-Wire Mode at Maximum Frequency"},
                    {name: "CONFIG_PROFILE_2", displayName: "Controller 3-Wire Mode at 1 MHZ"},
                    {name: "CONFIG_PROFILE_3", displayName: "Peripheral 4-Wire Mode"},
                    {name: "CUSTOM", displayName: "Custom"},
                ],
                onChange    : onChangeSPIProfile,
            },
        ],
    },
]

/************************* Profiles functions *******************************/
function onChangeSPIProfile(inst, ui) {
    if (inst.profile != "CUSTOM")
    {
        let selectedProfileArray = profilesSPI.filter(obj =>
                                        {return obj.name === inst.profile});
        if (selectedProfileArray.length != 0)
        {
            const selectedProfile = Object.assign({}, selectedProfileArray[0]);
            //selectedProfile = selectedProfile[0];
            delete selectedProfile.name;
            Object.assign(inst, selectedProfile)
        }
        updateGUIbasedonConfig(inst, ui);
    }
}

function updateGUIbasedonConfig(inst, ui)
{
    updateGUIChangeMode(inst, ui)
    onFrameFormatEnable(inst, ui)
    onParityEnable(inst, ui)
}

/* Functions that update GUI based on Configuration */
function updateGUIChangeMode(inst, ui)
{
    if (inst.mode == "DL_SPI_MODE_CONTROLLER")
    {
        /* Reveal Controller specific functions */
        ui["delayedSampling"].hidden = false
        ui["delayedSamplingCalc"].hidden = false
        ui["enableInternalLoopback"].hidden = false
        ui["targetBitRate"].hidden = false
        ui["calculatedBitRate"].hidden = false
        ui["calculatedError"].hidden = false

        /* Hide Peripheral specific functions */
        ui["clearRXCounterOnCSIdle"].hidden = true
        ui["rxTimeoutValue"].hidden = true
        ui["rxTimeoutValueCalc"].hidden = true
    }
    else if (inst.mode == "DL_SPI_MODE_PERIPHERAL")
    {
        /* Hide Controller specific functions */
        ui["delayedSampling"].hidden = true
        ui["delayedSamplingCalc"].hidden = true

        ui["enableInternalLoopback"].hidden = true
        ui["targetBitRate"].hidden = true
        ui["calculatedBitRate"].hidden = true
        ui["calculatedError"].hidden = true

        /* Reveal Peripheral specific functions */
        ui["clearRXCounterOnCSIdle"].hidden = false
        ui["rxTimeoutValue"].hidden = false
        ui["rxTimeoutValueCalc"].hidden = false
    }
}

/* When target baud rate is changed, set the calculated baud rate back to 0 */
function updateGUIbasicBitRateCalc(inst, ui) {
    inst.calculatedBitRate = 0;
}


function onChangeSetCustomProfile(inst,ui){
    inst.profile = "CUSTOM";
    updateGUIbasedonConfig(inst, ui);
}

function onFrameFormatEnable(inst, ui){

    if (inst.mode == "DL_SPI_MODE_CONTROLLER") {
        if((inst.frameFormat == "MOTO4") || (inst.frameFormat == "MOTO3")){
            ui["polarity"].hidden = false
            ui["phase"].hidden = false
        }
        else {
            ui["polarity"].hidden = true
            ui["phase"].hidden = true
        }
    }
}

function onParityEnable(inst, ui){
    if (inst.parity != "DL_SPI_PARITY_NONE") {
        ui["parityDirection"].hidden = false
    }
    else
    {
        ui["parityDirection"].hidden = true
    }
}

/******************** BASIC CONFIGURATIONS *************************/
config = config.concat([
    {
        name: "GROUP_BASIC",
        displayName: "Basic Configuration",
        description: "",
        longDescription:
`Basic SPI options allow configuration of the most common options to enable
basic communication and configure the serial interface.
`,
        collapsed: false,
        config: [
        {
            name: "GROUP_INIT",
            displayName: "SPI Initialization Configuration",
            description: "",
            longDescription: "Initializes SPI for selected operation",
            collapsed: false,
            config: [
                    {
                        name        : "mode",
                        displayName : "Mode Select",
                        description : 'Enables SPI Controller Mode',
                        hidden      : false,
                        default     : "DL_SPI_MODE_CONTROLLER",
                        options     : spiConfigOptions.DL_SPI_MODE,
                        onChange : onChangeEnableController,
                    },
                    {
                        name: "GROUP_BASIC_CLOCK_CONFIG",
                        displayName: "Clock Configuration",
                        description: "",
                        collapsed: true,
                        config: [
                        {
                            name        : "spiClkSrc",
                            displayName : "Clock Source",
                            description : 'Clock source selection',
                            hidden      : false,
                            default     : "DL_SPI_CLOCK_BUSCLK",
                            options     : spiConfigOptions.DL_SPI_CLOCK,
                            getValue: (inst) => {
                                return "DL_SPI_CLOCK_BUSCLK";
                            }
                        },
                        {
                            name        : "spiClkDiv",
                            displayName : "Clock Divider",
                            description : 'Clock divider selection',
                            default     : "DL_SPI_CLOCK_DIVIDE_RATIO_1",
                            options     : spiConfigOptions.DL_SPI_CLOCK_DIVIDE_RATIO,
                            onChange    : onChangeSetCustomProfile,
                        },
                        {
                            name        : "basicClockSourceCalculated",
                            displayName : "Calculated Clock Source",
                            description : 'Calculated SPI Clock Source in Hz',
                            hidden      : false,
                            getValue    : (inst) => {
                                let freq = getSPIClockSourceFreq(inst);
                                return (common.getUnitPrefix(freq)).str+"Hz";
                            },
                            default     : "0 Hz",
                        },
                    ]
                },
                    {
                        name        : "targetBitRate",
                        displayName : "Target Bit Rate (Hz)",
                        description : 'The target bit rate in Hz for the serial output clock',
                        longDescription:`
The SPI includes a programmable bit rate clock divider and prescaler to generate the serial output clock.\n
The bit rates are supported up to the input clock divided by 2.
The input clock selection depends on the specific device.`,
                        hidden      : false,
                        default     : 8000000,
                        range       : [0, 32000000],
                        onChange    : onChangeBasicBitRateCalc
                    },
                    {
                        name        : "calculatedBitRate",
                        displayName : "Calculated Bit Rate",
                        description : 'The calculated bit rate in Hz',
                        longDescription:`
This setting shows the closest calculated bit rates based on the target bit rate.\n
The next available options are shown in drop-down for convenience purposes
and can be selected if needed.\n
The serial bit rate is derived by dividing down the input clock. \n
First, the clock is divided by a ratio selected by the clock divider. The clock
is further divided by a value from 1 to 1024, which is 1 + SCR, where SCR is the
serial clock divider ratio value programmed in the CLKCTL.SCR register.\n
The equation below defines the frequency of the output clock:\n
        bitRate = (spiClock) / ((1 + SCR) * 2)\n
The factor of two (*2) is set by CLKDIV and the input clock must be at least
2 times faster than SPI output clock.\n
Givven the SPI clock and the Target Bit Rate, the SCR can be calculated with the
following equation:\n
        SCR = (spiClock) / (2 * bitRate)) - 1)
`,
                        hidden      : false,
                        options    : (inst) => getValueBitRateCalc(inst),
                        default     : 0
                    },
                    {
                        name        : "scr", /* Used internally for code gen */
                        displayName : "SCR",
                        description : 'The scr',
                        hidden      : true,
                        getValue    : (inst) => getSCR(inst),
                        default     : 0
                    },
                    {
                        name        : "calculatedBitRateNum", /* Used internally for code gen */
                        displayName : "Calculated Bit Rate",
                        description : 'The calculated bit rate in Hz',
                        hidden      : true,
                        getValue    : (inst) => parseFloat(getSelectedBitRateCalc(inst).toFixed(2)),
                        default     : 0
                    },
                    {
                        name        : "calculatedError",
                        displayName : "Calculated Error (%)",
                        description : 'The calculated error percentage',
                        longDescription: `
This shows the calculated baud rate error percentage.\n
This is calculated by:\n
        error = (calculatedBitRate - targetBitRate) / (targetBitRate * 100)\n
`,
                        hidden      : false,
                        getValue    : (inst) => getErrorCalc(inst),
                        default     : 0
                    },
                    /* DL_SPI_setFrameFormat */
                    {
                        name: "frameFormat",
                        displayName: "Frame Format",
                        description: "The protocol format for the SPI mode",
                        longDescription: `
The supported options are: Motorola 4-wire, Motorola 3-wire (No CS, PICO/POCI separate), and Texas Instruments
Synchronous.\n
__Motorola SPI Frame Format:__\n
The Motorola SPI interface is a 4-wire interface where the CS signal behaves
as a peripheral select. In the 3-wire mode the CS signals is not required and
the module behaves as if always selected. The main feature of the Motorola SPI
format is that the inactive state and phase of the SCLK signal can be programmed
through the clock polarity (SPO) and phase (SPH) bits.\n
Note: Unlike industry-standard 3-wire SPI (which combines MOSI/MISO into a single half-duplex DATA line with
CLK and CS), this device's Motorola 3-wire mode only omits the CS signal -- PICO and POCI remain separate,
independent lines. The module behaves as if always selected when CS is omitted. See TRM section 25.2.4.1 for
details.\n

 __Texas Instruments Synchronous:__\n
SCLK and CS are forced low and the transmit data line PICO is put in tristate whenever the SPI is idle. When
the bottom entry of the TX FIFO contains data, CS is pulsed high for one SCLK period. The transmitted value
is also transferred from the TX FIFO to the serial shift register of the transmit logic. On the next rising edge of
SCLK, the MSB of the 4- to 16-bit data frame is shifted out on the PICO pin. Likewise, the MSB of the received
data is shifted onto the POCI pin by the off-chip serial peripheral device. Both the SPI and the off-chip serial
peripheral device then clock each data bit into their serial shifter on each falling edge of SCLK. The received
data is transferred from the serial shifter to the RX FIFO on the first rising edge of SCLK after the least significant
bit (LSB) is latched.\n
The serial clock (SCLK) is held inactive while the SPI is idle and SCLK transitions at the programmed frequency
only during active transmission or reception of data. The IDLE state of SCLK provides a receive time-out
indication that occurs when the RX FIFO still contains data after a time-out period.\n
`,
                        hidden      : false,
                        default: "MOTO4",
                        options: [
                            { name: "MOTO4", displayName: "Motorola 4-wire" },
                            { name: "MOTO3", displayName: "Motorola 3-wire (No CS, PICO/POCI separate)" },
                            { name: "TI_SYNC", displayName: "TI Synchronous" },
                        ],
                        onChange :  onChangeFrameFormat,
                    },
                    {
                        name: "polarity",
                        displayName: "Clock Polarity",
                        description: "The clock polarity",
                        longDescription: `
The clock polarity (SPO) is used when data is not being transferred. It is only used in the
Motorola 4-wire or Motorola 3-wire modes.\n
* Low (SPO = 0): Peripheral produces a steady state LOW value on the CLKOUT pin when data is not being transferred.\n
* High (SPO = 1): Peripheral produces a steady state HIGH value on the CLKOUT pin when data is not being transferred.\n
`,
                        default: "0",
                        options: [
                            { name: "0", displayName: "Low" },
                            { name: "1", displayName: "High" },
                        ]
                    },
                    {
                        name: "phase",
                        displayName: "Phase",
                        description: "The clock phase",
                        longDescription: `
The clock phase (SPH) selects the clock edge that captures data and enables it to change state. It has the
most impact on the first bit transmitted by either permitting or not permitting a clock transition before the first data
capture edge. It is only used in the Motorola 4-wire or Motorola 3-wire modes.\n
* Data captured on the first clock edge transition (SPH = 0).\n
* Data captured on the second clock edge transition (SPH = 1).\n
`,
                        hidden      : false,
                        default: "0",
                        options: [
                            { name: "0", displayName: "Data captured on first clock edge" },
                            { name: "1", displayName: "Data captured on second clock edge" },
                        ]
                    },
                    /* DL_SPI_setDataSize */
                    {
                        name: "dataSize",
                        displayName: "Frame Size (bits)",
                        description: "The bit length of each frame",
                        longDescription: `
The bit length per transfer is defined between 4-16 bits for Controller mode and 7-16 bits for Peripheral mode.\n
A transfer will be triggered with writing to the TX buffer register. The data write needs to have at least the number
of bits of the transfer. For example, if only a byte is written to the TX buffer but the length of the transfer is > 8,
then the missing bits will be filled with 0s.\n
On the receive path the received data will be moved to the RXFIFO or RX buffer after the number of bit defined
have been received.
`,
                        hidden      : false,
                        default: "DL_SPI_DATA_SIZE_8",
                        options: spiConfigOptions.DL_SPI_DATA_SIZE,
                    },
                    /* DL_SPI_setBitOrder */
                    {
                        name: "bitOrder",
                        displayName: "Bit Order",
                        description: "The bit order",
                        longDescription: `
Defines the direction of the data input and output with MSB or LSB first.\n
If the parity is enabled the parity bits is always received as last bit.
`,
                        hidden      : false,
                        default: "DL_SPI_BIT_ORDER_MSB_FIRST",
                        options: spiConfigOptions.DL_SPI_BIT_ORDER
                    }
                ]
            },
        ],

    }
])

/******************** Basic OnChange functions *************************/
function onChangeEnableController(inst, ui) {
    updateGUIChangeMode(inst, ui);
    onChangeSetCustomProfile(inst, ui);
}

function onChangeBasicBitRateCalc(inst, ui)
{
    updateGUIbasicBitRateCalc(inst, ui);
    onChangeSetCustomProfile(inst, ui);
}

function onChangeFrameFormat(inst, ui)
{
    onFrameFormatEnable(inst,ui);
    onChangeSetCustomProfile(inst, ui);
}

function onChangeParity(inst, ui)
{
    onParityEnable(inst,ui);
    onChangeSetCustomProfile(inst, ui);
}

/******************** Advanced CONFIGURATIONS *************************/
config = config.concat([
    {
        name: "GROUP_ADVANCED",
        displayName: "Advanced Configuration",
        description: "",
        longDescription: "",
        collapsed: true,
        config: [
            {
                name: "parity",
                displayName: "Parity",
                description: "The type of parity to enable and use for both receive and transmit directions.",
                longDescription: `
Selected parity configuration will be applied for both receive and transmit directions. To only configure parity
When parity check is enabled, an additional bit as parity bit is received and the parity of the
data is calculated and with the received data evaluated. The last bit will be used
as parity to evaluate the integrity of the previous bits.\n
The parity mode can be selected as even or odd.
When detecting a fault, the interrupt flag PER is set (to mark the data as invalid).
`,
                hidden      : false,
                default: "DL_SPI_PARITY_NONE",
                options: spiConfigOptions.DL_SPI_PARITY,
                onChange : onChangeParity,
            },
            {
                name        : "parityDirection",
                displayName : "Parity Direction",
                description : 'Select whether parity is enabled for Transmit only, Receive only, or Transmit and Receive.',
                hidden      : true,
                default     : "TX_RX",
                options     : [
                    {name: "TX_RX", displayName: "Transmit and Receive"},
                    {name: "TX", displayName: "Transmit only"},
                    {name: "RX", displayName: "Receive only"},
                ],
                onChange : onChangeSetCustomProfile,
            },
            /* DL_SPI_setRXFIFOThreshold */
            {
                name        : "rxFifoThreshold",
                displayName : "RX FIFO Threshold Level",
                description : 'The RX FIFO threshold level for when the interrupt triggers',
                default     : "DL_SPI_RX_FIFO_LEVEL_1_2_FULL",
                options     : spiConfigOptions.DL_SPI_RX_FIFO_LEVEL,
                onChange : onChangeSetCustomProfile,
            },
            /* DL_SPI_setTXFIFOThreshold */
            {
                name        : "txFifoThreshold",
                displayName : "TX FIFO Threshold Level",
                description : 'The TX FIFO interrupt threshold level',
                default     : "DL_SPI_TX_FIFO_LEVEL_1_2_EMPTY",
                options     : spiConfigOptions.DL_SPI_TX_FIFO_LEVEL,
                onChange : onChangeSetCustomProfile,
            },
            {
                name        : "direction",
                displayName : "Communication Direction",
                description : 'Select the direction for communication. This affects which pins are available in the PinMux section.',
                default     : "PICO_POCI",
                options     : [
                    {name: "PICO_POCI", displayName: "PICO and POCI"},
                    {name: "PICO", displayName: "PICO only"},
                    {name: "POCI", displayName: "POCI only"},
                ],
                onChange : onChangeSetCustomProfile,
            },
            /****** Start of CONTROLLER ADVANCED CONFIGURATION *******/
            {
                name: "advancedControllerConfig",
                displayName: "SPI Controller Advanced Configuration",
                longDescription: "",
                collapsed: false,
                config: [
                    /* DL_SPI_enableLoopbackMode */
                    {
                        name        : "enableInternalLoopback",
                        displayName : "Enable Internal Loopback",
                        description : 'Enables internal loopback mode',
                        longDescription: `
        In loopback mode, data transmitted on the TXD output is received on the RXD input.\n
        Data received on the RXD IO pin will be ignored when loopback is enabled.\n
        `,
                        hidden      : false,
                        default     : false,
                        onChange : onChangeSetCustomProfile,
                    },
                    /* DL_SPI_setDelayedSampling */
                    {
                        name        : "delayedSampling",
                        displayName : "Delayed Data Sampling Counts",
                        description : 'Set the count in clock steps for delayed data sampling',
                        longDescription: `
When due to run time conditions the input data arrives with some additional delay at the POCI pin and the
following input data sampling stage, the previous data would be sampled at the sampling clock edge. To
compensate that a delayed sampling can be set. The delay is adjusted in steps of SPI input clock steps.\n
The maximum allowed delay should not exceed the length of one data frame.
`,
                        hidden      : false,
                        default     : 0,
                        range : [0,15],
                        isInteger : true,
                        onChange : onChangeSetCustomProfile,
                    },
                    {
                        name        : "delayedSamplingCalc",
                        displayName : "Calculated Delayed Sampling",
                        description : 'Calculated time for delayed data sampling',
                        hidden      : false,
                        default     : "0s",
                        getValue    : (inst) => (common.getUnitPrefix((getDelayedSamplingCalc(inst))).str+'s'),
                    },
                ]
            }, /****** End  of CONTROLLER ADVANCED CONFIGURATION *******/
            /****** Start of PERIPHERAL ADVANCED CONFIGURATION *******/
            {
                name: "advancedPeripheralConfig",
                displayName: "SPI Peripheral Advanced Configuration",
                longDescription: "",
                collapsed: false,
                config: [
                    /* DL_SPI_enablePeripheralAlignDataOnChipSelect */
                    {
                        name        : "clearRXCounterOnCSIdle",
                        displayName : "Enable Clear Shift Ctr On CS Idle",
                        hidden      : true,
                        description : 'Enable clearing the shift counter when the CS signal is idle',
                        longDescription: `
When enabled, the shift counter on CS idle is cleared automatically when CS gets set
inactive. This helps the peripheral to synchronize again on the controller in case of a disturbance or glitch on the
clock line or during initialization.\n
This is relevant only in the peripheral mode.`,
                        default     : false,
                        onChange : onChangeSetCustomProfile,
                    },
                    /* DL_SPI_setRXInterruptTimeout*/
                    {
                        name        : "rxTimeoutValue",
                        displayName : "RX Timeout Interrupt Counts",
                        description : 'Defines the number of Clock Cycles before after which the Receive Timeout flag RTOUT is set.',
                        hidden      : true,
                        default     : 0,
                        range : [0,15],
                        isInteger : true,
                        onChange : onChangeSetCustomProfile,
                    },

                    {
                        name        : "rxTimeoutValueCalc",
                        displayName : "Calculated RX Timeout interrupt",
                        description : 'Calculated timeout for the RX Timeout Interrupt',
                        hidden      : true,
                        default     : "0s",
                        getValue    : (inst) => (common.getUnitPrefix((getRXTimeoutCalc(inst))).str+'s'),
                    },
                ]
            }, /****** End  of PERIPHERAL ADVANCED CONFIGURATION *******/
        ]
    },
]);

/******************** INTERRUPT and DMA CONFIGURATION *************************/
config = config.concat([
    {
        name: "GROUP_INTERRUPTS",
        displayName: "Interrupt Configuration",
        longDescription: "This section allows enabling/disabling SPI interrupts",
        collapsed: true,
        config: [
            /* DL_SPI_enableInterrupt */
            {
                name        : "enabledInterrupts",
                displayName : "Enable Interrupts",
                description : 'Enable SPI interrupt',
                default     : [],
                options     : getIntOptions,
                onChange    : (inst, ui) => {
                    onChangeSetCustomProfile(inst, ui);
                }
            },
            {
                name        : "registerInterrupt",
                displayName : "Register Interrupt In The Core",
                default     : false
            },
        ]
    },
    {
        name: "GROUP_DMA",
        displayName: "DMA Configuration",
        longDescription: `
This section allows configuring DMA Event triggers.\n
The SPI module can set trigger conditions for the DMA through receive or
transmit events. \n
When the DMA functionality is enabled, the SPI asserts a DMA request
when the configured receive or transmit trigger condition occurs. \n
`,
        collapsed: true,
        config: [
            /* DL_SPI_enableDMAReceiveEvent */
            {
                name        : "enabledDMAEvent1Triggers",
                displayName : "Configure DMA Event 1 Triggers",
                description : 'Configure the SPI interrupts to use as triggers for the DMA RX event',
                hidden      : false,
                default     : "None",
                options     : dmaEvt1Options,
                onChange    : (inst,ui) => {
                    ui.enableDMAEvent1.hidden = (inst.enabledDMAEvent1Triggers == "None");
                    onChangeSetCustomProfile(inst,ui);
                },
            },
            {
                name        : "enableDMAEvent1",
                displayName : "Enable DMA Event 1 Trigger",
                longDescription: `Only one DMA receive trigger can be enabled
                at the same time. If left unchecked, the module-specific enable
                DMA API should be called in the application code.`,
                hidden      : true,
                default     : true,
                onChange    : onChangeSetCustomProfile,
            },
            /* DL_SPI_enableDMATransmitEvent */
            {
                name        : "enabledDMAEvent2Triggers",
                displayName : "Configure DMA Event 2 Trigger",
                description : 'Configure the SPI interrupt to use as triggers for the DMA TX event',
                hidden      : false,
                default     : "None",
                options     : dmaEvt2Options,
                onChange    : (inst,ui) => {
                    ui.enableDMAEvent2.hidden = (inst.enabledDMAEvent1Triggers == "None");
                    onChangeSetCustomProfile(inst,ui);
                },
            },
            {
                name        : "enableDMAEvent2",
                displayName : "Enable DMA Event 2 Trigger",
                longDescription: `If left unchecked, the module-specific enable
                DMA API should be called in the application code.`,
                hidden      : true,
                default     : true,
                onChange    : onChangeSetCustomProfile,
            },
        ]
    },
])

/* Add Pinmux Peripheral Configuration group */
config = config.concat(common.getGPIOGroupConfig());

/************************* General functions **********************************/
/*
 *  ======== getSPIClockSourceFreq ========
 *  Get the SPI Clock source frequency in Hz
 *
 */
function getSPIClockSourceFreq(inst) {
    let spiClockFreq = common.getBUSCLKFreq("SPI");

    spiClockFreq = spiClockFreq / inst.spiClkDiv.slice(-1);

    return spiClockFreq;
}

/*
 *  ======== getValueBitRateCalc ========
 *  Calculate the actual SPI bit rate based on clock source
 *  This is used for displaying to inst.calculatedBitRate
 */
function getValueBitRateCalc(inst) {
    let clockFreq;
    let bitRate;
    let scr;
    let calcBitRate;
    let bitArray = [];

    bitRate = inst.targetBitRate;
    clockFreq = getSPIClockSourceFreq(inst);

    scr = (Math.round(clockFreq / (2*bitRate)) - 1);

    calcBitRate = clockFreq / ((1 + scr)*2);
    bitArray.push({name: 0, displayName: calcBitRate.toFixed(2)});

    if(scr - 1 > 0)
    {
        calcBitRate = clockFreq / ((1 + (scr-1))*2);
        bitArray.push({name: -1, displayName: calcBitRate.toFixed(2)});
    }

    if ((scr + 1) < 500)
    {
        calcBitRate = clockFreq / ((1 + (scr+1))*2);
        bitArray.push({name: 1, displayName: calcBitRate.toFixed(2)});
    }

    return bitArray;
}

/*
 *  ======== getSelectedBitRateCalc ========
 * Calculate the SPI bit rate values using the offset from the option that the
 * user selects in inst.calculatedBitRate.
 * This is used for the error calculation in inst.calculatedError
 *
 */
function getSelectedBitRateCalc(inst) {
    let clockFreq;
    let bitRate;
    let scr;
    let calcBitRate;
    let scrOffset;

    bitRate = inst.targetBitRate;
    clockFreq = getSPIClockSourceFreq(inst);

    scr = (Math.round(clockFreq / (2*bitRate)) - 1);
    scrOffset = inst.calculatedBitRate; /* This gets the offset */
    scr = scr + scrOffset;

    calcBitRate = clockFreq / ((1 + scr)*2);

    return calcBitRate;
}

function getSCR(inst) {
    let clockFreq;
    let bitRate;
    let scr;
    let scrOffset;

    bitRate = inst.targetBitRate;
    clockFreq = getSPIClockSourceFreq(inst);

    scr = (Math.round(clockFreq / (2*bitRate)) - 1);
    scrOffset = inst.calculatedBitRate; /* This gets the offset */
    scr = scr + scrOffset;

    return scr;
}

/*
 *  ======== getErrorCalc ========
 *  Calculate the SPI baud error percentage
 *
 */
function getErrorCalc(inst) {
    let error;
    let calcBItRate = getSelectedBitRateCalc(inst);

    error = ((calcBItRate - inst.targetBitRate) / inst.targetBitRate * 100).toFixed(4);

    return parseFloat(Math.abs(error));
}

function getRXTimeoutCalc(inst) {
    let sourceClkFreq;
    let timeout;

    sourceClkFreq = getSPIClockSourceFreq(inst);

    timeout = (inst.rxTimeoutValue) / sourceClkFreq;

    return timeout;
}

function getDelayedSamplingCalc(inst) {
    let sourceClkFreq;
    let delay;

    sourceClkFreq = getSPIClockSourceFreq(inst);

    delay = (inst.delayedSampling) / sourceClkFreq;

    return delay;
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
    let sclk = {
        name              : "sclkPin",  /* config script name */
        displayName       : "SPI SCLK (Clock)", /* GUI name */
        interfaceNames    : ["RX_SCL_SCLK"]   /* pinmux tool name */
    };

    let mosi = {
        name              : "mosiPin",
        displayName       : "SPI PICO (Peripheral In, Controller Out)",
        interfaceNames    : ["TX_SDA_PICO"]
    };
    let miso = {
        name              : "misoPin",
        displayName       : "SPI POCI (Peripheral Out, Controller In)",
        interfaceNames    : ["RTS_POCI"]
    };

    let cs0 = {
        name              : "cs0Pin",
        displayName       : "SPI CS0 (Chip Select 0)",
        interfaceNames    : ["CTS_CS0"]
    };

    let resources = [];

    resources.push(sclk);

    switch(inst.direction) {
        case 'PICO_POCI':
            resources.push(mosi);
            resources.push(miso);
            break;
        case 'POCI':
            resources.push(miso);
            break;
        case 'PICO':
            resources.push(mosi);
            break;
    }

    if (inst.frameFormat == "MOTO4" || inst.frameFormat == "TI_SYNC")
    {
        resources.push(cs0);
    }

    let spi = {
        name          : "peripheral",
        displayName   : "SPI Peripheral",
        interfaceName : "UCx",
        resources     : resources,
        // TBD: remove signal types if not needed
        filter        : common.spiInstanceFilter,
        signalTypes   : {
            sclkPin     : ['RX_SCL_SCLK'],
            mosiPin     : ['TX_SDA_PICO'],
            misoPin     : ['RTS_POCI'],
            cs0Pin      : ['CTS_CS0'],
        }
    };
    return [spi];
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
                group       : "GROUP_INTERRUPTS",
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
    let sclkConfig, picoConfig, pociConfig, cs0Config;
    sclkConfig = true;

    switch(inst.direction) {
        case 'PICO_POCI':
            picoConfig = true;
            pociConfig = true;
            break;
        case 'POCI':
            pociConfig = true;
            break;
        case 'PICO':
            picoConfig = true;
            break;
    }

    if (inst.frameFormat == "MOTO4" || inst.frameFormat == "TI_SYNC")
    {
        cs0Config = true;
    }

    /* SCLK */
    /* SCLK pin does not support output inversion */
    common.pushGPIOConfigInstHideOutInv(inst, components,   sclkConfig,    "sclkPin",
    "SCLK", "SPI SCLK (Clock)",
    ((inst.mode == "DL_SPI_MODE_PERIPHERAL") ? "INPUT" : "OUTPUT"));
    /* PICO */
    common.pushGPIOConfigInst(inst, components,   picoConfig,    "mosiPin",
    "PICO", "SPI PICO (Peripheral In, Controller Out)",
    ((inst.mode == "DL_SPI_MODE_PERIPHERAL") ? "INPUT" : "OUTPUT"));
    /* POCI */
    /* POCI pin does not support output inversion */
    common.pushGPIOConfigInstHideOutInv(inst, components,   pociConfig,    "misoPin",
    "POCI", "SPI POCI (Peripheral Out, Controller In)",
    ((inst.mode == "DL_SPI_MODE_CONTROLLER") ? "INPUT" : "OUTPUT"));
    /* CS0 */
    common.pushGPIOConfigInst(inst, components,   cs0Config,    "cs0Pin",
    ((inst.mode == "DL_SPI_MODE_CONTROLLER") ? "CS0" : "CS"), "SPI CS0 (Chip Select 0)",
    ((inst.mode == "DL_SPI_MODE_PERIPHERAL") ? "INPUT" : "OUTPUT"));

    return components
}

/*
 *  ===================== SPI MODULE ===========================
 *  Define the SPI properties and methods
 */
let spi_module = {
    displayName: "SPI",
    description: "SPI Module",
    //TBD: Add long description with image
    defaultInstanceName: "APP_SPI_",
    config: config,

    pinmuxRequirements: pinmuxRequirements,

    //TBD: Add filterHardware, validate, _getPinResources

    modules: common.autoForceModules(["config", "sysctl"]),
    moduleInstances: moduleInstances,

    /* override device-specific templates */
    templates: {
        configc: "/drivers/spi/"+soc.getDriverVer("spi")+"/dl_spi_config.c.xdt",
        configh: "/drivers/spi/"+soc.getDriverVer("spi")+"/dl_spi_config.h.xdt",
        Call: true,
        Reset: true,
        Power: true,
        Pinmux: true,
        Function: true,
    },

    maxInstances: common.getInstanceList("UC").map(x=>({name:x})).filter(x=> common.spiInstanceFilter(x)).length
};

exports = spi_module;