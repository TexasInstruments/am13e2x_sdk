set(TARGET fastrts)

add_library(${TARGET} INTERFACE)

target_include_directories(${TARGET} INTERFACE .)

# CMSISDSP is only needed for the ARM TMU variant (arm_cde.h, arm_math_types.h)
if(TI_SDK_CPU STREQUAL "m33")
    target_link_libraries(${TARGET} INTERFACE CMSISDSP)
endif()
