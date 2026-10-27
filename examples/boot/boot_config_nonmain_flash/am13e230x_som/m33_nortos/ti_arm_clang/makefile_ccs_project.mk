
export: boot_config_nonmain_flash_am13e230x_som_m33_nortos_ti_arm_clang-export
build: boot_config_nonmain_flash_am13e230x_som_m33_nortos_ti_arm_clang-build
clean: boot_config_nonmain_flash_am13e230x_som_m33_nortos_ti_arm_clang-clean

boot_config_nonmain_flash_am13e230x_som_m33_nortos_ti_arm_clang-export: ## export
	@echo exporting boot_config_nonmain_flash_am13e230x_som_m33_nortos_ti_arm_clang
	@$(MKDIR) $(CCS_WORKSPACE)
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) -application projectCreate -ccs.projectSpec examples/boot/boot_config_nonmain_flash/am13e230x_som/m33_nortos/ti_arm_clang/example.projectspec -ccs.overwrite full

boot_config_nonmain_flash_am13e230x_som_m33_nortos_ti_arm_clang-build: boot_config_nonmain_flash_am13e230x_som_m33_nortos_ti_arm_clang-clean
boot_config_nonmain_flash_am13e230x_som_m33_nortos_ti_arm_clang-build: ## build
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects boot_config_nonmain_flash_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects boot_config_nonmain_flash_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug

boot_config_nonmain_flash_am13e230x_som_m33_nortos_ti_arm_clang-clean: ## clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
	    -application projectBuild -ccs.projects boot_config_nonmain_flash_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release -ccs.clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects boot_config_nonmain_flash_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug -ccs.clean
