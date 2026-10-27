
let common = system.getScript("/common");
let soc = system.getScript(`/soc/${common.getSocName()}/drivers`);

function getModule() {

    let driverVer = soc.getDriverVer("uart");

    return system.getScript(`/drivers/uart/${driverVer}/uart`);
}

exports = getModule();
