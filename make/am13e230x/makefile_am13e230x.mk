
#
# Make targets for am13e230x : m33 : ti_arm_clang : debug
#

ifeq ($(M33_TI_ARM_CLANG_BUILD_ENABLE),y)
debug: build-m33_ti_arm_clang_debug
endif
build-m33_ti_arm_clang_debug: cmake-genfiles-m33_ti_arm_clang_debug
	@$(MAKE) -s build CMAKE_BUILD_PATH=build/am13e230x/m33_ti_arm_clang_debug

ifeq ($(M33_TI_ARM_CLANG_BUILD_ENABLE),y)
clean-debug: clean-m33_ti_arm_clang_debug
endif
clean-m33_ti_arm_clang_debug:
	@$(MAKE) -s build-clean CMAKE_BUILD_PATH=build/am13e230x/m33_ti_arm_clang_debug

ifeq ($(M33_TI_ARM_CLANG_BUILD_ENABLE),y)
cmake-clean-debug: cmake-clean-m33_ti_arm_clang_debug
endif
cmake-clean-m33_ti_arm_clang_debug:
	@$(MAKE) -s build-cmake-clean CMAKE_BUILD_PATH=build/am13e230x/m33_ti_arm_clang_debug

ifeq ($(M33_TI_ARM_CLANG_BUILD_ENABLE),y)
cmake-genfiles-debug: cmake-genfiles-m33_ti_arm_clang_debug
endif
cmake-genfiles-m33_ti_arm_clang_debug:
	@$(MAKE) -s cmake-genfiles-run \
			CMAKE_BUILD_TYPE=Debug \
			TI_SDK_CPU=m33 \
		    TI_SDK_CPU_FEATURE=+cdecp0 \
		    TI_SDK_CPU_FPU_SUPPORT=ON \
			TI_SDK_CGT=ti_arm_clang \
			CMAKE_BUILD_PATH=build/am13e230x/m33_ti_arm_clang_debug \
			TOOLCHAIN_PATH=$(TI_ARM_CLANG_TOOLCHAIN_PATH) \
			CMAKE_TOOLCHAIN_FILE=$(TI_SDK_PATH)/cmake/toolchain/toolchain_m33_ti_arm_clang.cmake \

ifeq ($(M33_TI_ARM_CLANG_BUILD_ENABLE),y)
showtargets-debug: showtargets-m33_ti_arm_clang_debug
endif
showtargets-m33_ti_arm_clang_debug: cmake-genfiles-m33_ti_arm_clang_debug
	@$(MAKE) -s showtargets-run CMAKE_BUILD_PATH=build/am13e230x/m33_ti_arm_clang_debug

#
# Make targets for am13e230x : m33 : ti_arm_clang : release
#

ifeq ($(M33_TI_ARM_CLANG_BUILD_ENABLE),y)
release: build-m33_ti_arm_clang_release
endif
build-m33_ti_arm_clang_release: cmake-genfiles-m33_ti_arm_clang_release
	@$(MAKE) -s build CMAKE_BUILD_PATH=build/am13e230x/m33_ti_arm_clang_release

ifeq ($(M33_TI_ARM_CLANG_BUILD_ENABLE),y)
clean-release: clean-m33_ti_arm_clang_release
endif
clean-m33_ti_arm_clang_release:
	@$(MAKE) -s build-clean CMAKE_BUILD_PATH=build/am13e230x/m33_ti_arm_clang_release

ifeq ($(M33_TI_ARM_CLANG_BUILD_ENABLE),y)
cmake-clean-release: cmake-clean-m33_ti_arm_clang_release
endif
cmake-clean-m33_ti_arm_clang_release:
	@$(MAKE) -s build-cmake-clean CMAKE_BUILD_PATH=build/am13e230x/m33_ti_arm_clang_release

ifeq ($(M33_TI_ARM_CLANG_BUILD_ENABLE),y)
cmake-genfiles-release: cmake-genfiles-m33_ti_arm_clang_release
endif
cmake-genfiles-m33_ti_arm_clang_release:
	@$(MAKE) -s cmake-genfiles-run \
			CMAKE_BUILD_TYPE=Release \
			TI_SDK_CPU=m33 \
		    TI_SDK_CPU_FEATURE=+cdecp0 \
		    TI_SDK_CPU_FPU_SUPPORT=ON \
			TI_SDK_CGT=ti_arm_clang \
			CMAKE_BUILD_PATH=build/am13e230x/m33_ti_arm_clang_release \
			TOOLCHAIN_PATH=$(TI_ARM_CLANG_TOOLCHAIN_PATH) \
			CMAKE_TOOLCHAIN_FILE=$(TI_SDK_PATH)/cmake/toolchain/toolchain_m33_ti_arm_clang.cmake \

ifeq ($(M33_TI_ARM_CLANG_BUILD_ENABLE),y)
showtargets-release: showtargets-m33_ti_arm_clang_release
endif
showtargets-m33_ti_arm_clang_release: cmake-genfiles-m33_ti_arm_clang_release
	@$(MAKE) -s showtargets-run CMAKE_BUILD_PATH=build/am13e230x/m33_ti_arm_clang_release

#
# Make targets for am13e230x : m33 : iar_arm : debug
#

ifeq ($(M33_IAR_ARM_BUILD_ENABLE),y)
debug: build-m33_iar_arm_debug
endif
build-m33_iar_arm_debug: cmake-genfiles-m33_iar_arm_debug
	@$(MAKE) -s build CMAKE_BUILD_PATH=build/am13e230x/m33_iar_arm_debug

ifeq ($(M33_IAR_ARM_BUILD_ENABLE),y)
clean-debug: clean-m33_iar_arm_debug
endif
clean-m33_iar_arm_debug:
	@$(MAKE) -s build-clean CMAKE_BUILD_PATH=build/am13e230x/m33_iar_arm_debug

ifeq ($(M33_IAR_ARM_BUILD_ENABLE),y)
cmake-clean-debug: cmake-clean-m33_iar_arm_debug
endif
cmake-clean-m33_iar_arm_debug:
	@$(MAKE) -s build-cmake-clean CMAKE_BUILD_PATH=build/am13e230x/m33_iar_arm_debug

ifeq ($(M33_IAR_ARM_BUILD_ENABLE),y)
cmake-genfiles-debug: cmake-genfiles-m33_iar_arm_debug
endif
cmake-genfiles-m33_iar_arm_debug:
	@$(MAKE) -s cmake-genfiles-run \
			CMAKE_BUILD_TYPE=Debug \
			TI_SDK_CPU=m33 \
		    TI_SDK_CPU_FPU_SUPPORT=ON \
			TI_SDK_CGT=iar_arm \
			CMAKE_BUILD_PATH=build/am13e230x/m33_iar_arm_debug \
			TOOLCHAIN_PATH=$(IAR_ARM_TOOLCHAIN_PATH) \
			CMAKE_TOOLCHAIN_FILE=$(TI_SDK_PATH)/cmake/toolchain/toolchain_m33_iar_arm.cmake \

ifeq ($(M33_IAR_ARM_BUILD_ENABLE),y)
showtargets-debug: showtargets-m33_iar_arm_debug
endif
showtargets-m33_iar_arm_debug: cmake-genfiles-m33_iar_arm_debug
	@$(MAKE) -s showtargets-run CMAKE_BUILD_PATH=build/am13e230x/m33_iar_arm_debug

#
# Make targets for am13e230x : m33 : iar_arm : release
#

ifeq ($(M33_IAR_ARM_BUILD_ENABLE),y)
release: build-m33_iar_arm_release
endif
build-m33_iar_arm_release: cmake-genfiles-m33_iar_arm_release
	@$(MAKE) -s build CMAKE_BUILD_PATH=build/am13e230x/m33_iar_arm_release

ifeq ($(M33_IAR_ARM_BUILD_ENABLE),y)
clean-release: clean-m33_iar_arm_release
endif
clean-m33_iar_arm_release:
	@$(MAKE) -s build-clean CMAKE_BUILD_PATH=build/am13e230x/m33_iar_arm_release

ifeq ($(M33_IAR_ARM_BUILD_ENABLE),y)
cmake-clean-release: cmake-clean-m33_iar_arm_release
endif
cmake-clean-m33_iar_arm_release:
	@$(MAKE) -s build-cmake-clean CMAKE_BUILD_PATH=build/am13e230x/m33_iar_arm_release

ifeq ($(M33_IAR_ARM_BUILD_ENABLE),y)
cmake-genfiles-release: cmake-genfiles-m33_iar_arm_release
endif
cmake-genfiles-m33_iar_arm_release:
	@$(MAKE) -s cmake-genfiles-run \
			CMAKE_BUILD_TYPE=Release \
			TI_SDK_CPU=m33 \
		    TI_SDK_CPU_FPU_SUPPORT=ON \
			TI_SDK_CGT=iar_arm \
			CMAKE_BUILD_PATH=build/am13e230x/m33_iar_arm_release \
			TOOLCHAIN_PATH=$(IAR_ARM_TOOLCHAIN_PATH) \
			CMAKE_TOOLCHAIN_FILE=$(TI_SDK_PATH)/cmake/toolchain/toolchain_m33_iar_arm.cmake \

ifeq ($(M33_IAR_ARM_BUILD_ENABLE),y)
showtargets-release: showtargets-m33_iar_arm_release
endif
showtargets-m33_iar_arm_release: cmake-genfiles-m33_iar_arm_release
	@$(MAKE) -s showtargets-run CMAKE_BUILD_PATH=build/am13e230x/m33_iar_arm_release

#
# Make targets for am13e230x : m33 : gcc_arm : debug
#

ifeq ($(M33_GCC_ARM_BUILD_ENABLE),y)
debug: build-m33_gcc_arm_debug
endif
build-m33_gcc_arm_debug: cmake-genfiles-m33_gcc_arm_debug
	@$(MAKE) -s build CMAKE_BUILD_PATH=build/am13e230x/m33_gcc_arm_debug

ifeq ($(M33_GCC_ARM_BUILD_ENABLE),y)
clean-debug: clean-m33_gcc_arm_debug
endif
clean-m33_gcc_arm_debug:
	@$(MAKE) -s build-clean CMAKE_BUILD_PATH=build/am13e230x/m33_gcc_arm_debug

ifeq ($(M33_GCC_ARM_BUILD_ENABLE),y)
cmake-clean-debug: cmake-clean-m33_gcc_arm_debug
endif
cmake-clean-m33_gcc_arm_debug:
	@$(MAKE) -s build-cmake-clean CMAKE_BUILD_PATH=build/am13e230x/m33_gcc_arm_debug

ifeq ($(M33_GCC_ARM_BUILD_ENABLE),y)
cmake-genfiles-debug: cmake-genfiles-m33_gcc_arm_debug
endif
cmake-genfiles-m33_gcc_arm_debug:
	@$(MAKE) -s cmake-genfiles-run \
			CMAKE_BUILD_TYPE=Debug \
			TI_SDK_CPU=m33 \
		    TI_SDK_CPU_FEATURE=+cdecp0+dsp \
		    TI_SDK_CPU_FPU_SUPPORT=ON \
			TI_SDK_CGT=gcc_arm \
			CMAKE_BUILD_PATH=build/am13e230x/m33_gcc_arm_debug \
			TOOLCHAIN_PATH=$(GCC_ARM_TOOLCHAIN_PATH) \
			CMAKE_TOOLCHAIN_FILE=$(TI_SDK_PATH)/cmake/toolchain/toolchain_m33_gcc_arm.cmake \

ifeq ($(M33_GCC_ARM_BUILD_ENABLE),y)
showtargets-debug: showtargets-m33_gcc_arm_debug
endif
showtargets-m33_gcc_arm_debug: cmake-genfiles-m33_gcc_arm_debug
	@$(MAKE) -s showtargets-run CMAKE_BUILD_PATH=build/am13e230x/m33_gcc_arm_debug

#
# Make targets for am13e230x : m33 : gcc_arm : release
#

ifeq ($(M33_GCC_ARM_BUILD_ENABLE),y)
release: build-m33_gcc_arm_release
endif
build-m33_gcc_arm_release: cmake-genfiles-m33_gcc_arm_release
	@$(MAKE) -s build CMAKE_BUILD_PATH=build/am13e230x/m33_gcc_arm_release

ifeq ($(M33_GCC_ARM_BUILD_ENABLE),y)
clean-release: clean-m33_gcc_arm_release
endif
clean-m33_gcc_arm_release:
	@$(MAKE) -s build-clean CMAKE_BUILD_PATH=build/am13e230x/m33_gcc_arm_release

ifeq ($(M33_GCC_ARM_BUILD_ENABLE),y)
cmake-clean-release: cmake-clean-m33_gcc_arm_release
endif
cmake-clean-m33_gcc_arm_release:
	@$(MAKE) -s build-cmake-clean CMAKE_BUILD_PATH=build/am13e230x/m33_gcc_arm_release

ifeq ($(M33_GCC_ARM_BUILD_ENABLE),y)
cmake-genfiles-release: cmake-genfiles-m33_gcc_arm_release
endif
cmake-genfiles-m33_gcc_arm_release:
	@$(MAKE) -s cmake-genfiles-run \
			CMAKE_BUILD_TYPE=Release \
			TI_SDK_CPU=m33 \
		    TI_SDK_CPU_FEATURE=+cdecp0+dsp \
		    TI_SDK_CPU_FPU_SUPPORT=ON \
			TI_SDK_CGT=gcc_arm \
			CMAKE_BUILD_PATH=build/am13e230x/m33_gcc_arm_release \
			TOOLCHAIN_PATH=$(GCC_ARM_TOOLCHAIN_PATH) \
			CMAKE_TOOLCHAIN_FILE=$(TI_SDK_PATH)/cmake/toolchain/toolchain_m33_gcc_arm.cmake \

ifeq ($(M33_GCC_ARM_BUILD_ENABLE),y)
showtargets-release: showtargets-m33_gcc_arm_release
endif
showtargets-m33_gcc_arm_release: cmake-genfiles-m33_gcc_arm_release
	@$(MAKE) -s showtargets-run CMAKE_BUILD_PATH=build/am13e230x/m33_gcc_arm_release

#
# Make targets for am13e230x : m33 : keil_arm_clang : debug
#

ifeq ($(M33_KEIL_ARM_CLANG_BUILD_ENABLE),y)
debug: build-m33_keil_arm_clang_debug
endif
build-m33_keil_arm_clang_debug: cmake-genfiles-m33_keil_arm_clang_debug
	@$(MAKE) -s build CMAKE_BUILD_PATH=build/am13e230x/m33_keil_arm_clang_debug

ifeq ($(M33_KEIL_ARM_CLANG_BUILD_ENABLE),y)
clean-debug: clean-m33_keil_arm_clang_debug
endif
clean-m33_keil_arm_clang_debug:
	@$(MAKE) -s build-clean CMAKE_BUILD_PATH=build/am13e230x/m33_keil_arm_clang_debug

ifeq ($(M33_KEIL_ARM_CLANG_BUILD_ENABLE),y)
cmake-clean-debug: cmake-clean-m33_keil_arm_clang_debug
endif
cmake-clean-m33_keil_arm_clang_debug:
	@$(MAKE) -s build-cmake-clean CMAKE_BUILD_PATH=build/am13e230x/m33_keil_arm_clang_debug

ifeq ($(M33_KEIL_ARM_CLANG_BUILD_ENABLE),y)
cmake-genfiles-debug: cmake-genfiles-m33_keil_arm_clang_debug
endif
cmake-genfiles-m33_keil_arm_clang_debug:
	@$(MAKE) -s cmake-genfiles-run \
			CMAKE_BUILD_TYPE=Debug \
			TI_SDK_CPU=m33 \
		    TI_SDK_CPU_FEATURE=+cdecp0 \
		    TI_SDK_CPU_FPU_SUPPORT=ON \
			TI_SDK_CGT=keil_arm_clang \
			CMAKE_BUILD_PATH=build/am13e230x/m33_keil_arm_clang_debug \
			TOOLCHAIN_PATH=$(KEIL_ARM_CLANG_TOOLCHAIN_PATH) \
			CMAKE_TOOLCHAIN_FILE=$(TI_SDK_PATH)/cmake/toolchain/toolchain_m33_keil_arm_clang.cmake \

ifeq ($(M33_KEIL_ARM_CLANG_BUILD_ENABLE),y)
showtargets-debug: showtargets-m33_keil_arm_clang_debug
endif
showtargets-m33_keil_arm_clang_debug: cmake-genfiles-m33_keil_arm_clang_debug
	@$(MAKE) -s showtargets-run CMAKE_BUILD_PATH=build/am13e230x/m33_keil_arm_clang_debug

#
# Make targets for am13e230x : m33 : keil_arm_clang : release
#

ifeq ($(M33_KEIL_ARM_CLANG_BUILD_ENABLE),y)
release: build-m33_keil_arm_clang_release
endif
build-m33_keil_arm_clang_release: cmake-genfiles-m33_keil_arm_clang_release
	@$(MAKE) -s build CMAKE_BUILD_PATH=build/am13e230x/m33_keil_arm_clang_release

ifeq ($(M33_KEIL_ARM_CLANG_BUILD_ENABLE),y)
clean-release: clean-m33_keil_arm_clang_release
endif
clean-m33_keil_arm_clang_release:
	@$(MAKE) -s build-clean CMAKE_BUILD_PATH=build/am13e230x/m33_keil_arm_clang_release

ifeq ($(M33_KEIL_ARM_CLANG_BUILD_ENABLE),y)
cmake-clean-release: cmake-clean-m33_keil_arm_clang_release
endif
cmake-clean-m33_keil_arm_clang_release:
	@$(MAKE) -s build-cmake-clean CMAKE_BUILD_PATH=build/am13e230x/m33_keil_arm_clang_release

ifeq ($(M33_KEIL_ARM_CLANG_BUILD_ENABLE),y)
cmake-genfiles-release: cmake-genfiles-m33_keil_arm_clang_release
endif
cmake-genfiles-m33_keil_arm_clang_release:
	@$(MAKE) -s cmake-genfiles-run \
			CMAKE_BUILD_TYPE=Release \
			TI_SDK_CPU=m33 \
		    TI_SDK_CPU_FEATURE=+cdecp0 \
		    TI_SDK_CPU_FPU_SUPPORT=ON \
			TI_SDK_CGT=keil_arm_clang \
			CMAKE_BUILD_PATH=build/am13e230x/m33_keil_arm_clang_release \
			TOOLCHAIN_PATH=$(KEIL_ARM_CLANG_TOOLCHAIN_PATH) \
			CMAKE_TOOLCHAIN_FILE=$(TI_SDK_PATH)/cmake/toolchain/toolchain_m33_keil_arm_clang.cmake \

ifeq ($(M33_KEIL_ARM_CLANG_BUILD_ENABLE),y)
showtargets-release: showtargets-m33_keil_arm_clang_release
endif
showtargets-m33_keil_arm_clang_release: cmake-genfiles-m33_keil_arm_clang_release
	@$(MAKE) -s showtargets-run CMAKE_BUILD_PATH=build/am13e230x/m33_keil_arm_clang_release


#
# Make targets not specific to a toolchain or profile
#

syscfg-gui:
	$(SYSCFG_GUI_SCRIPT) --product $(TI_SDK_PATH)/.metadata/product.json --device AM13E230x

