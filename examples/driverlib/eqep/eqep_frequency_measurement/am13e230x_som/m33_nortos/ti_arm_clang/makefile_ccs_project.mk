
export: eqep_frequency_measurement_am13e230x_som_m33_nortos_ti_arm_clang-export
build: eqep_frequency_measurement_am13e230x_som_m33_nortos_ti_arm_clang-build
clean: eqep_frequency_measurement_am13e230x_som_m33_nortos_ti_arm_clang-clean

eqep_frequency_measurement_am13e230x_som_m33_nortos_ti_arm_clang-export: ## export
	@echo exporting eqep_frequency_measurement_am13e230x_som_m33_nortos_ti_arm_clang
	@$(MKDIR) $(CCS_WORKSPACE)
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) -application projectCreate -ccs.projectSpec examples/driverlib/eqep/eqep_frequency_measurement/am13e230x_som/m33_nortos/ti_arm_clang/example.projectspec -ccs.overwrite full

eqep_frequency_measurement_am13e230x_som_m33_nortos_ti_arm_clang-build: eqep_frequency_measurement_am13e230x_som_m33_nortos_ti_arm_clang-clean
eqep_frequency_measurement_am13e230x_som_m33_nortos_ti_arm_clang-build: ## build
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects eqep_frequency_measurement_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects eqep_frequency_measurement_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug

eqep_frequency_measurement_am13e230x_som_m33_nortos_ti_arm_clang-clean: ## clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
	    -application projectBuild -ccs.projects eqep_frequency_measurement_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release -ccs.clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects eqep_frequency_measurement_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug -ccs.clean
