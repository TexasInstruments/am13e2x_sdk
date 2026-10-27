
export: sysctl_low_power_modes_am13e230x_som_m33_nortos_ti_arm_clang-export
build: sysctl_low_power_modes_am13e230x_som_m33_nortos_ti_arm_clang-build
clean: sysctl_low_power_modes_am13e230x_som_m33_nortos_ti_arm_clang-clean

sysctl_low_power_modes_am13e230x_som_m33_nortos_ti_arm_clang-export: ## export
	@echo exporting sysctl_low_power_modes_am13e230x_som_m33_nortos_ti_arm_clang
	@$(MKDIR) $(CCS_WORKSPACE)
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) -application projectCreate -ccs.projectSpec examples/driverlib/sysctl/sysctl_low_power_modes/am13e230x_som/m33_nortos/ti_arm_clang/example.projectspec -ccs.overwrite full

sysctl_low_power_modes_am13e230x_som_m33_nortos_ti_arm_clang-build: sysctl_low_power_modes_am13e230x_som_m33_nortos_ti_arm_clang-clean
sysctl_low_power_modes_am13e230x_som_m33_nortos_ti_arm_clang-build: ## build
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects sysctl_low_power_modes_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects sysctl_low_power_modes_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug

sysctl_low_power_modes_am13e230x_som_m33_nortos_ti_arm_clang-clean: ## clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
	    -application projectBuild -ccs.projects sysctl_low_power_modes_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release -ccs.clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects sysctl_low_power_modes_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug -ccs.clean
