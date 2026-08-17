/*
 *  ======== UART.syscfg.js ========
 */

"use strict";

let config = [
];

let uart_module = {
    displayName: "UART",
    description: "UART HAL Driver Skeleton Module",
    longDescription: `
    This is a skeleton UART HAL Driver module for SysConfig.
    It currently has no functional configuration fields.
    Real UART HAL configuration will be added in a future update.
    `,
    validate: function(inst, validation) {},
    uiAdd: "staticOnly",
    moduleStatic: {
        config
    },
    /* override device-specific templates */
    templates: {
        configh: "/hal_drivers/uart/uart_hal_cfg.h.xdt",
    },
};

exports = uart_module;