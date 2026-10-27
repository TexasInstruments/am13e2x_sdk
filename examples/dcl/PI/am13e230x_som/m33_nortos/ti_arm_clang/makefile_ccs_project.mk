
export: PI_am13e230x_som_m33_nortos_ti_arm_clang-export
build: PI_am13e230x_som_m33_nortos_ti_arm_clang-build
clean: PI_am13e230x_som_m33_nortos_ti_arm_clang-clean

PI_am13e230x_som_m33_nortos_ti_arm_clang-export: ## export
	@echo exporting PI_am13e230x_som_m33_nortos_ti_arm_clang
	@$(MKDIR) $(CCS_WORKSPACE)
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) -application projectCreate -ccs.projectSpec examples/dcl/PI/am13e230x_som/m33_nortos/ti_arm_clang/example.projectspec -ccs.overwrite full

PI_am13e230x_som_m33_nortos_ti_arm_clang-build: PI_am13e230x_som_m33_nortos_ti_arm_clang-clean
PI_am13e230x_som_m33_nortos_ti_arm_clang-build: ## build
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects PI_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects PI_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug

PI_am13e230x_som_m33_nortos_ti_arm_clang-clean: ## clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
	    -application projectBuild -ccs.projects PI_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release -ccs.clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects PI_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug -ccs.clean
