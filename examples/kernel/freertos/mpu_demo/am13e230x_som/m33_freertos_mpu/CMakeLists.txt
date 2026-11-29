if(NOT TI_SDK_INCLUDE_FREERTOS)
    return() # Example not supported in this condition
endif()

set(TI_SDK_CONFIG ti_sdk_cfg_freertos_mpu)

set(TARGET ex_freertos_mpu_demo_som)
set(LINKER_SCRIPT ${CMAKE_CURRENT_LIST_DIR}/${TI_SDK_CGT}/linker_${TI_SDK_CPU}_${TI_SDK_CGT}.${TOOLCHAIN_LINKER_SCRIPT_EXT})

add_executable(${TARGET})

target_sources(${TARGET} PRIVATE ../../main.c)
target_sources(${TARGET} PRIVATE ../../app_gpio_dl.c)

target_include_directories(${TARGET} PRIVATE .)
target_include_directories(${TARGET} PRIVATE ..)
target_include_directories(${TARGET} PRIVATE ../..)

ti_sdk_add_syscfg_file(${TARGET} ${CMAKE_CURRENT_SOURCE_DIR}/example.syscfg)

target_link_libraries(${TARGET} PRIVATE arch_${TI_SDK_CONFIG})
target_link_libraries(${TARGET} PRIVATE cmsis_core)
target_link_libraries(${TARGET} PRIVATE driverlib_${TI_SDK_CONFIG})
target_link_libraries(${TARGET} PRIVATE freertos_${TI_SDK_CONFIG})
target_link_libraries(${TARGET} PRIVATE hal_${TI_SDK_CONFIG})
target_link_libraries(${TARGET} PRIVATE utils_freertos_${TI_SDK_CONFIG})
target_link_libraries(${TARGET} PRIVATE ${TI_SDK_DEVICE})

ti_sdk_set_linker_script_and_map_file(${TARGET} ${LINKER_SCRIPT})
