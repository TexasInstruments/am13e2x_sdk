const path = require('path')

function getComponentProperty(device, cpuType) {
    let property = {
        modules: require(`./project_${device}`).getModules(cpuType),
        templates: [{
            input: path.resolve(__dirname, "./device_cpu_type.cmake.xdt"),
            output: path.resolve(__dirname, `../${device}/${device}_${cpuType}.cmake`),
        }]
    }

    for (let module of property.modules) {
        for (let file of module.files) {
            property.templates.push({
                input: path.resolve(__dirname, `./${module.name}/${module.version}/${file.name}.xdt`),
                output: path.resolve(__dirname, `../${device}/${file.name}`),
            })
        }
    }

    return property
}


module.exports = {
    getComponentProperty,
}
