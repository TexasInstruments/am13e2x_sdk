
let common = system.getScript("/common");
let soc = system.getScript(`/soc/${common.getSocName()}/drivers`);

function getModule() {

    let driverVer = soc.getDriverVer("systick");

    return system.getScript(`/drivers/systick/${driverVer}/systick`);
}

exports = getModule();
