/*
 *  ======== I2C_DWC.syscfg.js ========
 */

"use strict";

function getConfig(common, DEVICE_NAME, halMetaFile)
{
    let controllerConfig = [];

    let controllerAdvanceConfig = [];

    controllerConfig.push({
        name: "ControllerCode",
        displayName: "Controller Code",
        description: "3-bit Controller code of the High Speed Controller",
        longDescription: `Should not be used for target device addressing or other purposes.`,
        hidden: true,
        displayFormat: "hex",
        isInteger: true,
        range: [0, 0x7],
        default: 0
    });

    let targetConfig = [];

    let targetAdvanceConfig = [];

    targetConfig.push({
        name: "TargetSpeed",
        displayName: "Speed",
        description: "I2C bus speed used when operating as Target",
        default: halMetaFile.I2c_Hal_SpeedType[0].name,
        options: halMetaFile.I2c_Hal_SpeedType
    });

    targetConfig.push({
        name: "AddressingMode",
        displayName: "Addressing Mode",
        default: halMetaFile.I2c_Hal_AddressingModeType[0].name,
        options: halMetaFile.I2c_Hal_AddressingModeType
    });

    return {
        controllerConfig: controllerConfig,
        controllerConfigClk: [],
        controllerAdvanceConfig: controllerAdvanceConfig,
        targetConfig: targetConfig,
        targetAdvanceConfig: targetAdvanceConfig,
    };
}

/*  ======== updateVisibility ========
 *  Adjusts visibility of IP-specific fields that depend on more than the
 *  Controller/Target group visibility alone.
 *
 *  param inst - a fully configured module instance
 *  param ui   - object holding the visibility state of each config
 */
function updateVisibility(inst, ui)
{
    let isController = (inst.OperationMode === "CONTROLLER");

    ui.ControllerCode.hidden = !isController || (inst.ControllerSpeed !== "I2C_HAL_SPEED_HIGH_SPEED");
}

/*  ======== validate ========
 *  Validates the I2C target own address against the maximum address
 *  supported by the selected addressing mode.
 *
 *  param inst       - a fully configured module instance
 *  param validation - object holding the results of the validation
 */
function validate(inst, validation)
{
    if (inst.OperationMode === "TARGET")
    {
        let maxAddress = (inst.AddressingMode === "I2C_HAL_ADDRESSING_MODE_7BIT") ? 0x7F : 0x3FF;
        if (inst.OwnAddress > maxAddress)
        {
            validation.logError(
                `Own Address exceeds the maximum value of 0x${maxAddress.toString(16).toUpperCase()} ` +
                `supported by the selected Addressing Mode`,
                inst, "OwnAddress");
        }
    }
}

exports = { getConfig, updateVisibility, validate };
