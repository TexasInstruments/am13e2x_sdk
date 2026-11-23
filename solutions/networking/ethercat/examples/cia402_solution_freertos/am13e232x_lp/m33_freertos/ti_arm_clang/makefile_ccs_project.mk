
export: cia402_solution_freertos_am13e232x_lp_m33_freertos_ti_arm_clang-export
build: cia402_solution_freertos_am13e232x_lp_m33_freertos_ti_arm_clang-build
clean: cia402_solution_freertos_am13e232x_lp_m33_freertos_ti_arm_clang-clean

cia402_solution_freertos_am13e232x_lp_m33_freertos_ti_arm_clang-export: ## export
	@echo exporting cia402_solution_freertos_am13e232x_lp_m33_freertos_ti_arm_clang
	@$(MKDIR) $(CCS_WORKSPACE)
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) -application projectCreate -ccs.projectSpec solutions/networking/ethercat/examples/cia402_solution_freertos/am13e232x_lp/m33_freertos/ti_arm_clang/example.projectspec -ccs.overwrite full

cia402_solution_freertos_am13e232x_lp_m33_freertos_ti_arm_clang-build: cia402_solution_freertos_am13e232x_lp_m33_freertos_ti_arm_clang-clean
cia402_solution_freertos_am13e232x_lp_m33_freertos_ti_arm_clang-build: ## build
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects cia402_solution_freertos_am13e232x_lp_m33_freertos_ti_arm_clang -ccs.configuration Release
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects cia402_solution_freertos_am13e232x_lp_m33_freertos_ti_arm_clang -ccs.configuration Debug

cia402_solution_freertos_am13e232x_lp_m33_freertos_ti_arm_clang-clean: ## clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
	    -application projectBuild -ccs.projects cia402_solution_freertos_am13e232x_lp_m33_freertos_ti_arm_clang -ccs.configuration Release -ccs.clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects cia402_solution_freertos_am13e232x_lp_m33_freertos_ti_arm_clang -ccs.configuration Debug -ccs.clean
