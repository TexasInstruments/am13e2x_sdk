
include $(TI_SDK_PATH)/make/host_os.mk

KEIL_CLI?=cbuild
CSOLUTION_CLI?=csolution

ifeq ($(OS_NAME),WINDOWS)
    KEIL_BUILD_ENV=PATH="$$(cygpath -u $(CURDIR))/tools:$$PATH"
endif

export: uart_external_loopback_interrupt_am13e230x_som_m33_nortos_keil_arm_clang-export
build: uart_external_loopback_interrupt_am13e230x_som_m33_nortos_keil_arm_clang-build
clean: uart_external_loopback_interrupt_am13e230x_som_m33_nortos_keil_arm_clang-clean

uart_external_loopback_interrupt_am13e230x_som_m33_nortos_keil_arm_clang-export: ## export
	@echo exporting uart_external_loopback_interrupt_am13e230x_som_m33_nortos_keil_arm_clang
	@$(CSOLUTION_CLI) convert --solution examples/driverlib/uart/uart_external_loopback_interrupt/am13e230x_som/m33_nortos/keil_arm_clang/uart_external_loopback_interrupt_am13e230x_som_m33_nortos_keil_arm_clang.csolution.yml --active Target_1@Debug
	@$(CSOLUTION_CLI) convert --solution examples/driverlib/uart/uart_external_loopback_interrupt/am13e230x_som/m33_nortos/keil_arm_clang/uart_external_loopback_interrupt_am13e230x_som_m33_nortos_keil_arm_clang.csolution.yml --active Target_1@Release

uart_external_loopback_interrupt_am13e230x_som_m33_nortos_keil_arm_clang-build: ## build debug and release
	@$(KEIL_BUILD_ENV) $(KEIL_CLI) examples/driverlib/uart/uart_external_loopback_interrupt/am13e230x_som/m33_nortos/keil_arm_clang/uart_external_loopback_interrupt_am13e230x_som_m33_nortos_keil_arm_clang.csolution.yml --active Target_1@Debug
	@$(KEIL_BUILD_ENV) $(KEIL_CLI) examples/driverlib/uart/uart_external_loopback_interrupt/am13e230x_som/m33_nortos/keil_arm_clang/uart_external_loopback_interrupt_am13e230x_som_m33_nortos_keil_arm_clang.csolution.yml --active Target_1@Release

uart_external_loopback_interrupt_am13e230x_som_m33_nortos_keil_arm_clang-clean: ## clean debug and release
	@$(KEIL_CLI) examples/driverlib/uart/uart_external_loopback_interrupt/am13e230x_som/m33_nortos/keil_arm_clang/uart_external_loopback_interrupt_am13e230x_som_m33_nortos_keil_arm_clang.csolution.yml --active Target_1@Debug -C
	@$(KEIL_CLI) examples/driverlib/uart/uart_external_loopback_interrupt/am13e230x_som/m33_nortos/keil_arm_clang/uart_external_loopback_interrupt_am13e230x_som_m33_nortos_keil_arm_clang.csolution.yml --active Target_1@Release -C
