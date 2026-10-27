
export: blower_imbalance_am13e230x_som_m33_nortos_ti_arm_clang-export
build: blower_imbalance_am13e230x_som_m33_nortos_ti_arm_clang-build
clean: blower_imbalance_am13e230x_som_m33_nortos_ti_arm_clang-clean

blower_imbalance_am13e230x_som_m33_nortos_ti_arm_clang-export: ## export
	@echo exporting blower_imbalance_am13e230x_som_m33_nortos_ti_arm_clang
	@$(MKDIR) $(CCS_WORKSPACE)
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) -application projectCreate -ccs.projectSpec examples/ai/blower_imbalance/am13e230x_som/m33_nortos/ti_arm_clang/example.projectspec -ccs.overwrite full

blower_imbalance_am13e230x_som_m33_nortos_ti_arm_clang-build: blower_imbalance_am13e230x_som_m33_nortos_ti_arm_clang-clean
blower_imbalance_am13e230x_som_m33_nortos_ti_arm_clang-build: ## build
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects blower_imbalance_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects blower_imbalance_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug

blower_imbalance_am13e230x_som_m33_nortos_ti_arm_clang-clean: ## clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
	    -application projectBuild -ccs.projects blower_imbalance_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release -ccs.clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects blower_imbalance_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug -ccs.clean
