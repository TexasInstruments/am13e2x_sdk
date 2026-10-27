
let common = system.getScript("/common");
let soc = system.getScript(`/soc/${common.getSocName()}/drivers`);

function getModule() {

    let driverVer = soc.getDriverVer("i2c");

    return system.getScript(`/drivers/i2c/${driverVer}/i2c`);
}

exports = getModule();
