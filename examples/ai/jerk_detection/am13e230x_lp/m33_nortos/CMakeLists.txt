if(NOT TI_SDK_INCLUDE_AI)
    return() # Example not supported in this condition
endif()
if(NOT TI_SDK_INCLUDE_BOARD_TIDA010997)
    return() # Example not supported in this condition
endif()

set(TI_SDK_CONFIG ti_sdk_cfg_default)

set(TARGET ex_jerk_detection_lp)

get_target_property(LINKER_SCRIPT ${TI_SDK_CONFIG} LINKER_SCRIPT_DEFAULT)

add_executable(${TARGET})

target_sources(${TARGET} PRIVATE ../../main.c)
target_sources(${TARGET} PRIVATE ../../app_cfg.c)
target_sources(${TARGET} PRIVATE ${CMAKE_SOURCE_DIR}/source/ai/feature_extract/feature_extract.c)

target_include_directories(${TARGET} PRIVATE .)
target_include_directories(${TARGET} PRIVATE ..)
target_include_directories(${TARGET} PRIVATE ../..)

ti_sdk_add_syscfg_file(${TARGET} ${CMAKE_CURRENT_SOURCE_DIR}/example.syscfg)

target_link_libraries(${TARGET} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../../artifacts/mod_m33_ti_arm_clang.a)
target_link_libraries(${TARGET} PRIVATE ai_${TI_SDK_CONFIG})
target_link_libraries(${TARGET} PRIVATE arch_${TI_SDK_CONFIG})
target_link_libraries(${TARGET} PRIVATE cmsis_core)
target_link_libraries(${TARGET} PRIVATE hal_${TI_SDK_CONFIG})
target_link_libraries(${TARGET} PRIVATE driverlib_${TI_SDK_CONFIG})
target_link_libraries(${TARGET} PRIVATE CMSISDSP)
target_link_libraries(${TARGET} PRIVATE tida010997_${TI_SDK_CONFIG})
target_link_libraries(${TARGET} PRIVATE utils_nortos_${TI_SDK_CONFIG})
target_link_libraries(${TARGET} PRIVATE ${TI_SDK_DEVICE})

ti_sdk_set_linker_script_and_map_file(${TARGET} ${LINKER_SCRIPT})
