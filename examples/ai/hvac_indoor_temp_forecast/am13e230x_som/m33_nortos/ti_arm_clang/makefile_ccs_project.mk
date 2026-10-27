
export: hvac_indoor_temp_forecast_am13e230x_som_m33_nortos_ti_arm_clang-export
build: hvac_indoor_temp_forecast_am13e230x_som_m33_nortos_ti_arm_clang-build
clean: hvac_indoor_temp_forecast_am13e230x_som_m33_nortos_ti_arm_clang-clean

hvac_indoor_temp_forecast_am13e230x_som_m33_nortos_ti_arm_clang-export: ## export
	@echo exporting hvac_indoor_temp_forecast_am13e230x_som_m33_nortos_ti_arm_clang
	@$(MKDIR) $(CCS_WORKSPACE)
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) -application projectCreate -ccs.projectSpec examples/ai/hvac_indoor_temp_forecast/am13e230x_som/m33_nortos/ti_arm_clang/example.projectspec -ccs.overwrite full

hvac_indoor_temp_forecast_am13e230x_som_m33_nortos_ti_arm_clang-build: hvac_indoor_temp_forecast_am13e230x_som_m33_nortos_ti_arm_clang-clean
hvac_indoor_temp_forecast_am13e230x_som_m33_nortos_ti_arm_clang-build: ## build
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects hvac_indoor_temp_forecast_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects hvac_indoor_temp_forecast_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug

hvac_indoor_temp_forecast_am13e230x_som_m33_nortos_ti_arm_clang-clean: ## clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
	    -application projectBuild -ccs.projects hvac_indoor_temp_forecast_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release -ccs.clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects hvac_indoor_temp_forecast_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug -ccs.clean
