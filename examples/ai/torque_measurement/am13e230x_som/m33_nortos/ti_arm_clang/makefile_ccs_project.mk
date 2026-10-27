
export: torque_measurement_am13e230x_som_m33_nortos_ti_arm_clang-export
build: torque_measurement_am13e230x_som_m33_nortos_ti_arm_clang-build
clean: torque_measurement_am13e230x_som_m33_nortos_ti_arm_clang-clean

torque_measurement_am13e230x_som_m33_nortos_ti_arm_clang-export: ## export
	@echo exporting torque_measurement_am13e230x_som_m33_nortos_ti_arm_clang
	@$(MKDIR) $(CCS_WORKSPACE)
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) -application projectCreate -ccs.projectSpec examples/ai/torque_measurement/am13e230x_som/m33_nortos/ti_arm_clang/example.projectspec -ccs.overwrite full

torque_measurement_am13e230x_som_m33_nortos_ti_arm_clang-build: torque_measurement_am13e230x_som_m33_nortos_ti_arm_clang-clean
torque_measurement_am13e230x_som_m33_nortos_ti_arm_clang-build: ## build
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects torque_measurement_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects torque_measurement_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug

torque_measurement_am13e230x_som_m33_nortos_ti_arm_clang-clean: ## clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
	    -application projectBuild -ccs.projects torque_measurement_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release -ccs.clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects torque_measurement_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug -ccs.clean
