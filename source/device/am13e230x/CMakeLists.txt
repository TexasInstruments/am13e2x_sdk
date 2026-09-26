set(TARGET ${TI_SDK_DEVICE})

add_library(${TARGET})

if("${TI_SDK_CGT}" STREQUAL "keil_arm_clang")
    target_sources(${TARGET} PRIVATE src/startup_${TI_SDK_CGT}.S)
else()
    target_sources(${TARGET} PRIVATE src/startup_${TI_SDK_CGT}.c)
endif()

target_include_directories(${TARGET} PUBLIC include include/hw)

target_compile_definitions(${TARGET} PUBLIC __DEVICE_SHORT__="${TI_SDK_DEVICE}")
target_compile_definitions(${TARGET} PUBLIC __DEVICE_LONG__="AM13E230x")

target_link_libraries(${TARGET} PUBLIC cmsis_core compiler_${TI_SDK_CPU}_${TI_SDK_CGT})

ti_sdk_library_post_build_steps(${TARGET})
