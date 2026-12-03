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
set(TI_SDK_INCLUDE_FLASHAPI ON)
if(EXISTS ${CMAKE_SOURCE_DIR}/source/kernel/freertos/portable/${TI_SDK_CGT}/${TI_SDK_CPU})
    set(TI_SDK_INCLUDE_FREERTOS ON)
endif()
set(TI_SDK_INCLUDE_HAL ON)
set(TI_SDK_INCLUDE_MATHLIB_FASTRTS ON)
set(TI_SDK_INCLUDE_MCUBOOT ON)
set(TI_SDK_REALTIMELIB_SUPPORTED_CGT ti_arm_clang iar_arm gcc_arm)
if(TI_SDK_CGT IN_LIST TI_SDK_REALTIMELIB_SUPPORTED_CGT)
    set(TI_SDK_INCLUDE_REALTIMELIB ON)
endif()
set(TI_SDK_INCLUDE_SDL ON)
set(TI_SDK_INCLUDE_SOLUTION_MOTOR_CONTROL ON)
# Disable template build for KW builds
if(TI_SDK_KW_BUILD STREQUAL "ON")
    set(TI_SDK_INCLUDE_TEMPLATES OFF)
else()
    # Both are off as we have already checked the build for AM2Cx
    set(TI_SDK_INCLUDE_TEMPLATES OFF)
endif()

# ~~~
# Return the list of sysconfig generated .c and .h files
# ~~~
function(ti_sdk_get_sys_config_generated_files
         SYSCONFIG_OUTPUT_DIR
         SYSCONFIG_OUTPUT_C_FILES
         SYSCONFIG_OUTPUT_H_FILES)

    # returns the variables SYSCONFIG_OUTPUT_C_FILES, SYSCONFIG_OUTPUT_H_FILES set with the values to the caller
    set(SYSCONFIG_OUTPUT_C_FILES
        ${SYSCONFIG_OUTPUT_DIR}/ti_sdk_dl_config.c
        ${SYSCONFIG_OUTPUT_DIR}/ti_sdk_hal_config.c
        ${SYSCONFIG_OUTPUT_DIR}/ti_sdk_sysconfig.c
        ${SYSCONFIG_OUTPUT_DIR}/ti_sdk_bootconfig.c
        PARENT_SCOPE)
    set(SYSCONFIG_OUTPUT_H_FILES
        ${SYSCONFIG_OUTPUT_DIR}/ti_sdk_dl_config.h
        ${SYSCONFIG_OUTPUT_DIR}/ti_sdk_hal_config.h
        ${SYSCONFIG_OUTPUT_DIR}/ti_sdk_sysconfig.h
        ${SYSCONFIG_OUTPUT_DIR}/ti_sdk_bootconfig.h
        PARENT_SCOPE)

endfunction()

# ~~~
# Sign's the executable represented by the target using either CyberShield Toolkit (ROM) or mcuboot_imgtool (MCUBOOT)
# ROM Signing Workflow (cst):
# 1. Extract clean binary from ELF (removes .header and .trailer sections)
# 2. Sign binary with cst --device am13e230x sign-binary to generate header, signed binary, and trailer
# 3. Update .header section in original ELF with signed header
# 4. Update .trailer section in original ELF with signed trailer
#
# MCUBOOT Signing Workflow (mcuboot_imgtool):
# 1. Extract clean binary from ELF (removes .header and .trailer sections)
# 2. Sign binary with mcuboot_imgtool sign --cmac 128 ... to generate complete signed image
# 3. Extract 32-byte header from start of signed image
# 4. Extract 24-byte trailer from end of signed image
# 5. Update .header and .trailer sections in original ELF
#
# Usage: ti_sdk_sign_executable(<target> <ROM|MCUBOOT> KEY_INDEX <n> IMG_VERSION <v> [SESSION <name>]
#                               [SESSION_PASSWORD <pw>])
# KEY_INDEX and IMG_VERSION are required and are supplied by the example's CMakeLists.txt.
# SESSION is optional: when empty or omitted, --dev-session is used. SESSION_PASSWORD is required with SESSION.
# ~~~
function(ti_sdk_sign_executable TARGET SIGNING_TYPE)
    cmake_parse_arguments(SIGN
                          ""
                          "KEY_INDEX;IMG_VERSION;SESSION;SESSION_PASSWORD"
                          ""
                          ${ARGN})

    if("${SIGN_KEY_INDEX}" STREQUAL "" OR "${SIGN_IMG_VERSION}" STREQUAL "")
        message(FATAL_ERROR "ti_sdk_sign_executable: KEY_INDEX and IMG_VERSION parameters required")
    endif()
    if(NOT
       "${SIGN_SESSION}"
       STREQUAL
       ""
       AND "${SIGN_SESSION_PASSWORD}" STREQUAL "")
        message(FATAL_ERROR "ti_sdk_sign_executable: SESSION_PASSWORD required when SESSION is specified")
    endif()

    if(NOT SIGNING_TYPE)
        message(FATAL_ERROR "ti_sdk_sign_executable: SIGNING_TYPE parameter required (ROM or MCUBOOT)")
    endif()

    set(ELF_FILE $<TARGET_FILE:${TARGET}>)
    set(TARGET_DIR $<TARGET_FILE_DIR:${TARGET}>)

    set(BIN ${TARGET_DIR}/${TARGET}_temp.bin)
    set(SIGNED_BIN ${TARGET_DIR}/${TARGET}.bin)

    if(SIGNING_TYPE STREQUAL "MCUBOOT")
        set(HEADER_BIN ${TARGET_DIR}/mcuboot_header.bin)
        set(TRAILER_BIN ${TARGET_DIR}/mcuboot_trailer.bin)
    else()
        set(HEADER_BIN ${TARGET_DIR}/rom_header.bin)
        set(TRAILER_BIN ${TARGET_DIR}/rom_trailer.bin)
    endif()

    unset(TI_CST_SIGN_BINARY CACHE)
    find_program(TI_CST_SIGN_BINARY NAMES ti_cst)

    if(NOT TI_CST_SIGN_BINARY)
        message(STATUS "${SIGNING_TYPE} signing requested but 'ti_cst' tool not found. Install CyberShield Toolkit (ti_cst) to enable ${SIGNING_TYPE} signing support. Skipping signing step.")
        return()
    endif()

    if("${SIGN_SESSION}" STREQUAL "")
        set(SESSION_ARGS --dev-session)
    else()
        set(SESSION_ARGS
            --session
            ${SIGN_SESSION}
            --session-password
            ${SIGN_SESSION_PASSWORD})
    endif()

    # The signing command is the same for every toolchain, only the way the ELF is converted to/patched from the binary differs
    if(SIGNING_TYPE STREQUAL "ROM")
        set(SIGN_COMMAND ${TI_CST_SIGN_BINARY} --device am13e230x sign-binary --binary ${BIN} ${SESSION_ARGS} --key-index ${SIGN_KEY_INDEX} --img-version ${SIGN_IMG_VERSION})
    else()
        set(SIGN_COMMAND ${TI_CST_SIGN_BINARY} --device am13e230x imgtool-sign ${SESSION_ARGS} --key-index ${SIGN_KEY_INDEX} --cmac 128 --img-version ${SIGN_IMG_VERSION} --align 1 --header-size 0x20
                         --slot-size 0x30000 --pad-header ${BIN} ${SIGNED_BIN})
    endif()

    if(TI_SDK_CGT STREQUAL "iar_arm")
        # IAR: ielftool has no --remove-section/--update-section, so the flow is: 1. ielftool cuts the image (slot start .. byte before the trailer, gaps filled with 0xFF) into a raw binary; the
        # .header/.trailer placeholders are the global (non-static) App_SignatureHeader/App_SignatureTrailer arrays defined by the example, which lie outside that range. 2. ti_cst signs the binary and
        # produces the header/trailer blobs. 3. ielftool --update_symbol writes the blobs back into the ELF (it only finds global symbols). __signed_image_start is exported by the signed ICF files and
        # is the first byte after the signature header. ielftool ranges are inclusive; "+0xFFFFFFFFFFFFFFFF" is the documented way to subtract 1 from a symbol
        set(IMAGE_RANGE "__signed_image_start-App_SignatureTrailer+0xFFFFFFFFFFFFFFFF")
        set(PATCHED_ELF ${TARGET_DIR}/${TARGET}_patched.elf)
        add_custom_command(TARGET ${TARGET}
                           POST_BUILD
                           COMMAND ${CMAKE_OBJCOPY} --fill 0xFF$<SEMICOLON>${IMAGE_RANGE} "--bin=${IMAGE_RANGE}" ${ELF_FILE} ${BIN}
                           COMMAND ${SIGN_COMMAND}
                           COMMAND ${CMAKE_OBJCOPY} ${ELF_FILE} ${PATCHED_ELF} --update_symbol "App_SignatureHeader,(${HEADER_BIN})" --update_symbol "App_SignatureTrailer,(${TRAILER_BIN})"
                           COMMAND ${CMAKE_COMMAND} -E rename ${PATCHED_ELF} ${ELF_FILE}
                           COMMAND ${CMAKE_COMMAND} -E remove ${BIN}
                           VERBATIM)
    elseif(TI_SDK_CGT STREQUAL "keil_arm_clang")
        # Keil: fromelf cannot edit sections, so use llvm-objcopy. Drop the armlink ER_* regions (header, trailer, BCR/BSL) and fill gaps with 0x00 to match the flashed ELF.
        unset(TI_SDK_LLVM_OBJCOPY CACHE)
        find_program(TI_SDK_LLVM_OBJCOPY
                     NAMES llvm-objcopy
                           llvm-objcopy-18
                           llvm-objcopy-19
                           llvm-objcopy-17)
        if(NOT TI_SDK_LLVM_OBJCOPY)
            message(STATUS "keil_arm_clang ${SIGNING_TYPE} signing requires 'llvm-objcopy' which was not found. Skipping signing step.")
            return()
        endif()
        add_custom_command(TARGET ${TARGET}
                           POST_BUILD
                           COMMAND ${TI_SDK_LLVM_OBJCOPY} --remove-section=ER_HEADER --remove-section=ER_TRAILER --remove-section=ER_BCR_CONFIG --remove-section=ER_BSL_CONFIG --gap-fill=0x00 -O binary
                                   ${ELF_FILE} ${BIN}
                           COMMAND ${SIGN_COMMAND}
                           COMMAND ${TI_SDK_LLVM_OBJCOPY} --update-section=ER_HEADER=${HEADER_BIN} ${ELF_FILE}
                           COMMAND ${TI_SDK_LLVM_OBJCOPY} --update-section=ER_TRAILER=${TRAILER_BIN} ${ELF_FILE}
                           COMMAND ${CMAKE_COMMAND} -E remove ${BIN}
                           VERBATIM)
    else()
        # ti_arm_clang, gcc_arm Also drop the NONMAIN config sections (0x6010xxxx), otherwise these data loadable sections are involved in the secure boot signing flow
        add_custom_command(TARGET ${TARGET}
                           POST_BUILD
                           COMMAND ${CMAKE_OBJCOPY} --remove-section=.header --remove-section=.trailer --remove-section=.BCRConfig --remove-section=.BSLConfig --gap-fill=0xFF -O binary ${ELF_FILE}
                                   ${BIN}
                           COMMAND ${SIGN_COMMAND}
                           COMMAND ${CMAKE_OBJCOPY} --update-section=.header=${HEADER_BIN} ${ELF_FILE}
                           COMMAND ${CMAKE_OBJCOPY} --update-section=.trailer=${TRAILER_BIN} ${ELF_FILE}
                           COMMAND ${CMAKE_COMMAND} -E remove ${BIN}
                           VERBATIM)
    endif()
endfunction()
