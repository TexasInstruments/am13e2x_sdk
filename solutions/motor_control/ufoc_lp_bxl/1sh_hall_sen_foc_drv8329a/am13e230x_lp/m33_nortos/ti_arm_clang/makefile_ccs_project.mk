
export: 1sh_hall_sen_foc_drv8329a_am13e230x_lp_m33_nortos_ti_arm_clang-export
build: 1sh_hall_sen_foc_drv8329a_am13e230x_lp_m33_nortos_ti_arm_clang-build
clean: 1sh_hall_sen_foc_drv8329a_am13e230x_lp_m33_nortos_ti_arm_clang-clean

1sh_hall_sen_foc_drv8329a_am13e230x_lp_m33_nortos_ti_arm_clang-export: ## export
	@echo exporting 1sh_hall_sen_foc_drv8329a_am13e230x_lp_m33_nortos_ti_arm_clang
	@$(MKDIR) $(CCS_WORKSPACE)
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) -application projectCreate -ccs.projectSpec solutions/motor_control/ufoc_lp_bxl/1sh_hall_sen_foc_drv8329a/am13e230x_lp/m33_nortos/ti_arm_clang/example.projectspec -ccs.overwrite full

1sh_hall_sen_foc_drv8329a_am13e230x_lp_m33_nortos_ti_arm_clang-build: 1sh_hall_sen_foc_drv8329a_am13e230x_lp_m33_nortos_ti_arm_clang-clean
1sh_hall_sen_foc_drv8329a_am13e230x_lp_m33_nortos_ti_arm_clang-build: ## build
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects 1sh_hall_sen_foc_drv8329a_am13e230x_lp_m33_nortos_ti_arm_clang -ccs.configuration Release
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects 1sh_hall_sen_foc_drv8329a_am13e230x_lp_m33_nortos_ti_arm_clang -ccs.configuration Debug

1sh_hall_sen_foc_drv8329a_am13e230x_lp_m33_nortos_ti_arm_clang-clean: ## clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
	    -application projectBuild -ccs.projects 1sh_hall_sen_foc_drv8329a_am13e230x_lp_m33_nortos_ti_arm_clang -ccs.configuration Release -ccs.clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects 1sh_hall_sen_foc_drv8329a_am13e230x_lp_m33_nortos_ti_arm_clang -ccs.configuration Debug -ccs.clean
