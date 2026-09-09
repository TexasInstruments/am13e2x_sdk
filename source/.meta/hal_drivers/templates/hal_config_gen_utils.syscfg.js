/*
 * Shared helpers for generating ti_sdk_hal_config.h/.c from per-module confighalh/confighalc
 * templates. Reused by ti_sdk_hal_config.h.xdt and ti_sdk_hal_config.c.xdt.
 */

/* invoke fn(mod, gen) for every module in keys that has a template registered under templateKey */
function forEachModule(keys, templateKey, fn) {
    for (let i = 0; i < keys.length; i++) {
        let mod = system.modules[keys[i]];
        if (mod && mod.templates && mod.templates[templateKey]) {
            let gen = system.getTemplate(mod.templates[templateKey]);
            fn(mod, gen);
        }
    }
}

/* expand contentType across all modules, trimming each module's output before joining so that
   module boundaries never introduce extra blank lines (one entry per line, like a single module) */
function genSection(keys, templateKey, contentType, ...extraArgs) {
    let parts = [];
    forEachModule(keys, templateKey, (mod, gen) => parts.push(_.trimEnd(gen(mod, contentType, ...extraArgs))));
    return _.trimEnd(parts.join("\n"));
}

function genInitSection(keys, templateKey, contentType, retValName) {
    let calls = genSection(keys, templateKey, contentType).split(/\r?\n/);
    let lines = [];

    for (const call of calls) {
        let trimmedCall = call.trim();
        if (trimmedCall.length > 0) {
            lines.push(`\tif (${retValName} == 0)\n\t{\n\t\t${retValName} = ${trimmedCall}\n\t}`);
        }
    }

    return lines.join("\n");
}

/* collect unique header names for contentType across all modules, formatted as #include "hdr" */
function genHeaderSection(keys, templateKey, contentType) {
    let headers = new Set();
    forEachModule(keys, templateKey, (mod, gen) => {
        /* modules emit bare header names (one per line); add each unique, non-empty name */
        for (const hdr of gen(mod, contentType).split(/\r?\n/)) {
            let trimmed = hdr.trim();
            if (trimmed.length > 0) {
                headers.add(trimmed);
            }
        }
    });
    let lines = [];
    for (const hdr of headers) {
        lines.push(`#include "${hdr}"`);
    }
    return lines.join("\n");
}

exports = { forEachModule, genSection, genInitSection, genHeaderSection };
