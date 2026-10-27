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
 *  ======== gsc.syscfg.js ========
 */

"use strict";

let Common = system.getScript("/common");

/*
 * AM13E230x peripheral instances with their privilege access configuration.
 *
 * hasPrivilegeAccess: true  => peripheral has a PPC_PRIVATTRIB_x register
 * defaultPrivileged:  true  => peripheral is privileged at power-on reset
 *                              (reset value = 1h per TRM)
 */
const peripheralInstances = [
    // ANALOG group
    { name: "ADC0",         displayName: "ADC 0",                   type: "ADC",        defaultPrivileged: false, hasPrivilegeAccess: true },
    { name: "ADC1",         displayName: "ADC 1",                   type: "ADC",        defaultPrivileged: false, hasPrivilegeAccess: true },
    { name: "ADC2",         displayName: "ADC 2",                   type: "ADC",        defaultPrivileged: false, hasPrivilegeAccess: true },
    { name: "PGA0",         displayName: "PGA 0",                   type: "PGA",        defaultPrivileged: false, hasPrivilegeAccess: true },
    { name: "PGA1",         displayName: "PGA 1",                   type: "PGA",        defaultPrivileged: false, hasPrivilegeAccess: true },
    { name: "PGA2",         displayName: "PGA 2",                   type: "PGA",        defaultPrivileged: false, hasPrivilegeAccess: true },
    { name: "CMPSS0",       displayName: "CMPSS 0",                 type: "CMPSS",      defaultPrivileged: false, hasPrivilegeAccess: true },
    { name: "CMPSS1",       displayName: "CMPSS 1",                 type: "CMPSS",      defaultPrivileged: false, hasPrivilegeAccess: true },
    { name: "CMPSS2",       displayName: "CMPSS 2",                 type: "CMPSS",      defaultPrivileged: false, hasPrivilegeAccess: true },
    { name: "CMPSS3",       displayName: "CMPSS 3",                 type: "CMPSS",      defaultPrivileged: false, hasPrivilegeAccess: true },

    // COMMUNICATION group
    { name: "S0U0",         displayName: "UniComm S0U0",            type: "Unicomm",    defaultPrivileged: false, hasPrivilegeAccess: true },
    { name: "S0U1",         displayName: "UniComm S0U1",            type: "Unicomm",    defaultPrivileged: false, hasPrivilegeAccess: true },
    { name: "S0U2",         displayName: "UniComm S0U2",            type: "Unicomm",    defaultPrivileged: false, hasPrivilegeAccess: true },
    { name: "S1U3",         displayName: "UniComm S1U3",            type: "Unicomm",    defaultPrivileged: false, hasPrivilegeAccess: true },
    { name: "S1U4",         displayName: "UniComm S1U4",            type: "Unicomm",    defaultPrivileged: false, hasPrivilegeAccess: true },
    { name: "S1U5",         displayName: "UniComm S1U5",            type: "Unicomm",    defaultPrivileged: false, hasPrivilegeAccess: true },
    { name: "S0_COMMON",    displayName: "UniComm S0 Common",       type: "Unicomm",    defaultPrivileged: false, hasPrivilegeAccess: true },
    { name: "S1_COMMON",    displayName: "UniComm S1 Common",       type: "Unicomm",    defaultPrivileged: false, hasPrivilegeAccess: true },
    { name: "MCAN",         displayName: "MCAN",                    type: "MCAN",       defaultPrivileged: false, hasPrivilegeAccess: true },

    // SYSTEM group
    { name: "GPIO0",        displayName: "GPIO 0",                  type: "GPIO",       defaultPrivileged: false, hasPrivilegeAccess: true },
    { name: "GPIO1",        displayName: "GPIO 1",                  type: "GPIO",       defaultPrivileged: false, hasPrivilegeAccess: true },
    { name: "GPIO2",        displayName: "GPIO 2",                  type: "GPIO",       defaultPrivileged: false, hasPrivilegeAccess: true },
    { name: "GPIO3",        displayName: "GPIO 3",                  type: "GPIO",       defaultPrivileged: false, hasPrivilegeAccess: true },
    { name: "DMA",          displayName: "DMA",                     type: "DMA",        defaultPrivileged: true,  hasPrivilegeAccess: true },
    { name: "SYSCTL",       displayName: "System Control",          type: "SYSCTL",     defaultPrivileged: true,  hasPrivilegeAccess: true },
    { name: "IOMUX",        displayName: "IOMUX",                   type: "IOMUX",      defaultPrivileged: false, hasPrivilegeAccess: true },
    { name: "WUC",          displayName: "WUC",                     type: "WUC",        defaultPrivileged: false, hasPrivilegeAccess: true },
    { name: "FRIREGS",      displayName: "FRI Registers",           type: "FRIREGS",    defaultPrivileged: false, hasPrivilegeAccess: true },
    { name: "MEMCFG",       displayName: "Memory Config",           type: "MEMCFG",     defaultPrivileged: false, hasPrivilegeAccess: true },
    { name: "EAM",          displayName: "EAM",                     type: "EAM",        defaultPrivileged: false, hasPrivilegeAccess: true },
    { name: "EPI",          displayName: "EPI",                     type: "EPI",        defaultPrivileged: false, hasPrivilegeAccess: true },
    { name: "XBAR",         displayName: "XBAR (All Config)",       type: "XBAR",       defaultPrivileged: false, hasPrivilegeAccess: true },

    // TIMERS group
    { name: "PWM0",         displayName: "PWM 0",                   type: "TIMER",      defaultPrivileged: false, hasPrivilegeAccess: true },
    { name: "PWM1",         displayName: "PWM 1",                   type: "TIMER",      defaultPrivileged: false, hasPrivilegeAccess: true },
    { name: "PWM2",         displayName: "PWM 2",                   type: "TIMER",      defaultPrivileged: false, hasPrivilegeAccess: true },
    { name: "PWM3",         displayName: "PWM 3",                   type: "TIMER",      defaultPrivileged: false, hasPrivilegeAccess: true },
    { name: "PWM4",         displayName: "PWM 4",                   type: "TIMER",      defaultPrivileged: false, hasPrivilegeAccess: true },
    { name: "ECAP0",        displayName: "ECAP 0",                  type: "TIMER",      defaultPrivileged: false, hasPrivilegeAccess: true },
    { name: "ECAP1",        displayName: "ECAP 1",                  type: "TIMER",      defaultPrivileged: false, hasPrivilegeAccess: true },
    { name: "EQEP0",        displayName: "EQEP 0",                  type: "TIMER",      defaultPrivileged: false, hasPrivilegeAccess: true },
    { name: "EQEP1",        displayName: "EQEP 1",                  type: "TIMER",      defaultPrivileged: false, hasPrivilegeAccess: true },
    { name: "EQEP2",        displayName: "EQEP 2",                  type: "TIMER",      defaultPrivileged: false, hasPrivilegeAccess: true },
    { name: "TIMG4_0",      displayName: "Timer G4_0",              type: "TIMER",      defaultPrivileged: false, hasPrivilegeAccess: true },
    { name: "TIMG12_0",     displayName: "Timer G12_0",             type: "TIMER",      defaultPrivileged: false, hasPrivilegeAccess: true },
    { name: "WWDT",         displayName: "Windowed Watchdog",       type: "WDT",        defaultPrivileged: false, hasPrivilegeAccess: true },

    // SECURITY group
    { name: "CRC",          displayName: "CRC",                     type: "CRC",        defaultPrivileged: true,  hasPrivilegeAccess: true },
    { name: "AES",          displayName: "AES",                     type: "AES",        defaultPrivileged: false, hasPrivilegeAccess: true },
    { name: "DEBUGSS",      displayName: "Debug Subsystem",         type: "DEBUGSS",    defaultPrivileged: true,  hasPrivilegeAccess: true },
    { name: "KEYSTORECTL",  displayName: "Keystore Control",        type: "KEYSTORECTL",defaultPrivileged: false, hasPrivilegeAccess: true },
    { name: "GSC",          displayName: "Global Security Controller", type: "GSC",     defaultPrivileged: true,  hasPrivilegeAccess: true },
    { name: "TINIE",        displayName: "TinyEngine NPU",          type: "COPROC",     defaultPrivileged: false, hasPrivilegeAccess: true },
];

const instanceGroups = {
    ANALOG:        ["ADC", "PGA", "CMPSS"],
    COMMUNICATION: ["Unicomm", "MCAN"],
    SYSTEM:        ["GPIO", "DMA", "SYSCTL", "IOMUX", "WUC", "FRIREGS", "MEMCFG", "EAM", "EPI", "XBAR"],
    TIMERS:        ["TIMER", "WDT"],
    SECURITY:      ["CRC", "AES", "DEBUGSS", "KEYSTORECTL", "GSC", "COPROC"],
};

function generatePeripheralAccessConfig() {
    let configs = [];

    Object.keys(instanceGroups).forEach(groupName => {
        let groupInstances = [];
        instanceGroups[groupName].forEach(type => {
            let typeInstances = peripheralInstances.filter(inst => inst.type === type);
            groupInstances = groupInstances.concat(typeInstances);
        });

        if (groupInstances.length > 0) {
            let groupConfig = {
                name: `group_${groupName.toLowerCase()}`,
                displayName: groupName,
                collapsed: true,
                config: []
            };

            groupInstances.forEach(instance => {
                let instanceConfig = {
                    name: `config_${instance.name.toLowerCase()}`,
                    displayName: instance.displayName,
                    collapsed: false,
                    config: [
                        {
                            name: `privileged_${instance.name.toLowerCase()}`,
                            displayName: "Privileged Access",
                            default: instance.defaultPrivileged || false,
                            description: `Configure privileged access for ${instance.displayName}. ` +
                                `When enabled, only CPU/DMA in privileged mode can access this peripheral. ` +
                                `Unprivileged access generates an NMI logged in the EAM.`
                        }
                    ]
                };

                groupConfig.config.push(instanceConfig);
            });

            configs.push(groupConfig);
        }
    });

    return configs;
}

function generateSRAMConfig() {
    return {
        name: "sram_config",
        displayName: "SRAM Configuration",
        description: "Configure SRAM Privilege Attributes",
        longDescription: `Configure privilege (privileged/non-privileged) attributes for SRAM memory regions.

AM13E230x has NO TrustZone — there is no secure/non-secure SRAM separation.
Only privileged/unprivileged access control is available via the SPC.

The SRAM is divided into 8 pages of 16KB each, with each page further divided into:
  - Two 512B chunks  (offsets 0x000 and 0x200)
  - One 1KB chunk    (offset 0x400)
  - One 2KB chunk    (offset 0x800)
  - Three 4KB chunks (offsets 0x1000, 0x2000, 0x3000)

SPC_PRIVATTRIB0 controls pages 0-3, SPC_PRIVATTRIB1 controls pages 4-7.
Default reset value: 7F7F7F7Fh (all chunks privileged).`,
        config: [
            {
                name: "sram_quick_config",
                displayName: "SRAM Quick Configuration",
                description: "Configure SRAM privilege in larger chunks",
                collapsed: false,
                config: [
                    {
                        name: "privileged_sram_size",
                        displayName: "Privileged SRAM Size (KB)",
                        description: "Amount of SRAM to mark as privileged from start of SRAM (0x20000000)",
                        default: 128,
                        options: Array.from({ length: 9 }, (_, i) => ({
                            name: i * 16,
                            displayName: `${i * 16} KB`
                        })),
                        onChange: function (inst) {
                            updateDetailedSRAMConfig(inst, 'privileged');
                        }
                    }
                ]
            },
            {
                name: "sram_detailed_config",
                displayName: "SRAM Detailed View",
                description: "Per-chunk view of SRAM privilege configuration",
                collapsed: true,
                config: generateDetailedSRAMPages()
            }
        ]
    };
}

/*
 * Generate per-chunk SRAM page configurations.
 * AM13E230x has 8 SRAM pages.
 */
function generateDetailedSRAMPages() {
    const chunks = [
        { size: '512b0', display: 'First 512B',  offset: 0x000 },
        { size: '512b1', display: 'Second 512B', offset: 0x200 },
        { size: '1kb',   display: '1KB',         offset: 0x400 },
        { size: '2kb',   display: '2KB',         offset: 0x800 },
        { size: '4kb0',  display: 'First 4KB',   offset: 0x1000 },
        { size: '4kb1',  display: 'Second 4KB',  offset: 0x2000 },
        { size: '4kb2',  display: 'Third 4KB',   offset: 0x3000 }
    ];

    let pages = [];

    /* AM13E230x: 8 SRAM pages (SPC_PRIVATTRIB0 = pages 0-3, SPC_PRIVATTRIB1 = pages 4-7) */
    for (let pageIndex = 0; pageIndex < 8; pageIndex++) {
        const baseAddress = 0x20000000 + (pageIndex * 0x4000);
        const endAddress  = baseAddress + 0x3FFF;

        let pageConfig = {
            name: `sram_page_${pageIndex}`,
            displayName: `SRAM Page ${pageIndex} (SPC_PRIVATTRIB${pageIndex < 4 ? 0 : 1})`,
            description: `Configure SRAM Page ${pageIndex} (0x${baseAddress.toString(16).toUpperCase()}-0x${endAddress.toString(16).toUpperCase()})`,
            collapsed: true,
            config: []
        };

        chunks.forEach(chunk => {
            pageConfig.config.push({
                name: `p${pageIndex}_${chunk.size}_priv`,
                displayName: `${chunk.display} Chunk - Privileged`,
                description: `Enable privileged-only access for ${chunk.display.toLowerCase()} chunk ` +
                    `(offset 0x${chunk.offset.toString(16).toUpperCase()} in page ${pageIndex})`,
                default: true  /* Default: privileged (matches TRM reset value 7F7F7F7Fh) */
            });
        });

        pages.push(pageConfig);
    }

    return pages;
}

function updateDetailedSRAMConfig(inst, type) {
    if (type !== 'privileged') {
        return;
    }

    const sizeKB = parseInt(inst.privileged_sram_size);
    if (isNaN(sizeKB)) {
        return;
    }

    const pagesNeeded   = Math.floor(sizeKB / 16);
    const remainingKB   = sizeKB % 16;

    /* Reset all detailed privilege configurations */
    for (let pageIndex = 0; pageIndex < 8; pageIndex++) {
        const chunks = ['512b0', '512b1', '1kb', '2kb', '4kb0', '4kb1', '4kb2'];
        chunks.forEach(chunk => {
            const propName = `p${pageIndex}_${chunk}_priv`;
            if (propName in inst) {
                inst[propName] = false;
            }
        });
    }

    /* Set full pages as privileged */
    for (let pageIndex = 0; pageIndex < pagesNeeded && pageIndex < 8; pageIndex++) {
        const chunks = ['512b0', '512b1', '1kb', '2kb', '4kb0', '4kb1', '4kb2'];
        chunks.forEach(chunk => {
            const propName = `p${pageIndex}_${chunk}_priv`;
            if (propName in inst) {
                inst[propName] = true;
            }
        });
    }

    /* Handle partial page */
    if (remainingKB > 0 && pagesNeeded < 8) {
        let remainingBytes = remainingKB * 1024;
        const page = pagesNeeded;

        const chunkSizes = [
            { name: '512b0', size: 512 },
            { name: '512b1', size: 512 },
            { name: '1kb',   size: 1024 },
            { name: '2kb',   size: 2048 },
            { name: '4kb0',  size: 4096 },
            { name: '4kb1',  size: 4096 },
            { name: '4kb2',  size: 4096 }
        ];

        for (const chunk of chunkSizes) {
            if (remainingBytes >= chunk.size) {
                const propName = `p${page}_${chunk.name}_priv`;
                if (propName in inst) {
                    inst[propName] = true;
                }
                remainingBytes -= chunk.size;
            }
        }
    }
}

const FLASH_CONFIG = {
    MAIN_FLASH: {
        BANK_0_BASE:      0x00000000,
        BANK_1_BASE:      0x00040000,
        SECTOR_SIZE:      0x800,   /* 2 KB */
        SECTORS_PER_BANK: 128,
        PROTA_SECTORS:    32,      /* FPC_WEPROTA covers sectors 0-31 */
        PROTB_SECTORS:    96       /* FPC_WEPROTB covers sectors 32-127 */
    },
    NONMAIN_FLASH: {
        BANK_0_BASE:    0x60100000,
        BANK_1_BASE:    0x60100800,
        SECTOR_SIZE:    0x800,     /* 2 KB */
        SECTORS_PER_BANK: 2
    }
};

function generateFlashConfig() {
    return {
        name: "flash_config",
        displayName: "Flash Configuration",
        description: "Configure Flash Protection Attributes",
        longDescription: `Configure write-erase protection (WEP) and privilege access (PRIV) for flash regions.

Flash regions:
  - Main Flash Bank 0: 256 KB, 128 sectors of 2 KB (0x00000000 - 0x0003FFFF)
  - Main Flash Bank 1: 256 KB, 128 sectors of 2 KB (0x00040000 - 0x0007FFFF)
  - NonMain Flash Bank 0/1: 4 KB each (2 sectors of 2 KB)`,
        config: [
            {
                name: "flash_detailed_view",
                displayName: "Flash Detailed View",
                description: "Detailed view of flash protection configuration",
                collapsed: true,
                config: generateDetailedFlashPages()
            }
        ]
    };
}

function generateDetailedFlashPages() {
    let configs = [];

    configs.push({
        name: "main_flash_details",
        displayName: "Main Flash Details",
        collapsed: true,
        config: generateMainFlashSectorConfigs()
    });

    configs.push({
        name: "nonmain_flash_details",
        displayName: "Non-Main Flash Details",
        collapsed: true,
        config: generateNonMainFlashSectorConfigs()
    });

    return configs;
}

function generateMainFlashSectorConfigs() {
    const SECTORS_PER_BANK = FLASH_CONFIG.MAIN_FLASH.SECTORS_PER_BANK;
    const SECTOR_SIZE      = FLASH_CONFIG.MAIN_FLASH.SECTOR_SIZE;
    let configs = [];

    /* Bank 0 */
    let bank0Config = {
        name: "bank_0_sectors",
        displayName: `Bank 0 Sectors (0x${FLASH_CONFIG.MAIN_FLASH.BANK_0_BASE.toString(16).toUpperCase()} - 0x${(FLASH_CONFIG.MAIN_FLASH.BANK_0_BASE + SECTORS_PER_BANK * SECTOR_SIZE - 1).toString(16).toUpperCase()})`,
        description: "Configure protection for Bank 0 sectors",
        collapsed: true,
        config: []
    };

    for (let i = 0; i < SECTORS_PER_BANK; i++) {
        const baseAddr = FLASH_CONFIG.MAIN_FLASH.BANK_0_BASE + (i * SECTOR_SIZE);
        bank0Config.config.push({
            name: `bank_0_sector_${i}`,
            displayName: `Sector ${i} (0x${baseAddr.toString(16).toUpperCase()} - 0x${(baseAddr + SECTOR_SIZE - 1).toString(16).toUpperCase()})`,
            collapsed: true,
            config: [
                {
                    name: `bank_0_s${i}_wep`,
                    displayName: "Write-Erase Protection",
                    description: `Write-Erase Protection for Bank 0 Sector ${i} (FPC_WEPROTA0[${i}] for sectors 0-31, FPC_WEPROTB0 for sectors 32-127)`,
                    default: false
                },
                {
                    name: `bank_0_s${i}_priv`,
                    displayName: "Privileged Access",
                    description: `Privileged access only for Bank 0 Sector ${i} (FPC_PRIVATTRIBA0[${i}] for sectors 0-31, FPC_PRIVATTRIBB0 for sectors 32-127)`,
                    default: true  /* Default: privileged (TRM reset = FFFFFFFFh / FFF0h) */
                }
            ]
        });
    }
    configs.push(bank0Config);

    /* Bank 1 */
    let bank1Config = {
        name: "bank_1_sectors",
        displayName: `Bank 1 Sectors (0x${FLASH_CONFIG.MAIN_FLASH.BANK_1_BASE.toString(16).toUpperCase()} - 0x${(FLASH_CONFIG.MAIN_FLASH.BANK_1_BASE + SECTORS_PER_BANK * SECTOR_SIZE - 1).toString(16).toUpperCase()})`,
        description: "Configure protection for Bank 1 sectors",
        collapsed: true,
        config: []
    };

    for (let i = 0; i < SECTORS_PER_BANK; i++) {
        const baseAddr = FLASH_CONFIG.MAIN_FLASH.BANK_1_BASE + (i * SECTOR_SIZE);
        bank1Config.config.push({
            name: `bank_1_sector_${i}`,
            displayName: `Sector ${i} (0x${baseAddr.toString(16).toUpperCase()} - 0x${(baseAddr + SECTOR_SIZE - 1).toString(16).toUpperCase()})`,
            collapsed: true,
            config: [
                {
                    name: `bank_1_s${i}_wep`,
                    displayName: "Write-Erase Protection",
                    description: `Write-Erase Protection for Bank 1 Sector ${i}`,
                    default: false
                },
                {
                    name: `bank_1_s${i}_priv`,
                    displayName: "Privileged Access",
                    description: `Privileged access only for Bank 1 Sector ${i}`,
                    default: true
                }
            ]
        });
    }
    configs.push(bank1Config);

    return configs;
}

function generateNonMainFlashSectorConfigs() {
    const NONMAIN_SECTORS = FLASH_CONFIG.NONMAIN_FLASH.SECTORS_PER_BANK;
    const SECTOR_SIZE     = FLASH_CONFIG.NONMAIN_FLASH.SECTOR_SIZE;
    let configs = [];

    /* NonMain Bank 0 */
    let bank0Config = {
        name: "nonmain_bank_0_sectors",
        displayName: "Non-Main Flash Bank 0",
        description: "Configure protection for Non-Main Flash Bank 0 (FPC_NONMAIN_PRIVATTRIB0, FPC_WEPROTNONMAIN0)",
        collapsed: false,
        config: []
    };

    for (let i = 0; i < NONMAIN_SECTORS; i++) {
        const baseAddr = FLASH_CONFIG.NONMAIN_FLASH.BANK_0_BASE + (i * SECTOR_SIZE);
        bank0Config.config.push({
            name: `nonmain_bank_0_sector_${i}`,
            displayName: `Sector ${i} (0x${baseAddr.toString(16).toUpperCase()} - 0x${(baseAddr + SECTOR_SIZE - 1).toString(16).toUpperCase()})`,
            collapsed: true,
            config: [
                {
                    name: `nonmain_bank_0_s${i}_wep`,
                    displayName: "Write-Erase Protection",
                    description: `Write-Erase Protection for Non-Main Bank 0 Sector ${i}`,
                    default: false
                },
                {
                    name: `nonmain_bank_0_s${i}_priv`,
                    displayName: "Privileged Access",
                    description: `Privileged access only for Non-Main Bank 0 Sector ${i}`,
                    default: true  /* TRM reset = 00000003h (both sectors privileged) */
                }
            ]
        });
    }
    configs.push(bank0Config);

    /* NonMain Bank 1 */
    let bank1Config = {
        name: "nonmain_bank_1_sectors",
        displayName: "Non-Main Flash Bank 1",
        description: "Configure protection for Non-Main Flash Bank 1 (FPC_NONMAIN_PRIVATTRIB1, FPC_WEPROTNONMAIN1)",
        collapsed: true,
        config: []
    };

    for (let i = 0; i < NONMAIN_SECTORS; i++) {
        const baseAddr = FLASH_CONFIG.NONMAIN_FLASH.BANK_1_BASE + (i * SECTOR_SIZE);
        bank1Config.config.push({
            name: `nonmain_bank_1_sector_${i}`,
            displayName: `Sector ${i} (0x${baseAddr.toString(16).toUpperCase()} - 0x${(baseAddr + SECTOR_SIZE - 1).toString(16).toUpperCase()})`,
            collapsed: true,
            config: [
                {
                    name: `nonmain_bank_1_s${i}_wep`,
                    displayName: "Write-Erase Protection",
                    description: `Write-Erase Protection for Non-Main Bank 1 Sector ${i}`,
                    default: false
                },
                {
                    name: `nonmain_bank_1_s${i}_priv`,
                    displayName: "Privileged Access",
                    description: `Privileged access only for Non-Main Bank 1 Sector ${i}`,
                    default: true
                }
            ]
        });
    }
    configs.push(bank1Config);

    return configs;
}
function generateHideProtectionConfig() {
    return {
        name: "hide_protection",
        displayName: "Hide Protection (HDP) Configuration",
        description: "Configure Hide Protection (HDP) for flash regions",
        longDescription: `Configure Hide Protection (HDP) for flash memory regions.

HDP allows an application to execute a section of code one time and prevent
subsequent read or execute access to that code. Useful for second-stage
authentication code and protecting stored symmetric/private keys.

HDP State Machine:
  READY  -> ARMED (CPU enters HDP region) -> ENABLED (CPU exits HDP region)
Once ENABLED, any access to the HDP region generates an NMI.

All HDP registers are write-once. A BOOTRST is required to reconfigure.`,
        collapsed: true,
        config: [
            /* Bank 0 HDP settings */
            {
                name: "bank0StartSector",
                displayName: "Bank 0 HDP Start Sector",
                description: "Starting sector number for Bank 0 hide protection (FPC_HDPPROT0_CONFIG.HDPSTART, write-once)",
                default: 255,
                range: [0, 255]
            },
            {
                name: "bank0EndSector",
                displayName: "Bank 0 HDP End Sector",
                description: "Ending sector number for Bank 0 hide protection (FPC_HDPPROT0_CONFIG.HDPEND, write-once). Must be >= StartSector.",
                default: 0,
                range: [0, 255]
            },
            {
                name: "bank0HdpAccDis",
                displayName: "Bank 0 HDP Access Disable",
                description: "Disable access to Bank 0 HDP region (FPC_HDPPROT_CONTROL.HDPPROT0ACCDIS, write-1-to-set)",
                default: false
            },

            /* Bank 1 HDP settings */
            {
                name: "bank1StartSector",
                displayName: "Bank 1 HDP Start Sector",
                description: "Starting sector number for Bank 1 hide protection (FPC_HDPPROT1_CONFIG.HDPSTART, write-once)",
                default: 255,
                range: [0, 255]
            },
            {
                name: "bank1EndSector",
                displayName: "Bank 1 HDP End Sector",
                description: "Ending sector number for Bank 1 hide protection (FPC_HDPPROT1_CONFIG.HDPEND, write-once). Must be >= StartSector.",
                default: 0,
                range: [0, 255]
            },
            {
                name: "bank1HdpAccDis",
                displayName: "Bank 1 HDP Access Disable",
                description: "Disable access to Bank 1 HDP region (FPC_HDPPROT_CONTROL.HDPPROT1ACCDIS, write-1-to-set)",
                default: false
            },

            /* Global HDP enable */
            {
                name: "hdpEnable",
                displayName: "Enable HDP Mode",
                description: "Enable Hide Protection mode (FPC_HDPEN_CONTROL.HDPEN, write-1-to-set). Typically set in OTP during provisioning.",
                default: false
            },

            /* NONMAIN HDP access disable */
            {
                name: "nonmain0HdpAccDis",
                displayName: "NonMain Bank 0 HDP Access Disable",
                description: "Disable HDP access to NonMain Bank 0 region (FPC_NONMAIN0_HDPPROT_CONTROL.HDPROTACCDIS)",
                default: false
            },
            {
                name: "nonmain1HdpAccDis",
                displayName: "NonMain Bank 1 HDP Access Disable",
                description: "Disable HDP access to NonMain Bank 1 region (FPC_NONMAIN1_HDPPROT_CONTROL.HDPROTACCDIS)",
                default: false
            },
        ]
    };
}

/*
 * GSC Lock configuration.
 * Allows locking individual GSC configuration regions.
 * KEY = 0xA551 to unlock; GSC_COMMIT makes lock permanent until BOOTRST.
 */
function generateLockConfig() {
    return {
        name: "gsc_lock_config",
        displayName: "GSC Lock Configuration",
        description: "Lock GSC configuration regions (GSC_LOCK register)",
        longDescription: `Lock individual GSC configuration regions to prevent modification.

Write KEY=0xA551 along with the lock bit to lock a region.
Once locked, writes to the corresponding registers are ignored.

Use GSC_COMMIT to permanently commit the lock (cannot be undone without BOOTRST).

Lockable regions (GSC_LOCK bits):
  - ATTRIBVIOL_CONFIG (bit 0): SPC/PPC/FPC attribute violation config registers
  - PPC_AATRIB (bit 1): PPC_SECATTRIB_* and PPC_PRIVATTRIB_* registers
  - SPC_AATRIB (bit 2): SPC_SECATTRIB_* and SPC_PRIVATTRIB_* registers
  - FPPC_AATRIB (bit 3): FPC_SECATTRIB_* and FPC_PRIVATTRIB_* registers
  - VTOR (bit 5): VTOR_* registers
  - DTB_MUXSEL (bit 7): DTB_MUX_SEL registers`,
        collapsed: true,
        config: [
            {
                name: "lock_attribviol",
                displayName: "Lock Attribute Violation Config",
                description: "Lock SPC/PPC/FPC attribute violation configuration registers",
                default: false
            },
            {
                name: "lock_ppc_attrib",
                displayName: "Lock PPC Attribute Registers",
                description: "Lock PPC_PRIVATTRIB_* registers",
                default: false
            },
            {
                name: "lock_spc_attrib",
                displayName: "Lock SPC Attribute Registers",
                description: "Lock SPC_PRIVATTRIB_* registers",
                default: false
            },
            {
                name: "lock_fpc_attrib",
                displayName: "Lock FPC Attribute Registers",
                description: "Lock FPC_PRIVATTRIBA/B_* and FPC_PRIVATTRIB_* registers",
                default: false
            },
            {
                name: "lock_vtor",
                displayName: "Lock VTOR Register",
                description: "Lock VTOR_NS register",
                default: false
            },
            {
                name: "commit_locks",
                displayName: "Commit Lock Configuration",
                description: "Permanently commit lock configuration via GSC_COMMIT (KEY=0xA442). Cannot be undone without BOOTRST.",
                default: false
            }
        ]
    };
}

let gscConfig = [
    {
        name: "GROUP_PERIPHERAL_ACCESS",
        displayName: "Peripheral Access Control",
        collapsed: true,
        config: generatePeripheralAccessConfig()
    },
    generateSRAMConfig(),
    generateFlashConfig(),
    generateHideProtectionConfig(),
    generateLockConfig()
];

/*!
 *  ======== validate ========
 *  Validate this module's configuration
 */
function validate(inst, validation) {
    validatePeripheralAccess(inst, validation);
    validateHDPConfig(inst, validation);
}

function validatePeripheralAccess(inst, validation) {
    /* No additional validation needed for privilege-only access control */
}

function validateHDPConfig(inst, validation) {
    /* Validate Bank 0 HDP */
    if (inst.bank0StartSector < inst.bank0EndSector) {
        /* Valid: HDPSTART < HDPEND means range protection */
    } else if (inst.bank0StartSector === inst.bank0EndSector) {
        /* Valid: exactly 1 sector */
    } else if (inst.bank0StartSector > inst.bank0EndSector &&
               !(inst.bank0StartSector === 255 && inst.bank0EndSector === 0)) {
        /* Invalid: HDPSTART > HDPEND (except default reset state 0xFF/0x00) */
        validation.logWarning(
            "Bank 0: HDPSTART > HDPEND is an invalid HDP configuration (no hide protection will be applied). " +
            "Set HDPSTART <= HDPEND for valid protection.",
            inst, "bank0StartSector"
        );
    }

    /* Validate Bank 1 HDP */
    if (inst.bank1StartSector > inst.bank1EndSector &&
        !(inst.bank1StartSector === 255 && inst.bank1EndSector === 0)) {
        validation.logWarning(
            "Bank 1: HDPSTART > HDPEND is an invalid HDP configuration (no hide protection will be applied). " +
            "Set HDPSTART <= HDPEND for valid protection.",
            inst, "bank1StartSector"
        );
    }

    /* Warn if HDP access disable is set without HDP enable */
    if ((inst.bank0HdpAccDis || inst.bank1HdpAccDis) && !inst.hdpEnable) {
        validation.logWarning(
            "HDP access disable is set but HDP mode is not enabled. " +
            "Enable HDP mode (FPC_HDPEN_CONTROL.HDPEN) for hide protection to take effect.",
            inst, "hdpEnable"
        );
    }
}

let devSpecific = {
    config: gscConfig,
    validate: validate
};

let soc = system.getScript(`/soc/${Common.getSocName()}/drivers`);

let base = {
    displayName: "GSC",
    description: "Global Security Controller",
    views: [
        {
            name: "/drivers/gsc/" + soc.getDriverVer("gsc") + "/gsc_summary",
            displayName: "GSC Security Summary",
            viewType: "markdown"
        }
    ],
    longDescription: `
The Global Security Controller (GSC) module for AM13E230x provides:

* **Peripheral Access Control (PPC)**: Configure privileged/unprivileged access for each peripheral.
  Unprivileged access to a privileged peripheral generates an NMI logged in the EAM.

* **SRAM Access Control (SPC)**: Configure privileged/unprivileged access per 16 KB page
  and per variable-sized chunk (3x4KB + 1x2KB + 1x1KB + 2x512B per page).

* **Flash Access Control (FPC)**: Configure write-erase protection and privileged access
  per 2 KB sector for Main, NonMain flash regions.

* **Hide Protection (HDP)**: Execute-once protection for flash code regions.

* **Configuration Lock**: Lock individual GSC regions to prevent modification.
`,
    defaultInstanceName: "CONFIG_GSC_",
    config: gscConfig,
    templates: {
        configc: "/drivers/gsc/" + soc.getDriverVer("gsc") + "/dl_gsc_config.c.xdt",
        configh: "/drivers/gsc/" + soc.getDriverVer("gsc") + "/dl_gsc_config.h.xdt",
        Call: true,
        Reset: true,
        Power: true,
        Pinmux: true,
        Function: true
    },
    validate: validate,
    maxInstances: 1
};

exports = base;
