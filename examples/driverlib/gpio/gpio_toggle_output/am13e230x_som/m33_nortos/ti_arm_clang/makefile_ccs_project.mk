
export: gpio_output_toggle_am13e230x_som_m33_nortos_ti_arm_clang-export
build: gpio_output_toggle_am13e230x_som_m33_nortos_ti_arm_clang-build
clean: gpio_output_toggle_am13e230x_som_m33_nortos_ti_arm_clang-clean

gpio_output_toggle_am13e230x_som_m33_nortos_ti_arm_clang-export: ## export
	@echo exporting gpio_output_toggle_am13e230x_som_m33_nortos_ti_arm_clang
	@$(MKDIR) $(CCS_WORKSPACE)
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) -application projectCreate -ccs.projectSpec examples/driverlib/gpio/gpio_toggle_output/am13e230x_som/m33_nortos/ti_arm_clang/example.projectspec -ccs.overwrite full

gpio_output_toggle_am13e230x_som_m33_nortos_ti_arm_clang-build: gpio_output_toggle_am13e230x_som_m33_nortos_ti_arm_clang-clean
gpio_output_toggle_am13e230x_som_m33_nortos_ti_arm_clang-build: ## build
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects gpio_output_toggle_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects gpio_output_toggle_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug

gpio_output_toggle_am13e230x_som_m33_nortos_ti_arm_clang-clean: ## clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
	    -application projectBuild -ccs.projects gpio_output_toggle_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release -ccs.clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects gpio_output_toggle_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug -ccs.clean
