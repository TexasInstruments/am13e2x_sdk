#
# CMake ARM GCC toolchain file for M33
#

# Target definition
set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR ARM)
set(CMAKE_ASM_COMPILER_ARCHITECTURE_ID "ARM")

# ---------------------------------------
# TOOLCHAIN_PATH
# ---------------------------------------

set(TOOLCHAIN_BIN_DIR ${TOOLCHAIN_PATH}/bin)

# ---------------------------------------
# TOOLCHAIN EXECUTABLES
# ---------------------------------------

set(TOOLCHAIN_PREFIX "arm-none-eabi-")
set(TOOLCHAIN_COMPILER_EXEC ${TOOLCHAIN_BIN_DIR}/${TOOLCHAIN_PREFIX}gcc)
set(TOOLCHAIN_CXX_EXEC ${TOOLCHAIN_BIN_DIR}/${TOOLCHAIN_PREFIX}g++)
set(TOOLCHAIN_ARCHIVER_EXEC ${TOOLCHAIN_BIN_DIR}/${TOOLCHAIN_PREFIX}ar)
set(TOOLCHAIN_LINKER_EXEC ${TOOLCHAIN_BIN_DIR}/${TOOLCHAIN_PREFIX}ld)
set(TOOLCHAIN_ASM_EXEC ${TOOLCHAIN_BIN_DIR}/${TOOLCHAIN_PREFIX}as)
set(TOOLCHAIN_OBJCPY_EXEC ${TOOLCHAIN_BIN_DIR}/${TOOLCHAIN_PREFIX}objcopy)
set(TOOLCHAIN_OBJDUMP_EXEC ${TOOLCHAIN_BIN_DIR}/${TOOLCHAIN_PREFIX}objdump)
set(TOOLCHAIN_SIZE_EXEC ${TOOLCHAIN_BIN_DIR}/${TOOLCHAIN_PREFIX}size)
set(TOOLCHAIN_NM_EXEC ${TOOLCHAIN_BIN_DIR}/${TOOLCHAIN_PREFIX}nm)

# Set system dependent extensions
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
set(M33_FLAGS "-march=armv8.1-m.main${TI_SDK_CPU_FEATURE} -mthumb")

if(TI_SDK_CPU_FPU_SUPPORT)
    set(M33_FLAGS "${M33_FLAGS} -mfpu=fpv5-sp-d16 -mfloat-abi=hard")
else()
    set(M33_FLAGS "${M33_FLAGS} -mfloat-abi=soft")
endif()

# ~~~
# Generic Object Flags (Common for C and ASM)
# ~~~

# The -fno-branch-count-reg is for GCC Compiler to avoid Low Overhead Branch Intrinsics by hardware accelerated loops, since some of these are not supported on m33. The armv8.1 is a general
# specification that builds for a superset class of devices, but some assembly instructions like  < dls lr,lr > which work fine for r55 and other devices, do not work for m33. This is a known problem
# with Generic GCC Compilers, you can see the dls instruction is entirely absent from m33 instruction set Link, hence we bypass this via the below included flag.
# https://developer.arm.com/documentation/100235/0003/the-cortex-m33-instruction-set/cortex-m33-instructions Fix Reference Link : https://gcc.gnu.org/onlinedocs/gcc-9.4.0/gcc/Optimize-Options.html

set(OBJECT_GEN_FLAGS "-ffunction-sections -fdata-sections -fno-branch-count-reg")

# ~~~
# Generic Object C Flags (Applicable only for C. Not for ASM)
# ~~~
set(OBJECT_GEN_C_FLAGS
    "-Wall -Werror -g -std=c11 -Wno-unused-variable -Wno-pedantic  -Wno-format -Wno-comment -Wno-memset-elt-size -Wno-pointer-to-int-cast -Wno-maybe-uninitialized -Wno-implicit-function-declaration -Wno-attributes -Wno-unused-function"
)
# ~~~
# C Flags
# ~~~
set(CMAKE_C_FLAGS
    "${M33_FLAGS} ${M33_C_FLAGS} ${OBJECT_GEN_FLAGS} ${OBJECT_GEN_C_FLAGS}"
    CACHE INTERNAL "C Compiler options")

# ~~~
# C++ Flags
# ~~~
set(CMAKE_CXX_FLAGS
    "${M33_FLAGS} ${OBJECT_GEN_FLAGS} -fno-exceptions -fno-rtti"
    CACHE INTERNAL "C++ Compiler options")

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
    "-Wl,--gc-sections -Wl,--fatal-warnings"
    CACHE STRING "GCC Linker Flags" FORCE)

# ~~~
# Archiver Flags
# ~~~
set(CMAKE_STATIC_LINKER_FLAGS
    "-D"
    CACHE INTERNAL "GCC Archive flags")

# ---------------------------------------------------------------------------------------
# Set debug/release build configuration Options
# ---------------------------------------------------------------------------------------

# ~~~
# Options for DEBUG build
# ~~~
set(CMAKE_C_FLAGS_DEBUG
    "-D_DEBUG -Og"
    CACHE INTERNAL "C Compiler options for debug build type")
set(CMAKE_CXX_FLAGS_DEBUG
    "-D_DEBUG -Og"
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
    "-O3 "
    CACHE INTERNAL "C Compiler options for release build type")

set(CMAKE_CXX_FLAGS_RELEASE
    "-O3 "
    CACHE INTERNAL "C++ Compiler options for release build type")

set(CMAKE_ASM_FLAGS_RELEASE
    ""
    CACHE INTERNAL "ASM Compiler options for release build type")

set(CMAKE_EXE_LINKER_FLAGS_RELEASE
    ""
    CACHE INTERNAL "Linker options for release build type")

# ---------------------------------------------------------------------------------------
# Set compilers
# ---------------------------------------------------------------------------------------
set(CMAKE_C_COMPILER
    ${TOOLCHAIN_COMPILER_EXEC}${TOOLCHAIN_EXT}
    CACHE INTERNAL "C Compiler")
set(CMAKE_CXX_COMPILER
    ${TOOLCHAIN_CXX_EXEC}${TOOLCHAIN_EXT}
    CACHE INTERNAL "C++ Compiler")
set(CMAKE_ASM_COMPILER
    ${TOOLCHAIN_COMPILER_EXEC}${TOOLCHAIN_EXT}
    CACHE INTERNAL "ASM Compiler")
set(CMAKE_LINKER
    ${TOOLCHAIN_LINKER_EXEC}${TOOLCHAIN_EXT}
    CACHE INTERNAL "C Linker")
set(CMAKE_OBJCOPY
    ${TOOLCHAIN_OBJCPY_EXEC}${TOOLCHAIN_EXT}
    CACHE INTERNAL "C Object Copy")
set(CMAKE_OBJDUMP
    ${TOOLCHAIN_OBJDUMP_EXEC}${TOOLCHAIN_EXT}
    CACHE INTERNAL "C Object Dump")
set(CMAKE_AR
    ${TOOLCHAIN_ARCHIVER_EXEC}${TOOLCHAIN_EXT}
    CACHE FILEPATH "GCC Archiver" FORCE)
set(CMAKE_RANLIB
    "${TOOLCHAIN_BIN_DIR}/${TOOLCHAIN_PREFIX}ranlib${TOOLCHAIN_EXT}"
    CACHE FILEPATH "GCC Ranlib" FORCE)

# ---------------------------------#
# Set global variables for targets #
# ---------------------------------#

# ~~~
# Prefix to set map file for an executable. Use this in "target_link_options"
# Example usage:-
#   target_link_options(${EXECUTABLE} PUBLIC ${TOOLCHAIN_SET_MAP_PREFIX}${EXECUTABLE}.map)
# ~~~
set(TOOLCHAIN_SET_MAP_PREFIX
    "-Wl,-Map="
    CACHE INTERNAL "Prefix to set map file for the executable")

# ~~~
# Prefix to set the linker script for an executable. Use this in "target_link_options"
# Example usage:-
#   target_link_options(${EXECUTABLE} PUBLIC ${TOOLCHAIN_SET_LINKER_SCRIPT_PREFIX}<path/to/linker/script>${TOOLCHAIN_LINKER_SCRIPT_EXT})
# ~~~
set(TOOLCHAIN_SET_LINKER_SCRIPT_PREFIX
    "-T"
    CACHE INTERNAL "Prefix to set linker script for the executable")

set(TOOLCHAIN_LINKER_SCRIPT_EXT
    "ld"
    CACHE INTERNAL "Linker script file extension")

# sys specifications
set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} --specs=rdimon.specs -nostartfiles -lrdimon -e Reset_Handler")

# ~~~
# Override link command to wrap ALL objects and libraries in --start-group/--end-group
# This is necessary for GCC ARM linker to resolve circular dependencies between
# static libraries (e.g. ti_sdk_cfg_default calling Log_Init from utils_nortos).
#
# IMPORTANT: Ninja generator folds <LINK_LIBRARIES> into the response file (.rsp)
# together with <OBJECTS>, so a template like:
#   ... <OBJECTS> -o <TARGET> -Wl,--start-group <LINK_LIBRARIES> -Wl,--end-group
# results in an EMPTY group because <LINK_LIBRARIES> is already in the .rsp.
#
# The correct approach is to wrap the entire response file (objects + libraries)
# inside --start-group/--end-group by placing the group flags in <LINK_FLAGS>
# position (before <OBJECTS>) and after <TARGET>. Since <LINK_FLAGS> is NOT
# folded into the .rsp, we use the CMAKE_EXE_LINKER_FLAGS to inject --start-group
# before the .rsp and close it after -o <TARGET> via a post-target flag.
#
# Simplest correct fix: put --start-group before <OBJECTS> and --end-group after
# <LINK_LIBRARIES> in the template. Ninja will fold both <OBJECTS> and
# <LINK_LIBRARIES> into the same .rsp, so the group wraps the entire .rsp content.
# ~~~
set(CMAKE_C_LINK_EXECUTABLE
    "<CMAKE_C_COMPILER> <FLAGS> <CMAKE_C_LINK_FLAGS> <LINK_FLAGS> -Wl,--start-group <OBJECTS> <LINK_LIBRARIES> -Wl,--end-group -o <TARGET>"
    CACHE STRING "C link command" FORCE)

set(CMAKE_CXX_LINK_EXECUTABLE
    "<CMAKE_CXX_COMPILER> <FLAGS> <CMAKE_CXX_LINK_FLAGS> <LINK_FLAGS> -Wl,--start-group <OBJECTS> <LINK_LIBRARIES> -Wl,--end-group -o <TARGET>"
    CACHE STRING "C++ link command" FORCE)

# Add -D flag to prevent the Ranlib Archive Indexer from re-introducing timestamps that were removed during Archiving
set(CMAKE_C_ARCHIVE_FINISH "<CMAKE_RANLIB> -D <TARGET>")
set(CMAKE_ASM_ARCHIVE_FINISH "<CMAKE_RANLIB> -D <TARGET>")
set(CMAKE_CXX_ARCHIVE_FINISH "<CMAKE_RANLIB> -D <TARGET>")
