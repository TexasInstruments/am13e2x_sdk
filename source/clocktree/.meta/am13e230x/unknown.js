const { getDefaultValue } = system.getScript("./defaultValue.js");

exports = {
	displayName: "Unknown",
	config: [],
	extendConfig: ({ $ipInstance }) =>
	{
		const source = _.first($ipInstance.inPins);
		var names = ''
		const pinConfig = _.map($ipInstance.outPins, (pin) =>
		({
			name: pin.name,
			displayName: pin.displayName,
			description: pin.description,
			longDescription: $ipInstance.inPins.toString(),
			default: 0,
			getValue: (inst) => source ? inst[source.name] : getDefaultValue(inst),
			hidden: true,
		}));
		for(var pin of $ipInstance.modulePins){
			names += pin.name +', '
		}

		if (names.endsWith(", "))
		{
			names = names.slice(0, -2);
		}

		if (names != "in")
		{
			pinConfig.push({
				name: "modules",
				displayName: "Modules",
				longDescription: "Connected modules to this signal: " + names,
				default: names,
				getValue: (inst) => { return names },
			})
		}
		return pinConfig;
	},

	validate: (inst, { logInfo }) => {
		if (inst.$ipInstance.name == "LPM_ULPCLK_SRC")
		{
			let msg1 = "The clock source for ULPCLK varies depending on the operating mode. The Clock Tree Tool only concerns RUN mode configurations. "
			let msg2 = "When MCLK is configured to run from SYSOSC, SYSCTL disables the MCLK/4 divider automatically and sources ULPCLK from MCLK. "
			let msg3 = "However, when MCLK is configured to run from a high-speed clock (SYSPLL or HFCLK), the hardware switches back to the MCLK/4 divider. "
			logInfo(msg1 + msg2 + msg3 + "Please refer to the AM13E230x TRM for more information.", inst, inst.displayName)
		}
	}
};