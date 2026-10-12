export TI_SDK_PATH=$(CURDIR)
include developer_config.mk
include make/host_os.mk
include imports_$(TI_SDK_DEVICE).mk
include make/utils_commands.mk

all: debug release

clean: clean-debug clean-release

help:
	@$(ECHO) "help            Show help message"
	@$(ECHO) "all             Build debug and release profile"
	@$(ECHO) "debug           Build debug profile"
	@$(ECHO) "release         Build release profile"
	@$(ECHO) "clean           Remove debug and release profile build folders"
	@$(ECHO) "showcfg         Show build options"
	@$(ECHO) "showtargets     Show commands to build CMake targets"
	@$(ECHO) "cmake-genfiles  Generate CMake build files"
	@$(ECHO) "cmake-clean     Clean CMake build files"
	@$(ECHO) "syscfg-gui      Launch SysConfig GUI"
ifeq ($(OS_NAME),WINDOWS)
	@$(ECHO) "map-sdk-drive     Map $(TI_SDK_PATH) to T:\"
	@$(ECHO) "unmap-sdk-drive   UnMap $(TI_SDK_PATH) from T:\"
endif

-include make/$(TI_SDK_DEVICE)/makefile_$(TI_SDK_DEVICE).mk
-include make/$(TI_SDK_DEVICE)/makefile_commands_$(TI_SDK_DEVICE).mk

showcfg:
	@$(ECHO) ========================================================================================
	@$(ECHO) "                                  makefile configs                                    "
	@$(ECHO) ========================================================================================
	@$(ECHO) Current makefile build config, edit ./developer_config.mk to change
	@$(ECHO) .
	@$(ECHO) TI_SDK_DEVICE=$(TI_SDK_DEVICE)
	@$(ECHO) TI_SDK_KW_BUILD=$(TI_SDK_KW_BUILD)
	@$(ECHO) TI_SDK_CODE_COVERAGE=$(TI_SDK_CODE_COVERAGE)
	@$(ECHO) CMAKE_VERBOSE_MAKEFILE=$(CMAKE_VERBOSE_MAKEFILE)
	@$(ECHO) CMAKE_LOG_LEVEL=$(CMAKE_LOG_LEVEL)
	@$(ECHO) ========================================================================================
	@$(ECHO) .
ifeq ($(filter $(CMAKE_LOG_LEVEL),FATAL ERROR WARNING NOTICE),$(CMAKE_LOG_LEVEL))
	@$(ECHO) "CMAKE_LOG_LEVEL=$(CMAKE_LOG_LEVEL) is too high, setting to STATUS to show CMake config values"
	@$(MAKE) -s cmake-genfiles CMAKE_LOG_LEVEL=STATUS
else
	@$(MAKE) -s cmake-genfiles
endif

cmake-clean: cmake-genfiles
cmake-clean: cmake-clean-debug cmake-clean-release

cmake-genfiles: cmake-genfiles-debug cmake-genfiles-release

showtargets: cmake-genfiles
showtargets: showtargets-debug showtargets-release

ifeq ($(OS_NAME),WINDOWS)
map-sdk-drive:
	@if not exist T:\ ( \
		subst T: $(TI_SDK_PATH) >nul 2>&1 && $(ECHO) Drive T:\ mapped to $(TI_SDK_PATH) \
	) else ( \
		$(ECHO) WARNING: Drive T:\ already mapped\
	)
endif

ifeq ($(OS_NAME),WINDOWS)
unmap-sdk-drive:
	@if exist T:\ ( \
			subst T: /D >nul 2>&1 && $(ECHO) Drive T:\ unmapped \
	) else ( \
			$(ECHO) Drive T:\ is not currently mapped \
	)
endif

.PHONY: build
build: # Do not call this target directly
	@$(ECHO) .
	@$(ECHO) Building at $(CMAKE_BUILD_PATH)
	@$(ECHO) .
	cmake --build $(CMAKE_BUILD_PATH)

build-clean: # Do not call this target directly
	@$(ECHO) Cleaning build at $(CMAKE_BUILD_PATH)
	-$(RMDIR) $(CMAKE_BUILD_PATH)

build-cmake-clean: # Do not call this target directly
	@$(ECHO) Cleaning CMake build at $(CMAKE_BUILD_PATH)
	@cmake --build $(CMAKE_BUILD_PATH) --target clean

ifeq ($(OS_NAME),WINDOWS)
ADDITIONAL_CMAKE_FLAGS := -DCMAKE_MAKE_PROGRAM=$(TI_SDK_PATH)\tools\ninja.exe
else
ADDITIONAL_CMAKE_FLAGS :=
endif

cmake-genfiles-run: # Do not call this target directly
	@$(ECHO) .
	@$(ECHO) Generating cmake files at $(CMAKE_BUILD_PATH)
	@$(ECHO) .
	@cmake -B $(CMAKE_BUILD_PATH) \
		-DCMAKE_BUILD_TYPE=$(CMAKE_BUILD_TYPE) \
		-DTI_SDK_DEVICE=$(TI_SDK_DEVICE) \
		-DTI_SDK_KW_BUILD=$(TI_SDK_KW_BUILD) \
		-DTI_SDK_CODE_COVERAGE=$(TI_SDK_CODE_COVERAGE) \
		-DTI_SDK_CPU=$(TI_SDK_CPU) \
		-DTI_SDK_CPU_FEATURE=$(TI_SDK_CPU_FEATURE) \
		-DTI_SDK_CPU_FPU_SUPPORT=$(TI_SDK_CPU_FPU_SUPPORT) \
		-DTI_SDK_CGT=$(TI_SDK_CGT) \
		-DTOOLCHAIN_PATH=$(TOOLCHAIN_PATH) \
		-DTI_SDK_CMAKE_BUILD_EXE_TARGETS=$(TI_SDK_CMAKE_BUILD_EXE_TARGETS) \
		-DSYSCFG_NODE=$(SYSCFG_NODE) \
		-DSYSCFG_PATH=$(SYSCFG_PATH) \
		-DCMAKE_TOOLCHAIN_FILE=$(CMAKE_TOOLCHAIN_FILE) \
		-DCMAKE_VERBOSE_MAKEFILE=$(CMAKE_VERBOSE_MAKEFILE) \
		$(ADDITIONAL_CMAKE_FLAGS) \
		--graphviz=$(CMAKE_BUILD_PATH)/cmake_graph.dot \
		--log-level=$(CMAKE_LOG_LEVEL) \
		-G "Ninja"
	-@dot -Tsvg -o $(CMAKE_BUILD_PATH)/cmake_graph.svg $(CMAKE_BUILD_PATH)/cmake_graph.dot

showtargets-run: # Do not call this target directly
	@$(ECHO) .
	@$(ECHO) Build targets for $(CMAKE_BUILD_PATH),
	@$(ECHO) .
ifeq ($(OS_NAME),WINDOWS)
	@PowerShell make/cmake_showtargets.ps1 $(CMAKE_BUILD_PATH)
else
	@cmake --build $(CMAKE_BUILD_PATH) -t help | grep -E "\.elf|\.a" | cut -f1 -d":" | sed -e "s/^/cmake --build $(subst /,\/, $(CMAKE_BUILD_PATH)) --target /"
endif

# This include file is valid only in TI developer environment
-include make/ti_internal.mk
