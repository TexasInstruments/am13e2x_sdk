
export: i2c_external_loopback_interrupt_am13e230x_som_m33_nortos_ti_arm_clang-export
build: i2c_external_loopback_interrupt_am13e230x_som_m33_nortos_ti_arm_clang-build
clean: i2c_external_loopback_interrupt_am13e230x_som_m33_nortos_ti_arm_clang-clean

i2c_external_loopback_interrupt_am13e230x_som_m33_nortos_ti_arm_clang-export: ## export
	@echo exporting i2c_external_loopback_interrupt_am13e230x_som_m33_nortos_ti_arm_clang
	@$(MKDIR) $(CCS_WORKSPACE)
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) -application projectCreate -ccs.projectSpec examples/driverlib/i2c/i2c_external_loopback_interrupt/am13e230x_som/m33_nortos/ti_arm_clang/example.projectspec -ccs.overwrite full

i2c_external_loopback_interrupt_am13e230x_som_m33_nortos_ti_arm_clang-build: i2c_external_loopback_interrupt_am13e230x_som_m33_nortos_ti_arm_clang-clean
i2c_external_loopback_interrupt_am13e230x_som_m33_nortos_ti_arm_clang-build: ## build
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects i2c_external_loopback_interrupt_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects i2c_external_loopback_interrupt_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug

i2c_external_loopback_interrupt_am13e230x_som_m33_nortos_ti_arm_clang-clean: ## clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
	    -application projectBuild -ccs.projects i2c_external_loopback_interrupt_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release -ccs.clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects i2c_external_loopback_interrupt_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug -ccs.clean
