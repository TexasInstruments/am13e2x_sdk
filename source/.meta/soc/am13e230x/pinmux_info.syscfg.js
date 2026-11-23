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
    },
    i2c: {
        interfaceName: "UCx",
        interfaceNames: {
            sdaPin: ["TX_SDA", "TX_SDA_PICO"],
            sclPin: ["RX_SCL", "RX_SCL_SCLK"]
        }
    },
    lin: {
        interfaceName: "UCx",
        interfaceNames: {
            txPin: ["TX_SDA", "TX_SDA_PICO"],
            rxPin: ["RX_SCL", "RX_SCL_SCLK"]
        }
    },
    spi: {
        interfaceName: "UCx",
        interfaceNames: {
            sclkPin: ["RX_SCL_SCLK"],
            mosiPin: ["TX_SDA_PICO"],
            misoPin: ["RTS_POCI"],
            cs0Pin: ["CTS_CS0"]
        }
    }
};

function getPinmuxInfo(moduleKey) {
    return PINMUX_INFO[moduleKey];
}

exports = {
    getPinmuxInfo
};
