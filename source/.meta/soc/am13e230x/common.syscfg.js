/*
 *  ======== getModuleKeys ========
 *  Get organized list of used peripheral modules
 *
 * @return list of names of enabled modules
 *         (Example: ["drivers/GPIO", "drivers/UART"])
 */
function getModuleKeys() {
    let keys = [];
    let board = system.modules["/drivers/config"].$static;
    if (board) {
        let priority = 0;
        let proposedKey = board["InitPriority" + priority];
        while (proposedKey !== undefined) {
            if (system.modules[proposedKey] && proposedKey) {
                keys.push(proposedKey);
            }
            priority++;
            proposedKey = board["InitPriority" + priority];
        }
    }
    return keys
}

/*
 *  ======== isInstanceStatic ========
 *  Check if a SysConfig module is static or not
*       - Static modules have default name of the actual module name ( "/drivers/SYSCTL" )
*       - Dynamic modules cannot have symbols on name, not a valid C identifier
 *  @param inst - sysconfig module instance
 *
 *  @returns boolean true if module is static, false if dynamic
 */
function isInstanceStatic(inst) {
    /*
     * Handling use case of static module:
     * - Static modules have default name of the actual module name ( "drivers/SYSCTL" )
     * - Dynamic modules cannot have symbols on name, not a valid C identifier
     */
    return (inst.$name.includes("/"))
}

function getGpioList()
{
    return ["GPIO0", "GPIO1", "GPIO2", "GPIO3"]
}

/* return GPIO port (GPIOA/B/C/D) based on single device data pin name */
function getGPIOPort(gpioName) {
    // Add null check
    if (!gpioName) {
        return ""; // or return null, depending on what you want to do with empty values
    }

    // Check if the name contains a valid port letter
    let match = gpioName.match(/[ABCD]/);

    if (!match) {
        return ""; // or return null if no valid port found
    }

    let port;
    switch (match[0])
    {
        case 'A':
            port = 0;
            break;
        case 'B':
            port = 1;
            break;
        case 'C':
            port = 2;
            break;
        case 'D':
            port = 3;
            break;
        default:
            port = '';
    }

    return "GPIO" + port;
}

/*
 *  ======== getGPIOPortMultiPad ========
 *  Return pin port name for specified pin mux functionality.
 *  Supports use case of dual functionality pad
 *
 *  @param packagePin - package pin number
 *  @param inst - sysconfig module instance of peripheral that contains the pin
 *  @pinInterfaceName - interface name of specific pin functionality
 *
 *  @returns string of the form P<port>
 */
function getGPIOPortMultiPad(packagePin, inst, pinInterfaceName) {
    let pinNames = (system.deviceData.devicePins[packagePin].mux.muxSetting.find(item => item["mode"] === "1").peripheralPin.name).split("_");
    return getGPIOPort(pinNames[1]);
}

/*
 *  ======== getGPIOPinNumberMultiPad ========
 *  Return pin number for specified pin mux functionality.
 *  Supports use case of dual functionality pad
 *
 *  @param packagePin - package pin number
 *  @param inst - sysconfig module instance of peripheral that contains the pin
 *  @pinInterfaceName - interface name of specific pin functionality
 *
 *  @returns string of the form <pin number>
 */
function getGPIONumberMultiPad(packagePin, inst, pinInterfaceName) {
    let pinNames = (system.deviceData.devicePins[packagePin].mux.muxSetting.find(item => item["mode"] === "1").peripheralPin.name).split("_");
    return getGPIONumber(pinNames[1])
}

/* return last integer portion of string. useful for extracting pin number */
function sliceNumber(stringValue) {
    return stringValue.match(/\d+$/)[0]
}

/* return pin number from single pin name */
function getGPIONumber(gpioName) {
    return sliceNumber(gpioName);
}

/*
 *  ======== identifyPadIndex ========
 *  Return index of the specified pin's mux location
 *  Accesses device data to find the id of the specified package pin id
 *  index location of the provided <PERIPHERAL>.<PIN INTERFACE NAME>
 *
 *  @param packagePin - package pin number
 *  @param inst - sysconfig module instance of peripheral that contains the pin
 *  @pinInterfaceName - interface name of specific pin functionality
 *
 *  @returns string index of the desired pin mux
 */
function identifyPadIndex(packagePin, inst, pinInterfaceName) {
    let peripheralName = undefined;
    let gpioName = undefined;
    /* Handling use case of static module: */
    if (isInstanceStatic(inst)) {
        peripheralName = system.modules[inst.$name].displayName;
    }
    /* Dynamic Modules */
    else {
        /* Handle use case of GPIO module */
        if (inst.$module.$name.includes("gpio")) {
            gpioName = inst.pin.$solution.peripheralPinName;
        }
        /* All other modules */
        /* TODO: Need to handle cases for TIMERFault and NONMAIN */
        else {
            peripheralName = inst.peripheral.$solution.peripheralName;
        }
    }
    /* determine index of mux functionality */
    let muxId = undefined;
    if (peripheralName !== undefined) {
        muxId = ((system.deviceData.devicePins[packagePin].mux.muxSetting).map(a => a.peripheralPin.name)).indexOf(peripheralName + "." + pinInterfaceName)
    }
    else if (gpioName !== undefined) {
        muxId = ((system.deviceData.devicePins[packagePin].mux.muxSetting).map(a => a.peripheralPin.name)).indexOf(gpioName)
    }
    /* divide the pad functionality, determine appropiate segment */
    let modeMiddleIndex = 0;
    modeMiddleIndex = getModeIndex(packagePin);

    if (muxId !== undefined) {
        if (muxId > modeMiddleIndex) {
            return 1;
        }
    }
    return 0;
}

/*
 *  ======== getModeIndex ========
 *  Get the index of the last element of the pinmux dividing the pins in the
 *  same pad
 *  Where in device data the modes are ordered ['1', '2', '0', '2', '3', '0'],
 *  the rule to follow is that where the mode either decreases to a non-zero
 *  number, or increases after a 0 number, that marks the beginning of a
 *  different pin.
 *
 *  @param packagePin - package pin id
 *
 *  @returns string index of the last object in the mode list belonging to the
 *  first pin
 */
function getModeIndex(packagePin) {
    let modes = (system.deviceData.devicePins[packagePin].mux.muxSetting).map(a => a.mode);
    for (let modeIdx in modes) {
        /* In order to find the midpoint of that divides the pins, the logic is as follows:
         * if(((mode[i]>mode[i+1])&&(mode[i]!=0))||((mode[i]==0)&&(mode[i]<mode[i+1])))
         * The midpoint exists when the mode decreases to a non-zero number, or increases after a zero
         */
        if (((parseInt(modes[parseInt(modeIdx)]) > parseInt(modes[parseInt(modeIdx) + 1])) && (parseInt(modes[parseInt(modeIdx) + 1]) !== 0))
            || ((parseInt(modes[parseInt(modeIdx)]) == 0) && (parseInt(modes[parseInt(modeIdx)]) < parseInt(modes[parseInt(modeIdx) + 1])))) {
            return parseInt(modeIdx)
        }
    };
    return modes.length - 1;
}

function getMCLKFreq()
{
    return system.modules["/drivers/sysctl"].$static.MCLK_Freq
}

function getLFCLKFreq()
{
    return system.modules["/drivers/sysctl"].$static.LFOSC_Freq
}

function getBUSCLKFreq(peripheralName)
{
    let MCLK_Peripherals = ["MCPWM", "ECAP", "EQEP", "ADC", "CMPSSLITE", "DMA"];
    let SemiMCLK_Peripherals = ["PGA", "KEYSTORE", "AES", "CRC", "UART", "I2C", "SPI", "UNICOMM", "NPU", "TIMER"];
    /* EPI external interface clock = MCLK/4 (internal MCLK/2 + MCLK/4 divider chain,
     * DeviceSpec: "External Interface clock of MCLK/4"). COUNT0 divides further. */
    let QtrMCLK_Peripherals = ["GSC", "EPI"];

    if (MCLK_Peripherals.includes(peripheralName)) {
        return system.modules["/drivers/sysctl"].$static.MCLK_Freq;
    }
    else if(SemiMCLK_Peripherals.includes(peripheralName)) {
        return system.modules["/drivers/sysctl"].$static.SemiMCLK_Freq;
    }
    else if(QtrMCLK_Peripherals.includes(peripheralName)) {
        return system.modules["/drivers/sysctl"].$static.QtrMCLK_Freq;
    }
    else if(peripheralName == "CAN" || peripheralName == "MCAN") {
        return system.modules["/drivers/sysctl"].$static.CANCLK_Freq;
    }
    else {
        return 0;
    }
}

function getGPIOGroupConfig() {
    return [
        {
            name: "GROUP_PINMUX_PERIPH",
            displayName: "Pin Configuration",
            description: "",
            longDescription: "",
            collapsed: true,
            config: []
        },
    ]
}

/* Peripheral Pin Configuration Options */
/*
 *  ======== pushGPIOConfigInstAll ========
 *  Returns gpioPinConfig module for use in moduleInstances function
 *
 *  @param inst The peripheral instance
 *  @param modInstances The collection of submodule instances
 *  @param pinmuxCondition Boolean condition of whether to add pin configuration
 *  @param resourceName Pin name used for pinmuxResourcess
 *  @param pinName Pin name formatted for use in DL_GPIO_ header
 *  @param pinDisplayName Full display name for use in group config item
 *  @param direction Determine if pin is Input / Output
 *  @param hideOutputInversion Determine if Output Inversion option should be disabled
 *  @param onlyInternalResistor determine if should only be able to configure internal resistor
 *  @param peripheralType determine if digital or analog peripheral
 *  @param altIOMUX use alternate IOMUX naming order
 *
 *  @return the config item for the gpioPinConfig submodule
 *
 *  Example:
 *         pushGPIOConfigInstAll(inst, modInstances,   sclkConfig,    "sclkPin",  "SCLK",
 *          "SPI SCLK (Clock) Pin Configuration",
 *          "OUTPUT", true, false, "Digital");
 */
function pushGPIOConfigInstAll(inst, modInstances, pinmuxCondition, resourceName, pinName, pinDisplayName, direction, hideOutputInversion, onlyInternalResistor, peripheralType, altIOMUX) {
    let passedPinName = "GPIO_" + inst.$name.replace("/drivers/", "") + "_IOMUX_" + pinName;
    if (altIOMUX) {
        passedPinName = "GPIO_" + inst.$name.replace("/drivers/", "") + "_" + pinName + "_IOMUX";
    }
    if (pinmuxCondition) {
        let mod = {
            name: resourceName + "Config",
            displayName: pinDisplayName,
            moduleName: '/drivers/gpio/v0/gpioPinConfig',
            group: "GROUP_PINMUX_PERIPH",
            collapsed: true,
            requiredArgs: {
                passedPinName: passedPinName,
                passedResourceName: resourceName,
                passedPeripheralType: peripheralType,
                direction: direction,
                hideOutputInversion: hideOutputInversion,
                onlyInternalResistor: onlyInternalResistor,
            },
        }
        modInstances.push(mod);
    }
}

/* Default version of function call + Digital Configuration */
function pushGPIOConfigInst(inst, modInstances, pinmuxCondition, resourceName, pinName, pinDisplayName, direction) {
    pushGPIOConfigInstAll(inst, modInstances, pinmuxCondition, resourceName, pinName, pinDisplayName, direction, false, false, "Digital", false);
}
/* Default version of function call + Digital Configuration (Alternate IOMUX naming order) */
function pushGPIOConfigInstAlt(inst, modInstances, pinmuxCondition, resourceName, pinName, pinDisplayName, direction) {
    pushGPIOConfigInstAll(inst, modInstances, pinmuxCondition, resourceName, pinName, pinDisplayName, direction, false, false, "Digital", true);
}
/* Add GPIO config with hidden output inversion + Digital Configuration */
function pushGPIOConfigInstHideOutInv(inst, modInstances, pinmuxCondition, resourceName, pinName, pinDisplayName, direction) {
    pushGPIOConfigInstAll(inst, modInstances, pinmuxCondition, resourceName, pinName, pinDisplayName, direction, true, false, "Digital", false);
}
/* Add GPIO config with only internal resistor configurable + Analog Configuration */
function pushGPIOConfigInstOnlyIntRes(inst, modInstances, pinmuxCondition, resourceName, pinName, pinDisplayName, direction) {
    pushGPIOConfigInstAll(inst, modInstances, pinmuxCondition, resourceName, pinName, pinDisplayName, direction, false, true, "Analog", false);
}

function getGPIOConfigCode(inst) {
    let returnString = "";
    let initIOMux = "";
    // consolidate information from the different GPIOs that should come together
    let pinMod = system.modules["/drivers/gpio/v0/gpioPinConfig"];
    let pinstances = [];
    if (pinMod) {
        pinstances = pinMod.$instances;
    }

    let pinGroups = { GPIO0: { Outs: [], Ins: [] }, GPIO1: { Outs: [], Ins: [] }, GPIO2: { Outs: [], Ins: [] }, GPIO3: { Outs: [], Ins: [] }};
    for (let pinst of pinstances) {
        if (pinst.$ownedBy.$name == inst.$name) {
            /* For Analog peripherals, only generate code for internal resistor */
            if (pinst.passedPeripheralType == "Analog") {
                if (pinst.enableConfig) {
                    returnString += "\n\t" + "DL_GPIO_set" + pinst.passedPeripheralType + "InternalResistor(" + pinst.passedPinName + ", DL_GPIO_RESISTOR_" + pinst.internalResistor + ");"
                }
            }
            /* For digital peripherals, generated code depends on options configured */
            else {
                if (pinst.enableConfig) {
                    let ioMuxName = pinst.passedPinName;
                    try {
                        let port = "GPIOA";
                        port = getGPIOPort(inst.peripheral[pinst.passedResourceName].$solution.devicePinName);

                        // pin specific stuff
                        if (pinst.direction == "OUTPUT") {
                            /* Special case: output inversion default to false if disabled */
                            let outputInvert = ((pinst.invert == "ENABLE") && !pinst.hideOutputInversion) ? "ENABLE" : "DISABLE";
                            if (outputInvert === "ENABLE" || pinst.driveStrength === "HIGH" ||
                                pinst.hiZ === "ENABLE" || pinst.internalResistor !== "NONE") {
                                initIOMux = "DL_GPIO_initPeripheralOutputFunctionFeatures(" +
                                    "\n\t\t " + ioMuxName + ", " + ioMuxName + "_FUNC" +
                                    ",\n\t\t DL_GPIO_INVERSION_" + outputInvert +
                                    ", DL_GPIO_RESISTOR_" + pinst.internalResistor +
                                    ",\n\t\t DL_GPIO_DRIVE_STRENGTH_" + pinst.driveStrength +
                                    ", DL_GPIO_HIZ_" + pinst.hiZ + ");";
                            } else {
                                initIOMux = "DL_GPIO_initPeripheralOutputFunction(" +
                                    "\n\t\t " + ioMuxName + ", " + ioMuxName + "_FUNC);";
                            }
                        } else {
                            // input
                            if (pinst.wakeupLogic === "DISABLE" && pinst.internalResistor === "NONE" &&
                                pinst.hysteresisControl === "ENABLE" && pinst.invert === "DISABLE") {
                                initIOMux = "DL_GPIO_initPeripheralInputFunction(" +
                                    "\n\t\t " + ioMuxName + ", " + ioMuxName + "_FUNC);";
                            } else {
                                initIOMux = "DL_GPIO_initPeripheralInputFunctionFeatures(" +
                                    "\n\t\t " + ioMuxName + ", " + ioMuxName + "_FUNC" +
                                    ",\n\t\t DL_GPIO_INVERSION_" + pinst.invert +
                                    ", DL_GPIO_RESISTOR_" + pinst.internalResistor +
                                    ", DL_GPIO_WAKEUP_" + pinst.wakeupLogic + ");";
                            }
                        }
                        // create pin groups for lower/upper functions
                        if (pinst.direction === "OUTPUT") {
                            pinGroups[port].Outs.push(pinst);
                        } else {
                            pinGroups[port].Ins.push(pinst);
                        }
                    } catch (e) {
                        // do nothing
                    }

                    returnString += "\n\t" + initIOMux;


                } // if(pinst.enableConfig)
            }
        } // if(pin.$ownedBy.$name == inst.$name)

    } // for let pin in pinstances
    return returnString;
}

function getHalPinmuxCode(inst, pins)
{
    let lines = [];
    let configuredPinmux = getGPIOConfigCode(inst).trimStart();

    lines.push(`\t/* ${inst.$name} PinMux Configuration */\n`);

    /* Generate custom pin settings first; the generator emits only enabled configurations. */
    if (configuredPinmux.length > 0) {
        lines.push("\t" + configuredPinmux + "\n");
    }

    /* Generate the default pinmux operation for every pin without custom settings. */
    for (const pin of pins) {
        if ((pin.config === undefined) || !pin.config.enableConfig) {
            let pinDefine = `GPIO_${pin.instanceName}_IOMUX_${pin.pinName}`;
            if (pin.openDrain) {
                /* Open-drain pin configuration (e.g. I2C SDA/SCL, or any peripheral requiring
                 * open-drain output): match the legacy drivers/i2c/v0/i2c.syscfg.js code
                 * generation exactly, using the Features variant with every feature disabled,
                 * plus an unconditional enableHiZ() call. */
                let fnName = (pin.direction === "OUTPUT") ?
                    "initPeripheralOutputFunctionFeatures" : "initPeripheralInputFunctionFeatures";
                let featureArgs = (pin.direction === "OUTPUT") ?
                    "DL_GPIO_INVERSION_DISABLE, DL_GPIO_RESISTOR_NONE,\n" +
                    "        DL_GPIO_DRIVE_STRENGTH_LOW, DL_GPIO_HIZ_DISABLE" :
                    "DL_GPIO_INVERSION_DISABLE,\n" +
                    "        DL_GPIO_RESISTOR_NONE, DL_GPIO_WAKEUP_DISABLE";
                lines.push(`    DL_GPIO_${fnName}(${pinDefine},\n        ${pinDefine}_FUNC, ${featureArgs});\n`);
            }
            else {
                let fnName = (pin.direction === "OUTPUT") ?
                    "initPeripheralOutputFunction" : "initPeripheralInputFunction";
                lines.push(`    DL_GPIO_${fnName}(${pinDefine}, ${pinDefine}_FUNC);\n`);
            }
        }
    }

    /* Open-drain signals need Hi-Z enabled unconditionally, regardless of custom pin configuration,
     * matching the legacy drivers/i2c/v0/i2c.syscfg.js module's DL_GPIO_enableHiZ() calls. */
    for (const pin of pins) {
        if (pin.openDrain) {
            let pinDefine = `GPIO_${pin.instanceName}_IOMUX_${pin.pinName}`;
            lines.push(`    DL_GPIO_enableHiZ(${pinDefine});\n`);
        }
    }

    return lines.join("");
}

function getHalPinmuxDefines(pins)
{
    let lines = [];

    for (const pin of pins) {
        let pinCM = pin.solution.devicePinName;
        let periphPin = pin.solution.peripheralPinName;
        let pinDefine = `GPIO_${pin.instanceName}_IOMUX_${pin.pinName}`;
        lines.push(`#define ${pinDefine}        (IOMUX_PINCM_${pinCM})`);
        lines.push(`#define ${pinDefine}_FUNC   (IOMUX_${pinCM}_${periphPin})`);
        lines.push(`#define ${pinDefine}_PORT   (${getGPIOPort(pinCM)})`);
        lines.push(`#define ${pinDefine}_PIN    (DL_GPIO_PIN_${getGPIONumber(pinCM)})`);
    }

    return lines.join("\n");
}

function getAnalogPinName(pin) {
    let aioList = {
        "AIN0" : "A0_10/HFCLKIN/X1",
        "AIN1" : "A1_10/CMP2_HN0/X2",
        "AIN2" : "A0_6/A1_6/CMP2_HN1",
        "AIN3" : "A0_7/A1_7/CMP2_HP1/CMP2_LP1",
        "AIN4" : "A0_8/A1_8",
        "AIN5" : "A0_9/A1_9/PGA2_P1/PGA0_P0/PGA1_P0",
        "AIN6" : "A0_1/A1_1/CMP0_HN0/CMP2_HP0/CMP2_LP0",
        "AIN7" : "A0_2/A1_2/CMP0_HP1/CMP0_LP1/PGA0_P1/PGA1_M0/PGA2_P2",
        "AIN8" : "A0_3/A2_25/CMP1_HN0/PGA0_OUT",
        "AIN9" : "A0_4/A2_21/CMP1_HP0/CMP1_LP0/PGA0_M0/PGA0_P2/PGA2_M0",
        "AIN10": "A1_17/A2_18/CMP2_DACL/CMP0_HN1/TESTANA0",
        "AIN11": "A1_13/A2_19/CMP1_HN1/PGA1_M1/TESTANA1/PGA0_M6/PGA2_M6",
        "AIN12": "A0_17/A1_3/A2_26/CMP3_DACL/PGA1_OUT/ADCINCAL0",
        "AIN13": "A1_4/A2_22/CMP1_HP1/CMP1_LP1/PGA0_P3/PGA1_P1",
        "AIN14": "A1_5/A2_23",
        "AIN15": "A1_11/A2_24/PGA0_M1/PGA1_M2/PGA2_M7",
        "AIN16": "A0_15/A2_12/CMP3_HP1/CMP3_LP1/PGA1_P2/PGA2_P3",
        "AIN17": "A0_12/A2_1/CMP0_HP0/CMP0_LP0/PGA1_M3/PGA2_OUT",
        "AIN18": "A1_12/CMP3_HN0/CMP3_LN0/PGA2_M1",
        "AIN19": "A2_4/CMP3_HP0/CMP3_LP0",
        "AIN20": "A0_23/A1_23/A2_6/CMP3_HN1/CMP3_LN1",
        "AIN21": "A2_2/CMP3_HP2/CMP3_LP2",
        "AIN22": "A0_16/A1_16/A2_14",
        "AIN23": "A0_24/A1_24/A2_15",
        "AIN24": "A0_25/A1_25/A2_16",
        "AIN25": "A2_3",
        "AIN26": "A0_18",
        "AIN27": "A0_19/CMP3_HP3/CMP3_LP3",
        "AIN28": "A2_17/CMP0_LN1/PGA2_M2/PGA0_M2/PGA1_M6",
        "AIN29": "A0_14/A1_14/CMP1_HP2/CMP1_LP2/PGA0_P4/PGA2_P0",
        "AIN30": "A0_11/A2_30/CMP2_LN1/PGA1_P3/PGA0_P7",
        "AIN31": "A2_5/CMP0_HP2/CMP0_LP2/PGA0_P5/PGA1_P4/PGA2_P4",
        "AIN32": "A0_5/A2_27/CMP2_HP3/CMP2_LP3/PGA1_P5/PGA2_P5",
        "AIN33": "A1_15/A2_28/CMP1_LN1/PGA2_M3/PGA0_M7/PGA1_M7",
        "AIN34": "A0_21/A1_21/PGA0_M3",
        "AIN35": "A0_22/A1_22/PGA1_P6/PGA2_P7",
        "AIN36": "A0_26/A1_26/A2_7/CMP1_LN0",
        "AIN37": "A0_27/A1_27/A2_8/CMP1_HP3/CMP1_LP3/PGA0_P6/PGA1_P8/PGA2_P8",
        "AIN38": "A0_28/A1_28/A2_9/CMP0_HP3/CMP0_LP3/PGA2_P6/PGA0_P8",
        "AIN39": "A0_29/A1_29/A2_10/CMP0_LN0",
        "AIN40": "A0_30/A1_30/A2_11/CMP2_HP2/CMP2_LP2/PGA1_P7",
        "AIN41": "A2_29/CMP2_LN0",
        "AIN42": "A1_18",
        "AIN43": "A1_19",
    }
    let specialPins = {
        "A0_0"     : "VREFLO",
        "A1_0"     : "VREFLO",
        "A2_0"     : "VREFLO",
        "A0_13"    : "TempSensor",
        "A3_13"    : "TempSensor",
        "A0_20"    : "InternalTest",
        "A1_20"    : "InternalTest",
        "A2_20"    : "InternalTest",
        "A0_31"    : "PGA0_OUT_INT",
        "A1_31"    : "PGA1_OUT_INT",
        "A2_31"    : "PGA2_OUT_INT",
        "CMP0_HP5" : "TempSensor",
        "CMP0_HP6" : "0.9*VREFHI",
        "CMP0_LP6" : "0.9*VREFHI"
    }
    if(pin in specialPins) {
        return {name: specialPins[pin]}
    }
    else
    {
        for (let i in aioList) {
            if (aioList[i].split("/").includes(pin)) {
                //AIN pins are only connected to 1 GPIO. Pick the first option
                var gpioName = system.deviceData.peripherals.ANALOG.peripheralPins["ANALOG_"+i].pinMappings[0]?.designSignalName
                if(gpioName)
                    return {name: gpioName, interface: i};
            }
        }
    }
    return undefined
}

function getAnalogPinmuxReqs(aioList)
{
    let resources = []

    for(let aio of aioList) {
        if(aio?.interface) {
            // Remove duplicates
            if(resources.map(x=>x.name).includes(aio.interface)) {
                continue;
            }
            resources.push({
                name        : aio.interface,
                displayName : aio.interface + " (" + aio.name + ")",
                canShareWith: aio.interface
            });
        }
    }

    if(resources.length == 0) return []

    let analog = {
        name          : "peripheral",
        displayName   : "ANALOG Peripheral",
        interfaceName : "ANALOG",
        canShareWith  : "ANALOG",

        resources     : resources,
    };
    return [analog]
}

function getAllocatedAnalogPins()
{
    let pinList = []
    // Parse through all modules and find those which uses ANALOG peripheral
    for (let i in system.modules) {
        let mod = system.modules[i]
        for(let inst of mod.$instances) {
            if(inst.peripheral?.$interface.name == "ANALOG") {
                let interfaceNames = Object.keys(inst.peripheral).filter(x=>!x.startsWith("$"))
                for (let i of interfaceNames) {
                    if(inst.peripheral[i].$solution) {
                        pinList.push(inst.peripheral[i].$solution.devicePinName)
                    }
                }
            }
        }
    }
    return [...new Set(pinList)] //remove duplicates
}

/* LIN mode is supported only on few Unicomm instances. Create filter to be used
   in module pinmux Requirements so that only those instances are listed. */
function linInstanceFilter(peripheral)
{
    let supportedUCInstances = ["UC2", "UC5"];
    let found = supportedUCInstances.find(
        function(str) {
            return str == peripheral.name;
        }
    );
    return found;
}

/* SPI mode is not supported on few Unicomm instances. Create filter to be used
   in module pinmux Requirements so that unsupported instances are not listed. */
function spiInstanceFilter(peripheral)
{
    let unsupportedUCInstances = ["UC2", "UC5"];
    let found = unsupportedUCInstances.find(
        function(str) {
            return str == peripheral.name;
        }
    );
    return !found;
}

const InterruptPriorityOptions = [
    { name: "DEFAULT", displayName: "Default"},
    { name: "0",       displayName: "Level 0 - Highest"},
    { name: "1",       displayName: "Level 1"},
    { name: "2",       displayName: "Level 2"},
    { name: "3",       displayName: "Level 3"},
    { name: "4",       displayName: "Level 4"},
    { name: "5",       displayName: "Level 5"},
    { name: "6",       displayName: "Level 6"},
    { name: "7",       displayName: "Level 7"},
    { name: "8",       displayName: "Level 8"},
    { name: "9",       displayName: "Level 9"},
    { name: "10",      displayName: "Level 10"},
    { name: "11",      displayName: "Level 11"},
    { name: "12",      displayName: "Level 12"},
    { name: "13",      displayName: "Level 13"},
    { name: "14",      displayName: "Level 14"},
    { name: "15",      displayName: "Level 15 - Lowest"},
];

function getDmaInstancesList()
{
    return [{name: "DMA0", channelCount: 12, fullChannelCount: 6}];
}

function getHwRegsPtr(inst)
{
    return inst.peripheral.$solution.peripheralName + "_INST_PTR";
}

let deviceFamilyCommon = {
    getModuleKeys,
    getGpioList,
    getMCLKFreq,
    getLFCLKFreq,
    getBUSCLKFreq,
    getAnalogPinName,
    getAnalogPinmuxReqs,
    getAllocatedAnalogPins,
    getGPIOPortMultiPad,
    getGPIONumberMultiPad,
    getGPIOPort,
    getGPIONumber,
    getGPIOGroupConfig,
    pushGPIOConfigInst,
    pushGPIOConfigInstAlt,
    pushGPIOConfigInstHideOutInv,
    pushGPIOConfigInstOnlyIntRes,
    getGPIOConfigCode,
    getHalPinmuxCode,
    getHalPinmuxDefines,
    linInstanceFilter,
    spiInstanceFilter,
    InterruptPriorityOptions,
    getDmaInstancesList,
    getHwRegsPtr,
};

function extend(common)
{
    return Object.assign({}, common, deviceFamilyCommon);
}
exports = {
    extend: extend
}