
export: systick_periodic_timer_am13e230x_som_m33_nortos_ti_arm_clang-export
build: systick_periodic_timer_am13e230x_som_m33_nortos_ti_arm_clang-build
clean: systick_periodic_timer_am13e230x_som_m33_nortos_ti_arm_clang-clean

systick_periodic_timer_am13e230x_som_m33_nortos_ti_arm_clang-export: ## export
	@echo exporting systick_periodic_timer_am13e230x_som_m33_nortos_ti_arm_clang
	@$(MKDIR) $(CCS_WORKSPACE)
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) -application projectCreate -ccs.projectSpec examples/driverlib/systick/systick_periodic_timer/am13e230x_som/m33_nortos/ti_arm_clang/example.projectspec -ccs.overwrite full

systick_periodic_timer_am13e230x_som_m33_nortos_ti_arm_clang-build: systick_periodic_timer_am13e230x_som_m33_nortos_ti_arm_clang-clean
systick_periodic_timer_am13e230x_som_m33_nortos_ti_arm_clang-build: ## build
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects systick_periodic_timer_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects systick_periodic_timer_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug

systick_periodic_timer_am13e230x_som_m33_nortos_ti_arm_clang-clean: ## clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
	    -application projectBuild -ccs.projects systick_periodic_timer_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release -ccs.clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects systick_periodic_timer_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug -ccs.clean
