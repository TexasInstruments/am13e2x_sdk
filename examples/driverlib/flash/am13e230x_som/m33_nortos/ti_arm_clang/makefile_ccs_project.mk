
export: flash_api_am13e230x_som_m33_nortos_ti_arm_clang-export
build: flash_api_am13e230x_som_m33_nortos_ti_arm_clang-build
clean: flash_api_am13e230x_som_m33_nortos_ti_arm_clang-clean

flash_api_am13e230x_som_m33_nortos_ti_arm_clang-export: ## export
	@echo exporting flash_api_am13e230x_som_m33_nortos_ti_arm_clang
	@$(MKDIR) $(CCS_WORKSPACE)
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) -application projectCreate -ccs.projectSpec examples/driverlib/flash/am13e230x_som/m33_nortos/ti_arm_clang/example.projectspec -ccs.overwrite full

flash_api_am13e230x_som_m33_nortos_ti_arm_clang-build: flash_api_am13e230x_som_m33_nortos_ti_arm_clang-clean
flash_api_am13e230x_som_m33_nortos_ti_arm_clang-build: ## build
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects flash_api_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects flash_api_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug

flash_api_am13e230x_som_m33_nortos_ti_arm_clang-clean: ## clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
	    -application projectBuild -ccs.projects flash_api_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release -ccs.clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects flash_api_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug -ccs.clean
