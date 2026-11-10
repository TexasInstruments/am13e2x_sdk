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
 *  ======== escss_pins.js ========
 *  Shared signal table for the ESCSS module and its code templates.
 */

"use strict";

/*
 * ESCSS signal table.
 *
 * Pin selection is delegated to the SysConfig pinmux solver via the device's
 * "ESC" interface, so no pin/IOMUX values are listed here - the solver reports
 * them back through $solution and the templates derive the IOMUX macros from
 * that. This keeps the module in step with the device data automatically and
 * gives cross-module resource-conflict detection for free.
 *
 * res       - resource name; also the field under inst.peripheral
 * ifPin     - interface pin name in the device data ("ESC" interface)
 * signal    - peripheral pin name, i.e. the IOMUX macro suffix in hw_pinmap.h
 * dir       - "output" emits DL_GPIO_initPeripheralOutputFunction(),
 *             "input"  emits DL_GPIO_initPeripheralInputFunction()
 * enabledBy - name of the boolean config field that gates this signal
 * dir       - default Direction of the pin; the user can change it
 * hiZ       - optional. When true, High-Impedance defaults to Enabled - used
 *             for open-drain bus lines (I2C) where the external bus, not
 *             this pin, controls the line level. The user can change it.
 *
 * Digital IOMUX features (internal resistor, inversion, drive strength,
 * Hi-Z, wakeup logic) come from the per-signal escssPinConfig submodule
 * (<res>Config) attached in escss.syscfg.js, which dl_escss_config.c.xdt
 * reads at generation time.
 */
const ESC_SIGNALS = [
    { res: "phyResetnPin", ifPin: "PHY_RESETN", signal: "ESC_PHY_RESETn", displayName: "PHY Reset", dir: "output", enabledBy: "enablePhyResetn" },
    { res: "phyClkPin", ifPin: "PHY_CLK", signal: "ESC_PHY_CLK", displayName: "PHY Clock", dir: "output", enabledBy: "enablePhyClk" },
    { res: "pdiUcIrqPin", ifPin: "PDI_UC_IRQ", signal: "ESC_PDI_UC_IRQ", displayName: "PDI UC IRQ", dir: "output", enabledBy: "enablePdiUcIrq" },

    /* One link-status line per PHY port; each is gated independently and is
     * not tied to that port's selection, so link status can be configured
     * regardless of whether the port is in use. */
    { res: "phy0LinkStatusPin", ifPin: "PHY0_LINKSTATUS", signal: "ESC_PHY0_LINKSTATUS", displayName: "PHY0 Link Status", dir: "input", enabledBy: "enablePhy0LinkStatus" },
    { res: "phy1LinkStatusPin", ifPin: "PHY1_LINKSTATUS", signal: "ESC_PHY1_LINKSTATUS", displayName: "PHY1 Link Status", dir: "input", enabledBy: "enablePhy1LinkStatus" },

    /* Status LEDs, each independently gated. */
    { res: "ledLink0ActivePin", ifPin: "LED_LINK0_ACTIVE", signal: "ESC_LED_LINK0_ACTIVE", displayName: "LED Link0 Active", dir: "output", enabledBy: "enableLedLink0Active" },
    { res: "ledLink1ActivePin", ifPin: "LED_LINK1_ACTIVE", signal: "ESC_LED_LINK1_ACTIVE", displayName: "LED Link1 Active", dir: "output", enabledBy: "enableLedLink1Active" },
    { res: "ledRunPin", ifPin: "LED_RUN", signal: "ESC_LED_RUN", displayName: "LED Run", dir: "output", enabledBy: "enableLedRun" },
    { res: "ledErrPin", ifPin: "LED_ERR", signal: "ESC_LED_ERR", displayName: "LED Error", dir: "output", enabledBy: "enableLedErr" },

    { res: "sync0Pin", ifPin: "SYNC0", signal: "ESC_SYNC0", displayName: "SYNC0", dir: "output", enabledBy: "enableSync0" },
    { res: "sync1Pin", ifPin: "SYNC1", signal: "ESC_SYNC1", displayName: "SYNC1", dir: "output", enabledBy: "enableSync1" },
    { res: "latch0Pin", ifPin: "LATCH0", signal: "ESC_LATCH0", displayName: "LATCH0", dir: "input", enabledBy: "enableLatch0" },
    { res: "latch1Pin", ifPin: "LATCH1", signal: "ESC_LATCH1", displayName: "LATCH1", dir: "input", enabledBy: "enableLatch1" },

    /*
     * General-purpose I/O signals: four inputs (ESC_GPI0..3) and four outputs
     * (ESC_GPO0..3), each gated independently. Several have more than one
     * candidate device pin (e.g. ESC_GPI2 on PA26 or PC12, ESC_GPO0 on PB27 or
     * PC15); the pinmux solver lists every candidate in the PinMux pin dropdown,
     * so the board designer chooses which physical pin each one lands on.
     */
    { res: "gpi0Pin", ifPin: "GPI0", signal: "ESC_GPI0", displayName: "GPI0", dir: "input", enabledBy: "enableGpi0" },
    { res: "gpi1Pin", ifPin: "GPI1", signal: "ESC_GPI1", displayName: "GPI1", dir: "input", enabledBy: "enableGpi1" },
    { res: "gpi2Pin", ifPin: "GPI2", signal: "ESC_GPI2", displayName: "GPI2", dir: "input", enabledBy: "enableGpi2" },
    { res: "gpi3Pin", ifPin: "GPI3", signal: "ESC_GPI3", displayName: "GPI3", dir: "input", enabledBy: "enableGpi3" },

    { res: "gpo0Pin", ifPin: "GPO0", signal: "ESC_GPO0", displayName: "GPO0", dir: "output", enabledBy: "enableGpo0" },
    { res: "gpo1Pin", ifPin: "GPO1", signal: "ESC_GPO1", displayName: "GPO1", dir: "output", enabledBy: "enableGpo1" },
    { res: "gpo2Pin", ifPin: "GPO2", signal: "ESC_GPO2", displayName: "GPO2", dir: "output", enabledBy: "enableGpo2" },
    { res: "gpo3Pin", ifPin: "GPO3", signal: "ESC_GPO3", displayName: "GPO3", dir: "output", enabledBy: "enableGpo3" },

    /*
     * MDIO is a shared management bus: one clock and one open-drain data line
     * serve both PHY ports, so a single gate covers them. The data line needs
     * a pull-up, and both are configured through the ...Features() API.
     */
    { res: "mdioClkPin", ifPin: "MDIO_CLK", signal: "ESC_MDIO_CLK", displayName: "MDIO CLK", dir: "input", enabledBy: "enableMdio" },
    { res: "mdioDataPin", ifPin: "MDIO_DATA", signal: "ESC_MDIO_DATA", displayName: "MDIO DATA", dir: "input", enabledBy: "enableMdio" },

    /*
     * I2C is an alternate PDI to the ESC (instead of MII management via MDIO);
     * one clock and one bidirectional data line, both open-drain, so both need
     * a pull-up and Hi-Z is enabled to let the external bus control the line.
     */
    { res: "i2cSclPin", ifPin: "I2C_SCL", signal: "ESC_I2C_SCL", displayName: "I2C SCL", dir: "input", enabledBy: "enableI2c", hiZ: true },
    { res: "i2cSdaPin", ifPin: "I2C_SDA", signal: "ESC_I2C_SDA", displayName: "I2C SDA", dir: "input", enabledBy: "enableI2c", hiZ: true },

    /*
     * Both MII clocks of a port are sourced by the external PHY, so TX_CLK and
     * RX_CLK are inputs to the ESC.
     */
    { res: "tx0ClkPin", ifPin: "TX0_CLK", signal: "ESC_TX0_CLK", displayName: "TX0 CLK", dir: "input", enabledBy: "enablePort0" },
    { res: "rx0ClkPin", ifPin: "RX0_CLK", signal: "ESC_RX0_CLK", displayName: "RX0 CLK", dir: "input", enabledBy: "enablePort0" },
    { res: "tx0EnaPin", ifPin: "TX0_ENA", signal: "ESC_TX0_ENA", displayName: "TX0 ENA", dir: "output", enabledBy: "enablePort0" },
    { res: "tx0Data0Pin", ifPin: "TX0_DATA0", signal: "ESC_TX0_DATA0", displayName: "TX0 DATA0", dir: "output", enabledBy: "enablePort0" },
    { res: "tx0Data1Pin", ifPin: "TX0_DATA1", signal: "ESC_TX0_DATA1", displayName: "TX0 DATA1", dir: "output", enabledBy: "enablePort0" },
    { res: "tx0Data2Pin", ifPin: "TX0_DATA2", signal: "ESC_TX0_DATA2", displayName: "TX0 DATA2", dir: "output", enabledBy: "enablePort0" },
    { res: "tx0Data3Pin", ifPin: "TX0_DATA3", signal: "ESC_TX0_DATA3", displayName: "TX0 DATA3", dir: "output", enabledBy: "enablePort0" },
    { res: "rx0DvPin", ifPin: "RX0_DV", signal: "ESC_RX0_DV", displayName: "RX0 DV", dir: "input", enabledBy: "enablePort0" },
    { res: "rx0ErrPin", ifPin: "RX0_ERR", signal: "ESC_RX0_ERR", displayName: "RX0 ERR", dir: "input", enabledBy: "enablePort0" },
    { res: "rx0Data0Pin", ifPin: "RX0_DATA0", signal: "ESC_RX0_DATA0", displayName: "RX0 DATA0", dir: "input", enabledBy: "enablePort0" },
    { res: "rx0Data1Pin", ifPin: "RX0_DATA1", signal: "ESC_RX0_DATA1", displayName: "RX0 DATA1", dir: "input", enabledBy: "enablePort0" },
    { res: "rx0Data2Pin", ifPin: "RX0_DATA2", signal: "ESC_RX0_DATA2", displayName: "RX0 DATA2", dir: "input", enabledBy: "enablePort0" },
    { res: "rx0Data3Pin", ifPin: "RX0_DATA3", signal: "ESC_RX0_DATA3", displayName: "RX0 DATA3", dir: "input", enabledBy: "enablePort0" },

    { res: "tx1ClkPin", ifPin: "TX1_CLK", signal: "ESC_TX1_CLK", displayName: "TX1 CLK", dir: "input", enabledBy: "enablePort1" },
    { res: "rx1ClkPin", ifPin: "RX1_CLK", signal: "ESC_RX1_CLK", displayName: "RX1 CLK", dir: "input", enabledBy: "enablePort1" },
    { res: "tx1EnaPin", ifPin: "TX1_ENA", signal: "ESC_TX1_ENA", displayName: "TX1 ENA", dir: "output", enabledBy: "enablePort1" },
    { res: "tx1Data0Pin", ifPin: "TX1_DATA0", signal: "ESC_TX1_DATA0", displayName: "TX1 DATA0", dir: "output", enabledBy: "enablePort1" },
    { res: "tx1Data1Pin", ifPin: "TX1_DATA1", signal: "ESC_TX1_DATA1", displayName: "TX1 DATA1", dir: "output", enabledBy: "enablePort1" },
    { res: "tx1Data2Pin", ifPin: "TX1_DATA2", signal: "ESC_TX1_DATA2", displayName: "TX1 DATA2", dir: "output", enabledBy: "enablePort1" },
    { res: "tx1Data3Pin", ifPin: "TX1_DATA3", signal: "ESC_TX1_DATA3", displayName: "TX1 DATA3", dir: "output", enabledBy: "enablePort1" },
    { res: "rx1DvPin", ifPin: "RX1_DV", signal: "ESC_RX1_DV", displayName: "RX1 DV", dir: "input", enabledBy: "enablePort1" },
    { res: "rx1ErrPin", ifPin: "RX1_ERR", signal: "ESC_RX1_ERR", displayName: "RX1 ERR", dir: "input", enabledBy: "enablePort1" },
    { res: "rx1Data0Pin", ifPin: "RX1_DATA0", signal: "ESC_RX1_DATA0", displayName: "RX1 DATA0", dir: "input", enabledBy: "enablePort1" },
    { res: "rx1Data1Pin", ifPin: "RX1_DATA1", signal: "ESC_RX1_DATA1", displayName: "RX1 DATA1", dir: "input", enabledBy: "enablePort1" },
    { res: "rx1Data2Pin", ifPin: "RX1_DATA2", signal: "ESC_RX1_DATA2", displayName: "RX1 DATA2", dir: "input", enabledBy: "enablePort1" },
    { res: "rx1Data3Pin", ifPin: "RX1_DATA3", signal: "ESC_RX1_DATA3", displayName: "RX1 DATA3", dir: "input", enabledBy: "enablePort1" },
];

/*
 *  ======== getSolution ========
 *  Return the solver's pin solution for a signal, or undefined when the signal
 *  is disabled or the solver has not resolved it yet.
 */
function getSolution(inst, sigDesc) {
    let solution;

    try {
        solution = inst.peripheral[sigDesc.res].$solution;
    } catch (e) {
        solution = undefined;
    }

    return solution;
}

/*
 *  ======== isSignalEnabled ========
 *  A signal claims a pin and contributes generated code only when its gating
 *  checkbox is set.
 */
function isSignalEnabled(inst, sigDesc) {
    return (inst[sigDesc.enabledBy] === true);
}

/* Device pin names are always "P" + port letter (A-D) + pin number, e.g.
 * "PB3". This maps the letter to the GPIOn instance used by driverlib
 * (A -> GPIO0, B -> GPIO1, C -> GPIO2, D -> GPIO3), matching the convention
 * the /drivers/gpio module itself uses (see common.syscfg.js getGPIOPort()).
 */
const GPIO_PORT_LETTER_TO_INDEX = { A: 0, B: 1, C: 2, D: 3 };

/*
 *  ======== getIomuxMacros ========
 *  Build the pinmux and GPIO macros for a resolved signal:
 *    pincm        - IOMUX_PINCM_<devicePin>           e.g. IOMUX_PINCM_PA16
 *    func         - IOMUX_<devicePin>_<peripheralPin> e.g. IOMUX_PA16_ESC_TX0_DATA0
 *    gpioPort     - GPIOn instance the pin belongs to, e.g. GPIO1
 *    gpioPortBase - GPIOn_BASE, e.g. GPIO1_BASE
 *    gpioPin      - DL_GPIO_PIN(n) bitmask, e.g. DL_GPIO_PIN(3)
 *  gpioPort/gpioPortBase/gpioPin are what DL_GPIO_writePinsVal(),
 *  DL_GPIO_readPins(), etc. take at runtime - the IOMUX macros are only used
 *  once, during SYSCFG_DL_Pinmux_init().
 *  Returns undefined when the signal has no solution.
 */
function getIomuxMacros(inst, sigDesc) {
    let solution = getSolution(inst, sigDesc);
    let macros;

    if ((solution !== undefined) && (solution.devicePinName !== undefined)) {
        let match = solution.devicePinName.match(/^P([A-D])(\d+)(?:[_\/].*)?$/);
        let portIndex = GPIO_PORT_LETTER_TO_INDEX[match[1]];

        macros = {
            pin: solution.devicePinName,
            pincm: "IOMUX_PINCM_" + solution.devicePinName,
            func: "IOMUX_" + solution.devicePinName + "_" + solution.peripheralPinName,
            gpioPort: "GPIO" + portIndex,
            gpioPortBase: "GPIO" + portIndex + "_BASE",
            gpioPin: "DL_GPIO_PIN(" + match[2] + ")",
        };
    }

    return macros;
}

exports = {
    ESC_SIGNALS,
    getSolution,
    isSignalEnabled,
    getIomuxMacros,
};
