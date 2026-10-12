set(TARGET ti_sdk_cfg_default)

add_library(${TARGET})

include(cfg.cmake)

target_link_libraries(${TARGET} PUBLIC ${TI_SDK_DEVICE})

# Link back to other cfg dependent libraries should be PRIVATE. Else other upper layer targets which links to this cfg library will also link to those libraries which may not be desired.

# Add freertos related properties only if enabled for that CPU
if(${TI_SDK_INCLUDE_FREERTOS})
    include(cfg_freertos.cmake)

    target_link_libraries(${TARGET} PRIVATE freertos_api_${TARGET})
endif()

target_link_libraries(${TARGET} PRIVATE arch_${TARGET})
target_link_libraries(${TARGET} PRIVATE driverlib_${TARGET})
target_link_libraries(${TARGET} PRIVATE utils_api_${TARGET})

set_target_properties(${TARGET} PROPERTIES LINKER_SCRIPT_DEFAULT ${LINKER_SCRIPT_DEFAULT})
set_target_properties(${TARGET} PROPERTIES LINKER_SCRIPT_DEFAULT_SIGNED_ROM ${LINKER_SCRIPT_DEFAULT_SIGNED_ROM})
set_target_properties(${TARGET} PROPERTIES LINKER_SCRIPT_DEFAULT_SIGNED_MCUBOOT ${LINKER_SCRIPT_DEFAULT_SIGNED_MCUBOOT})

ti_sdk_library_post_build_steps(${TARGET})
