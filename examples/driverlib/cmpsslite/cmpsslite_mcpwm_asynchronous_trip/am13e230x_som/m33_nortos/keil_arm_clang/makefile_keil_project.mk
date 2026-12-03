
include $(TI_SDK_PATH)/make/host_os.mk

KEIL_CLI?=cbuild
CSOLUTION_CLI?=csolution

ifeq ($(OS_NAME),WINDOWS)
    KEIL_BUILD_ENV=PATH="$$(cygpath -u $(CURDIR))/tools:$$PATH"
endif

export: cmpsslite_mcpwm_asynchronous_trip_am13e230x_som_m33_nortos_keil_arm_clang-export
build: cmpsslite_mcpwm_asynchronous_trip_am13e230x_som_m33_nortos_keil_arm_clang-build
clean: cmpsslite_mcpwm_asynchronous_trip_am13e230x_som_m33_nortos_keil_arm_clang-clean

cmpsslite_mcpwm_asynchronous_trip_am13e230x_som_m33_nortos_keil_arm_clang-export: ## export
	@echo exporting cmpsslite_mcpwm_asynchronous_trip_am13e230x_som_m33_nortos_keil_arm_clang
	@$(CSOLUTION_CLI) convert --solution examples/driverlib/cmpsslite/cmpsslite_mcpwm_asynchronous_trip/am13e230x_som/m33_nortos/keil_arm_clang/cmpsslite_mcpwm_asynchronous_trip_am13e230x_som_m33_nortos_keil_arm_clang.csolution.yml --active Target_1@Debug
	@$(CSOLUTION_CLI) convert --solution examples/driverlib/cmpsslite/cmpsslite_mcpwm_asynchronous_trip/am13e230x_som/m33_nortos/keil_arm_clang/cmpsslite_mcpwm_asynchronous_trip_am13e230x_som_m33_nortos_keil_arm_clang.csolution.yml --active Target_1@Release

cmpsslite_mcpwm_asynchronous_trip_am13e230x_som_m33_nortos_keil_arm_clang-build: ## build debug and release
	@$(KEIL_BUILD_ENV) $(KEIL_CLI) examples/driverlib/cmpsslite/cmpsslite_mcpwm_asynchronous_trip/am13e230x_som/m33_nortos/keil_arm_clang/cmpsslite_mcpwm_asynchronous_trip_am13e230x_som_m33_nortos_keil_arm_clang.csolution.yml --active Target_1@Debug
	@$(KEIL_BUILD_ENV) $(KEIL_CLI) examples/driverlib/cmpsslite/cmpsslite_mcpwm_asynchronous_trip/am13e230x_som/m33_nortos/keil_arm_clang/cmpsslite_mcpwm_asynchronous_trip_am13e230x_som_m33_nortos_keil_arm_clang.csolution.yml --active Target_1@Release

cmpsslite_mcpwm_asynchronous_trip_am13e230x_som_m33_nortos_keil_arm_clang-clean: ## clean debug and release
	@$(KEIL_CLI) examples/driverlib/cmpsslite/cmpsslite_mcpwm_asynchronous_trip/am13e230x_som/m33_nortos/keil_arm_clang/cmpsslite_mcpwm_asynchronous_trip_am13e230x_som_m33_nortos_keil_arm_clang.csolution.yml --active Target_1@Debug -C
	@$(KEIL_CLI) examples/driverlib/cmpsslite/cmpsslite_mcpwm_asynchronous_trip/am13e230x_som/m33_nortos/keil_arm_clang/cmpsslite_mcpwm_asynchronous_trip_am13e230x_som_m33_nortos_keil_arm_clang.csolution.yml --active Target_1@Release -C
