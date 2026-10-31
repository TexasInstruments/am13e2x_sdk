let Common = system.getScript("/common");
let Clocktree_Common = system.getScript("./clocktree_common.js");

function pinmuxRequirements(inst)
{
    let resources = [];
	let signalTypes = {
		clkOutPin   : ["SYSCTL_XCLKOUT"],
	};
	if(inst.enableEXCLK){
        switch(inst.$name){
			case "CLK_OUT":
				resources.push({
					name            : "clkOutPin",
            		displayName     : "SYSCTL_XCLKOUT",
            		interfaceNames  : ["SYSCTL_XCLKOUT"],
				});
				break;
            default:
				/* no resource to be added */
                break;
        }
    }
	let sysctl = {
        name          : "Peripheral",
        displayName   : "Clock Tree Peripheral",
        interfaceName : "SYSCTL",
		canShareWith  : "CLOCK_TREE",
        resources     : resources,
		signalTypes   : signalTypes
    };

	if(resources.length > 0){
		return [sysctl];
	} else {
		return [];
	}
}
exports = {
	displayName: "NamedConnection",
	config: [],
	pinmuxRequirements: pinmuxRequirements,
	extendConfig: ({ $ipInstance }) => {
		if ($ipInstance.name == "HFCLK") {
			return [
				{
					name: "in",
					displayName: "Frequency",
					default: 0,
					getValue: () => 0,
				},
				{
					name: "Min",
					displayName: "Min",
					default: ($ipInstance.Min??"-1") + " MHz",
					readOnly: true,
				},
				{
					name: "Max",
					displayName: "Max",
					default: ($ipInstance.Max??"-1") + " MHz",
					readOnly: true,
				},
				{
					name: "out",
					default: 0,
					getValue: (inst) => inst.in,
					hidden: true,
				},
				{
					name        : "useHFCLK",
					displayName : "Enable HFCLK",
					description : 'Enable HFCLK as a clock source',
					hidden      : false,
					default     : false
				},
				{
					name        : "HFCLKMonitor",
					displayName : "HFCLK Startup Monitor",
					description : 'Enable the HFCLK startup monitor',
					hidden      : false,
					default     : false
				},
				{
					name        : "XTAL_Startup",
					displayName : "XTAL Startup Time",
					description : 'Specify the XTAL startup time in 64us resolution.',
					hidden      : false,
					range       : [0,255],
					default     : 0
				},
				{
					name        : "XTALStartupCalculated",
					displayName : "Calculated XTAL Startup Time",
					description : 'Specifies the XTAL Startup time',
					hidden      : false,
					default     : "0 s",
					getValue    : (inst) => {
						return (Common.getUnitPrefix(inst.XTAL_Startup * 0.000064)).str+"s";
					}
				}];
		} else if ($ipInstance.name == "CLK_OUT") {
			return [
				{
					name: "in",
					displayName: "Frequency",
					default: 0,
					getValue: () => 0,
				},
				{
					name: "Min",
					displayName: "Min",
					default: ($ipInstance.Min??"-1") + " MHz",
					readOnly: true,
				},
				{
					name: "Max",
					displayName: "Max",
					default: ($ipInstance.Max??"-1") + " MHz",
					readOnly: true,
				},
				{
					name: "out",
					default: 0,
					getValue: (inst) => inst.enableEXCLK ? inst.in : 0,
					hidden: true,
				},
				{
					name        : "enableEXCLK",
					displayName : "Enable CLK_OUT",
					description : 'Enable external clock output to external circuits',
					hidden      : false,
					default     : false
				}];
		} else {
			return [
				{
					name: "in",
					displayName: "Frequency",
					default: 0,
					getValue: () => 0,
				},
				{
					name: "Min",
					displayName: "Min",
					default: ($ipInstance.Min??"-1") + " MHz",
					readOnly: true,
				},
				{
					name: "Max",
					displayName: "Max",
					default: ($ipInstance.Max??"-1") + " MHz",
					readOnly: true,
				},
				{
					name: "out",
					default: 0,
					getValue: (inst) => inst.in,
					hidden: true,
				}];
			}
	},
	validate: (inst, { $ipInstance,logError, logWarning, logInfo }) => {
		if (inst.$ipInstance.name == "CLK_OUT" && !inst.enableEXCLK)
		{
			let infoMsg = "Enable CLK_OUT to output the selected clock to external circuits."
			logInfo(infoMsg, inst, inst.displayName)
			let extClkOutInst = Clocktree_Common.getInst("External_Clock_Output");
			if (extClkOutInst) {
				logInfo(infoMsg, extClkOutInst, extClkOutInst.displayName)
			}
		}

		let min = inst.$ipInstance.Min;
		let max = inst.$ipInstance.Max;
		const derivedClock = inst[inst.$ipInstance.inPins[0].name];

		let minMsg = "Configured " + inst.$ipInstance.name + " = " + derivedClock + " MHz. Minimum frequency supported = " + inst.$ipInstance.Min + " MHz";
		let maxMsg = "Configured " + inst.$ipInstance.name + " = " + derivedClock + " MHz. Maximum frequency supported = " + inst.$ipInstance.Max + " MHz";

		if (derivedClock < min)
		{
			if (inst.warning)
			{
				logWarning(minMsg, inst, inst.$ipInstance.inPins[0].name)
			}
			else
			{
				logError(minMsg, inst, inst.$ipInstance.inPins[0].name)
			}
		}
		if (derivedClock > max)
		{
			if (inst.warning)
			{
				logWarning(maxMsg, inst, inst.$ipInstance.outPins[0].name)
			}
			else
			{
				logError(maxMsg, inst, inst.$ipInstance.inPins[0].name)
			}
		}
		if (inst.$ipInstance.name == "HFCLK") {
			if ((Clocktree_Common.getInst("HSCLKSEL").inputSelect == "HFCLK" && Clocktree_Common.getInst("USEHSCLK").inputSelect == "HSCLK") ||
				Clocktree_Common.getInst("CANCLKSRC").inputSelect == "HFCLK" ||
				Clocktree_Common.getInst("SYSPLLREFSEL").inputSelect == "HFCLK" ||
				Clocktree_Common.getInst("EXCLKSRC").inputSelect == "HFCLK")
			{
				let HFCLK_IN = Clocktree_Common.getInst("HFCLK_IN");
				let X1 = Clocktree_Common.getInst("X1");
				let XTAL = Clocktree_Common.getInst("XTAL");
				let USEEXTHFCLK = Clocktree_Common.getInst("USEEXTHFCLK");

				if (!inst.useHFCLK)
				{
					let errorMsg = "HFCLK is used as an input, but is not currently enabled.";
					logError(errorMsg, inst, inst.displayName);
				}

				if (USEEXTHFCLK.inputSelect == "HFCLK_IN" && !HFCLK_IN.enable)
				{
					let errorMsg = "HFCLK_IN is used as an input, but is not currently enabled.";
					logError(errorMsg, HFCLK_IN, HFCLK_IN.displayName);
				}
				if (USEEXTHFCLK.inputSelect == "External_Clock")
				{
					let XTAL_OR_X1 = Clocktree_Common.getInst("XTAL_OR_X1");
					if (XTAL_OR_X1.inputSelect == "XTAL" && !XTAL.enable)
					{
						let errorMsg = "XTAL is used as an input, but is not currently enabled.";
						logError(errorMsg, XTAL, XTAL.displayName);
					}
					else if (XTAL_OR_X1.inputSelect == "X1" && !X1.enable)
					{
						let errorMsg = "X1 is used as an input, but is not currently enabled.";
						logError(errorMsg, X1, X1.displayName);
					}

				}
			}
		}
	},
};