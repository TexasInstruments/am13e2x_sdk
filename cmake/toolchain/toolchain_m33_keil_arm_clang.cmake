#
# CMake ARM clang/llvm toolchain file for M33
#

# Target definition
set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR ARM)

# ---------------------------------------
# TOOLCHAIN_PATH is passed in
# ---------------------------------------

set(TOOLCHAIN_BIN_DIR ${TOOLCHAIN_PATH}/bin)

# Set system depended extensions
if(WIN32)
    set(TOOLCHAIN_EXT ".exe")
else()
    set(TOOLCHAIN_EXT "")
endif()

# Perform compiler test with static library
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
set(CMAKE_CXX_COMPILER_FORCED true)

# ~~~
# ---------------------------------------
# Compiler/Linker Flags
# ---------------------------------------
# ~~~

# ~~~
# M33 specific flags
# ~~~
set(M33_FLAGS "--target=arm-arm-none-eabi -mcpu=cortex-m33${TI_SDK_CPU_FEATURE} -mthumb")
if(TI_SDK_CPU_FPU_SUPPORT)
    set(M33_FLAGS "${M33_FLAGS} -mfpu=fpv5-sp-d16 -mfloat-abi=hard")
else()
    set(M33_FLAGS "${M33_FLAGS} -mfloat-abi=soft")
endif()

# ~~~
# Generic Object Flags
#
# ~~~
set(OBJECT_GEN_FLAGS "-g -fno-rtti -funsigned-char -fshort-enums -fshort-wchar")

# ~~~
# C Flags
# ~~~
set(CMAKE_C_FLAGS
    "${M33_FLAGS} ${OBJECT_GEN_FLAGS}"
    CACHE INTERNAL "C Compiler options")

# ~~~
# ASM Flags
# ~~~
set(CMAKE_ASM_FLAGS
    "${M33_FLAGS} ${OBJECT_GEN_FLAGS} -masm=auto -Wa,armasm,--diag_suppress=A1950W"
    CACHE INTERNAL "ASM Compiler options")

# ~~~
# Linker Flags
# --strict = "Report 'might fail" Conditions as Errors
# ~~~
set(CMAKE_EXE_LINKER_FLAGS
    "--strict --map"
    CACHE INTERNAL "Linker options")

# ---------------------------------------------------------------------------------------
# Set debug/release build configuration Options
# ---------------------------------------------------------------------------------------

# ~~~
# Options for DEBUG build
# ~~~
set(CMAKE_C_FLAGS_DEBUG
    "-O1 -D_DEBUG "
    CACHE INTERNAL "C Compiler options for debug build type")
set(CMAKE_ASM_FLAGS_DEBUG
    "-D_DEBUG"
    CACHE INTERNAL "ASM Compiler options for debug build type")
set(CMAKE_EXE_LINKER_FLAGS_DEBUG
    ""
    CACHE INTERNAL "Linker options for debug build type")

# ~~~
# Options for RELEASE build
# ~~~
set(CMAKE_C_FLAGS_RELEASE
    "-O3 "
    CACHE INTERNAL "C Compiler options for release build type")
set(CMAKE_ASM_FLAGS_RELEASE
    ""
    CACHE INTERNAL "ASM Compiler options for release build type")
set(CMAKE_EXE_LINKER_FLAGS_RELEASE
    ""
    CACHE INTERNAL "Linker options for release build type")

# ---------------------------------------------------------------------------------------
# Set compiler include paths and link libaries
# ---------------------------------------------------------------------------------------

# Add compiler standard lib include path
add_compile_options(-I${TOOLCHAIN_PATH}/include/c)

# ---------------------------------------------------------------------------------------
# Set compilers
# ---------------------------------------------------------------------------------------
set(CMAKE_C_COMPILER
    ${TOOLCHAIN_BIN_DIR}/armclang${TOOLCHAIN_EXT}
    CACHE INTERNAL "C Compiler")
set(CMAKE_CXX_COMPILER
    ${TOOLCHAIN_BIN_DIR}/armclang${TOOLCHAIN_EXT}
    CACHE INTERNAL "C++ Compiler")
set(CMAKE_ASM_COMPILER
    ${TOOLCHAIN_BIN_DIR}/armclang${TOOLCHAIN_EXT}
    CACHE INTERNAL "ASM Compiler")
set(CMAKE_LINKER
    ${TOOLCHAIN_BIN_DIR}/armlink${TOOLCHAIN_EXT}
    CACHE INTERNAL "C Linker")
set(CMAKE_AR
    ${TOOLCHAIN_BIN_DIR}/armar${TOOLCHAIN_EXT}
    CACHE INTERNAL "C Archiver")

# ---------------------------------#
# Set global variables for targets #
# ---------------------------------#

# ~~~
# Prefix to set map file for an executable. Use this in "target_link_options"
# Example usage:-
#   target_link_options(${EXECUTABLE} PUBLIC ${TOOLCHAIN_SET_MAP_PREFIX}${EXECUTABLE}.map)
# ~~~
set(TOOLCHAIN_SET_MAP_PREFIX
    "--list="
    CACHE INTERNAL "Prefix to set map file for the executable")

# ~~~
# Prefix to set the linker script for an executable. Use this in "target_link_options"
# Example usage:-
#   target_link_options(${EXECUTABLE} PUBLIC ${TOOLCHAIN_SET_LINKER_SCRIPT_PREFIX}<path/to/linker/script>${TOOLCHAIN_LINKER_SCRIPT_EXT})
# ~~~
set(TOOLCHAIN_SET_LINKER_SCRIPT_PREFIX
    "--scatter="
    CACHE INTERNAL "Prefix to set linker script for the executable")

set(TOOLCHAIN_LINKER_SCRIPT_EXT
    "sct"
    CACHE INTERNAL "Linker script file extension")
