
let common = system.getScript("/common");
let soc = system.getScript(`/soc/${common.getSocName()}/drivers`);

function getModule() {

    let driverVer = soc.getDriverVer("interrupt");

    return system.getScript(`/drivers/interrupt/${driverVer}/interrupt`);
}

exports = getModule();
