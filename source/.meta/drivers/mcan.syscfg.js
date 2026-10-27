
let common = system.getScript("/common");
let soc = system.getScript(`/soc/${common.getSocName()}/drivers`);

function getModule() {

    let driverVer = soc.getDriverVer("mcan");

    return system.getScript(`/drivers/mcan/${driverVer}/mcan`);
}

exports = getModule();
