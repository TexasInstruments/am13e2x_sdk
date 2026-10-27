
export: forecasting_pmsm_rotor_temp_am13e230x_som_m33_nortos_ti_arm_clang-export
build: forecasting_pmsm_rotor_temp_am13e230x_som_m33_nortos_ti_arm_clang-build
clean: forecasting_pmsm_rotor_temp_am13e230x_som_m33_nortos_ti_arm_clang-clean

forecasting_pmsm_rotor_temp_am13e230x_som_m33_nortos_ti_arm_clang-export: ## export
	@echo exporting forecasting_pmsm_rotor_temp_am13e230x_som_m33_nortos_ti_arm_clang
	@$(MKDIR) $(CCS_WORKSPACE)
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) -application projectCreate -ccs.projectSpec examples/ai/forecasting_pmsm_rotor_temp/am13e230x_som/m33_nortos/ti_arm_clang/example.projectspec -ccs.overwrite full

forecasting_pmsm_rotor_temp_am13e230x_som_m33_nortos_ti_arm_clang-build: forecasting_pmsm_rotor_temp_am13e230x_som_m33_nortos_ti_arm_clang-clean
forecasting_pmsm_rotor_temp_am13e230x_som_m33_nortos_ti_arm_clang-build: ## build
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects forecasting_pmsm_rotor_temp_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects forecasting_pmsm_rotor_temp_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug

forecasting_pmsm_rotor_temp_am13e230x_som_m33_nortos_ti_arm_clang-clean: ## clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
	    -application projectBuild -ccs.projects forecasting_pmsm_rotor_temp_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release -ccs.clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects forecasting_pmsm_rotor_temp_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug -ccs.clean
