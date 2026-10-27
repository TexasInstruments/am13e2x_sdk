
export: generic_timeseries_anomalydetection_am13e230x_som_m33_nortos_ti_arm_clang-export
build: generic_timeseries_anomalydetection_am13e230x_som_m33_nortos_ti_arm_clang-build
clean: generic_timeseries_anomalydetection_am13e230x_som_m33_nortos_ti_arm_clang-clean

generic_timeseries_anomalydetection_am13e230x_som_m33_nortos_ti_arm_clang-export: ## export
	@echo exporting generic_timeseries_anomalydetection_am13e230x_som_m33_nortos_ti_arm_clang
	@$(MKDIR) $(CCS_WORKSPACE)
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) -application projectCreate -ccs.projectSpec examples/ai/generic_timeseries_anomalydetection/am13e230x_som/m33_nortos/ti_arm_clang/example.projectspec -ccs.overwrite full

generic_timeseries_anomalydetection_am13e230x_som_m33_nortos_ti_arm_clang-build: generic_timeseries_anomalydetection_am13e230x_som_m33_nortos_ti_arm_clang-clean
generic_timeseries_anomalydetection_am13e230x_som_m33_nortos_ti_arm_clang-build: ## build
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects generic_timeseries_anomalydetection_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects generic_timeseries_anomalydetection_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug

generic_timeseries_anomalydetection_am13e230x_som_m33_nortos_ti_arm_clang-clean: ## clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
	    -application projectBuild -ccs.projects generic_timeseries_anomalydetection_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release -ccs.clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects generic_timeseries_anomalydetection_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug -ccs.clean
