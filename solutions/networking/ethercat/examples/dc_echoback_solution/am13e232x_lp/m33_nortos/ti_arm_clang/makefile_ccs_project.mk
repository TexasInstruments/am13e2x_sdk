
export: dc_echoback_solution_am13e232x_lp_m33_nortos_ti_arm_clang-export
build: dc_echoback_solution_am13e232x_lp_m33_nortos_ti_arm_clang-build
clean: dc_echoback_solution_am13e232x_lp_m33_nortos_ti_arm_clang-clean

dc_echoback_solution_am13e232x_lp_m33_nortos_ti_arm_clang-export: ## export
	@echo exporting dc_echoback_solution_am13e232x_lp_m33_nortos_ti_arm_clang
	@$(MKDIR) $(CCS_WORKSPACE)
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) -application projectCreate -ccs.projectSpec solutions/networking/ethercat/examples/dc_echoback_solution/am13e232x_lp/m33_nortos/ti_arm_clang/example.projectspec -ccs.overwrite full

dc_echoback_solution_am13e232x_lp_m33_nortos_ti_arm_clang-build: dc_echoback_solution_am13e232x_lp_m33_nortos_ti_arm_clang-clean
dc_echoback_solution_am13e232x_lp_m33_nortos_ti_arm_clang-build: ## build
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects dc_echoback_solution_am13e232x_lp_m33_nortos_ti_arm_clang -ccs.configuration Release
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects dc_echoback_solution_am13e232x_lp_m33_nortos_ti_arm_clang -ccs.configuration Debug

dc_echoback_solution_am13e232x_lp_m33_nortos_ti_arm_clang-clean: ## clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
	    -application projectBuild -ccs.projects dc_echoback_solution_am13e232x_lp_m33_nortos_ti_arm_clang -ccs.configuration Release -ccs.clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects dc_echoback_solution_am13e232x_lp_m33_nortos_ti_arm_clang -ccs.configuration Debug -ccs.clean
