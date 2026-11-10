
export: sdfm_filter_sync_cpuread_am13e232x_lp_m33_nortos_ti_arm_clang-export
build: sdfm_filter_sync_cpuread_am13e232x_lp_m33_nortos_ti_arm_clang-build
clean: sdfm_filter_sync_cpuread_am13e232x_lp_m33_nortos_ti_arm_clang-clean

sdfm_filter_sync_cpuread_am13e232x_lp_m33_nortos_ti_arm_clang-export: ## export
	@echo exporting sdfm_filter_sync_cpuread_am13e232x_lp_m33_nortos_ti_arm_clang
	@$(MKDIR) $(CCS_WORKSPACE)
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) -application projectCreate -ccs.projectSpec examples/driverlib/sdfm/sdfm_filter_sync_cpuread/am13e232x_lp/m33_nortos/ti_arm_clang/example.projectspec -ccs.overwrite full

sdfm_filter_sync_cpuread_am13e232x_lp_m33_nortos_ti_arm_clang-build: sdfm_filter_sync_cpuread_am13e232x_lp_m33_nortos_ti_arm_clang-clean
sdfm_filter_sync_cpuread_am13e232x_lp_m33_nortos_ti_arm_clang-build: ## build
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects sdfm_filter_sync_cpuread_am13e232x_lp_m33_nortos_ti_arm_clang -ccs.configuration Release
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects sdfm_filter_sync_cpuread_am13e232x_lp_m33_nortos_ti_arm_clang -ccs.configuration Debug

sdfm_filter_sync_cpuread_am13e232x_lp_m33_nortos_ti_arm_clang-clean: ## clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
	    -application projectBuild -ccs.projects sdfm_filter_sync_cpuread_am13e232x_lp_m33_nortos_ti_arm_clang -ccs.configuration Release -ccs.clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects sdfm_filter_sync_cpuread_am13e232x_lp_m33_nortos_ti_arm_clang -ccs.configuration Debug -ccs.clean
