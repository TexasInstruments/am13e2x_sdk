set(TI_SDK_CONFIG ti_sdk_cfg_default)

set(TARGET ex_cmsis_dsp_fft_som)

get_target_property(LINKER_SCRIPT ${TI_SDK_CONFIG} LINKER_SCRIPT_DEFAULT)

add_executable(${TARGET})

target_sources(${TARGET} PRIVATE ../../cmsis_dsp_fft_bin_example_f32.c)

target_include_directories(${TARGET} PRIVATE .)
target_include_directories(${TARGET} PRIVATE ..)
target_include_directories(${TARGET} PRIVATE ../..)

ti_sdk_add_syscfg_file(${TARGET} ${CMAKE_CURRENT_SOURCE_DIR}/example.syscfg)

target_link_libraries(${TARGET} PRIVATE arch_${TI_SDK_CONFIG})
target_link_libraries(${TARGET} PRIVATE cmsis_core)
target_link_libraries(${TARGET} PRIVATE CMSISDSP)
target_link_libraries(${TARGET} PRIVATE driverlib_${TI_SDK_CONFIG})
target_link_libraries(${TARGET} PRIVATE utils_nortos_${TI_SDK_CONFIG})
target_link_libraries(${TARGET} PRIVATE ${TI_SDK_DEVICE})

ti_sdk_set_linker_script_and_map_file(${TARGET} ${LINKER_SCRIPT})
