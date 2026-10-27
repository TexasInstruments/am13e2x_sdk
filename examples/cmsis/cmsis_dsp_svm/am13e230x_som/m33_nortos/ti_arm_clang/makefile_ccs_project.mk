
export: cmsis_dsp_svm_am13e230x_som_m33_nortos_ti_arm_clang-export
build: cmsis_dsp_svm_am13e230x_som_m33_nortos_ti_arm_clang-build
clean: cmsis_dsp_svm_am13e230x_som_m33_nortos_ti_arm_clang-clean

cmsis_dsp_svm_am13e230x_som_m33_nortos_ti_arm_clang-export: ## export
	@echo exporting cmsis_dsp_svm_am13e230x_som_m33_nortos_ti_arm_clang
	@$(MKDIR) $(CCS_WORKSPACE)
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) -application projectCreate -ccs.projectSpec examples/cmsis/cmsis_dsp_svm/am13e230x_som/m33_nortos/ti_arm_clang/example.projectspec -ccs.overwrite full

cmsis_dsp_svm_am13e230x_som_m33_nortos_ti_arm_clang-build: cmsis_dsp_svm_am13e230x_som_m33_nortos_ti_arm_clang-clean
cmsis_dsp_svm_am13e230x_som_m33_nortos_ti_arm_clang-build: ## build
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects cmsis_dsp_svm_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects cmsis_dsp_svm_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug

cmsis_dsp_svm_am13e230x_som_m33_nortos_ti_arm_clang-clean: ## clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
	    -application projectBuild -ccs.projects cmsis_dsp_svm_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release -ccs.clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects cmsis_dsp_svm_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug -ccs.clean
