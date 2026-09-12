# ~~~
# Notes:
# - GCC Port is re-used for TI ARM Clang
# - No Trust Zone (NTZ) port for M33 is used.
#   In future, if needed, a separate port can be created for M33 with Trust Zone. This could be potentially
#   handled by adding a freertos port type CMake list variable and generate different freertos libraries for
#   each port type.
# ~~~
set(FREERTOS_PORT_GCC_M33_NTZ_PATH ${FREERTOS_PORTABLE_UPSTREAM_PATH}/GCC/ARM_CM33_NTZ/non_secure)

target_sources(${TARGET} PRIVATE ${FREERTOS_PORT_GCC_M33_NTZ_PATH}/mpu_wrappers_v2_asm.c)
target_sources(${TARGET} PRIVATE ${FREERTOS_PORT_GCC_M33_NTZ_PATH}/port.c)
target_sources(${TARGET} PRIVATE ${FREERTOS_PORT_GCC_M33_NTZ_PATH}/portasm.c)
target_sources(${TARGET} PRIVATE ${FREERTOS_PORTABLE_UPSTREAM_PATH}/Common/mpu_wrappers_v2.c)

target_include_directories(${TARGET} PUBLIC ${FREERTOS_PORT_GCC_M33_NTZ_PATH})
