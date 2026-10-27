
let common = system.getScript("/common");
let soc = system.getScript(`/soc/${common.getSocName()}/drivers`);

function getModule() {

    let driverVer = soc.getDriverVer("gsc");

    return system.getScript(`/drivers/gsc/${driverVer}/gsc`);
}

exports = getModule();
