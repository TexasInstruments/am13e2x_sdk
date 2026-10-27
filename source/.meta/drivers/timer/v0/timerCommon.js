let common = system.getScript("/common");
let timerConfigOptions = system.getScript("/driverlib/device_driverlib_peripherals/"+common.getSocName()+"/dl_timer.js");

function onChangeSetCustomProfile(inst, ui) {
    inst.profile = "CUSTOM";
}

function isHighResolutionCapable(inst)
{
    try{
        return (inst.peripheral.$solution.peripheralName.match("TIMG12") !==  null);
    }catch (e) {
        return false
    }
}

function getTimerClockSourceFreq(inst) {

    let timerClockFreq = 0

    switch (inst.timerClkSrc){
        case "BUSCLK":
            timerClockFreq = common.getBUSCLKFreq("TIMER");
            break;

        case "LFCLK":
            timerClockFreq = common.getLFCLKFreq()
            break;

    }

    timerClockFreq = timerClockFreq / inst.timerClkDiv.slice(-1);

    return timerClockFreq;
}

function getTimerCountBitRes(inst,ui)
{
    let bitRes;

    if(isHighResolutionCapable(inst))
    {
        bitRes = 32;
    }else{
        bitRes = 16;
    }

    return bitRes;
}

function getScaledPeriod(valueInSec)
{
    let value;
    let maxPerUnits;
    let maxPeriodStr;

    /* Avoid ks notation */
    if((valueInSec / 1000) > 1)
    {
        value = (valueInSec / 60);
        /* Avoid kmin notation */
        if((value / 1000) > 1)
        {
            value = (value / 60);
            maxPerUnits = "hrs ";
        }else
        {
            maxPerUnits = "min ";
        }
    }else{
       value = valueInSec;
       maxPerUnits = "s ";
    }

     maxPeriodStr = common.getUnitPrefix(value).str;

     return [maxPeriodStr , maxPerUnits]
}

function getTimerClockFreq(inst,ui)
{
    let timerClkFreq = getTimerClockSourceFreq(inst)
    let timerPrescaler;

    if(isHighResolutionCapable(inst)){
        timerPrescaler = 1;
    }else{
        timerPrescaler = (inst.timerClkPrescale);
    }

    timerClkFreq = (timerClkFreq / timerPrescaler);

    return timerClkFreq;

}

function getTimerClockFreqStr(inst,ui)
{
    let freq = getTimerClockFreq(inst,ui);
    let freqStr = common.getUnitPrefix(freq);

    return freqStr.str + "Hz";
}

function getTimerPeriodRangeStr(inst,ui)
{
    let bitRes;
    let minPeriod;
    let maxPeriod;
    let maxPeriodScaled;
    let maxPeriodVal;
    let maxPeriodUnits;
    let resolution;
    let timerFreq;

    timerFreq = getTimerClockFreq(inst,ui);

    bitRes = getTimerCountBitRes(inst,ui);

    resolution = minPeriod = common.getUnitPrefix( 1 / timerFreq);
    if(inst.timerMode?.includes("UP_DOWN")){
        maxPeriod  = 2*Math.pow(2,bitRes) / timerFreq;
    }else{
        maxPeriod  = (Math.pow(2,bitRes) / timerFreq);
    }

    maxPeriodScaled = getScaledPeriod(maxPeriod);
    maxPeriodVal = maxPeriodScaled[0];
    maxPeriodUnits = maxPeriodScaled[1];

    let str = minPeriod.str + "s to " + maxPeriodVal + maxPeriodUnits + "w/ resolution of " + resolution.str + "s";
    return str;
}


let clockConfig = [
    {
        name        : "timerClkSrc",
        displayName : 'Timer Clock Source',
        description : 'Timer clock source selection',
        hidden      : false,
        default     : "BUSCLK",
        options     : [
            { name: "BUSCLK", displayName: "BUSCLK" },
            // { name: "LFCLK",  displayName: "LFCLK" }, //Not supported in PD1 peripherals
        ],
        onChange    : onChangeSetCustomProfile
    },
    {
        name        : "timerClkDiv",
        displayName : 'Timer Clock Divider',
        description : 'Timer Clock Divider',
        hidden      : false,
        default     : "DL_TIMER_CLOCK_DIVIDE_1",
        options     : timerConfigOptions.DL_TIMER_CLOCK_DIVIDE,
        onChange    : onChangeSetCustomProfile
    },
    {
        name        : "timerClockSourceCalculated",
        displayName : "Calculated Timer Clock Source",
        description : 'Calculated Timer Clock Source in Hz',
        hidden      : false,
        getValue    : (inst) => getTimerClockSourceFreq(inst),
        default     : 0
    },
    {
        name        : "timerClkPrescale",
        displayName : 'Timer Clock Prescaler',
        description : 'Timer Clock Prescaler',
        hidden      : false,
        isInteger   : true,
        default     : 1,
        range       : [1, 256],
        onChange    : onChangeSetCustomProfile
    },
    {
        name: "GROUP_CLOCK_CAL",
        displayName: "Calculated Timer Clock Values",
        description: "",
        collapsed: false,
        config:
        [
            {
                name: "timerClockFreqNum",
                displayName : 'Timer Clock Frequency',
                description : 'Timer Clock Frequency',
                hidden: true,
                default: 0,
                getValue: getTimerClockFreq,
            },
            {
                name: "timerClockFreqStr",
                displayName : 'Timer Clock Frequency',
                description : 'Timer Clock Frequency',
                longDescription:
`
This is the clock frequency that is seen by the timer count register. It is after the input clock has been
divided and prescaled.\n
Timer Clock Frequency calculation: timerClkFreq = (timerClkSrc / (timerClkDiv \* timerClkPrescale))\n
ex.\n
Timer clock sourced by BUSCLK running at 32000000 Hz\n
Timer clock source divider set to 2\n
Timer clock prescale set to 4\n
timerClkFreq = (timerClkSrc / (timerClkDivRatio * timerClkPrescale))\n
4000000 Hz = 16000000 Hz / (2 * 4)\n
`,
                readOnly: true,
                hidden: false,
                default: "0 Hz",
                getValue: getTimerClockFreqStr,
            },
            {
                name: "timerPeriodRangeStr",
                displayName : 'Timer Period Range And Resolution',
                description : 'Range and Resolution of currently selected Timer instance',
                longDescription: 'Take into account if selected Timer instance has a 16-bit or 32-bit counter.',
                readOnly: true,
                hidden: false,
                default: "0 Hz",
                getValue: getTimerPeriodRangeStr,
            },
        ]
    },
    {
        name: "timerClockFreq",
        hidden: true,
        default: 0,
        getValue: getTimerClockFreq,
    },
]

let interruptConfig =
    {
        name: "interruptsConfig",
        displayName: "Interrupts Configuration",
        collapsed: true,
        config: [
            {
                name: "interrupts",
                displayName: "Enable Interrupts",
                description: "Specifies which interrupts are to be enabled",
                longDescription: `Specifies the timer interrupts will be triggered`,
                default: [],
                options: timerConfigOptions.DL_TIMER_INTERRUPT,
                minSelections: 0,
                onChange: onChangeSetCustomProfile,
            },
            {
                name        : "registerInterrupt",
                displayName : "Register Interrupt In The Core",
                default     : false
            }
        ]
    }

let genEventConfig =
    {
        name: "eventConfig",
        displayName: "Event Configuration",
        longDescription: `Specifies the Timer Events that are to trigger an Event Condition and where the events are to be published.
 - GEN_EVENT0 is routed to ADC as a trigger source
 - GEN_EVENT1 is routed to DMA as a trigger source`,
        collapsed: true,
        config: [
            {
                name: "genEvent0",
                displayName: "Enable Events For GEN_EVENT0",
                description: "Determines the Timer Events that will trigger an GEN_EVENT0 condition",
                longDescription: `Selects all possible timer Events that will create an GEN_EVENT0 condition`,
                default: [],
                options: timerConfigOptions.DL_TIMER_EVENT,
                minSelections: 0,
            },
            {
                name: "genEvent1",
                displayName: "Enable Events For GEN_EVENT1",
                description: "Determines the Timer Events that will trigger an GEN_EVENT1 condition",
                longDescription: `Selects all possible timer Events that will create an GEN_EVENT1 condition`,
                default: [],
                options: timerConfigOptions.DL_TIMER_EVENT,
                minSelections: 0,
            },
        ]
    }

exports = {
    clockConfig,
    interruptConfig,
    genEventConfig,
    isHighResolutionCapable,
    getScaledPeriod,
    getTimerClockFreq,
    getTimerCountBitRes
}
