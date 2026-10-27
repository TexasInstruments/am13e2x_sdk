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
 *  ======== sync.syscfg.js ========
 */
"use strict";

let Common = system.getScript("/common");
let soc = system.getScript(`/soc/${Common.getSocName()}/drivers`);
let xbar_options = system.getScript(`/driverlib/device_driverlib_peripherals/${Common.getSocName()}/dl_xbar.js`);

/* Intro splash on GUI */
let longDescription =
`The Sync module configures the Sync hardware block, which routes synchronisation and trigger \
signals between peripherals. It manages three independent signal paths:

- **External Sync Output (EXTSYNCOUT):** Selects a single PWM or ECAP sync-out pulse to drive the \
EXTSYNCOUT path, allowing the device to act as a sync source for external devices via the Output XBAR.
- **External ADCSOCA:** Selects one or more trigger signals that are OR-combined to generate the event ADCSOCA.
- **External ADCSOCB:** Selects one or more trigger signals that are OR-combined to generate the event ADCSOCB.

**Note:** EXTSYNCOUT, ADCSOCA, and ADCSOCB are internal signals only. They are not directly available \
on a device pin from this module. To observe or use these signals externally, the Output XBAR must be \
configured to select the signal as a source and map it to a GPIO pin. These signals are also available \
as source inputs to the PWM XBAR, where they can be routed to Trip Zone inputs of the MCPWM peripheral.

The read-only *XBARs Connected* and *Pins Connected* fields reflect which XBAR channels and \
GPIO pins are currently routing each sync signal downstream.`


function getConnectedXBARs(name)
{
    let xbars = []
    if (Object.keys(system.modules).includes("/drivers/outputxbar")) {
        for (let inst of system.modules["/drivers/outputxbar"].$instances) {
            for (let src of inst.sourceSignals) {
                if (src.includes(name)) {
                    xbars.push(inst.outputNum)
                }
            }
        }
    }
    if (Object.keys(system.modules).includes("/drivers/pwmxbar")) {
        for (let inst of system.modules["/drivers/pwmxbar"].$instances) {
            for (let src of inst.sourceSignals) {
                if (src.includes(name)) {
                    xbars.push(inst.tripInput.replace("DL_",""))
                }
            }
        }
    }
    if(xbars.length == 0)
        return "None"
    else
        return xbars.toString()
}

function getConnectedPins(name)
{
    let pins = []
    if (Object.keys(system.modules).includes("/drivers/outputxbar")) {
        for (let inst of system.modules["/drivers/outputxbar"].$instances) {
            for (let src of inst.sourceSignals) {
                if (src.includes(name)) {
                    pins.push(inst.peripheral.outputXbarPin.$solution.devicePinName)
                }
            }
        }
    }
    if(pins.length == 0)
        return "None"
    else
        return pins.toString()
}

let config = [
    {
        name        : "ExtSyncOut_Config_Group",
        displayName : "External Sync Output (EXTSYNCOUT) Configuration",
        collapsed   : false,
        config      : [
            {
                name            : "extSyncOutsource",
                displayName     : "Source Signal",
                longDescription : "Selects the signal that drives the External Sync Output (EXTSYNCOUT). The chosen source is routed directly to the EXTSYNCOUT path; only one source can be active at a time.",
                default         : xbar_options.DL_XBAR_SyncOutSource[0].name,
                options         : xbar_options.DL_XBAR_SyncOutSource.map(x=> ({name: x.name, displayName: x.name.replace("DL_XBAR_SYNCOUT_","") + "SYNCOUT"}))
            },
            {
                name            : "extSyncOutXbarsUsed",
                displayName     : "XBARs Connected",
                longDescription : "Read-only. Lists the Output XBAR channels currently forwarding the EXTSYNCOUT signal to a GPIO pin. Populated automatically when an Output XBAR instance selects EXTSYNCOUT as a source. Shows 'None' if no XBAR channel is routing this signal.",
                default         : "",
                getValue        : (inst) => {return getConnectedXBARs("EXTSYNCOUT")}
            },
            {
                name            : "extSyncOutPinsUsed",
                displayName     : "Pins Connected",
                longDescription : "Read-only. Lists the GPIO pins currently outputting the EXTSYNCOUT signal via the Output XBAR. Populated automatically from Output XBAR instances that select EXTSYNCOUT as a source. Shows 'None' if no pin is connected.",
                default         : "",
                getValue        : (inst) => {return getConnectedPins("EXTSYNCOUT")}
            },
            {
                name            : "extSyncOutLock",
                displayName     : "Lock Ext Sync Out Configuration",
                longDescription : "When enabled, locks the External Sync Output configuration registers, preventing further software changes until the next reset.",
                default         : false
            }
        ]
    },
    {
        name        : "ADCSOC_Config_Group",
        displayName : "ADCSOC Configuration",
        collapsed   : false,
        config      : [
            {
                name        : "ADCSOCA_Config_Group",
                displayName : "ADCSOCA Configuration",
                collapsed   : false,
                config      : [
                    {
                        name            : "adcSocASources",
                        displayName     : "Source Signals",
                        longDescription : "Selects one or more trigger signals that are OR-combined to generate the ADCSOCA signal. Multiple signals can be selected simultaneously; the pulse is asserted when any selected signal is active.",
                        default         : [],
                        minSelections   : 0,
                        options         : xbar_options.DL_XBAR_ADCSOCOUT.map(x=> ({name: x.name, displayName: x.name.replace("DL_XBAR_ADCSOCOUT_","") + "_SOCA"}))
                    },
                    {
                        name            : "adcSocAXbarsUsed",
                        displayName     : "XBARs Connected",
                        longDescription : "Read-only. Lists the Output XBAR channels currently forwarding the ADCSOCA signal. Shows 'None' if no XBAR channel is routing this signal.",
                        default         : "",
                        getValue        : (inst) => {return getConnectedXBARs("ADCSOCA")}
                    },
                    {
                        name            : "adcSocAPinsUsed",
                        displayName     : "Pins Connected",
                        longDescription : "Read-only. Lists the GPIO pins currently outputting the ADCSOCA signal via the Output XBAR. Shows 'None' if no pin is connected.",
                        default         : "",
                        getValue        : (inst) => {return getConnectedPins("ADCSOCA")}
                    },
                ]
            },
            {
                name        : "ADCSOCB_Config_Group",
                displayName : "ADCSOCB Configuration",
                collapsed   : false,
                config      : [
                    {
                        name            : "adcSocBSources",
                        displayName     : "Source Signals",
                        longDescription : "Selects one or more trigger signals that are OR-combined to generate the ADCSOCB signal. Multiple signals can be selected simultaneously; the pulse is asserted when any selected signal is active.",
                        default         : [],
                        minSelections   : 0,
                        options         : xbar_options.DL_XBAR_ADCSOCOUT.map(x=> ({name: x.name, displayName: x.name.replace("DL_XBAR_ADCSOCOUT_","") + "_SOCB"}))
                    },
                    {
                        name            : "adcSocBXbarsUsed",
                        displayName     : "XBARs Connected",
                        longDescription : "Read-only. Lists the Output XBAR channels currently forwarding the ADCSOCB signal. Shows 'None' if no XBAR channel is routing this signal.",
                        default         : "",
                        getValue        : (inst) => {return getConnectedXBARs("ADCSOCB")}
                    },
                    {
                        name            : "adcSocBPinsUsed",
                        displayName     : "Pins Connected",
                        longDescription : "Read-only. Lists the GPIO pins currently outputting the ADCSOCB signal via the Output XBAR. Shows 'None' if no pin is connected.",
                        default         : "",
                        getValue        : (inst) => {return getConnectedPins("ADCSOCB")}
                    }
                ]
            },
            {
                name            : "adcSocLock",
                displayName     : "Lock ADC SOC Configuration",
                longDescription : "When enabled, locks the ADC SOC (both SOC-A and SOC-B) configuration registers, preventing further software changes until the next reset.",
                default         : false
            }
        ]
    }

]

function updateDotDataBase(mod, dataBase) {
    let sync = mod.$static
    let extSyncOutsource = sync.extSyncOutsource.replace("DL_XBAR_SYNCOUT_","") + "_SYNCOUT"
    let adcSocASources  = sync.adcSocASources.map(x=> x.replace("DL_XBAR_ADCSOCOUT_","") + "_SOCA")
    let adcSocBSources = sync.adcSocBSources.map(x=> x.replace("DL_XBAR_ADCSOCOUT_","") + "_SOCB")

    dataBase.addMiscSignal("EXTSYNCOUT")
    dataBase.addSignal(extSyncOutsource)
    dataBase.addConnection(extSyncOutsource, "EXTSYNCOUT")

    if(adcSocASources.length > 0) {
        dataBase.addMiscSignal("ADCSOCA")
        for(let signal of adcSocASources){
            dataBase.addSignal(signal)
        }
        dataBase.addConnection("{" + adcSocASources.join(" ") + "}", "ADCSOCA")
    }

    if(adcSocBSources.length > 0) {
        dataBase.addMiscSignal("ADCSOCB")
        for(let signal of adcSocBSources){
            dataBase.addSignal(signal)
        }
        dataBase.addConnection("{" + adcSocBSources.join(" ") + "}", "ADCSOCB")
    }
}

var syncModule = {
    displayName: "SYNC",
    description: "SYNC",
    longDescription: longDescription,
    uiAdd: "staticOnly",

    moduleStatic: {
        config,
        modules: Common.autoForceModules(["config", "sysctl"])
    },

    templates: {
        configc: "/drivers/sync/"+soc.getDriverVer("sync")+"/dl_sync_config.c.xdt",
        configh: "/drivers/sync/"+soc.getDriverVer("sync")+"/dl_sync_config.h.xdt",
        Call: true,
        Reset: false,
        Power: false,
        Pinmux: false,
        Function: true
    },

    updateDotDataBase
};


exports = syncModule;
