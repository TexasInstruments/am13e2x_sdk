
export: ecap_capture_pwm_am13e230x_som_m33_nortos_ti_arm_clang-export
build: ecap_capture_pwm_am13e230x_som_m33_nortos_ti_arm_clang-build
clean: ecap_capture_pwm_am13e230x_som_m33_nortos_ti_arm_clang-clean

ecap_capture_pwm_am13e230x_som_m33_nortos_ti_arm_clang-export: ## export
	@echo exporting ecap_capture_pwm_am13e230x_som_m33_nortos_ti_arm_clang
	@$(MKDIR) $(CCS_WORKSPACE)
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) -application projectCreate -ccs.projectSpec examples/driverlib/ecap/ecap_capture_pwm/am13e230x_som/m33_nortos/ti_arm_clang/example.projectspec -ccs.overwrite full

ecap_capture_pwm_am13e230x_som_m33_nortos_ti_arm_clang-build: ecap_capture_pwm_am13e230x_som_m33_nortos_ti_arm_clang-clean
ecap_capture_pwm_am13e230x_som_m33_nortos_ti_arm_clang-build: ## build
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects ecap_capture_pwm_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects ecap_capture_pwm_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug

ecap_capture_pwm_am13e230x_som_m33_nortos_ti_arm_clang-clean: ## clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
	    -application projectBuild -ccs.projects ecap_capture_pwm_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release -ccs.clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects ecap_capture_pwm_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug -ccs.clean
