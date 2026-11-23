

var device = system.deviceData.device

var AM13E230x_bc =
        [
            { instName: "EXCLKSRC", pinName: "SYSPLLCLK0", name: "SYSPLLCLK0_to_EXCLKSRC" },
            { instName: "EXCLKSRC", pinName: "SYSPLLCLK1", name: "SYSPLLCLK1_to_EXCLKSRC" },
            { instName: "EXCLKSRC", pinName: "MCLKDIV4", name: "MCLKDIV4_to_EXCLKSRC" },
            { instName: "EXCLKSRC", pinName: "HFCLK", name: "HFCLK_to_EXCLKSRC" },
            { instName: "EXCLKSRC", pinName: "SYSOSC", name: "SYSOSCCLK_to_EXCLKSRC" },
            { instName: "EXCLKSRC", pinName: "LFCLK", name: "LFCLK_to_EXCLKSRC" },
        ]

exports =
{
    AM13E230x_bc : AM13E230x_bc
}