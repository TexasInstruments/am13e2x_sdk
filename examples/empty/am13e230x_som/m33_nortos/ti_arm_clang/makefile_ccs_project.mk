
export: empty_am13e230x_som_m33_nortos_ti_arm_clang-export
build: empty_am13e230x_som_m33_nortos_ti_arm_clang-build
clean: empty_am13e230x_som_m33_nortos_ti_arm_clang-clean

empty_am13e230x_som_m33_nortos_ti_arm_clang-export: ## export
	@echo exporting empty_am13e230x_som_m33_nortos_ti_arm_clang
	@$(MKDIR) $(CCS_WORKSPACE)
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) -application projectCreate -ccs.projectSpec examples/empty/am13e230x_som/m33_nortos/ti_arm_clang/example.projectspec -ccs.overwrite full

empty_am13e230x_som_m33_nortos_ti_arm_clang-build: empty_am13e230x_som_m33_nortos_ti_arm_clang-clean
empty_am13e230x_som_m33_nortos_ti_arm_clang-build: ## build
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects empty_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects empty_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug

empty_am13e230x_som_m33_nortos_ti_arm_clang-clean: ## clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
	    -application projectBuild -ccs.projects empty_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release -ccs.clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects empty_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug -ccs.clean
