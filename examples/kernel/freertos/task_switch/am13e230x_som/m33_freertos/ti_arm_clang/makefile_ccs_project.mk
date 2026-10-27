
export: freertos_task_switch_am13e230x_som_m33_freertos_ti_arm_clang-export
build: freertos_task_switch_am13e230x_som_m33_freertos_ti_arm_clang-build
clean: freertos_task_switch_am13e230x_som_m33_freertos_ti_arm_clang-clean

freertos_task_switch_am13e230x_som_m33_freertos_ti_arm_clang-export: ## export
	@echo exporting freertos_task_switch_am13e230x_som_m33_freertos_ti_arm_clang
	@$(MKDIR) $(CCS_WORKSPACE)
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) -application projectCreate -ccs.projectSpec examples/kernel/freertos/task_switch/am13e230x_som/m33_freertos/ti_arm_clang/example.projectspec -ccs.overwrite full

freertos_task_switch_am13e230x_som_m33_freertos_ti_arm_clang-build: freertos_task_switch_am13e230x_som_m33_freertos_ti_arm_clang-clean
freertos_task_switch_am13e230x_som_m33_freertos_ti_arm_clang-build: ## build
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects freertos_task_switch_am13e230x_som_m33_freertos_ti_arm_clang -ccs.configuration Release
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects freertos_task_switch_am13e230x_som_m33_freertos_ti_arm_clang -ccs.configuration Debug

freertos_task_switch_am13e230x_som_m33_freertos_ti_arm_clang-clean: ## clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
	    -application projectBuild -ccs.projects freertos_task_switch_am13e230x_som_m33_freertos_ti_arm_clang -ccs.configuration Release -ccs.clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects freertos_task_switch_am13e230x_som_m33_freertos_ti_arm_clang -ccs.configuration Debug -ccs.clean
