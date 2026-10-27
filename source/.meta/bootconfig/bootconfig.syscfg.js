let common = system.getScript("/common");
let soc = system.getScript(`/soc/${common.getSocName()}/bootconfig`);

exports = {
    displayName: "Boot Config",
    topModules: soc.topModules,
    templates: soc.templates,
    views: soc.views,
}