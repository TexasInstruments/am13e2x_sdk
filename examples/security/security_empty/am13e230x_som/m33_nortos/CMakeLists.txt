# Signing parameters, override with -D<NAME>=<value> when configuring. TI_SDK_SIGN_SESSION empty => --dev-session is used.
set(TI_SDK_SIGN_KEY_INDEX
    "1"
    CACHE STRING "Key index used for signing")
set(TI_SDK_SIGN_ROM_IMG_VERSION
    "1"
    CACHE STRING "Image version used for ROM signing (integer 1-4)")
set(TI_SDK_SIGN_MCUBOOT_IMG_VERSION
    "1.0"
    CACHE STRING "Image version used for MCUBOOT signing")
set(TI_SDK_SIGN_SESSION
    ""
    CACHE STRING "Signing session name, empty uses --dev-session")
set(TI_SDK_SIGN_SESSION_PASSWORD
    ""
    CACHE STRING "Signing session password")
set(SIGN_ARGS_ROM
    KEY_INDEX
    ${TI_SDK_SIGN_KEY_INDEX}
    IMG_VERSION
    ${TI_SDK_SIGN_ROM_IMG_VERSION}
    SESSION
    "${TI_SDK_SIGN_SESSION}"
    SESSION_PASSWORD
    "${TI_SDK_SIGN_SESSION_PASSWORD}")
set(SIGN_ARGS_MCUBOOT
    KEY_INDEX
    ${TI_SDK_SIGN_KEY_INDEX}
    IMG_VERSION
    ${TI_SDK_SIGN_MCUBOOT_IMG_VERSION}
    SESSION
    "${TI_SDK_SIGN_SESSION}"
    SESSION_PASSWORD
    "${TI_SDK_SIGN_SESSION_PASSWORD}")

set(TI_SDK_CONFIG ti_sdk_cfg_default)
set(TARGET_TYPES UNSIGNED SIGNED_ROM SIGNED_MCUBOOT)

foreach(TARGET_TYPE IN LISTS TARGET_TYPES)

    if(TARGET_TYPE STREQUAL "UNSIGNED")
        set(TARGET ex_security_empty_som)

        get_target_property(LINKER_SCRIPT ${TI_SDK_CONFIG} LINKER_SCRIPT_DEFAULT)
    elseif(TARGET_TYPE STREQUAL "SIGNED_ROM")
        set(TARGET ex_security_empty_som_signed_rom)

        get_target_property(LINKER_SCRIPT ${TI_SDK_CONFIG} LINKER_SCRIPT_DEFAULT_SIGNED_ROM)
        if(NOT EXISTS ${LINKER_SCRIPT})
            continue()
        endif()
    elseif(TARGET_TYPE STREQUAL "SIGNED_MCUBOOT")
        set(TARGET ex_security_empty_som_signed_mcuboot)

        get_target_property(LINKER_SCRIPT ${TI_SDK_CONFIG} LINKER_SCRIPT_DEFAULT_SIGNED_MCUBOOT)
        if(NOT EXISTS ${LINKER_SCRIPT})
            continue()
        endif()
    endif()

    add_executable(${TARGET})

    target_sources(${TARGET} PRIVATE ../../main.c)

    target_include_directories(${TARGET} PRIVATE .)
    target_include_directories(${TARGET} PRIVATE ..)
    target_include_directories(${TARGET} PRIVATE ../..)

    ti_sdk_add_syscfg_file(${TARGET} ${CMAKE_CURRENT_SOURCE_DIR}/example.syscfg)

    target_link_libraries(${TARGET} PRIVATE arch_${TI_SDK_CONFIG})
    target_link_libraries(${TARGET} PRIVATE cmsis_core)
    target_link_libraries(${TARGET} PRIVATE driverlib_${TI_SDK_CONFIG})
    target_link_libraries(${TARGET} PRIVATE utils_nortos_${TI_SDK_CONFIG})
    target_link_libraries(${TARGET} PRIVATE ${TI_SDK_DEVICE})

    ti_sdk_set_linker_script_and_map_file(${TARGET} ${LINKER_SCRIPT})

    if(TARGET_TYPE STREQUAL "SIGNED_ROM")
        target_compile_definitions(${TARGET} PRIVATE ENABLE_SIGNING_ROM)
        ti_sdk_sign_executable(${TARGET} ROM ${SIGN_ARGS_ROM})
    endif()
    if(TARGET_TYPE STREQUAL "SIGNED_MCUBOOT")
        target_compile_definitions(${TARGET} PRIVATE ENABLE_SIGNING_MCUBOOT)
        ti_sdk_sign_executable(${TARGET} MCUBOOT ${SIGN_ARGS_MCUBOOT})
    endif()

endforeach()
