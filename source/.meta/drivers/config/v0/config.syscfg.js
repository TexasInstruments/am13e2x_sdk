/*
 *  ======== Config.syscfg.js ========
 */

/* Module used to invoke Config.c and Config.h templates */

"use strict";

/* get common utility functions */
let common = system.getScript("/common");

let MasterOrder = [
        // system peripherals first
        "sysctl", "gpio", "inputxbar", "outputxbar", "pwmxbar", "sync", "dma",

        // timer peripherals
        "timer", "timerCompare", "timerCapture", "timerPwm",

        // analog peripherals
        "adc", "cmpsslite", "pga",

        // control peripherals
        "ecap", "mcpwm", "eqep",

        // memory interface peripherals
        "epi",

        // comm peripherals
        "uart", "spi", "i2c", "mcan", "lin", "escss",

        // security peripherals
        "aes", "crcp", "gsc",

        "systick", "wwdt", "interrupt"
];

/* master sorted template list of modules */

let MasterList = [];
let MasterIndex = {};
for (let modIdx in MasterOrder) {
    let mod = MasterOrder[modIdx];
    let nameStr = "/drivers/" + mod;
    MasterList.push({ name: nameStr, displayName: mod.toUpperCase()});
    MasterIndex[mod] = modIdx;
}

function optionsGetCurrentModules(inst) {
    let optionList = MasterList;

    for (let moduleName in system.modules) {
        if (!moduleName.match(/clocktree/)) { // exclude Clock Tree modules from config list
            let mod = system.modules[moduleName];
            if (mod.templates && mod.templates.configc) {
                /* search in master list */
                let endName = moduleName.split('/');
                let displayName = endName[endName.length - 1];
                let index = MasterIndex[displayName];
                if (index === undefined) {
                    throw 'module not found in Master List in Config.syscfg.js';
                }
                optionList[index].displayName = displayName.toUpperCase() + " - Active";
            }
        }
    }
    return optionList;
}

function onChangeSwapTwo(inst, index) {
    /* first check that the entered value is valid */
    let validOptions = MasterList;
    let changed = inst["InitPriority" + index];
    let found = _.find(validOptions, (o) => o.name === changed);
    if (!found) {
        return;
        /* just exit and let validation fix it */
    }

    let used = {};
    for (let mod of MasterOrder) {
        used[mod] = false;
    }

    let duplicate = -1;
    for (let i = 0; i < MasterList.length; i++) {
        if (inst["InitPriority" + i] === changed && i !== index) {
            duplicate = i;
        }
        let endName = inst["InitPriority" + i].split('/');
        let displayName = endName[endName.length - 1];
        used[displayName] = true;
    }
    if (duplicate === -1) {
        /* couldn't find the new one, module underrepresented */
        return;
    }
    /* find the missing module */
    for (let u in used) {
        let count = 0;
        if (used[u] == false) {
            inst["InitPriority" + duplicate] = MasterList[MasterIndex[u]].name;
            count++;
            if (count > 1) {
                /* too many */
                return;
            }
        }
    }
}

function validateInitPriorities(inst, validation) {
    let validOptions = MasterList;

    for (let i = 0; i < MasterList.length; i++) {
        let propertyName = "InitPriority" + i;
        let currentValue = inst[propertyName];

        // Catch the garbage text injected by the automated tester (Fixes dynamic Enum = failed)
        let found = _.find(validOptions, (o) => o.name === currentValue);
        if (!found) {
            validation.logError(
                "The selected option is not a valid driver module path.",
                inst,
                propertyName
            );
        }
    }
}


let priorityConfig = [];
for (let i = 0; i < MasterList.length; i++) {
    priorityConfig.push({
        name: "InitPriority" + i,
        displayName: "Initialization Priority " + i,
        default: MasterList[i].name,
        options: optionsGetCurrentModules,
        onChange: (inst, ui) => {
            onChangeSwapTwo(inst, i);
        }
    })
}

let config = [
    {
        name: "GROUP_INIT",
        displayName: "Initialization Priority Configuration",
        description: "",
        longDescription: "",
        collapsed: false,
        config: priorityConfig,
    },
]

/*
 *  ======== base ========
 */
let base = {
    displayName: "CONFIG",
    description: "Generic SOC Configuration",
    longDescription: `This is a generic config file which contains general functions
        regarding the entire system, as well as the initialization order. The
        initialization order can be specified by changing the priorities below. The
        default list is initially displayed, but modules can be swapped by selecting
        the desired module at that priority. The displaced module will then take
        the previous priority of the desired module, such that there are no duplicates.
        Only active modules will actually be included, so non-active modules are skipped.\n If
        PWM and DMA are the only active module, PWM priority 5 and DMA priority 8
        has the same function as PWM priority 0 and DMA 1`,

    moduleStatic: {
        config: config,
        validate: validateInitPriorities
    },

    templates: {
        /* trigger generation of ti_sdk_dl_config.[ch] */
        "/drivers/templates/ti_sdk_dl_config.c.xdt": true,
        "/drivers/templates/ti_sdk_dl_config.h.xdt": true,
        "/drivers/templates/internalconnections.dot.xdt": true,
    }
};



/*
 *  ======== exports ========
 */
exports = base;
