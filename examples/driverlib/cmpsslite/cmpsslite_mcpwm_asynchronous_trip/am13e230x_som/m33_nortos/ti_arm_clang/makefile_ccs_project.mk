
export: cmpsslite_mcpwm_asynchronous_trip_am13e230x_som_m33_nortos_ti_arm_clang-export
build: cmpsslite_mcpwm_asynchronous_trip_am13e230x_som_m33_nortos_ti_arm_clang-build
clean: cmpsslite_mcpwm_asynchronous_trip_am13e230x_som_m33_nortos_ti_arm_clang-clean

cmpsslite_mcpwm_asynchronous_trip_am13e230x_som_m33_nortos_ti_arm_clang-export: ## export
	@echo exporting cmpsslite_mcpwm_asynchronous_trip_am13e230x_som_m33_nortos_ti_arm_clang
	@$(MKDIR) $(CCS_WORKSPACE)
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) -application projectCreate -ccs.projectSpec examples/driverlib/cmpsslite/cmpsslite_mcpwm_asynchronous_trip/am13e230x_som/m33_nortos/ti_arm_clang/example.projectspec -ccs.overwrite full

cmpsslite_mcpwm_asynchronous_trip_am13e230x_som_m33_nortos_ti_arm_clang-build: cmpsslite_mcpwm_asynchronous_trip_am13e230x_som_m33_nortos_ti_arm_clang-clean
cmpsslite_mcpwm_asynchronous_trip_am13e230x_som_m33_nortos_ti_arm_clang-build: ## build
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects cmpsslite_mcpwm_asynchronous_trip_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects cmpsslite_mcpwm_asynchronous_trip_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug

cmpsslite_mcpwm_asynchronous_trip_am13e230x_som_m33_nortos_ti_arm_clang-clean: ## clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
	    -application projectBuild -ccs.projects cmpsslite_mcpwm_asynchronous_trip_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release -ccs.clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects cmpsslite_mcpwm_asynchronous_trip_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug -ccs.clean
