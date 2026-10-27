
let common = system.getScript("/common");
let soc = system.getScript(`/soc/${common.getSocName()}/drivers`);

function getModule() {

    let driverVer = soc.getDriverVer("timer");

    return system.getScript(`/drivers/timer/${driverVer}/timerCompare`);
}

exports = getModule();
