
include $(TI_SDK_PATH)/make/host_os.mk

KEIL_CLI?=cbuild
CSOLUTION_CLI?=csolution

ifeq ($(OS_NAME),WINDOWS)
    KEIL_BUILD_ENV=PATH="$$(cygpath -u $(CURDIR))/tools:$$PATH"
endif

export: stm32g4_hal_SPI_Poll_Master_am13e230x_som_m33_nortos_keil_arm_clang-export
build: stm32g4_hal_SPI_Poll_Master_am13e230x_som_m33_nortos_keil_arm_clang-build
clean: stm32g4_hal_SPI_Poll_Master_am13e230x_som_m33_nortos_keil_arm_clang-clean

stm32g4_hal_SPI_Poll_Master_am13e230x_som_m33_nortos_keil_arm_clang-export: ## export
	@echo exporting stm32g4_hal_SPI_Poll_Master_am13e230x_som_m33_nortos_keil_arm_clang
	@$(CSOLUTION_CLI) convert --solution examples/compatibility/stm32g4_hal/SPI/SPI_Poll_Master/am13e230x_som/m33_nortos/keil_arm_clang/stm32g4_hal_SPI_Poll_Master_am13e230x_som_m33_nortos_keil_arm_clang.csolution.yml --active Target_1@Debug
	@$(CSOLUTION_CLI) convert --solution examples/compatibility/stm32g4_hal/SPI/SPI_Poll_Master/am13e230x_som/m33_nortos/keil_arm_clang/stm32g4_hal_SPI_Poll_Master_am13e230x_som_m33_nortos_keil_arm_clang.csolution.yml --active Target_1@Release

stm32g4_hal_SPI_Poll_Master_am13e230x_som_m33_nortos_keil_arm_clang-build: ## build debug and release
	@$(KEIL_BUILD_ENV) $(KEIL_CLI) examples/compatibility/stm32g4_hal/SPI/SPI_Poll_Master/am13e230x_som/m33_nortos/keil_arm_clang/stm32g4_hal_SPI_Poll_Master_am13e230x_som_m33_nortos_keil_arm_clang.csolution.yml --active Target_1@Debug
	@$(KEIL_BUILD_ENV) $(KEIL_CLI) examples/compatibility/stm32g4_hal/SPI/SPI_Poll_Master/am13e230x_som/m33_nortos/keil_arm_clang/stm32g4_hal_SPI_Poll_Master_am13e230x_som_m33_nortos_keil_arm_clang.csolution.yml --active Target_1@Release

stm32g4_hal_SPI_Poll_Master_am13e230x_som_m33_nortos_keil_arm_clang-clean: ## clean debug and release
	@$(KEIL_CLI) examples/compatibility/stm32g4_hal/SPI/SPI_Poll_Master/am13e230x_som/m33_nortos/keil_arm_clang/stm32g4_hal_SPI_Poll_Master_am13e230x_som_m33_nortos_keil_arm_clang.csolution.yml --active Target_1@Debug -C
	@$(KEIL_CLI) examples/compatibility/stm32g4_hal/SPI/SPI_Poll_Master/am13e230x_som/m33_nortos/keil_arm_clang/stm32g4_hal_SPI_Poll_Master_am13e230x_som_m33_nortos_keil_arm_clang.csolution.yml --active Target_1@Release -C
