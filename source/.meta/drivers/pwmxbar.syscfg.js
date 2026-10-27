
let common = system.getScript("/common");
let soc = system.getScript(`/soc/${common.getSocName()}/drivers`);

function getModule() {

    let driverVer = soc.getDriverVer("pwmxbar");

    return system.getScript(`/drivers/pwmxbar/${driverVer}/pwmxbar`);
}

exports = getModule();
