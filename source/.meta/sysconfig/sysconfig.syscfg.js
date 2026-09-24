const templates = [
    {
        "name": "/sysconfig/templates/ti_sdk_sysconfig.h.xdt",
        "outputPath": "ti_sdk_sysconfig.h",
        "alwaysRun": true
    },
    {
        "name": "/sysconfig/templates/ti_sdk_sysconfig.c.xdt",
        "outputPath": "ti_sdk_sysconfig.c",
        "alwaysRun": true
    },
];

exports = {
    displayName: "System Configuration",
    templates: templates,
}
