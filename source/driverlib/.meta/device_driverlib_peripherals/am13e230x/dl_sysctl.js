// This file is AUTO GENERATED, DO NOT EDIT manually
/* beautify ignore:start */
let DL_SYSCTL_RESET = [
    {name: "DL_SYSCTL_RESET_SYS", displayName: "Issue a SYSRST (CPU plus peripherals only)"},
    {name: "DL_SYSCTL_RESET_BOOT", displayName: "Issue a BOOTRST (CPU, peripherals, and boot configuration routine)"},
    {name: "DL_SYSCTL_RESET_BOOTLOADERENTRY", displayName: "Issue a SYSRST and enter the boot strap loader (BSL)"},
    {name: "DL_SYSCTL_RESET_POR", displayName: "Issue a power-on reset (POR)"},
    {name: "DL_SYSCTL_RESET_BOOTLOADEREXIT", displayName: "Issue a SYSRST and exit the boot strap loader (BSL)"},
]
let DL_SYSCTL_RESET_CAUSE = [
    {name: "DL_SYSCTL_RESET_CAUSE_NORST", displayName: "No reset since last read"},
    {name: "DL_SYSCTL_RESET_CAUSE_PORHWFAIL", displayName: "POR- violation, SHUTDNSTOREx or PMU trim parity fault"},
    {name: "DL_SYSCTL_RESET_CAUSE_POREXNRST", displayName: "NRST triggered POR (>1s hold)"},
    {name: "DL_SYSCTL_RESET_CAUSE_PORSW", displayName: "Software triggered POR"},
    {name: "DL_SYSCTL_RESET_CAUSE_BORSUPPLY", displayName: "BOR0- violation"},
    {name: "DL_SYSCTL_RESET_CAUSE_BORWAKESHUTDN", displayName: "SHUTDOWN mode exit"},
    {name: "DL_SYSCTL_RESET_CAUSE_BOOTNONPMUPARITY", displayName: "Non-PMU trim parity fault"},
    {name: "DL_SYSCTL_RESET_CAUSE_BOOTCLKFAIL", displayName: "Fatal clock failure"},
    {name: "DL_SYSCTL_RESET_CAUSE_BOOTEXNRST", displayName: "NRST triggered BOOTRST (<1s hold)"},
    {name: "DL_SYSCTL_RESET_CAUSE_BOOTSW", displayName: "Software triggered BOOTRST"},
    {name: "DL_SYSCTL_RESET_CAUSE_BOOTWWDT0", displayName: "WWDT0 violation"},
    {name: "DL_SYSCTL_RESET_CAUSE_SYSBSLEXIT", displayName: "BSL exit"},
    {name: "DL_SYSCTL_RESET_CAUSE_SYSBSLENTRY", displayName: "BSL entry"},
    {name: "DL_SYSCTL_RESET_CAUSE_SYSFLASHECC", displayName: "Flash uncorrectable ECC error"},
    {name: "DL_SYSCTL_RESET_CAUSE_SYSCPULOCK", displayName: "CPULOCK violation"},
    {name: "DL_SYSCTL_RESET_CAUSE_SYSDBG", displayName: "Debug triggered SYSRST"},
    {name: "DL_SYSCTL_RESET_CAUSE_SYSSW", displayName: "Software triggered SYSRST"},
    {name: "DL_SYSCTL_RESET_CAUSE_CPUDBG", displayName: "Debug triggered CPURST"},
    {name: "DL_SYSCTL_RESET_CAUSE_CPUSW", displayName: "Software triggered CPURST"},
]
let DL_SYSCTL_IIDX = [
    {name: "DL_SYSCTL_IIDX_NO_INTR", displayName: "No interrupt pending"},
    {name: "DL_SYSCTL_IIDX_LFOSCGOOD", displayName: "LFOSCGOOD interrupt pending"},
    {name: "DL_SYSCTL_IIDX_ANACLKERR", displayName: "SYSCTL IIDX ANACLKERR"},
    {name: "DL_SYSCTL_IIDX_FLASHSEC", displayName: "SYSCTL IIDX FLASHSEC"},
    {name: "DL_SYSCTL_IIDX_SRAMSEC", displayName: "SYSCTL IIDX SRAMSEC"},
    {name: "DL_SYSCTL_IIDX_HFCLKGOOD", displayName: "SYSCTL IIDX HFCLKGOOD"},
    {name: "DL_SYSCTL_IIDX_SYSPLLGOOD", displayName: "SYSCTL IIDX SYSPLLGOOD"},
    {name: "DL_SYSCTL_IIDX_HSCLKGOOD", displayName: "SYSCTL IIDX HSCLKGOOD"},
]
let DL_SYSCTL_NMI_IIDX = [
    {name: "DL_SYSCTL_NMI_IIDX_NO_INTR", displayName: "No NMI pending"},
    {name: "DL_SYSCTL_NMI_IIDX_BORLVL", displayName: "Reserved"},
    {name: "DL_SYSCTL_NMI_IIDX_WWDT0", displayName: "SYSCTL NMI IIDX WWDT0"},
    {name: "DL_SYSCTL_NMI_IIDX_SECURITY", displayName: "SYSCTL NMI IIDX SECURITY"},
    {name: "DL_SYSCTL_NMI_IIDX_FLASHDED", displayName: "SYSCTL NMI IIDX FLASHDED"},
    {name: "DL_SYSCTL_NMI_IIDX_SRAMPAR", displayName: "SYSCTL NMI IIDX SRAMPAR"},
    {name: "DL_SYSCTL_NMI_IIDX_TMUROMPAR", displayName: "SYSCTL NMI IIDX TMUROMPAR"},
    {name: "DL_SYSCTL_NMI_IIDX_SYSMEMACC", displayName: "SYSCTL NMI IIDX SYSMEMACC"},
]
let DL_SYSCTL_PERIPH_POWER = [
    {name: "DL_SYSCTL_PWREN_EQEP0", displayName: "SYSCTL PWREN EQEP0"},
    {name: "DL_SYSCTL_PWREN_EQEP1", displayName: "SYSCTL PWREN EQEP1"},
    {name: "DL_SYSCTL_PWREN_EQEP2", displayName: "SYSCTL PWREN EQEP2"},
    {name: "DL_SYSCTL_PWREN_ECAP0", displayName: "SYSCTL PWREN ECAP0"},
    {name: "DL_SYSCTL_PWREN_ECAP1", displayName: "SYSCTL PWREN ECAP1"},
    {name: "DL_SYSCTL_PWREN_MCPWM0", displayName: "SYSCTL PWREN MCPWM0"},
    {name: "DL_SYSCTL_PWREN_MCPWM1", displayName: "SYSCTL PWREN MCPWM1"},
    {name: "DL_SYSCTL_PWREN_MCPWM2", displayName: "SYSCTL PWREN MCPWM2"},
    {name: "DL_SYSCTL_PWREN_MCPWM3", displayName: "SYSCTL PWREN MCPWM3"},
    {name: "DL_SYSCTL_PWREN_MCPWM4", displayName: "SYSCTL PWREN MCPWM4"},
    {name: "DL_SYSCTL_PWREN_CMPSS0", displayName: "SYSCTL PWREN CMPSS0"},
    {name: "DL_SYSCTL_PWREN_CMPSS1", displayName: "SYSCTL PWREN CMPSS1"},
    {name: "DL_SYSCTL_PWREN_CMPSS2", displayName: "SYSCTL PWREN CMPSS2"},
    {name: "DL_SYSCTL_PWREN_CMPSS3", displayName: "SYSCTL PWREN CMPSS3"},
    {name: "DL_SYSCTL_PWREN_XBAR", displayName: "SYSCTL PWREN XBAR"},
    {name: "DL_SYSCTL_PWREN_TINIE", displayName: "SYSCTL PWREN TINIE"},
    {name: "DL_SYSCTL_PWREN_PGA0", displayName: "SYSCTL PWREN PGA0"},
    {name: "DL_SYSCTL_PWREN_PGA1", displayName: "SYSCTL PWREN PGA1"},
    {name: "DL_SYSCTL_PWREN_PGA2", displayName: "SYSCTL PWREN PGA2"},
    {name: "DL_SYSCTL_PWREN_EPI", displayName: "SYSCTL PWREN EPI"},
]
let DL_SYSCTL_PERIPH_RESET = [
    {name: "DL_SYSCTL_RESET_EQEP0", displayName: "SYSCTL RESET EQEP0"},
    {name: "DL_SYSCTL_RESET_EQEP1", displayName: "SYSCTL RESET EQEP1"},
    {name: "DL_SYSCTL_RESET_EQEP2", displayName: "SYSCTL RESET EQEP2"},
    {name: "DL_SYSCTL_RESET_ECAP0", displayName: "SYSCTL RESET ECAP0"},
    {name: "DL_SYSCTL_RESET_ECAP1", displayName: "SYSCTL RESET ECAP1"},
    {name: "DL_SYSCTL_RESET_MCPWM0", displayName: "SYSCTL RESET MCPWM0"},
    {name: "DL_SYSCTL_RESET_MCPWM1", displayName: "SYSCTL RESET MCPWM1"},
    {name: "DL_SYSCTL_RESET_MCPWM2", displayName: "SYSCTL RESET MCPWM2"},
    {name: "DL_SYSCTL_RESET_MCPWM3", displayName: "SYSCTL RESET MCPWM3"},
    {name: "DL_SYSCTL_RESET_MCPWM4", displayName: "SYSCTL RESET MCPWM4"},
    {name: "DL_SYSCTL_RESET_CMPSS0", displayName: "SYSCTL RESET CMPSS0"},
    {name: "DL_SYSCTL_RESET_CMPSS1", displayName: "SYSCTL RESET CMPSS1"},
    {name: "DL_SYSCTL_RESET_CMPSS2", displayName: "SYSCTL RESET CMPSS2"},
    {name: "DL_SYSCTL_RESET_CMPSS3", displayName: "SYSCTL RESET CMPSS3"},
    {name: "DL_SYSCTL_RESET_XBAR", displayName: "SYSCTL RESET XBAR"},
    {name: "DL_SYSCTL_RESET_TINIE", displayName: "SYSCTL RESET TINIE"},
    {name: "DL_SYSCTL_RESET_PGA0", displayName: "SYSCTL RESET PGA0"},
    {name: "DL_SYSCTL_RESET_PGA1", displayName: "SYSCTL RESET PGA1"},
    {name: "DL_SYSCTL_RESET_PGA2", displayName: "SYSCTL RESET PGA2"},
    {name: "DL_SYSCTL_RESET_EPI", displayName: "SYSCTL RESET EPI"},
]
let DL_SYSCTL_SYSPLL_REF = [
    {name: "DL_SYSCTL_SYSPLL_REF_SYSOSC", displayName: "Use SYSOSC as input source for SYSPLL"},
    {name: "DL_SYSCTL_SYSPLL_REF_HFCLK", displayName: "Use HFCLK as input source for SYSPLL"},
]
let DL_SYSCTL_SYSPLL_PDIV = [
    {name: "DL_SYSCTL_SYSPLL_PDIV_1", displayName: "SYSPLLREF is not divided"},
    {name: "DL_SYSCTL_SYSPLL_PDIV_2", displayName: "SYSPLLREF is divided by 2"},
    {name: "DL_SYSCTL_SYSPLL_PDIV_4", displayName: "SYSPLLREF is divided by 4"},
    {name: "DL_SYSCTL_SYSPLL_PDIV_8", displayName: "SYSPLLREF is divided by 8"},
]
let DL_SYSCTL_SYSPLL_RDIVCLK1 = [
    {name: "DL_SYSCTL_SYSPLL_RDIVCLK1_DIV2", displayName: "SYSPLLCLK1 is divided by 2"},
    {name: "DL_SYSCTL_SYSPLL_RDIVCLK1_DIV4", displayName: "SYSPLLCLK1 is divided by 4"},
    {name: "DL_SYSCTL_SYSPLL_RDIVCLK1_DIV6", displayName: "SYSPLLCLK1 is divided by 6"},
    {name: "DL_SYSCTL_SYSPLL_RDIVCLK1_DIV8", displayName: "SYSPLLCLK1 is divided by 8"},
    {name: "DL_SYSCTL_SYSPLL_RDIVCLK1_DIV10", displayName: "SYSPLLCLK1 is divided by 10"},
    {name: "DL_SYSCTL_SYSPLL_RDIVCLK1_DIV12", displayName: "SYSPLLCLK1 is divided by 12"},
    {name: "DL_SYSCTL_SYSPLL_RDIVCLK1_DIV14", displayName: "SYSPLLCLK1 is divided by 14"},
    {name: "DL_SYSCTL_SYSPLL_RDIVCLK1_DIV16", displayName: "SYSPLLCLK1 is divided by 16"},
    {name: "DL_SYSCTL_SYSPLL_RDIVCLK1_DIV18", displayName: "SYSPLLCLK1 is divided by 18"},
    {name: "DL_SYSCTL_SYSPLL_RDIVCLK1_DIV20", displayName: "SYSPLLCLK1 is divided by 20"},
    {name: "DL_SYSCTL_SYSPLL_RDIVCLK1_DIV22", displayName: "SYSPLLCLK1 is divided by 22"},
    {name: "DL_SYSCTL_SYSPLL_RDIVCLK1_DIV24", displayName: "SYSPLLCLK1 is divided by 24"},
    {name: "DL_SYSCTL_SYSPLL_RDIVCLK1_DIV26", displayName: "SYSPLLCLK1 is divided by 26"},
    {name: "DL_SYSCTL_SYSPLL_RDIVCLK1_DIV28", displayName: "SYSPLLCLK1 is divided by 28"},
    {name: "DL_SYSCTL_SYSPLL_RDIVCLK1_DIV30", displayName: "SYSPLLCLK1 is divided by 30"},
    {name: "DL_SYSCTL_SYSPLL_RDIVCLK1_DIV32", displayName: "SYSPLLCLK1 is divided by 32"},
]
let DL_SYSCTL_SYSPLL_RDIVCLK0 = [
    {name: "DL_SYSCTL_SYSPLL_RDIVCLK0_DIV2", displayName: "SYSPLLCLK0 is divided by 2"},
    {name: "DL_SYSCTL_SYSPLL_RDIVCLK0_DIV4", displayName: "SYSPLLCLK0 is divided by 4"},
    {name: "DL_SYSCTL_SYSPLL_RDIVCLK0_DIV6", displayName: "SYSPLLCLK0 is divided by 6"},
    {name: "DL_SYSCTL_SYSPLL_RDIVCLK0_DIV8", displayName: "SYSPLLCLK0 is divided by 8"},
    {name: "DL_SYSCTL_SYSPLL_RDIVCLK0_DIV10", displayName: "SYSPLLCLK0 is divided by 10"},
    {name: "DL_SYSCTL_SYSPLL_RDIVCLK0_DIV12", displayName: "SYSPLLCLK0 is divided by 12"},
    {name: "DL_SYSCTL_SYSPLL_RDIVCLK0_DIV14", displayName: "SYSPLLCLK0 is divided by 14"},
    {name: "DL_SYSCTL_SYSPLL_RDIVCLK0_DIV16", displayName: "SYSPLLCLK0 is divided by 16"},
    {name: "DL_SYSCTL_SYSPLL_RDIVCLK0_DIV18", displayName: "SYSPLLCLK0 is divided by 18"},
    {name: "DL_SYSCTL_SYSPLL_RDIVCLK0_DIV20", displayName: "SYSPLLCLK0 is divided by 20"},
    {name: "DL_SYSCTL_SYSPLL_RDIVCLK0_DIV22", displayName: "SYSPLLCLK0 is divided by 22"},
    {name: "DL_SYSCTL_SYSPLL_RDIVCLK0_DIV24", displayName: "SYSPLLCLK0 is divided by 24"},
    {name: "DL_SYSCTL_SYSPLL_RDIVCLK0_DIV26", displayName: "SYSPLLCLK0 is divided by 26"},
    {name: "DL_SYSCTL_SYSPLL_RDIVCLK0_DIV28", displayName: "SYSPLLCLK0 is divided by 28"},
    {name: "DL_SYSCTL_SYSPLL_RDIVCLK0_DIV30", displayName: "SYSPLLCLK0 is divided by 30"},
    {name: "DL_SYSCTL_SYSPLL_RDIVCLK0_DIV32", displayName: "SYSPLLCLK0 is divided by 32"},
]
let DL_SYSCTL_SYSPLL_INPUT_FREQ = [
    {name: "DL_SYSCTL_SYSPLL_INPUT_FREQ_4_8_MHZ", displayName: "PLL feedback loop input clock frequency [4MHz, 8MHz)"},
    {name: "DL_SYSCTL_SYSPLL_INPUT_FREQ_8_16_MHZ", displayName: "PLL feedback loop input clock frequency [8MHz, 16MHz)"},
    {name: "DL_SYSCTL_SYSPLL_INPUT_FREQ_16_32_MHZ", displayName: "PLL feedback loop input clock frequency [16MHz, 32MHz)"},
    {name: "DL_SYSCTL_SYSPLL_INPUT_FREQ_32_48_MHZ", displayName: "PLL feedback loop input clock frequency [32MHz, 48MHz]"},
]
let DL_SYSCTL_ERROR_BEHAVIOR = [
    {name: "DL_SYSCTL_ERROR_BEHAVIOR_RESET", displayName: "The error event will trigger a SYSRST"},
    {name: "DL_SYSCTL_ERROR_BEHAVIOR_NMI", displayName: "The error event will trigger an NMI"},
]
let DL_SYSCTL_MCLK_DIV = [
    {name: "DL_SYSCTL_MCLK_DIV_1_DIV_1", displayName: "SYSCTL MCLK DIV 1 DIV 1"},
    {name: "DL_SYSCTL_MCLK_DIV_1_DIV_2", displayName: "SYSCTL MCLK DIV 1 DIV 2"},
    {name: "DL_SYSCTL_MCLK_DIV_1_DIV_4", displayName: "SYSCTL MCLK DIV 1 DIV 4"},
    {name: "DL_SYSCTL_MCLK_DIV_2_DIV_2", displayName: "SYSCTL MCLK DIV 2 DIV 2"},
    {name: "DL_SYSCTL_MCLK_DIV_2_DIV_4", displayName: "SYSCTL MCLK DIV 2 DIV 4"},
]
let DL_SYSCTL_HSCLK_SOURCE = [
    {name: "DL_SYSCTL_HSCLK_SOURCE_SYSPLL", displayName: "Use SYSPLL as input source for HSCLK"},
    {name: "DL_SYSCTL_HSCLK_SOURCE_HFCLK", displayName: "Use HFCLK as input source for HSCLK"},
]
let DL_SYSCTL_MCLK_SOURCE = [
    {name: "DL_SYSCTL_MCLK_SOURCE_SYSOSC", displayName: "Use System Oscillator (SYSOSC) as MCLK source (default after reset)"},
    {name: "DL_SYSCTL_MCLK_SOURCE_HSCLK", displayName: "Use High Speed Clock (HSCLK) as MCLK source (HFCLK, PLL,...)"},
]
let DL_SYSCTL_CANCLK_SOURCE = [
    {name: "DL_SYSCTL_CANCLK_SOURCE_HFCLK", displayName: "SYSCTL CANCLK SOURCE HFCLK"},
    {name: "DL_SYSCTL_CANCLK_SOURCE_SYSPLL", displayName: "SYSCTL CANCLK SOURCE SYSPLL"},
    {name: "DL_SYSCTL_CANCLK_SOURCE_SYSPLL_DIV2", displayName: "SYSCTL CANCLK SOURCE SYSPLL DIV2"},
    {name: "DL_SYSCTL_CANCLK_SOURCE_SYSPLL_DIV4", displayName: "SYSCTL CANCLK SOURCE SYSPLL DIV4"},
    {name: "DL_SYSCTL_CANCLK_SOURCE_SYSPLL_DIV6", displayName: "SYSCTL CANCLK SOURCE SYSPLL DIV6"},
    {name: "DL_SYSCTL_CANCLK_SOURCE_SYSPLL_DIV8", displayName: "SYSCTL CANCLK SOURCE SYSPLL DIV8"},
    {name: "DL_SYSCTL_CANCLK_SOURCE_SYSPLL_DIV10", displayName: "SYSCTL CANCLK SOURCE SYSPLL DIV10"},
    {name: "DL_SYSCTL_CANCLK_SOURCE_SYSPLL_DIV12", displayName: "SYSCTL CANCLK SOURCE SYSPLL DIV12"},
    {name: "DL_SYSCTL_CANCLK_SOURCE_SYSPLL_DIV14", displayName: "SYSCTL CANCLK SOURCE SYSPLL DIV14"},
    {name: "DL_SYSCTL_CANCLK_SOURCE_SYSPLL_DIV16", displayName: "SYSCTL CANCLK SOURCE SYSPLL DIV16"},
]
let DL_SYSCTL_CLK_OUT_SOURCE = [
    {name: "DL_SYSCTL_CLK_OUT_SOURCE_SYSOSC", displayName: "CLK_OUT is SYSOSC"},
    {name: "DL_SYSCTL_CLK_OUT_SOURCE_ULPCLK", displayName: "CLK_OUT is ULPCLK (EXCLKDIVEN must be enabled)"},
    {name: "DL_SYSCTL_CLK_OUT_SOURCE_LFCLK", displayName: "CLK_OUT is LFCLK"},
    {name: "DL_SYSCTL_CLK_OUT_SOURCE_MFPCLK", displayName: "CLK_OUT is MFPCLK (EXCLKDIVEN must be enabled)"},
    {name: "DL_SYSCTL_CLK_OUT_SOURCE_HFCLK", displayName: "CLK_OUT is HFCLK"},
    {name: "DL_SYSCTL_CLK_OUT_SOURCE_SYSPLLOUT1", displayName: "CLK_OUT is SYSPLLCLK1 (SYSPLLCLK1 must be <=48MHz)"},
]
let DL_SYSCTL_CLK_OUT_DIVIDE = [
    {name: "DL_SYSCTL_CLK_OUT_DIVIDE_DISABLE", displayName: "Disable the External Clock (CLK_OUT) output divider"},
    {name: "DL_SYSCTL_CLK_OUT_DIVIDE_2", displayName: "Divide External Clock (CLK_OUT) output by 2"},
    {name: "DL_SYSCTL_CLK_OUT_DIVIDE_4", displayName: "Divide External Clock (CLK_OUT) output by 4"},
    {name: "DL_SYSCTL_CLK_OUT_DIVIDE_6", displayName: "Divide External Clock (CLK_OUT) output by 6"},
    {name: "DL_SYSCTL_CLK_OUT_DIVIDE_8", displayName: "Divide External Clock (CLK_OUT) output by 8"},
    {name: "DL_SYSCTL_CLK_OUT_DIVIDE_10", displayName: "Divide External Clock (CLK_OUT) output by 10"},
    {name: "DL_SYSCTL_CLK_OUT_DIVIDE_12", displayName: "Divide External Clock (CLK_OUT) output by 12"},
    {name: "DL_SYSCTL_CLK_OUT_DIVIDE_14", displayName: "Divide External Clock (CLK_OUT) output by 14"},
    {name: "DL_SYSCTL_CLK_OUT_DIVIDE_16", displayName: "Divide External Clock (CLK_OUT) output by 16"},
]
let DL_SYSCTL_FCC_TRIG_TYPE = [
    {name: "DL_SYSCTL_FCC_TRIG_TYPE_RISE_RISE", displayName: "FCC trigger is rising-edge to rising-edge pulse"},
    {name: "DL_SYSCTL_FCC_TRIG_TYPE_LEVEL", displayName: "FCC trigger is active-high pulse level"},
]
let DL_SYSCTL_FCC_TRIG_SOURCE = [
    {name: "DL_SYSCTL_FCC_TRIG_SOURCE_EXTPIN", displayName: "FCC trigger is the external pin"},
    {name: "DL_SYSCTL_FCC_TRIG_SOURCE_LFCLK", displayName: "FCC trigger is the LFCLK"},
]
let DL_SYSCTL_FCC_CLOCK_SOURCE = [
    {name: "DL_SYSCTL_FCC_CLOCK_SOURCE_MCLKBY4", displayName: "FCC clock is MCLK/4"},
    {name: "DL_SYSCTL_FCC_CLOCK_SOURCE_SYSOSC", displayName: "FCC clock is SYSOSC"},
    {name: "DL_SYSCTL_FCC_CLOCK_SOURCE_HFCLK", displayName: "FCC clock is HFCLK"},
    {name: "DL_SYSCTL_FCC_CLOCK_SOURCE_EXTCLK", displayName: "FCC clock is the CLK_OUT selection"},
    {name: "DL_SYSCTL_FCC_CLOCK_SOURCE_SYSPLLCLK0", displayName: "FCC clock is SYSPLLCLK0"},
    {name: "DL_SYSCTL_FCC_CLOCK_SOURCE_SYSPLLCLK1", displayName: "FCC clock is SYSPLLCLK1"},
    {name: "DL_SYSCTL_FCC_CLOCK_SOURCE_FCCIN", displayName: "FCC clock is the FCCIN external input"},
]
let DL_SYSCTL_FCC_TRIG_CNT = [
    {name: "DL_SYSCTL_FCC_TRIG_CNT_01", displayName: "1 monitoring period"},
    {name: "DL_SYSCTL_FCC_TRIG_CNT_02", displayName: "2 monitoring period"},
    {name: "DL_SYSCTL_FCC_TRIG_CNT_03", displayName: "3 monitoring period"},
    {name: "DL_SYSCTL_FCC_TRIG_CNT_04", displayName: "4 monitoring period"},
    {name: "DL_SYSCTL_FCC_TRIG_CNT_05", displayName: "5 monitoring period"},
    {name: "DL_SYSCTL_FCC_TRIG_CNT_06", displayName: "6 monitoring period"},
    {name: "DL_SYSCTL_FCC_TRIG_CNT_07", displayName: "7 monitoring period"},
    {name: "DL_SYSCTL_FCC_TRIG_CNT_08", displayName: "8 monitoring period"},
    {name: "DL_SYSCTL_FCC_TRIG_CNT_09", displayName: "9 monitoring period"},
    {name: "DL_SYSCTL_FCC_TRIG_CNT_10", displayName: "10 monitoring period"},
    {name: "DL_SYSCTL_FCC_TRIG_CNT_11", displayName: "11 monitoring period"},
    {name: "DL_SYSCTL_FCC_TRIG_CNT_12", displayName: "12 monitoring period"},
    {name: "DL_SYSCTL_FCC_TRIG_CNT_13", displayName: "13 monitoring period"},
    {name: "DL_SYSCTL_FCC_TRIG_CNT_14", displayName: "14 monitoring period"},
    {name: "DL_SYSCTL_FCC_TRIG_CNT_15", displayName: "15 monitoring period"},
    {name: "DL_SYSCTL_FCC_TRIG_CNT_16", displayName: "16 monitoring period"},
    {name: "DL_SYSCTL_FCC_TRIG_CNT_17", displayName: "17 monitoring period"},
    {name: "DL_SYSCTL_FCC_TRIG_CNT_18", displayName: "18 monitoring period"},
    {name: "DL_SYSCTL_FCC_TRIG_CNT_19", displayName: "19 monitoring period"},
    {name: "DL_SYSCTL_FCC_TRIG_CNT_20", displayName: "20 monitoring period"},
    {name: "DL_SYSCTL_FCC_TRIG_CNT_21", displayName: "21 monitoring period"},
    {name: "DL_SYSCTL_FCC_TRIG_CNT_22", displayName: "22 monitoring period"},
    {name: "DL_SYSCTL_FCC_TRIG_CNT_23", displayName: "23 monitoring period"},
    {name: "DL_SYSCTL_FCC_TRIG_CNT_24", displayName: "24 monitoring period"},
    {name: "DL_SYSCTL_FCC_TRIG_CNT_25", displayName: "25 monitoring period"},
    {name: "DL_SYSCTL_FCC_TRIG_CNT_26", displayName: "26 monitoring period"},
    {name: "DL_SYSCTL_FCC_TRIG_CNT_27", displayName: "27 monitoring period"},
    {name: "DL_SYSCTL_FCC_TRIG_CNT_28", displayName: "28 monitoring period"},
    {name: "DL_SYSCTL_FCC_TRIG_CNT_29", displayName: "29 monitoring period"},
    {name: "DL_SYSCTL_FCC_TRIG_CNT_30", displayName: "30 monitoring period"},
    {name: "DL_SYSCTL_FCC_TRIG_CNT_31", displayName: "31 monitoring period"},
    {name: "DL_SYSCTL_FCC_TRIG_CNT_32", displayName: "32 monitoring period"},
]
let DL_SYSCTL_POWER_POLICY_STANDBY = [
    {name: "DL_SYSCTL_POWER_POLICY_STANDBY_NOT_ENABLED", displayName: "STANDBY power policy is not enabled"},
    {name: "DL_SYSCTL_POWER_POLICY_STANDBY0", displayName: "Enable the STANDBY0 power mode policy"},
    {name: "DL_SYSCTL_POWER_POLICY_STANDBY1", displayName: "Enable the STANDBY1 power mode policy"},
]
let DL_SYSCTL_SHUTDOWN_STORAGE_BYTE = [
    {name: "DL_SYSCTL_SHUTDOWN_STORAGE_BYTE_0", displayName: "Shutdown Storage Byte 0"},
    {name: "DL_SYSCTL_SHUTDOWN_STORAGE_BYTE_1", displayName: "Shutdown Storage Byte 1"},
    {name: "DL_SYSCTL_SHUTDOWN_STORAGE_BYTE_2", displayName: "Shutdown Storage Byte 2"},
    {name: "DL_SYSCTL_SHUTDOWN_STORAGE_BYTE_3", displayName: "Shutdown Storage Byte 3"},
]
let DL_SYSCTL_PLL_DIVIDER = [
    {name: "DL_SYSCTL_PLL_DIVIDER_DIV2", displayName: "SYSCTL PLL DIVIDER DIV2"},
    {name: "DL_SYSCTL_PLL_DIVIDER_DIV4", displayName: "SYSCTL PLL DIVIDER DIV4"},
    {name: "DL_SYSCTL_PLL_DIVIDER_DIV6", displayName: "SYSCTL PLL DIVIDER DIV6"},
    {name: "DL_SYSCTL_PLL_DIVIDER_DIV8", displayName: "SYSCTL PLL DIVIDER DIV8"},
    {name: "DL_SYSCTL_PLL_DIVIDER_DIV10", displayName: "SYSCTL PLL DIVIDER DIV10"},
    {name: "DL_SYSCTL_PLL_DIVIDER_DIV12", displayName: "SYSCTL PLL DIVIDER DIV12"},
    {name: "DL_SYSCTL_PLL_DIVIDER_DIV14", displayName: "SYSCTL PLL DIVIDER DIV14"},
    {name: "DL_SYSCTL_PLL_DIVIDER_DIV16", displayName: "SYSCTL PLL DIVIDER DIV16"},
]
let DL_SYSCTL_CMPSS_MUX = [
    {name: "DL_SYSCTL_CMPSS0_MUX", displayName: "Mux selection for CMPSS0"},
    {name: "DL_SYSCTL_CMPSS1_MUX", displayName: "Mux selection for CMPSS1"},
    {name: "DL_SYSCTL_CMPSS2_MUX", displayName: "Mux selection for CMPSS2"},
    {name: "DL_SYSCTL_CMPSS3_MUX", displayName: "Mux selection for CMPSS3"},
]
let DL_SYSCTL_CMP_HP = [
    {name: "DL_SYSCTL_CMP_HP0", displayName: "SYSCTL CMP HP0"},
    {name: "DL_SYSCTL_CMP_HP1", displayName: "SYSCTL CMP HP1"},
    {name: "DL_SYSCTL_CMP_HP2", displayName: "SYSCTL CMP HP2"},
    {name: "DL_SYSCTL_CMP_HP3", displayName: "SYSCTL CMP HP3"},
    {name: "DL_SYSCTL_CMP_HP4", displayName: "SYSCTL CMP HP4"},
    {name: "DL_SYSCTL_CMP_HP5", displayName: "SYSCTL CMP HP5"},
    {name: "DL_SYSCTL_CMP_HP6", displayName: "SYSCTL CMP HP6"},
]
let DL_SYSCTL_CMP_HN = [
    {name: "DL_SYSCTL_CMP_HN0", displayName: "SYSCTL CMP HN0"},
    {name: "DL_SYSCTL_CMP_HN1", displayName: "SYSCTL CMP HN1"},
]
let DL_SYSCTL_CMP_LP = [
    {name: "DL_SYSCTL_CMP_LP0", displayName: "SYSCTL CMP LP0"},
    {name: "DL_SYSCTL_CMP_LP1", displayName: "SYSCTL CMP LP1"},
    {name: "DL_SYSCTL_CMP_LP2", displayName: "SYSCTL CMP LP2"},
    {name: "DL_SYSCTL_CMP_LP3", displayName: "SYSCTL CMP LP3"},
    {name: "DL_SYSCTL_CMP_LP4", displayName: "SYSCTL CMP LP4"},
    {name: "DL_SYSCTL_CMP_LP5", displayName: "SYSCTL CMP LP5"},
    {name: "DL_SYSCTL_CMP_LP6", displayName: "SYSCTL CMP LP6"},
]
let DL_SYSCTL_CMP_LN = [
    {name: "DL_SYSCTL_CMP_LN0", displayName: "SYSCTL CMP LN0"},
    {name: "DL_SYSCTL_CMP_LN1", displayName: "SYSCTL CMP LN1"},
]
let DL_SYSCTL_InternalTestNode = [
    {name: "DL_SYSCTL_TEST_NODE_VDDCORE", displayName: "SYSCTL TEST NODE VDDCORE"},
    {name: "DL_SYSCTL_TEST_NODE_VDDA", displayName: "SYSCTL TEST NODE VDDA"},
    {name: "DL_SYSCTL_TEST_NODE_VSSA", displayName: "SYSCTL TEST NODE VSSA"},
    {name: "DL_SYSCTL_TEST_NODE_VREFLO", displayName: "SYSCTL TEST NODE VREFLO"},
    {name: "DL_SYSCTL_TEST_NODE_CDAC0H", displayName: "SYSCTL TEST NODE CDAC0H"},
    {name: "DL_SYSCTL_TEST_NODE_CDAC0L", displayName: "SYSCTL TEST NODE CDAC0L"},
    {name: "DL_SYSCTL_TEST_NODE_CDAC1H", displayName: "SYSCTL TEST NODE CDAC1H"},
    {name: "DL_SYSCTL_TEST_NODE_CDAC1L", displayName: "SYSCTL TEST NODE CDAC1L"},
    {name: "DL_SYSCTL_TEST_NODE_CDAC2H", displayName: "SYSCTL TEST NODE CDAC2H"},
    {name: "DL_SYSCTL_TEST_NODE_CDAC2L", displayName: "SYSCTL TEST NODE CDAC2L"},
    {name: "DL_SYSCTL_TEST_NODE_CDAC3H", displayName: "SYSCTL TEST NODE CDAC3H"},
    {name: "DL_SYSCTL_TEST_NODE_CDAC3L", displayName: "SYSCTL TEST NODE CDAC3L"},
]
let DL_SYSCTL_SRAM_BUS = [
    {name: "DL_SYSCTL_SRAM_CBUS", displayName: "SRAM is connected to CBUS (Optimized for code execution)"},
    {name: "DL_SYSCTL_SRAM_SBUS", displayName: "SRAM is connected to SBUS (Optimized for data access)"},
]
let DL_SYSCTL_BUSMUX_ENABLED_SRAM = [
    {name: "DL_SYSCTL_BUSMUX_ENABLED_SRAM3", displayName: "SRAM3 has bus-muxing"},
]
let DL_SYSCTL_VREF_MODE = [
    {name: "DL_SYSCTL_VREF_EXTERNAL_FULL_SCALE", displayName: "External VREF, full-scale (2.5V/3.3V range, no ADC scaling)"},
    {name: "DL_SYSCTL_VREF_EXTERNAL_HALF_SCALE", displayName: "External VREF, half-scale (3.3V range, ADC scales 2x)"},
    {name: "DL_SYSCTL_VREF_INTERNAL_3_3_V", displayName: "Internal VREF, 3.3V range (1.65V generated, ADC scales 2x)"},
    {name: "DL_SYSCTL_VREF_INTERNAL_2_5_V", displayName: "Internal VREF, 2.5V range (2.5V generated, no ADC scaling)"},
]
let DL_SYSCTL_INTERRUPT = [
    {name: "DL_SYSCTL_INTERRUPT_LFOSCGOOD", displayName: "Low Frequency Oscillator is stabilized and ready to use"},
    {name: "DL_SYSCTL_INTERRUPT_FLASHSEC", displayName: "Flash Single Error Correct"},
    {name: "DL_SYSCTL_INTERRUPT_HFCLKGOOD", displayName: "High Frequency Clock is stabilized and ready to use"},
    {name: "DL_SYSCTL_INTERRUPT_SYSPLLGOOD", displayName: "System PLL is stabilized and ready to use"},
    {name: "DL_SYSCTL_INTERRUPT_HSCLKGOOD", displayName: "High Speed Clock is stabilized and ready to use"},
]
let DL_SYSCTL_NMI = [
    {name: "DL_SYSCTL_NMI_WWDT0", displayName: "Watch Dog 0 Fault"},
    {name: "DL_SYSCTL_NMI_SECURITY", displayName: "Security Fault"},
    {name: "DL_SYSCTL_NMI_FLASHDED", displayName: "Flash Double Error Detect"},
    {name: "DL_SYSCTL_NMI_SRAMPAR", displayName: "SRAM Parity Error Detect"},
    {name: "DL_SYSCTL_NMI_TMUROMPAR", displayName: "TMU ROM Parity error"},
    {name: "DL_SYSCTL_NMI_SYSMEMACC", displayName: "SYSMEM Access error"},
]
let DL_SYSCTL_CLK_STATUS = [
    {name: "DL_SYSCTL_CLK_STATUS_ANALOG_CLOCK_ERROR", displayName: "Analog clocking error"},
    {name: "DL_SYSCTL_CLK_STATUS_SYSPLL_CONFIG_BLOCKED", displayName: "Writes to SYSPLLCFG0-1, SYSPLLPARAM0-1 are blocked"},
    {name: "DL_SYSCTL_CLK_STATUS_HFCLK_CONFIG_BLOCKED", displayName: "Writes to HFCLKCLKCFG are blocked"},
    {name: "DL_SYSCTL_CLK_STATUS_FCC_DONE", displayName: "Frequency Clock Counter (FCC) done"},
    {name: "DL_SYSCTL_CLK_STATUS_FCL_ON", displayName: "SYSOSC Frequency Correcting Loop Mode ON"},
    {name: "DL_SYSCTL_CLK_STATUS_HSCLK_GOOD", displayName: "High Speed Clock Good"},
    {name: "DL_SYSCTL_CLK_STATUS_HSCLK_FAULT", displayName: "High Speed Clock Stuck Fault"},
    {name: "DL_SYSCTL_CLK_STATUS_HSCLK_SOURCE_HFCLK", displayName: "= HSCLK current sourced from the HFCLK"},
    {name: "DL_SYSCTL_CLK_STATUS_SYSPLL_OFF", displayName: "SYSPLL is OFF or DEAD"},
    {name: "DL_SYSCTL_CLK_STATUS_HFCLK_OFF", displayName: "HFCLKs is OFF or DEAD"},
    {name: "DL_SYSCTL_CLK_STATUS_HSCLK_OFF", displayName: "All PLLs, HFCLKs are OFF or DEAD"},
    {name: "DL_SYSCTL_CLK_STATUS_LFOSC_GOOD", displayName: "LFOSC is Valid"},
    {name: "DL_SYSCTL_CLK_STATUS_SYSPLL_GOOD", displayName: "SYSTEM PLL ON"},
    {name: "DL_SYSCTL_CLK_STATUS_HFCLK_GOOD", displayName: "High Frequency Clock ON"},
    {name: "DL_SYSCTL_CLK_STATUS_MCLK_SOURCE_HSCLK", displayName: "MCLK now sourced from HSCLK, otherwise SYSOSC"},
    {name: "DL_SYSCTL_CLK_STATUS_SYSOSC_4MHZ", displayName: "= SYSOSC is at low frequency (4MHz)"},
    {name: "DL_SYSCTL_CLK_STATUS_SYSOSC_USERTRIM_FREQ", displayName: "= SYSOSC is at the user-trimmed frequency (16 or 24MHz)"},
]
let DL_SYSCTL_STATUS = [
    {name: "DL_SYSCTL_STATUS_FLASHDED", displayName: "FLASHDED indicates if a flash ECC double bit error was detected (DED)"},
    {name: "DL_SYSCTL_STATUS_FLASHSEC", displayName: "FLASHSEC indicates if a flash ECC single bit error was detected and corrected (SEC)"},
    {name: "DL_SYSCTL_STATUS_PMUIREFGOOD", displayName: "PMUIREFGOOD is set by hardware when the PMU current reference is ready"},
    {name: "DL_SYSCTL_STATUS_MCAN0READY", displayName: "MCAN0READY indicates when the MCAN0 peripheral is ready"},
    {name: "DL_SYSCTL_STATUS_EXTRSTPINDIS", displayName: "EXTRSTPINDIS indicates when user has disabled the use of external reset pin"},
    {name: "DL_SYSCTL_STATUS_SWDJCFGDIS", displayName: "SWDJCFGDIS indicates when user has disabled the use of SWD/JTAG Port"},
    {name: "DL_SYSCTL_STATUS_SHDNIOLOCK", displayName: "SHDNIOLOCK indicates when IO is locked due to SHUTDOWN"},
    {name: "DL_SYSCTL_STATUS_SRAMBANK0READY", displayName: "SRAM BANK0 READY STATE"},
    {name: "DL_SYSCTL_STATUS_SRAMBANK1READY", displayName: "SRAM BANK1 READY STATE"},
    {name: "DL_SYSCTL_STATUS_SRAMBANK2READY", displayName: "SRAM BANK2 READY STATE"},
    {name: "DL_SYSCTL_STATUS_SRAMBANK3READY", displayName: "SRAM BANK3 READY STATE"},
]
let DL_SYSCTL_SYSPLL_CLK1 = [
    {name: "DL_SYSCTL_SYSPLL_CLK1_ENABLE", displayName: "Enable CLK1 output"},
    {name: "DL_SYSCTL_SYSPLL_CLK1_DISABLE", displayName: "Disable CLK1 output"},
]
let DL_SYSCTL_SYSPLL_CLK0 = [
    {name: "DL_SYSCTL_SYSPLL_CLK0_ENABLE", displayName: "Enable CLK0 output"},
    {name: "DL_SYSCTL_SYSPLL_CLK0_DISABLE", displayName: "Disable CLK0 output"},
]
let DL_SYSCTL_DACOUTEN = [
    {name: "DL_SYSCTL_DACOUTEN_CMPSS2_DACL", displayName: "Enable general purpose DAC functionality for CMPSS2 COMPDACL"},
    {name: "DL_SYSCTL_DACOUTEN_CMPSS3_DACL", displayName: "Enable general purpose DAC functionality for CMPSS3 COMPDACL"},
]
module.exports = {
    DL_SYSCTL_RESET,
    DL_SYSCTL_RESET_CAUSE,
    DL_SYSCTL_IIDX,
    DL_SYSCTL_NMI_IIDX,
    DL_SYSCTL_PERIPH_POWER,
    DL_SYSCTL_PERIPH_RESET,
    DL_SYSCTL_SYSPLL_REF,
    DL_SYSCTL_SYSPLL_PDIV,
    DL_SYSCTL_SYSPLL_RDIVCLK1,
    DL_SYSCTL_SYSPLL_RDIVCLK0,
    DL_SYSCTL_SYSPLL_INPUT_FREQ,
    DL_SYSCTL_ERROR_BEHAVIOR,
    DL_SYSCTL_MCLK_DIV,
    DL_SYSCTL_HSCLK_SOURCE,
    DL_SYSCTL_MCLK_SOURCE,
    DL_SYSCTL_CANCLK_SOURCE,
    DL_SYSCTL_CLK_OUT_SOURCE,
    DL_SYSCTL_CLK_OUT_DIVIDE,
    DL_SYSCTL_FCC_TRIG_TYPE,
    DL_SYSCTL_FCC_TRIG_SOURCE,
    DL_SYSCTL_FCC_CLOCK_SOURCE,
    DL_SYSCTL_FCC_TRIG_CNT,
    DL_SYSCTL_POWER_POLICY_STANDBY,
    DL_SYSCTL_SHUTDOWN_STORAGE_BYTE,
    DL_SYSCTL_PLL_DIVIDER,
    DL_SYSCTL_CMPSS_MUX,
    DL_SYSCTL_CMP_HP,
    DL_SYSCTL_CMP_HN,
    DL_SYSCTL_CMP_LP,
    DL_SYSCTL_CMP_LN,
    DL_SYSCTL_InternalTestNode,
    DL_SYSCTL_SRAM_BUS,
    DL_SYSCTL_BUSMUX_ENABLED_SRAM,
    DL_SYSCTL_VREF_MODE,
    DL_SYSCTL_INTERRUPT,
    DL_SYSCTL_NMI,
    DL_SYSCTL_CLK_STATUS,
    DL_SYSCTL_STATUS,
    DL_SYSCTL_SYSPLL_CLK1,
    DL_SYSCTL_SYSPLL_CLK0,
    DL_SYSCTL_DACOUTEN,
}
/* beautify ignore:end */