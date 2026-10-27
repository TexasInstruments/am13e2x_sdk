
let common = system.getScript("/common");
let soc = system.getScript(`/soc/${common.getSocName()}/drivers`);

function getModule() {

    let driverVer = soc.getDriverVer("cmpsslite");

    return system.getScript(`/drivers/cmpsslite/${driverVer}/cmpsslite`);
}

exports = getModule();
