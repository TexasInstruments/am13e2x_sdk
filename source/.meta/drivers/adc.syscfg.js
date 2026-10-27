
let common = system.getScript("/common");
let soc = system.getScript(`/soc/${common.getSocName()}/drivers`);

function getModule() {

    let driverVer = soc.getDriverVer("adc");

    return system.getScript(`/drivers/adc/${driverVer}/adc`);
}

exports = getModule();
