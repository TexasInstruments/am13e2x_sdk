let common = system.getScript("/common");
let soc = system.getScript(`/soc/${common.getSocName()}/drivers`);

exports = {
    displayName: "Driverlib Drivers",
    topModules: soc.topModules,
    templates: soc.templates,
    views: soc.views,
}