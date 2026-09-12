# ~~~
# Notes:
# - No Trust Zone (NTZ) port for M33 is used.
#   In future, if needed, a separate port can be created for M33 with Trust Zone. This could be potentially
#   handled by adding a freertos port type CMake list variable and generate different freertos libraries for
#   each port type.
# ~~~
set(FREERTOS_PORT_IAR_M33_NTZ_PATH ${FREERTOS_PORTABLE_UPSTREAM_PATH}/IAR/ARM_CM33_NTZ/non_secure)

target_sources(${TARGET} PRIVATE ${FREERTOS_PORT_IAR_M33_NTZ_PATH}/mpu_wrappers_v2_asm.S)
target_sources(${TARGET} PRIVATE ${FREERTOS_PORT_IAR_M33_NTZ_PATH}/port.c)
target_sources(${TARGET} PRIVATE ${FREERTOS_PORT_IAR_M33_NTZ_PATH}/portasm.s)
target_sources(${TARGET} PRIVATE ${FREERTOS_PORTABLE_UPSTREAM_PATH}/Common/mpu_wrappers_v2.c)

target_include_directories(${TARGET} PUBLIC ${FREERTOS_PORT_IAR_M33_NTZ_PATH})
