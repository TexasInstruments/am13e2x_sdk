
export: arc_fault_am13e230x_som_m33_nortos_ti_arm_clang-export
build: arc_fault_am13e230x_som_m33_nortos_ti_arm_clang-build
clean: arc_fault_am13e230x_som_m33_nortos_ti_arm_clang-clean

arc_fault_am13e230x_som_m33_nortos_ti_arm_clang-export: ## export
	@echo exporting arc_fault_am13e230x_som_m33_nortos_ti_arm_clang
	@$(MKDIR) $(CCS_WORKSPACE)
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) -application projectCreate -ccs.projectSpec examples/ai/arc_fault/am13e230x_som/m33_nortos/ti_arm_clang/example.projectspec -ccs.overwrite full

arc_fault_am13e230x_som_m33_nortos_ti_arm_clang-build: arc_fault_am13e230x_som_m33_nortos_ti_arm_clang-clean
arc_fault_am13e230x_som_m33_nortos_ti_arm_clang-build: ## build
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects arc_fault_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects arc_fault_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug

arc_fault_am13e230x_som_m33_nortos_ti_arm_clang-clean: ## clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
	    -application projectBuild -ccs.projects arc_fault_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release -ccs.clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects arc_fault_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug -ccs.clean
