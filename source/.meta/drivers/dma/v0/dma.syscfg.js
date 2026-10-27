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
 *  ======== dma.syscfg.js ========
 */
"use strict";


let Common = system.getScript("/common");
let soc = system.getScript(`/soc/${Common.getSocName()}/drivers`);
let dma_options = system.getScript(`/driverlib/device_driverlib_peripherals/${Common.getSocName()}/dl_dma.js`);

let dmaInfo = Common.getDmaInstancesList() || [];
let dmaInstances = dmaInfo.map(x => x.name);

let channelOptions = Common.getDmaChannelOptions();

/* Returns the channel count for the specified DMA instance name. */
function getChannelCount(dmaInstanceName) {
    let inst = dmaInfo.find(x => x.name === dmaInstanceName);
    return inst ? inst.channelCount : 0;
}

/* Returns the fullChannelCount for the specified DMA instance name */
function getFullChannelCount(dmaInstanceName) {
    let inst = dmaInfo.find(x => x.name === dmaInstanceName);
    return inst ? inst.fullChannelCount : 0;
}

let globalConfig = []
globalConfig.push({
    name    : "dmaInstances",               // Used in templates
    default : dmaInstances.join(","),
    hidden  : true,
})
for(let dma of dmaInstances) {
    globalConfig.push({
        name        : "GROUP_" + dma,
        displayName : dma + " Configuration",
        collapsed   : false,
        config      : [
            // DL_DMA_setBurstSize
            {
                name        : "enableBurst" + dma,
                displayName : "Enable Burst Block Mode",
                default     : true,
                longDescription: `
When enabled, after the DMA transfers the amount of transfers defined by
the selected Burst Size, the ongoing block transfer is interrupted and the
priority encoder has the chance to assign a higher priority channel. The
previously interrupted block transfer is internally marked as pending and
when no other high priority channel is pending the block transfer will
continue with the next burst or until DMASZ counts down to 0.`,
                onChange    : (inst,ui) => {
                    ui["burstSize" + dma].hidden = !inst["enableBurst" + dma];
                }
            },
            // DL_DMA_setBurstSize / DL_DMA_BURST_SIZE
            {
                name        : "burstSize" + dma,
                displayName : "Burst Size",
                hidden      : false,
                default     : dma_options.DL_DMA_BURST_SIZE[1].name,
                options     : dma_options.DL_DMA_BURST_SIZE,
                description : "Set the burst size for block transfers",
                longDescription: `
**No burst interruption:** The block transfer always transfers all elements
defined in the DMASZ register before priority is newly evaluated
\n**Others:** Burst size of a block transfer is as selected`,
            },
            // DL_DMA_enableRoundRobinPriority
            {
                name        : "enableRoundRobin" + dma,
                displayName : "Enable Round-Robin Priority",
                default     : true,
                description : "Configure the DMA for round-robin priority",
                longDescription:`
When round-robin priority is enabled, the channel that completes a transfer
becomes the lowest priority. If multiple triggers happen simultaneously or
are pending, the channel that transferred least recently will transfer
first. Once it's complete the next highest priority channel will transfer.`,
            },
            {
                name        : "registerInt" +dma,
                displayName : "Register Interrupt In The Core",
                default     : false,
            },
        ]
    })
}

function globalModuleInstances(inst)
{
    let components = []
    for(let dma of dmaInstances) {
        if(inst["registerInt" + dma]) {
            components.push(
                {
                    moduleName  : "drivers/interrupt",
                    name        : dma + "Int",
                    displayName : dma + " Interrupt",
                    collapsed   : false,
                    group       : "GROUP_" + dma,
                    requiredArgs : {
                        $name     : dma + "_INT",
                        intSource : dma + "_INT"
                    }
                }
            )
        }
    }

    return components
}

function onChangeAddressMode(inst, ui) {
    switch(inst.addressMode){
        case "f2f":
            ui.transferMode.hidden = false;
            ui.transferMode.readOnly = false;
            ui.configureTransferSize.hidden = false;
            ui.transferSize.hidden = !inst.configureTransferSize;
            ui.srcLength.readOnly = false;
            ui.srcIncDec.hidden = true;
            ui.dstLength.readOnly = false;
            ui.dstIncDec.hidden = true;
            ui.fillIncrement.hidden = true;
            ui.fillIncAmount.hidden = true;
            ui.tableSize.hidden = true;
            ui.tableSrcAddressInc.hidden = true;
            break;
        case "f2b":
            ui.transferMode.hidden = false;
            ui.transferMode.readOnly = false;
            ui.configureTransferSize.hidden = false;
            ui.transferSize.hidden = !inst.configureTransferSize;
            ui.srcLength.readOnly = false;
            ui.srcIncDec.hidden = true;
            ui.dstLength.readOnly = false;
            ui.dstIncDec.hidden = false;
            ui.fillIncrement.hidden = true;
            ui.fillIncAmount.hidden = true;
            ui.tableSize.hidden = true;
            ui.tableSrcAddressInc.hidden = true;
            break;
        case "b2f":
            ui.transferMode.hidden = false;
            ui.transferMode.readOnly = false;
            ui.configureTransferSize.hidden = false;
            ui.transferSize.hidden = !inst.configureTransferSize;
            ui.srcLength.readOnly = false;
            ui.srcIncDec.hidden = false;
            ui.dstLength.readOnly = false;
            ui.dstIncDec.hidden = true;
            ui.fillIncrement.hidden = true;
            ui.fillIncAmount.hidden = true;
            ui.tableSize.hidden = true;
            ui.tableSrcAddressInc.hidden = true;
            break;
        case "b2b":
            ui.transferMode.hidden = false;
            ui.transferMode.readOnly = false;
            ui.configureTransferSize.hidden = false;
            ui.transferSize.hidden = !inst.configureTransferSize;
            ui.srcLength.readOnly = false;
            ui.srcIncDec.hidden = false;
            ui.dstLength.readOnly = false;
            ui.dstIncDec.hidden = false;
            ui.fillIncrement.hidden = true;
            ui.fillIncAmount.hidden = true;
            ui.tableSize.hidden = true;
            ui.tableSrcAddressInc.hidden = true;
            break;
        case "fill":
            // also set transfer mode to block
            inst.transferMode = "SINGLE_BLOCK";
            ui.transferMode.readOnly = true;
            ui.srcLength.readOnly = true;
            ui.srcIncDec.hidden = true;
            ui.dstLength.readOnly = false;
            ui.dstIncDec.hidden = false;
            ui.configureTransferSize.hidden = false;
            ui.transferSize.hidden = !inst.configureTransferSize;
            ui.fillIncrement.hidden = false;
            ui.fillIncAmount.hidden = false;
            ui.tableSize.hidden = true;
            ui.tableSrcAddressInc.hidden = true;
            break;
        case "table":
            inst.transferMode = "SINGLE_BLOCK";
            ui.transferMode.readOnly = true;
            inst.srcLength = "DL_DMA_WIDTH_LONG";
            inst.dstLength = "DL_DMA_WIDTH_WORD";
            ui.srcLength.readOnly = true;
            ui.srcIncDec.hidden = true;
            ui.dstLength.readOnly = true;
            ui.dstIncDec.hidden = true;
            ui.configureTransferSize.hidden = true;
            ui.transferSize.hidden = true;
            ui.fillIncrement.hidden = true;
            ui.fillIncAmount.hidden = true;
            ui.tableSize.hidden = false;
            ui.tableSrcAddressInc.hidden = false;
            break;
        case "gather":
            ui.transferMode.hidden = false;
            ui.transferMode.readOnly = false;
            ui.configureTransferSize.hidden = false;
            ui.transferSize.hidden = !inst.configureTransferSize;
            ui.srcLength.readOnly = false;
            ui.srcIncDec.hidden = false;
            ui.dstLength.readOnly = false;
            ui.dstIncDec.hidden = true;
            ui.fillIncrement.hidden = true;
            ui.fillIncAmount.hidden = true;
            ui.tableSize.hidden = true;
            ui.tableSrcAddressInc.hidden = true;
        default:
            break;
    }
}

let channelConfig = [
    {
        name            : "chanInstName",
        displayName     : "DMA Channel",
        default         : "",
        default         : channelOptions[0].name,
        options         : channelOptions
    },
    {
        name            : "dmaInstance",
        displayName     : "Parent DMA",
        default         : "",
        hidden          : true,
        getValue        : (inst) => {
            return Common.getDmaInstanceName(inst.chanInstName);
        }
    },
    {
        name            : "channelID",
        displayName     : "Channel ID",
        description     : "Unique Channel Identification",
        longDescription : "Specific Channel Identification number from 0-n that corresponds to the actual channel hardware used by the module.",
        hidden          : true,
        default         : "",
        getValue        : (inst) => {
            return Common.getDmaChannelNum(inst.chanInstName);
        }
    },
    {
        name            : "triggerType",
        displayName     : "Trigger Type",
        longDescription : "Whether an internal or external DMA channel is selected as the DMA trigger. Refer to the datasheet for more information on the DMA channels.",
        default         : "DL_DMA_TRIGGER_TYPE_EXTERNAL",
        options         : dma_options.DL_DMA_TRIGGER_TYPE,
        onChange: (inst,ui) => {
            ui.triggerSelect.hidden         = (inst.triggerType == "DL_DMA_TRIGGER_TYPE_INTERNAL");
            ui.triggerSelectInternal.hidden = !(inst.triggerType == "DL_DMA_TRIGGER_TYPE_INTERNAL");
        }
    },
    {
        name            : "triggerSelect",
        displayName     : "Trigger Source",
        description     : "Device-Specific Triggers that can be selected",
        default         : dma_options.DL_DMA_TRIGGER_SOURCE[0].name,
        options         : dma_options.DL_DMA_TRIGGER_SOURCE.map(x=>({name:x.name, displayName:x.name.replace("DL_DMA_TRIGGER_SOURCE_","")})),
    },
    {
        name            : "triggerSelectInternal",
        displayName     : "Trigger Select",
        description     : "Device-Specific Triggers that can be selected",
        default         : 0,
        hidden          : true,
        options         : (inst) => Array.from({length: getChannelCount(inst.dmaInstance)}, (_, ch) => ({name: ch}))
    },
    {
        name            : "addressMode",
        displayName     : "Address Mode",
        description     : "Determines the addressing mode used for the specific DMA channel",
        longDescription : `
The addressing modes allow for different addressing modes

* Fill Mode (extended mode) - in fill mode, the DMA controller takes a predefined pattern
and writes the pattern to a user defined segment of memory.
* Table Mode (extended mode) - the DMA controller executes two reads from the source and
one write to a determined destination. This feature can be leveraged to interpret a table
of addresses and data and uses the DMA to efficiently program that data to their associated
addresses without CPU intervention
        `,
        default         : "f2f",
        options         : [
            {name: "f2f",    displayName: "Fixed addr. to Fixed addr."},
            {name: "f2b",    displayName: "Fixed addr. to Block addr."},
            {name: "b2f",    displayName: "Block addr. to Fixed addr."},
            {name: "b2b",    displayName: "Block addr. to Block addr."},
            {name: "fill",   displayName: "Fill Data Extended Mode"},
            {name: "table",  displayName: "Data Table Extended Mode"},
            {name: "gather", displayName: "Gather Data Extended Mode"}
        ],
        onChange        : onChangeAddressMode
    },
    {
        name: "automaticEnable",
        displayName: "Automatic Enable",
        description: "Configures Automatic Enable Mode of the specific DMA channel.",
        longDescription: `
Automatic Enable Mode allows the DMA to be automatically triggered after any update is made
to one register in the DMA, rather than requiring two registers accesses to restart the transfer.
Automatic Enable Mode can be configured when one of the following registers change:
* DMASA - DMA Source Address
* DMADA - DMA Destination Address
* DMASZ - DMA Size
                `,
        default: dma_options.DL_DMA_AUTOEN[0].name,
        options: dma_options.DL_DMA_AUTOEN
    },
    {
        name            : "srcLength",
        displayName     : "Source Length",
        description     : "The size of the source transfer",
        longDescription : `
The size of the source transfer determines the size of the data transfer from the source
side to the destination, as well as the increment on each transfer if configured as a block.
\nIt is possible for an uneven transfer size to be configured. If the source is larger than the
destination, only the lower portion of the short word will be transferred, and the upper portion
is ignored. If the destination is larger, the upper portion source is zero-padded in order to fill
the entire segment.
\n**NOTE: Source Length is not used by the Fill Address Mode**
        `,
        default     : "DL_DMA_WIDTH_WORD",
        options     : dma_options.DL_DMA_WIDTH
    },
    {
        name            : "srcIncDec",
        displayName     : "Source Address Direction",
        description     : "Block Address Increment/Decrement Direction",
        longDescription : `
If the Source Is configured as a Block, then the source address will increment or decrement the given address
in DMASAx by the amount given in Source Length. This configures the direction of that amount.`,
        default         : "DL_DMA_ADDR_INCREMENT",
        options         : dma_options.DL_DMA_INCREMENT,
        hidden          : true

    },
    {
        name            : "dstLength",
        displayName     : "Destination Length",
        description     : "The size of the destination transfer",
        longDescription : `
The size of the destination transfer determines the size of the data transfer from the source
side to the destination, as well as the increment on each transfer if configured as a block.
\nIt is possible for an uneven transfer size to be configured. If the source is larger than the
destination, only the lower portion of the short word will be transferred, and the upper portion
is ignored. If the destination is larger, the upper portion source is zero-padded in order to fill
the entire segment.
        `,
        default     : "DL_DMA_WIDTH_WORD",
        options     : dma_options.DL_DMA_WIDTH
    },
    {
        name            : "dstIncDec",
        displayName     : "Destination Address Direction",
        description     : "Block Address Increment/Decrement Direction",
        longDescription : `
If the Destination Is configured as a Block, then the destination address will increment or decrement the given address
in DMADAx by the amount given in Destination Length. This configures the direction of that amount.`,
        default         : "DL_DMA_ADDR_INCREMENT",
        options         : dma_options.DL_DMA_INCREMENT,
        hidden          : true
    },
    {
        name: "FILL_MODE_GROUP",
        displayName: "Fill Mode Parameters",
        collapsed: false,
        config: [
            {
                name        : "fillIncrement",
                displayName : "Fill Increment",
                description : "Option to increment/decrement the fill pattern",
                default     : "UNCHANGED",
                options     : [
                    {name: "UNCHANGED", displayName: "Unchanged"},
                    {name: "DECREMENT", displayName: "Decrement"},
                    {name: "INCREMENT", displayName: "Increment"}
                ],
                hidden      : true,
            },
            {
                name        : "fillIncAmount",
                displayName : "Increment Amount",
                description : "Amount to increment or decrement",
                default     : "DL_DMA_WIDTH_WORD",
                options     : dma_options.DL_DMA_WIDTH,
                hidden      : true
            }
        ],
    },
    {
        name            : "TABLE_MODE_GROUP",
        displayName     : "Table Mode Parameters",
        collapsed       : false,
        config          : [
            {
                name        : "tableSize",
                displayName : "Table Size",
                default     : 20,
                isInteger   : true,
                range       : [0, 65535], /* 0 to 0xFFFF */
                hidden      : true
            },
            {
                name        : "tableSrcAddressInc",
                displayName : "Source Address Increment",
                description : "Option to increment/decrement the source address after a transfer",
                longDescription: `
After reading the source address from the table and writing the data to that place in memory, the source
address can be subsequently incremented or decremented to write to the next Word (4-byte) address on a future
transfer.
                `,
                default     : "UNCHANGED",
                options     : [
                    {name: "UNCHANGED", displayName: "Unchanged"},
                    {name: "DECREMENT", displayName: "Decremented"},
                    {name: "INCREMENT", displayName: "Incremented"}
                ],
                hidden      : true

            }
        ],
    },
    {
        name        : "configureTransferSize",
        displayName : "Configure Transfer Size",
        default     : false,
        onChange: (inst,ui)=>{
            ui.transferSize.hidden = !inst.configureTransferSize;
        }
    },
    {
        name        : "transferSize",
        displayName : "Transfer Size",
        hidden      : true,
        description : "Transfer Size parameter with different functions depending on Transfer Mode",
        longDescription: `
The Transfer Size is used in tandem with **Transfer Mode** to determine the number of single transfers
expected or the size of a transfer block.
        `,
        default     : 1,
        isInteger   : true,
        range       : [0, 65535] /* 0 to 0xFFFF */

    },
    {
        name            : "transferMode",
        displayName     : "Transfer Mode",
        default         : "SINGLE",
        description     : "Transfer Mode for the specific DMA Channel",
        longDescription : `
The transfer modes are selectable by channel and determines how bytes will be transferred
from source to destination. The four modes are:
* Single Transfer - Each transfer requires a trigger, and the DMA is disabled after the number
of transfers set by **Transfer Size** has been made.
* Block Transfer - A complete block of size **Transfer Size** is transferred with one trigger. the DMA is disabled at the
end of each transfer.
* Repeated Single Transfer - Each transfer requires a trigger and the DMA remains enabled after all have been made.
* Repeated Block Transfer - A complete block of size **Transfer Size** is transferred with one trigger
and the DMA remains enabled.
        `,
        options         : [
            {name: "SINGLE", displayName: "Single"},
            {name: "SINGLE_BLOCK", displayName: "Block"},
            {name: "FULL_CH_REPEAT_SINGLE", displayName: "Repeat Single"},
            {name: "FULL_CH_REPEAT_BLOCK", displayName: "Repeat Block"}
        ]
    },
    {
        name: "INTERRUPT_GROUP",
        displayName: "Interrupt Configuration",
        collapsed: false,
        config: [
            {
                name            : "enableInterrupt",
                displayName     : "Enable Channel Interrupt",
                description     : "Generates Interrupt when transfer size (DMASZ) is set to 0",
                longDescription : `
    Each DMA Channel has its own RIS flag. Each RIS flag is set in any mode when the corresponding
    DMASZx register (size of transaction) counts to zero. If the interrupt is enabled, an interrupt
    request is generated.
    \nAll RIS flags are prioritized, with DMA0 being the highest. The highest priority pending interrupt
    sets a value in the IIDX register. Any access of the IIDX register will clear the highest priority
    pending interrupt only.
    \nAddressing Modes and Interrupt Generation:
    * Single Transfer (normal or repeated): When transfer number is reached.
    * Block Transfer (normal or repeated): When an entire block is transferred.
    * Fill Mode: When the full block has been filled with the pattern.
    * Table Mode: When all entr ies in the table have been transferred.
                `,
                default         : false,
            },
            {
                name            : "enableEarlyInterrupt",
                displayName     : "Enable Early Channel Interrupt",
                description     : "Early IRQ for DMA channel interrupt.",
                longDescription : `
Available for FULL-channel only. Early IRQ for DMA channel interrupt. Size counter has reached early IRQ threshold.
                `,
                default         : false,
                onChange        : (inst, ui) => {
                    ui.earlyIntThresh.hidden = !inst.enableEarlyInterrupt;
                }
            },
            // DL_DMA_Full_Ch_setEarlyInterruptThreshold
            {
                name            : "earlyIntThresh",
                displayName     : "Early Channel Interrupt Threshold",
                description     : "When to generate the early interrupt.",
                longDescription : `
Select to generate Early-IRQ event when DMASZ reaches the specified point of the
original transfer size
                `,
                hidden          : true,
                default         : "DISABLED",
                options         : [
                    {name: "DISABLED", displayName: "Disable early interrupt events"},
                    {name: "1", displayName: "1 transfer pending"},
                    {name: "2", displayName: "2 transfers pending"},
                    {name: "4", displayName: "4 transfers pending"},
                    {name: "8", displayName: "8 transfers pending"},
                    {name: "32", displayName: "32 transfers pending"},
                    {name: "64", displayName: "64 transfers pending"},
                    {name: "HALF", displayName: "Half point of transfer size"},
                ],
            },
        ]
    },
]

function onValidate(inst, validation)
{
    // Check for duplicate instances
    var usedInsts = inst.$module.$instances.map(x=>x.chanInstName );
    if(Common.findDuplicates(usedInsts).duplicates.includes(inst.chanInstName)) {
        validation.logError(
            "This instance is already in use!", inst, "chanInstName");
    }

    // Check for full channel features
    if(inst.channelID >= getFullChannelCount(inst.dmaInstance)) {
        if(["FULL_CH_REPEAT_BLOCK","FULL_CH_REPEAT_SINGLE"].includes(inst.transferMode)){
            validation.logError("Repeat Mode only available on Full DMA Channels.", inst, ["transferMode", "chanInstName"]);
        }
        if(["fill","table","gather"].includes(inst.addressMode)){
            validation.logError("Selected Address Mode only available on Full DMA Channels.", inst, ["addressMode", "chanInstName"]);
        }
        if(inst.enableEarlyInterrupt){
            validation.logError("Early IRQ only available on Full DMA Channels.", inst, ["enableEarlyInterrupt", "chanInstName"]);
        }
    }
    else {
        validation.logInfo("Currently using a Full Channel.", inst, ["chanInstName"])
    }

}

let longDescription = ``

var dmaModule = {
    displayName         : "DMA",
    description         : "DMA",
    defaultInstanceName : "APP_DMACH_",
    longDescription     : longDescription,

    maxInstances : channelOptions.length,
    config       : channelConfig,
    validate     : onValidate,
    moduleStatic : {
        config : globalConfig,
        moduleInstances : globalModuleInstances,
        modules: Common.autoForceModules(["config", "sysctl"]),
    },

    templates: {
        configc: "/drivers/dma/"+soc.getDriverVer("dma")+"/dl_dma_config.c.xdt",
        configh: "/drivers/dma/"+soc.getDriverVer("dma")+"/dl_dma_config.h.xdt",
        Call: true,
        Reset: true,
        Power: true,
        Pinmux: true,
        Function: true,
    },
    uiAdd : "staticAndInstance"

};


exports = dmaModule;
