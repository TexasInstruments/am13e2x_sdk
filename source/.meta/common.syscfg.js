
const tags = {
    "AUTO_GENERATED_FILE_HEADER": "This file is AUTO GENERATED, DO NOT EDIT manually",
    "LICENSE_TAG": `
/*
 * Copyright (c) {{YEAR}}, Texas Instruments Incorporated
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
 */`
}

function getTag(tag, year) {
    let value = tags[tag]
    if (tag === "LICENSE_TAG") {
        return value.replace("{{YEAR}}", year)
    }
    return value
}

function getSocName() {
    if(system.deviceData.device == "AM13E230x")
        return "am13e230x";
    if(system.deviceData.device == "AM13E232x")
        return "am13e232x";
    if(system.deviceData.device == "AM2C")
        return "am2cx";
};

function getCommonScript() {
    return system.getScript(`soc/${getSocName()}/common`);
}

/* Load a device-specific HAL metadata script by module name */
function getHalMetaFile(moduleName) {
    return system.getScript(`/hal/device_hal_peripherals/${getSocName()}/${moduleName}_hal.js`);
}

/* Pinmux info per HAL module for the current SoC, keyed by HAL module name (e.g. "uart") */
function getPinmuxInfo(moduleKey) {
    return system.getScript(`/soc/${getSocName()}/pinmux_info`).getPinmuxInfo(moduleKey);
}

/* HAL IP variant name for the current SoC, keyed by HAL module name (e.g. "uart") */
function getHalIpName(moduleKey) {
    return system.getScript(`/soc/${getSocName()}/hal_drivers`).getHalIpName(moduleKey);
}

/* Convert a JavaScript boolean to the HAL C boolean */
function getBoolean(value) {
    return value ? "TRUE" : "FALSE";
}

/*
 *  ======== addNameConfig ========
 *  Add $name config for context-sensitive and reference documentation
 */
function addNameConfig(modName, swLayer) {

    let nameCfg = {
        name: "$name",
        description: "The C/C++ identifier used in applications as the index"
            + " parameter passed to " + modName + " runtime APIs",

        longDescription: "This name is declared in the generated ti_sdk_" + swLayer + "_config.h"
            + " file so applications can reference this instance symbolically. "
            + "Note: Chosen instance name is not indicative of active peripheral."
    };

    return (nameCfg);
}

function getUnitPrefix(num, precision_optional) {
    let precision;
    if (precision_optional !== undefined) {
        precision = precision_optional;
    } else {
        precision = 2;
    }
    /* Currently only works on positive integers */
    let out = num;
    let pre = "";
    if (num == 0) {
        num = 0;
        pre = '';
    } else if (num * 0.000000001 >= 1) {
        out = num * 0.000000001;
        pre = 'G';
    } else if (num * 0.000001 >= 1) {
        out = num * 0.000001;
        pre = 'M';
    } else if (num * 0.001 >= 1) {
        out = num * 0.001;
        pre = 'k';
    } else if (num >= 1) {
        out = num;
        pre = "";
    } else if (num * 1000 >= 1) {
        out = num * 1000;
        pre = 'm';
    } else if (num * 1000000 >= 1) {
        out = num * 1000000;
        pre = 'μ';
    } else {
        out = num * 1000000000;
        pre = 'n';
    }
    return { num: out, pre: pre, str: out.toFixed(precision) + " " + pre };
}

function parseFloatUnitInput(inputStr, unit) {
    /* Parses a string float input which must have a unit and can have a unit prefix attached
     * Valid inputs include:
     * 1.234 V, -50 mV, 7890.123uA
     * will return:
     * 1.234 , 0.05, 0.007890123
     *
     * Invalid inputs include
     * gas3ewr, -a3215, <nothing>,
     * will return NaN.
     *
     * To validate:
     *  let value = common.parseFloatUnitInput(inst.LowThresholdIn);
     *  if(isNaN(value)) {
     *      validation.logWarning("The input cannot be successfully parsed.\nValid Examples: (1 V, 10 mV, 245.67uV)", inst, "nameOfConfig");
     *  } else if(value > max || value < min) {
     *      validation.logError("The input exceeds the configured Voltage maximum of +/-"+inst.yourValue, inst, "nameOfconfig");
     *  }
     */
    let units = "";
    if (!inputStr) {
        return NaN;
    }
    if (unit) {
        units = unit;
    } else {
        units = "[A-Za-z]"; // any arbitrary character
    }
    let initialValue = parseFloat(inputStr);
    let movedValue;

    // only supported prefixes
    let validStr = new RegExp("^[0-9\\.]+\\s*[GMkcmun]{1}" + units + "$");

    let validStrwoPref = new RegExp("^[0-9\\.]+\\s*" + units + "$");
    let validStrUnitless = new RegExp("^[0-9\\.]+\\s*$");
    let validStrExponent = new RegExp("^[0-9\\.]+e[-\\+]{0,1}[0-9]\\s*" + units + "$");
    let validStrExponentwoUnits = new RegExp("^[0-9\\.]+e[-\\+]{0,1}[0-9]\\s*$");
    let sign = inputStr.match(/[A-Za-z]/); // return a match object with first character
    if (inputStr.match(validStr)) {
        switch (sign[0]) {
            case 'G':
                movedValue = initialValue * 1000000000;
                break;
            case 'M':
                movedValue = initialValue * 1000000;
                break;
            case 'k':
                movedValue = initialValue * 1000;
                break;
            case 'c':
                movedValue = initialValue * 0.01;
                break;
            case 'm':
                movedValue = initialValue * 0.001;
                break;
            case 'u':
                movedValue = initialValue * 0.000001;
                break;
            case 'n':
                movedValue = initialValue * 0.000000001;
                break;
            default: // invald prefix detected
                movedValue = NaN;
        }
    } else if (inputStr.match(validStrwoPref) || inputStr.match(validStrUnitless)) {
        movedValue = initialValue;
    } else if (inputStr.match(validStrExponent) || inputStr.match(validStrExponentwoUnits)) {
        // parse float can parse exponents
        movedValue = initialValue;
    }
    else {
        movedValue = NaN;
    }

    return movedValue;
}

function getGPIOs()
{
    let first = v => v[Object.keys(v)[0]];
    return system.deviceData.interfaces.GPIO.peripherals.map(x=> ({name: first(x.peripheralPins).name}))
}

function getDmaChannelOptions(includeNone = false) {
    let channels = includeNone ? [{name: "None"}] : [];
    let dmaInfo = exports.getDmaInstancesList();

    if (!!dmaInfo) {
        for (let inst = 0; inst < dmaInfo.length; inst++) {
            for (let ch = 0; ch < dmaInfo[inst].channelCount; ch++) {
                channels.push({name: `${dmaInfo[inst].name}_CH${ch}`});
            }
        }
    }

    return channels;
}

function getDmaInstanceName(dmaChannelInstName) {
    return dmaChannelInstName.split("_CH")[0];
}

function getDmaChannelNum(dmaChannelInstName) {
    return dmaChannelInstName.split("_CH")[1];
}

function findDuplicates(arrayToCheck)
{
    const count = arrayToCheck =>
      arrayToCheck.reduce((a, b) => ({ ...a,
        [b]: (a[b] || 0) + 1
      }), {})

    const duplicates = dict =>
      Object.keys(dict).filter((a) => dict[a] > 1)

    return {count: count(arrayToCheck), duplicates: duplicates(count(arrayToCheck))};
}
/*
 *  ======== autoForceModules ========
 *  Returns an implementation of a module's modules method that just
 *  forces the addition of the specified modules
 *
 *  @param kwargs An array of module name strings.
 *
 *  @return An array with module instance objects
 *
 *  Example:
 *     modules: common.autoForceModules(["config"])
 */
function autoForceModules(kwargs) {
    return (function () {

        let modArray = [];

        if (kwargs == undefined || kwargs == null || !Array.isArray(kwargs)) {
            console.log("Common.js:autoForceModules('kwargs'): 'kwargs' invalid!");
            return (modArray);
        }

        for (let args = kwargs.length - 1; args >= 0; args--) {
            let modPath = kwargs[args];

            if (modPath.indexOf('/') == -1) {
                modPath = "/drivers/" + modPath;
            }
            modArray.push({
                name: modPath.substring(modPath.lastIndexOf('/') + 1),
                moduleName: modPath,
                hidden: true
            });
        }

        return modArray;
    });
}

/*
 *  ======== typeMatches ========
 *  Check that HW signal type matches a specified array of types
 *
 *  Example: within a module's filterHardware(component) method:
 *      for (sig in component.signals) {
 *          let type = component.signals[sig].type;
 *          if (Common.typeMatches(type, ["PWM", "DOUT"])) {
 *              :
 *          }
 *      }
 *
 *  type      - a string or array of strings that are valid signal types
 *  nameArray - array of signal name types that must match one of the signal
 *              types named by type
 *
 *  Returns true iff nameArray contains at least one type name that's
 *          specified the type parameter.
 */
function typeMatches(type, nameArray) {
    let options = {};

    if (type instanceof Array || typeof type == "object") {
        for (let i = 0; i < type.length; i++) {
            options[type[i]] = 1;
        }
    }
    else if (typeof type == "string" || type instanceof String) {
        options[type] = 1;
    }

    for (let i = 0; i < nameArray.length; i++) {
        let name = nameArray[i];
        if (name in options) {
            return (true);
        }
    }

    return (false);
}

/*
 *  ======== setConfigGroupHidden ========
 *  Set the ui.hidden state of every member of a config array, recursing
 *  into subgroups
 *
 *  @param configArray - array of config field/subgroup definitions (as passed
 *                        to a module's "config" property)
 *  @param ui          - the ui object passed to onChange/moduleInstances etc.
 *  @param hidden      - value to assign to each member's ui.hidden state
 *
 *  Example: within an onChange handler:
 *      common.setConfigGroupHidden(targetConfig, ui, isController);
 */
function setConfigGroupHidden(configArray, ui, hidden) {
    for (let field of configArray) {
        if (field.config !== undefined) {
            setConfigGroupHidden(field.config, ui, hidden);
        }
        else {
            ui[field.name].hidden = hidden;
        }
    }
}

/*
 *  ======== logError ========
 *  Log a new error
 *
 *  @param vo     - a validation object passed to the validate() method
 *  @param inst   - module instance object
 *  @param field  - instance property name, or array of property names, with
 *                  which this error is associated
 */
/* global global */
function logError(vo, inst, field, msg) {
    if (typeof global != "undefined" && global.__coverage__) {
        vo = deferred;
    }
    if (typeof (field) === 'string') {
        vo.logError(msg, inst, field);
    }
    else {
        for (let i = 0; i < field.length; i++) {
            vo.logError(msg, inst, field[i]);
        }
    }
}

/*
 *  ======== logInfo ========
 *  Log a new remark
 *
 *  @param vo     - a validation object passed to the validate() method
 *  @param inst   - module instance object
 *  @param field  - instance property name, or array of property names, with
 *                  which this remark is associated
 */
function logInfo(vo, inst, field, msg) {
    if (typeof global != "undefined" && global.__coverage__) {
        vo = deferred;
    }
    if (typeof (field) === 'string') {
        vo.logInfo(msg, inst, field);
    }
    else {
        for (let i = 0; i < field.length; i++) {
            vo.logInfo(msg, inst, field[i]);
        }
    }
}

/*
 *  ======== logWarning ========
 *  Log a new warning
 *
 *  @param vo     - a validation object passed to the validate() method
 *  @param inst   - module instance object
 *  @param field  - instance property name, or array of property names, with
 *                  which this warning is associated
 */
function logWarning(vo, inst, field, msg) {
    if (typeof global != "undefined" && global.__coverage__) {
        vo = deferred;
    }
    if (typeof (field) === 'string') {
        vo.logWarning(msg, inst, field);
    }
    else {
        for (let i = 0; i < field.length; i++) {
            vo.logWarning(msg, inst, field[i]);
        }
    }
}

// Validation for configs with dynamic options
function validateDynamicEnum(inst, configName, validation) {
    let validOptions = inst.$module.$configByName[configName].options(inst);
    let selectedOption = inst[configName];
    let found = validOptions.find((x) => x.name === selectedOption)
    if (!found) {
        validation.logError(
            "Selected option is invalid, please reselect.",
            inst, configName);
    }
}

function getInstanceList(peripheral) {
    return Object.keys(system.deviceData.peripherals).filter(x => x.startsWith(peripheral))
}

function isCName(id)
{
    if ((id != null && id.match(/^[a-zA-Z_][0-9a-zA-Z_]*$/) != null)
            || id == '') { /* '' is a special value that means "default" */
        return true;
    }
    return false;
}

let common = {
    getSocName,
    getHalMetaFile,
    getPinmuxInfo,
    getHalIpName,
    getBoolean,
    getTag,
    addNameConfig,
    getUnitPrefix,
    parseFloatUnitInput,
    getGPIOs,
    findDuplicates,
    autoForceModules,
    setConfigGroupHidden,
    typeMatches,
    logError,
    logWarning,
    logInfo,
    validateDynamicEnum,
    getInstanceList,
    isCName,
    getDmaChannelOptions,
    getDmaInstanceName,
    getDmaChannelNum
};


let deviceFamilyCommon = getCommonScript();

exports = deviceFamilyCommon.extend(common);