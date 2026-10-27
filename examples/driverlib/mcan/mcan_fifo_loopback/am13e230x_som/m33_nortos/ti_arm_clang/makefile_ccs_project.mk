
export: mcan_fifo_loopback_am13e230x_som_m33_nortos_ti_arm_clang-export
build: mcan_fifo_loopback_am13e230x_som_m33_nortos_ti_arm_clang-build
clean: mcan_fifo_loopback_am13e230x_som_m33_nortos_ti_arm_clang-clean

mcan_fifo_loopback_am13e230x_som_m33_nortos_ti_arm_clang-export: ## export
	@echo exporting mcan_fifo_loopback_am13e230x_som_m33_nortos_ti_arm_clang
	@$(MKDIR) $(CCS_WORKSPACE)
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) -application projectCreate -ccs.projectSpec examples/driverlib/mcan/mcan_fifo_loopback/am13e230x_som/m33_nortos/ti_arm_clang/example.projectspec -ccs.overwrite full

mcan_fifo_loopback_am13e230x_som_m33_nortos_ti_arm_clang-build: mcan_fifo_loopback_am13e230x_som_m33_nortos_ti_arm_clang-clean
mcan_fifo_loopback_am13e230x_som_m33_nortos_ti_arm_clang-build: ## build
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects mcan_fifo_loopback_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects mcan_fifo_loopback_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug

mcan_fifo_loopback_am13e230x_som_m33_nortos_ti_arm_clang-clean: ## clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
	    -application projectBuild -ccs.projects mcan_fifo_loopback_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release -ccs.clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects mcan_fifo_loopback_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug -ccs.clean
