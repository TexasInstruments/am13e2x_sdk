function getModules(cpuType) {
    let modules = {
        "m33": [{
                name: "flashapi",
                version: "v0",
                files: [{
                        name: "flashapi.h",
                    },
                    {
                        name: "flashapi.c",
                    },
                ]
            }
        ]
    }
    return modules[cpuType]
}

module.exports = {
    getModules
}
