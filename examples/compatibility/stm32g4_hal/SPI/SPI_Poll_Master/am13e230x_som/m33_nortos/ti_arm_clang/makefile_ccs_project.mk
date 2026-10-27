
export: stm32g4_hal_SPI_Poll_Master_am13e230x_som_m33_nortos_ti_arm_clang-export
build: stm32g4_hal_SPI_Poll_Master_am13e230x_som_m33_nortos_ti_arm_clang-build
clean: stm32g4_hal_SPI_Poll_Master_am13e230x_som_m33_nortos_ti_arm_clang-clean

stm32g4_hal_SPI_Poll_Master_am13e230x_som_m33_nortos_ti_arm_clang-export: ## export
	@echo exporting stm32g4_hal_SPI_Poll_Master_am13e230x_som_m33_nortos_ti_arm_clang
	@$(MKDIR) $(CCS_WORKSPACE)
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) -application projectCreate -ccs.projectSpec examples/compatibility/stm32g4_hal/SPI/SPI_Poll_Master/am13e230x_som/m33_nortos/ti_arm_clang/example.projectspec -ccs.overwrite full

stm32g4_hal_SPI_Poll_Master_am13e230x_som_m33_nortos_ti_arm_clang-build: stm32g4_hal_SPI_Poll_Master_am13e230x_som_m33_nortos_ti_arm_clang-clean
stm32g4_hal_SPI_Poll_Master_am13e230x_som_m33_nortos_ti_arm_clang-build: ## build
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects stm32g4_hal_SPI_Poll_Master_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects stm32g4_hal_SPI_Poll_Master_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug

stm32g4_hal_SPI_Poll_Master_am13e230x_som_m33_nortos_ti_arm_clang-clean: ## clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
	    -application projectBuild -ccs.projects stm32g4_hal_SPI_Poll_Master_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release -ccs.clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects stm32g4_hal_SPI_Poll_Master_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug -ccs.clean
