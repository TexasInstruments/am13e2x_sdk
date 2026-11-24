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
 *  ======== ESCSS.js ========
 */

"use strict";

let common = system.getScript("/common");
let soc = system.getScript(`/soc/${common.getSocName()}/drivers`);

let escssPins = system.getScript("/drivers/escss/v0/escss_pins.js");
let dlSysctl = system.getScript(`/driverlib/device_driverlib_peripherals/${common.getSocName()}/dl_sysctl.js`);

const ESC_SIGNALS = escssPins.ESC_SIGNALS;
const isSignalEnabled = escssPins.isSignalEnabled;

/*
 *  ======== buildPortConfig ========
 *  One gate per MII port. The data lines and clocks are enabled together
 *  because an MII port transfers a full nibble against a shared clock -
 *  selecting individual lines would not describe usable hardware.
 */
function buildPortConfig(port) {
    return {
        name: "GROUP_PORT" + port,
        displayName: `Port ${port} MII Signals (*)`,
        collapsed: true,
        config: [
            {
                name: "enablePort" + port,
                displayName: `Enable Port ${port} MII Signals`,
                description: `Route the port ${port} MII signals to device pins`,
                default: false,
            },
        ],
    };
}

/*
 *  ======== updatePortGating ========
 *  Apply the Port Selection master control. When a port is deselected, force
 *  off and hide everything that belongs to that MII port - its MII enable
 *  checkbox and its link/activity LED checkbox. PHY link status is configured
 *  independently of port selection and is not touched here.
 *
 *  Note: ui[] only exposes leaf config fields, not group containers, so the
 *  fields are hidden individually.
 *
 *  Idempotent - safe to call from either checkbox's onChange.
 */
function updatePortGating(inst, ui) {
    for (let port = 0; port < 2; port++) {
        let selected = inst["selectPort" + port];
        let miiField = "enablePort" + port;
        let ledField = "enableLedLink" + port + "Active";

        if (selected === true) {
            ui[miiField].hidden = false;
            ui[ledField].hidden = false;
        } else {
            inst[miiField] = false;
            ui[miiField].hidden = true;
            inst[ledField] = false;
            ui[ledField].hidden = true;
        }
    }
}

let escssConfig = [
    common.addNameConfig("/drivers/escss", "ESCSS_"),
    {
        name: "GROUP_PORT_SELECT",
        displayName: "Port Selection (*)",
        collapsed: false,
        config: [
            {
                name: "selectPort0",
                displayName: "Select Port 0",
                description: "Use EtherCAT port 0; when off, its MII signals and LED are hidden and freed",
                default: false,
                onChange: (inst, ui) => updatePortGating(inst, ui),
            },
            {
                name: "selectPort1",
                displayName: "Select Port 1",
                description: "Use EtherCAT port 1; when off, its MII signals and LED are hidden and freed",
                default: false,
                onChange: (inst, ui) => updatePortGating(inst, ui),
            },
        ],
    },
    {
        name: "GROUP_PHY",
        displayName: "PHY Configuration",
        collapsed: false,
        config: [
            {
                name: "enablePhyResetn",
                displayName: "Enable PHY Reset Output",
                description: "Route the EtherCAT PHY reset signal (ESC_PHY_RESETn) to a device pin",
                default: false,
            },
            {
                name: "enablePhyClk",
                displayName: "Enable PHY Clock Output",
                description: "Route the EtherCAT PHY clock signal (ESC_PHY_CLK) to a device pin",
                default: false,
            },
        ],
    },
    {
        name: "GROUP_PDI",
        displayName: "PDI Interrupt",
        collapsed: true,
        config: [
            {
                name: "enablePdiUcIrq",
                displayName: "Enable PDI UC IRQ",
                description: "Route the PDI-to-microcontroller interrupt signal (ESC_PDI_UC_IRQ) to a device pin",
                default: false,
            },
        ],
    },
    {
        name: "GROUP_PHY_STATUS",
        displayName: "PHY Link Status (*)",
        collapsed: true,
        config: [
            {
                name: "enablePhy0LinkStatus",
                displayName: "Enable PHY0 Link Status",
                description: "Route the PHY0 link-status signal (ESC_PHY0_LINKSTATUS) to a device pin",
                default: false,
            },
            {
                name: "enablePhy1LinkStatus",
                displayName: "Enable PHY1 Link Status",
                description: "Route the PHY1 link-status signal (ESC_PHY1_LINKSTATUS) to a device pin",
                default: false,
            },
        ],
    },
    {
        name: "GROUP_LED",
        displayName: "Status LEDs",
        collapsed: true,
        config: [
            {
                name: "enableLedLink0Active",
                displayName: "Enable LED Link0 Active",
                description: "Route the port 0 link/activity LED signal (ESC_LED_LINK0_ACTIVE) to a device pin",
                default: false,
            },
            {
                name: "enableLedLink1Active",
                displayName: "Enable LED Link1 Active",
                description: "Route the port 1 link/activity LED signal (ESC_LED_LINK1_ACTIVE) to a device pin",
                default: false,
            },
            {
                name: "enableLedRun",
                displayName: "Enable LED Run",
                description: "Route the RUN status LED signal (ESC_LED_RUN) to a device pin",
                default: false,
            },
            {
                name: "enableLedErr",
                displayName: "Enable LED Error",
                description: "Route the ERROR status LED signal (ESC_LED_ERR) to a device pin",
                default: false,
            },
        ],
    },
    {
        name: "GROUP_SYNC_LATCH",
        displayName: "SYNC / LATCH Signals",
        collapsed: true,
        config: [
            {
                name: "enableSync0",
                displayName: "Enable SYNC0",
                description: "Route the SYNC0 signal (ESC_SYNC0) to a device pin",
                default: false,
            },
            {
                name: "enableSync1",
                displayName: "Enable SYNC1",
                description: "Route the SYNC1 signal (ESC_SYNC1) to a device pin",
                default: false,
            },
            {
                name: "enableLatch0",
                displayName: "Enable LATCH0",
                description: "Route the LATCH0 signal (ESC_LATCH0) to a device pin",
                default: false,
            },
            {
                name: "enableLatch1",
                displayName: "Enable LATCH1",
                description: "Route the LATCH1 signal (ESC_LATCH1) to a device pin",
                default: false,
            },
        ],
    },
    {
        name: "GROUP_GPIO",
        displayName: "General-Purpose I/O Signals",
        collapsed: true,
        config: [
            {
                name: "enableGpi0",
                displayName: "Enable GPI0",
                description: "Route the general-purpose input 0 signal (ESC_GPI0) to a device pin",
                default: false,
            },
            {
                name: "enableGpi1",
                displayName: "Enable GPI1",
                description: "Route the general-purpose input 1 signal (ESC_GPI1) to a device pin",
                default: false,
            },
            {
                name: "enableGpi2",
                displayName: "Enable GPI2",
                description: "Route the general-purpose input 2 signal (ESC_GPI2) to a device pin",
                default: false,
            },
            {
                name: "enableGpi3",
                displayName: "Enable GPI3",
                description: "Route the general-purpose input 3 signal (ESC_GPI3) to a device pin",
                default: false,
            },
            {
                name: "enableGpo0",
                displayName: "Enable GPO0",
                description: "Route the general-purpose output 0 signal (ESC_GPO0) to a device pin",
                default: false,
            },
            {
                name: "enableGpo1",
                displayName: "Enable GPO1",
                description: "Route the general-purpose output 1 signal (ESC_GPO1) to a device pin",
                default: false,
            },
            {
                name: "enableGpo2",
                displayName: "Enable GPO2",
                description: "Route the general-purpose output 2 signal (ESC_GPO2) to a device pin",
                default: false,
            },
            {
                name: "enableGpo3",
                displayName: "Enable GPO3",
                description: "Route the general-purpose output 3 signal (ESC_GPO3) to a device pin",
                default: false,
            },
        ],
    },
    {
        name: "GROUP_MDIO",
        displayName: "MDIO Configuration (*)",
        collapsed: true,
        config: [
            {
                name: "enableMdio",
                displayName: "Enable MDIO Interface",
                description: "Route the MDIO clock and data signals to device pins",
                default: false,
            },
        ],
    },
    {
        name: "GROUP_I2C",
        displayName: "I2C Configuration",
        collapsed: true,
        config: [
            {
                name: "enableI2c",
                displayName: "Enable I2C Interface",
                description: "Route the I2C SCL and SDA signals to device pins",
                default: false,
            },
        ],
    },
    {
        name: "GROUP_CLOCK",
        displayName: "EtherCAT Clock Configuration (*)",
        collapsed: true,
        config: [
            {
                name: "enableEcatPhyClk",
                displayName: "Enable EtherCAT PHY Clock",
                description: "Generate the EtherCAT PHY clock enable macro",
                default: false,
            },
            {
                name: "enableEcat100Clk",
                displayName: "Enable EtherCAT 100 Clock",
                description: "Generate the EtherCAT 100 MHz clock enable macro",
                default: false,
            },
            {
                name: "ecatClkDivider",
                displayName: "EtherCAT Clock Divider",
                description: "Generate the EtherCAT clock divider macro",
                default: "DL_SYSCTL_ETHERCAT_CLK_DIV_1",
                options: dlSysctl.DL_SYSCTL_ETHERCAT_CLK_DIV,
            },
        ],
    },
    buildPortConfig(0),
    buildPortConfig(1),
];

/*
 *  ======== SIGNAL_GROUP ========
 *  Maps each signal's resource name to the config group it already belongs
 *  to (GROUP_PHY, GROUP_GPIO, GROUP_PORT0, etc.), so its Pin Configuration
 *  submodule is attached right next to that signal's own "Enable ..."
 *  checkbox instead of in one shared group at the end of the module.
 */
const SIGNAL_GROUP = {
    phyResetnPin: "GROUP_PHY",
    phyClkPin: "GROUP_PHY",
    pdiUcIrqPin: "GROUP_PDI",
    phy0LinkStatusPin: "GROUP_PHY_STATUS",
    phy1LinkStatusPin: "GROUP_PHY_STATUS",
    ledLink0ActivePin: "GROUP_LED",
    ledLink1ActivePin: "GROUP_LED",
    ledRunPin: "GROUP_LED",
    ledErrPin: "GROUP_LED",
    sync0Pin: "GROUP_SYNC_LATCH",
    sync1Pin: "GROUP_SYNC_LATCH",
    latch0Pin: "GROUP_SYNC_LATCH",
    latch1Pin: "GROUP_SYNC_LATCH",
    gpi0Pin: "GROUP_GPIO",
    gpi1Pin: "GROUP_GPIO",
    gpi2Pin: "GROUP_GPIO",
    gpi3Pin: "GROUP_GPIO",
    gpo0Pin: "GROUP_GPIO",
    gpo1Pin: "GROUP_GPIO",
    gpo2Pin: "GROUP_GPIO",
    gpo3Pin: "GROUP_GPIO",
    mdioClkPin: "GROUP_MDIO",
    mdioDataPin: "GROUP_MDIO",
    i2cSclPin: "GROUP_I2C",
    i2cSdaPin: "GROUP_I2C",
};

/*
 *  ======== signalGroup ========
 *  Port 0/1 MII signals aren't in SIGNAL_GROUP individually since they all
 *  share their port's group (GROUP_PORT0/GROUP_PORT1); everything else comes
 *  straight from the lookup table.
 */
function signalGroup(sigDesc) {
    let group = SIGNAL_GROUP[sigDesc.res];
    if (group === undefined) {
        let match = sigDesc.res.match(/^(tx|rx)(\d)/);
        group = "GROUP_PORT" + match[2];
    }
    return group;
}

/*
 *  ======== pushEscssPinConfig ========
 *  Attach an escssPinConfig submodule for one signal, nested directly under
 *  that signal's own config group so the Digital IOMUX Features sit right
 *  next to the "Enable <signal>" checkbox that controls it, instead of in one
 *  shared group at the end of the module.
 *
 *  Only the hidden passedResourceName is forced via requiredArgs. Direction
 *  and High-Impedance are seeded from the signal table via args, so every
 *  visible field stays user-editable.
 */
function pushEscssPinConfig(inst, components, sigDesc, group) {
    if (!isSignalEnabled(inst, sigDesc)) {
        return;
    }

    components.push({
        name: sigDesc.res + "Config",
        displayName: sigDesc.displayName + " Pin Configuration",
        moduleName: "/drivers/escss/v0/escssPinConfig",
        group: group,
        collapsed: true,
        requiredArgs: {
            passedResourceName: sigDesc.res,
        },
        args: {
            direction: sigDesc.dir.toUpperCase(),
            hiZ: (sigDesc.hiZ === true) ? "ENABLE" : "DISABLE",
        },
    });
}

/*
 *  ======== moduleInstances ========
 *  Attach an escssPinConfig submodule per enabled signal, grouped under that
 *  signal's own config group (e.g. GROUP_GPIO, GROUP_MDIO) rather than one
 *  shared "Pin Configuration" group, so each pin's Digital IOMUX Features
 *  appear right after the pin that owns them.
 */
function moduleInstances(inst)
{
    let components = [];

    for (let sigDesc of ESC_SIGNALS) {
        pushEscssPinConfig(inst, components, sigDesc, signalGroup(sigDesc));
    }

    return components;
}

/*
 *  ======== pinmuxRequirements ========
 *  Request one pin per enabled signal from the device's "ESC" interface.
 *
 *  Requesting only the enabled signals means a disabled port releases its pins
 *  for other peripherals, and lets the solver report a resource conflict when
 *  another module already holds a pin the ESCSS needs.
 */
function pinmuxRequirements(inst) {
    let resources = [];

    for (let sigDesc of ESC_SIGNALS) {
        if (isSignalEnabled(inst, sigDesc)) {
            resources.push({
                name: sigDesc.res,
                displayName: sigDesc.displayName,
                interfaceNames: [sigDesc.ifPin],
            });
        }
    }

    return [{
        name: "peripheral",
        displayName: "ESCSS Peripheral",
        interfaceName: "ESC",
        resources: resources,
    }];
}

function onValidate(inst, validation)
{
    if(common.getMCLKFreq() != 200000000) {
        validation.logError(
            "MCLK must be set to 200MHz if Ethercat is in use! Please update the clock settings in SYSCTL Tab.", inst, "");
    }
}


/*
 *  ===================== ESCSS MODULE ===========================
 *  Define the ESCSS properties and methods
 */
let escss_module = {
    displayName: "ETHERCAT (ESCSS)",
    longDescription: `
(*) Denotes a mandatory group/pin.
`,
    defaultInstanceName: "APP_ESCSS_",
    config: escssConfig,
    validate:  onValidate,

    pinmuxRequirements: pinmuxRequirements,
    moduleInstances: moduleInstances,

    modules: common.autoForceModules(["config", "sysctl"]),

    /* override device-specific templates */
    templates: {
        configc: "/drivers/escss/" + soc.getDriverVer("escss") + "/dl_escss_config.c.xdt",
        configh: "/drivers/escss/" + soc.getDriverVer("escss") + "/dl_escss_config.h.xdt",
        Pinmux: true,
    },
    maxInstances: common.getInstanceList("ESC").length,
};

exports = escss_module;
