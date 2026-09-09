/*
 *  ======== UART_DWC.syscfg.js ========
 */

"use strict";

function getConfig()
{
    return {
        config: {
            configClk: [],
            configFlowCtrl: []
        },
        advanceConfig: []
    };
}

function getActualBaudRate(inst)
{
    let clockFreq = parseFloat(inst.halInputClockHz);
    let baudRate = Number(inst.halBaudRateBps);
    let oversamplingRate = 16;
    let fractionalScale = 16;
    let baudRateDivisor = oversamplingRate * baudRate;
    let divisorInteger;
    let divisorFractional;
    let remainder;

    if ((clockFreq <= 0) || (baudRate <= 0)) {
        return 0;
    }

    divisorInteger = Math.floor(clockFreq / baudRateDivisor);
    remainder = clockFreq % baudRateDivisor;
    divisorFractional = Math.floor((remainder * fractionalScale) / baudRateDivisor);

    if (((remainder * fractionalScale) % baudRateDivisor) >= Math.floor(baudRateDivisor / 2)) {
        divisorFractional++;
    }

    if (divisorFractional >= fractionalScale) {
        divisorInteger++;
        divisorFractional = 0;
    }

    return clockFreq / (oversamplingRate *
        (divisorInteger + (divisorFractional / fractionalScale)));
}

exports = {
    getConfig: getConfig,
    getActualBaudRate: getActualBaudRate
};
