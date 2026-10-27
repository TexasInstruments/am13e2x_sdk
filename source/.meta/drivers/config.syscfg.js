
let common = system.getScript("/common");
let soc = system.getScript(`/soc/${common.getSocName()}/drivers`);

function getModule() {

    let driverVer = soc.getDriverVer("config");

    return system.getScript(`/drivers/config/${driverVer}/config`);
}

exports = getModule();
