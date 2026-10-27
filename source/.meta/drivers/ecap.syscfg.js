
let common = system.getScript("/common");
let soc = system.getScript(`/soc/${common.getSocName()}/drivers`);

function getModule() {

    let driverVer = soc.getDriverVer("ecap");

    return system.getScript(`/drivers/ecap/${driverVer}/ecap`);
}

exports = getModule();
