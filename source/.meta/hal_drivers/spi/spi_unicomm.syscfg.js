let common = system.getScript("/common");
let spiConfigOptions = system.getScript("/driverlib/device_driverlib_peripherals/"+common.getSocName()+"/dl_unicommspi.js");

let clockConfig = [
    {
        name        : "spiClkSrc",
        displayName : "Clock Source",
        description : 'Clock source selection',
        hidden      : false,
        default     : "DL_SPI_CLOCK_BUSCLK",
        options     : spiConfigOptions.DL_SPI_CLOCK,
        getValue: (inst) => {
            return "DL_SPI_CLOCK_BUSCLK";
        }
    },
    {
        name        : "spiClkDiv",
        displayName : "Clock Divider",
        description : 'Clock divider selection',
        default     : "DL_SPI_CLOCK_DIVIDE_RATIO_1",
        options     : spiConfigOptions.DL_SPI_CLOCK_DIVIDE_RATIO,
    },
    {
        name        : "spiClkSourceFreq",
        displayName : "Clock Source Frequency",
        default     : 0,
        hidden      : true,
        getValue    : (inst) => {
            let spiClockFreq = common.getBUSCLKFreq("SPI");
            spiClockFreq = spiClockFreq / inst.spiClkDiv.slice(-1);
            return spiClockFreq;
        },
    },
]

function getActualBitRate(inst) {
    let clockFreq;
    let bitRate;
    let scr;
    let calcBitRate;
    let bitArray = [];

    bitRate = inst.BitRateHz;
    clockFreq = inst.spiClkSourceFreq

    scr = (Math.round(clockFreq / (2*bitRate)) - 1);

    calcBitRate = clockFreq / ((1 + scr)*2);
    bitArray.push({name: 0, displayName: calcBitRate.toFixed(2)});

    if(scr - 1 > 0)
    {
        calcBitRate = clockFreq / ((1 + (scr-1))*2);
        bitArray.push({name: -1, displayName: calcBitRate.toFixed(2)});
    }

    if ((scr + 1) < 500)
    {
        calcBitRate = clockFreq / ((1 + (scr+1))*2);
        bitArray.push({name: 1, displayName: calcBitRate.toFixed(2)});
    }

    return bitArray;
}

let baudRateRange = [0, 32000000]

exports = {
    clockConfig,
    getActualBitRate,
    baudRateRange
}
