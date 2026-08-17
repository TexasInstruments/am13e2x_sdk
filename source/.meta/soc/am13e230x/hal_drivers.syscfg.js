const modulesList = [
    "/hal_drivers/uart"
]

const templates = [
    {
        "name": "/hal_drivers/templates/ti_sdk_hal_config.h.xdt",
        "outputPath": "ti_sdk_hal_config.h",
        "alwaysRun": true
    },
];

function getSysCfgModulesList() {
    return modulesList
}

function getSysCfgModulesFolderList() {
    return modulesList;
}

module.exports = {
    topModules : [
        {
            displayName : "HAL DRIVERS",
            modules     : modulesList
        }
    ],

    templates,
    getSysCfgModulesList,
    getSysCfgModulesFolderList,
};