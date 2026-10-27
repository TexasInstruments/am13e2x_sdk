
export: wwdt_interval_timer_mode_am13e230x_som_m33_nortos_ti_arm_clang-export
build: wwdt_interval_timer_mode_am13e230x_som_m33_nortos_ti_arm_clang-build
clean: wwdt_interval_timer_mode_am13e230x_som_m33_nortos_ti_arm_clang-clean

wwdt_interval_timer_mode_am13e230x_som_m33_nortos_ti_arm_clang-export: ## export
	@echo exporting wwdt_interval_timer_mode_am13e230x_som_m33_nortos_ti_arm_clang
	@$(MKDIR) $(CCS_WORKSPACE)
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) -application projectCreate -ccs.projectSpec examples/driverlib/wwdt/wwdt_interval_timer_mode/am13e230x_som/m33_nortos/ti_arm_clang/example.projectspec -ccs.overwrite full

wwdt_interval_timer_mode_am13e230x_som_m33_nortos_ti_arm_clang-build: wwdt_interval_timer_mode_am13e230x_som_m33_nortos_ti_arm_clang-clean
wwdt_interval_timer_mode_am13e230x_som_m33_nortos_ti_arm_clang-build: ## build
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects wwdt_interval_timer_mode_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects wwdt_interval_timer_mode_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug

wwdt_interval_timer_mode_am13e230x_som_m33_nortos_ti_arm_clang-clean: ## clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
	    -application projectBuild -ccs.projects wwdt_interval_timer_mode_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release -ccs.clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects wwdt_interval_timer_mode_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug -ccs.clean
