
export: 3sh_hall_sen_foc_drv8323rh_am13e230x_lp_m33_nortos_ti_arm_clang-export
build: 3sh_hall_sen_foc_drv8323rh_am13e230x_lp_m33_nortos_ti_arm_clang-build
clean: 3sh_hall_sen_foc_drv8323rh_am13e230x_lp_m33_nortos_ti_arm_clang-clean

3sh_hall_sen_foc_drv8323rh_am13e230x_lp_m33_nortos_ti_arm_clang-export: ## export
	@echo exporting 3sh_hall_sen_foc_drv8323rh_am13e230x_lp_m33_nortos_ti_arm_clang
	@$(MKDIR) $(CCS_WORKSPACE)
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) -application projectCreate -ccs.projectSpec solutions/motor_control/ufoc_lp_bxl/3sh_hall_sen_foc_drv8323rh/am13e230x_lp/m33_nortos/ti_arm_clang/example.projectspec -ccs.overwrite full

3sh_hall_sen_foc_drv8323rh_am13e230x_lp_m33_nortos_ti_arm_clang-build: 3sh_hall_sen_foc_drv8323rh_am13e230x_lp_m33_nortos_ti_arm_clang-clean
3sh_hall_sen_foc_drv8323rh_am13e230x_lp_m33_nortos_ti_arm_clang-build: ## build
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects 3sh_hall_sen_foc_drv8323rh_am13e230x_lp_m33_nortos_ti_arm_clang -ccs.configuration Release
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects 3sh_hall_sen_foc_drv8323rh_am13e230x_lp_m33_nortos_ti_arm_clang -ccs.configuration Debug

3sh_hall_sen_foc_drv8323rh_am13e230x_lp_m33_nortos_ti_arm_clang-clean: ## clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
	    -application projectBuild -ccs.projects 3sh_hall_sen_foc_drv8323rh_am13e230x_lp_m33_nortos_ti_arm_clang -ccs.configuration Release -ccs.clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects 3sh_hall_sen_foc_drv8323rh_am13e230x_lp_m33_nortos_ti_arm_clang -ccs.configuration Debug -ccs.clean
