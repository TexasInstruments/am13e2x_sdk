#
# CMake ARM clang/llvm toolchain file for M33
#

# Target definition
set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR ARM)
set(CMAKE_ASM_COMPILER_ARCHITECTURE_ID "ARM")

# ---------------------------------------
# TOOLCHAIN_PATH is passed in
# ---------------------------------------

set(TOOLCHAIN_BIN_DIR ${TOOLCHAIN_PATH}/bin)

# ---------------------------------------
# TOOLCHAIN EXECUTABLES
# ---------------------------------------

set(TOOLCHAIN_COMPILER_EXEC ${TOOLCHAIN_BIN_DIR}/iccarm)
set(TOOLCHAIN_ARCHIVER_EXEC ${TOOLCHAIN_BIN_DIR}/iarchive)
set(TOOLCHAIN_LINKER_EXEC ${TOOLCHAIN_BIN_DIR}/ilinkarm)
set(TOOLCHAIN_ASM_EXEC ${TOOLCHAIN_BIN_DIR}/iasmarm)
set(TOOLCHAIN_OBJCPY_EXEC ${TOOLCHAIN_BIN_DIR}/ielftool)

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
# M33 specific flags (Common for C and ASM)
# ~~~
set(M33_FLAGS "--cpu Cortex-M33.no_dsp --cdecp 0 --fpu VFPv5_sp --thumb")

# ~~~
# M33 specific C flags (Applicable only for C. Not for ASM)
# ~~~
set(M33_C_FLAGS "--aapcs vfp")

# ~~~
# Generic Object Flags (Common for C and ASM)
# ~~~
set(OBJECT_GEN_FLAGS "")

# ~~~
# Generic Object C Flags (Applicable only for C. Not for ASM)
# ~~~
set(OBJECT_GEN_C_FLAGS "--debug --warnings_are_errors --diag_warning=Pe186")
# suppress warnings
set(OBJECT_GEN_C_FLAGS "${OBJECT_GEN_C_FLAGS} --diag_suppress=Pe111")

# ~~~
# C Flags
# ~~~
set(CMAKE_C_FLAGS
    "${M33_FLAGS} ${M33_C_FLAGS} ${OBJECT_GEN_FLAGS} ${OBJECT_GEN_C_FLAGS}"
    CACHE INTERNAL "C Compiler options")

# ~~~
# ASM Flags
# ~~~
set(CMAKE_ASM_FLAGS
    "${M33_FLAGS} ${OBJECT_GEN_FLAGS}"
    CACHE INTERNAL "ASM Compiler options")

# ~~~
# Linker Flags
# ~~~
set(CMAKE_EXE_LINKER_FLAGS
    "--warnings_are_errors --silent --semihosting --redirect __write=__write_buffered --entry=__iar_program_start --vfe"
    CACHE STRING "IAR Linker Flags" FORCE)
set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} --diag_suppress=Li065")

# ~~~
# Archiver Flags
# ~~~
set(CMAKE_STATIC_LINKER_FLAGS
    "--fake_time"
    CACHE INTERNAL "IAR Archive flags")

# ---------------------------------------------------------------------------------------
# Set debug/release build configuration Options
# ---------------------------------------------------------------------------------------

# ~~~
# Options for DEBUG build
# ~~~
set(CMAKE_C_FLAGS_DEBUG
    "-D_DEBUG -Om"
    CACHE INTERNAL "C Compiler options for debug build type")
set(CMAKE_CXX_FLAGS_DEBUG
    "-D_DEBUG -Om"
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
# Release flags for IAR compiler
set(CMAKE_C_FLAGS_RELEASE
    "-Ohs --relaxed_fp --no_size_constraints" # High optimization for speed
    CACHE INTERNAL "C Compiler options for release build type")

set(CMAKE_CXX_FLAGS_RELEASE
    "-Ohs --relaxed_fp --no_size_constraints" # High optimization for speed
    CACHE INTERNAL "C++ Compiler options for release build type")

set(CMAKE_ASM_FLAGS_RELEASE
    ""
    CACHE INTERNAL "ASM Compiler options for release build type")

# ---------------------------------------------------------------------------------------
# Set compiler include paths and link libaries
# ---------------------------------------------------------------------------------------

# Add compiler standard lib include path
add_compile_options(-I${TOOLCHAIN_PATH}/include/c)

# ---------------------------------------------------------------------------------------
# Set compilers
# ---------------------------------------------------------------------------------------
set(CMAKE_C_COMPILER
    ${TOOLCHAIN_COMPILER_EXEC}${TOOLCHAIN_EXT}
    CACHE INTERNAL "C Compiler")
set(CMAKE_CXX_COMPILER
    ${TOOLCHAIN_COMPILER_EXEC}${TOOLCHAIN_EXT}
    CACHE INTERNAL "C++ Compiler")
set(CMAKE_ASM_COMPILER
    ${TOOLCHAIN_ASM_EXEC}${TOOLCHAIN_EXT}
    CACHE INTERNAL "ASM Compiler")
set(CMAKE_LINKER
    ${TOOLCHAIN_LINKER_EXEC}${TOOLCHAIN_EXT}
    CACHE INTERNAL "C Linker")
set(CMAKE_OBJCOPY
    ${TOOLCHAIN_OBJCPY_EXEC}
    CACHE INTERNAL "C Object Copy")
set(CMAKE_AR
    ${TOOLCHAIN_ARCHIVER_EXEC}
    CACHE FILEPATH "IAR Archive" FORCE)

# ---------------------------------#
# Set global variables for targets #
# ---------------------------------#

# ~~~
# Prefix to set map file for an executable. Use this in "target_link_options"
# Example usage:-
#   target_link_options(${EXECUTABLE} PUBLIC ${TOOLCHAIN_SET_MAP_PREFIX}${EXECUTABLE}.map)
# ~~~
set(TOOLCHAIN_SET_MAP_PREFIX
    "--map="
    CACHE INTERNAL "Prefix to set map file for the executable")

# ~~~
# Prefix to set the linker script for an executable. Use this in "target_link_options"
# Example usage:-
#   target_link_options(${EXECUTABLE} PUBLIC ${TOOLCHAIN_SET_LINKER_SCRIPT_PREFIX}<path/to/linker/script>${TOOLCHAIN_LINKER_SCRIPT_EXTENSION})
# ~~~

set(TOOLCHAIN_SET_LINKER_SCRIPT_PREFIX
    "--config="
    CACHE INTERNAL "Prefix to set linker script for the executable")

set(TOOLCHAIN_LINKER_SCRIPT_EXT
    "icf"
    CACHE INTERNAL "Linker script file extension")
