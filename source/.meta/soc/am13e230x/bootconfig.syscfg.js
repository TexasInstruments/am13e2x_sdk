const modulesList = [
    "/bootconfig/nonmain"
]

const moduleVer = {
    "nonmain" : {
        version: "v0"
    }
}

const templates = [
    {
        "name"          : "/bootconfig/nonmain/"+getModuleVer("nonmain")+"/nonmain.h.xdt",
        "outputPath"    : "ti_sdk_bootconfig.h",
        "alwaysRun"     : true
    },
    {
        "name"          : "/bootconfig/nonmain/"+getModuleVer("nonmain")+"/nonmain.c.xdt",
        "outputPath"    : "ti_sdk_bootconfig.c",
        "alwaysRun"     : true
    }
]

function getSysCfgModulesList() {
    return modulesList
}

function getSysCfgModulesFolderList() {

    let moduleVerList = modulesList.map(element => element + "/" + getModuleVer(element.split('/').pop()));
    return moduleVerList;
}

function getModuleVer(moduleName) {
    return moduleVer[moduleName].version;
}

module.exports = {
    topModules : [
        {
            displayName : "BOOT CONFIG",
            modules     : modulesList
        }
    ],

    templates,
    getSysCfgModulesList,
    getSysCfgModulesFolderList,
    getModuleVer
};
