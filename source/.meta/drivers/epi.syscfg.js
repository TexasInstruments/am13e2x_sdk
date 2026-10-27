
let common = system.getScript("/common");
let soc = system.getScript(`/soc/${common.getSocName()}/drivers`);

function getModule() {

    let driverVer = soc.getDriverVer("epi");

    return system.getScript(`/drivers/epi/${driverVer}/epi`);
}

exports = getModule();
