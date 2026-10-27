
let common = system.getScript("/common");
let soc = system.getScript(`/soc/${common.getSocName()}/drivers`);

function getModule() {

    let driverVer = soc.getDriverVer("spi");

    return system.getScript(`/drivers/spi/${driverVer}/spi`);
}

exports = getModule();
