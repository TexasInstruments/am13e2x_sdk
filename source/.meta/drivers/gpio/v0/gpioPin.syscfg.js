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
 *  ======== gpioPin.syscfg.js ========
 */

let common = system.getScript("/common");

/* out of the IO structure, determines which are invalid */
function determineInvalidOptions(inst){
    let toDisable = {
        SD: false,
        SDL: false,
        SDW: false,
        HS: false,
    }

    if(inst.direction === "INPUT"){
        if(inst.wakeupLogic != "DISABLE"){
            // disable all but Standard with Wake and High-Drive
            toDisable.SD = true; // disable Standard
            toDisable.SDL = true; // disable Low-leakage Standard
            toDisable.HS = true; // disable High-Speed
        }
    } else {
        if(inst.driveStrength === "HIGH"){
            toDisable.SD = true; // disable Standard
            toDisable.SDL = true; // disable Low-leakage Standard
            toDisable.SDW = true; // disable Standard with Wake
        }
    }
    if(inst.ioStructure !== "Any"){
        // specified. All others are invalid
        _.each(toDisable, (s) => { if(s !== inst.ioStructure){ s = true; } });
        return toDisable;
    }
    return toDisable;
}

let config = [
    {
        name: "$name",
        defaultPrefix: "PIN_",
        hidden: false
    },
    {
        name: "direction",
        displayName: "Direction",
        default: "OUTPUT",
        options: [
            { name: "OUTPUT", displayName: "Output" },
            { name: "INPUT", displayName: "Input" }
        ],
        onChange: (inst, ui) => {
            let hideInput = !(inst.direction === "INPUT");
            // input specifics
            ui.fastWakeEn.hidden = hideInput;
            ui.inputFilter.hidden = hideInput;
            ui.wakeupLogic.hidden = hideInput;
            ui.interruptEn.hidden = hideInput;
            ui.polarity.hidden = hideInput;
            ui.eventInterruptEn.hidden = hideInput;
            // output specifics
            ui.driveStrength.hidden = !hideInput;
            ui.initialValue.hidden = !hideInput;
            ui.hiZ.hidden = !hideInput;
        }
    },
    {
        name: "initialValue",
        displayName: "Initial Value",
        description: "Initial Output Value for the pin, set or cleared before enabling.",
        longDescription: `Sets the initial state of a pin when configured as an output.
        The state also depends on other IOMUX configuration settings, such as Invert and High-Impedance
        `,
        hidden: false,
        default: "CLEARED",
        options: [
            {name: "CLEARED", displayName: "Cleared" },
            {name: "SET", displayName: "Set" },
        ]
    },
    {
        name: "ioStructure",
        displayName: "IO Structure",
        description: "The input/output structure of a given pin denoting the available configurables",
        longDescription: `
There are several input output structures on different pins on each device that have different functionality.
The table above shows the specific differences for each pin and which configurables are available
on each pin.\n

It is recommended to configure the IOMUX features on the device first, as this will allow for the maximum possible
structures to be used in the solution.\n
        `,
        default: "Any",
        options: (inst) => {
            let master_list = [
                {name: "Any"},
                {name: "SD", displayName: "Standard"},
                {name: "SDW", displayName: "Standard with Wake"},
                {name: "HS", displayName: "High-Speed"},
                {name: "HD", displayName: "High-Drive"},
            ]
            return master_list;
        },
        getDisabledOptions: (inst) => {
            let disabledOptions = [];
            let badOpts = determineInvalidOptions(inst);
            for(let opt in badOpts){
                if(badOpts[opt] === true){ // then it should be disabled
                    /* Check for special case for SDL type */
                    if(opt !== "SDL"){
                        disabledOptions.push({name: opt,
                            reason: "IOMux configuration does not allow for this type of IO structure"});
                    }

                }
            }
            return disabledOptions;
        }
    },
    {
        name: "INPUT_FEATURE_GROUP",
        displayName: "Digital IOMUX Features",
        config: [
            {
                name: "internalResistor", // Both INPUT/OUTPUT
                displayName: "Internal Resistor",
                description: "Optional Internal Resistor to add to GPIO",
                hidden: false,
                default: "NONE",
                options: [
                    {name: "NONE", displayName: "No Resistor"},
                    {name: "PULL_UP", displayName: "Pull-Up Resistor"},
                    {name: "PULL_DOWN", displayName: "Pull-Down Resistor"}
                ]
            },
            {
                name: "invert",
                displayName: "Invert",
                description: "Option to invert the Input/Output",
                hidden: false,
                default: "DISABLE",
                options: [
                    {name: "ENABLE", displayName: "Enabled"},
                    {name: "DISABLE", displayName: "Disabled"}
                ]
            },
            {
                name: "driveStrength", // OUTPUT only
                displayName: "Drive Strength Control",
                description: "Set drive strength on high-drive and high-speed capable pins",
                hidden: false,
                default: "LOW",
                options: [
                    {name: "LOW", displayName: "Low"},
                    {name: "HIGH", displayName: "High"}
                ]
            },
            {
                name: "hiZ", // OUTPUT only
                displayName: "High-Impedance",
                longDescription: `
In general, when analog functionality is used on a pin which also has digital functions, the IOMUX configuration
for that pin should be left in its default, High-Z state so as to not interfere with the correct operation of the analog
function. However, it is possible to have the IOMUX active on a pin when an analog peripheral is also interacting
with the pin, provided that the application software ensures that there is not a conflict between the functions. For
example, it is possible to have the pullup or pulldown resistor on an IO enabled at the same time that the ADC is
running a conversion on the same IO. However, an invalid configuration would be enabling the output driver on
an IO at the same time that an analog peripheral is driving the IO (for example, a DAC or OPA output) as this
creates an IO conflict
                `,
                hidden: false,
                default: "DISABLE",
                options: [
                    {name: "ENABLE", displayName: "Enabled"},
                    {name: "DISABLE", displayName: "Disabled"}
                ]
            },
            {
                name: "inputFilter", // INPUT only
                displayName: "Input Filter",
                description: "Optional Input filter to smooth inputs",
                longDescription: `
This feature allows users to easily implement input filtering in hardware for cases where fast switching on the
input pin is needed to be filtered out. The GPIO module supports 4 levels of user-specified input filtering:
* Sampled input without filtering (no minimum pulse width requirement)
* Input filter sampling window equal to 1 ULPCLK period
* Input filter sampling window equal to 3 ULPCLK periods
* Input filter sampling window equal to 8 ULPCLK periods`,
                hidden: true,
                default: "DISABLE",
                options: [
                    {name: "DISABLE", displayName: "Disabled"},
                    {name: "1_CYCLE", displayName: "One ULPCLK Cycle"},
                    {name: "3_CYCLES", displayName: "Three ULPCLK Cycles"},
                    {name: "8_CYCLES", displayName: "Eight ULPCLK Cycles"}
                ],
            },
            {
                name: "fastWakeEn", // INPUT only
                displayName: "Enable Fast-Wake",
                description: "Enable detection of interrupt events without a high-speed clock",
                longDescription: `
The FastWake feature in the MSPM0 GPIO peripheral allows the GPIO module to stay in a low power state and
detect interrupt events on the device pins without requiring a high-speed clock. This allows the device to support
fast wakeup from low-power modes, such as STOP and STANDBY, on any GPIO pin.\n

NOTE: Fast-Wake can be utilized on any GPIO, but only works down to STANDBY mode. For wakeup in SHUTDOWN mode, a GPIO with Wakeup functionality must be chosen.
                `,
                hidden: true,
                default: false,
                readOnly: false,
            },
            {
                name: "wakeupLogic", // INPUT only
                displayName: "Wakeup Logic",
                longDescription: `
Wakeup Logic allowing a wakeup of the device when either:
* Pin changes to 0
* Pin changes to 1

Only available on Standard-Drive with wake and High-Drive IO structures`,
                hidden: true,
                default: "DISABLE",
                options: [
                    {name: "DISABLE", displayName: "Disabled"},
                    {name: "ON_0", displayName: "Wake when 0"},
                    {name: "ON_1", displayName: "Wake when 1"}
                ]
            }

        ]
    },
    {
        name: "assignedPort",
        displayName: "Assigned Port",
        default: "Any",
        options: [
            {name: "Any"},
            {name: "PORTA"},
            {name: "PORTB"},
            {name: "PORTC"},
            {name: "PORTD"},
        ]
    },
    {
        name: "assignedPortSegment",
        displayName: "Assigned Port Segment",
        description: "Determine Upper or Lower Port Segment",
        longDescription: `
Explicitly allows for upper or lower port utilization on the device. Some functions in
GPIO are grouped at the segment level. Pins can be chosen to all be in a specific segment to
reduce code size
\nAdditionally, Events are set up at the port segment level. Therefore, if more complicated
Event Configurations are needed, it may be necessary to separate event functionality into multiple
port Segments.
        `,
        default: "Any",
        options: [
            {name: "Any"},
            {name: "Lower"},
            {name: "Upper"},
        ]
    },
    {
        name: "assignedPin",
        displayName: "Assigned Pin",
        description: "User assigned pin index on the Port",
        longDescription: `
Optionally Specify the specific Pin Index on the Port. Possible Values are Any and 0-31.
Selecting the Upper or Lower Segment limits the possible values further.
        `,
        default: "Any"
    },
    {
       name: "Interrupts Group",
       displayName: "Interrupts/Events",
       config: [
            {
                name: "interruptEn",
                displayName: "Enable CPU Interrupts",
                description: "Enables CPU Interrupt based on Polarity",
                longDescription: ``,
                hidden: true,
                default: false,
            },
            {
                name: "polarity",
                displayName: "Trigger Polarity",
                description: "Manner in which an input will cause a triggering event",
                longDescription: `
                When configured as an input, each GPIO pin can be configured independently
                to generate a specific trigger condition (for both interrupt and event)
                `,
                hidden: true,
                default: "DISABLE",
                options: [
                    {name: "DISABLE", displayName: "Disabled" },
                    {name: "RISE", displayName: "Trigger on Rising Edge"},
                    {name: "FALL", displayName: "Trigger on Falling Edge"},
                    {name: "RISE_FALL", displayName: "Trigger on Both Edges"}
                ],

            },
            {
                name: "eventInterruptEn",
                displayName: "Enable Event Interrupts",
                description: "Pins 0-15 are routed GEN_EVENT0. Pins 16-31 are routed to GEN_EVENT1. Both events are routed as DMA triggers ",
                longDescription: ``,
                hidden: true,
                default: false,
            },
       ]

   }
];

const memoizedGPIOFilter = _.memoize(curryGPIOFilter, (validPinSet) => JSON.stringify(validPinSet));

function curryGPIOFilter(validPinSet) {
	return (devicePin, peripheralPin) => GPIOFilter(devicePin, validPinSet);
}

function GPIOFilter(devicePin, validPinSet) {
    return validPinSet.includes(devicePin.name);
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
    let validPinSet = [];
    let invalid = determineInvalidOptions(inst);
    for(let pinIdx in system.deviceData.gpio.pinInfo){
        let pin = system.deviceData.gpio.pinInfo[pinIdx];
        let eligible = true;

        if(inst.assignedPort !== "Any"){
            let port = "P" + inst.assignedPort.slice(-1);
            eligible &= (pin.peripheralPin.name.includes(port));
            if(!eligible){ continue; }
        }
        if(inst.assignedPortSegment !== "Any" || inst.assignedPin.toLowerCase() !== "any"){
            let num = undefined;
            if(pin.peripheralPin.peripheralName.split("/").length>1){
                let nums = (pin.peripheralPin.peripheralName.split("/")).map(a => a.match(/\d+$/)[0]);
                let numIndex = nums.indexOf(inst.assignedPin);
                if(numIndex>=0){num = parseInt(nums[numIndex])};
            }
            else{
                num = parseInt(pin.peripheralPin.name.match(/\d+$/)[0]);
            }
            if(inst.assignedPin.toLowerCase() !== "any") {
                eligible &= (num === parseInt(inst.assignedPin));
            } else {
                if(inst.assignedPortSegment === "Upper"){
                    eligible &= (num >= 16);
                } else {
                    eligible &= (num < 16);
                }
                if(!eligible){ continue; }
            }
        }
        let struct = pin.devicePin.pupdStateDuringHHV;
        if(inst.ioStructure == "SD"){
            // possible GPIO pin must match specific structure
            // also handling special case of SDL io type
            eligible &= (struct === inst.ioStructure || struct === "SDL" || struct === "USB");
        }
        else if(inst.ioStructure !== "Any"){
            // possible GPIO pin must match specific structure
            eligible &= (struct === inst.ioStructure);
        }
        else if(_.some(invalid, (s) => {return s === true;})) {
            // possible GPIO pin must not be invalid
            // if invalid is true, then pin should be ineligible
            eligible &= (invalid[struct] !== true);
        }
        if(eligible){
            validPinSet.push(pinIdx);
        }
    }

    // one pin per module
    let gpio_pin = {
        name: "pin",
        displayName: "GPIO Pin",
        interfaceName: "GPIO",
        filter: memoizedGPIOFilter(validPinSet)
    };
    return ([gpio_pin]);
}

// Add GPIO only if GEN_EVENT or interrupts are enabled
function updateDotDataBase(mod, dataBase) {
    for(let inst of mod.$instances) {
        let gpioName = inst.pin.$solution.devicePinName
        let gpioPort = common.getGPIOPort(gpioName[1])

        if(inst.direction == "INPUT" && (inst.interruptEn || inst.eventInterruptEn)) {
            dataBase.addGPIO(gpioName)

            if(inst.interruptEn) {
                let intName = gpioPort + "_INT"
                dataBase.addInterrupt(intName)
                dataBase.addConnection(gpioName, intName)
            }

            if(inst.eventInterruptEn) {
                let intName = gpioPort + ((common.getGPIONumber(gpioName) < 16) ? "_GEN_EVENT0" : "_GEN_EVENT1")
                dataBase.addSignal(intName)
                dataBase.addConnection(gpioName, intName)
            }
        }
    }
}
exports = {
    config: config,
    pinmuxRequirements: pinmuxRequirements,
    // TBD: Add validate, validatePinmux,
    displayName: "GPIO Pin",
    updateDotDataBase
};
