const modulesList = [
    "/hal_drivers/uart",
    "/hal_drivers/i2c",
    "/hal_drivers/lin",
    "/hal_drivers/spi",
]

const templates = [
    {
        "name": "/hal_drivers/templates/ti_sdk_hal_config.h.xdt",
        "outputPath": "ti_sdk_hal_config.h",
        "alwaysRun": true
    },
    {
        "name": "/hal_drivers/templates/ti_sdk_hal_config.c.xdt",
        "outputPath": "ti_sdk_hal_config.c",
        "alwaysRun": true
    },
];

/* IP variant name per HAL module, keyed by HAL module name (e.g. "uart") */
const ip_name = {
    uart: "unicomm",
    i2c: "unicomm",
};

function getSysCfgModulesList() {
    return modulesList
}

function getSysCfgModulesFolderList() {
    return [
        ...modulesList,
        /* Shared pinmux helpers are imported by other modules (but not a top-level module).
           Hence add here to include in packaging.  */
        "/hal_drivers/pinmux",
    ];
}

function getHalPinmuxBackend() {
    return "DL_GPIO";
}

function getHalIpName(moduleKey) {
    return ip_name[moduleKey];
}

module.exports = {
    topModules: [
        {
            displayName: "HAL Drivers",
            description: "HAL Driver Configurations",
            modules: modulesList
        }
    ],

    templates,
    getSysCfgModulesList,
    getSysCfgModulesFolderList,
    getHalPinmuxBackend,
    getHalIpName,
};