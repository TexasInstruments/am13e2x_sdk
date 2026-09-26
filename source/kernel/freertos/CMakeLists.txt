#
# this CMake target only specifies the `include` path
#
set(TARGET freertos_api_${TI_SDK_CONFIG})

add_library(${TARGET} INTERFACE)

include(freertos_api.cmake)

target_link_libraries(${TARGET} INTERFACE ${TI_SDK_CONFIG})

#
# this CMake target specifies the freertos library
#
set(TARGET freertos_${TI_SDK_CONFIG})

add_library(${TARGET})

include(freertos.cmake)

target_link_libraries(${TARGET} PUBLIC arch_${TI_SDK_CONFIG})

ti_sdk_library_post_build_steps(${TARGET})
