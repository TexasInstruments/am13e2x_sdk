
let common = system.getScript("/common");
let soc = system.getScript(`/soc/${common.getSocName()}/drivers`);

function getModule() {

    let driverVer = soc.getDriverVer("inputxbar");

    return system.getScript(`/drivers/inputxbar/${driverVer}/inputxbar`);
}

exports = getModule();
