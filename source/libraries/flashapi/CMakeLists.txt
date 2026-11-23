set(TARGET flashapi_${TI_SDK_CONFIG})

add_library(${TARGET})

include(flashapi.cmake)

target_link_libraries(${TARGET} ${TI_SDK_CONFIG})

ti_sdk_library_post_build_steps(${TARGET})
