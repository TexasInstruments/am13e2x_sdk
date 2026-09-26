#
# this CMake target only specifies the `include` path
#
set(TARGET utils_api_${TI_SDK_CONFIG})

add_library(${TARGET} INTERFACE)

target_include_directories(${TARGET} INTERFACE log/include utils_delay/include)

target_link_libraries(${TARGET} INTERFACE ${TI_SDK_CONFIG})

#
# this CMake target specifies the nortos library
#
set(TARGET utils_nortos_${TI_SDK_CONFIG})

add_library(${TARGET})

include(utils_nortos.cmake)

target_link_libraries(${TARGET} PUBLIC ${TI_SDK_CONFIG})
target_link_libraries(${TARGET} PUBLIC arch_${TI_SDK_CONFIG})

ti_sdk_library_post_build_steps(${TARGET})

#
# this CMake target specifies the freertos library
#
if(${TI_SDK_INCLUDE_FREERTOS})

    set(TARGET utils_freertos_${TI_SDK_CONFIG})

    add_library(${TARGET})

    include(utils_freertos.cmake)

    target_link_libraries(${TARGET} PUBLIC freertos_${TI_SDK_CONFIG})
    target_link_libraries(${TARGET} PUBLIC arch_${TI_SDK_CONFIG})

    ti_sdk_library_post_build_steps(${TARGET})
endif()
