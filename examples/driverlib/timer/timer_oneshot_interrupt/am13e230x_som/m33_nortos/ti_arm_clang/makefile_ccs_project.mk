
export: timer_oneshot_interrupt_am13e230x_som_m33_nortos_ti_arm_clang-export
build: timer_oneshot_interrupt_am13e230x_som_m33_nortos_ti_arm_clang-build
clean: timer_oneshot_interrupt_am13e230x_som_m33_nortos_ti_arm_clang-clean

timer_oneshot_interrupt_am13e230x_som_m33_nortos_ti_arm_clang-export: ## export
	@echo exporting timer_oneshot_interrupt_am13e230x_som_m33_nortos_ti_arm_clang
	@$(MKDIR) $(CCS_WORKSPACE)
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) -application projectCreate -ccs.projectSpec examples/driverlib/timer/timer_oneshot_interrupt/am13e230x_som/m33_nortos/ti_arm_clang/example.projectspec -ccs.overwrite full

timer_oneshot_interrupt_am13e230x_som_m33_nortos_ti_arm_clang-build: timer_oneshot_interrupt_am13e230x_som_m33_nortos_ti_arm_clang-clean
timer_oneshot_interrupt_am13e230x_som_m33_nortos_ti_arm_clang-build: ## build
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects timer_oneshot_interrupt_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects timer_oneshot_interrupt_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug

timer_oneshot_interrupt_am13e230x_som_m33_nortos_ti_arm_clang-clean: ## clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
	    -application projectBuild -ccs.projects timer_oneshot_interrupt_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release -ccs.clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects timer_oneshot_interrupt_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug -ccs.clean
