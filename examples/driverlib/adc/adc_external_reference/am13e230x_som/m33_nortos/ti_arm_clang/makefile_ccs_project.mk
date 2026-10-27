
export: adc_external_reference_am13e230x_som_m33_nortos_ti_arm_clang-export
build: adc_external_reference_am13e230x_som_m33_nortos_ti_arm_clang-build
clean: adc_external_reference_am13e230x_som_m33_nortos_ti_arm_clang-clean

adc_external_reference_am13e230x_som_m33_nortos_ti_arm_clang-export: ## export
	@echo exporting adc_external_reference_am13e230x_som_m33_nortos_ti_arm_clang
	@$(MKDIR) $(CCS_WORKSPACE)
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) -application projectCreate -ccs.projectSpec examples/driverlib/adc/adc_external_reference/am13e230x_som/m33_nortos/ti_arm_clang/example.projectspec -ccs.overwrite full

adc_external_reference_am13e230x_som_m33_nortos_ti_arm_clang-build: adc_external_reference_am13e230x_som_m33_nortos_ti_arm_clang-clean
adc_external_reference_am13e230x_som_m33_nortos_ti_arm_clang-build: ## build
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects adc_external_reference_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects adc_external_reference_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug

adc_external_reference_am13e230x_som_m33_nortos_ti_arm_clang-clean: ## clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
	    -application projectBuild -ccs.projects adc_external_reference_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release -ccs.clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects adc_external_reference_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug -ccs.clean
