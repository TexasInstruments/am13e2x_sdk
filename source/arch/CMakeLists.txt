set(TARGET arch_${TI_SDK_CONFIG})

add_library(${TARGET})

include(arch.cmake)

target_link_libraries(${TARGET} PUBLIC ${TI_SDK_CONFIG})

ti_sdk_library_post_build_steps(${TARGET})

if(TI_SDK_CODE_COVERAGE)
    ti_sdk_add_coverage_target(${TARGET})
endif()
