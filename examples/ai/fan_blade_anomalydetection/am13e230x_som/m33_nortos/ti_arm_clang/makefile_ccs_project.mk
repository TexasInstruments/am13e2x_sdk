
export: fan_blade_anomalydetection_am13e230x_som_m33_nortos_ti_arm_clang-export
build: fan_blade_anomalydetection_am13e230x_som_m33_nortos_ti_arm_clang-build
clean: fan_blade_anomalydetection_am13e230x_som_m33_nortos_ti_arm_clang-clean

fan_blade_anomalydetection_am13e230x_som_m33_nortos_ti_arm_clang-export: ## export
	@echo exporting fan_blade_anomalydetection_am13e230x_som_m33_nortos_ti_arm_clang
	@$(MKDIR) $(CCS_WORKSPACE)
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) -application projectCreate -ccs.projectSpec examples/ai/fan_blade_anomalydetection/am13e230x_som/m33_nortos/ti_arm_clang/example.projectspec -ccs.overwrite full

fan_blade_anomalydetection_am13e230x_som_m33_nortos_ti_arm_clang-build: fan_blade_anomalydetection_am13e230x_som_m33_nortos_ti_arm_clang-clean
fan_blade_anomalydetection_am13e230x_som_m33_nortos_ti_arm_clang-build: ## build
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects fan_blade_anomalydetection_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects fan_blade_anomalydetection_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug

fan_blade_anomalydetection_am13e230x_som_m33_nortos_ti_arm_clang-clean: ## clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
	    -application projectBuild -ccs.projects fan_blade_anomalydetection_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release -ccs.clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects fan_blade_anomalydetection_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug -ccs.clean
