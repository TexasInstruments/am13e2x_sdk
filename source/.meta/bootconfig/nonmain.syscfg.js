
let common = system.getScript("/common");
let soc = system.getScript(`/soc/${common.getSocName()}/bootconfig`);

function getModule() {

    let moduleVer = soc.getModuleVer("nonmain");

    return system.getScript(`/bootconfig/nonmain/${moduleVer}/nonmain`);
}

exports = getModule();
