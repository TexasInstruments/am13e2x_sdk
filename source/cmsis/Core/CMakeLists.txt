set(TARGET cmsis_core)

add_library(${TARGET} INTERFACE)

target_include_directories(${TARGET} INTERFACE Include)
