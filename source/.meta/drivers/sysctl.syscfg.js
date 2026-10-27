
let common = system.getScript("/common");
let soc = system.getScript(`/soc/${common.getSocName()}/drivers`);

function getModule() {

    let driverVer = soc.getDriverVer("sysctl");

    return system.getScript(`/drivers/sysctl/${driverVer}/sysctl`);
}

exports = getModule();
