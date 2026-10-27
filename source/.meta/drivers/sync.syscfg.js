
let common = system.getScript("/common");
let soc = system.getScript(`/soc/${common.getSocName()}/drivers`);

function getModule() {

    let driverVer = soc.getDriverVer("sync");

    return system.getScript(`/drivers/sync/${driverVer}/sync`);
}

exports = getModule();
