/* Global modules */
let systemModulesList = [
    "/drivers/config",
    "/drivers/dma",
    "/drivers/gpio",
    "/drivers/interrupt",
    "/drivers/sysctl",
    "/drivers/systick",
    "/drivers/wwdt",
];
let xbarModulesList = [
    "/drivers/inputxbar",
    "/drivers/outputxbar",
    "/drivers/pwmxbar",
    "/drivers/sync",
]
let commModulesList = [
    "/drivers/i2c",
    // "/drivers/lin",
    "/drivers/mcan",
    "/drivers/spi",
    "/drivers/uart",
];

let securityModulesList = [
    "/drivers/aes",
    "/drivers/crcp",
    "/drivers/gsc",
];

let timerModulesList = [
    "/drivers/timer",
    "/drivers/timerCapture",
    "/drivers/timerCompare",
    // "/drivers/timerPwm",
];

let analogModulesList = [
    "/drivers/adc",
    "/drivers/cmpsslite",
    "/drivers/pga",
];

let controlModulesList = [
    "/drivers/ecap",
    "/drivers/eqep",
    "/drivers/mcpwm",
]

let memoryModulesList = [
    "/drivers/epi",
]

const driverVer = {
    "config": {
        version: "v0",
    },
    "adc": {
        version: "v0",
    },
    "aes":  {
        version: "v0",
    },
    "analog": {
        version: "v0",
    },
    "cmpsslite": {
        version: "v0",
    },
    "crcp": {
        version: "v0",
    },
    "dma": {
        version: "v0",
    },
    "ecap" : {
        version: "v0",
    },
    "epi": {
        version: "v0",
    },
    "eqep" : {
        version: "v0",
    },
    "gpio": {
        version: "v0",
    },
    "gsc": {
        version: "v0",
    },
    "i2c": {
        version: "v0",
    },
    "inputxbar": {
        version: "v0",
    },
    "interrupt": {
        version: "v0",
    },
    "lin": {
        version: "v0",
    },
    "mcpwm": {
        version: "v0",
    },
    "mcan": {
        version: "v0",
    },
    "outputxbar": {
        version: "v0",
    },
    "pga": {
        version: "v0",
    },
    "pwmxbar": {
        version: "v0",
    },
    "spi": {
        version: "v0",
    },
    "sync": {
        version: "v0",
    },
    "sysctl": {
        version: "v0",
    },
    "systick": {
        version: "v0",
    },
    "timer": {
        version: "v0",
    },
    "uart": {
        version: "v0",
    },
    "wwdt": {
        version: "v0",
    }
}

const topModules = [
    {
        displayName: "DriverLib Drivers",
        description: "Driver Configurations",
        categories: [
            {
                displayName: "System",
                modules: systemModulesList
            },
            {
                displayName: "XBAR",
                modules: xbarModulesList
            },
            {
                displayName: "Analog",
                modules: analogModulesList
            },
            {
                displayName: "Control",
                modules: controlModulesList
            },
            {
                displayName: "Timers",
                modules: timerModulesList
            },
            {
                displayName: "Communications",
                modules: commModulesList
            },
            {
                displayName: "Memory Interface",
                modules: memoryModulesList
            },
            {
                displayName: "Security",
                modules: securityModulesList
            },
        ],
    },
];

const templates = [
    {
        "name": "/drivers/templates/ti_sdk_dl_config.c.xdt",
        "outputPath": "ti_sdk_dl_config.c",
        "alwaysRun": false
    },
    {
        "name": "/drivers/templates/ti_sdk_dl_config.h.xdt",
        "outputPath": "ti_sdk_dl_config.h",
        "alwaysRun": false
    },
    {
        "name": "/drivers/templates/internalconnections.dot.xdt",
        "outputPath": "internalConnections.dot",
        "alwaysRun": true
    },
];

const views = [
    {
        "name": "/drivers/mcan/v0/MsgRamSummary",
        "displayName": "MCAN Message RAM Summary",
        "viewType": "markdown",
        "icon": "table-large",
        "ignoreErrors": true,
    },
    {
        "name": "/drivers/gsc/v0/gsc_summary",
        "displayName": "GSC Security Summary",
        "viewType": "markdown",
        "ignoreErrors": true,
    },
];

function getSysCfgModulesList() {
    return [
        ...systemModulesList,
        ...xbarModulesList,
        ...analogModulesList,
        ...controlModulesList,
        ...commModulesList,
        ...timerModulesList,
        ...securityModulesList,
        ...memoryModulesList,
    ]
}

function getSysCfgModulesFolderList() {
    let moduleList = [
        ...systemModulesList,
        ...xbarModulesList,
        ...analogModulesList,
        ...controlModulesList,
        ...commModulesList,
        ...timerModulesList,
        ...securityModulesList,
        ...memoryModulesList,
    ]
    /* Below modules don't have a separate folder since they are part of a parent module folder */
    let excludeModulesList = ["timerCapture", "timerPwm", "timerCompare"];
    /* Update the modules list by removing above modules*/
    let updatedModuleList = moduleList.filter(item => !excludeModulesList.some(excludeElement => item.includes(excludeElement)));

    let moduleVerList = updatedModuleList.map(element => element + "/" + getDriverVer(element.split('/').pop()));

    return moduleVerList;
}

function getDriverVer(driverName) {
    return driverVer[driverName].version;
}

module.exports = {
    topModules,
    templates,
    views,
    getSysCfgModulesList,
    getSysCfgModulesFolderList,
    getDriverVer
};