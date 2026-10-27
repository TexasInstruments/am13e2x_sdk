
let common = system.getScript("/common");
let soc = system.getScript(`/soc/${common.getSocName()}/drivers`);

function getModule() {

    let driverVer = soc.getDriverVer("mcpwm");

    return system.getScript(`/drivers/mcpwm/${driverVer}/mcpwm`);
}

exports = getModule();
