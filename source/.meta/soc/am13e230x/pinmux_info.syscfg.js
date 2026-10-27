"use strict";

/* Pinmux info per HAL module, keyed by HAL module name (e.g. "uart"). */
const PINMUX_INFO = {
    uart: {
        interfaceName: "UCx",
        interfaceNames: {
            txPin: ["TX_SDA", "TX_SDA_PICO"],
            rxPin: ["RX_SCL", "RX_SCL_SCLK"],
            rtsPin: ["RTS", "RTS_POCI"],
            ctsPin: ["CTS", "CTS_CS0"]
        }
    }
};

function getPinmuxInfo(moduleKey) {
    return PINMUX_INFO[moduleKey];
}

exports = {
    getPinmuxInfo
};
