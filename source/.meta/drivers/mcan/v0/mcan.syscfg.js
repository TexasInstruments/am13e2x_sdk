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
 *  ======== MCAN.js ========
 */

"use strict";

let common = system.getScript("/common");
let soc = system.getScript(`/soc/${common.getSocName()}/drivers`);
let mcanConfigOptions = system.getScript("/driverlib/device_driverlib_peripherals/"+common.getSocName()+"/dl_mcan.js");

let mcan_ram_max_size_bytes = 1024

/* Element sizes in bytes for different configurations */
const elemSizeMap = {
    "DL_MCAN_ELEM_SIZE_8BYTES": 16,   /* 8 bytes header + 8 bytes data */
    "DL_MCAN_ELEM_SIZE_12BYTES": 20,  /* 8 bytes header + 12 bytes data */
    "DL_MCAN_ELEM_SIZE_16BYTES": 24,  /* 8 bytes header + 16 bytes data */
    "DL_MCAN_ELEM_SIZE_20BYTES": 28,  /* 8 bytes header + 20 bytes data */
    "DL_MCAN_ELEM_SIZE_24BYTES": 32,  /* 8 bytes header + 24 bytes data */
    "DL_MCAN_ELEM_SIZE_32BYTES": 40,  /* 8 bytes header + 32 bytes data */
    "DL_MCAN_ELEM_SIZE_48BYTES": 56,  /* 8 bytes header + 48 bytes data */
    "DL_MCAN_ELEM_SIZE_64BYTES": 72,  /* 8 bytes header + 64 bytes data */
};

/* Standard filter element size: 4 bytes */
const STD_FILTER_ELEM_SIZE = 4;
/* Extended filter element size: 8 bytes */
const EXT_FILTER_ELEM_SIZE = 8;
/* TX Event FIFO element size: 8 bytes */
const TX_EVENT_ELEM_SIZE = 8;

/*
 * Calculate the size of a message RAM section
 */
function calcSectionSize(inst, section) {
    switch(section) {
        case "stdFilter":
            return inst.lss * STD_FILTER_ELEM_SIZE;
        case "extFilter":
            return inst.lse * EXT_FILTER_ELEM_SIZE;
        case "txBuffer":
            return (inst.txBufNum + inst.txFIFOSize) * (elemSizeMap[inst.txBufElemSize] || 72);
        case "txEventFIFO":
            return inst.txEventFIFOSize * TX_EVENT_ELEM_SIZE;
        case "rxFIFO0":
            return inst.rxFIFO0size * (elemSizeMap[inst.rxFIFO0ElemSize] || 72);
        case "rxFIFO1":
            return inst.rxFIFO1size * (elemSizeMap[inst.rxFIFO1ElemSize] || 72);
        case "rxBuffer":
            /* RX Buffer size depends on configuration - assume at least 1 element */
            return elemSizeMap[inst.rxBufElemSize] || 72;
        default:
            return 0;
    }
}

/*
 * Get all message RAM sections with their addresses and sizes
 */
function getMsgRamSections(inst) {
    let sections = [];

    /* Standard ID Filter */
    if (inst.lss > 0) {
        sections.push({
            name: "Std ID Filters",
            shortName: "SID",
            start: inst.flssa,
            size: calcSectionSize(inst, "stdFilter"),
            color: "#4CAF50"  /* Green */
        });
    }

    /* Extended ID Filter */
    if (inst.lse > 0) {
        sections.push({
            name: "Ext ID Filters",
            shortName: "EID",
            start: inst.flesa,
            size: calcSectionSize(inst, "extFilter"),
            color: "#2196F3"  /* Blue */
        });
    }

    /* TX Buffers */
    if (inst.txBufNum > 0 || inst.txFIFOSize > 0) {
        sections.push({
            name: "TX Buffers",
            shortName: "TX",
            start: inst.txStartAddr,
            size: calcSectionSize(inst, "txBuffer"),
            color: "#FF9800"  /* Orange */
        });
    }

    /* TX Event FIFO */
    if (inst.txEventFIFOSize > 0) {
        sections.push({
            name: "TX Event FIFO",
            shortName: "TXE",
            start: inst.txEventFIFOStartAddr,
            size: calcSectionSize(inst, "txEventFIFO"),
            color: "#FFC107"  /* Amber */
        });
    }

    /* RX FIFO 0 */
    if (inst.rxFIFO0size > 0) {
        sections.push({
            name: "RX FIFO 0",
            shortName: "RXF0",
            start: inst.rxFIFO0startAddr,
            size: calcSectionSize(inst, "rxFIFO0"),
            color: "#9C27B0"  /* Purple */
        });
    }

    /* RX FIFO 1 */
    if (inst.rxFIFO1size > 0) {
        sections.push({
            name: "RX FIFO 1",
            shortName: "RXF1",
            start: inst.rxFIFO1startAddr,
            size: calcSectionSize(inst, "rxFIFO1"),
            color: "#E91E63"  /* Pink */
        });
    }

    /* RX Buffer - only add if filters are configured to use it */
    /* Filter element config "111" means "Store into Rx Buffer or as debug message" */
    let rxBufUsed = (inst.stdFiltElem === "111" || inst.extFiltElem === "111");
    if (rxBufUsed) {
        sections.push({
            name: "RX Buffer",
            shortName: "RXB",
            start: inst.rxBufStartAddr,
            size: calcSectionSize(inst, "rxBuffer"),
            color: "#00BCD4"  /* Cyan */
        });
    }

    /* Sort by start address */
    sections.sort((a, b) => a.start - b.start);

    return sections;
}

/*
 * Check for overlapping sections
 */
function checkOverlaps(sections) {
    let overlaps = [];
    for (let i = 0; i < sections.length; i++) {
        for (let j = i + 1; j < sections.length; j++) {
            let a = sections[i];
            let b = sections[j];
            let aEnd = a.start + a.size;
            let bEnd = b.start + b.size;

            if (a.start < bEnd && b.start < aEnd) {
                overlaps.push({
                    section1: a.name,
                    section2: b.name,
                    overlapStart: Math.max(a.start, b.start),
                    overlapEnd: Math.min(aEnd, bEnd)
                });
            }
        }
    }
    return overlaps;
}

/*
 * Generate Message RAM Summary text
 */
function generateMsgRamSummary(inst) {
    let sections = getMsgRamSections(inst);
    let overlaps = checkOverlaps(sections);
    let totalUsed = 0;

    let summary = "### Message RAM Layout Summary\n\n";
    summary += "| Section | Start Addr | End Addr | Size (bytes) |\n";
    summary += "|---------|------------|----------|-------------|\n";

    for (let section of sections) {
        let endAddr = section.start + section.size;
        summary += `| ${section.name} | 0x${section.start.toString(16).toUpperCase().padStart(3, '0')} | 0x${endAddr.toString(16).toUpperCase().padStart(3, '0')} | ${section.size} |\n`;
        totalUsed += section.size;
    }

    summary += `\n**Total RAM Used:** ${totalUsed} bytes / ${mcan_ram_max_size_bytes} bytes (${((totalUsed/mcan_ram_max_size_bytes)*100).toFixed(1)}%)\n\n`;

    if (overlaps.length > 0) {
        summary += "⚠️ **WARNING: Overlapping Sections Detected!**\n\n";
        for (let overlap of overlaps) {
            summary += `- **${overlap.section1}** overlaps with **${overlap.section2}** (0x${overlap.overlapStart.toString(16).toUpperCase()} - 0x${overlap.overlapEnd.toString(16).toUpperCase()})\n`;
        }
    } else {
        summary += "✅ **No overlapping sections detected.**\n";
    }

    return summary;
}

/*
 * Generate SVG visualization of Message RAM
 */
function generateMsgRamSVG(inst) {
    let sections = getMsgRamSections(inst);
    let overlaps = checkOverlaps(sections);

    const svgWidth = 600;
    const svgHeight = 400;
    const ramBarX = 50;
    const ramBarY = 60;
    const ramBarWidth = 80;
    const ramBarHeight = 300;
    const legendX = 180;
    const legendY = 60;

    let svg = `<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 ${svgWidth} ${svgHeight}" style="max-width: 100%; height: auto;">`;

    /* Background */
    svg += `<rect x="0" y="0" width="${svgWidth}" height="${svgHeight}" fill="#f5f5f5"/>`;

    /* Title */
    svg += `<text x="${svgWidth/2}" y="30" text-anchor="middle" font-family="Arial, sans-serif" font-size="16" font-weight="bold" fill="#333">MCAN Message RAM Layout (${mcan_ram_max_size_bytes} bytes)</text>`;

    /* RAM Bar outline */
    svg += `<rect x="${ramBarX}" y="${ramBarY}" width="${ramBarWidth}" height="${ramBarHeight}" fill="#e0e0e0" stroke="#333" stroke-width="2"/>`;

    /* Address labels */
    svg += `<text x="${ramBarX - 5}" y="${ramBarY + 10}" text-anchor="end" font-family="monospace" font-size="10" fill="#666">0x000</text>`;
    svg += `<text x="${ramBarX - 5}" y="${ramBarY + ramBarHeight}" text-anchor="end" font-family="monospace" font-size="10" fill="#666">0x${mcan_ram_max_size_bytes.toString(16).toUpperCase()}</text>`;

    /* Draw sections */
    for (let section of sections) {
        let yStart = ramBarY + (section.start / mcan_ram_max_size_bytes) * ramBarHeight;
        let height = (section.size / mcan_ram_max_size_bytes) * ramBarHeight;

        /* Clamp to RAM bounds */
        if (yStart + height > ramBarY + ramBarHeight) {
            height = ramBarY + ramBarHeight - yStart;
        }

        if (height > 0) {
            svg += `<rect x="${ramBarX}" y="${yStart}" width="${ramBarWidth}" height="${height}" fill="${section.color}" stroke="#333" stroke-width="1" opacity="0.8"/>`;

            /* Section label inside bar if enough space */
            if (height > 15) {
                svg += `<text x="${ramBarX + ramBarWidth/2}" y="${yStart + height/2 + 4}" text-anchor="middle" font-family="Arial, sans-serif" font-size="9" fill="white" font-weight="bold">${section.shortName}</text>`;
            }
        }
    }

    /* Mark overlaps with red hatching */
    for (let overlap of overlaps) {
        let yStart = ramBarY + (overlap.overlapStart / mcan_ram_max_size_bytes) * ramBarHeight;
        let height = ((overlap.overlapEnd - overlap.overlapStart) / mcan_ram_max_size_bytes) * ramBarHeight;

        svg += `<defs><pattern id="hatch" patternUnits="userSpaceOnUse" width="4" height="4"><path d="M-1,1 l2,-2 M0,4 l4,-4 M3,5 l2,-2" style="stroke:#ff0000; stroke-width:1"/></pattern></defs>`;
        svg += `<rect x="${ramBarX}" y="${yStart}" width="${ramBarWidth}" height="${height}" fill="url(#hatch)" stroke="red" stroke-width="2"/>`;
    }

    /* Legend */
    svg += `<text x="${legendX}" y="${legendY - 10}" font-family="Arial, sans-serif" font-size="12" font-weight="bold" fill="#333">Legend:</text>`;

    let legendItemY = legendY + 10;
    for (let section of sections) {
        svg += `<rect x="${legendX}" y="${legendItemY - 10}" width="15" height="15" fill="${section.color}" stroke="#333" stroke-width="1"/>`;
        svg += `<text x="${legendX + 22}" y="${legendItemY + 2}" font-family="Arial, sans-serif" font-size="11" fill="#333">${section.name}</text>`;
        svg += `<text x="${legendX + 150}" y="${legendItemY + 2}" font-family="monospace" font-size="10" fill="#666">0x${section.start.toString(16).toUpperCase().padStart(3, '0')} - 0x${(section.start + section.size).toString(16).toUpperCase().padStart(3, '0')} (${section.size}B)</text>`;
        legendItemY += 22;
    }

    /* Free space indicator */
    let totalUsed = sections.reduce((sum, s) => sum + s.size, 0);
    let freeSpace = mcan_ram_max_size_bytes - totalUsed;
    svg += `<rect x="${legendX}" y="${legendItemY - 10}" width="15" height="15" fill="#e0e0e0" stroke="#333" stroke-width="1"/>`;
    svg += `<text x="${legendX + 22}" y="${legendItemY + 2}" font-family="Arial, sans-serif" font-size="11" fill="#333">Free Space</text>`;
    svg += `<text x="${legendX + 150}" y="${legendItemY + 2}" font-family="monospace" font-size="10" fill="#666">${freeSpace} bytes remaining</text>`;
    legendItemY += 30;

    /* Usage bar */
    let usageBarY = legendItemY + 10;
    let usagePercent = (totalUsed / mcan_ram_max_size_bytes) * 100;
    svg += `<text x="${legendX}" y="${usageBarY}" font-family="Arial, sans-serif" font-size="11" font-weight="bold" fill="#333">RAM Usage: ${usagePercent.toFixed(1)}%</text>`;
    svg += `<rect x="${legendX}" y="${usageBarY + 8}" width="200" height="20" fill="#e0e0e0" stroke="#333" stroke-width="1"/>`;
    svg += `<rect x="${legendX}" y="${usageBarY + 8}" width="${Math.min(usagePercent * 2, 200)}" height="20" fill="${usagePercent > 100 ? '#f44336' : '#4CAF50'}" stroke="none"/>`;

    /* Warning for overflow */
    if (totalUsed > mcan_ram_max_size_bytes) {
        svg += `<text x="${legendX}" y="${usageBarY + 50}" font-family="Arial, sans-serif" font-size="12" fill="#f44336" font-weight="bold">⚠️ RAM OVERFLOW: ${totalUsed - mcan_ram_max_size_bytes} bytes over limit!</text>`;
    }

    /* Warning for overlaps */
    if (overlaps.length > 0) {
        svg += `<text x="${legendX}" y="${usageBarY + 70}" font-family="Arial, sans-serif" font-size="12" fill="#f44336" font-weight="bold">⚠️ OVERLAPPING SECTIONS DETECTED!</text>`;
    }

    svg += `</svg>`;

    return svg;
}

var longDescriptionNomBitTimeParam = `
Below Parameters define the length of individual segments of Arbitration Bit Time finally governing the arbitration bit rate.\n
\n
ArbitrationbitTime (Tq) = (NTSEG1 + 1) + (NTSEG2 + 1) + 1\n
ArbitrationBRP =  (NBRP+1)\n
FinalArbitrationBaudRate = CANCLK/( ArbitrationBRP * ArbitrationbitTime)\n`

var longDescriptionDataBitTimeParam = `
Below Parameters define the length of individual segments of Data Bit Time finally governing the data bit rate.\n\n

DatabitTime = (DTSEG1 + 1) + (DTSEG2 + 1) + 1\n
DataBRP =  (DBRP+1)\n
FinalDataBaudRate = CANCLK/( DataBRP * DatabitTime)\n
`

let MCAN_fifoOPMode = [
    {name: "0", displayName : "FIFO blocking mode "},
    {name: "1", displayName : "FIFO overwrite mode"},
];

let config = [
    {
        name: "GROUP_CAN_CLOCK",
        displayName: "MCAN Clock Frequency",
        description: "",
        longDescription: "MCAN clock frequency is configured in SYSCTL Module (CANCLK)",
        collapsed: false,
        config: [
            // Frequency taken from SysCtl - units are Hz
            {
                name: "can_clk_freq",
                hidden: true,
                default: 0,
                getValue: (inst) => {
                    return common.getBUSCLKFreq("MCAN")
                }

            },
            {
                name: "can_clk_freq_disp",
                displayName: "CAN_CLK Frequency",
                description: "CAN_CLK Frequency",
                longDescription: ``,
                default: "0Hz",
                hidden: false,
                getValue: (inst) => {
                    return (common.getUnitPrefix(inst.can_clk_freq)).str + "Hz";
                }
            },
            {
                name: "can_clk_freq_div",
                displayName: "CAN_CLK Frequency Divider",
                description: "Frequency divicer applied after CAN_CLK",
                hidden: false,
                default: "DL_MCAN_CLOCK_DIVIDE_1",
                options     : mcanConfigOptions.DL_MCAN_CLOCK_DIVIDE
            },
            // MCAN frequency = CAN CLK / MCAN divider. Units are in Hz
            {
                name: "mcan_freq",
                hidden: true,
                default: 0,
                getValue: (inst) => {
                    let tempDiv  = parseInt(inst.can_clk_freq_div.slice(-1));
                    let tempFreq = (inst.can_clk_freq / tempDiv);
                    return tempFreq;
                },
            },
            {
                name: "mcan_freq_disp",
                displayName: "MCAN Frequency",
                description: "MCAN Frequency",
                longDescription: `MCAN Frequency = CAN_CLK Frequency / CAN_CLK Frequency Divider`,
                default: "0Hz",
                hidden: false,
                getValue: (inst) => {
                    return (common.getUnitPrefix(inst.mcan_freq)).str + "Hz";
                }
            },
        ]
    },
    {
        name: "BASIC_CONFIG",
        displayName: "MCAN Basic Configuration",
        description: "",
        longDescription: "Basic Configuration for  MCAN ",
        collapsed: false,
        config: [
        {
            name        : "fdMode",
            displayName : "Enable CAN FD Mode",
            description : 'Whether CAN flexible data mode to be enabled.',
            hidden      : false,
            default     : true,
            onChange    : (inst,ui) => {
                if(!inst.fdMode){
                    inst.brsEnable = false;
                    ui.brsEnable.readOnly = true;
                    inst.useCalcDataVal = false;
                    ui.useCalcDataVal.readOnly = true;
                }
                else{
                    ui.brsEnable.readOnly = false;
                    ui.useCalcDataVal.readOnly = !inst.brsEnable;
                }
                onChangeUpdateDataBitFields(inst,ui);
            }
        },
        {
            name        : "brsEnable",
            displayName : "Enable Bit Rate Switching",
            description : 'Whether Bit Rate Switching to be enabled.',
            longDescription: "Send Data at higher rate instead of arbitration rate",
            hidden      : false,
            default     : true,
            onChange    :   (inst,ui) => {
                if(!inst.brsEnable){
                    inst.useCalcDataVal = false;
                    ui.useCalcDataVal.readOnly = true;

                }
                else{
                    ui.useCalcDataVal.readOnly = false;
                }
                onChangeUpdateDataBitFields(inst,ui);

            }
        },
        {
            name        : "loopbackMode",
            displayName : "Enable Loopback Mode",
            description : 'Enable Loopback Mode.',
            longDescription: "Transmitted messages become received messages",
            hidden      : false,
            default     : "disabled",
            options : [
                {name:"disabled", displayName:"Disable filter element"},
                {name:"external", displayName:"Enabled and external"},
                {name:"internal", displayName:"Enabled and internal"},
        ]
        },
        {
            name        : "txpEnable",
            displayName : "Enable Transmit Pause",
            description : 'Enable Transmit Pause.',
            longDescription : "Pause for 2 CAN bit times before next transmission",
            hidden      : false,
            default     : false,
        },
        {
            name        : "efbi",
            displayName : "Enable Edge Filtering",
            description : 'Enable Edge Filtering.',
            longDescription : "Two consecutive dominant time quanta required to detect an edge for hard synchronization",
            hidden      : false,
            default     : false,
        },
        {
            name        : "pxhddisable",
            displayName : "Enable Protocol Exception Handling",
            description : 'Enable Protocol Exception Handling',
            longDescription : "Detection of bits that are reserved for future protocol expansion",
            hidden      : false,
            default     : false,
        },
        {
            name        : "darEnable",
            displayName : "Messages Will Only Be Sent Once",
            description : 'Disable Automatic retransmission of message.',
            longDescription : "If automatic retransmission is disabled, the MCAN module will no longer retransmit when there is a transmission error, NACK, or the MCAN module loses arbitration.",
            hidden      : false,
            default     : false,
        },
        {
            name        : "wkupReqEnable",
            displayName : "Enable Wakeup Request",
            description : 'Enable Wakeup request.',
            hidden      : false,
            default     : false,
        },
        {
            name        : "autoWkupEnable",
            displayName : "Enable Auto-Wakeup",
            description : 'Enable Auto-Wakeup.',
            hidden      : false,
            default     : false,
        },
        {
            name        : "emulationEnable",
            displayName : "Enable Emulation/Debug Suspend",
            description : 'Enable Emulation/Debug Suspend.',
            hidden      : false,
            default     : false,
        },
        {
            name: "GROUP_TDC",
            displayName: "Transmitter Delay Compensation (TDC)",
            config: [
                {
                    name        : "tdcEnable",
                    displayName : "Enable TDC",
                    description : 'Enable Transmitter Delay Compensation.',
                    longDescription : 'Enable Transmitter Delay Compensation.',
                    hidden      : false,
                    onChange    : onChangeUseTdc,
                    default     : false,
                },
                {
                    name        : "tdcConfig_tdcf",
                    displayName : "TDC Filter Window Length (Cycles)",
                    description : 'Transmitter Delay Compensation Filter Window Length (MCAN_CLK Cycles).',
                    hidden      : true,
                    default     : 0xA,
                },
                {
                    name        : "tdcConfig_tdco",
                    displayName : "TDC Offset (Cycles)",
                    description : 'Transmitter Delay Compensation Offset (MCAN_CLK Cycles).',
                    hidden      : true,
                    default     : 0x6,
                },
            ]
        },
        {
            name        : "wdcPreload",
            displayName : "Message RAM Watchdog Preload Value",
            description : 'Message RAM Watchdog Counter Preload Value.',
            hidden      : false,
            isInteger   : true,
            range       : [0,255],
            default     : 0xFF,
        },
        {
            name: "Bit Timing Parameters",
            displayName: "Bit Timing Parameters",
            //TBD: Add long description with image
            config: [
            {
                name: "spPercent",
                displayName: "Desired Sampling Point (%)",
                default: 87.5,
                range: [0.0,100.0], // TODO: add warning if less than 50
            },
            { config:
                [
                    {
                        name: "Arbitration Bit Rate",
                        displayName: "Arbitration Bit Rate",
                        collapsed : false,
                        config: [
                            {
                                name : "desiredNomRate",
                                displayName : "Desired Arbitration Rate (kbits/sec)",
                                default: 500,
                                range : [1,1000],
                            },
                            {
                                name : "useCalcNomVal",
                                displayName : "Use Calculated Arbitration Bit Timing Parameters",
                                description : "Use Calculated Arbitration Bit Timing Parameters",
                                default: true,
                                onChange: onChangeUpdateNomBitFields,
                            },
                            {

                                name: "Arbitration Bit Timing Parameters",
                                displayName: "Arbitration Bit Timing Parameters",
                                longDescription : longDescriptionNomBitTimeParam,
                                config: [
                                    {
                                        name        : "nomRatePrescalar_calc",
                                        displayName : "Arbitration Baud Rate Pre-scaler (NBRP)",
                                        description : 'Arbitration Baud Rate Pre-scaler (NBRP)',
                                        hidden      : false,
                                        readOnly    : true,
                                        default     : 0x7,
                                        getValue: (inst) => {
                                            return getCalcParam(inst,false,"nomRatePrescalar");
                                        }
                                    },
                                    {
                                        name        : "nomRatePrescalar_manual",
                                        displayName : "Arbitration Baud Rate Pre-scaler (NBRP)",
                                        description : 'Arbitration Baud Rate Pre-scaler (NBRP)',
                                        hidden      : true,
                                        readOnly    : false,
                                        range       : [0,511],
                                        default     : 0x0,
                                    },
                                    {
                                        name        : "nomTimeSeg1_calc",
                                        displayName : "Time Before Sample Pt (NTSEG1 Tq)",
                                        description : 'Arbitration Time Segment Before Sample Point (NTSEG1 Tq)',
                                        longDescription : 'Arbitration Time Segment Before sample point (NTSEG1 Tq)',
                                        hidden      : false,
                                        readOnly    : true,
                                        default     : 0x4,
                                        getValue: (inst) => {
                                            return getCalcParam(inst,false,"nomTimeSeg1");
                                        }
                                    },
                                    {
                                        name        : "nomTimeSeg1_manual",
                                        displayName : "Time Before Sample Pt (NTSEG1 Tq)",
                                        description : 'Arbitration Time Segment Before sample point (NTSEG1 Tq)',
                                        longDescription : 'Arbitration Time Segment Before sample point (NTSEG1 Tq)',
                                        hidden      : true,
                                        readOnly    : false,
                                        range : [0,255],
                                        default     : 0x0,
                                    },
                                    {
                                        name        : "nomTimeSeg2_calc",
                                        displayName : "Time After Sample Pt (NTSEG2 Tq)",
                                        description : 'Arbitration Time segment after sample point (NTSEG2 Tq)',
                                        longDescription : 'Arbitration Time segment after sample point (NTSEG2 Tq)',
                                        hidden      : false,
                                        readOnly    : true,
                                        default     : 0x3,
                                        getValue: (inst) => {
                                            return getCalcParam(inst,false,"nomTimeSeg2");
                                        }
                                    },
                                    {
                                        name        : "nomTimeSeg2_manual",
                                        displayName : "Time After Sample Pt (NTSEG2 Tq)",
                                        description : 'Arbitration Time segment after sample point (NTSEG2 Tq)',
                                        longDescription : 'Arbitration Time segment after sample point (NTSEG2 Tq)',
                                        hidden      : true,
                                        readOnly    : false,
                                        range : [0,127],
                                        default     : 0x0,
                                    },
                                    {
                                        name        : "nomSynchJumpWidth_calc",
                                        displayName : "(Re)Synch Jump Width Range (NSJW Tq)",
                                        description : 'Arbitration (Re)Synchronization Jump Width Range (NSJW Tq)',
                                        longDescription : 'Arbitration (Re)Synchronization Jump Width Range (NSJW Tq)',
                                        hidden      : false,
                                        readOnly    : true,
                                        default     : 0x3,
                                        getValue: (inst) => {
                                            return getCalcParam(inst,false,"nomSynchJumpWidth");
                                        }
                                    },
                                    {
                                        name        : "nomSynchJumpWidth_manual",
                                        displayName : "(Re)Synch Jump Width Range (NSJW Tq)",
                                        description : 'Arbitration (Re)Synchronization Jump Width Range (NSJW Tq)',
                                        longDescription : 'Arbitration (Re)Synchronization Jump Width Range (NSJW Tq)',
                                        hidden      : true,
                                        readOnly    : false,
                                        range : [0,127],
                                        default     : 0x0,
                                    },
                                    {
                                        name        : "nomSamplePoint",
                                        displayName : "Actual Arbitration Sampling Point (%)",
                                        hidden      : false,
                                        readOnly    : true,
                                        default     : 0.0,
                                        getValue: (inst) => {
                                            return getCalcParam(inst,false,"nomSamplePoint");
                                        }
                                    },
                                    {
                                        name        : "nomBitRate",
                                        displayName : "Actual Arbitration Bit Rate (kbits/sec)",
                                        hidden      : false,
                                        readOnly    : true,
                                        default     : 0.0,
                                        getValue: (inst) => {
                                            return getCalcParam(inst,false,"nomBitRate");
                                        }
                                    }
                                ]

                            },
                        ]
                    },
            ]
            },
                {
                    name: "Data Bit Rate",
                    displayName: "Data Bit Rate",
                    collapsed : false,
                    config: [
                        {
                            name : "desiredDataRate",
                            displayName : "Desired Data Rate (Mbits/sec)",
                            default: 1.0,
                            range : [0.0,8.0],
                        },
                        {
                            name : "useCalcDataVal",
                            displayName : "Use Calculated Data Bit Timing",
                            description : "Use Calculated Data Bit Timing Parameters",
                            default: true,
                            onChange: onChangeUpdateDataBitFields,
                        },
                    ]
                },
                {
                    name: "Data Bit Timing Parameters",
                    displayName: "Data Bit Timing Parameters",
                    longDescription : longDescriptionDataBitTimeParam,
                    config: [
                        {
                            name        : "dataRatePrescalar_calc",
                            displayName : "Data Baud Rate Pre-scaler (DBRP)",
                            description : 'Data Baud Rate Pre-scaler (DBRP)',
                            hidden      : false,
                            readOnly    : true,
                            default     : 0x3,
                            getValue: (inst) => {
                                return getCalcParam(inst,true,"dataRatePrescalar");
                            }
                        },
                        {
                            name        : "dataRatePrescalar_manual",
                            displayName : "Data Baud Rate Pre-scaler (DBRP)",
                            description : 'Data Baud Rate Pre-scaler (DBRP)',
                            hidden      : true,
                            default     : 0,
                            range : [0,31],
                        },
                        {
                            name        : "dataTimeSeg1_calc",
                            displayName : "Time Before Sample Pt (DTSEG1 Tq)",
                            description : 'Data Time segment before sample point (DTSEG1 Tq)',
                            longDescription : 'Data Time segment before sample point (DTSEG1 Tq)',
                            hidden      : false,
                            readOnly    : true,
                            default     : 0x4,
                            getValue: (inst) => {
                                return getCalcParam(inst,true,"dataTimeSeg1");
                            }
                        },
                        {
                            name        : "dataTimeSeg1_manual",
                            displayName : "Time Before Sample Pt (DTSEG1 Tq)",
                            description : 'Data Time segment before sample point (DTSEG1 Tq)',
                            longDescription : 'Data Time segment before sample point (DTSEG1 Tq)',
                            hidden      : true,
                            default     : 0,
                            range : [0,31],
                        },
                        {
                            name        : "dataTimeSeg2_calc",
                            displayName : "Time After Sample Pt (DTSEG2 Tq)",
                            description : 'Data Time segment after sample point (DTSEG2 Tq)',
                            longDescription : 'Data Time segment after sample point (DTSEG2 Tq)',
                            hidden      : false,
                            readOnly    : true,
                            default     : 0x3,
                            getValue: (inst) => {
                                return getCalcParam(inst,true,"dataTimeSeg2");
                            }
                        },
                        {
                            name        : "dataTimeSeg2_manual",
                            displayName : "Time After Sample Pt (DTSEG2 Tq)",
                            description : 'Data Time segment after sample point (DTSEG2 Tq)',
                            longDescription : 'Data Time segment after sample point (DTSEG2 Tq)',
                            hidden      : true,
                            default     : 0,
                            range : [0,15],
                        },
                        {
                            name        : "dataSynchJumpWidth_calc",
                            displayName : "(Re)Synch Jump Width (DSJW Tq)",
                            description : 'Data (Re)Synchronization Jump Width (DSJW Tq)',
                            longDescription : 'Data (Re)Synchronization Jump Width (DSJW Tq)',
                            hidden      : false,
                            readOnly    : true,
                            default     : 0x3,
                            getValue: (inst) => {
                                return getCalcParam(inst,true,"dataSynchJumpWidth");
                            }
                        },
                        {
                            name        : "dataSynchJumpWidth_manual",
                            displayName : "(Re)Synch Jump Width (DSJW Tq)",
                            description : 'Data (Re)Synchronization Jump Width (DSJW Tq)',
                            longDescription : 'Data (Re)Synchronization Jump Width (DSJW Tq)',
                            hidden      : true,
                            default     : 0,
                            range : [0,15],
                        },
                        {
                            name        : "dataSamplePoint",
                            displayName : "Actual Data Sampling Point (%)",
                            hidden      : false,
                            readOnly    : true,
                            default     : 0.0,
                            getValue: (inst) => {
                                return getCalcParam(inst,true,"dataSamplePoint");
                            }
                        },
                        {
                            name        : "dataBitRate",
                            displayName : "Actual Data Bit Rate (kbits/sec)",
                            hidden      : false,
                            readOnly    : true,
                            default     : 0.0,
                            getValue: (inst) => {
                                return getCalcParam(inst,true,"dataBitRate");
                            }
                        },
                        /* Keeps track of specific calculation errors based on recommendations */
                        {
                            name        : "calcErrors",
                            hidden      : true,
                            default     : "None",
                            getValue: (inst) => {
                                return getCalcErrors(inst);
                            }
                        },
                    ]
                },
            ]
        },
        {
            name: "GROUP_MSGRAMCONFIG",
            displayName: "Message RAM Configuration",
            longDescription: "These parameters configure the MCAN Message RAM for multiple sections. Make sure that none of the sections are overlapping by comparing their start address and end address with each other.",
            config: [
                {
                    name        : "msgRamConfig",
                    displayName : "Enable Message RAM Configuration",
                    description : 'Enable Message RAM Configuration.',
                    hidden      : true,
                    onChange    : onChangeMsgRamConfig,

                    default     : true,
                },
                {
                    name: "GROUP_STD_FILTER",
                    displayName : "Standard ID Filter configuration",
                    config:[
                        {
                            name        : "flssa",
                            displayName : "Std ID Filter List Start Address",
                            description : 'Standard ID Filter List Start Address.',
                            hidden      : false,
                            default     : 0x0,
                            isInteger   : true,
                            range       : [0, mcan_ram_max_size_bytes]
                        },
                        {
                            name        : "lss",
                            displayName : "No of Standard ID Filters",
                            description : 'No of Standard ID Filters.',
                            hidden      : false,
                            default     : 0x1,
                            isInteger   : true,
                        },
                        {
                            name: "GROUP_STD_FILTER_CONFIG",
                            displayName : "Standard ID Filter configuration",
                            collapsed      : true,
                            config:[
                                {
                                    name:"stdFiltElem",
                                    displayName: "Filter Element Configuration",
                                    hidden      : false,
                                    default: "000",
                                    options:[
                                        {name:"000", displayName:"Disable filter element"},
                                        {name:"001", displayName:"Store in Rx FIFO 0 if filter matches"},
                                        {name:"010", displayName:"Store in Rx FIFO 1 if filter matches"},
                                        {name:"011", displayName:"Reject ID if filter matches"},
                                        {name:"100", displayName:"Set priority if filter matches"},
                                        {name:"101", displayName:"Set priority and store in FIFO 0 if filter matches"},
                                        {name:"110", displayName:"Set priority and store in FIFO 1 if filter matches"},
                                        {name:"111", displayName:"Store into Rx Buffer or as debug message"},
                                    ],
                                    onChange: onChangeStdFilterElem,
                                },
                                {
                                    name:"stdFiltType",
                                    displayName: "Filter Type",
                                    hidden      : true,
                                    default: "11",
                                    options:[
                                        {name:"00", displayName:"Range filter from SFID1 to SFID2"},
                                        {name:"01", displayName:"Dual ID filter for SFID1 or SFID2"},
                                        {name:"10", displayName:"Classic filter: SFID1 = filter, SFID2 = mask"},
                                        {name:"11", displayName:"Filter element disabled"},
                                    ],
                                    onChange: onChangeStdFilterType,
                                },
                                {
                                    name:"stdFiltID1",
                                    displayName: "Filter ID 1 (SFID1)",
                                    hidden      : true,
                                    default: 0,
                                    isInteger   : true,
                                    range: [0,2047]
                                },
                                {
                                    name:"stdFiltID2",
                                    displayName: "Filter ID 2 (SFID2)",
                                    hidden      : true,
                                    default: 0,
                                    isInteger   : true,
                                    range: [0,2047]
                                },
                            ]
                        },
                    ]
                },
                {
                    name: "GROUP_EXT_FILTER",
                    displayName :"Extended ID Filter configuration",
                    collapsed: true,
                    config:[
                        {
                            name        : "flesa",
                            displayName : "Extd ID Filter List Start Address",
                            description : 'Extended ID Filter List Start Address.',
                            hidden      : false,
                            default     : 48,
                            isInteger   : true,
                            range       : [0, mcan_ram_max_size_bytes]
                        },
                        {
                            name        : "lse",
                            displayName : "No of Extended ID Filters",
                            description : 'No of Extended ID Filters.',
                            hidden      : false,
                            default     : 1,
                            isInteger   : true,
                        },
                        {
                            name: "GROUP_STD_FILTER_COPNFIG",
                            displayName : "Extended ID Filter configuration",
                            collapsed      : true,
                            config:[
                                {
                                    name:"extFiltElem",
                                    displayName: "Filter Element Configuration",
                                    hidden      : false,
                                    default: "000",
                                    options:[
                                        {name:"000", displayName:"Disable filter element"},
                                        {name:"001", displayName:"Store in Rx FIFO 0 if filter matches"},
                                        {name:"010", displayName:"Store in Rx FIFO 1 if filter matches"},
                                        {name:"011", displayName:"Reject ID if filter matches"},
                                        {name:"100", displayName:"Set priority if filter matches"},
                                        {name:"101", displayName:"Set priority and store in FIFO 0 if filter matches"},
                                        {name:"110", displayName:"Set priority and store in FIFO 1 if filter matches"},
                                        {name:"111", displayName:"Store into Rx Buffer or as debug message"},
                                    ],
                                    onChange: onChangeExtFilterElem,
                                },
                                {
                                    name:"extFiltType",
                                    displayName: "Filter Type",
                                    hidden      : true,
                                    default: "11",
                                    options:[
                                        {name:"00", displayName:"Range filter from EFID1 to EFID2"},
                                        {name:"01", displayName:"Dual ID filter for EFID1 or EFID2"},
                                        {name:"10", displayName:"Classic filter: EFID1 = filter, EFID2 = mask"},
                                        {name:"11", displayName:"Range filter from EFID1 to EFID2 (EFID2 ≥ EFID1), XIDAM mask not applied"},
                                    ],
                                    onChange: onChangeExtFilterType,
                                },
                                {
                                    name:"extFiltID1",
                                    displayName: "Filter ID 1 (EFID1)",
                                    hidden      : true,
                                    default: 0,
                                    range: [0, 536870911],
                                    isInteger   : true,
                                },
                                {
                                    name:"extFiltID2",
                                    displayName: "Filter ID 2 (EFID2)",
                                    hidden      : true,
                                    default: 0,
                                    range: [0, 536870911],
                                    isInteger   : true,
                                },
                            ]
                        },
                    ]
                },
                {
                    name: "GROUP_MSGRAMCONFIG_TX",
                    displayName: "TX MSG RAM",
                    config : [
                        {
                            name        : "txStartAddr",
                            displayName : "TX Buffers Start Address",
                            description : 'TX Buffers Start Address.',
                            hidden      : false,
                            default     : 148,
                            isInteger   : true,
                            range       : [0, mcan_ram_max_size_bytes]
                        },
                        {
                            name        : "txBufNum",
                            displayName : "Number of Dedicated Transmit Buffers",
                            description : 'Number of Dedicated Transmit Buffers.',
                            hidden      : false,
                            default     : 2,
                            isInteger   : true,
                        },
                        {
                            name        : "txFIFOSize",
                            displayName : "No of TX FIFO Elements",
                            description : 'No of TX FIFO Elements.',
                            hidden      : false,
                            default     : 0,
                            isInteger   : true,
                        },
                        {
                            name        : "txBufMode",
                            displayName : "TX FIFO Operation Mode",
                            description : 'TX FIFO Operation Mode.',
                            hidden      : false,
                            default     : "0",
                            options     : [
                                {name: "0", displayName : "TX FIFO operation"},
                                {name: "1", displayName : "TX Queue operation"},
                            ],
                        },
                        {
                            name        : "txBufElemSize",
                            displayName : "TX Buffer Element Size",
                            description : 'TX Buffer Element Size.',
                            hidden      : false,
                            default     : "DL_MCAN_ELEM_SIZE_64BYTES",
                            options     : mcanConfigOptions.DL_MCAN_ELEM_SIZE,
                        },
                        {
                            name        : "txEventFIFOStartAddr",
                            displayName : "TX Event FIFO Start Address",
                            description : 'TX Event FIFO Start Address.',
                            hidden      : false,
                            default     : 164,
                            isInteger   : true,
                            range       : [0, mcan_ram_max_size_bytes]
                        },
                        {
                            name        : "txEventFIFOSize",
                            displayName : "TX Event FIFO Size",
                            description : 'TX Event FIFO Size.',
                            hidden      : false,
                            default     : 2,
                            isInteger   : true,
                        },
                        {
                            name        : "txEventFIFOWaterMark",
                            displayName : "TX Event FIFO Watermark INT Level",
                            description : 'Level For TX Event FIFO Watermark Interrupt.',
                            hidden      : false,
                            default     : 3,
                            isInteger   : true,
                        },
                    ]
                },
                {
                    name: "GROUP_MSGRAMCONFIG_RX",
                    displayName: "RX MSG RAM",
                    config : [
                        {
                            name        : "rxFIFO0startAddr",
                            displayName : "RX FIFO0 Start Address",
                            description : 'RX FIFO0 Start Address.',
                            hidden      : false,
                            default     : 172,
                            isInteger   : true,
                            range       : [0, mcan_ram_max_size_bytes]
                        },
                        {
                            name        : "rxFIFO0size",
                            displayName : "Number of RX FIFO0 Elements",
                            description : 'Number of RX FIFO0 Elements.',
                            hidden      : false,
                            default     : 3,
                            isInteger   : true,
                        },
                        {
                            name        : "rxFIFO0waterMark",
                            displayName : "RX FIFO0 Watermark",
                            description : 'RX FIFO0 Watermark.',
                            hidden      : false,
                            default     : 3,
                            isInteger   : true,
                        },
                        {
                            name        : "rxFIFO0OpMode",
                            displayName : "RX FIFO0 Operation Mode",
                            description : 'RX FIFO0 Operation Mode.',
                            hidden      : false,
                            default     : MCAN_fifoOPMode[0].name,
                            options     : MCAN_fifoOPMode,
                        },
                        {
                            name        : "rxFIFO1startAddr",
                            displayName : "RX FIFO1 Start Address",
                            description : 'RX FIFO1 Start Address.',
                            hidden      : false,
                            default     : 192,
                            isInteger   : true,
                            range       : [0, mcan_ram_max_size_bytes]
                        },
                        {
                            name        : "rxFIFO1size",
                            displayName : "Number of RX FIFO1 Elements",
                            description : 'Number of RX FIFO1 Elements.',
                            hidden      : false,
                            default     : 2,
                            isInteger   : true,
                        },
                        {
                            name        : "rxFIFO1waterMark",
                            displayName : "RX FIFO1 Watermark",
                            description : 'RX FIFO1 Watermark.',
                            hidden      : false,
                            default     : 3,
                            isInteger   : true,
                        },
                        {
                            name        : "rxFIFO1OpMode",
                            displayName : "RX FIFO1 Operation Mode",
                            description : 'RX FIFO1 Operation Mode.',
                            hidden      : false,
                            default     : MCAN_fifoOPMode[0].name,
                            options     : MCAN_fifoOPMode,
                        },
                        {
                            name        : "rxBufStartAddr",
                            displayName : "RX Buffer Start Address",
                            description : 'RX Buffer Start Address.',
                            hidden      : false,
                            default     : 208,
                            isInteger   : true,
                            range       : [0, mcan_ram_max_size_bytes]
                        },
                        {
                            name        : "rxBufElemSize",
                            displayName : "RX Buffer Element Size",
                            description : 'RX Buffer Element Size.',
                            hidden      : false,
                            default     : "DL_MCAN_ELEM_SIZE_64BYTES",
                            options     : mcanConfigOptions.DL_MCAN_ELEM_SIZE,
                        },
                        {
                            name        : "rxFIFO0ElemSize",
                            displayName : "RX FIFO0 Element Size",
                            description : 'RX FIFO0 Element Size.',
                            hidden      : false,
                            default     : "DL_MCAN_ELEM_SIZE_64BYTES",
                            options     : mcanConfigOptions.DL_MCAN_ELEM_SIZE,
                        },
                        {
                            name        : "rxFIFO1ElemSize",
                            displayName : "RX FIFO1 Element Size",
                            description : 'RX FIFO1 Element Size.',
                            hidden      : false,
                            default     : "DL_MCAN_ELEM_SIZE_64BYTES",
                            options     : mcanConfigOptions.DL_MCAN_ELEM_SIZE,
                        },
                    ]
                },
                {
                    name: "GROUP_MSGRAM_SUMMARY",
                    displayName: "Message RAM Summary",
                    longDescription: `
This section provides a visual summary of the MCAN Message RAM layout based on your current configuration.
The visualization shows how the 1024-byte Message RAM is partitioned among different sections:

- **Standard ID Filters (SID)**: 4 bytes per filter element
- **Extended ID Filters (EID)**: 8 bytes per filter element
- **TX Buffers (TX)**: Variable size based on element size configuration
- **TX Event FIFO (TXE)**: 8 bytes per element
- **RX FIFO 0 (RXF0)**: Variable size based on element size configuration
- **RX FIFO 1 (RXF1)**: Variable size based on element size configuration
- **RX Buffer (RXB)**: Variable size based on element size configuration

**Important:** Ensure that no sections overlap by carefully setting start addresses and sizes.
`,
                    collapsed: false,
                    config: [
                        {
                            name: "msgRamSummaryText",
                            displayName: "RAM Layout Summary",
                            description: "Summary of Message RAM allocation",
                            longDescription: "",
                            default: "",
                            getValue: (inst) => {
                                let sections = getMsgRamSections(inst);
                                let totalUsed = sections.reduce((sum, s) => sum + s.size, 0);
                                let usagePercent = ((totalUsed / mcan_ram_max_size_bytes) * 100).toFixed(1);
                                return `${totalUsed} / ${mcan_ram_max_size_bytes} bytes (${usagePercent}%)`;
                            }
                        },
                        {
                            name: "msgRamHasOverlap",
                            displayName: "Overlap Status",
                            description: "Indicates if any RAM sections overlap",
                            default: "",
                            getValue: (inst) => {
                                let sections = getMsgRamSections(inst);
                                let overlaps = checkOverlaps(sections);
                                if (overlaps.length > 0) {
                                    return "⚠️ OVERLAP DETECTED";
                                }
                                return "✅ No overlaps";
                            }
                        },
                        {
                            name: "msgRamStdFilterInfo",
                            displayName: "Std ID Filters",
                            description: "Standard ID Filter section info",
                            default: "",
                            getValue: (inst) => {
                                let size = inst.lss * STD_FILTER_ELEM_SIZE;
                                let endAddr = inst.flssa + size;
                                return `0x${inst.flssa.toString(16).toUpperCase().padStart(3, '0')} - 0x${endAddr.toString(16).toUpperCase().padStart(3, '0')} (${size} bytes, ${inst.lss} elements)`;
                            }
                        },
                        {
                            name: "msgRamExtFilterInfo",
                            displayName: "Ext ID Filters",
                            description: "Extended ID Filter section info",
                            default: "",
                            getValue: (inst) => {
                                let size = inst.lse * EXT_FILTER_ELEM_SIZE;
                                let endAddr = inst.flesa + size;
                                return `0x${inst.flesa.toString(16).toUpperCase().padStart(3, '0')} - 0x${endAddr.toString(16).toUpperCase().padStart(3, '0')} (${size} bytes, ${inst.lse} elements)`;
                            }
                        },
                        {
                            name: "msgRamTxBufInfo",
                            displayName: "TX Buffers",
                            description: "TX Buffer section info",
                            default: "",
                            getValue: (inst) => {
                                let elemSize = elemSizeMap[inst.txBufElemSize] || 72;
                                let numElems = inst.txBufNum + inst.txFIFOSize;
                                let size = numElems * elemSize;
                                let endAddr = inst.txStartAddr + size;
                                return `0x${inst.txStartAddr.toString(16).toUpperCase().padStart(3, '0')} - 0x${endAddr.toString(16).toUpperCase().padStart(3, '0')} (${size} bytes, ${numElems} elements)`;
                            }
                        },
                        {
                            name: "msgRamTxEventInfo",
                            displayName: "TX Event FIFO",
                            description: "TX Event FIFO section info",
                            default: "",
                            getValue: (inst) => {
                                let size = inst.txEventFIFOSize * TX_EVENT_ELEM_SIZE;
                                let endAddr = inst.txEventFIFOStartAddr + size;
                                return `0x${inst.txEventFIFOStartAddr.toString(16).toUpperCase().padStart(3, '0')} - 0x${endAddr.toString(16).toUpperCase().padStart(3, '0')} (${size} bytes, ${inst.txEventFIFOSize} elements)`;
                            }
                        },
                        {
                            name: "msgRamRxFifo0Info",
                            displayName: "RX FIFO 0",
                            description: "RX FIFO 0 section info",
                            default: "",
                            getValue: (inst) => {
                                let elemSize = elemSizeMap[inst.rxFIFO0ElemSize] || 72;
                                let size = inst.rxFIFO0size * elemSize;
                                let endAddr = inst.rxFIFO0startAddr + size;
                                return `0x${inst.rxFIFO0startAddr.toString(16).toUpperCase().padStart(3, '0')} - 0x${endAddr.toString(16).toUpperCase().padStart(3, '0')} (${size} bytes, ${inst.rxFIFO0size} elements)`;
                            }
                        },
                        {
                            name: "msgRamRxFifo1Info",
                            displayName: "RX FIFO 1",
                            description: "RX FIFO 1 section info",
                            default: "",
                            getValue: (inst) => {
                                let elemSize = elemSizeMap[inst.rxFIFO1ElemSize] || 72;
                                let size = inst.rxFIFO1size * elemSize;
                                let endAddr = inst.rxFIFO1startAddr + size;
                                return `0x${inst.rxFIFO1startAddr.toString(16).toUpperCase().padStart(3, '0')} - 0x${endAddr.toString(16).toUpperCase().padStart(3, '0')} (${size} bytes, ${inst.rxFIFO1size} elements)`;
                            }
                        },
                        {
                            name: "msgRamRxBufInfo",
                            displayName: "RX Buffer",
                            description: "RX Buffer section info",
                            default: "",
                            getValue: (inst) => {
                                let elemSize = elemSizeMap[inst.rxBufElemSize] || 72;
                                let size = elemSize;  /* At least 1 element */
                                let endAddr = inst.rxBufStartAddr + size;
                                return `0x${inst.rxBufStartAddr.toString(16).toUpperCase().padStart(3, '0')} - 0x${endAddr.toString(16).toUpperCase().padStart(3, '0')} (${size} bytes)`;
                            }
                        },
                        {
                            name: "msgRamOverlapDetails",
                            displayName: "Overlap Details",
                            description: "Details of any overlapping sections",
                            longDescription: "Shows which sections overlap and the overlap range",
                            default: "",
                            getValue: (inst) => {
                                let sections = getMsgRamSections(inst);
                                let overlaps = checkOverlaps(sections);

                                if (overlaps.length === 0) {
                                    return "None";
                                }

                                let details = [];
                                for (let overlap of overlaps) {
                                    details.push(`${overlap.section1} <-> ${overlap.section2} @ 0x${overlap.overlapStart.toString(16).toUpperCase()}-0x${overlap.overlapEnd.toString(16).toUpperCase()}`);
                                }
                                return details.join("; ");
                            }
                        },
                        {
                            name: "msgRamFreeSpace",
                            displayName: "Free Space",
                            description: "Remaining free space in Message RAM",
                            default: "",
                            getValue: (inst) => {
                                let sections = getMsgRamSections(inst);
                                let totalUsed = sections.reduce((sum, s) => sum + s.size, 0);
                                let freeSpace = mcan_ram_max_size_bytes - totalUsed;
                                if (freeSpace < 0) {
                                    return `OVERFLOW by ${-freeSpace} bytes!`;
                                }
                                return `${freeSpace} bytes available`;
                            }
                        },
                    ]
                },

            ]
        },
        ]
    },
    {
        name: "GROUP_CORECONFIG",
        displayName: "Advanced Configuration",
        config: [
            {
                name        : "additionalCoreConfig",
                displayName : "Enable Additional Core Configuration",
                description : 'Enable Additional Core Configuration.',
                hidden      : false,
                onChange    : onChangeUseAddCon,
                default     : false,
            },
            {
                name        : "monEnable",
                displayName : "Enable Bus Monitoring Mode",
                description : 'Enable Bus Monitoring Mode.',
                hidden      : true,
                default     : false,
            },
            {
                name        : "asmEnable",
                displayName : "Enable Normal CAN Operation",
                description : 'Enable Normal CAN Operation',
                hidden      : true,
                default     : false,
            },
            {
                name        : "tsPrescalar",
                displayName : "Time Stamp Prescaler Value",
                description : 'Time Stamp Prescaler Value.',
                hidden      : true,
                default     : 0xF,
            },
            {
                name        : "tsSelect",
                displayName : "Timestamp Counter Value",
                description : 'Timestamp Counter Value.',
                hidden      : true,
                default     : "0",
                options     : [
                    {name: "0", displayName : "Timestamp counter value always 0x0000"},
                    {name: "1", displayName : "Timestamp counter value incremented according to tsPrescalar"},
                    {name: "2", displayName : "External timestamp counter value used"},
                ],
            },
            {
                name        : "timeoutSelect",
                displayName : "Time-out Counter Source Select",
                description : 'Time-out Counter Source Select.',
                hidden      : true,
                default     : "DL_MCAN_TIMEOUT_SELECT_CONT",
                options     : mcanConfigOptions.DL_MCAN_TIMEOUT_SELECT
            },
            {
                name        : "timeoutPreload",
                displayName : "Start Value Of The Timeout Counter",
                description : 'Start Value Of The Timeout Counter.',
                hidden      : true,
                default     : 0xFFFF,
            },
            {
                name        : "timeoutCntEnable",
                displayName : "Enable Time-out Counter",
                description : 'Enable Time-out Counter.',
                hidden      : true,
                default     : false,
            },
            {
                name        : "rrfe",
                displayName : "Reject Remote Frames Extended",
                description : 'Reject Remote Frames Extended.',
                hidden      : true,
                default     : false,
            },
            {
                name        : "rrfs",
                displayName : "Reject Remote Frames Standard",
                description : 'Reject Remote Frames Standard.',
                hidden      : true,
                default     : false,
            },
            {
                name        : "anfe",
                displayName : "Accept Non-matching Frames Extended",
                description : 'Accept Non-matching Frames Extended.',
                hidden      : true,
                default     : "0",
                options     : [
                    {name: "0", displayName : "Accept in Rx FIFO 0"},
                    {name: "1", displayName : "Accept in Rx FIFO 1"},
                    {name: "2", displayName : "Reject"},
                ],
            },
            {
                name        : "anfs",
                displayName : "Accept Non-matching Frames Standard",
                description : 'Accept Non-matching Frames Standard.',
                hidden      : true,
                default     : "0",
                options     : [
                    {name: "0", displayName : "Accept in Rx FIFO 0"},
                    {name: "1", displayName : "Accept in Rx FIFO 1"},
                    {name: "2", displayName : "Reject"},
                ],
            },
        ]
    },
    {
        name: "GROUP_INT",
        displayName: "Interrupts",
        config: [
            {
                name        : "enableInterrupt",
                displayName : "Enable Interrupt",
                description : 'To Enable CAN Interrupts.',
                hidden      : false,
                onChange    : onChangeEnableInterrupt,
                default     : false,
            },
            {
                name        : "registerInterrupt",
                displayName : "Register interrupt In The Core",
                default     : false
            },
            {
                name: "mcanInt",
                displayName: "MCAN Interrupts",
                config: [
                    {
                        name        : "interruptFlags",
                        displayName : "Enable MCAN Interrupts",
                        description : 'Which Interrupts to enable.',
                        hidden      : true,
                        minSelections : 0,
                        default     : [],
                        options     : mcanConfigOptions.DL_MCAN_INTR_SRC,
                    },
                    {
                        name        : "interruptLine",
                        displayName : "Enable MCAN Line Interrupts",
                        description : 'Which MCAN Line Interrupts to enable',
                        hidden      : true,
                        minSelections : 0,
                        default     : [],
                        options     : mcanConfigOptions.DL_MCAN_INTR_LINE_NUM
                    },
                    {
                        name        : "interruptLine0Flag",
                        displayName : "Interrupts To Trigger In Line0",
                        description : 'Interrupts To Trigger In Line0.',
                        hidden      : true,
                        minSelections : 0,
                        default     : [],
                        options     : mcanConfigOptions.DL_MCAN_INTR_SRC,

                    },
                    {
                        name        : "interruptLine1Flag",
                        displayName : "Interrupts To Trigger In Line1",
                        description : 'Interrupts To Trigger In Line1.',
                        hidden      : true,
                        minSelections : 0,
                        default     : [],
                        options     : mcanConfigOptions.DL_MCAN_INTR_SRC,

                    },
                ]
            },
            {
                name: "m0Int",
                displayName: "Interrupts",
                config: [
                    {
                        name        : "m0interrupts",
                        displayName : "Enable MCAN Interrupts",
                        description : 'Which Interrupts to enable.',
                        hidden      : true,
                        minSelections : 0,
                        default     : [],
                        options     : mcanConfigOptions.DL_MCAN_INTERRUPT_IMASK,
                    },
                ]
            }
        ]
    },
];

/* Add Pinmux Peripheral Configuration group */
config = config.concat(common.getGPIOGroupConfig());

/************************* Basic onChange functions *******************************/
/* onChange functions for Basic Configurations */

function onChangeUpdateNomBitFields(inst, ui)
{
    let state = inst.useCalcNomVal
    ui.nomRatePrescalar_calc.hidden = !state;
    ui.nomRatePrescalar_manual.hidden = state;
    ui.nomTimeSeg1_calc.hidden = !state;
    ui.nomTimeSeg1_manual.hidden = state;
    ui.nomTimeSeg2_calc.hidden = !state;
    ui.nomTimeSeg2_manual.hidden = state;
    ui.nomSynchJumpWidth_calc.hidden = !state;
    ui.nomSynchJumpWidth_manual.hidden = state;
    ui.nomSamplePoint.hidden = !state;
    ui.nomBitRate.hidden = !state;

}

function onChangeUpdateDataBitFields(inst, ui)
{
    let state = inst.useCalcDataVal
    ui.dataRatePrescalar_calc.hidden = !state;
    ui.dataRatePrescalar_manual.hidden = state;
    ui.dataTimeSeg1_calc.hidden = !state;
    ui.dataTimeSeg1_manual.hidden = state;
    ui.dataTimeSeg2_calc.hidden = !state;
    ui.dataTimeSeg2_manual.hidden = state;
    ui.dataSynchJumpWidth_calc.hidden = !state;
    ui.dataSynchJumpWidth_manual.hidden = state;
    ui.dataSamplePoint.hidden = !state;
    ui.dataBitRate.hidden = !state;
}

function onChangeMsgRamConfig(inst, ui)
{
    if (inst.msgRamConfig) {
        ui.flssa.hidden = false;
        ui.lss.hidden = false;
        ui.flesa.hidden = false;
        ui.lse.hidden = false;
        ui.txStartAddr.hidden = false;
        ui.txBufNum.hidden = false;
        ui.txFIFOSize.hidden = false;
        ui.txBufMode.hidden = false;
        ui.txBufElemSize.hidden = false;
        ui.txEventFIFOStartAddr.hidden = false;
        ui.txEventFIFOWaterMark.hidden = false;
        ui.rxFIFO0startAddr.hidden = false;
        ui.rxFIFO0size.hidden = false;
        ui.rxFIFO0waterMark.hidden = false;
        ui.rxFIFO0OpMode.hidden = false;
        ui.rxFIFO1startAddr.hidden = false;
        ui.rxFIFO1size.hidden = false;
        ui.rxFIFO1waterMark.hidden = false;
        ui.rxFIFO1OpMode.hidden = false;
        ui.rxBufStartAddr.hidden = false;
        ui.rxBufElemSize.hidden = false;
        ui.rxFIFO0ElemSize.hidden = false;
        ui.rxFIFO1ElemSize.hidden = false;
    }
    else {
        ui.flssa.hidden = true;
        ui.lss.hidden = true;
        // ui.flesa.hidden = true;
        ui.lse.hidden = true;
        ui.txStartAddr.hidden = true;
        ui.txBufNum.hidden = true;
        ui.txFIFOSize.hidden = true;
        ui.txBufMode.hidden = true;
        ui.txBufElemSize.hidden = true;
        ui.txEventFIFOStartAddr.hidden = true;
        ui.txEventFIFOWaterMark.hidden = true;
        ui.rxFIFO0startAddr.hidden = true;
        ui.rxFIFO0size.hidden = true;
        ui.rxFIFO0waterMark.hidden = true;
        ui.rxFIFO0OpMode.hidden = true;
        ui.rxFIFO1startAddr.hidden = true;
        ui.rxFIFO1size.hidden = true;
        ui.rxFIFO1waterMark.hidden = true;
        ui.rxFIFO1OpMode.hidden = true;
        ui.rxBufStartAddr.hidden = true;
        ui.rxBufElemSize.hidden = true;
        ui.rxFIFO0ElemSize.hidden = true;
        ui.rxFIFO1ElemSize.hidden = true;
    }
}

function onChangeStdFilterElem(inst,ui)
{
    ui.stdFiltType.hidden = (inst.stdFiltElem == "000");
}

function onChangeStdFilterType(inst,ui)
{
    let state = (inst.stdFiltType == "11");
    ui.stdFiltID1.hidden = state;
    ui.stdFiltID2.hidden = state;
}

function onChangeExtFilterElem(inst,ui)
{
    ui.extFiltType.hidden = (inst.extFiltElem == "000");
}

function onChangeExtFilterType(inst,ui)
{
    let state = (inst.extFiltType == "11");
    ui.extFiltID1.hidden = state;
    ui.extFiltID2.hidden = state;
}

function onChangeUseTdc(inst, ui)
{
    if (inst.tdcEnable) {
        ui.tdcConfig_tdcf.hidden = false;
        ui.tdcConfig_tdco.hidden = false;
    }
    else {
        ui.tdcConfig_tdcf.hidden = true;
        ui.tdcConfig_tdco.hidden = true;
    }
}

/************************* Advanced onChange functions *******************************/
/* onChange functions for Advanced Configurations */
function onChangeUseAddCon(inst, ui)
{
    if (inst.additionalCoreConfig) {
        ui.monEnable.hidden = false;
        ui.asmEnable.hidden = false;
        ui.tsPrescalar.hidden = false;
        ui.tsSelect.hidden = false;
        ui.timeoutSelect.hidden = false;
        ui.timeoutPreload.hidden = false;
        ui.timeoutCntEnable.hidden = false;
        ui.rrfs.hidden = false;
        ui.rrfe.hidden = false;
        ui.anfe.hidden = false;
        ui.anfs.hidden = false;
    }
    else {
        ui.monEnable.hidden = true;
        ui.asmEnable.hidden = true;
        ui.tsPrescalar.hidden = true;
        ui.tsSelect.hidden = true;
        ui.timeoutSelect.hidden = true;
        ui.timeoutPreload.hidden = true;
        ui.timeoutCntEnable.hidden = true;
        ui.rrfs.hidden = true;
        ui.rrfe.hidden = true;
        ui.anfe.hidden = true;
        ui.anfs.hidden = true;
    }
}

/************************* Interrupt onChange functions *******************************/
/* onChange functions for Interrupt Configurations */
function onChangeEnableInterrupt(inst, ui)
{
    if (inst.enableInterrupt) {
        ui.interruptFlags.hidden = false;
        ui.interruptLine.hidden = false;
        ui.interruptLine0Flag.hidden = false;
        ui.interruptLine1Flag.hidden = false;
        ui.m0interrupts.hidden = false;
    }
    else {
        ui.interruptFlags.hidden = true;
        ui.interruptLine.hidden = true;
        ui.interruptLine0Flag.hidden = true;
        ui.interruptLine1Flag.hidden = true;
        ui.m0interrupts.hidden = true;

    }
}

/************************* General functions **********************************/

function calcAllBitTim(inst, mcan_freq){
    let f_nom = (mcan_freq);

    /* Initialize Values */
    let BRP_a = 0;
    let BRP_d = 0;
    let sjwa = 0;
    let sjwd = 0;
    let Phase_seg1_a = 0;
    let Phase_seg2_a = 0;
    let Phase_seg1_d = 0;
    let Phase_seg2_d = 0;
    let sample_point_a = -1;
    let sample_point_d = -1;
    let actual_kbps_a = -1;
    let actual_kbps_d = -1;

    /* Initialize value arrays */
    let brp_valid_a = [];
    let brp_valid_d = [];
    let brp_common = [];

    let brp_a = [];
    for (var i = 1; i <= 512; i++) {
        brp_a.push(i);
    }

    let fnom_scaled_a = brp_a.map(function(x){ return f_nom / x;});

    let tq_a = fnom_scaled_a.map(function(x){ return x / (inst.desiredNomRate * 1e3);});

    let tq_a_no_fract = tq_a.filter(Number.isInteger);
    let tq_a_g_4 = tq_a_no_fract.filter(function(x) {
        return x >= 4;
    });
    // setting to 4 since DTSEG2 is 7-bit wide
    // Assuming worse case of sampling point set to 50%
    let tq_a_valid = tq_a_g_4.filter(function(x) {
        return (Math.log(x * .5)/Math.log(2) <= 7);
    });
    brp_valid_a = tq_a_valid.map(function(x){ return (f_nom / (x * inst.desiredNomRate * 1e3));});

    if(inst.brsEnable){
        let brp_d = [];
        for (var i = 1; i <= 32; i++) {
            brp_d.push(i);
        }
        let fnom_scaled_d = brp_d.map(function(x){ return f_nom / x;});

        let tq_d = fnom_scaled_d.map(function(x){ return x / (inst.desiredDataRate *1e6);});

        let tq_d_no_fract = tq_d.filter(Number.isInteger);
        let tq_d_g_4 = tq_d_no_fract.filter(function(x) {
            return x >= 4;
        });
        // setting to 4 since DTSEG2 is 7-bit wide
        // Assuming worse case of sampling point set to 50%
        let tq_d_valid = tq_d_g_4.filter(function(x) {
            return (Math.log(x * .5)/Math.log(2) <= 4);
        });
        brp_valid_d = tq_d_valid.map(function(x){ return (f_nom / (x * inst.desiredDataRate *1e6));});


        // Determine if there are any common bit rate pre-scalers between
        // arbitration and data phase
        brp_common = brp_valid_a.filter(value => brp_valid_d.includes(value));
    }

    // Recommendations to select bit timming parameters
    if (brp_valid_a.length > 0){
        if(!inst.brsEnable){
        // Recom1: Choose BRPa as low as possible
            BRP_a = Math.min(...brp_valid_a);
        }
        else{
            if((brp_valid_d.length > 0) &&  (brp_valid_a.length > 0))
                // Recom1: Choose BRPa and BRPd as low as possible
                // Recom4: Set BRP_a = BRP_d (when not possible set BRP_a <= BRPd)

                if (brp_common.length > 0){
                    BRP_a = Math.min(...brp_common);
                    BRP_d = BRP_a;
                }
                else{
                    BRP_d = Math.min(...brp_valid_d);
                    BRP_a = Math.min(...(brp_valid_a.filter(function(x) {
                        return x <= BRP_d;
                    })))

                    if ((BRP_a > 0) &&  (BRP_a <= BRP_d)){

                    }
                    else{
                        return {
                            configError: true,
                            errorMsg: "Not able to meet recommendation 1 and 5",
                        }
                    }
                }
            else{
                return {
                    configError: true,
                    errorMsg: "Not able to find valid prescalers",
                }
            }
        }
    }
    else{
        return {
            configError: true,
            errorMsg: "Not able to find valid prescalers",
        }
    }
    // Recom2: Choose sjwa as large as possible
    /* Initialize Values */
    let bt_a = 0;
    let bt_d = 0;
    let tot_tq_a = 0;
    let tot_tq_d = 0;
    let tq_a_value = 0;
    let tq_d_value = 0;

    let BT_a = 1/(inst.desiredNomRate * 1e3);
    tq_a_value = (BRP_a/f_nom);
    bt_a = BT_a / tq_a_value;
    tot_tq_a =  (f_nom / (BRP_a * inst.desiredNomRate *1e3));
    Phase_seg1_a =  Math.round((tot_tq_a * inst.spPercent / 100)) - 1;
    Phase_seg2_a =  tot_tq_a - (Phase_seg1_a +1);
    sjwa = Math.min(Phase_seg1_a, Phase_seg2_a);

    if (inst.brsEnable){
        // Recom6: Choose sjwd as large as possible
        let BT_d = 1/(inst.desiredDataRate *1e6);
        tq_d_value = (BRP_d/f_nom);
        bt_d = BT_d / tq_d_value;
        tot_tq_d =  (f_nom / (BRP_d * inst.desiredDataRate *1e6));
        Phase_seg1_d =  Math.round((tot_tq_d * inst.spPercent / 100)) - 1;
        Phase_seg2_d =  tot_tq_d - (Phase_seg1_d + 1);
        sjwd = Math.min(Phase_seg1_d, Phase_seg2_d);
    }

    let df_cond = [0,0,0,0,0];

    // Clock tolerance calculation
    if (!inst.brsEnable){
        df_cond[0] = (sjwa / (2 * 10 * bt_a));
        df_cond[1] = (sjwa / (2 * ((13 * bt_a) - Phase_seg2_a)));
    }
    else{
        df_cond[0] = (sjwa / (2 * 10 * bt_a));
        df_cond[1] = (sjwa / (2 * ((13 * bt_a) - Phase_seg2_a)));
        df_cond[2] = (sjwd / (2 * 10 * bt_d));
        df_cond[3] = (sjwa / (2*((6*bt_d)-Phase_seg2_d)*(BRP_d/BRP_a) +(7*bt_a)));
        df_cond[4] = (sjwd - (Math.max(0,(BRP_a/BRP_d)-1)))/(2*((2*bt_a)- Phase_seg2_a)*(BRP_a/BRP_d)+(Phase_seg2_d)+(4*bt_d));
    }

    let df_cond_n_zero = df_cond.filter(function(x) {
        return x !== 0;
    });
    let df_cond_abs = df_cond_n_zero.map(function(x){return Math.abs(x)});
    let max_can_clk_df = 2 * Math.min(...df_cond_abs);

    // Actual bit rates
    actual_kbps_a = 1e-3 /(tot_tq_a * tq_a_value);
    if (inst.brsEnable){
        actual_kbps_d = 1e-3 /(tot_tq_d * tq_d_value);
    }

    // Actual sample point calculation
    // Sync segment is fixed to 1
    sample_point_a = ((Phase_seg1_a + 1)/(Phase_seg1_a + Phase_seg2_a + 1))*100;
    if (inst.brsEnable){
        sample_point_d = ((Phase_seg1_d + 1)/(Phase_seg1_d + Phase_seg2_d + 1))*100;
    }

    // CAN bit timing = (sync_seg) + (prop_seg + phase_seg_1) ^ + (phase_seg_2)
    //                                                        |
    //                                            SP----------|

    // For MCAN purposes Phase segment1 includes prop_seg + phase_seg1
    return {
        nomRatePrescalar: (BRP_a-1),
        nomTimeSeg1: (Phase_seg1_a-1),
        nomTimeSeg2: (Phase_seg2_a-1),
        nomSynchJumpWidth: (sjwa-1),
        nomSamplePoint: (sample_point_a),
        nomBitRate: (actual_kbps_a),

        dataRatePrescalar: (BRP_d-1),
        dataTimeSeg1: (Phase_seg1_d-1),
        dataTimeSeg2: (Phase_seg2_d-1),
        dataSynchJumpWidth: (sjwd-1),
        dataSamplePoint: (sample_point_d),
        dataBitRate: (actual_kbps_d),

        configError: false,


    }
}

/* Function to get any current MCAN calculation errors */
function getCalcErrors(inst){
    let mcan_freq = inst.mcan_freq;

    let config = calcAllBitTim(inst, mcan_freq)

    if(config == null){
        return "None";
    }
    else if(config.configError){
        return config.errorMsg;
    }
    return "None";
}

/* Generic function to get any of the MCAN calculation parameters */
function getCalcParam(inst, isData, calcParam){
    let mcan_freq = inst.mcan_freq;
    let config = calcAllBitTim(inst, mcan_freq);

    /* Special cases without calc results */
    /* If BRS is not enabled, Data calculations will not be available */
    if(isData && !inst.brsEnable){ return -1 }
    if(config == null){ return -1 }
    /* In case of not following configuration recommendations */
    else if(config.configError){ return -1 }

    return config[calcParam];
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
            name:"txPin",
            displayName:"TX Pin",
            interfaceNames:["TX"],
        },
        {
            name:"rxPin",
            displayName:"RX Pin",
            interfaceNames:["RX"],
        },
    ];

    let mcan = {
        name          : "peripheral",
        displayName   : "MCAN Peripheral",
        interfaceName : "MCAN",
        resources     : resources,
        signalTypes   : {
            txPin     : ['TX'],
            rxPin     : ['RX'],
        }
    };
    return [mcan];
}

function moduleInstances(inst)
{
    let components = []
    if(inst.registerInterrupt) {
        components.push(
            {
                moduleName  : "drivers/interrupt",
                name        : "mcanInt",
                displayName : "MCAN Interrupt",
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
    /* TX Pin */
    common.pushGPIOConfigInst(inst, components,   true,    "txPin",
    "CAN_TX", "TX Pin",
    "OUTPUT");
    /* RX Pin */
    common.pushGPIOConfigInst(inst, components,   true,    "rxPin",
    "CAN_RX", "RX Pin",
    "INPUT");

    return components
}

/*
 *  ===================== MCAN MODULE ===========================
 *  Define the MCAN properties and methods
 */
let mcan_module = {
    displayName: "MCAN",
    description: "MCAN Module",
    //TBD: Add long description with image
    defaultInstanceName: "APP_MCAN_",
    config: config,

    pinmuxRequirements: pinmuxRequirements,

    //TBD: Add filterHardware, validate, _getPinResources

    modules: common.autoForceModules(["config", "sysctl"]),
    moduleInstances: moduleInstances,

    /* override device-specific templates */
    templates: {
        configc: "/drivers/mcan/"+soc.getDriverVer("mcan")+"/dl_mcan_config.c.xdt",
        configh: "/drivers/mcan/"+soc.getDriverVer("mcan")+"/dl_mcan_config.h.xdt",
        Call: true,
        Reset: true,
        Power: true,
        Pinmux: true,
        Function: true,
    },
    maxInstances: common.getInstanceList("MCAN").length
};

exports = mcan_module;