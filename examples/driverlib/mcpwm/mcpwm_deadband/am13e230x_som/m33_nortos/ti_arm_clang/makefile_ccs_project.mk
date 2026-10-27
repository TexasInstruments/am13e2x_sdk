
export: mcpwm_deadband_am13e230x_som_m33_nortos_ti_arm_clang-export
build: mcpwm_deadband_am13e230x_som_m33_nortos_ti_arm_clang-build
clean: mcpwm_deadband_am13e230x_som_m33_nortos_ti_arm_clang-clean

mcpwm_deadband_am13e230x_som_m33_nortos_ti_arm_clang-export: ## export
	@echo exporting mcpwm_deadband_am13e230x_som_m33_nortos_ti_arm_clang
	@$(MKDIR) $(CCS_WORKSPACE)
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) -application projectCreate -ccs.projectSpec examples/driverlib/mcpwm/mcpwm_deadband/am13e230x_som/m33_nortos/ti_arm_clang/example.projectspec -ccs.overwrite full

mcpwm_deadband_am13e230x_som_m33_nortos_ti_arm_clang-build: mcpwm_deadband_am13e230x_som_m33_nortos_ti_arm_clang-clean
mcpwm_deadband_am13e230x_som_m33_nortos_ti_arm_clang-build: ## build
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects mcpwm_deadband_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects mcpwm_deadband_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug

mcpwm_deadband_am13e230x_som_m33_nortos_ti_arm_clang-clean: ## clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
	    -application projectBuild -ccs.projects mcpwm_deadband_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release -ccs.clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects mcpwm_deadband_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug -ccs.clean
