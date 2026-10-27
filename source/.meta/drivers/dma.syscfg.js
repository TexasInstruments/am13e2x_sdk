
let common = system.getScript("/common");
let soc = system.getScript(`/soc/${common.getSocName()}/drivers`);

function getModule() {

    let driverVer = soc.getDriverVer("dma");

    return system.getScript(`/drivers/dma/${driverVer}/dma`);
}

exports = getModule();
