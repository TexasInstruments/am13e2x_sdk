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
 *  ======== gpio.syscfg.js ========
 */

"use strict";

let common = system.getScript("/common");
let soc = system.getScript(`/soc/${common.getSocName()}/drivers`);
let gpioConfigOptions = system.getScript("/driverlib/device_driverlib_peripherals/"+common.getSocName()+"/dl_gpio.js");

/* generic configuration parameters for GPIO instances */
let config = [
    {
        name: "$name",
        defaultPrefix: "GPIO_GRP_",
        hidden: false
    },
    {
        name: "port",
        displayName: "Port",
        description: "Optional Port that all GPIO pins must be from",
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
        name: "portSegment",
        displayName: "Port Segment",
        description: "Optionally select whether all pins are in the upper or lower section of the port",
        default: "Any",
        options: [
            {name: "Any"},
            {name: "Lower"},
            {name: "Upper"},
        ]
    },
    {
        name: "groupPins",
        displayName: "GPIO Pins",
        longDescription:
`Configuration for the specified group of pins
`,
        collapsed: false,
        config: [

        ]
    }, /****** End of BASIC CONFIGURATION *******/
];

let globalConfig = [
    {
        name: "GROUP_PORT_INTERRUPTS",
        displayName: "PORT Interrupt Registration",
        longDescription: "This section allows to register GPIO Port interrupts",
        collapsed: false,
        config:[
            {
                name        : "registerPort0Interrupt",
                displayName : "Register PortA Interrupt In The Core",
                default     : false
            },
            {
                name        : "registerPort1Interrupt",
                displayName : "Register PortB Interrupt In The Core",
                default     : false
            },
            {
                name        : "registerPort2Interrupt",
                displayName : "Register PortC Interrupt In The Core",
                default     : false
            },
            {
                name        : "registerPort3Interrupt",
                displayName : "Register PortD Interrupt In The Core",
                default     : false
            },
        ]
    }
];

/*
 *  ======== validate ========
 *  Validate this inst's configuration
 *
 *  @param inst - GPIO instance to be validated
 *  @param vo   - object to hold detected validation issues
 */
function validate(inst, validation)
{

}


/*
 *  ======== _getPinResources ========
 */
/* istanbul ignore next */
function _getPinResources(inst)
{
    return;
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
   return true;
}

/*
 *  ======== moduleInstances ========
 *  Add individual GPIO groups
 */
function moduleInstances(inst) {
    let modInstances = new Array();
    let firstCollapse = false;

    let longDescription = ``;
    let modInst = {
        name: "associatedPins",
        displayName: "Group Pins",
        useArray: true,
        defaultInstanceCount: 1,
        minInstanceCount: 1,
        longDescription: longDescription,
        collapsed: firstCollapse,
        moduleName: "drivers/gpio/"+soc.getDriverVer("gpio")+"/gpioPin",
        hidden: false,
        args: { },
        requiredArgs: { }
    };
    if(inst.port !== "Any"){
        modInst.requiredArgs.assignedPort = inst.port;
    } else {
        modInst.args.assignedPort = inst.port;
    }
    if(inst.portSegment !== "Any"){
        modInst.requiredArgs.assignedPortSegment = inst.portSegment;
    } else {
        modInst.args.assignedPortSegment = inst.portSegment;
    }
    modInstances.push(modInst);
    firstCollapse = true;

    return (modInstances);
}

/*
 *  ======== globalModuleInstances ========
 *  Add GPIO Port Interrupts
 */
function globalModuleInstances(inst) {
    let modInstances = new Array();

    if(inst.registerPort0Interrupt) {
        modInstances.push(
            {
                moduleName  : "drivers/interrupt",
                name        : "gpioPort0Int",
                displayName : "GPIO Port A Interrupt",
                collapsed   : false,
                group       : "GROUP_PORT_INTERRUPTS",
                requiredArgs : {
                    $name     : "GPIO_PORT0_INT",
                    intSource : "GPIO0_INT"
                },
            }
        )
    }

    if(inst.registerPort1Interrupt) {
        modInstances.push(
            {
                moduleName  : "drivers/interrupt",
                name        : "gpioPort1Int",
                displayName : "GPIO Port B Interrupt",
                collapsed   : false,
                group       : "GROUP_PORT_INTERRUPTS",
                requiredArgs : {
                    $name     : "GPIO_PORT1_INT",
                    intSource : "GPIO1_INT"
                },
            }
        )
    }

    if(inst.registerPort2Interrupt) {
        modInstances.push(
            {
                moduleName  : "drivers/interrupt",
                name        : "gpioPort2Int",
                displayName : "GPIO Port C Interrupt",
                collapsed   : false,
                group       : "GROUP_PORT_INTERRUPTS",
                requiredArgs : {
                    $name     : "GPIO_PORT2_INT",
                    intSource : "GPIO2_INT"
                },
            }
        )
    }

    if(inst.registerPort3Interrupt) {
        modInstances.push(
            {
                moduleName  : "drivers/interrupt",
                name        : "gpioPort3Int",
                displayName : "GPIO Port D Interrupt",
                collapsed   : false,
                group       : "GROUP_PORT_INTERRUPTS",
                requiredArgs : {
                    $name     : "GPIO_PORT3_INT",
                    intSource : "GPIO3_INT"
                },
            }
        )
    }

    return (modInstances);
}

/*
 *  ======== base ========
 *  Define GPIO properties and methods
 */
let gpio_module = {
    /* generic sysconfig module interface */
    displayName:         "GPIO",
    description:         "GPIO Module",
    //TBD: Add long description with image
    config:              config,
    //TBD: Add event as autoforce module
    modules:             common.autoForceModules(["sysctl","config"]),
    moduleStatic : {
        config : globalConfig,
        moduleInstances: globalModuleInstances,
    },
    validate:            validate,
    _getPinResources: _getPinResources,
    filterHardware: filterHardware,

    /* override device-specific templates */
    templates: {
        configc: "/drivers/gpio/"+soc.getDriverVer("gpio")+"/dl_gpio_config.c.xdt",
        configh: "/drivers/gpio/"+soc.getDriverVer("gpio")+"/dl_gpio_config.h.xdt",
        Call: false,
        Reset: false,
        Power: false,
        Pinmux: true,
        Function: false,

    },

    moduleInstances: moduleInstances,
    uiAdd : "staticAndInstance"
};

exports = gpio_module;
