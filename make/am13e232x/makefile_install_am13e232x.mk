
#
# Install targets for am13e232x : m33 : ti_arm_clang : debug
#

ifeq ($(M33_TI_ARM_CLANG_BUILD_ENABLE),y)
install-debug: install-m33_ti_arm_clang_debug
endif
install-m33_ti_arm_clang_debug:
	@$(MAKE) -s install-run CMAKE_BUILD_PATH=build/am13e232x/m33_ti_arm_clang_debug

ifeq ($(M33_TI_ARM_CLANG_BUILD_ENABLE),y)
install-binaries-debug: install-binaries-m33_ti_arm_clang_debug
endif
install-binaries-m33_ti_arm_clang_debug:
	@$(MAKE) -s install-run-binaries CMAKE_BUILD_PATH=build/am13e232x/m33_ti_arm_clang_debug

#
# Install targets for am13e232x : m33 : ti_arm_clang : release
#

ifeq ($(M33_TI_ARM_CLANG_BUILD_ENABLE),y)
install-release: install-m33_ti_arm_clang_release
endif
install-m33_ti_arm_clang_release:
	@$(MAKE) -s install-run CMAKE_BUILD_PATH=build/am13e232x/m33_ti_arm_clang_release

ifeq ($(M33_TI_ARM_CLANG_BUILD_ENABLE),y)
install-binaries-release: install-binaries-m33_ti_arm_clang_release
endif
install-binaries-m33_ti_arm_clang_release:
	@$(MAKE) -s install-run-binaries CMAKE_BUILD_PATH=build/am13e232x/m33_ti_arm_clang_release

#
# Install targets for am13e232x : m33 : iar_arm : debug
#

ifeq ($(M33_IAR_ARM_BUILD_ENABLE),y)
install-debug: install-m33_iar_arm_debug
endif
install-m33_iar_arm_debug:
	@$(MAKE) -s install-run CMAKE_BUILD_PATH=build/am13e232x/m33_iar_arm_debug

ifeq ($(M33_IAR_ARM_BUILD_ENABLE),y)
install-binaries-debug: install-binaries-m33_iar_arm_debug
endif
install-binaries-m33_iar_arm_debug:
	@$(MAKE) -s install-run-binaries CMAKE_BUILD_PATH=build/am13e232x/m33_iar_arm_debug

#
# Install targets for am13e232x : m33 : iar_arm : release
#

ifeq ($(M33_IAR_ARM_BUILD_ENABLE),y)
install-release: install-m33_iar_arm_release
endif
install-m33_iar_arm_release:
	@$(MAKE) -s install-run CMAKE_BUILD_PATH=build/am13e232x/m33_iar_arm_release

ifeq ($(M33_IAR_ARM_BUILD_ENABLE),y)
install-binaries-release: install-binaries-m33_iar_arm_release
endif
install-binaries-m33_iar_arm_release:
	@$(MAKE) -s install-run-binaries CMAKE_BUILD_PATH=build/am13e232x/m33_iar_arm_release

#
# Install targets for am13e232x : m33 : gcc_arm : debug
#

ifeq ($(M33_GCC_ARM_BUILD_ENABLE),y)
install-debug: install-m33_gcc_arm_debug
endif
install-m33_gcc_arm_debug:
	@$(MAKE) -s install-run CMAKE_BUILD_PATH=build/am13e232x/m33_gcc_arm_debug

ifeq ($(M33_GCC_ARM_BUILD_ENABLE),y)
install-binaries-debug: install-binaries-m33_gcc_arm_debug
endif
install-binaries-m33_gcc_arm_debug:
	@$(MAKE) -s install-run-binaries CMAKE_BUILD_PATH=build/am13e232x/m33_gcc_arm_debug

#
# Install targets for am13e232x : m33 : gcc_arm : release
#

ifeq ($(M33_GCC_ARM_BUILD_ENABLE),y)
install-release: install-m33_gcc_arm_release
endif
install-m33_gcc_arm_release:
	@$(MAKE) -s install-run CMAKE_BUILD_PATH=build/am13e232x/m33_gcc_arm_release

ifeq ($(M33_GCC_ARM_BUILD_ENABLE),y)
install-binaries-release: install-binaries-m33_gcc_arm_release
endif
install-binaries-m33_gcc_arm_release:
	@$(MAKE) -s install-run-binaries CMAKE_BUILD_PATH=build/am13e232x/m33_gcc_arm_release

#
# Install targets for am13e232x : m33 : keil_arm_clang : debug
#

ifeq ($(M33_KEIL_ARM_CLANG_BUILD_ENABLE),y)
install-debug: install-m33_keil_arm_clang_debug
endif
install-m33_keil_arm_clang_debug:
	@$(MAKE) -s install-run CMAKE_BUILD_PATH=build/am13e232x/m33_keil_arm_clang_debug

ifeq ($(M33_KEIL_ARM_CLANG_BUILD_ENABLE),y)
install-binaries-debug: install-binaries-m33_keil_arm_clang_debug
endif
install-binaries-m33_keil_arm_clang_debug:
	@$(MAKE) -s install-run-binaries CMAKE_BUILD_PATH=build/am13e232x/m33_keil_arm_clang_debug

#
# Install targets for am13e232x : m33 : keil_arm_clang : release
#

ifeq ($(M33_KEIL_ARM_CLANG_BUILD_ENABLE),y)
install-release: install-m33_keil_arm_clang_release
endif
install-m33_keil_arm_clang_release:
	@$(MAKE) -s install-run CMAKE_BUILD_PATH=build/am13e232x/m33_keil_arm_clang_release

ifeq ($(M33_KEIL_ARM_CLANG_BUILD_ENABLE),y)
install-binaries-release: install-binaries-m33_keil_arm_clang_release
endif
install-binaries-m33_keil_arm_clang_release:
	@$(MAKE) -s install-run-binaries CMAKE_BUILD_PATH=build/am13e232x/m33_keil_arm_clang_release

