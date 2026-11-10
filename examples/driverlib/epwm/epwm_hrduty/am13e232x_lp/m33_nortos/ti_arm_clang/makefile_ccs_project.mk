
export: epwm_hrduty_am13e232x_lp_m33_nortos_ti_arm_clang-export
build: epwm_hrduty_am13e232x_lp_m33_nortos_ti_arm_clang-build
clean: epwm_hrduty_am13e232x_lp_m33_nortos_ti_arm_clang-clean

epwm_hrduty_am13e232x_lp_m33_nortos_ti_arm_clang-export: ## export
	@echo exporting epwm_hrduty_am13e232x_lp_m33_nortos_ti_arm_clang
	@$(MKDIR) $(CCS_WORKSPACE)
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) -application projectCreate -ccs.projectSpec examples/driverlib/epwm/epwm_hrduty/am13e232x_lp/m33_nortos/ti_arm_clang/example.projectspec -ccs.overwrite full

epwm_hrduty_am13e232x_lp_m33_nortos_ti_arm_clang-build: epwm_hrduty_am13e232x_lp_m33_nortos_ti_arm_clang-clean
epwm_hrduty_am13e232x_lp_m33_nortos_ti_arm_clang-build: ## build
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects epwm_hrduty_am13e232x_lp_m33_nortos_ti_arm_clang -ccs.configuration Release
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects epwm_hrduty_am13e232x_lp_m33_nortos_ti_arm_clang -ccs.configuration Debug

epwm_hrduty_am13e232x_lp_m33_nortos_ti_arm_clang-clean: ## clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
	    -application projectBuild -ccs.projects epwm_hrduty_am13e232x_lp_m33_nortos_ti_arm_clang -ccs.configuration Release -ccs.clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects epwm_hrduty_am13e232x_lp_m33_nortos_ti_arm_clang -ccs.configuration Debug -ccs.clean
