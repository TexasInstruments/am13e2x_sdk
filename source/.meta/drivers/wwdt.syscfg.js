
let common = system.getScript("/common");
let soc = system.getScript(`/soc/${common.getSocName()}/drivers`);

function getModule() {

    let driverVer = soc.getDriverVer("wwdt");

    return system.getScript(`/drivers/wwdt/${driverVer}/wwdt`);
}

exports = getModule();
