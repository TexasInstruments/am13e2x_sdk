const { getDefaultValue } = system.getScript("./defaultValue.js");

let SYSOSC_FCL = [
    {
        name: "enableSYSOSCFCL",
        displayName: "Enable Frequency Correction Loop (FCL)",
        description: "Used to increase SYSOSC accuracy",
        longDescription:
`
The SYSOSC frequency accuracy can be improved through the use of the Frequency Correction
Loop (FCL) feature. The FCL circuit utilizes an internal resistor
to stabilize the SYSOSC frequency by providing a precise reference current for the SYSOSC.

This configuration enables the internal resistor FCL mode.
`,
        default: false,
        hidden: false,
    }
];

exports = {
	displayName: "Internal Oscillators",
	config: [{
		name: "type",
		displayName: "Type",
		default: "Internal Oscillators",
		readOnly: true,
	}],
	extendConfig: ({ $ipInstance }) => {
		if (!_.isEmpty($ipInstance.outPins)) {
			if ($ipInstance.name == "SYSOSC") {
				return [{
					name: $ipInstance.outPins[0].name,
					default: 10,
					getValue: (inst) => $ipInstance.outputValue,
					readOnly: false
				},
				... SYSOSC_FCL];
			} else {
				return [{
					name: $ipInstance.outPins[0].name,
					default: 10,
					getValue: (inst) => $ipInstance.outputValue,
					readOnly: false
				}];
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
	},



};
