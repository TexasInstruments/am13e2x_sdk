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
 *  ======== UART.js ========
 */

"use strict";

let common = system.getScript("/common");
let soc = system.getScript(`/soc/${common.getSocName()}/drivers`);
let uartCommon = system.getScript("/drivers/uart/"+soc.getDriverVer("uart")+"/uart_common.syscfg.js");
let uartConfigOptions = system.getScript("/driverlib/device_driverlib_peripherals/"+common.getSocName()+"/dl_unicommuart.js");

/* PROFILES CONFIGURATION */
let defaultDMAConfig = {
    enabledDMARXTriggers : "None",
    enabledDMATXTriggers : "None",
    enableDMARX : false,
    enableDMATX : false,
}
let configProfile1 = {
    name            : "CONFIG_PROFILE_1", /* INT_LOOPBACK_115200_BAUD */
    targetBaudRate  : 115200,
    calculatedBaudRate : 0,
    ovsRate         : "DL_UART_OVERSAMPLING_RATE_16X",
    wordLength      : "DL_UART_WORD_LENGTH_8_BITS",
    parity          : "DL_UART_PARITY_NONE",
    stopBits        : "DL_UART_STOP_BITS_ONE",
    flowControl     : "DL_UART_FLOW_CONTROL_NONE",
    enableFIFO      : true,
    rxFifoThreshold : "DL_UART_RX_FIFO_LEVEL_NOT_EMPTY",
    rxTimeoutValue  : 0,
    enableInternalLoopback : true,
    enableMajorityVoting : false,
    enableMSBFirst : false,
    enabledInterrupts : [],
};
configProfile1 = {...configProfile1, ...defaultDMAConfig};

let configProfile2 = {
    name            : "CONFIG_PROFILE_2", /* 9600_BAUD  */
    targetBaudRate  : 9600,
    calculatedBaudRate : 0,
    ovsRate         : "DL_UART_OVERSAMPLING_RATE_16X",
    wordLength      : "DL_UART_WORD_LENGTH_8_BITS",
    parity          : "DL_UART_PARITY_NONE",
    stopBits        : "DL_UART_STOP_BITS_ONE",
    flowControl     : "DL_UART_FLOW_CONTROL_NONE",
    enableFIFO      : true,
    rxFifoThreshold : "DL_UART_RX_FIFO_LEVEL_NOT_EMPTY",
    rxTimeoutValue  : 0,
    enableInternalLoopback : false,
    enableMajorityVoting : false,
    enableMSBFirst : false,
    enabledInterrupts : [],
};
configProfile2 = {...configProfile2, ...defaultDMAConfig};

let configProfile3 = {
    name            : "CONFIG_PROFILE_3", /* 1 MHZ, HW Flow Control */
    targetBaudRate  : 1000000,
    calculatedBaudRate : 0,
    ovsRate         : "DL_UART_OVERSAMPLING_RATE_16X",
    wordLength      : "DL_UART_WORD_LENGTH_8_BITS",
    parity          : "DL_UART_PARITY_NONE",
    stopBits        : "DL_UART_STOP_BITS_ONE",
    flowControl     : "DL_UART_FLOW_CONTROL_RTS_CTS",
    enableFIFO      : true,
    rxFifoThreshold : "DL_UART_RX_FIFO_LEVEL_3_4_FULL",
    rxTimeoutValue  : 15,
    enableInternalLoopback : false,
    enableMajorityVoting : false,
    enableMSBFirst : false,
    enabledInterrupts : [],
};
configProfile3 = {...configProfile3, ...defaultDMAConfig};

const profilesUART = [
configProfile1,
configProfile2,
configProfile3,
];

let config = [
    common.addNameConfig("UART", "dl"),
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
                displayName : "UART Profiles",
                description : 'Pre-defined profiles for typical UART configurations',
                longDescription: `
The Quick Profile Options are:
* **115200 baud Internal Loopback Mode using BUSCLK**:
    * Normal UART mode
    * 115200 baud
    * 8N1
    * Uses BUSCLK/1 (can be used in SLEEP mode).
    * Internal loopback mode enabled
    * RX FIFO level at >=1 entry.
    * TX FIFO level at <= 2 entries.
    * No interrupts enabled by default.
* **9600 baud using BUSCLK**:
    * Normal UART mode
    * 9600 baud
    * 8N1
    * Uses BUSCLK/1 (can be used in SLEEP/STOP/STANDBY modes).
    * RX FIFO level at >=1 entry.
    * TX FIFO level at <= 2 entries.
    * No interrupts enabled by default.
* **1 Mbaud using BUSCLK with HW Flow Control**:
    * Normal UART mode
    * 1 Mbaud
    * 8N1
    * Uses BUSCLK/1 (can be used in SLEEP mode).
    * Enabled HW Flow Control
    * RX FIFO level at >=3 entries.
    * TX FIFO level at <= 2 entries.
    * RX timeout set to ~468ns
    * No interrupts enabled by default.
* **Custom**:
    * Allows custom configuration.`,
                hidden      : false,
                default     : "CUSTOM",
                options     : [
                    {name: "CONFIG_PROFILE_1", displayName: "115200 baud Internal Loopback Mode using BUSCLK"},
                    {name: "CONFIG_PROFILE_2", displayName: "9600 baud using BUSCLK"},
                    {name: "CONFIG_PROFILE_3", displayName: "1 Mbaud using BUSCLK with HW Flow Control"},
                    {name: "CUSTOM", displayName: "Custom"},
                ],
                onChange    : onChangeUARTProfile,
            },
        ],
    },
]

/************************* Profile functions *******************************/
/*
 *  ======== onChangeUARTProfile ========
 *  Called when UART Profile is changed.
 *  Pre-configures UART according to profiles
 *
 */
function onChangeUARTProfile(inst, ui) {
    if (inst.profile != "CUSTOM")
    {
        let selectedProfileArray = profilesUART.filter(obj =>
                                        {return obj.name === inst.profile});
        if (selectedProfileArray.length != 0)
        {
            const selectedProfile = Object.assign({}, selectedProfileArray[0]);
            delete selectedProfile.name;
            Object.assign(inst, selectedProfile)
        }
       uartCommon.updateGUIbasedonConfig(inst, ui)
    }
}

function onChangeSetCustomProfile(inst,ui){
    inst.profile = "CUSTOM";
}

/******************** BASIC CONFIGURATIONS *************************/
config = config.concat([
    {
        name: "GROUP_BASIC",
        displayName: "Basic Configuration",
        description: "",
        longDescription:
`Basic UART options allow configuration of the most common options to enable
basic communication and configure the serial interface.
`,
        collapsed: false,
        config: uartCommon.getBasicConfig(),

    }
])

/******************** Advanced CONFIGURATION *************************/
config = config.concat([
    {
        name: "GROUP_ADVANCED",
        displayName: "Advanced Configuration",
        description: "",
        longDescription: "",
        collapsed: true,
        config: uartCommon.getAdvancedConfigUART(),
    },
]);

/******************** INTERRUPT and DMA CONFIGURATION *************************/
config = config.concat([
    {
        name: "GROUP_INTERRUPTS",
        displayName: "Interrupt Configuration",
        longDescription: "This section allows enabling/disabling UART interrupts",
        collapsed: true,
        config:[
            {
                name        : "enabledInterrupts",
                displayName : "Enable Interrupts",
                description : 'Enable UART interrupt',
                default     : [],
                options     : getIntOptions,
                onChange    : onChangeInt
            },
            {
                name        : "registerInterrupt",
                displayName : "Register Interrupt In The Core",
                default     : false
            }
        ],
    },
    {
        name: "GROUP_DMA",
        displayName: "DMA Configuration",
        longDescription: `
This section allows configuring DMA Event triggers.\n
The UART module can set trigger conditions for the DMA through receive or
transmit events. \n
When the DMA functionality is enabled, the UART asserts a DMA request
when the configured receive or transmit trigger condition occurs. \n
`,
        collapsed: true,
        config: uartCommon.getDMAConfig()
    },
])

/* Add Pinmux Peripheral Configuration group */
config = config.concat(common.getGPIOGroupConfig());

/************************* Interrupt onChange functions *******************************/
/* onChange functions for Interrupt Configuration */

function onChangeInt(inst, ui)
{
    onChangeSetCustomProfile(inst, ui);
}

function getIntOptions(inst)
{
    return uartConfigOptions.DL_UART_INTERRUPT;
}

/*
 *  ======== validate ========
 *  Validate this inst's configuration
 *
 *  param inst       - module instance to be validated
 *  param validation - object to hold detected validation issues
 */
function validate(inst, validation)
{
    uartCommon.getValidation(inst, validation);
}

function moduleInstances(inst)
{
    let components = [];
    let txConfig, rxConfig, rtsConfig, ctsConfig = false;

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
    switch (inst.direction)
    {
        case 'DL_UART_DIRECTION_TX':
            txConfig = true;
        break;
        case 'DL_UART_DIRECTION_RX':
            rxConfig = true;
        break;
        case 'DL_UART_DIRECTION_TX_RX':
            txConfig = true;
            rxConfig = true;
        break;
    }

    switch (inst.flowControl)
    {
        case 'DL_UART_FLOW_CONTROL_RTS':
            rtsConfig = true;
        break;
        case 'DL_UART_FLOW_CONTROL_CTS':
            ctsConfig = true;
        break;
        case 'DL_UART_FLOW_CONTROL_RTS_CTS':
            rtsConfig = true;
            ctsConfig = true;
        break;
    }

    /* TX */
    common.pushGPIOConfigInst(inst, components,   txConfig,    "txPin",
    "TX", "TX Pin",
    "OUTPUT");
    /* RX */
    common.pushGPIOConfigInst(inst, components,   rxConfig,    "rxPin",
    "RX", "RX Pin",
    "INPUT");
    /* RTS */
    common.pushGPIOConfigInst(inst, components,   rtsConfig,    "rtsPin",
    "RTS", "RTS Pin",
    "OUTPUT");
    /* CTS */
    common.pushGPIOConfigInst(inst, components,   ctsConfig,    "ctsPin",
    "CTS", "CTS Pin",
    "INPUT");

    return components
}

/*
 *  ===================== UART MODULE ===========================
 *  Define the UART properties and methods
 */
let uart_module = {
    displayName: "UART",
    description: "UART Module",
    //TBD: Add long description with image
    defaultInstanceName: "APP_UART_",
    config: config,

    pinmuxRequirements: pinmuxRequirements,

    filterHardware: filterHardware,

    validate: validate,

    modules: common.autoForceModules(["config", "sysctl"]),

    /* override device-specific templates */
    templates: {
        configc: "/drivers/uart/"+soc.getDriverVer("uart")+"/dl_uart_config.c.xdt",
        configh: "/drivers/uart/"+soc.getDriverVer("uart")+"/dl_uart_config.h.xdt",
        Call: true,
        Reset: true,
        Power: true,
        Pinmux: true,
        Function: true,

    },

    _getPinResources: _getPinResources,
    moduleInstances,
    maxInstances: common.getInstanceList("UC").length
};

/*
 *  ======== _getPinResources ========
 */
function _getPinResources(inst)
{
    let pin;

    if (inst.module) {
        let modPin = "DIO" + inst.module.modulePin.$solution.devicePinName;
        modPin = modPin.match(/P\d+\.\d+/)[0];

        pin = "\nMODPIN: " + modPin;

        if (inst.$hardware && inst.$hardware.displayName) {
            pin += "\n" + inst.$hardware.displayName;
        }
    }

    return (pin);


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
    let tx = {
        name              : "txPin",  /* config script name */
        displayName       : "TX Pin", /* GUI name */
        interfaceNames    : ["TX_SDA", "TX_SDA_PICO"]   /* pinmux tool name */
    };

    let rx = {
        name              : "rxPin",
        displayName       : "RX Pin",
        interfaceNames    : ["RX_SCL", "RX_SCL_SCLK"]
    };

    let cts = {
        name              : "ctsPin",
        displayName       : "CTS Pin",
        interfaceNames    : ["CTS", "CTS_CS0"]
    };

    let rts = {
        name              : "rtsPin",
        displayName       : "RTS Pin",
        interfaceNames    : ["RTS", "RTS_POCI"]
    };

    let resources = [];

    switch (inst.direction)
    {
        case 'DL_UART_DIRECTION_TX':
            resources.push(tx);
        break;
        case 'DL_UART_DIRECTION_RX':
            resources.push(rx);
        break;
        case 'DL_UART_DIRECTION_TX_RX':
            resources.push(rx);
            resources.push(tx);
        break;
    }

    switch (inst.flowControl)
    {
        case 'DL_UART_FLOW_CONTROL_RTS':
            resources.push(rts);
        break;
        case 'DL_UART_FLOW_CONTROL_CTS':
            resources.push(cts);
        break;
        case 'DL_UART_FLOW_CONTROL_RTS_CTS':
            resources.push(rts);
            resources.push(cts);
        break;
    }

    let uart = {
        name          : "peripheral",
        displayName   : "UART Peripheral",
        interfaceName : "UCx",
        resources     : resources,
        signalTypes   : {
            txPin     : ['TX_SDA', 'TX_SDA_PICO'],
            rxPin     : ['RX_SCL', 'RX_SCL_SCLK'],
            ctsPin    : ['CTS', 'CTS_CS0'],
            rtsPin    : ['RTS', 'RTS_POCI']
        }
    };
    return [uart];
}

/*
 *  ========= filterHardware ========
 *  Check 'component' signals for compatibility with module
 *
 *  param component - hardware object describing signals and
 *                    resources they're attached to
 *  returns Boolean indicating whether or not to allow the component to
 *           be assigned to an instance's $hardware config
 */
function filterHardware(component)
{
    let modulePin;

    for (let sig in component.signals) {
        let type = component.signals[sig].type;
        if (common.typeMatches(type, ["UCx"])) modulePin = sig;
    }
    let result = modulePin ? true : false;

    return (result);
}

exports = uart_module;