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
 *  ======== mcpwm.syscfg.js ========
 */
"use strict";


let Common = system.getScript("/common");
let device = Common.getSocName()
let soc    = system.getScript(`/soc/${Common.getSocName()}/drivers`);
let pwm_options  = system.getScript(`/driverlib/device_driverlib_peripherals/${Common.getSocName()}/dl_mcpwm.js`);
let xbar_options = system.getScript(`/driverlib/device_driverlib_peripherals/${Common.getSocName()}/dl_xbar.js`);

let oneShotSources = pwm_options.DL_MCPWM_TZ_SIGNAL.filter(x => x.name.includes("OST") && x.name.startsWith("DL_MCPWM_TZ_SIGNAL_OST"));

/* Map each OST signal to the corresponding PWMXBAR trip input by position (OST1→TRIP1, …). */
let ostToXbarTrip = Object.fromEntries(
    oneShotSources.map((ost, i) => [ost.name, xbar_options.DL_XBAR_TripNum[i].name])
);

let pinNames = ["1A", "1B", "2A", "2B", "3A", "3B"]
let aqNames  = ["PWM1A","PWM1B","PWM2A","PWM2B","PWM3A","PWM3B"]

let mcpwmBases = Object.keys(system.deviceData.peripherals).filter(x => x.startsWith("MCPWM"))


/* Returns true when a named preset (not NONE/CUSTOM) is active. */
function isPresetActive(preset) {
    return preset !== "NONE" && preset !== "CUSTOM";
}

/* Extracts the DB mode string ("AH","AL","AHC","ALC","DUAL") from a preset name, or "NONE". */
function getPresetDbMode(preset) {
    if (!isPresetActive(preset)) return "NONE";
    let parts = preset.split("_");
    return (parts[1] === "DB") ? parts[2] : "NONE";
}

/* Return requiredArgs object for dead-band sub-module. Empty object = no locking (CUSTOM/NONE). */
function getDbPresetArgs(mode) {
    if (mode === "AH")   return { inputRED: "DL_MCPWM_DB_INPUT_PWMA", inputFED: "DL_MCPWM_DB_INPUT_PWMA",
        polarityRED: "DL_MCPWM_DB_POLARITY_ACTIVE_HIGH", polarityFED: "DL_MCPWM_DB_POLARITY_ACTIVE_HIGH",
        enableRED: true,  enableFED: true,  outputSwapOutA: false, outputSwapOutB: false };
    if (mode === "AL")   return { inputRED: "DL_MCPWM_DB_INPUT_PWMA", inputFED: "DL_MCPWM_DB_INPUT_PWMA",
        polarityRED: "DL_MCPWM_DB_POLARITY_ACTIVE_LOW",  polarityFED: "DL_MCPWM_DB_POLARITY_ACTIVE_LOW",
        enableRED: true,  enableFED: true,  outputSwapOutA: false, outputSwapOutB: false };
    if (mode === "AHC")  return { inputRED: "DL_MCPWM_DB_INPUT_PWMA", inputFED: "DL_MCPWM_DB_INPUT_PWMA",
        polarityRED: "DL_MCPWM_DB_POLARITY_ACTIVE_HIGH", polarityFED: "DL_MCPWM_DB_POLARITY_ACTIVE_LOW",
        enableRED: true,  enableFED: true,  outputSwapOutA: false, outputSwapOutB: false };
    if (mode === "ALC")  return { inputRED: "DL_MCPWM_DB_INPUT_PWMA", inputFED: "DL_MCPWM_DB_INPUT_PWMA",
        polarityRED: "DL_MCPWM_DB_POLARITY_ACTIVE_LOW",  polarityFED: "DL_MCPWM_DB_POLARITY_ACTIVE_HIGH",
        enableRED: true,  enableFED: true,  outputSwapOutA: false, outputSwapOutB: false };
    if (mode === "DUAL") return { inputRED: "DL_MCPWM_DB_INPUT_PWMB", inputFED: "DL_MCPWM_DB_INPUT_DB_RED",
        polarityRED: "DL_MCPWM_DB_POLARITY_ACTIVE_HIGH", polarityFED: "DL_MCPWM_DB_POLARITY_ACTIVE_HIGH",
        enableRED: false, enableFED: true,  outputSwapOutA: false, outputSwapOutB: false };
    return {};
}

function applyTargetFrequencyAndDuty(inst) {
    if (inst.targetFrequencyKHz <= 0) {
        return;
    }

    let targetFrequencyHz = inst.targetFrequencyKHz * 1e3;
    let period;
    if (inst.timeBase.counterMode == "DL_MCPWM_COUNTER_MODE_UP") {
        period = Math.round(inst.timeBase.tbClkFreq / targetFrequencyHz) - 1;
    }
    else if (inst.timeBase.counterMode == "DL_MCPWM_COUNTER_MODE_UP_DOWN") {
        period = Math.round(inst.timeBase.tbClkFreq / targetFrequencyHz / 2);
    }
    else {
        return;
    }
    if (period > 0xFFFF) {
        return;
    }
    period = Math.max(period, 0);
    inst.timeBase.periodValue = period;

    let counterCompare = inst.counterCompare;
    let dutyTargets = {
        PWM1_CMPA: "PWM1_dutyCycleA", PWM1_CMPB: "PWM1_dutyCycleB",
        PWM2_CMPA: "PWM2_dutyCycleA", PWM2_CMPB: "PWM2_dutyCycleB",
        PWM3_CMPA: "PWM3_dutyCycleA", PWM3_CMPB: "PWM3_dutyCycleB",
    };
    let isCenterAligned = (inst.timeBase.counterMode == "DL_MCPWM_COUNTER_MODE_UP_DOWN");
    for (let cmpName of Object.keys(dutyTargets)) {
        let duty = inst[dutyTargets[cmpName]];
        if (duty <= 0) {
            continue;
        }
        /* Center-aligned: HIGH from CMPA↑ to CMPA↓, so duty = (PERIOD-CMPA)/PERIOD
         * Edge-aligned:   HIGH from Zero to CMPA↑,  so duty = CMPA/PERIOD           */
        counterCompare[cmpName] = isCenterAligned
            ? Math.round(period * (1 - duty / 100))
            : Math.round(period * duty / 100);
    }
}

let config = [
    {
        name        : "mcpwmBase",
        displayName : "MCPWM Instance",
        default     : "Any",
        options     : ["Any", ...mcpwmBases].map(x=>({name:x})),
        onChange    : (inst, ui) => {
            ui.selectedInstance.hidden = (inst.mcpwmBase != "Any");
        }
    },
    {
        name        : "selectedInstance",
        displayName : "Selected Instance",
        description : "Instance can be selected under Pinmux",
        default     : "",
        getValue    : (inst) => {
            let solution = "";
            try{
                solution = inst.peripheral.$solution.peripheralName;
            }catch (e) {
                // do nothing
            }
            return solution;
        }
    },
    {
        name        : "pinList",
        displayName : "Add External Pins",
        hidden      : false,
        default     : pinNames,
        minSelections: 0,
        options     : pinNames.map(x => ({name: x, displayName:"MCPWMx_" + x})),
    },
    {
        name        : "registerInterrupt",
        displayName : "Register Interrupt In The Core",
        default     : false
    },
    {
        name        : "GROUP_GLOBAL_PWM_PRESET",
        displayName : "Quick Global PWM Setup",
        collapsed   : false,
        description : "One-click setup for settings that apply to every channel on this MCPWM instance",
        longDescription : `Alignment and switching frequency/duty-cycle are properties of the Time
Base, which is shared by all 3 channels on this MCPWM instance - these presets configure them for
all channels at once, rather than per-channel. Pick an alignment first (it determines how the
Target Frequency button computes the Time Base Period, and how the per-channel presets in the
Action Qualifier submodule compute their actions), then enter a target frequency/duty-cycle and
click Apply.

![Generic PWM output](.meta/drivers/mcpwm/v0/images/mcpwm_basic.png "Generic PWM output")

![Edge-Aligned PWM](.meta/drivers/mcpwm/v0/images/mcpwm_edge_aligned.png "Edge-Aligned PWM")

![Center-Aligned PWM](.meta/drivers/mcpwm/v0/images/mcpwm_center_aligned.png "Center-Aligned PWM")`,
        config      : [
            {
                name        : "quickPreset",
                displayName : "Quick PWM Preset",
                description : "Configures alignment, AQ actions, and optionally dead-band mode in one step",
                longDescription :
`Select a preset to instantly configure:
- **Alignment** — Edge-aligned (count-up) or Center-aligned (count-up-down)
- **Output polarity** — Active High or Active Low
- **Dead-band** — disabled (No Deadband) or enabled with the chosen mode (AH / AL / AHC / ALC / Dual Edge)

Applying a preset writes the Time Base counter mode, all enabled Action Qualifier channels, and (when
"Deadband" is selected) enables the Dead-Band sub-module and sets its input routing, polarity, and
delay-path enables. Target frequency, compare values, and delay tick counts are left unchanged.

Re-applying the same or a different preset will overwrite any manual AQ or dead-band changes made
after the previous application.`,
                default     : "NONE",
                options     : [
                    { name: "CUSTOM",         displayName: "Custom (configure submodules manually)" },
                    { name: "NONE",           displayName: "— Select a preset —" },
                    { name: "EDGE_NODB_AH",   displayName: "Edge Aligned, No Deadband, Active High" },
                    { name: "EDGE_NODB_AL",   displayName: "Edge Aligned, No Deadband, Active Low" },
                    { name: "EDGE_DB_AH",     displayName: "Edge Aligned, Deadband, Active High" },
                    { name: "EDGE_DB_AL",     displayName: "Edge Aligned, Deadband, Active Low" },
                    { name: "EDGE_DB_AHC",    displayName: "Edge Aligned, Deadband, Active High Complementary" },
                    { name: "EDGE_DB_ALC",    displayName: "Edge Aligned, Deadband, Active Low Complementary" },
                    { name: "EDGE_DB_DUAL",   displayName: "Edge Aligned, Deadband, Dual Edge Delay" },
                    { name: "CENTER_NODB_AH", displayName: "Center Aligned, No Deadband, Active High" },
                    { name: "CENTER_NODB_AL", displayName: "Center Aligned, No Deadband, Active Low" },
                    { name: "CENTER_DB_AH",   displayName: "Center Aligned, Deadband, Active High" },
                    { name: "CENTER_DB_AL",   displayName: "Center Aligned, Deadband, Active Low" },
                    { name: "CENTER_DB_AHC",  displayName: "Center Aligned, Deadband, Active High Complementary" },
                    { name: "CENTER_DB_ALC",  displayName: "Center Aligned, Deadband, Active Low Complementary" },
                    { name: "CENTER_DB_DUAL", displayName: "Center Aligned, Deadband, Dual Edge Delay" },
                ],
                onChange    : (inst, ui) => {
                    let preset = inst.quickPreset;
                    if (isPresetActive(preset)) {
                        inst.enableDeadBand = preset.includes("_DB_");
                    }
                    /* Refresh all duty-cycle visibility: respect both the channel enable flags
                     * and the deadband-preset B-channel suppression rule. */
                    for (let ch of [1, 2, 3]) {
                        for (let pin of ["A", "B"]) {
                            ui["PWM" + ch + "_dutyCycle" + pin].hidden = isDutyCycleHidden(inst, ch, pin);
                        }
                    }
                },
            },
            {
                name        : "targetFrequencyKHz",
                displayName : "Target PWM Frequency (kHz)",
                description : 'Enter desired switching frequency in kHz (decimals allowed, e.g. 0.5 for 500 Hz), then click Apply below',
                default     : 10.0,
            },
            ...[1, 2, 3].flatMap(ch => ["A", "B"].map(pin => (
                {
                    name        : "PWM" + ch + "_dutyCycle" + pin,
                    displayName : "PWM" + ch + " Duty Cycle " + pin + " (%)",
                    description : 'Enter desired duty cycle 0–100% (decimals allowed, e.g. 50.5), then click Apply below.',
                    default     : 50.0,
                    range       : [0, 100],
                }
            ))),
            {
                name        : "applyTargetFrequencyKHz",
                displayName : "",
                description : '',
                buttonText  : "Apply Target Frequency And Duty Cycle",
                longDescription : `Computes the Time Base Period from the desired switching
frequency above (using the currently selected alignment), then recomputes PWM1/2/3 CMPA/CMPB in the
Counter Compare submodule from the duty cycle (%) fields above, using the newly computed period.
Click this button again any time either the target frequency, the alignment, or any duty cycle (%)
field is changed, to keep the compare registers in sync.`,
                scriptingOnComplete : (inst, ui) => {
                    applyTargetFrequencyAndDuty(inst);
                },
            },
        ],
    },
    {
        name        : "GROUP_QUICK_TRIP_PRESET",
        displayName : "Quick PWM Trip Setup",
        collapsed   : false,
        description : "One-click setup for hardware PWM fault protection via Trip Zone",
        longDescription : `These presets configure hardware fault protection for this MCPWM instance
using the Trip Zone (TZ) submodule. Two trip sources are supported:

- **GPIO Trip** - a digital fault signal from an external circuit (e.g. gate-driver fault output,
  over-temperature flag) routed via InputXBAR → PWMXBAR → TZn. Add a GPIO module with an INPUT pin
  first, then select it below. The TZ channel is determined by the "GPIO Trip OST Signal" field.
- **CMPSS Overcurrent Trip** - the on-chip Comparator Subsystem (CMPSS) compares a sensed current
  against a DAC threshold and trips the PWM instantly in hardware with zero CPU latency, routed via
  PWMXBAR → TZn. Add a CMPSSLITE module first, then select the instance and comparator side below.
  The TZ channel is determined by the "CMPSS Trip OST Signal" field.

Both presets enable One-Shot trip mode (latch on fault, cleared by software), drive both PWM outputs
Low on trip, enable the Event Trigger with the TZ_OST interrupt source, and register the MCPWM
interrupt. To also handle CBC faults, add DL_MCPWM_INT_TZ_CBC manually in the Event Trigger
submodule. Both trips can be active simultaneously using separate TZ channels selected via the OST
Signal fields.`,
        config      : [
            {
                name        : "GROUP_GPIO_TRIP",
                displayName : "GPIO Fault Trip",
                collapsed   : true,
                config      : [
            {
                name        : "gpioTripSource",
                displayName : "GPIO Trip Input Pin",
                description : "Select a GPIO INPUT pin from an already-added GPIO module to use as the hardware fault trip source",
                default     : "NONE",
                options     : (inst) => {
                    let opts = [{name: "NONE", displayName: "- Add a GPIO module with an INPUT pin, then select here -"}];
                    let gpioMod = system.modules["/drivers/gpio"];
                    if (gpioMod) {
                        for (let g of gpioMod.$instances) {
                            for (let p of g.associatedPins) {
                                if (p.direction === "INPUT") {
                                    opts.push({
                                        name        : g.$name + "." + p.$name,
                                        displayName : g.$name + " / " + p.$name,
                                    });
                                }
                            }
                        }
                    }
                    return opts;
                },
            },
            {
                name        : "gpioTripPolarity",
                displayName : "GPIO Fault Signal Polarity",
                description : "The TZ input is natively active low. Active High: fault signal is HIGH when fault occurs — PWMXBAR output is inverted to drive TZ low. Active Low: fault signal is LOW when fault occurs — no inversion needed.",
                default     : "ACTIVE_HIGH",
                options     : [
                    { name: "ACTIVE_HIGH", displayName: "Active High (PWMXBAR output inverted)" },
                    { name: "ACTIVE_LOW",  displayName: "Active Low (no inversion)" },
                ],
            },
            {
                name        : "gpioTripOstSource",
                displayName : "GPIO Trip OST Signal",
                description : "Determines the PWMXBAR Trip channel (OST1 → TRIP1, OST2 → TRIP2, …). Updates the Trip Zone One-Shot Source reactively.",
                default     : oneShotSources[0].name,
                options     : oneShotSources,
            },
            {
                name        : "enableTripZonePreset",
                displayName : "Enable GPIO Fault Trip (adds InputXBAR + PWMXBAR submodules)",
                description : "When enabled, adds an InputXBAR and a PWMXBAR submodule wired for GPIO fault tripping. Configure the Trip Zone submodule (One-Shot action, etc.) separately under MCPWM Submodules.",
                default     : false,
                onChange    : (inst, ui) => {
                    if (inst.enableTripZonePreset) {
                        inst.enableTripZone     = true;
                        inst.enableEventTrigger = true;
                        inst.registerInterrupt  = true;
                    }
                },
            },
            ]}, /* end GROUP_GPIO_TRIP */
            {
                name        : "GROUP_CMPSS_TRIP",
                displayName : "CMPSS Overcurrent Trip",
                collapsed   : true,
                config      : [
            {
                name        : "cmpssTripSource",
                displayName : "CMPSS Trip Source",
                description : "Select a CMPSSLITE comparator output from an already-added CMPSSLITE module to use as the overcurrent trip source",
                default     : "NONE",
                options     : (inst) => {
                    let opts = [{name: "NONE", displayName: "- Add a CMPSSLITE module, then select here -"}];
                    let cmpssMod = system.modules["/drivers/cmpsslite"];
                    if (cmpssMod) {
                        for (let c of cmpssMod.$instances) {
                            let base = c.cmpssliteBase;
                            opts.push({name: base + "_CTRIPH", displayName: c.$name + " (" + base + ") - High Side (CTRIPH)"});
                            opts.push({name: base + "_CTRIPL", displayName: c.$name + " (" + base + ") - Low Side (CTRIPL)"});
                        }
                    }
                    return opts;
                },
            },
            {
                name        : "cmpssTripPolarity",
                displayName : "CMPSS Fault Signal Polarity",
                description : "The TZ input is natively active low. Active High: comparator asserts HIGH on overcurrent — PWMXBAR output is inverted to drive TZ low. Active Low: comparator asserts LOW on overcurrent — no inversion needed.",
                default     : "ACTIVE_HIGH",
                options     : [
                    { name: "ACTIVE_HIGH", displayName: "Active High (PWMXBAR output inverted)" },
                    { name: "ACTIVE_LOW",  displayName: "Active Low (no inversion)" },
                ],
            },
            {
                name        : "cmpssTripOstSource",
                displayName : "CMPSS Trip OST Signal",
                description : "Determines the PWMXBAR Trip channel (OST1 → TRIP1, OST2 → TRIP2, …). Updates the Trip Zone One-Shot Source reactively.",
                default     : oneShotSources.length > 1 ? oneShotSources[1].name : oneShotSources[0].name,
                options     : oneShotSources,
            },
            {
                name        : "enableCmpssTripPreset",
                displayName : "Enable CMPSS Overcurrent Trip (adds PWMXBAR submodule)",
                description : "When enabled, adds a PWMXBAR submodule wired for CMPSS overcurrent tripping. Configure the Trip Zone submodule (One-Shot action, etc.) separately under MCPWM Submodules.",
                default     : false,
                onChange    : (inst, ui) => {
                    if (inst.enableCmpssTripPreset) {
                        inst.enableTripZone     = true;
                        inst.enableEventTrigger = true;
                        inst.registerInterrupt  = true;
                    }
                },
            },
            ]}, /* end GROUP_CMPSS_TRIP */
        ],
    },
    {
        name        : "GROUP_MODULES",
        displayName : "MCPWM Submodules",
        collapsed   : false,
        config      : [
            {
                name            : "GROUP_ENABLE",
                displayName     : "Add / Remove Submodules",
                collapsed       : false,
                longDescription : "Removing a submodule will reset all its configurations to default",
                config          :[
                    ...aqNames.map(x => {
                        let ch  = x[3];
                        let pin = x[4];
                        return {
                            name        : "enable" + x,
                            displayName : "Add Action Qualifiers for " + x,
                            default     : true,
                            onChange    : (inst, ui) => {
                                ui["PWM" + ch + "_dutyCycle" + pin].hidden = isDutyCycleHidden(inst, ch, pin);
                                if (!inst["enable" + x]) {
                                    inst["PWM" + ch + "_dutyCycle" + pin] = 0;
                                }
                            },
                        }
                    }),
                    {
                        name        : "enableDeadBand",
                        displayName : "Add Dead Band Submodule",
                        default     : false,
                    },
                    {
                        name        : "enableTripZone",
                        displayName : "Add Trip Zone Submodule",
                        default     : false,
                    },
                    {
                        name        : "enableEventTrigger",
                        displayName : "Add Event Trigger Submodule",
                        default     : false,
                    },
                ]
            },
        ]
    }
]

/* Returns true when the duty-cycle input for a given channel should be hidden. */
function isDutyCycleHidden(inst, ch, pin) {
    if (!inst["enablePWM" + ch + pin]) { return true; }
    if (pin === "B") {
        let preset = inst.quickPreset;
        if (isPresetActive(preset) && preset.includes("_DB_") && !preset.endsWith("_DUAL")) { return true; }
    }
    return false;
}

const memoizedMCPWMFilter = _.memoize(
    (mcpwmBase) => (peripheral) => mcpwmBase == "Any" || mcpwmBase == peripheral.name,
    (mcpwmBase) => mcpwmBase
);

function onValidate(inst, validation)
{
    if (inst.enableTripZonePreset && inst.gpioTripSource === "NONE") {
        validation.logError(
            "Select a GPIO INPUT pin before applying the Trip Zone preset. Add a GPIO module with an INPUT pin first.",
            inst, "gpioTripSource");
    }

    if (inst.enableCmpssTripPreset && inst.cmpssTripSource === "NONE") {
        validation.logError(
            "Select a CMPSSLITE comparator output before applying the CMPSS Trip Zone preset. Add a CMPSSLITE module first.",
            inst, "cmpssTripSource");
    }

    if (inst.enableTripZonePreset && inst.enableTripZone &&
        !inst.tripZone.oneShotSource.includes(inst.gpioTripOstSource)) {
        validation.logWarning(
            "GPIO Trip OST Signal is " + inst.gpioTripOstSource + " but the Trip Zone sub-module OST sources " +
            "(" + inst.tripZone.oneShotSource.join(", ") + ") do not include it. " +
            "Re-apply the GPIO trip preset to sync the Trip Zone configuration.",
            inst, "gpioTripOstSource");
    }

    if (inst.enableCmpssTripPreset && inst.enableTripZone &&
        !inst.tripZone.oneShotSource.includes(inst.cmpssTripOstSource)) {
        validation.logWarning(
            "CMPSS Trip OST Signal is " + inst.cmpssTripOstSource + " but the Trip Zone sub-module OST sources " +
            "(" + inst.tripZone.oneShotSource.join(", ") + ") do not include it. " +
            "Re-apply the CMPSS trip preset to sync the Trip Zone configuration.",
            inst, "cmpssTripOstSource");
    }

    if (inst.enableTripZonePreset && inst.tripZoneInputXBAR && inst.gpioTripSource !== "NONE") {
        let expectedGpio = "";
        try {
            let [modName, pinName] = inst.gpioTripSource.split(".");
            let gpioMod = system.modules["/drivers/gpio"];
            if (gpioMod) {
                let gInst = gpioMod.$instances.find(x => x.$name === modName);
                if (gInst) {
                    let pin = gInst.associatedPins.find(x => x.$name === pinName);
                    if (pin && pin.assignedPort !== "Any" && pin.assignedPin.toLowerCase() !== "any") {
                        let portLetter = pin.assignedPort.slice(-1);
                        let devicePin  = "P" + portLetter + pin.assignedPin;
                        let match = Common.getGPIOs().find(x => x.name.endsWith("_" + devicePin));
                        if (match) { expectedGpio = match.name; }
                    }
                }
            }
        } catch(e) {}
        if (expectedGpio && inst.tripZoneInputXBAR.inputxbarGpio !== expectedGpio) {
            validation.logWarning(
                "GPIO trip source is " + inst.gpioTripSource + " but Trip Zone InputXBAR \"Input Source\" is " +
                inst.tripZoneInputXBAR.inputxbarGpio + ". Set \"Input Source\" to " + expectedGpio +
                " in the Trip Zone InputXBAR sub-module.",
                inst, "gpioTripSource");
        }
    }

    if (inst.enableTripZonePreset && inst.tripZonePwmXBAR) {
        let expectedTrip   = ostToXbarTrip[inst.gpioTripOstSource];
        let expectedInvert = (inst.gpioTripPolarity === "ACTIVE_HIGH");
        if (inst.tripZonePwmXBAR.tripInput !== expectedTrip) {
            validation.logWarning(
                "GPIO Trip OST Signal is " + inst.gpioTripOstSource + " but Trip Zone PWMXBAR still targets " +
                inst.tripZonePwmXBAR.tripInput + ". Set \"Trip Input\" to " + expectedTrip +
                " in the Trip Zone PWMXBAR sub-module.",
                inst, "gpioTripOstSource");
        }
        if (inst.tripZonePwmXBAR.invertMode !== expectedInvert) {
            validation.logWarning(
                "GPIO fault polarity is " + inst.gpioTripPolarity + " but Trip Zone PWMXBAR \"Invert XBAR Output\" is " +
                inst.tripZonePwmXBAR.invertMode + ". Set it to " + expectedInvert + " in the Trip Zone PWMXBAR sub-module.",
                inst, "gpioTripPolarity");
        }
    }

    if (inst.enableCmpssTripPreset && inst.cmpssTripPwmXBAR) {
        let expectedTrip   = ostToXbarTrip[inst.cmpssTripOstSource];
        let expectedInvert = (inst.cmpssTripPolarity === "ACTIVE_HIGH");
        if (inst.cmpssTripPwmXBAR.tripInput !== expectedTrip) {
            validation.logWarning(
                "CMPSS Trip OST Signal is " + inst.cmpssTripOstSource + " but CMPSS Trip PWMXBAR still targets " +
                inst.cmpssTripPwmXBAR.tripInput + ". Set \"Trip Input\" to " + expectedTrip +
                " in the CMPSS Trip PWMXBAR sub-module.",
                inst, "cmpssTripOstSource");
        }
        if (inst.cmpssTripPwmXBAR.invertMode !== expectedInvert) {
            validation.logWarning(
                "CMPSS fault polarity is " + inst.cmpssTripPolarity + " but CMPSS Trip PWMXBAR \"Invert XBAR Output\" is " +
                inst.cmpssTripPwmXBAR.invertMode + ". Set it to " + expectedInvert + " in the CMPSS Trip PWMXBAR sub-module.",
                inst, "cmpssTripPolarity");
        }
    }

    if (inst.targetFrequencyKHz > 0) {
        let targetFrequencyHz = inst.targetFrequencyKHz * 1e3;
        let period;
        if (inst.timeBase.counterMode == "DL_MCPWM_COUNTER_MODE_UP") {
            period = Math.round(inst.timeBase.tbClkFreq / targetFrequencyHz) - 1;
        }
        else if (inst.timeBase.counterMode == "DL_MCPWM_COUNTER_MODE_UP_DOWN") {
            period = Math.round(inst.timeBase.tbClkFreq / targetFrequencyHz / 2);
        }
        if (period !== undefined && period > 0xFFFF) {
            let isCenterAligned = (inst.timeBase.counterMode == "DL_MCPWM_COUNTER_MODE_UP_DOWN");
            let minFreqHz = isCenterAligned
                ? inst.timeBase.tbClkFreq / (0xFFFF * 2)   /* f = tbClk / (2 * TBPRD) */
                : inst.timeBase.tbClkFreq / (0xFFFF + 1);  /* f = tbClk / (TBPRD + 1) */
            let minFreqKHz = (minFreqHz / 1e3).toFixed(4);
            validation.logError(
                `Target frequency ${inst.targetFrequencyKHz} kHz requires TBPRD = ${period}, which exceeds the ` +
                `16-bit register maximum (65535). Increase the Clock Divider in the Time Base submodule, or ` +
                `use a target frequency above ${minFreqKHz} kHz.`,
                inst, "targetFrequencyKHz"
            );
        }
        if (period !== undefined && period <= 1) {
            let isCenterAligned = (inst.timeBase.counterMode == "DL_MCPWM_COUNTER_MODE_UP_DOWN");
            /* Max frequency at minimum TBPRD=1: UP → tbClk/(1+1), UP_DOWN → tbClk/(2*1) */
            let maxFreqHz  = isCenterAligned
                ? inst.timeBase.tbClkFreq / 2
                : inst.timeBase.tbClkFreq / 2;
            let maxFreqKHz = (maxFreqHz / 1e3).toFixed(4);
            validation.logError(
                `Target frequency ${inst.targetFrequencyKHz} kHz saturates the Time Base Period register at ` +
                `its minimum value (TBPRD = 1), which limits the maximum achievable frequency to ` +
                `${maxFreqKHz} kHz. Decrease the Clock Divider in the Time Base submodule, or use a ` +
                `target frequency below ${maxFreqKHz} kHz.`,
                inst, "targetFrequencyKHz"
            );
        }
        if (period !== undefined && period >= 2) {
            let isCenterAligned = (inst.timeBase.counterMode == "DL_MCPWM_COUNTER_MODE_UP_DOWN");
            let actualFreqHz = isCenterAligned
                ? inst.timeBase.tbClkFreq / (period * 2)
                : inst.timeBase.tbClkFreq / (period + 1);
            let errorPct = Math.abs(actualFreqHz - targetFrequencyHz) / targetFrequencyHz * 100;
            if (errorPct > 1.0) {
                let actualKHz = (actualFreqHz / 1e3).toFixed(3);
                validation.logWarning(
                    `Target frequency ${inst.targetFrequencyKHz} kHz cannot be exactly achieved with an integer ` +
                    `Time Base Period. TBPRD = ${period} produces ${actualKHz} kHz ` +
                    `(${errorPct.toFixed(1)}% error). Adjust the Clock Divider or target frequency to reduce this error.`,
                    inst, "targetFrequencyKHz"
                );
            }
        }
    }
}

function moduleInstances(inst){
    let components = [
        {
            moduleName  : "drivers/mcpwm/v0/mcpwm_timeBase.js",
            name        : "timeBase",
            displayName : "MCPWM Time Base",
            group       : "GROUP_MODULES",
            collapsed   : true,
            requiredArgs: isPresetActive(inst.quickPreset) ? {
                counterMode: inst.quickPreset.startsWith("CENTER")
                    ? "DL_MCPWM_COUNTER_MODE_UP_DOWN"
                    : "DL_MCPWM_COUNTER_MODE_UP",
            } : {},
        },
        {
            moduleName  : "drivers/mcpwm/v0/mcpwm_counterCompare.js",
            name        : "counterCompare",
            displayName : "MCPWM Counter Compare",
            group       : "GROUP_MODULES",
            collapsed   : true,
            requiredArgs: Object.fromEntries(
                aqNames
                    .filter(x => !inst["enable" + x])
                    .map(x => ["PWM" + x[3] + "_CMP" + x[4], 0])
            ),
        },
        {
            moduleName  : "drivers/mcpwm/v0/mcpwm_actionQualifier.js",
            name        : "actionQualifier",
            displayName : "MCPWM Action Qualifier",
            group       : "GROUP_MODULES",
            collapsed   : true,
            requiredArgs: {
                aqList  : aqNames.filter(x => inst["enable" + x]),
                aqPreset: isPresetActive(inst.quickPreset) ? inst.quickPreset : "NONE",
            }
        },
    ]

    if(inst.enableDeadBand){
        components.push(
            {
                moduleName  : "drivers/mcpwm/v0/mcpwm_deadBand.js",
                name        : "deadBand",
                displayName : "MCPWM Dead-Band",
                group       : "GROUP_MODULES",
                collapsed   : true,
                requiredArgs: getDbPresetArgs(getPresetDbMode(inst.quickPreset)),
            }
        )
    }

    if(inst.enableTripZone){
        let tzArgs = {};
        if (inst.enableTripZonePreset || inst.enableCmpssTripPreset) {
            let sources = [];
            if (inst.enableTripZonePreset)  sources.push(inst.gpioTripOstSource);
            if (inst.enableCmpssTripPreset) sources.push(inst.cmpssTripOstSource);
            if (sources.length > 0) { tzArgs.oneShotSource = sources; }
        }
        components.push(
            {
                moduleName  : "drivers/mcpwm/v0/mcpwm_tripZone.js",
                name        : "tripZone",
                displayName : "MCPWM Trip Zone",
                group       : "GROUP_MODULES",
                collapsed   : true,
                args        : tzArgs,
            }
        )
    }

    if(inst.enableEventTrigger){
        let etArgs = {};
        if (inst.enableTripZonePreset || inst.enableCmpssTripPreset) {
            etArgs.intSources = ["DL_MCPWM_INT_TZ_OST"];
        }
        components.push(
            {
                moduleName  : "drivers/mcpwm/v0/mcpwm_eventTrigger.js",
                name        : "eventTrigger",
                displayName : "MCPWM Event Trigger Configuration",
                group       : "GROUP_MODULES",
                collapsed   : true,
                args        : etArgs,
            }
        )
    }


    components.push(
        {
            moduleName  : "drivers/mcpwm/v0/mcpwm_loadMode.js",
            name        : "loadMode",
            displayName : "MCPWM Register Load Mode Configuration",
            group       : "GROUP_MODULES",
            collapsed   : true,
        }
    )

    if (inst.enableTripZonePreset) {
        let inputxbarInitArgs = {};
        if (inst.gpioTripSource !== "NONE") {
            try {
                let [modName, pinName] = inst.gpioTripSource.split(".");
                let gpioMod = system.modules["/drivers/gpio"];
                if (gpioMod) {
                    let gInst = gpioMod.$instances.find(x => x.$name === modName);
                    if (gInst) {
                        let pin = gInst.associatedPins.find(x => x.$name === pinName);
                        if (pin && pin.assignedPort !== "Any" && pin.assignedPin.toLowerCase() !== "any") {
                            let portLetter = pin.assignedPort.slice(-1);
                            let devicePin  = "P" + portLetter + pin.assignedPin;
                            let match = Common.getGPIOs().find(x => x.name.endsWith("_" + devicePin));
                            if (match) { inputxbarInitArgs.inputxbarGpio = match.name; }
                        }
                    }
                }
            } catch(e) {}
        }
        components.push(
            {
                moduleName  : "/drivers/inputxbar",
                name        : "tripZoneInputXBAR",
                displayName : "Trip Zone Input XBAR",
                collapsed   : false,
                requiredArgs: { $name: inst.$name + "_TRIP_INPUTXBAR" },
                args        : inputxbarInitArgs,
            }
        )
        let gpioTrip = ostToXbarTrip[inst.gpioTripOstSource];
        components.push(
            {
                moduleName  : "/drivers/pwmxbar",
                name        : "tripZonePwmXBAR",
                displayName : "Trip Zone PWM XBAR",
                collapsed   : true,
                requiredArgs: { $name: inst.$name + "_TRIP_PWMXBAR" },
                args        : {
                    tripInput    : gpioTrip,
                    sourceSignals: ["DL_XBAR_PWM_INPUTXBAR1"],
                    invertMode   : (inst.gpioTripPolarity === "ACTIVE_HIGH"),
                },
            }
        )
    }

    if (inst.enableCmpssTripPreset) {
        let cmpssTrip    = ostToXbarTrip[inst.cmpssTripOstSource];
        let cmpssSrc     = inst.cmpssTripSource !== "NONE"
            ? ["DL_XBAR_PWM_" + inst.cmpssTripSource]
            : ["DL_XBAR_PWM_CMPSS0_CTRIPH"];
        components.push(
            {
                moduleName  : "/drivers/pwmxbar",
                name        : "cmpssTripPwmXBAR",
                displayName : "CMPSS Trip PWM XBAR",
                collapsed   : true,
                requiredArgs: { $name: inst.$name + "_CMPSS_TRIP_PWMXBAR" },
                args        : {
                    tripInput    : cmpssTrip,
                    sourceSignals: cmpssSrc,
                    invertMode   : (inst.cmpssTripPolarity === "ACTIVE_HIGH"),
                },
            }
        )
    }

    if(inst.registerInterrupt) {
        components.push(
            {
                moduleName  : "/drivers/interrupt",
                name        : "INT",
                displayName : "PWM Interrupt",
                collapsed   : false,
                requiredArgs : {
                    $name                   : inst.$name + "_INT",
                    pinmuxPeripheral        : true,
                    pinmuxPeripheralIntName : "#_INT"
                }
            }
        )
    }
    return components
}

function pinmuxRequirements(inst) {

    let resources = []

    for(let pin of inst.pinList) {
        resources.push({
            name            : pin,
            displayName     : pin + " Pin",
            interfaceNames  : [pin],
        });
    }

    let mcpwm = {
        name          : "peripheral",
        displayName   : "MCPWM Peripheral",
        interfaceName : "MCPWM",
        filter        : memoizedMCPWMFilter(inst.mcpwmBase),
        resources     : resources,
    };
    return [mcpwm];
}

function MCPWM_AQ_Label(aq) {
    if (!aq) return ""

    let aqConfigs   = []

    aqConfigs = Object.keys(aq).filter(x=> x.startsWith("actionAt"))
    aqConfigs = aqConfigs.map(x => x + ":" + aq[x])
    aqConfigs = aqConfigs.map(x => x.replace("actionAt","").replace("DL_MCPWM_AQ_OUTPUT_",""))
    aqConfigs = aqConfigs.filter(x=> !x.includes("NO_CHANGE"))

    return aqConfigs.join("\\n")
}

function MCPWM_AQ_DB_Connections(pwmName, aq, db, pin, dbOut, dataBase) {
    let channel     = pin[0]
    let dbIn        = ""
    let APath       = "PWM" + channel + "A"
    let BPath       = "PWM" + channel + "B"
    let APathLabels = []
    let BPathLabels = []
    let labels      = []

    if(db.enableRED) {
        APath = db.inputRED.endsWith("PWMA") ? "PWM" + channel + "A":
                db.inputRED.endsWith("PWMB") ? "PWM" + channel + "B": ""

        APathLabels.push("RED")
        if(db.polarityRED.endsWith("LOW"))
            APathLabels.push("Inverted")
    }
    if(db.enableFED) {
        BPath = db.inputFED.endsWith("PWMA") ? "PWM" + channel + "A":
                db.inputFED.endsWith("PWMB") ? "PWM" + channel + "B": ""
        if(db.inputFED.endsWith("RED")){
            BPath = APath
            BPathLabels.push("RED")
        }
        BPathLabels.push("FED")
        if(db.polarityFED.endsWith("LOW"))
            BPathLabels.push("Inverted")
    }

    if(pin.endsWith("A")){
        dbIn   = db.outputSwapOutA ? BPath : APath
        labels = db.outputSwapOutA ? BPathLabels : APathLabels
    }
    else if(pin.endsWith("B")){
        dbIn   = db.outputSwapOutB ? APath : BPath
        labels = db.outputSwapOutB ? APathLabels : BPathLabels
    }

    let aqConfig = MCPWM_AQ_Label(aq[dbIn])
    dbIn = pwmName + "_AQ_" + dbIn.replace("PWM","")
    dataBase.addSignal(dbIn,  aqConfig)
    dataBase.addConnection(dbIn, dbOut,  labels.join(","))
}
function updateDotDataBase(mod, dataBase)
{
    for(let pwm of mod.$instances) {
        let pwmName   = pwm.peripheral.$solution.peripheralName

        dataBase.addPeripheralName(pwmName, pwm.$name, "TB Freq=" + pwm.timeBase.tbClkFreq_display + ", PWM Freq=" + pwm.timeBase.pwmFreq)
        for(let pin of pwm.pinList) {
            let gpioName = pwm.peripheral[pin].$solution.devicePinName
            let pinName  = pwmName + "_" + pin
            let dbOut    = pwmName + "_DB_" + pin

            dataBase.addGPIO(gpioName)
            dataBase.addSignal(pinName)
            dataBase.addSignal(dbOut)
            dataBase.addConnection(dbOut, pinName, pwm.enableTripZone ? "TripLogic" : "")
            dataBase.addConnection(pinName, gpioName)

            if(pwm.enableDeadBand) {
                MCPWM_AQ_DB_Connections(pwmName, pwm.actionQualifier, pwm.deadBand, pin, dbOut, dataBase)
            }
            else {
                let dbIn     = pwmName + "_AQ_" + pin
                let aqConfig = MCPWM_AQ_Label(pwm.actionQualifier["PWM"+pin])

                dataBase.addSignal(dbIn, aqConfig)
                dataBase.addConnection(dbIn, dbOut)
            }
        }
        if(pwm.enableTripZone){
            let tripLogic   = pwmName + "_TripZone"
            let tripSources = pwm.tripZone.oneShotSource.map(x=> x.replace("DL_MCPWM_TZ_SIGNAL_OST","TZ"))
            tripSources     = tripSources.concat(pwm.tripZone.CBCSource.map(x=> x.replace("DL_MCPWM_TZ_SIGNAL_CBC","TZ")))
            tripSources     = [...new Set(tripSources)]

            dataBase.addSignal(tripLogic)
            dataBase.addConnection("{" + tripSources.join(" ") + "}", tripLogic)
        }
        if(pwm.enableEventTrigger){
            let timeBase = pwmName + "_TBCTR"

            let events   = Object.keys(pwm.eventTrigger).filter(x=> x.endsWith("_eventSource")) // events includes SOC and ET
            events       = events.filter(x=> !pwm.eventTrigger[x].includes("DISABLE"))

            for (let x of events) {
                let eventName   = pwmName + "_" + x.replace("_eventSource","")
                let eventSource = pwm.eventTrigger[x].replace("DL_MCPWM_SOC_","").replace("DL_MCPWM_EVT_","").replace("TBCTR_","TBCTR=")

                dataBase.addSignal(eventName, eventSource)
            }

            let intName    = pwmName + "_INT"
            let intSources = pwm.eventTrigger.intSources.map(x => x.replace("DL_MCPWM_INT_",""))
            let etSources  = intSources.filter(x => x.startsWith("ET"))

            if(intSources.length > 0) {
                dataBase.addInterrupt(intName, intSources.join("|"))

                for (let i of etSources) {
                    let eventName = pwmName + "_" + i.replace("ET_", "ET")
                    dataBase.addSignal(eventName)
                    dataBase.addConnection(eventName, intName)
                }
                if(intSources.includes("TZ_CBC") || intSources.includes("TZ_OST")) {
                    let tripLogic   = pwmName + "_TripZone"
                    dataBase.addSignal(tripLogic)
                    dataBase.addConnection(tripLogic, intName)
                }
            }

        }
    }
}

var mcpwmModule = {
    displayName: "MCPWM",
    description: "MCPWM",
    defaultInstanceName: "APP_MCPWM_",
    // longDescription: longDescription,
    maxInstances: mcpwmBases.length,

    config: config,
    validate:  onValidate,
    pinmuxRequirements: pinmuxRequirements,

    moduleInstances,
    modules: Common.autoForceModules(["config", "sysctl"]),

    templates: {
        configc : "/drivers/mcpwm/"+ soc.getDriverVer("mcpwm") + "/dl_mcpwm_config.c.xdt",
        configh : "/drivers/mcpwm/"+ soc.getDriverVer("mcpwm") + "/dl_mcpwm_config.h.xdt",
        Call: true,
        Reset: true,
        Power: true,
        Pinmux: true,
        Function: true
    },

    updateDotDataBase
};


exports = mcpwmModule;
