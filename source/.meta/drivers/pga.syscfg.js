
let common = system.getScript("/common");
let soc = system.getScript(`/soc/${common.getSocName()}/drivers`);

function getModule() {

    let driverVer = soc.getDriverVer("pga");

    return system.getScript(`/drivers/pga/${driverVer}/pga`);
}

exports = getModule();
