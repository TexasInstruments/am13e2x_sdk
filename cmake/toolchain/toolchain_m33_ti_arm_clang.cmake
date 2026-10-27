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

# ~~~
# ---------------------------------------
# Compiler/Linker Flags
# ---------------------------------------
# ~~~

# ~~~
# M33 specific flags
# ~~~
set(M33_FLAGS "-mcpu=cortex-m33${TI_SDK_CPU_FEATURE} -mthumb") # TI_SDK_CPU_FEATURE is passed in from make

if(TI_SDK_CPU_FPU_SUPPORT)
    set(M33_FLAGS "${M33_FLAGS} -mfpu=fpv5-sp-d16 -mfloat-abi=hard")
else()
    set(M33_FLAGS "${M33_FLAGS} -mfloat-abi=soft")
endif()

# ~~~
# Generic Object Flags
#
# -Werror-implicit-function-declaration is explicitly needed to treat this warning as error
# ~~~
set(OBJECT_GEN_FLAGS "-g -Wall -Wextra -Wtautological-unsigned-zero-compare -Werror -Werror-implicit-function-declaration -Wno-unused-function")
# suppress warnings
set(OBJECT_GEN_FLAGS "${OBJECT_GEN_FLAGS} -Wno-unused-parameter")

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
    "${M33_FLAGS} ${OBJECT_GEN_FLAGS}"
    CACHE INTERNAL "ASM Compiler options")

# ~~~
# Linker Flags
#
# 10063: Suppresses [entry-point symbol other than "_c_int00" specified]
# 10247:Promotes warning of an output section has no SECTIONS placement in linker as an error
# ~~~
set(CMAKE_EXE_LINKER_FLAGS
    "-Wl,--diag_suppress=10063 -Wl,--rom_model -Wl,--reread_libs -Wl,--warn_sections -Wl,--diag_error=10247"
    CACHE INTERNAL "Linker options")

# ---------------------------------------------------------------------------------------
# Set debug/release build configuration Options
# ---------------------------------------------------------------------------------------

# ~~~
# Options for DEBUG build
# ~~~
set(CMAKE_C_FLAGS_DEBUG
    "-Og -D_DEBUG "
    CACHE INTERNAL "C Compiler options for debug build type")
set(CMAKE_CXX_FLAGS_DEBUG
    "-Og -D_DEBUG"
    CACHE INTERNAL "C++ Compiler options for debug build type")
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
    "-O3 -ffast-math -finline-functions"
    CACHE INTERNAL "C Compiler options for release build type")
set(CMAKE_CXX_FLAGS_RELEASE
    "-O3 -ffast-math "
    CACHE INTERNAL "C++ Compiler options for release build type")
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
    ${TOOLCHAIN_BIN_DIR}/tiarmclang${TOOLCHAIN_EXT}
    CACHE INTERNAL "C Compiler")
set(CMAKE_CXX_COMPILER
    ${TOOLCHAIN_BIN_DIR}/tiarmclang${TOOLCHAIN_EXT}
    CACHE INTERNAL "C++ Compiler")
set(CMAKE_ASM_COMPILER
    ${TOOLCHAIN_BIN_DIR}/tiarmclang${TOOLCHAIN_EXT}
    CACHE INTERNAL "ASM Compiler")
set(CMAKE_LINKER
    ${TOOLCHAIN_BIN_DIR}/tiarmclang${TOOLCHAIN_EXT}
    CACHE INTERNAL "C Linker")
set(CMAKE_OBJCOPY
    ${TOOLCHAIN_BIN_DIR}/tiarmobjcopy${TOOLCHAIN_EXT}
    CACHE INTERNAL "C Object Copy")
set(TOOLCHAIN_READELF
    ${TOOLCHAIN_BIN_DIR}/tiarmreadelf${TOOLCHAIN_EXT}
    CACHE INTERNAL "ELF section reader")

# ---------------------------------#
# Set global variables for targets #
# ---------------------------------#

# ~~~
# Prefix to set map file for an executable. Use this in "target_link_options"
# Example usage:-
#   target_link_options(${EXECUTABLE} PUBLIC ${TOOLCHAIN_SET_MAP_PREFIX}${EXECUTABLE}.map)
# ~~~
set(TOOLCHAIN_SET_MAP_PREFIX
    "-Wl,--map_file="
    CACHE INTERNAL "Prefix to set map file for the executable")

# ~~~
# Prefix to set the linker script for an executable. Use this in "target_link_options"
# Example usage:-
#   target_link_options(${EXECUTABLE} PUBLIC ${TOOLCHAIN_SET_LINKER_SCRIPT_PREFIX}<path/to/linker/script>${TOOLCHAIN_LINKER_SCRIPT_EXT})
# ~~~
set(TOOLCHAIN_SET_LINKER_SCRIPT_PREFIX
    "-Wl,"
    CACHE INTERNAL "Prefix to set linker script for the executable")

set(TOOLCHAIN_LINKER_SCRIPT_EXT
    "cmd"
    CACHE INTERNAL "Linker script file extension")
