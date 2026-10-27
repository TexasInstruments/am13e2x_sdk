
export: washing_machine_load_weighing_am13e230x_som_m33_nortos_ti_arm_clang-export
build: washing_machine_load_weighing_am13e230x_som_m33_nortos_ti_arm_clang-build
clean: washing_machine_load_weighing_am13e230x_som_m33_nortos_ti_arm_clang-clean

washing_machine_load_weighing_am13e230x_som_m33_nortos_ti_arm_clang-export: ## export
	@echo exporting washing_machine_load_weighing_am13e230x_som_m33_nortos_ti_arm_clang
	@$(MKDIR) $(CCS_WORKSPACE)
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) -application projectCreate -ccs.projectSpec examples/ai/washing_machine_load_weighing/am13e230x_som/m33_nortos/ti_arm_clang/example.projectspec -ccs.overwrite full

washing_machine_load_weighing_am13e230x_som_m33_nortos_ti_arm_clang-build: washing_machine_load_weighing_am13e230x_som_m33_nortos_ti_arm_clang-clean
washing_machine_load_weighing_am13e230x_som_m33_nortos_ti_arm_clang-build: ## build
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects washing_machine_load_weighing_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects washing_machine_load_weighing_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug

washing_machine_load_weighing_am13e230x_som_m33_nortos_ti_arm_clang-clean: ## clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
	    -application projectBuild -ccs.projects washing_machine_load_weighing_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release -ccs.clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects washing_machine_load_weighing_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug -ccs.clean
