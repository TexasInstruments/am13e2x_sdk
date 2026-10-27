set(TI_SDK_MOTORVISION_TARGET motorvision)

add_library(${TI_SDK_MOTORVISION_TARGET} INTERFACE)

target_include_directories(${TI_SDK_MOTORVISION_TARGET} INTERFACE ${CMAKE_SOURCE_DIR}/source/realtimelib/utilities/motorvision/include)
