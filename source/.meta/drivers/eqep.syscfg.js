
let common = system.getScript("/common");
let soc = system.getScript(`/soc/${common.getSocName()}/drivers`);

function getModule() {

    let driverVer = soc.getDriverVer("eqep");

    return system.getScript(`/drivers/eqep/${driverVer}/eqep`);
}

exports = getModule();
