# This file is AUTO GENERATED, DO NOT EDIT manually

include $(TI_SDK_PATH)/make/host_os.mk

KEIL_CLI?=cbuild
CSOLUTION_CLI?=csolution

ifeq ($(OS_NAME),WINDOWS)
    KEIL_BUILD_ENV=PATH="$$(cygpath -u $(CURDIR))/tools:$$PATH"
endif

export: freertos_task_switch_am13e230x_som_m33_freertos_keil_arm_clang-export
build: freertos_task_switch_am13e230x_som_m33_freertos_keil_arm_clang-build
build-debug: freertos_task_switch_am13e230x_som_m33_freertos_keil_arm_clang-build-debug
build-release: freertos_task_switch_am13e230x_som_m33_freertos_keil_arm_clang-build-release
clean: freertos_task_switch_am13e230x_som_m33_freertos_keil_arm_clang-clean
clean-debug: freertos_task_switch_am13e230x_som_m33_freertos_keil_arm_clang-clean-debug
clean-release: freertos_task_switch_am13e230x_som_m33_freertos_keil_arm_clang-clean-release

freertos_task_switch_am13e230x_som_m33_freertos_keil_arm_clang-export: ## export
	@echo exporting freertos_task_switch_am13e230x_som_m33_freertos_keil_arm_clang
	@$(CSOLUTION_CLI) convert --solution examples/kernel/freertos/task_switch/am13e230x_som/m33_freertos/keil_arm_clang/freertos_task_switch_am13e230x_som_m33_freertos_keil_arm_clang.csolution.yml --active Target_1@Debug
	@$(CSOLUTION_CLI) convert --solution examples/kernel/freertos/task_switch/am13e230x_som/m33_freertos/keil_arm_clang/freertos_task_switch_am13e230x_som_m33_freertos_keil_arm_clang.csolution.yml --active Target_1@Release

freertos_task_switch_am13e230x_som_m33_freertos_keil_arm_clang-build: freertos_task_switch_am13e230x_som_m33_freertos_keil_arm_clang-build-debug freertos_task_switch_am13e230x_som_m33_freertos_keil_arm_clang-build-release ## build debug and release

freertos_task_switch_am13e230x_som_m33_freertos_keil_arm_clang-build-debug: ## build debug
	@$(KEIL_BUILD_ENV) $(KEIL_CLI) examples/kernel/freertos/task_switch/am13e230x_som/m33_freertos/keil_arm_clang/freertos_task_switch_am13e230x_som_m33_freertos_keil_arm_clang.csolution.yml --active Target_1@Debug

freertos_task_switch_am13e230x_som_m33_freertos_keil_arm_clang-build-release: ## build release
	@$(KEIL_BUILD_ENV) $(KEIL_CLI) examples/kernel/freertos/task_switch/am13e230x_som/m33_freertos/keil_arm_clang/freertos_task_switch_am13e230x_som_m33_freertos_keil_arm_clang.csolution.yml --active Target_1@Release

freertos_task_switch_am13e230x_som_m33_freertos_keil_arm_clang-clean: freertos_task_switch_am13e230x_som_m33_freertos_keil_arm_clang-clean-debug freertos_task_switch_am13e230x_som_m33_freertos_keil_arm_clang-clean-release ## clean debug and release

freertos_task_switch_am13e230x_som_m33_freertos_keil_arm_clang-clean-debug: ## clean debug
	@$(KEIL_CLI) examples/kernel/freertos/task_switch/am13e230x_som/m33_freertos/keil_arm_clang/freertos_task_switch_am13e230x_som_m33_freertos_keil_arm_clang.csolution.yml --active Target_1@Debug -C

freertos_task_switch_am13e230x_som_m33_freertos_keil_arm_clang-clean-release: ## clean release
	@$(KEIL_CLI) examples/kernel/freertos/task_switch/am13e230x_som/m33_freertos/keil_arm_clang/freertos_task_switch_am13e230x_som_m33_freertos_keil_arm_clang.csolution.yml --active Target_1@Release -C
