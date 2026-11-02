/*
 * Copyright (c) 2025, Texas Instruments Incorporated - http://www.ti.com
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
 *  ======== epi.syscfg.js ========
 */

"use strict";
let Common = system.getScript("/common");
let device = Common.getSocName()
let soc = system.getScript(`/soc/${Common.getSocName()}/drivers`);
let epi_options = system.getScript(`/driverlib/device_driverlib_peripherals/${Common.getSocName()}/dl_epi.js`);

/* EPI has exactly one instance on AM13E230X */
const EPI_INSTANCES = ["EPI0"];


/* ======================================================================== */
/*  Common address-map sub-config (shared by SDRAM, HB8, HB16)              */
/* ======================================================================== */
let addrMapConfig = [
    {
        name        : "ramAddr",
        displayName : "External RAM Base Address",
        default     : "DL_EPI_RAM_ADDR_0x80000000",
        options     : epi_options.DL_EPI_RAM_ADDR,
    },
    {
        name            : "ramSize",
        displayName     : "External RAM Address Window Size",
        description     : "CPU address space window mapped to external RAM.",
        longDescription : "Size of the CPU address space window mapped to external RAM (EPIADDRMAP.ERSZ). " +
                      "This must match the physical storage size of the SDRAM chip — e.g. a 128Mb (16MB) " +
                      "chip requires a 16MB window. Setting this larger than the chip causes address aliasing; " +
                      "setting it smaller makes part of the chip inaccessible.",
        default         : "DL_EPI_ADDR_SIZE_16MB",
        options         : epi_options.DL_EPI_ADDR_SIZE,
    },
    {
        name        : "perAddr",
        displayName : "External Peripheral Base Address",
        default     : "DL_EPI_PER_ADDR_NOT_MAPPED",
        options     : epi_options.DL_EPI_PER_ADDR,
    },
    {
        name        : "perSize",
        displayName : "External Peripheral Size",
        default     : "DL_EPI_ADDR_SIZE_256B",
        options     : epi_options.DL_EPI_ADDR_SIZE,
    },
];

/* ======================================================================== */
/*  Main EPI configuration parameters                                        */
/* ======================================================================== */
let config = [
    {
        name        : "epiInstance",
        displayName : "EPI Instance",
        default     : EPI_INSTANCES[0],
        options     : EPI_INSTANCES.map(x => ({ name: x })),
    },
    {
        name        : "operatingMode",
        displayName : "Operating Mode",
        default     : "DL_EPI_MODE_SDRAM",
        options     : epi_options.DL_EPI_MODE.filter(o =>
            o.name === "DL_EPI_MODE_GENERAL_PURPOSE" ||
            o.name === "DL_EPI_MODE_SDRAM"),
        onChange    : onOperatingModeChange,
    },

    /* ------------------------------------------------------------------ */
    /* SDRAM Mode Configuration Group                                       */
    /* ------------------------------------------------------------------ */
    {
        name        : "GROUP_SDRAM",
        displayName : "SDRAM Configuration",
        collapsed   : false,
        config      : [
            {
                name            : "SDRAMSize",
                displayName     : "SDRAM Chip Capacity",
                description     : "Physical capacity of the SDRAM chip.",
                longDescription : "Physical capacity of the SDRAM chip (EPISDRAMCFG.SIZE). This tells the EPI " +
                              "how many address bits the chip has, which determines its internal row/column " +
                              "layout. This is NOT the CPU address window size — for address mapping see " +
                              "'External RAM Address Window Size' below. Example: a single 128Mb chip = " +
                              "DL_EPI_SDRAM_SIZE_128M (16MB of usable storage).",
                hidden          : false,
                default         : "DL_EPI_SDRAM_SIZE_128M",
                options         : epi_options.DL_EPI_SDRAM_SIZE,
            },
            {
                name        : "SDRAMEpiClkDisplay",
                displayName : "EPI External Clock (Computed)",
                description : "Read-only: (MCLK/4) / (COUNT0+1). The EPISDRAMCFG.FREQ range is " +
                              "auto-derived from this value and written by SysConfig — no manual selection needed.",
                hidden      : false,
                default     : "0 MHz",
                readOnly    : true,
                getValue    : (inst) => {
                    try {
                        const mclk = Common.getBUSCLKFreq("EPI");   /* returns MCLK/4 */
                        const div  = (inst.SDRAMBaudCount0 | 0) + 1;
                        const freq = mclk / div;
                        return Common.getUnitPrefix(freq).str + "Hz";
                    } catch (_) {
                        return "—";
                    }
                },
            },
            {
                name            : "SDRAMRefreshCount",
                displayName     : "Refresh Count (EPI Clocks)",
                description     : "Number of EPI clocks between SDRAM refresh cycles.",
                longDescription : "RFSH field value — number of EPI clocks between SDRAM refresh cycles. " +
                              "The default value of 750 (0x2EE) provides 15µs per refresh at 50 MHz EPI clock. " +
                              "This value must always be smaller than or equal to what the SDRAM requires — " +
                              "if too large, the SDRAM is not refreshed often enough and data is lost. " +
                              "Example: at 25 MHz EPI clock (40ns per clock), the maximum safe value is 390. " +
                              "Formula: (tRefresh_µs × epiClkHz) / (numRows × 1e6). " +
                              "Default 750 is valid for a 128Mb SDRAM (4096 rows) at 50 MHz EPI clock.",
                hidden          : false,
                default         : 750,
            },
            {
                name            : "SDRAMBaudCount0",
                displayName     : "EPI Clock Divider (COUNT0)",
                description     : "Divides the EPI external clock (EPIBAUD.COUNT0).",
                longDescription : "Configures the speed of the EPI external clock (EPIBAUD.COUNT0). " +
                              "The EPI receives MCLK/4 as its input clock. COUNT0 divides that further. " +
                              "COUNT0 = 0: EPI clock = MCLK/4 (e.g. 50 MHz when MCLK = 200 MHz) — no extra division. " +
                              "COUNT0 = 1: EPI clock = MCLK/8 (e.g. 25 MHz when MCLK = 200 MHz) — " +
                              "For any COUNT0 = N: EPI clock = (MCLK/4) / (N+1). " +
                              "SDRAM interface maximum is 60 MHz — ensure the resulting EPI clock stays within this limit. " +
                              "The resulting EPI clock is shown in the 'EPI External Clock (Computed)' field above.",
                hidden          : false,
                default         : 1,
            },
            {
                name        : "GROUP_SDRAM_ADDRMAP",
                displayName : "SDRAM Address Mapping",
                collapsed   : false,
                config      : addrMapConfig.map(c => ({ ...c, name: "SDRAM_" + c.name, hidden: false })),
            },
        ],
    },

    /* ------------------------------------------------------------------ */
    /* General Purpose Mode Configuration Group                            */
    /* ------------------------------------------------------------------ */
    {
        name        : "GROUP_GP",
        displayName : "General Purpose Configuration",
        collapsed   : false,
        config      : [
            {
                name        : "gpDataSize",
                displayName : "Data Bus Width",
                hidden      : true,
                default     : "DL_EPI_GP_DSIZE_8",
                options     : epi_options.DL_EPI_GP_DSIZE,
            },
            {
                name        : "gpAddrSize",
                displayName : "Address Bus Width",
                hidden      : true,
                default     : "DL_EPI_GP_ASIZE_NONE",
                options     : epi_options.DL_EPI_GP_ASIZE,
            },
            {
                name        : "gpEnableRd2Cyc",
                displayName : "Two-Cycle Reads",
                description : "Address on cycle 1 (with RD strobe), data captured cycle 2.",
                hidden      : true,
                default     : true,
            },
            {
                name        : "gpEnableWr2Cyc",
                displayName : "Two-Cycle Writes",
                description : "Address+WR strobe cycle 1, data on cycle 2.",
                hidden      : true,
                default     : false,
            },
            {
                name        : "gpEnableClkPin",
                displayName : "Enable EPI Clock Output (EPI0S31)",
                hidden      : true,
                default     : false,
            },
            {
                name        : "gpEnableClkGate",
                displayName : "Gate EPI Clock During Idle",
                hidden      : true,
                default     : false,
            },
            {
                name        : "gpEnableReadyInput",
                displayName : "Enable External Ready Input",
                description : "Enable External Ready Input (iRDY on EPI0S27)",
                hidden      : true,
                default     : false,
            },
            {
                name        : "gpFrm50",
                displayName : "FRAME 50-50 Duty Cycle",
                hidden      : true,
                default     : false,
            },
            {
                name        : "gpFrmCnt",
                displayName : "FRAME Counter",
                description : "FRAME Counter (transactions per frame = frmCnt+1)",
                hidden      : true,
                default     : 0,
            },
            {
                name        : "gpBaudCount0",
                displayName : "EPI Clock Divider (COUNT0)",
                hidden      : true,
                default     : 0,
            },
        ],
    },

    /* ------------------------------------------------------------------ */
    /* FIFO and Interrupt Configuration                                    */
    /* ------------------------------------------------------------------ */
    {
        name        : "GROUP_FIFO_INT",
        displayName : "FIFO and Interrupt Configuration",
        collapsed   : true,
        config      : [
            {
                name        : "rdFIFOTrigger",
                displayName : "NBRFIFO Read Trigger Level",
                default     : "DL_EPI_RD_FIFO_TRIG_4",
                options     : epi_options.DL_EPI_RD_FIFO_TRIG,
            },
            {
                name        : "wrFIFOTrigger",
                displayName : "WFIFO Write Trigger Level",
                default     : "DL_EPI_WR_FIFO_TRIG_EMPTY",
                options     : epi_options.DL_EPI_WR_FIFO_TRIG,
            },
            {
                name        : "enableInterruptRdFIFO",
                displayName : "Enable NBRFIFO Interrupt",
                default     : false,
            },
            {
                name        : "enableInterruptWrFIFO",
                displayName : "Enable WFIFO Interrupt",
                default     : false,
            },
            {
                name        : "enableInterruptError",
                displayName : "Enable Error Interrupt",
                default     : false,
            },
            {
                name        : "enableInterruptDmaRd",
                displayName : "Enable Read DMA Done Interrupt",
                default     : false,
            },
            {
                name        : "enableInterruptDmaWr",
                displayName : "Enable Write DMA Done Interrupt",
                default     : false,
            },
            {
                name        : "enableReadStallError",
                displayName : "Enable Read Stall Error Interrupt",
                description : "EPIFIFOLVL.RSERR — interrupt fires when a read is attempted while the WFIFO is not empty, causing the read to stall.",
                default     : false,
            },
            {
                name        : "enableWriteFullError",
                displayName : "Enable Write Full Error Interrupt",
                description : "EPIFIFOLVL.WFERR — interrupt fires when a write is attempted while the WFIFO is full, causing the write to stall.",
                default     : false,
            },
        ],
    },
];

/* ======================================================================== */
/*  EPI0 signal lists per operating mode                                     */
/*  Signal names match the device pinmux database (IOMUX function 13).      */
/*  SDRAM: EPI0S0-S15 (data), S16-S30/S32-S35 (addr/ctrl/DQM), S31 (CLK)  */
/*  GP:    EPI0S0-S{dsize-1} (data), optional S{addr} (address)            */
/* ======================================================================== */

/* Signals required per mode, split by direction.
 * Signal names MUST match the AM13E230x SysConfig device database:
 *   interfaceName = "EPI",  signal names = "S0" … "S35"  (no prefix)
 * Peripheral instance name = "EPI0".
 *
 *   in  → initPeripheralInputFunction  (bidirectional data pins)
 *   out → initPeripheralOutputFunction (address, control, DQM)
 *   clk → initPeripheralOutputFunctionFeatures + HIGH drive (CLK, no INENA)
 */

const EPI_MODE_SIGNALS = {
    "DL_EPI_MODE_SDRAM": {
        in:  ["S0","S1","S2","S3","S4","S5","S6","S7",
              "S8","S9","S10","S11","S12","S13","S14","S15"],
        out: ["S16","S17",
              "S18","S19","S20","S21","S22","S23","S24","S25","S26","S27",
              "S28","S29","S30",
              "S32","S33","S34","S35"],
        clk: ["S31"],
    },
    "DL_EPI_MODE_GENERAL_PURPOSE": {
        /* Minimum 8-bit data; wider configurations add more signals */
        in:  ["S0","S1","S2","S3","S4","S5","S6","S7"],
        out: [],
        clk: [],
    },
};

/* ======================================================================== */
/*  Pinmux requirements                                                      */
/*                                                                           */
/*    "s0InPin"  → input  signal (initPeripheralInputFunction)              */
/*    "s16OutPin"→ output signal (initPeripheralOutputFunction)             */
/*    "s31ClkPin"→ CLK signal   (initPeripheralOutputFunctionFeatures)     */
/*                                                                           */
/*  The templates iterate inst.peripheral keys and determine direction       */
/*  from the suffix — no hardcoded signal arrays needed in the templates.   */
/* ======================================================================== */
function pinmuxRequirements(inst) {
    const ms  = EPI_MODE_SIGNALS[inst.operatingMode] || { in:[], out:[], clk:[] };
    const resources = [];

    for (const sig of ms.in)  {
        resources.push({ name: sig.toLowerCase()+"InPin",
                         displayName: "EPI "+sig+" (Input)",
                         interfaceNames: [sig] });
    }
    for (const sig of ms.out) {
        resources.push({ name: sig.toLowerCase()+"OutPin",
                         displayName: "EPI "+sig+" (Output)",
                         interfaceNames: [sig] });
    }
    for (const sig of ms.clk) {
        resources.push({ name: sig.toLowerCase()+"ClkPin",
                         displayName: "EPI "+sig+" (CLK)",
                         interfaceNames: [sig] });
    }

    return [{ name: "peripheral", displayName: "EPI0",
              interfaceName: "EPI", resources}];
}


/* ======================================================================== */
/*  onChange handler for operating mode                                      */
/* ======================================================================== */
function onOperatingModeChange(inst, ui) {
    const isSDRAM = (inst.operatingMode === "DL_EPI_MODE_SDRAM");
    const isGP    = (inst.operatingMode === "DL_EPI_MODE_GENERAL_PURPOSE");

    /* SDRAM configurables */
    ui["SDRAMSize"].hidden            = !isSDRAM;
    ui["SDRAMRefreshCount"].hidden    = !isSDRAM;
    ui["SDRAMBaudCount0"].hidden      = !isSDRAM;
    ui["SDRAMEpiClkDisplay"].hidden   = !isSDRAM;
    ui["SDRAM_ramAddr"].hidden        = !isSDRAM;
    ui["SDRAM_ramSize"].hidden        = !isSDRAM;
    ui["SDRAM_perAddr"].hidden        = !isSDRAM;
    ui["SDRAM_perSize"].hidden        = !isSDRAM;

    /* General Purpose configurables */
    ui["gpDataSize"].hidden         = !isGP;
    ui["gpAddrSize"].hidden         = !isGP;
    ui["gpEnableRd2Cyc"].hidden     = !isGP;
    ui["gpEnableWr2Cyc"].hidden     = !isGP;
    ui["gpEnableClkPin"].hidden     = !isGP;
    ui["gpEnableClkGate"].hidden    = !isGP;
    ui["gpEnableReadyInput"].hidden = !isGP;
    ui["gpFrm50"].hidden            = !isGP;
    ui["gpFrmCnt"].hidden           = !isGP;
    ui["gpBaudCount0"].hidden       = !isGP;
}

/* ======================================================================== */
/*  Validation                                                               */
/* ======================================================================== */
function validate(inst, validation) {
    if (inst.operatingMode === "DL_EPI_MODE_SDRAM")
    {
        if (inst.SDRAMRefreshCount < 1 || inst.SDRAMRefreshCount > 2047)
        {
            validation.logError(
                "Refresh count must be between 1 and 2047. " +
                "formula: RFSH <= (tRefresh_us/rows)/clkPeriod_us.",
                inst, "SDRAMRefreshCount"
            );
        }
        if (inst.SDRAMBaudCount0 > 65535)
        {
            validation.logError("Baud COUNT0 must be 0-65535.", inst, "SDRAMBaudCount0");
        }


         /* For AM13E230x: EPI base clock = MCLK/4; EPIBAUD further divides by (COUNT0+1).
         * The FREQ range is auto-derived in the template — no user field to validate. */
        try {
            const epiBaseClock = Common.getBUSCLKFreq("EPI");  /* MCLK/4 */
            const epiClockHz   = epiBaseClock / (inst.SDRAMBaudCount0 + 1);
            const epiClockMHz  = epiClockHz / 1000000;

            if (epiClockHz > 60000000) {
                validation.logError(
                    "EPI SDRAM clock (" + epiClockMHz.toFixed(1) + " MHz) exceeds the " +
                    "60 MHz maximum . Increase COUNT0 to at least " +
                    Math.ceil(epiBaseClock / 60000000 - 1) + ".",
                    inst, "SDRAMBaudCount0"
                );
            }
        } catch (_) { /* getBUSCLKFreq unavailable during early init — skip */ }
        /* ECADR=0x1 (code at 0x1000.0000) is NOT supported on AM13E230x.
         * addrMapConfig intentionally omits ECADR — no EPIADDRMAP.ECADR field is exposed. */

        /*  Dual-chip select with ERADR=NOT_MAPPED + perAddr=0xA0000000
         * is listed as "No" in the AM13E230x chip select support table. */
        if (inst.SDRAM_ramAddr === "DL_EPI_RAM_ADDR_NOT_MAPPED" &&
            inst.SDRAM_perAddr === "DL_EPI_PER_ADDR_0xA0000000")
        {
            validation.logError(
                "AM13E230x: Dual-chip select with ERADR=0x0 and EPADR=0x1 " +
                "(0xA0000000) is not supported. Refer to device spec Table 12-9.",
                inst, "SDRAM_perAddr"
            );
        }
        if (inst.SDRAM_ramAddr === "DL_EPI_RAM_ADDR_QUAD" &&
            inst.SDRAM_perAddr === "DL_EPI_PER_ADDR_QUAD")
        {
            validation.logWarning(
                "AM13E230x: Quad-chip select behaves as Tri-chip select — " +
                "nCS0 is inactive; only nCS1/nCS2/nCS3 are driven.",
                inst, "SDRAM_ramAddr"
            );
        }
        /*  0x6000_0000 External RAM region is NOT available on AM13E230x.
         * Only 0x8000_0000 (0x8000_0000 – 0x9FFF_FFFF) is supported. */
        if (inst.SDRAM_ramAddr === "DL_EPI_RAM_ADDR_0x60000000")
        {
            validation.logError(
                "AM13E230x: External RAM address 0x60000000 is not supported on this device. " +
                "Use DL_EPI_RAM_ADDR_0x80000000 instead.",
                inst, "SDRAM_ramAddr"
            );
        }
    }

}

/* ======================================================================== */
/*  Module definition                                                        */
/* ======================================================================== */
let epiModule = {
    displayName         : "EPI",
    description         : "External Peripheral Interface (EPI) - high-speed parallel bus for SDRAM, SRAM, NOR flash, CPLDs, and FPGAs",
    longDescription     :
`The EPI module provides a glueless programmable interface to external memories
and peripherals. Supported modes: General-Purpose, SDRAM, Host-Bus 8, Host-Bus 16.

AM13E230x notes:
- EPI receives MCLK/2 and operates at MCLK/4 (internal divider).
- 36 dedicated pins: EPI0S0–EPI0S35 (IOMUX function 13).
- ECADR (code at 0x1000.0000) is NOT supported on AM13E230x.
- Quad-chip select behaves as Tri-chip select (nCS1/nCS2/nCS3 only).`,
    defaultInstanceName : "EPI_",
    maxInstances        : 1,
    config,
    validate,
    pinmuxRequirements,
    moduleStatic      : {
        /* No global EPI settings required */
    },
    templates: {
        configc: "/drivers/epi/"+soc.getDriverVer("epi")+"/dl_epi_config.c.xdt",
        configh: "/drivers/epi/"+soc.getDriverVer("epi")+"/dl_epi_config.h.xdt",
        Call: true,
        Reset: true,
        Power: true,
        Pinmux: true,
        Function: true,
    },

    modules: Common.autoForceModules(["config", "sysctl"]),
};

exports = epiModule;
