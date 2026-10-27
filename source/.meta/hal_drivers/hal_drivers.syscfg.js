let common = system.getScript("/common");
let soc = system.getScript(`/soc/${common.getSocName()}/hal_drivers`);

exports = {
    displayName: "HAL Drivers",
    topModules: soc.topModules,
    templates: soc.templates,
    views: soc.views,
}