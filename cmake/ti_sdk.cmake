# ~~~
# This file contains common functions and variables used by all cmake files.
# NOTE:
#  To avoid name conflicts with cmake built in functions and variables
# - functions are prefixed with ti_sdk
# - variables are prefixed with TI_SDK
# ~~~

enable_language(CXX C ASM)

set(CMAKE_EXECUTABLE_SUFFIX ".elf")

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# TIClang.cmake sets CMAKE_C_RESPONSE_FILE_LINK_FLAG to "-Xlinker" after compiler detection. tiarmar and tic29ar does not support "-Xlinker" on non-AIX OSes. Overriding here so that "@" is used as
# response-file prefix when the object list is too long. The flag pass-thru to linker is unaffected since this is hardcoded in toolchain_r52_ti_arm_clang.cmake
if(CMAKE_C_COMPILER_ID STREQUAL "TIClang")
    set(CMAKE_C_RESPONSE_FILE_LINK_FLAG "@")
    set(CMAKE_CXX_RESPONSE_FILE_LINK_FLAG "@")
    set(CMAKE_ASM_RESPONSE_FILE_LINK_FLAG "@")
endif()

# search path to find modules specified via include()
list(APPEND
     CMAKE_MODULE_PATH
     ${CMAKE_SOURCE_DIR}/source/arch
     ${CMAKE_SOURCE_DIR}/source/driverlib
     ${CMAKE_SOURCE_DIR}/source/hal
     ${CMAKE_SOURCE_DIR}/source/kernel/freertos
     ${CMAKE_SOURCE_DIR}/source/sdl
     ${CMAKE_SOURCE_DIR}/source/utils
     ${CMAKE_SOURCE_DIR}/ti_sdk_config/${TI_SDK_DEVICE})

include(${CMAKE_SOURCE_DIR}/source/device/${TI_SDK_DEVICE}/cmake/${TI_SDK_DEVICE}_ti_sdk.cmake)

# Define a variable with the upper case version of TI_SDK_CPU to be used in other cmake files
string(TOUPPER "${TI_SDK_CPU}" TI_SDK_CPU_UPPER)

# This function displays common variable values used by all cmake files
function(ti_sdk_show_config)

    message(STATUS "========================================================================================")
    message(STATUS "                                      CMake configs                                     ")
    message(STATUS "========================================================================================")
    message(STATUS "")
    message(STATUS "TI SDK configuration values,")
    message(STATUS "edit ./developer_config.mk to change TI_SDK_DEVICE & TI_SDK_KW_BUILD")
    ti_sdk_show_variable(TI_SDK_DEVICE)
    ti_sdk_show_variable(TI_SDK_CPU)
    ti_sdk_show_variable(TI_SDK_CPU_FEATURE)
    ti_sdk_show_variable(TI_SDK_CPU_FPU_SUPPORT)
    ti_sdk_show_variable(TI_SDK_CGT)
    ti_sdk_show_variable(TI_SDK_KW_BUILD)
    ti_sdk_show_variable(TI_SDK_CODE_COVERAGE)
    message(STATUS "")

    message(STATUS "TOOLCHAIN configuration values,")
    message(STATUS "edit ./imports_${TI_SDK_DEVICE}.mk to change TOOLCHAIN_PATH")
    ti_sdk_show_variable(CMAKE_TOOLCHAIN_FILE)
    ti_sdk_show_variable(TOOLCHAIN_PATH)
    message(STATUS "")

    message(STATUS "CMAKE configuration values,")
    message(STATUS "edit ./developer_config.mk to change CMAKE_BUILD_TYPE, CMAKE_VERBOSE_MAKEFILE")
    ti_sdk_show_variable(CMAKE_SOURCE_DIR)
    ti_sdk_show_variable(CMAKE_BUILD_TYPE)
    ti_sdk_show_variable(CMAKE_VERBOSE_MAKEFILE)
    message(STATUS "")

    message(STATUS "SysConfig configuration values,")
    message(STATUS "edit ./imports_${TI_SDK_DEVICE}.mk to change below variables")
    ti_sdk_show_variable(SYSCFG_PATH)
    message(STATUS "edit ./make/utils_commands.mk to change below variables")
    ti_sdk_show_variable(SYSCFG_NODE)
    message(STATUS "")

    message(STATUS "TI SDK configuration values,")
    message(STATUS "edit ./source/device/${TI_SDK_DEVICE}/cmake/${TI_SDK_DEVICE}_ti_sdk.cmake " "to change below variables")
    ti_sdk_show_variable(TI_SDK_CMAKE_BUILD_EXE_TARGETS)
    ti_sdk_show_variable(TI_SDK_CONFIG_LIST)
    ti_sdk_show_variable(TI_SDK_INCLUDE_AI)
    ti_sdk_show_variable(TI_SDK_INCLUDE_BOARD)
    ti_sdk_show_variable(TI_SDK_INCLUDE_BOARD_TIDA010997)
    ti_sdk_show_variable(TI_SDK_INCLUDE_COMPATIBILITY)
    ti_sdk_show_variable(TI_SDK_INCLUDE_COMPATIBILITY_STM32G4_HAL)
    ti_sdk_show_variable(TI_SDK_INCLUDE_CMSIS_CORE)
    ti_sdk_show_variable(TI_SDK_INCLUDE_CMSIS_DSP)
    ti_sdk_show_variable(TI_SDK_INCLUDE_DCL)
    ti_sdk_show_variable(TI_SDK_INCLUDE_DRIVERLIB)
    ti_sdk_show_variable(TI_SDK_INCLUDE_EEPROM_EMULATION)
    ti_sdk_show_variable(TI_SDK_INCLUDE_FLASHAPI)
    ti_sdk_show_variable(TI_SDK_INCLUDE_FREERTOS)
    ti_sdk_show_variable(TI_SDK_INCLUDE_HAL)
    ti_sdk_show_variable(TI_SDK_INCLUDE_LWIP)
    ti_sdk_show_variable(TI_SDK_INCLUDE_LWIP_IF_CPSW)
    ti_sdk_show_variable(TI_SDK_INCLUDE_MATHLIB_FASTRTS)
    ti_sdk_show_variable(TI_SDK_INCLUDE_MCAL)
    ti_sdk_show_variable(TI_SDK_INCLUDE_MCUBOOT)
    ti_sdk_show_variable(TI_SDK_INCLUDE_REALTIMELIB)
    ti_sdk_show_variable(TI_SDK_INCLUDE_SDL)
    ti_sdk_show_variable(TI_SDK_INCLUDE_SOLUTION_MOTOR_CONTROL)
    ti_sdk_show_variable(TI_SDK_INCLUDE_SOLUTION_ETHERCAT)
    ti_sdk_show_variable(TI_SDK_INCLUDE_TEMPLATES)
    ti_sdk_show_variable(TI_SDK_INCLUDE_TEST_IN_PACKAGE)
    message(STATUS "")
    message(STATUS "========================================================================================")
    message(STATUS "")
endfunction()

function(ti_sdk_show_variable VAR)
    if(DEFINED ${VAR})
        message(STATUS " ${VAR}=${${VAR}}")
    endif()
endfunction()

# ~~~
# This function sets the linker script and map file for the given target
#
# map file is generated in the CMAKE_CURRENT_BINARY_DIR with name as ${TARGET}.map
#
# Parameters,
# TARGET        target to apply the linker options
# LINKER_SCRIPT full path to the linker script file to use
# ~~~
function(ti_sdk_set_linker_script_and_map_file TARGET LINKER_SCRIPT)
    message(DEBUG "${TARGET} will use linker script ${LINKER_SCRIPT}")

    # this makes sure that when the linker script file changes, the executable is linked again
    set_target_properties(${TARGET} PROPERTIES LINK_DEPENDS ${LINKER_SCRIPT})

    target_link_options(${TARGET} PUBLIC ${TOOLCHAIN_SET_MAP_PREFIX}${CMAKE_CURRENT_BINARY_DIR}/${TARGET}.map)
    target_link_options(${TARGET} PUBLIC ${TOOLCHAIN_SET_LINKER_SCRIPT_PREFIX}${LINKER_SCRIPT})
endfunction()

# ~~~
# This function is called in library target to copy the library file to a "lib" folder
# This is needed to consume pre-built libraries with CCS projects
#
# Any additional TI-internal post-build steps (e.g. sections JSON generation and MemMap
# analysis) are handled by ti_sdk_library_post_build_internal_steps(), which is defined
# in cmake/ti_sdk_internal_functions.cmake (not packaged in SDK release).
#
# Parameters,
# TARGET              target to apply this function on
# TI_SDK_CHECK_MEMMAP optional flag; when present, the MemMap compliance checker is
#                     invoked on the generated sections JSON (TI-internal builds only)
# ~~~
function(ti_sdk_library_post_build_steps TARGET)
    cmake_parse_arguments(PARSE_ARGV
                          1
                          ARG
                          "TI_SDK_CHECK_MEMMAP"
                          ""
                          "")

    add_custom_command(TARGET ${TARGET}
                       POST_BUILD
                       COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:${TARGET}> "${CMAKE_BINARY_DIR}/../lib/${CMAKE_BUILD_TYPE}/lib${TARGET}_${TI_SDK_CPU}_${TI_SDK_CGT}.a")

    if(COMMAND ti_sdk_library_post_build_internal_steps)
        if(ARG_TI_SDK_CHECK_MEMMAP)
            ti_sdk_library_post_build_internal_steps(${TARGET} TI_SDK_CHECK_MEMMAP)
        else()
            ti_sdk_library_post_build_internal_steps(${TARGET})
        endif()
    endif()
endfunction()

# ~~~
# This function registers the linker script variables as target properties for the given target
#
# Parameters,
# TARGET   target to register the properties on
# LIST_VAR name of the variable that holds the list of linker script variable names
# ~~~
function(ti_sdk_register_linker_scripts TARGET LIST_VAR)
    foreach(LINKER_SCRIPT_VAR IN LISTS ${LIST_VAR})
        message(DEBUG "${LINKER_SCRIPT_VAR} = ${${LINKER_SCRIPT_VAR}}")
        set_target_properties(${TARGET} PROPERTIES ${LINKER_SCRIPT_VAR} ${${LINKER_SCRIPT_VAR}})
    endforeach()
endfunction()

# ~~~
# This function adds cmake commands, targets and dependencies to invoke sysconfig tool
# on the input ${SYSCONFIG_INPUT_FILE} for the target ${TARGET}
#
# Dependencies are setup such that if the ${SYSCONFIG_INPUT_FILE} input file is modified
# or the generated folder is removed, then the sysconfig tool is invoked
#
# The files are generated in ${CMAKE_CURRENT_SOURCE_DIR} and not in ${CMAKE_CURRENT_BINARY_DIR}
# so that they are easier to review by the developers
#
# when cmake target clean is called the generated folder is removed
# ~~~
function(ti_sdk_add_syscfg_file TARGET SYSCONFIG_INPUT_FILE)

    set(SYSCONFIG_OUTPUT_DIR ${CMAKE_CURRENT_SOURCE_DIR}/cmake_syscfg_generated)

    # get the list of sysconfig generated files, this function is defined in device specific cmake file located at source/device/${TI_SDK_DEVICE}/cmake/${TI_SDK_DEVICE}_ti_sdk.cmake
    ti_sdk_get_sys_config_generated_files(${SYSCONFIG_OUTPUT_DIR} SYSCONFIG_OUTPUT_C_FILES SYSCONFIG_OUTPUT_H_FILES)

    # Ensure the output directory exists
    file(MAKE_DIRECTORY ${SYSCONFIG_OUTPUT_DIR})

    # Collect all sysconfig meta files as dependencies. These are the .syscfg.js, .xdt, and .js files that sysconfig uses
    file(GLOB_RECURSE
         SYSCONFIG_META_FILES
         "${CMAKE_SOURCE_DIR}/source/.meta/*"
         "${CMAKE_SOURCE_DIR}/source/clocktree/.meta/*")

    # Create a custom command to run sysconfig
    # ~~~
    # TODO: Revert to following direct command once PMUX-4757 is resolved to add sysconfig CLI arg to suppress info messages
    # add_custom_command(OUTPUT ${SYSCONFIG_OUTPUT_C_FILES} ${SYSCONFIG_OUTPUT_H_FILES}
    #                    COMMAND ${SYSCFG_NODE} ${SYSCFG_PATH}/dist/cli.js --product ${CMAKE_SOURCE_DIR}/.metadata/product.json --quiet --treatWarningsAsErrors --output ${SYSCONFIG_OUTPUT_DIR}
    #                            ${SYSCONFIG_INPUT_FILE}
    #                    DEPENDS ${SYSCONFIG_INPUT_FILE})
    # ~~~
    # Workaround: Use CMake script mode with execute_process to filter out "info:" messages from sysconfig output while preserving error detection. See ti_sdk_run_sysconfig.cmake.
    add_custom_command(OUTPUT ${SYSCONFIG_OUTPUT_C_FILES} ${SYSCONFIG_OUTPUT_H_FILES}
                       COMMAND ${CMAKE_COMMAND} -DSYSCFG_NODE=${SYSCFG_NODE} -DSYSCFG_PATH=${SYSCFG_PATH} -DPRODUCT_JSON=${CMAKE_SOURCE_DIR}/.metadata/product.json -DOUTPUT_DIR=${SYSCONFIG_OUTPUT_DIR}
                               -DINPUT_FILE=${SYSCONFIG_INPUT_FILE} -P ${CMAKE_SOURCE_DIR}/cmake/ti_sdk_run_sysconfig.cmake
                       DEPENDS ${SYSCONFIG_INPUT_FILE} ${SYSCONFIG_META_FILES}
                       VERBATIM)

    # Make sure the generated folder is removed when cmake target is clean is called
    set_directory_properties(PROPERTIES ADDITIONAL_CLEAN_FILES ${SYSCONFIG_OUTPUT_DIR})

    # Add a custom target to represent the generation step. This makes it easier to create dependencies on the output files.
    add_custom_target(${TARGET}_sysconfig_gen DEPENDS ${SYSCONFIG_OUTPUT_C_FILES} ${SYSCONFIG_OUTPUT_H_FILES})

    # Add generated files and include path to the build target
    target_sources(${TARGET} PRIVATE ${SYSCONFIG_OUTPUT_C_FILES})
    target_include_directories(${TARGET} PUBLIC ${SYSCONFIG_OUTPUT_DIR})

    # Add dependency to make sure sysconfig tool is run before building the target
    add_dependencies(${TARGET} ${TARGET}_sysconfig_gen)
endfunction()

# Load internal-only post-build function definitions
if(EXISTS ${CMAKE_SOURCE_DIR}/cmake/ti_sdk_internal_functions.cmake)
    include(${CMAKE_SOURCE_DIR}/cmake/ti_sdk_internal_functions.cmake)
endif()

if(TI_SDK_CODE_COVERAGE)
    # This include file is valid only in TI developer environment
    include(${CMAKE_SOURCE_DIR}/cmake/ti_sdk_coverage.cmake)
else()
    # Explicitly define as empty so TI_SDK_COVERAGE_SUFFIX is always defined
    set(TI_SDK_COVERAGE_SUFFIX "")
endif()
