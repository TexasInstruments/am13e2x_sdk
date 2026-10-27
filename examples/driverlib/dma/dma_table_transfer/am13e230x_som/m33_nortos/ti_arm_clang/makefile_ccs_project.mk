
export: dma_table_transfer_am13e230x_som_m33_nortos_ti_arm_clang-export
build: dma_table_transfer_am13e230x_som_m33_nortos_ti_arm_clang-build
clean: dma_table_transfer_am13e230x_som_m33_nortos_ti_arm_clang-clean

dma_table_transfer_am13e230x_som_m33_nortos_ti_arm_clang-export: ## export
	@echo exporting dma_table_transfer_am13e230x_som_m33_nortos_ti_arm_clang
	@$(MKDIR) $(CCS_WORKSPACE)
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) -application projectCreate -ccs.projectSpec examples/driverlib/dma/dma_table_transfer/am13e230x_som/m33_nortos/ti_arm_clang/example.projectspec -ccs.overwrite full

dma_table_transfer_am13e230x_som_m33_nortos_ti_arm_clang-build: dma_table_transfer_am13e230x_som_m33_nortos_ti_arm_clang-clean
dma_table_transfer_am13e230x_som_m33_nortos_ti_arm_clang-build: ## build
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects dma_table_transfer_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects dma_table_transfer_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug

dma_table_transfer_am13e230x_som_m33_nortos_ti_arm_clang-clean: ## clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
	    -application projectBuild -ccs.projects dma_table_transfer_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release -ccs.clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects dma_table_transfer_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug -ccs.clean
