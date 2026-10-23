#
# Loop to build unsigned and signed targets
#
set(TARGET_TYPES UNSIGNED SIGNED)
foreach(TARGET_TYPE IN LISTS TARGET_TYPES)

    set(TI_SDK_CONFIG ti_sdk_cfg_default)

    if(TARGET_TYPE STREQUAL "UNSIGNED")
        set(TARGET ex_mcuboot_boot_manager_som)

        get_target_property(LINKER_SCRIPT ${TI_SDK_CONFIG} LINKER_SCRIPT_DEFAULT)
    else()
        set(TARGET ex_mcuboot_boot_manager_som_signed)

        get_target_property(LINKER_SCRIPT ${TI_SDK_CONFIG} LINKER_SCRIPT_DEFAULT_SIGNED)
        if(NOT EXISTS ${LINKER_SCRIPT})
            # if linker script is not found, then it is assumed that signed target not supported and we skip
            continue()
        endif()
    endif()

    add_executable(${TARGET})

    target_sources(${TARGET} PRIVATE ../../main.c)
    target_sources(${TARGET} PRIVATE ../../app_mcuboot_boot_manager.c)

    target_include_directories(${TARGET} PRIVATE .)
    target_include_directories(${TARGET} PRIVATE ..)
    target_include_directories(${TARGET} PRIVATE ../..)

    ti_sdk_add_syscfg_file(${TARGET} ${CMAKE_CURRENT_SOURCE_DIR}/example.syscfg)

    target_link_libraries(${TARGET} PRIVATE arch_${TI_SDK_CONFIG})
    target_link_libraries(${TARGET} PRIVATE cmsis_core)
    target_link_libraries(${TARGET} PRIVATE driverlib_${TI_SDK_CONFIG})
    target_link_libraries(${TARGET} PRIVATE mcuboot_${TI_SDK_CONFIG})
    target_link_libraries(${TARGET} PRIVATE utils_nortos_${TI_SDK_CONFIG})
    target_link_libraries(${TARGET} PRIVATE ${TI_SDK_DEVICE})

    ti_sdk_set_linker_script_and_map_file(${TARGET} ${LINKER_SCRIPT})

    if(TARGET_TYPE STREQUAL "SIGNED")
        target_compile_definitions(${TARGET} PRIVATE ENABLE_SIGNING)
        ti_sdk_sign_executable(${TARGET})
    endif()

endforeach()
#
# End loop to build unsigned and signed targets
#
