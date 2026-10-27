const { getDefaultValue } = system.getScript("./defaultValue.js");
let Clocktree_Common = system.getScript("./clocktree_common.js");

function pinmuxRequirements(inst)
{
    let resources = [];
	let signalTypes = {
		hfclkInPin  : ["SYSCTL_HFCLKIN"],
		x1Pin  : ["SYSCTL_X1"],
		x2Pin  : ["SYSCTL_X2"]
	};
	if(inst.enable){
        switch(inst.$name){
            case "HFCLK_IN":
				resources.push({
					name            : "hfclkInPin",
					displayName     : "SYSCTL_HFCLKIN",
					interfaceNames  : ["SYSCTL_HFCLKIN"],
				});
                break;
			case "X1":
				resources.push({
					name            : "x1Pin",
					displayName     : "SYSCTL_X1",
					interfaceNames  : ["SYSCTL_X1"],
				});
				break;
			case "XTAL":
				resources.push({
					name            : "x1Pin",
					displayName     : "SYSCTL_X1",
					interfaceNames  : ["SYSCTL_X1"],
				});
				resources.push({
					name            : "x2Pin",
					displayName     : "SYSCTL_X2",
					interfaceNames  : ["SYSCTL_X2"],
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
	displayName: "Pin Function",
	config: [],
	pinmuxRequirements: pinmuxRequirements,
	validate: (inst, { $ipInstance,logError, logWarning }) => {
		let min = inst.$ipInstance.Min;
		let max = inst.$ipInstance.Max;
		const derivedClock = inst.freq;

		let minMsg = "Configured " + inst.$ipInstance.name + " = " + derivedClock + " MHz. Minimum " + inst.$ipInstance.name + " frequency supported = " + inst.$ipInstance.Min + " MHz";
		let maxMsg = "Configured " + inst.$ipInstance.name + " = " + derivedClock + " MHz. Maximum " + inst.$ipInstance.name + " frequency supported = " + inst.$ipInstance.Max + " MHz";

		if (derivedClock < min)
		{
			if (inst.warning)
			{
				logWarning(minMsg, inst, inst.$ipInstance.outPins[0].name)
			}
			else
			{
				logError(minMsg, inst, inst.$ipInstance.outPins[0].name)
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
				logError(maxMsg, inst, inst.$ipInstance.outPins[0].name)
			}
		}

		if (inst.$ipInstance.name == "X1" && inst.enable)
		{
			let errorMsg = "XTAL in single-ended mode is currently not supported by the clock tree tool.";
			logWarning(errorMsg, inst, inst.displayName);
		}

		if (inst.$ipInstance.name == "HFCLK_IN" && inst.enable)
		{
			if (Clocktree_Common.getInst("XTAL").enable || Clocktree_Common.getInst("X1").enable)
			{
				let errorMsg = "HFCLK_IN and XTAL/X1 are mutually exclusive and must not be enabled at the same time.";
				logError(errorMsg, inst, inst.displayName);
			}
		}
	},
	extendConfig: ({ $ipInstance }) => {
		if (!_.isEmpty($ipInstance.outPins)) {
			if ($ipInstance.name == "HFCLK_IN"
				|| $ipInstance.name == "X1"
				|| $ipInstance.name == "XTAL") {
				return [
					{
						name: "Description",
						displayName: "Description",
						default: $ipInstance.description,
						readOnly: true
					},
					{
						name: "enable",
						displayName: "Enable " + $ipInstance.name,
						default: false,
						readOnly: false
					},
					{
						name: "freq",
						displayName: "Frequency (in MHz)",
						default: 25,
						readOnly: false
					},
					{
						name: $ipInstance.outPins[0].name,
						default: 0,
						getValue: (inst) => inst.freq,
						readOnly: false,
						hidden: true
					},
					{
						name: "Min",
						displayName: "Min frequency supported (in MHz)",
						default: $ipInstance.Min,
						readOnly: true
					},
					{
						name: "Max",
						displayName: "Max frequency supported (in MHz)",
						default: $ipInstance.Max,
						readOnly: true
					}
				];
			}
			else {
				return [];
			}
		} else {
			// Override the input pin so it's visible with a tool tip
			return [{
				name: $ipInstance.description,
				default: 0,
				description: "Custom tool tip",
				hidden: false,
				getValue: () => { } // Tool will update
			}]
		}
	}
};
