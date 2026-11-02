/*
 *  ======== I2C_UNICOMM.syscfg.js ========
 */

"use strict";

/*  ======== getConfig ========
 *  Returns the Unicomm-specific config fields for the I2C HAL module.
 *
 *  param common     - common.syscfg.js helper module
 *  param deviceName - SoC name, used to load the device-specific driverlib SysConfig metadata
 *  param halMetaFile - device-specific HAL metadata script (unused by this IP)
 */
function getConfig(common, deviceName, halMetaFile)
{
    let driverlibMetaFile = system.getScript("/driverlib/device_driverlib_peripherals/" +
                                             deviceName + "/dl_unicommi2ct.js");

    /* These two fields just show the I2C Target's clock settings in the SysConfig UI.
     * They are greyed out (read-only) because the HAL code always uses a fixed clock
     * source and divider for the Target role - the values shown here match exactly
     * what the HAL uses, so nothing is hidden from the user, it's just not editable yet. */

    /* Named "TargetClkSrc" instead of "ClkSrc" to avoid a naming clash: the Controller
     * side already has a field called "ClkSrc", and SysConfig requires every field name
     * to be unique for a given I2C instance. */
    let targetClkConfig = [
        {
            name: "TargetClkSrc",
            displayName: "Clock Source",
            description: "I2C Target peripheral clock source (fixed, informational only)",
            longDescription: `Shows the clock source used by DL_I2CT_ClockConfig.clockSel.
This field is read-only/greyed-out: the I2C Target HAL always hard-codes this clock
source and does not consume this SysConfig value. It is informational only, reflecting
the current fixed HAL behavior, and is not yet user-configurable.`,
            default: driverlibMetaFile.DL_I2CT_CLOCK[0].name,
            options: driverlibMetaFile.DL_I2CT_CLOCK,
            readOnly: true
        },
        {
            name: "DivideRatio",
            displayName: "Clock Divide Ratio",
            description: "Hardware clock pre-divider applied to the selected clock source (fixed, informational only)",
            longDescription: `Shows the divide ratio used by DL_I2CT_ClockConfig.divideRatio.
This field is read-only/greyed-out: the I2C Target HAL always hard-codes this divide
ratio and does not consume this SysConfig value. It is informational only, reflecting
the current fixed HAL behavior, and is not yet user-configurable.`,
            default: driverlibMetaFile.DL_I2CT_CLOCK_DIVIDE[0].name,
            options: driverlibMetaFile.DL_I2CT_CLOCK_DIVIDE,
            readOnly: true
        }
    ];

    return {
        controllerConfig: [],
        controllerConfigClk: [],
        controllerAdvanceConfig: [],
        targetConfig: [...targetClkConfig],
        targetClkConfig: targetClkConfig,
        targetAdvanceConfig: [],
    };
}

exports = { getConfig };
