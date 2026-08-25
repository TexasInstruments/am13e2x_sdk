/*
 * Copyright (c) 2026 Texas Instruments Incorporated - http://www.ti.com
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
 *  ======== crc.syscfg.js ========
 */

"use strict";

let Common = system.getScript("/common");

/************************* Profiles functions *******************************/
const profilesCRC = [
    {
        /* CRC16_AUG_CCIT */
        name                    : "CONFIG_PROFILE_1",
        polynomial              : "16_POLYNOMIAL_AUG_CCIT",
        bitReverse              : "NOT_REVERSED",
        endianness              : "LITTLE_ENDIAN",
        byteswap                : false,
        seed                    : 0x1D0F,
    },
    {
        /* CRC32_JAMCRC */
        name                    : "CONFIG_PROFILE_2",
        polynomial              : "32_POLYNOMIAL_JAMCRC",
        bitReverse              : "REVERSED",
        endianness              : "LITTLE_ENDIAN",
        byteswap                : false,
        seed                    : 0xFFFFFFFF,
    },
];

/************************* General functions **********************************/
let polyOptions = [
    {name: "32_POLYNOMIAL_MPEG2", displayName: "CRC-32 MPEG2"},
    {name: "16_POLYNOMIAL_CCIT_ZERO", displayName: "CRC-16 CCIT ZERO"},
    {name: "16_POLYNOMIAL_ARC", displayName: "CRC-16 ARC"},
    {name: "16_POLYNOMIAL_AUG_CCIT", displayName: "CRC-16 AUG CCIT"},
    {name: "16_POLYNOMIAL_BUYPASS", displayName: "CRC-16 BUYPASS"},
    {name: "16_POLYNOMIAL_CCIT_FALSE", displayName: "CRC-16 CCIT FALSE"},
    {name: "16_POLYNOMIAL_CDMA2000", displayName: "CRC-16 CDMA2000"},
    {name: "16_POLYNOMIAL_MODBUS", displayName: "CRC-16 MODBUS"},
    {name: "16_POLYNOMIAL_CUSTOM", displayName: "CRC-16 CUSTOM"},
    {name: "32_POLYNOMIAL_Q", displayName: "CRC-32 Q"},
    {name: "32_POLYNOMIAL_JAMCRC", displayName: "CRC-32 JAMCRC"},
    {name: "32_POLYNOMIAL_XFER", displayName: "CRC-32 XFER"},
    {name: "32_POLYNOMIAL_CUSTOM", displayName: "CRC-32 CUSTOM"},
];

const bitReverseOptions = [
    {name: "NOT_REVERSED", displayName: "Not reversed"},
    {name: "REVERSED"   , displayName: "Reversed"},
]

const endiannessOptions = [
    {name: "LITTLE_ENDIAN", displayName: "Little"},
    {name: "BIG_ENDIAN"   , displayName: "Big"},
]

function onChangeSetCustomProfile(inst,ui){
    inst.profile = "CUSTOM";
}

function onChangeCRCProfile(inst, ui) {
    if (inst.profile != "CUSTOM")
    {
        let selectedProfileArray = profilesCRC.filter(obj =>
                                        {return obj.name === inst.profile});
        if (selectedProfileArray.length != 0)
        {
            const selectedProfile = Object.assign({}, selectedProfileArray[0]);
            delete selectedProfile.name;
            Object.assign(inst, selectedProfile)
        }
    }
    else{
        ui.polynomialDisplayed.hidden = false;
        ui.polynomialTypeIn.hidden = true;
    }
}

function onChangeCfgPoly(inst, ui)
{
    inst.profile = "CUSTOM";
    if (inst.polynomial == "16_POLYNOMIAL_CUSTOM" || inst.polynomial == "32_POLYNOMIAL_CUSTOM"){
        ui.polynomialDisplayed.hidden = true;
        ui.polynomialTypeIn.hidden = false;
    }
    else{
        ui.polynomialDisplayed.hidden = false;
        ui.polynomialTypeIn.hidden = true;
    }
}

/************************* Basic functions *******************************/

/* onChange functions for Basic Configuration */
function onChangeCfgBitReverse(inst, ui)
{
    onChangeSetCustomProfile(inst, ui);
}

/* onChange functions for Basic Configuration */
function onChangeCfgEndianness(inst, ui)
{
    onChangeSetCustomProfile(inst, ui);
}
/* onChange functions for Basic Configuration */
function onChangeCfgSeed(inst, ui)
{
    onChangeSetCustomProfile(inst, ui);
}

/* Profile Options */
let profileOptions = [
    {name: "CONFIG_PROFILE_1", displayName: "CRC-16 CCITT"},
    {name: "CONFIG_PROFILE_2", displayName: "CRC-32 ISO-3309"},
    {name: "CUSTOM", displayName: "Custom"},
]

/* PROFILES CONFIGURATION */
let CRCConfig = [
    /****** PROFILES CONFIGURATION *******/
    {
        name: "GROUP_PROFILE",
        displayName: "Quick Profiles",
        description: "",
	    collapsed: false,
        config: [
            {
                name        : "profile",
                displayName : "CRCP Profiles",
                description : 'Pre-defined profiles for typical CRC configurations',
                longDescription: `
The CRC accelerator produces signatures for given sequences of data.\n
CRC16-CCITT and CRC32-ISO3309 CRC functions are supported.\n
Identical input data sequences result in identical CRC signatures when the CRC
is initialized with a fixed seed value.\n
Different sequences of input data, in general, result in different signatures
for a given CRC function.

![CRC Polynomials](.meta/drivers/crcp/v0/images/crcpolynomials.png "CRC Polynomials")

The following online tool can be used to calculate the output of the CRC:
[CRC online tool](http://www.sunshine2k.de/coding/javascript/crc/crc_js.html)

The Quick Profile Options are:
* **CRC16-CCITT**:
    * Polynomial: CRC16_AUG_CCIT
    * Bit order: Not reversed
    * Endianess: Little
    * Output Byteswap: Disabled
    * Seed Value: 0x1D0F
* **CRC32-ISO3309**:
    * Polynomial: CRC32_JAMCRC
    * Bit order: Reversed
    * Endianess: Little
    * Output Byteswap: Disabled
    * Seed Value: 0xFFFFFFFF
* **Custom**:
    * Allows custom configuration.`,
                hidden      : false,
                default     : "CUSTOM",
                options     : profileOptions,
                onChange    : onChangeCRCProfile,
            },
        ],
    },
]

/*
 * Polynomial Configuration:
 * AM13E230X supports 32 and 16-bit polynomial.
 */
let polyConfig = {
    name        : "polynomial",
    displayName : "CRC Polynomial",
    description : 'Select the polynomial to be used by the CRC calculation',
    longDescription:`
The CRC Polynomial selected.
A pre-configured polynomial can be selected or a custom 16 or 32-bit polynomial can be inputted in hex format using the Polynomial Value field if either CRC-16 CUSTOM or CRC-32 CUSTOM is selected.
If inputting a custom polynomial for a 16-bit CRC, x^16 is implied and should not be included in the inputted hex value for the polynomial. For a 32-bit CRC, x^32 is implied and should not be included in the inputted hex value for the polynomial.
    `,
    hidden      : false,
    default     : "32_POLYNOMIAL_JAMCRC",
    options     : polyOptions,
    onChange    : onChangeCfgPoly,
};

CRCConfig = CRCConfig.concat([
    {
        name: "GROUP_BASIC",
        displayName: "Configuration",
        description: "",
        longDescription:
`Basic CRC options allow configuration of polynomial, bit order, endianess, and
seed value.
`,
        collapsed: false,
        config: [
            /* Polynomial OPtion availability depends on device selection */
            polyConfig,
            {
                name        : "polynomialDisplayed",
                displayName : "Polynomial Value",
                description : 'Polynomial',
                longDescription:`
The hex value of the polynomial selected. Can be typed in or from a pre-selected option. In order to convert from the hex value to the polynomial:\n
(1) Convert the hex value to binary\n
(2) Add x to the power of each bit that is set + x to the total number of bits in the polynomial\n
\n
With CRC16-CCITT, the polynomial hex value is 0x1021\n
(1) 0x1021 in binary is 0001000000100001\n
(2) Bits 0, 5, and 12 are set. So, we will add x to the power of 0, 5, 12, and 16.\n
\n
        `,
                hidden      : false,
                getValue    : (inst) => getCRCPPolynomial(inst),
                default     : 0,
                displayFormat: "hex",
            },
            {
                name        : "polynomialTypeIn",
                displayName : "Polynomial",
                description : 'Polynomial',
                longDescription:`
The hex value of the polynomial. In order to convert from the hex value to the polynomial:\n
(1) Convert the hex value to binary\n
(2) Add x to the power of each bit that is set + x to the total number of bits in the polynomial\n
\n
With CRC16-CCITT, the polynomial hex value is 0x1021\n
(1) 0x1021 in binary is 0001000000100001\n
(2) Bits 0, 5, and 12 are set. So, we will add x to the power of 0, 5, 12, and 16.\n
\n
        `,
                hidden      : true,
                default     : 0,
                displayFormat: "hex",
            },
            {
                name        : "bitReverse",
                displayName : "Input/Output Bit Order",
                description : 'Select the Input/Output Order',
                longDescription:`
The CRC Input/Output bit order can select the following options:
* Not Reversed
* Reversed
        `,
                hidden      : false,
                default     : "NOT_REVERSED",
                options     : bitReverseOptions,
                onChange    : onChangeCfgBitReverse,
            },
            {
                name        : "endianness",
                displayName : "Input Byte Order (Endianness)",
                description : 'Byte order within a word or half word of input',
                longDescription:`
The CRC Input byte order can select the following options:
* Little
* Big

![CRC Byte Endianness](.meta/drivers/crcp/v0/images/crcendianess.png "CRC Byte Endianness")

        `,
                hidden      : false,
                default     : "LITTLE_ENDIAN",
                options     : endiannessOptions,
                onChange    : onChangeCfgEndianness,
            },
            {
                name        : "byteswap",
                displayName : "Enable Output Byteswap",
                description : 'CRC output byteswap',
                longDescription:`
The CRC output byteswap can be enabled or disabled.

![CRC Byteswap 16-bit Polynomial](.meta/drivers/crcp/v0/images/crcByteswap16.png "CRC Byteswap 16-bit Polynomial")

![CRC Byteswap 32-bit Polynomial](.meta/drivers/crcp/v0/images/crcByteswap32.png "CRC Byteswap 32-bit Polynomial")
        `,
                hidden      : false,
                default     : false,
                onChange    : onChangeSetCustomProfile,
            },
            {
                name        : "seed",
                displayName : "CRCP Seed",
                description : 'Set CRCP seed value',
                longDescription:`
The P seed valid range has a dependency with the CRC polynomial selected. Below are
the valid ranges based on the CRC polynomial selected:
* CRC-32 ISO-3309 valid range [0x00000000,0xFFFFFFFF]
* CRC-16 CCITT valid range [0x0000,0xFFFF]
`,
                hidden      : false,
                default     : 0,
                isInteger   : true,
                displayFormat: "hex",
                onChange    : onChangeCfgSeed,
            },
        ],

    },
    {
        name: "GROUP_DMA",
        displayName: "DMA Configuration",
        description: "",
        longDescription: "Enable DMA for CRC calculations",
        collapsed: true,
        config: [
            {
                name: "enableCRCCalcWithDMA",
                displayName: "Enable DMA for CRC Calculation",
                description: "Enable DMA-based CRC calculation",
                default: false,
            },
        ]
    },
])


/*
 *  ======== validate ========
 *  Validate this inst's configuration
 *
 *  param inst       - module instance to be validated
 *  param validation - object to hold detected validation issues
 */
function validate(inst, validation)
{
    // Common.validateNames(inst, validation);

    if(inst.polynomial.slice(0,2) == "16"){
        if(inst.seed > 0xFFFF){
            validation.logError(
                "CRCP seed valid range is [0x0000,0xFFFF]",
                inst, "seed"
            );
        }
    }else if (inst.polynomial.slice(0,2) == "32"){
        if(inst.seed > 0xFFFFFFFF){
            validation.logError(
                "CRCP seed valid range is [0x00000000,0xFFFFFFFF])",
                inst, "seed"
            );
        }
    }

    if(inst.polynomial.slice(14) == "CUSTOM"){
        if (inst.polynomialTypeIn == 0){
            validation.logError(
                "Must type in a polynomial", inst, "polynomialTypeIn"
            );
        }
        else if (inst.polynomial.slice(0,2) == "16" && inst.polynomialTypeIn > 0xFFFF){
            validation.logError(
                "CRC polynomial valid range is (0x0000,0xFFFF]", inst, "polynomialTypeIn"
            );
        }
        else if (inst.polynomial.slice(0,2) == "32" && inst.polynomialTypeIn > 0xFFFFFFFF){
            validation.logError(
                "CRC polynomial valid range is (0x00000000,0xFFFFFFFF]", inst, "polynomialTypeIn"
            );
        }
    }

}

/*
 * Gets a DMA module if available
 */
function moduleInstances(inst){
    let modInstances = []

    if(inst.enableCRCCalcWithDMA){
        let mod = {
            name: "DMA_CHANNEL_CRC",
            displayName: "DMA Channel for CRC",
            moduleName: '/drivers/dma',
            group: "GROUP_DMA",
            args: {

            },
            requiredArgs: {
                hideTriggerSelect: true,
                passedTriggerSelect: 0,
                triggerNumber: "SOFTWARE_TRIG",
                triggerSelect:"SW",
                addressMode:"b2f",
                transferMode:"SINGLE_BLOCK",
                transferSize: 1,
                tableSrcAddressInc:"UNCHANGED",
            },

        }
        modInstances.push(mod);
    }

    return modInstances;
}

/*
 *  ======== devSpecific ========
 *  Device-specific extensions to be added to base module configuration
 */
let devSpecific = {

    config: CRCConfig,

    validate: validate,

    moduleInstances: moduleInstances,

    modules: setRequiredModules,

};

function setRequiredModules(inst){
    let theModules = ["Board", "SYSCTL"]
    if(inst.enableCRCCalcWithDMA){
        theModules.push("DMA");
    }

    let kwargs = theModules;
    let modArray = [];

    for (let args = kwargs.length - 1; args >= 0; args--) {
        let modPath = kwargs[args];
        if (modPath.indexOf('/') == -1) {
            modPath = "/ti/driverlib/" + modPath;
        }
        modArray.push({
            name      : modPath.substring(modPath.lastIndexOf('/') + 1),
            moduleName: modPath,
            hidden    : true
        });
    }

    return modArray;



}

/*
 *  ======== crcModule ========
 *  Define the CRC module properties and methods
 */
var crcModule = {
    displayName: "CRC",
    description: "Cyclic Redundancy Check (CRC) Module",
    longDescription: `
The **Cyclic Redundancy Check (CRC) accelerator module** generates signatures for
given sequences of data in hardware.
`,
    defaultInstanceName: "APP_CRC_",
    config: CRCConfig,
    validate: validate,
    moduleInstances: moduleInstances,
    templates: {
        configc: "/drivers/crcp/v0/dl_crcp_config.c.xdt",
        configh: "/drivers/crcp/v0/dl_crcp_config.h.xdt",
        Call: true,
        Function: true,
    },
};

/*
 *  ======== exports ========
 *  Export the CRC module
 */
exports = crcModule;

function getCRCPPolynomial(inst) {
    var crcp_poly_hex = 0;
    switch (inst.polynomial){
        case "32_POLYNOMIAL_MPEG2":
            crcp_poly_hex = 0x04C11DB7;
            break;
        case "32_POLYNOMIAL_Q":
            crcp_poly_hex = 0x814141AB;
            break;
        case "32_POLYNOMIAL_JAMCRC":
                crcp_poly_hex = 0x04C11DB7;
                break;
        case "32_POLYNOMIAL_XFER":
            crcp_poly_hex = 0x000000AF;
            break;
        case "16_POLYNOMIAL_CCIT_ZERO":
            crcp_poly_hex = 0x00001021;
            break;
        case "16_POLYNOMIAL_ARC":
            crcp_poly_hex = 0x00001DCF;
            break;
        case "16_POLYNOMIAL_AUG_CCIT":
            crcp_poly_hex = 0x00001021;
            break;
        case "16_POLYNOMIAL_BUYPASS":
            crcp_poly_hex = 0x00008005;
            break;
        case "16_POLYNOMIAL_CCIT_FALSE":
            crcp_poly_hex = 0x00001021;
            break;
        case "16_POLYNOMIAL_CDMA2000":
            crcp_poly_hex = 0x0000C867;
            break;
        case "16_POLYNOMIAL_MODBUS":
            crcp_poly_hex = 0x00001DCF;
            break;
   }
   return crcp_poly_hex;
}
