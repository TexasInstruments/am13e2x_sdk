/*
 *  ======== export.syscfg.js ========
 */

"use strict";

let base = {
    displayName: "EXPORT",
    description: "Export SysConfig parameters to JSON",
    longDescription: `When this module is added to the project, the SysConfig tool will \
generate a **syscfg_all_params.json** file containing all configuration parameters for the \
project. Remove this module to disable JSON export.`,

    moduleStatic: {
        config: [],
    },

    templates: {
        /* trigger generation of syscfg_all_params.json */
        "/drivers/templates/syscfg_all_params.json.xdt": true,
    }
};

exports = base;
