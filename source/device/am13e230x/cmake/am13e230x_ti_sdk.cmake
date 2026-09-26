# ~~~
# This file contains device specific functions and variables
# ~~~

# List the TI SDK configurations target names
list(APPEND TI_SDK_CONFIG_LIST ti_sdk_cfg_default)
list(APPEND TI_SDK_CONFIG_LIST ti_sdk_cfg_freertos_mpu)

if(TI_SDK_CGT STREQUAL "ti_arm_clang")
    set(TI_SDK_INCLUDE_AI ON)
endif()
set(TI_SDK_INCLUDE_BOARD ON)
set(TI_SDK_INCLUDE_BOARD_TIDA010997 ON)
set(TI_SDK_INCLUDE_CMSIS_CORE ON)
set(TI_SDK_INCLUDE_CMSIS_DSP ON)
set(TI_SDK_INCLUDE_COMPATIBILITY ON)
set(TI_SDK_INCLUDE_COMPATIBILITY_STM32G4_HAL ON)
set(TI_SDK_INCLUDE_DCL ON)
set(TI_SDK_INCLUDE_DRIVERLIB ON)
set(TI_SDK_INCLUDE_EEPROM_EMULATION ON)
if(EXISTS ${CMAKE_SOURCE_DIR}/source/kernel/freertos/portable/${TI_SDK_CGT}/${TI_SDK_CPU})
    set(TI_SDK_INCLUDE_FREERTOS ON)
endif()
set(TI_SDK_INCLUDE_HAL ON)
set(TI_SDK_INCLUDE_MATHLIB_FASTRTS ON)
set(TI_SDK_INCLUDE_MCUBOOT ON)
set(TI_SDK_INCLUDE_REALTIMELIB ON)
set(TI_SDK_INCLUDE_SOLUTION_MOTOR_CONTROL ON)
# Disable template build for KW builds
if(TI_SDK_KW_BUILD STREQUAL "ON")
    set(TI_SDK_INCLUDE_TEMPLATES OFF)
else()
    # Both are off as we have already checked the build for AM2Cx
    set(TI_SDK_INCLUDE_TEMPLATES OFF)
endif()

# ~~~
# Other Build Configurations
# ~~~
# Enable/Disable memmap check
set(TI_SDK_CHECK_MEMMAP OFF)

# ~~~
# Return the list of sysconfig generated .c and .h files
# ~~~
function(ti_sdk_get_sys_config_generated_files
         SYSCONFIG_OUTPUT_DIR
         SYSCONFIG_OUTPUT_C_FILES
         SYSCONFIG_OUTPUT_H_FILES)

    # returns the variables SYSCONFIG_OUTPUT_C_FILES, SYSCONFIG_OUTPUT_H_FILES set with the values to the caller
    set(SYSCONFIG_OUTPUT_C_FILES
        ${SYSCONFIG_OUTPUT_DIR}/ti_sdk_dl_config.c ${SYSCONFIG_OUTPUT_DIR}/ti_sdk_hal_config.c ${SYSCONFIG_OUTPUT_DIR}/ti_sdk_sysconfig.c
        PARENT_SCOPE)
    set(SYSCONFIG_OUTPUT_H_FILES
        ${SYSCONFIG_OUTPUT_DIR}/ti_sdk_dl_config.h ${SYSCONFIG_OUTPUT_DIR}/ti_sdk_hal_config.h ${SYSCONFIG_OUTPUT_DIR}/ti_sdk_sysconfig.h
        PARENT_SCOPE)

endfunction()

# ~~~
# Sign's the executable represented by the target using CyberShield Toolkit
# Workflow:
# 1. Extract clean binary from ELF (removes .header and .trailer sections)
# 2. Sign binary with ti-cst-sign-binary to generate header, signed binary, and trailer
# 3. Update .header section in original ELF with signed header
# 4. Update .trailer section in original ELF with signed trailer
# ~~~
function(ti_sdk_sign_executable TARGET)
    if(NOT
       TI_SDK_CGT
       STREQUAL
       "ti_arm_clang")
        return()
    endif()

    set(ELF_FILE $<TARGET_FILE:${TARGET}>)
    set(TARGET_DIR $<TARGET_FILE_DIR:${TARGET}>)

    set(BIN ${TARGET_DIR}/${TARGET}_temp.bin)
    set(SIGNED_BIN ${TARGET_DIR}/${TARGET}.bin)
    set(HEADER_BIN ${TARGET_DIR}/mcuboot_header.bin)
    set(TRAILER_BIN ${TARGET_DIR}/mcuboot_trailer.bin)
    set(SIGNING_KEY ${CMAKE_SOURCE_DIR}/tools/am13e230x/signing_key.bin)

    find_program(TI_CST_SIGN_BINARY NAMES ti-cst-sign-binary)
    if(TI_CST_SIGN_BINARY)
        add_custom_command(TARGET ${TARGET}
                           POST_BUILD
                           COMMAND ${CMAKE_OBJCOPY} --remove-section=.header --remove-section=.trailer --gap-fill=0xFF -O binary ${ELF_FILE} ${BIN}
                           COMMAND ti-cst-sign-binary --binary ${BIN} --key ${SIGNING_KEY}
                           COMMAND ${CMAKE_OBJCOPY} --update-section=.header=${HEADER_BIN} ${ELF_FILE}
                           COMMAND ${CMAKE_OBJCOPY} --update-section=.trailer=${TRAILER_BIN} ${ELF_FILE}
                           COMMAND ${CMAKE_COMMAND} -E remove ${BIN}
                           COMMENT "Signing ${TARGET}" DEPENDS ${SIGNING_KEY})
    endif()
endfunction()
