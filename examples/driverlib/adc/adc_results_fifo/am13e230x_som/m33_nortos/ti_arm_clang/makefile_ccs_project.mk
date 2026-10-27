
export: adc_results_fifo_am13e230x_som_m33_nortos_ti_arm_clang-export
build: adc_results_fifo_am13e230x_som_m33_nortos_ti_arm_clang-build
clean: adc_results_fifo_am13e230x_som_m33_nortos_ti_arm_clang-clean

adc_results_fifo_am13e230x_som_m33_nortos_ti_arm_clang-export: ## export
	@echo exporting adc_results_fifo_am13e230x_som_m33_nortos_ti_arm_clang
	@$(MKDIR) $(CCS_WORKSPACE)
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) -application projectCreate -ccs.projectSpec examples/driverlib/adc/adc_results_fifo/am13e230x_som/m33_nortos/ti_arm_clang/example.projectspec -ccs.overwrite full

adc_results_fifo_am13e230x_som_m33_nortos_ti_arm_clang-build: adc_results_fifo_am13e230x_som_m33_nortos_ti_arm_clang-clean
adc_results_fifo_am13e230x_som_m33_nortos_ti_arm_clang-build: ## build
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects adc_results_fifo_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects adc_results_fifo_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug

adc_results_fifo_am13e230x_som_m33_nortos_ti_arm_clang-clean: ## clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
	    -application projectBuild -ccs.projects adc_results_fifo_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release -ccs.clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects adc_results_fifo_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug -ccs.clean
