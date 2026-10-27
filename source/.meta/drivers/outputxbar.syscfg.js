
let common = system.getScript("/common");
let soc = system.getScript(`/soc/${common.getSocName()}/drivers`);

function getModule() {

    let driverVer = soc.getDriverVer("outputxbar");

    return system.getScript(`/drivers/outputxbar/${driverVer}/outputxbar`);
}

exports = getModule();
