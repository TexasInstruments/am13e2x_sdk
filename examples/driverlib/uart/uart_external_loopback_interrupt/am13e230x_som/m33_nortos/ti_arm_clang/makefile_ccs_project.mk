
export: uart_external_loopback_interrupt_am13e230x_som_m33_nortos_ti_arm_clang-export
build: uart_external_loopback_interrupt_am13e230x_som_m33_nortos_ti_arm_clang-build
clean: uart_external_loopback_interrupt_am13e230x_som_m33_nortos_ti_arm_clang-clean

uart_external_loopback_interrupt_am13e230x_som_m33_nortos_ti_arm_clang-export: ## export
	@echo exporting uart_external_loopback_interrupt_am13e230x_som_m33_nortos_ti_arm_clang
	@$(MKDIR) $(CCS_WORKSPACE)
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) -application projectCreate -ccs.projectSpec examples/driverlib/uart/uart_external_loopback_interrupt/am13e230x_som/m33_nortos/ti_arm_clang/example.projectspec -ccs.overwrite full

uart_external_loopback_interrupt_am13e230x_som_m33_nortos_ti_arm_clang-build: uart_external_loopback_interrupt_am13e230x_som_m33_nortos_ti_arm_clang-clean
uart_external_loopback_interrupt_am13e230x_som_m33_nortos_ti_arm_clang-build: ## build
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects uart_external_loopback_interrupt_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects uart_external_loopback_interrupt_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug

uart_external_loopback_interrupt_am13e230x_som_m33_nortos_ti_arm_clang-clean: ## clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
	    -application projectBuild -ccs.projects uart_external_loopback_interrupt_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release -ccs.clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects uart_external_loopback_interrupt_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug -ccs.clean
