
#
# This defines make variables which a user will likely change based
# on their day to day development needs
#

# Valid values: folder names under source/device/
TI_SDK_DEVICE?=am13e230x

#
# IMPORTANT: you MUST do `make clean` and then build for changes to this flag to take effect
#
# when ON, both libraries and executables (examples, test) are built using cmake
# when OFF, only libraries are built using cmake
#
# if you only use IDE projects you can keep this flag as OFF
#
TI_SDK_CMAKE_BUILD_EXE_TARGETS?=ON

# Valid values: ON, OFF
CMAKE_VERBOSE_MAKEFILE?=OFF

# Valid values: FATAL, ERROR, WARNING, NOTICE, STATUS, VERBOSE, DEBUG, TRACE
CMAKE_LOG_LEVEL?=NOTICE

#
# Variables below are only for TI internal use, do not modify
#

# Valid values: OFF, ON
TI_SDK_KW_BUILD?=OFF

#
# Enable code coverage instrumentation for dynamic analysis.
# When ON, coverage variant libraries (<lib>_coverage) are built with
# instrumentation flags and tests link against them.
#
# Valid values: OFF, ON
TI_SDK_CODE_COVERAGE?=OFF