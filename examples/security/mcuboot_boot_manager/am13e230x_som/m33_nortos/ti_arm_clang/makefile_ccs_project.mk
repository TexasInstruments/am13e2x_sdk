
export: mcuboot_boot_manager_am13e230x_som_m33_nortos_ti_arm_clang-export
build: mcuboot_boot_manager_am13e230x_som_m33_nortos_ti_arm_clang-build
clean: mcuboot_boot_manager_am13e230x_som_m33_nortos_ti_arm_clang-clean

mcuboot_boot_manager_am13e230x_som_m33_nortos_ti_arm_clang-export: ## export
	@echo exporting mcuboot_boot_manager_am13e230x_som_m33_nortos_ti_arm_clang
	@$(MKDIR) $(CCS_WORKSPACE)
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) -application projectCreate -ccs.projectSpec examples/security/mcuboot_boot_manager/am13e230x_som/m33_nortos/ti_arm_clang/example.projectspec -ccs.overwrite full

mcuboot_boot_manager_am13e230x_som_m33_nortos_ti_arm_clang-build: mcuboot_boot_manager_am13e230x_som_m33_nortos_ti_arm_clang-clean
mcuboot_boot_manager_am13e230x_som_m33_nortos_ti_arm_clang-build: ## build
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects mcuboot_boot_manager_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects mcuboot_boot_manager_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug

mcuboot_boot_manager_am13e230x_som_m33_nortos_ti_arm_clang-clean: ## clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
	    -application projectBuild -ccs.projects mcuboot_boot_manager_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release -ccs.clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects mcuboot_boot_manager_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug -ccs.clean
