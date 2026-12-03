if(NOT TI_SDK_INCLUDE_FREERTOS)
    return() # Example not supported in this condition
endif()

set(TI_SDK_CONFIG ti_sdk_cfg_default)

set(TARGET ex_cia402_solution_freertos_lp)

get_target_property(LINKER_SCRIPT ${TI_SDK_CONFIG} LINKER_SCRIPT_DEFAULT)

add_executable(${TARGET})

target_sources(${TARGET} PRIVATE ../../ethercat_hooks_freertos.c)
target_sources(${TARGET} PRIVATE ../../main.c)
target_sources(${TARGET} PRIVATE ../../stack/Src/am13e232x_hw.c)
target_sources(${TARGET} PRIVATE ../../stack/Src/am13e232x_system.c)
target_sources(${TARGET} PRIVATE ../../stack/Src/cia402appl.c)
target_sources(${TARGET} PRIVATE ../../stack/Src/coeappl.c)
target_sources(${TARGET} PRIVATE ../../stack/Src/ecatappl.c)
target_sources(${TARGET} PRIVATE ../../stack/Src/ecatcoe.c)
target_sources(${TARGET} PRIVATE ../../stack/Src/ecatslv.c)
target_sources(${TARGET} PRIVATE ../../stack/Src/mailbox.c)
target_sources(${TARGET} PRIVATE ../../stack/Src/objdef.c)
target_sources(${TARGET} PRIVATE ../../stack/Src/sdoserv.c)

target_include_directories(${TARGET} PRIVATE .)
target_include_directories(${TARGET} PRIVATE ..)
target_include_directories(${TARGET} PRIVATE ../..)
target_include_directories(${TARGET} PRIVATE ../../stack/Src)

target_compile_definitions(${TARGET} PRIVATE ETHERCAT_STACK)

if("${TI_SDK_CGT}" STREQUAL "ti_arm_clang")
    target_compile_options(${TARGET} PRIVATE "-Wno-parentheses-equality")
    target_compile_options(${TARGET} PRIVATE "-Wno-alloc-size")
    target_compile_options(${TARGET} PRIVATE "-Wno-missing-field-initializers")
    target_compile_options(${TARGET} PRIVATE "-Wno-tautological-pointer-compare")
    target_compile_options(${TARGET} PRIVATE "-Wno-address-of-packed-member")
    target_compile_options(${TARGET} PRIVATE "-Wno-unused-but-set-variable")
    target_compile_options(${TARGET} PRIVATE "-Wno-#warnings")
endif()
if("${TI_SDK_CGT}" STREQUAL "iar_arm")
    target_compile_options(${TARGET} PRIVATE "--diag_suppress=Pe068")
    target_compile_options(${TARGET} PRIVATE "--diag_suppress=Pe550")
    target_compile_options(${TARGET} PRIVATE "--diag_suppress=Pa205")
    target_compile_options(${TARGET} PRIVATE "--diag_suppress=Pa183")
    target_compile_options(${TARGET} PRIVATE "--diag_suppress=Pa134")
    target_compile_options(${TARGET} PRIVATE "--diag_suppress=Pa039")
endif()

ti_sdk_add_syscfg_file(${TARGET} ${CMAKE_CURRENT_SOURCE_DIR}/cia402_solution_freertos.syscfg)

target_link_libraries(${TARGET} PRIVATE arch_${TI_SDK_CONFIG})
target_link_libraries(${TARGET} PRIVATE cmsis_core)
target_link_libraries(${TARGET} PRIVATE driverlib_${TI_SDK_CONFIG})
target_link_libraries(${TARGET} PRIVATE freertos_${TI_SDK_CONFIG})
target_link_libraries(${TARGET} PRIVATE utils_freertos_${TI_SDK_CONFIG})
target_link_libraries(${TARGET} PRIVATE ${TI_SDK_DEVICE})

ti_sdk_set_linker_script_and_map_file(${TARGET} ${LINKER_SCRIPT})
