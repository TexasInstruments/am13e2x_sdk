set(TARGET sdl_${TI_SDK_CONFIG})

add_library(${TARGET})

include(sdl.cmake)

target_link_libraries(${TARGET} ${TI_SDK_CONFIG})

target_include_directories(${TARGET} PUBLIC include include/hw)

target_include_directories(${TARGET} PUBLIC "${CMAKE_CURRENT_LIST_DIR}/../driverlib/am13e230x")

ti_sdk_library_post_build_steps(${TARGET})
