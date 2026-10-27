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

"use strict";

let Common = system.getScript("/common");
let longDescription = system.getScript("/bootconfig/nonmain/v0/nonmain_longDescriptions.js").longDescription;

let options = system.getScript("/bootconfig/nonmain/v0/nonmain_defines.js")
function getOptions(config) {
    return options[config].map(x => ({name: x.name, displayName: x.displayName}));
}
function getValue(item) {
    return Object.values(options).flat().find((x) => x.name == item).value;
}

/* Pin options for BSL invoke pin */
const validDeviceDataPins = _.filter(system.deviceData.devicePins, (pin) => pin.devicePinType == "Default");
const bslInvokePinOptions = validDeviceDataPins.map(pin => ({name: pin.designSignalName}));

/* Pin options for BSL peripheral pins */
function getPeripheralPinOptions(module_name, pinmux_name) {
    let peripheralPinObj = system.deviceData.peripherals[module_name].peripheralPins[pinmux_name]
    return peripheralPinObj.pinMappings.map(pin => ({name: pin.designSignalName}));
}

function getPINCM(pinName) {
    // NOTE: We should ideally use the attribute iomux_pincm from deviceData.
    // But this attribute is not present in AM13 deviceData. Hence using this workaround.
    // In AM13, GPIO number is same as PINCM and this info is available as 1st entry in muxSettings.
    let devicePin = validDeviceDataPins.find(x=>x.designSignalName == pinName)
    let pinCM = ""
    try {
         pinCM = devicePin.mux.muxSetting[0].peripheralPin.peripheralName.replace("GPIO","")
    } catch (e) { return -1 };
    return parseInt(pinCM)
}

function getMuxValue(pinName, pinmuxName) {
    let devicePin = validDeviceDataPins.find(x=>x.designSignalName == pinName)
    let mode = ""
    try {
        mode = devicePin.mux.muxSetting.find(a => a.peripheralPin.name == pinmuxName).mode
    } catch (e) { return -1 };
    return parseInt(mode)
}

function toHex(value) {
    return "0x" + value.toString(16).toUpperCase().padStart(8, '0')
}

function getFlashSectors(bankAddress) {
    const options = [];

    // First 32 sectors (2KB each) = 4 blocks (16kB eacg)
    for (let i = 0; i < 32; i++) {
        const startAddr = bankAddress + (i * 0x800);
        const endAddr = startAddr + 0x7FF;
        options.push({
            name: `sector${i}`,
            displayName: `Sector ${i} (${toHex(startAddr)}-${toHex(endAddr)})`,
            description: `2KB sector starting at ${toHex(startAddr)}`
        });
    }

    // Next 12 blocks (16KB each)
    for (let i = 4; i < 16; i++) {
        const startAddr = bankAddress + (i * 0x4000);
        const endAddr = startAddr + 0x3FFF;
        options.push({
            name: `block${i}`,
            displayName: `Block ${i} (${toHex(startAddr)}-${toHex(endAddr)})`,
            description: `16KB block starting at ${toHex(startAddr)}`
        });
    }
    return options
}
const BANK0_SECTORS = (() => {
    return getFlashSectors(0x00000000)
})();

const BANK1_SECTORS = (() => {
    return getFlashSectors(0x00040000)
})();

function createPWConfig(pwType, hiddenStatus, numPWRegs) {
    let pwConfig = [];

    // Map for password display names
    let pwMap = {
        "debugLockPW"    : "Debug Lock Password",
        "factoryResetPW" : "Factory Reset Password",
        "massErasePW"    : "Mass Erase Password",
        "bslPW"          : "BSL Access Password",
        "appHash"        : "Expected SHA-256 Hash"
    };

    // Default values based on password type and device
    let pwDefaults = [
        0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
        0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF
    ];

    for (let idx = 0; idx < numPWRegs; idx++) {
        pwConfig.push({
            name            : pwType + idx,
            displayName     : pwMap[pwType] + " [" + idx + "]",
            hidden          : hiddenStatus,
            displayFormat   : "hex",
            default         : pwDefaults[idx],
            range           : [0, 0xFFFFFFFF],
        });
    }
    return pwConfig;
}

function getFlashProtectionValueA(inst, config)
{
    let valueA = 0xFFFFFFFF

    inst[config].filter(i => i.startsWith("sector")).forEach((sector) => {
        const sectorNum = parseInt(sector.replace("sector", ""));
        // Ensure unsigned operations
        const mask = (~(1 << sectorNum)) >>> 0;
        valueA = (valueA & mask) >>> 0;
    })

    return valueA
}

function getFlashProtectionValueB(inst, config)
{
    let valueB = 0xFFFFFFFF

    inst[config].filter(i => i.startsWith("block")).forEach((block) => {
        const blockNum = parseInt(block.replace("block", "")) - 32;
        // Ensure unsigned operations
        const mask = (~(1 << blockNum)) >>> 0;
        valueB = (valueB & mask) >>> 0;
    })

    return valueB
}

// Pre-generate the CRC table for the reversed polynomial 0xEDB88320
const crcTable = (() => {
  let c;
  const table = [];
  for (let n = 0; n < 256; n++) {
    c = n;
    for (let k = 0; k < 8; k++) {
      // If LSB is 1, shift and XOR with polynomial; else just shift
      c = ((c & 1) ? (0xEDB88320 ^ (c >>> 1)) : (c >>> 1));
    }
    table[n] = c;
  }
  return table;
})();

function calculateCRC32(dataArray) {
    let crc = 0xFFFFFFFF;

    // Pre-calculated table for polynomial 0xEDB88320
    for (let i = 0; i < dataArray.length; i++) {
        let word = dataArray[i];

        // Process each of the 4 bytes in Little-Endian order
        for (let j = 0; j < 4; j++) {
            let byte = (word >>> (j * 8)) & 0xFF;
            crc = (crc >>> 8) ^ crcTable[(crc ^ byte) & 0xFF];
        }
    }

    // Return raw CRC without the final ~ (NOT) operation
    return crc >>> 0;
}

/*
 * Splits a string into substrings of a particular length. Helper function for
 * CRC calculations
 */
function chunkString(str, length) {
    return str.match(new RegExp('.{1,' + length + '}', 'g'));
}

function calculateBCRCRC(inst) {
    let bcrConfigString = "";

    bcrConfigString += options.BCR_CONFIG_ID;
    bcrConfigString += inst.swdEnable ? getValue("BC_CFG_SW_DP_EN") : getValue("BC_CFG_SW_DP_DIS");
    bcrConfigString += getValue(inst.debugAccessEnable)
    bcrConfigString += inst.debugHold ? getValue("BC_CFG_DEBUG_HOLD_EN") : getValue("BC_CFG_DEBUG_HOLD_DIS")
    bcrConfigString += inst.bslInvokePinCheck ? getValue("BC_CFG_BSL_PIN_INVOKE_EN") : getValue("BC_CFG_BSL_PIN_INVOKE_DIS")
    bcrConfigString += inst.flashBankSwap ? getValue("BC_CFG_FLASH_BANK_SWAP_POLICY_EN") : getValue("BC_CFG_FLASH_BANK_SWAP_POLICY_DIS")
    bcrConfigString += inst.cscExists ? getValue("BC_CFG_CSC_EN") : getValue("BC_CFG_CSC_DIS")
    bcrConfigString += inst.bslMode ? getValue("BC_CFG_BOOTLOADER_MODE_EN") : getValue("BC_CFG_BOOTLOADER_MODE_DIS")
    bcrConfigString += inst.fastBootMode ? getValue("BC_CFG_FAST_BOOT_EN") : getValue("BC_CFG_FAST_BOOT_DIS")

    bcrConfigString += getValue(inst.factoryResetMode)
    bcrConfigString += getValue(inst.massEraseMode)
    for (let i = 0; i < 4; i++) {
        bcrConfigString += inst[`massErasePW${i}`].toString(16).padStart(8, '0');
    }
    bcrConfigString += "FFFFFFFF".repeat(4) // Reserved after mass erase password
    for (let i = 0; i < 4; i++) {
        bcrConfigString += inst[`factoryResetPW${i}`].toString(16).padStart(8, '0');
    }
    bcrConfigString += "FFFFFFFF".repeat(4) // Reserved after factory reset password
    for (let i = 0; i < 4; i++) {
        bcrConfigString += inst[`debugLockPW${i}`].toString(16).padStart(8, '0');
    }
    bcrConfigString += "FFFFFFFF".repeat(4) // Reserved after debug lock password
    bcrConfigString += "FFFFFFFF".repeat(16) // Reserved location

    bcrConfigString += "FFFF" // Reserved
    bcrConfigString += getValue(inst.secureBootMode)
    bcrConfigString += inst.appAuthStartAddress.toString(16).padStart(8, '0');
    bcrConfigString += inst.appAuthLength.toString(16).padStart(8, '0');
    if(inst.secureBootMode == "BC_CFG_SECURE_BOOT_CRC_EN") {
        bcrConfigString += inst.appAuthCRCValue.toString(16).padStart(8, '0');
        bcrConfigString += "FFFFFFFF".repeat(7)
    }
    else if(inst.secureBootMode == "BC_CFG_SECURE_BOOT_HASH_EN") {
        for (let i = 0; i < 8; i++) {
            bcrConfigString += inst[`appHash${i}`].toString(16).padStart(8, '0');
        }
    }
    else {
        bcrConfigString += "FFFFFFFF".repeat(8)
    }

    bcrConfigString += "FFFF" // Reserved
    bcrConfigString += getValue(inst.nonMainWriteProtection)

    bcrConfigString += inst.bank0WriteEraseProtectionA.toString(16).padStart(8, '0');
    bcrConfigString += inst.bank0WriteEraseProtectionB.toString(16).padStart(8, '0');
    bcrConfigString += "FFFFFFFF" // Reserved
    bcrConfigString += "FFFFFFFF" // Reserved
    bcrConfigString += inst.bank0PrivilegeProtectionA.toString(16).padStart(8, '0');
    bcrConfigString += inst.bank0PrivilegeProtectionB.toString(16).padStart(8, '0');
    bcrConfigString += "FFFFFFFF" // Reserved

    bcrConfigString += inst.bank1WriteEraseProtectionA.toString(16).padStart(8, '0');
    bcrConfigString += inst.bank1WriteEraseProtectionB.toString(16).padStart(8, '0');
    bcrConfigString += "FFFFFFFF" // Reserved
    bcrConfigString += "FFFFFFFF" // Reserved
    bcrConfigString += inst.bank1PrivilegeProtectionA.toString(16).padStart(8, '0');
    bcrConfigString += inst.bank1PrivilegeProtectionB.toString(16).padStart(8, '0');
    bcrConfigString += "FFFFFFFF" // Reserved

    bcrConfigString += "FFFFFFFF".repeat(4)
    bcrConfigString += getValue(inst.syspllSource)
    bcrConfigString += inst.syspllConfigRDiv.toString(16).padStart(2, '0')
    bcrConfigString += inst.syspllConfigQDiv.toString(16).padStart(2, '0')
    bcrConfigString += getValue(inst.syspllConfig)
    bcrConfigString += "FFFF" // Reserved
    bcrConfigString += inst.xtalStartupMonitorTime.toString(16).padStart(2, '0')
    bcrConfigString += inst.syspllSettlingTime.toString(16).padStart(2, '0')

    bcrConfigString += "FFFFFFFF".repeat(5)

    return calculateCRC32(chunkString(bcrConfigString, 8).map(x=>parseInt(x, 16)))
}

function calculateBSLCRC(inst) {
    let bslConfigString = "";

    bslConfigString += options.BSL_CONFIG_ID

    bslConfigString += inst.uartTXMux.toString(16).padStart(2, '0');
    bslConfigString += inst.uartTXPadNum.toString(16).padStart(2, '0');
    bslConfigString += inst.uartRXMux.toString(16).padStart(2, '0');
    bslConfigString += inst.uartRXPadNum.toString(16).padStart(2, '0');

    bslConfigString += inst.i2cSCLMux.toString(16).padStart(2, '0');
    bslConfigString += inst.i2cSCLPadNum.toString(16).padStart(2, '0');
    bslConfigString += inst.i2cSDAMux.toString(16).padStart(2, '0');
    bslConfigString += inst.i2cSDAPadNum.toString(16).padStart(2, '0');

    bslConfigString += inst.mcanTXMux.toString(16).padStart(2, '0');
    bslConfigString += inst.mcanTXPadNum.toString(16).padStart(2, '0');
    bslConfigString += inst.mcanRXMux.toString(16).padStart(2, '0');
    bslConfigString += inst.mcanRXPadNum.toString(16).padStart(2, '0');

    bslConfigString += inst.bslEnableReadOut ? getValue("BL_CFG_READBACK_EN") : getValue("BL_CFG_READBACK_DIS")
    bslConfigString += inst.bslInvokePinData1.toString(16).padStart(2, '0');
    bslConfigString += inst.bslInvokePinData0.toString(16).padStart(2, '0');

    for (let i = 0; i < 8; i++) {
        bslConfigString += inst[`bslPW${i}`].toString(16).padStart(8, '0');
    }

    bslConfigString += inst.appRevPointer.toString(16).padStart(8, '0');
    bslConfigString += getValue(inst.uartBaudRate)
    bslConfigString += getValue(inst.bslSecurityConfig);
    bslConfigString += "FFFF" // Reserved
    bslConfigString += inst.i2cSlaveAddress.toString(16).padStart(4, '0');

    bslConfigString += "FFFF".repeat(6) // Reserved

    return calculateCRC32(chunkString(bslConfigString, 8).map(x=>parseInt(x, 16)))
}
let config = [
    {
        name            : "nonmainWarning",
        displayName     : "Accept Configuration Risks",
        description     : "Acknowledge NONMAIN (Configuration NVM) configuration risks",
        longDescription : longDescription["nonmainWarning"],
        default         : false,
    },

    /****** BCR CONFIGURATION *******/
    {
        name            : "GROUP_BCR",
        displayName     : "Boot Configuration Routine (BCR) Configuration",
        longDescription : longDescription["GROUP_BCR"],
        collapsed       : true,
        config          : [
            {
                name        : "GROUP_DEBUG_SECURITY_POLICY_CONFIG",
                displayName : "Debug Security Policy Configuration",
                collapsed   : true,
                config      : [
                    // .SWDP_MODE
                    {
                        name            : "swdEnable",
                        displayName     : "Enable Physical Debug Port (SW-DP)",
                        description     : "Selects if the physical debug port (SW-DP) is enabled or completely disabled.",
                        longDescription : longDescription["swdEnable"],
                        default         : true,
                    },
                    // .DEBUG_ACCESS
                    {
                        name            : "debugAccessEnable",
                        displayName     : "Enable Application Debug Access",
                        description     : "Selects if application debug access is enabled, disabled, or enabled with password.",
                        longDescription : longDescription["debugAccessEnable"],
                        default         : "BC_CFG_DEBUG_EN",
                        options         : getOptions("DEBUG_ACCESS"),
                        onChange        : (inst, ui) => {
                            if(inst.debugAccessEnable == "BC_CFG_DEBUG_EN_PW")
                                system.utils.showGroupConfig("GROUP_DEBUG_LOCK", inst, ui)
                            else
                                system.utils.hideGroupConfig("GROUP_DEBUG_LOCK", inst, ui)
                        }
                    },
                    {
                        // .DEBUG_LOCK
                        name            : "GROUP_DEBUG_LOCK",
                        displayName     : "Secure Debug Password",
                        collapsed       : false,
                        config          : createPWConfig("debugLockPW", true, 4),
                    },
                ]
            },
            {
                name        : "GROUP_SWD_MASS_ERASE_FACTORY_RESET_CONFIG",
                displayName : "SWD Mass Erase and Factory Reset Configuration",
                collapsed   : true,
                config      : [
                    {
                        // .FACTORY_RESET_MODE
                        name            : "factoryResetMode",
                        displayName     : "Factory Reset Mode Policy",
                        longDescription : longDescription["factoryResetMode"],
                        default         : "BC_CFG_FACTORY_RESET_EN",
                        options         : getOptions("FACTORY_RESET_MODE"),
                        onChange        : (inst, ui) => {
                            if(inst.factoryResetMode == "BC_CFG_FACTORY_RESET_EN_PW")
                                system.utils.showGroupConfig("GROUP_FACTORY_RESET_PW", inst, ui)
                            else
                                system.utils.hideGroupConfig("GROUP_FACTORY_RESET_PW", inst, ui)
                        }
                    },
                    {
                        // .FACTORY_RESET_PASSWORD
                        name            : "GROUP_FACTORY_RESET_PW",
                        displayName     : "Factory Reset Password",
                        longDescription : longDescription["sha256"],
                        collapsed       : false,
                        config          : createPWConfig("factoryResetPW", true, 4),
                    },
                    {
                        // .MASS_ERASE_MODE
                        name            : "massEraseMode",
                        displayName     : "Mass Erase Mode Policy",
                        longDescription : longDescription["massEraseMode"],
                        default         : "BC_CFG_MASS_ERASE_EN",
                        options         : getOptions("MASS_ERASE_MODE"),
                        onChange        : (inst, ui) => {
                            if(inst.massEraseMode == "BC_CFG_MASS_ERASE_EN_PW")
                                system.utils.showGroupConfig("GROUP_MASS_ERASE_PW", inst, ui)
                            else
                                system.utils.hideGroupConfig("GROUP_MASS_ERASE_PW", inst, ui)
                        }
                    },
                    {
                        // .MASS_ERASE_PASSWORD
                        name            : "GROUP_MASS_ERASE_PW",
                        displayName     : "Mass Erase Password",
                        longDescription : longDescription["sha256"],
                        collapsed       : false,
                        config          : createPWConfig("massErasePW", true, 4),
                    },
                ],
            },
            {
                name            : "GROUP_FLASH_SECURITY",
                displayName     : "Flash Security Configuration",
                collapsed       : true,
                longDescription : longDescription["GROUP_FLASH_SECURITY"],
                config          : [
                    {
                        // .BANK0_NM_USER_CONFIG
                        name        : "nonMainWriteProtection",
                        displayName : "NonMain Flash Write Protection",
                        description : "Controls write protection for NonMain flash sectors",
                        default     : "BC_CFG_NONMAIN_WRITE_PROTECT_DIS",
                        options     : getOptions("BANK0_NM_USER_CONFIG"),
                    },
                    {
                        name        : "GROUP_BANK0_PROTECTION",
                        displayName : "Bank 0 Flash Protection",
                        collapsed   : true,
                        config      : [
                            {
                                name            : "bank0WriteEraseProtectSectors",
                                displayName     : "Write/Erase Protected Sectors",
                                default         : [],
                                minSelections   : 0,
                                options         : BANK0_SECTORS,
                            },
                            {
                                // .WRITE_ERASE_PROTECTION_A
                                name            : "bank0WriteEraseProtectionA",
                                displayFormat   : "hex",
                                default         : 0xFFFFFFFF,
                                hidden          : true,
                                getValue        : (inst) => getFlashProtectionValueA(inst, "bank0WriteEraseProtectSectors")
                            },
                            {
                                // .WRITE_ERASE_PROTECTION_B
                                name            : "bank0WriteEraseProtectionB",
                                displayFormat   : "hex",
                                default         : 0xFFFFFFFF,
                                hidden          : true,
                                getValue        : (inst) => getFlashProtectionValueB(inst, "bank0WriteEraseProtectSectors")
                            },
                            {
                                name            : "bank0PrivilegeProtectSectors",
                                displayName     : "Privilege Protected Sectors",
                                default         : [],
                                minSelections   : 0,
                                options         : BANK0_SECTORS,
                            },
                            {
                                // .PRIVILEGE_PROTECTION_A
                                name            : "bank0PrivilegeProtectionA",
                                displayFormat   : "hex",
                                default         : 0xFFFFFFFF,
                                hidden          : true,
                                getValue        : (inst) => getFlashProtectionValueA(inst, "bank0PrivilegeProtectSectors")
                            },
                            {
                                // .PRIVILEGE_PROTECTION_B
                                name            : "bank0PrivilegeProtectionB",
                                displayFormat   : "hex",
                                default         : 0xFFFFFFFF,
                                hidden          : true,
                                getValue        : (inst) => getFlashProtectionValueB(inst, "bank0PrivilegeProtectSectors")
                            },
                        ]
                    },
                    {
                        name        : "GROUP_BANK1_PROTECTION",
                        displayName : "Bank 1 Flash Protection",
                        collapsed   : true,
                        config      : [
                            {
                                name            : "bank1WriteEraseProtectSectors",
                                displayName     : "Write/Erase Protected Sectors",
                                default         : [],
                                minSelections   : 0,
                                options         : BANK1_SECTORS,
                            },
                            {
                                // .WRITE_ERASE_PROTECTION_A
                                name            : "bank1WriteEraseProtectionA",
                                displayFormat   : "hex",
                                default         : 0xFFFFFFFF,
                                hidden          : true,
                                getValue        : (inst) => getFlashProtectionValueA(inst, "bank1WriteEraseProtectSectors")
                            },
                            {
                                // .WRITE_ERASE_PROTECTION_B
                                name            : "bank1WriteEraseProtectionB",
                                displayFormat   : "hex",
                                default         : 0xFFFFFFFF,
                                hidden          : true,
                                getValue        : (inst) => getFlashProtectionValueB(inst, "bank1WriteEraseProtectSectors")
                            },
                            {
                                name            : "bank1PrivilegeProtectSectors",
                                displayName     : "Privilege Protected Sectors",
                                default         : [],
                                minSelections   : 0,
                                options         : BANK1_SECTORS,
                            },
                            {
                                // .PRIVILEGE_PROTECTION_A
                                name            : "bank1PrivilegeProtectionA",
                                displayFormat   : "hex",
                                default         : 0xFFFFFFFF,
                                hidden          : true,
                                getValue        : (inst) => getFlashProtectionValueA(inst, "bank1PrivilegeProtectSectors")
                            },
                            {
                                // .PRIVILEGE_PROTECTION_B
                                name            : "bank1PrivilegeProtectionB",
                                displayFormat   : "hex",
                                default         : 0xFFFFFFFF,
                                hidden          : true,
                                getValue        : (inst) => getFlashProtectionValueB(inst, "bank1PrivilegeProtectSectors")
                            },
                        ]
                    },
                ]
            },
            {
                name            : "GROUP_SYSPLL_CONFIG",
                displayName     : "SYSPLL Configuration",
                collapsed       : true,
                config          : [
                    {
                        // .SYSPLL_CONFIG
                        name        : "syspllConfig",
                        displayName : "SYSPLL Configuration",
                        default     : "BC_CFG_PLL_NOPLL",
                        options     : getOptions("SYSPLL_CONFIG"),
                        onChange    : (inst, ui) => {
                            ui.syspllSource.hidden           = inst.syspllConfig == "BC_CFG_PLL_NOPLL"
                            ui.syspllSettlingTime.hidden     = inst.syspllConfig == "BC_CFG_PLL_NOPLL"
                            ui.xtalStartupMonitorTime.hidden = inst.syspllConfig == "BC_CFG_PLL_NOPLL" || inst.syspllSource == "BC_CFG_PLL_SOURCE_SYSOSC"
                            ui.syspllConfigQDiv.hidden       = inst.syspllConfig != "BC_CFG_PLL_CUSTOM"
                            ui.syspllConfigRDiv.hidden       = inst.syspllConfig != "BC_CFG_PLL_CUSTOM"
                        }
                    },
                    {
                        // .SYSPLL_SOURCE
                        name            : "syspllSource",
                        displayName     : "HFCLK Source Configuration",
                        description     : "Configures the High-Frequency Clock Source",
                        longDescription : longDescription["syspllSource"],
                        hidden          : true,
                        default         : "BC_CFG_PLL_SOURCE_SYSOSC",
                        options         : getOptions("SYSPLL_SOURCE"),
                        onChange        : (inst, ui) => {
                            ui.xtalStartupMonitorTime.hidden = inst.syspllConfig == "BC_CFG_PLL_NOPLL" || inst.syspllSource == "BC_CFG_PLL_SOURCE_SYSOSC"
                        }
                    },
                    {
                        // .SYSPLL_SETTLING_TIME
                        name            : "syspllSettlingTime",
                        displayName     : "SYSPLL Settling Time",
                        description     : "System PLL settling time in microseconds",
                        hidden          : true,
                        default         : 0xC8,
                        range           : [0, 0xFF]
                    },
                    {
                        // .XTAL_STARTUP_MONITOR_TIME
                        name        : "xtalStartupMonitorTime",
                        displayName : "XTAL Startup Monitor Time",
                        description : "XTAL startup monitoring time in microseconds",
                        hidden      : true,
                        default     : 0x08,
                        range       : [0, 0xFF]
                    },
                    {
                        // .SYSPLL_CONFIG_QDIV
                        name        : "syspllConfigQDiv",
                        displayName : "SYSPLL QDIV",
                        hidden      : true,
                        default     : 0x0F,
                        range       : [0, 0xFF]
                    },
                    {
                        // .SYSPLL_CONFIG_RDIV
                        name        : "syspllConfigRDiv",
                        displayName : "SYSPLL RDIV",
                        hidden      : true,
                        default     : 0x00,
                        range       : [0, 0xF]
                    },
                ]
            },
            {
                name            : "GROUP_APP_AUTH_CHECK_CONFIG",
                displayName     : "Application Authentication Configuration",
                longDescription : longDescription["GROUP_APP_AUTH_CHECK_CONFIG"],
                config          : [
                    {
                        // .SECURE_BOOT_MODE
                        name            : "secureBootMode",
                        displayName     : "Application Authentication Mode",
                        default         : "BC_CFG_SECURE_BOOT_DIS",
                        options         : getOptions("SECURE_BOOT_MODE"),
                        onChange        : (inst, ui) => {
                            ui.appAuthStartAddress.hidden = inst.secureBootMode == "BC_CFG_SECURE_BOOT_DIS"
                            ui.appAuthLength.hidden       = inst.secureBootMode == "BC_CFG_SECURE_BOOT_DIS"
                            ui.appAuthCRCValue.hidden     = inst.secureBootMode != "BC_CFG_SECURE_BOOT_CRC_EN"
                            for(let i=0; i<8; i++)
                                ui["appHash" + i].hidden  = inst.secureBootMode != "BC_CFG_SECURE_BOOT_HASH_EN"
                        }
                    },
                    {
                        // .USER_SECURE_APP_START_ADDR
                        name            : "appAuthStartAddress",
                        displayName     : "Authentication Start Address",
                        description     : "The starting address for application authentication (must be in MAIN flash region)",
                        hidden          : true,
                        displayFormat   : "hex",
                        default         : 0xFFFFFFFF,
                        range           : [0, 0xFFFFFFFF]
                    },
                    {
                        // .USER_SECURE_APP_LENGTH
                        name            : "appAuthLength",
                        displayName     : "Authentication Region Length",
                        description     : "The length of the application region to authenticate",
                        hidden          : true,
                        displayFormat   : "hex",
                        default         : 0xFFFFFFFF,
                        range           : [0, 0xFFFFFFFF]
                    },
                    {
                        // .USER_SECURE_APP_HASH[0] is used as expected CRC
                        name            : "appAuthCRCValue",
                        displayName     : "Expected CRC-32 Value",
                        description     : "The expected CRC-32 value to compare during boot",
                        hidden          : true,
                        displayFormat   : "hex",
                        default         : 0xFFFFFFFF,
                        range           : [0, 0xFFFFFFFF]
                    },
                    // .USER_SECURE_APP_HASH
                    ...createPWConfig("appHash", true, 8),
                ]
            },
            {
                // .CSC_EXISTS
                name        : "cscExists",
                displayName : "Enable CSC Policy",
                description : "Enable / disable the CSC policy in SYSCTL",
                default     : false,
            },
            {
                // .DEBUG_HOLD
                name        : "debugHold",
                displayName : "Debug Hold",
                description : "Controls the release of debug access until INITDONE is issued.",
                longDescription : longDescription["debugHold"],
                default     : false,
            },
            {
                // .FLASH_BANK_SWAP_POLICY
                name        : "flashBankSwap",
                displayName : "Enable Flash Bank Swap Policy",
                description : "Enable / Disable the Flash Bank Swap Policy in SYSCTL",
                default     : false,
            },
            {
                // .FAST_BOOT_MODE
                name            : "fastBootMode",
                displayName     : "Enable Fast Boot Mode",
                description     : "Enable Fast Boot Mode",
                longDescription : longDescription["fastBootMode"],
                default         : false,
            },
            {
                // .BOOTLOADER_MODE
                name            : "bslMode",
                displayName     : "Enable BSL",
                longDescription : longDescription["bslMode"],
                default         : true,
            },
            {
                /* BOOTCRC */
                name            : "bootCRC",
                displayName     : "Expected BCR Configuration CRC",
                description     : "The expected CRC value to test against during boot",
                longDescription : longDescription["bootCRC"],
                displayFormat   : "hex",
                default         : 0x0,
                getValue        : (inst) => {
                    return calculateBCRCRC(inst);
                },
            },
        ]
    },


    /****** BSL CONFIGURATION *******/
    {
        name            : "GROUP_BSL",
        displayName     : "Bootstrap Loader (BSL) Configuration",
        description     : "",
        longDescription : longDescription["GROUP_BSL"],
        config          : [
            {
                // BSL.PASSWORD
                name            : "GROUP_BSL_ACCESS_PW",
                displayName     : "BSL Access Password",
                longDescription : longDescription["sha256"],
                collapsed       : false,
                config          : createPWConfig("bslPW", false, 8),
            },
            {
                name            : "GROUP_BSL_GPIO_INVOKE_CONFIG",
                displayName     : "BSL GPIO Invoke Configuration",
                description     : "",
                config          : [
                    {
                        // BCR.BSL_PIN_INVOKE
                        name        : "bslInvokePinCheck",
                        displayName : "Enable BSL Invoke Pin Check",
                        default     : true,
                        onChange    : (inst, ui) => {
                            ui.bslDefaultInvokePin.hidden = !inst.bslInvokePinCheck
                            ui.bslInvokePin.hidden        = !inst.bslInvokePinCheck
                            ui.bslInvokePinLevel.hidden   = !inst.bslInvokePinCheck
                        }
                    },
                    {
                        name        : "bslDefaultInvokePin",
                        displayName : "Use Default BSL Invoke Pin",
                        default     : true,
                        onChange    : (inst, ui) => {
                            if(inst.bslDefaultInvokePin) {
                                inst.bslInvokePin             = options.DEFAULT_BSL_INVOKE_PIN_NUM
                                inst.bslInvokePinLevel        = options.DEFAULT_BSL_INVOKE_PIN_LVL
                                ui.bslInvokePin.readOnly      = true
                                ui.bslInvokePinLevel.readOnly = true
                            }
                            else {
                                ui.bslInvokePin.readOnly      = false
                                ui.bslInvokePinLevel.readOnly = false
                            }
                        }
                    },
                    {
                        name        : "bslInvokePin",
                        displayName : "BSL Invoke Pin",
                        readOnly    : true,
                        default     : options.DEFAULT_BSL_INVOKE_PIN_NUM,
                        options     : bslInvokePinOptions,
                    },
                    {
                        name        : "bslInvokePinLevel",
                        displayName : "BSL Invoke Pin Level",
                        readOnly    : true,
                        default     : options.DEFAULT_BSL_INVOKE_PIN_LVL,
                        options     : [
                            { name: 0, displayName: "Low" },
                            { name: 1, displayName: "High" },
                        ],
                    },
                    {
                        // BSL.Pin_data_0
                        name            : "bslInvokePinData0",
                        displayName     : "BSL Invoke Pin Details: Data0",
                        hidden          : true,
                        displayFormat   : "hex",
                        default         : 0,
                        getValue        : (inst) => {
                            // bit 0-6 are used for PINCM index and bit 7 is used for level
                            return getPINCM(inst.bslInvokePin) | (inst.bslInvokePinLevel << 7)
                        }
                    },
                    {
                        // BSL.Pin_data_1
                        name            : "bslInvokePinData1",
                        displayName     : "BSL Invoke Pin Details: Data1",
                        hidden          : true,
                        displayFormat   : "hex",
                        default         : 0,
                        getValue        : (inst) => {
                            // bit 0-4 are used for pin number, 5-6 are used for port number
                            let pinNum = parseInt(Common.getGPIONumber(inst.bslInvokePin))
                            let portNum = parseInt(Common.getGPIOPort(inst.bslInvokePin).replace("GPIO",""))
                            return pinNum | (portNum << 5)
                        },
                    },
                ]
            },
            {
                name            : "GROUP_BSL_UART_PIN_CONFIG",
                displayName     : "BSL UART Pin Configuration",
                config          : [
                    {
                        name        : "uartPeripheral",
                        displayName : "UART Peripheral",
                        readOnly    : true,
                        default     : options.DEFAULT_BSL_UART_INST,
                    },
                    {
                        name        : "uartTXPin",
                        displayName : "UART TX Pin",
                        default     : options.DEFAULT_BSL_UART_TX_PIN,
                        options     : () => getPeripheralPinOptions(options.DEFAULT_BSL_UART_INST, options.BSL_UART_TX_PINMUX_NAME)
                    },
                    {
                        // BSL.BLINTERFACE_PINS.UART_TXD_pad_num
                        name        : "uartTXPadNum",
                        displayName : "UART TX Pad Number",
                        hidden      : true,
                        default     : 0,
                        getValue    : (inst) => {
                            return getPINCM(inst.uartTXPin)
                        }
                    },
                    {
                        // BSL.BLINTERFACE_PINS.UART_TXD_PF_mux_sel
                        name        : "uartTXMux",
                        displayName : "UART TX Mux",
                        hidden      : true,
                        default     : 0,
                        getValue    : (inst) => {
                            return getMuxValue(inst.uartTXPin, options.BSL_UART_TX_PINMUX_NAME)
                        }
                    },
                    {
                        name        : "uartRXPin",
                        displayName : "UART RX Pin",
                        default     : options.DEFAULT_BSL_UART_RX_PIN,
                        options     : () => getPeripheralPinOptions(options.DEFAULT_BSL_UART_INST, options.BSL_UART_RX_PINMUX_NAME)
                    },
                    {
                        // BSL.BLINTERFACE_PINS.UART_RXD_pad_num
                        name        : "uartRXPadNum",
                        displayName : "UART RX Pad Number",
                        hidden      : true,
                        default     : 0,
                        getValue    : (inst) => {
                            return getPINCM(inst.uartRXPin)
                        }
                    },
                    {
                        // BSL.BLINTERFACE_PINS.UART_RXD_PF_mux_sel
                        name        : "uartRXMux",
                        displayName : "UART RX Mux",
                        hidden      : true,
                        default     : 0,
                        getValue    : (inst) => {
                            return getMuxValue(inst.uartRXPin, options.BSL_UART_RX_PINMUX_NAME)
                        }
                    },
                    {
                        // BSL.UART_BAUD_RATE
                        name        : "uartBaudRate",
                        displayName : "UART Baud Rate",
                        default     : "BL_CFG_UART_BAUDRATE_9600",
                        options     : getOptions("UART_BAUD_RATE")
                    }
                ]
            },
            {
                name            : "GROUP_BSL_I2C_PIN_CONFIG",
                displayName     : "BSL I2C Pin Configuration",
                config          : [
                    {
                        name        : "i2cPeripheral",
                        displayName : "I2C Peripheral",
                        readOnly    : true,
                        default     : options.DEFAULT_BSL_I2C_INST,
                    },
                    {
                        name        : "i2cSCLPin",
                        displayName : "I2C SCL Pin",
                        default     : options.DEFAULT_BSL_I2C_SCL_PIN,
                        options     : () => getPeripheralPinOptions(options.DEFAULT_BSL_I2C_INST, options.BSL_I2C_SCL_PINMUX_NAME)
                    },
                    {
                        // BSL.BLINTERFACE_PINS.I2C_SCL_pad_num
                        name        : "i2cSCLPadNum",
                        displayName : "I2C SCL Pad Number",
                        hidden      : true,
                        default     : 0,
                        getValue    : (inst) => {
                            return getPINCM(inst.i2cSCLPin)
                        }
                    },
                    {
                        // BSL.BLINTERFACE_PINS.I2C_SCL_PF_mux_sel
                        name        : "i2cSCLMux",
                        displayName : "I2C SCL Mux",
                        hidden      : true,
                        default     : 0,
                        getValue    : (inst) => {
                            return getMuxValue(inst.i2cSCLPin, options.BSL_I2C_SCL_PINMUX_NAME)
                        }
                    },
                    {
                        name        : "i2cSDAPin",
                        displayName : "I2C SDA Pin",
                        default     : options.DEFAULT_BSL_I2C_SDA_PIN,
                        options     : () => getPeripheralPinOptions(options.DEFAULT_BSL_I2C_INST, options.BSL_I2C_SDA_PINMUX_NAME)
                    },
                    {
                        // BSL.BLINTERFACE_PINS.I2C_SDA_pad_num
                        name        : "i2cSDAPadNum",
                        displayName : "I2C SDA Pad Number",
                        hidden      : true,
                        default     : 0,
                        getValue    : (inst) => {
                            return getPINCM(inst.i2cSDAPin)
                        }
                    },
                    {
                        // BSL.BLINTERFACE_PINS.I2C_SDA_PF_mux_sel
                        name        : "i2cSDAMux",
                        displayName : "I2C SDA Mux",
                        hidden      : true,
                        default     : 0,
                        getValue    : (inst) => {
                            return getMuxValue(inst.i2cSDAPin, options.BSL_I2C_SDA_PINMUX_NAME)
                        }
                    },
                    {
                        // BSL.I2C_SLAVE_ADDR
                        name            : "i2cSlaveAddress",
                        displayName     : "I2C Target Address (7-bit)",
                        default         : 0x0048,
                        displayFormat   : "hex",
                        range           : [0, 0x007F],
                    },
                ]
            },
            {
                name            : "GROUP_BSL_MCAN_PIN_CONFIG",
                displayName     : "BSL MCAN Pin Configuration",
                config          : [
                    {
                        name        : "mcanPeripheral",
                        displayName : "MCAN Peripheral",
                        readOnly    : true,
                        default     : options.DEFAULT_BSL_MCAN_INST,
                    },
                    {
                        name        : "mcanTXPin",
                        displayName : "MCAN TX Pin",
                        default     : options.DEFAULT_BSL_MCAN_TX_PIN,
                        options     : () => getPeripheralPinOptions(options.DEFAULT_BSL_MCAN_INST, options.BSL_MCAN_TX_PINMUX_NAME)
                    },
                    {
                        // BSL.BLINTERFACE_PINS.MCAN_TXD_pad_num
                        name        : "mcanTXPadNum",
                        displayName : "MCAN TX Pad Number",
                        hidden      : true,
                        default     : 0,
                        getValue    : (inst) => {
                            return getPINCM(inst.mcanTXPin)
                        }
                    },
                    {
                        // BSL.BLINTERFACE_PINS.MCAN_TXD_PF_mux_sel
                        name        : "mcanTXMux",
                        displayName : "MCAN TX Mux",
                        hidden      : true,
                        default     : 0,
                        getValue    : (inst) => {
                            return getMuxValue(inst.mcanTXPin, options.BSL_MCAN_TX_PINMUX_NAME)
                        }
                    },
                    {
                        name        : "mcanRXPin",
                        displayName : "MCAN RX Pin",
                        default     : options.DEFAULT_BSL_MCAN_RX_PIN,
                        options     : () => getPeripheralPinOptions(options.DEFAULT_BSL_MCAN_INST, options.BSL_MCAN_RX_PINMUX_NAME)
                    },
                    {
                        // BSL.BLINTERFACE_PINS.MCAN_RXD_pad_num
                        name        : "mcanRXPadNum",
                        displayName : "MCAN RX Pad Number",
                        hidden      : true,
                        default     : 0,
                        getValue    : (inst) => {
                            return getPINCM(inst.mcanRXPin)
                        }
                    },
                    {
                        // BSL.BLINTERFACE_PINS.MCAN_RXD_PF_mux_sel
                        name        : "mcanRXMux",
                        displayName : "MCAN RX Mux",
                        hidden      : true,
                        default     : 0,
                        getValue    : (inst) => {
                            return getMuxValue(inst.mcanRXPin, options.BSL_MCAN_RX_PINMUX_NAME)
                        }
                    },
                ]
            },
            {
                // BSL.APP_REV_POINTER
                name            : "appRevPointer",
                displayName     : "Application Version Pointer",
                description     : "Pointer to the version information in MAIN flash",
                longDescription : longDescription["bslAppVersion"],
                displayFormat   : "hex",
                default         : 0xFFFFFFFF,
                range           : [0, 0xFFFFFFFF]
            },
            {
                // BSL.READOUT
                name            : "bslEnableReadOut",
                displayName     : "BSL Read Out Enable",
                description     : "Enables memory read-out via BSL",
                longDescription : longDescription["bslEnableReadOut"],
                default         : true,
            },
            {
                // BSL.SECURITY_ALERT_LEVEL
                name            : "bslSecurityConfig",
                displayName     : "BSL Security Alert Configuration",
                description     : "BSL Security Alert Configuration",
                longDescription : longDescription["bslSecurityConfig"],
                default         : "BL_CFG_SECURITY_IGNORE",
                options         : getOptions("SECURITY_ALERT_LEVEL")
            },
            {
                /* BSL.CRC */
                name            : "bslCRC",
                displayName     : "Expected BSL Configuration CRC",
                description     : "The expected CRC value to test against during boot",
                longDescription : longDescription["bslCRC"],
                displayFormat   : "hex",
                default         : 0x0,
                getValue        : (inst) => {
                    return calculateBSLCRC(inst);
                },
            },
        ]
    }

]

function validate(inst, validation) {
    /*
     * User must acknowledge NONMAIN configuration risks before proceeding with
     * configuration and programming
     */
    if (!inst.nonmainWarning) {
        validation.logError(
            "User must accept Configuration NVM (NONMAIN) configuration risks",
            inst, "nonmainWarning"
        );

        validation.logInfo(
            "Using the Configuration NVM (NONMAIN) has certain risks. Please " +
            "refer to the configuration risks fields's long description by " +
            "clicking the question mark next to the field for more details " +
            "on the risks", inst
        );
    }

    /* Debug security port validation */
    if (!inst.swdEnable) {
        validation.logWarning(
            "When the physical debug port (SW-DP) is disabled, all of the " +
            "SWD-accessible functions (application debug, mass erase, factory " +
            "reset, and TI failure analysis) are not accessible through SWD, " +
            "regardless of their individual configuration.",
            inst, "swdEnable"
        );
    }

    /* XTAL frequency validation for Launchpad and controlSOM */
    if (inst.syspllSource === "BC_CFG_PLL_SOURCE_XTAL_20MHZ") {
        validation.logWarning(
            "The Launchpad and ControlSOM comes with a 25MHz HFXT crystal. While 20MHz " +
            "operation is supported by ROM, it does not match the hardware configuration " +
            "of the Launchpad/ControlSOM. Please ensure this selection matches your hardware setup.",
            inst, "syspllSource"
        );
    }

    /* Fast boot mode and CRC check validation */
    if (inst.fastBootMode)
    {
        validation.logWarning(
            "If enabled, the application CRC check will be bypassed even if " +
            "the CRC check is enabled.",
            inst, "fastBootMode"
        );
    }

    /* Check for same pin used across different BSL modes */
    let pinAssignments = [
        { pin: inst.uartTXPin,  field: "uartTXPin",  label: "UART TX"  },
        { pin: inst.uartRXPin,  field: "uartRXPin",  label: "UART RX"  },
        { pin: inst.i2cSCLPin,  field: "i2cSCLPin",  label: "I2C SCL"  },
        { pin: inst.i2cSDAPin,  field: "i2cSDAPin",  label: "I2C SDA"  },
        { pin: inst.mcanTXPin,  field: "mcanTXPin",  label: "MCAN TX"  },
        { pin: inst.mcanRXPin,  field: "mcanRXPin",  label: "MCAN RX"  },
    ];

    if (inst.bslInvokePinCheck) {
        pinAssignments.push({ pin: inst.bslInvokePin, field: "bslInvokePin", label: "BSL Invoke Pin" });
    }

    for (let i = 0; i < pinAssignments.length; i++) {
        for (let j = i + 1; j < pinAssignments.length; j++) {
            if (pinAssignments[i].pin === pinAssignments[j].pin) {
                validation.logError(
                    `Pin ${pinAssignments[i].pin} is already used as ${pinAssignments[j].label}`,
                    inst, pinAssignments[i].field
                );
                validation.logError(
                    `Pin ${pinAssignments[j].pin} is already used as ${pinAssignments[i].label}`,
                    inst, pinAssignments[j].field
                );
            }
        }
    }
}

/*
 *  ======== base ========
 *  Define the base NONMAIN properties and methods
 */
let base = {
    displayName: "NONMAIN",
    description: "Configuration NVM (NONMAIN) Configurator Module for AM13",
    longDescription: `
The **Configuration NVM (NONMAIN) Configurator** assists the user in modifying the configuration
policies for the start-up boot routines by altering the values programmed into
the Configuration NVM flash region.

After a BOOTRST, the device always executes the start-up boot routines from
read-only memory (ROM) to configure the device for operation before starting
the main application. There are two boot routines: the **boot configuration
routine (BCR)**, and the **bootstrap loader (BSL)**.

The **BCR** sets up the device security policies, configures the device for
operation, and optionally starts the BSL.

The **BSL**, if started by the BCR, can be used to program and/or verify the
device memory (flash and SRAM) through the use of a standard serial
interface (UART or I2C).
`,

    uiAdd: "staticOnly",

    moduleStatic: {
        config,
        validate
    },

    templates: {
        /* trigger generation of ti_sdk_dl_config.[ch] */
        "/bootconfig/nonmain/v0/nonmain.h.xdt": true,
        "/bootconfig/nonmain/v0/nonmain.c.xdt": true,
    }
};

exports = base;
