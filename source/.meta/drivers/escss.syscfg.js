let common = system.getScript("/common");
let soc = system.getScript(`/soc/${common.getSocName()}/drivers`);

function getModule() {

    let driverVer = soc.getDriverVer("escss");

    return system.getScript(`/drivers/escss/${driverVer}/escss`);
}

exports = getModule();
