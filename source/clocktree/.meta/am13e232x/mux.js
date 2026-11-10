let Clocktree_Common = system.getScript("./clocktree_common.js");

exports = {
	displayName: "Mux",
	config: [],
	extendConfig: ({ $ipInstance }) => {
		var pinConfig = [];
		pinConfig.push({
			name: "Description",
			displayName: "Description",
			default: $ipInstance.description,
			readOnly: true,
		})
		pinConfig.push({
			name: "inputSelect",
			displayName: "Input Select",
			default: $ipInstance.resetValue,
			options: _.map($ipInstance.inPins, ({ name }) => ({ name })),
		})
		pinConfig.push({
			name: $ipInstance.outPins[0].name,
			default: 0,
			getValue: (inst) => inst[inst.inputSelect],
		})
		return pinConfig;
	}
};