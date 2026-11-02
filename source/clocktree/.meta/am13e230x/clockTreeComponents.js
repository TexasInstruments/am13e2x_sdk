var device = system.deviceData.device
let Support = system.getScript("./support.js");

const typeMap = {
    Oscillator: "/clocktree/.meta/am13e230x/oscillators.js",
    PinFunction: "/clocktree/.meta/am13e230x/pinFunction.js",
    Mux: "/clocktree/.meta/am13e230x/mux.js",
    Divider: "/clocktree/.meta/am13e230x/divider.js",
    Multiplier: "/clocktree/.meta/am13e230x/multiplier.js",
    Adder: "/clocktree/.meta/am13e230x/adder.js",
    Gate: "/clocktree/.meta/am13e230x/unknown.js",
    NamedConnection: "/clocktree/.meta/am13e230x/namedConnection.js",
    unknown: "/clocktree/.meta/am13e230x/unknown.js",
};

let FreqLabels = _.chain(system.deviceData.clockTree.connectivity).filter((c)=>!_.isEmpty(c.displayName)).map((c)=>c.name).value()

let namedConnection = _.chain(system.deviceData.clockTree.ipInstances).filter((c) => (c.shape === "NamedConnection")).map((c)=>c.name).value()

FreqLabels = FreqLabels.concat(namedConnection)
function outputView(ipInstance) {
    if (ipInstance.name == "External_Clock_Output") {
        return {
            displayName: (ipInstance.description ?? ipInstance.name),
            ipInstances: ["HFCLK", "LFCLK", "MCLKDIV4", "SYSOSCCLK", "SYSPLLCLK0", "SYSPLLCLK1", "EXCLKSRC", "EXCLKDIV", "CLK_OUT",  ipInstance.name],
            // algorithm: "everythingBetween",
            frequencyLabels: FreqLabels,
        }
    }
}
function defaultView(ipInstance) {
    if (ipInstance.name == "CAN_domain") {
        return {
            displayName: (ipInstance.description ?? ipInstance.name).replace(/domain/ig,'').trim(),
            ipInstances: ["SYSPLLCLK0", "EXTDIVCAN", "EXTCANCLK", "HFCLK", "CANCLKSRC", "CANCLK", ipInstance.name],
            // algorithm: "everythingBetween",
            frequencyLabels: FreqLabels,
        }
    }
    else if (ipInstance.name == "CPU_CLK_domain") {
        return {
            displayName: (ipInstance.description ?? ipInstance.name).replace(/domain/ig,'').replace(/_CLK/ig,'').trim(),
            ipInstances: ["SYSPLLCLK0", "PLLSYSCLK", "EXTDIVMCLK", "HSCLKSEL","HFCLK", "HSCLK", "USEHSCLK", "SYSOSCCLK", "MCLK_in", "CPU", "CPU_CLK", ipInstance.name],
            // algorithm: "everythingBetween",
            frequencyLabels: FreqLabels,
        }
    }
    else if (ipInstance.name == "ULPCLK_domain") {
        return {
            displayName: (ipInstance.description ?? ipInstance.name).replace(/domain/ig,'').trim(),
            ipInstances: ["MCLK", ipInstance.name],
            algorithm: "everythingBetween",
            frequencyLabels: FreqLabels,
        }
    }
    else if (ipInstance.name == "LPM_ULPCLK_SRC") {
        return {
            displayName: (ipInstance.description ?? ipInstance.name).replace(/domain/ig,'').trim(),
            ipInstances: ["PLL_PDIV", "PLL_PDIV", "SYSPLLCLK1", "PLL_PDIV", "SYSPLLCLK0"],
            algorithm: "everythingBetween",
            frequencyLabels: FreqLabels,
        }
    }
    else if (ipInstance.name == "MCLK_domain") {
        return {
            displayName: (ipInstance.description ?? ipInstance.name).replace(/domain/ig,'').trim(),
            ipInstances: ["SYSPLLCLK0", "EXTDIVMCLK", "PLLSYSCLK", "HFCLK", "HSCLKSEL", "HSCLK", "USEHSCLK", "SYSOSCCLK", "MCLK_in", "CPU", "MCLK", ipInstance.name],
            // algorithm: "everythingBetween",
            frequencyLabels: FreqLabels,
        }
    }
    else if (ipInstance.name == "Q_MCLK_domain") {
        return {
            displayName: (ipInstance.description ?? ipInstance.name).replace(/domain/ig,'').trim(),
            ipInstances: ["SYSPLLCLK0", "EXTDIVMCLK", "PLLSYSCLK", "HFCLK", "HSCLKSEL", "HSCLK", "USEHSCLK", "SYSOSCCLK", "MCLK_in", "CPU", "MCLK", "QRTRCLKDIV", "MCLKDIV4", ipInstance.name],
            // algorithm: "everythingBetween",
            frequencyLabels: FreqLabels,
        }
    }
    else if (ipInstance.name == "S_MCLK_domain") {
        return {
            displayName: (ipInstance.description ?? ipInstance.name).replace(/domain/ig,'').trim(),
            ipInstances: ["SYSPLLCLK0", "EXTDIVMCLK", "PLLSYSCLK", "HFCLK", "HSCLKSEL", "HSCLK", "USEHSCLK", "SYSOSCCLK", "MCLK_in", "CPU", "MCLK", "SEMICLKDIV", "MCLKDIV2", ipInstance.name],
            // algorithm: "everythingBetween",
            frequencyLabels: FreqLabels,
        }
    }
    // Other  - include complete domain
    else {
        return {
            displayName: (ipInstance.description ?? ipInstance.name).replace(/domain/ig,'').trim(),
            ipInstances: [ipInstance.name],
            algorithm: "fanIn",
            frequencyLabels: FreqLabels,
        }
    }
}

let All_Instances = _.map(system.deviceData.clockTree.ipInstances, (i) => i.name)


var brokenConnection1

switch(device)
{
    case 'AM13E230x':
        brokenConnection1 = Support.AM13E230x_bc
        break
}

All_Instances = All_Instances.concat(FreqLabels)

var tree = [
    {
        displayName: "Complete ClockTree",
        entries: [
            {
                displayName: "ClockTree",
                ipInstances: All_Instances,
                frequencyLabels: FreqLabels,
                brokenConnections: brokenConnection1,
            },
        ],
    },
]

tree = tree.concat ([
    {
        displayName: "System PLL",
        entries: [
            {
                displayName: "System PLL",
                ipInstances: ["SYSPLLREF", "PLLSYSCLK", "SYSPLLREF", "SYSPLLCLK1"],
                frequencyLabels: FreqLabels,
                algorithm: "everythingBetween",
            },
        ],
    }
])

tree = tree.concat ([
    {
    displayName: "Clock Domain View",
    entries: _.chain(system.deviceData.clockTree.ipInstances)
        .filter((ipInstance) => _.endsWith(ipInstance.name, "domain"))
        .map(defaultView)
        .value(),
    },
    {
    displayName: "Output Clock View",
    entries: _.chain(system.deviceData.clockTree.ipInstances)
        .filter((ipInstance) => _.endsWith(ipInstance.name, "_Output"))
        .map(outputView)
        .value(),
    }
]);

const views = [
    {
        name: "/clocktree/.meta/am13e230x/summaryView.xdt",
        displayName: "Clock Tree Summary",
        viewType: "markdown"
    },
    {
        name: "/clocktree/.meta/am13e230x/domainView.xdt",
        displayName: "Clock Domain Summary",
        viewType: "markdown"
    },

];

exports = {
    displayName: "ClockTree Tool",
    clockTree: {
        typeMap,
        tree,
    },
    views,
    templates: []
};