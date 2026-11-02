

var device = system.deviceData.device

var AM13E230x_bc =
        [
            { instName: "EXCLKSRC", pinName: "SYSPLLCLK0", name: "EXCLKSRC_to_SYSPLLCLK0" },
            { instName: "EXCLKSRC", pinName: "SYSPLLCLK1", name: "EXCLKSRC_to_SYSPLLCLK1" },
            { instName: "EXCLKSRC", pinName: "MCLKDIV4", name: "EXCLKSRC_to_MCLKDIV4" },
            { instName: "EXCLKSRC", pinName: "HFCLK", name: "EXCLKSRC_to_HFCLK" },
            { instName: "EXCLKSRC", pinName: "SYSOSC", name: "EXCLKSRC_to_SYSOSCCLK" },
            { instName: "EXCLKSRC", pinName: "LFCLK", name: "EXCLKSRC_to_LFCLK" },
        ]

exports =
{
    AM13E230x_bc : AM13E230x_bc
}