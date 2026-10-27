set(TARGET compiler_${TI_SDK_CPU}_${TI_SDK_CGT})

add_library(${TARGET} INTERFACE)

target_include_directories(${TARGET} INTERFACE .)

target_compile_definitions(${TARGET} INTERFACE __CPU_SHORT__="${TI_SDK_CPU}")
target_compile_definitions(${TARGET} INTERFACE __CPU_LONG__="ARM Cortex M33")
target_compile_definitions(${TARGET} INTERFACE __CGT_SHORT__="${TI_SDK_CGT}")
target_compile_definitions(${TARGET} INTERFACE __CGT_LONG__="IAR Compiler for ARM ")
