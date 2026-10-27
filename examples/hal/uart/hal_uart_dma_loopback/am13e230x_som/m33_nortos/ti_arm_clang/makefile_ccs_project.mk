
export: hal_uart_dma_loopback_am13e230x_som_m33_nortos_ti_arm_clang-export
build: hal_uart_dma_loopback_am13e230x_som_m33_nortos_ti_arm_clang-build
clean: hal_uart_dma_loopback_am13e230x_som_m33_nortos_ti_arm_clang-clean

hal_uart_dma_loopback_am13e230x_som_m33_nortos_ti_arm_clang-export: ## export
	@echo exporting hal_uart_dma_loopback_am13e230x_som_m33_nortos_ti_arm_clang
	@$(MKDIR) $(CCS_WORKSPACE)
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) -application projectCreate -ccs.projectSpec examples/hal/uart/hal_uart_dma_loopback/am13e230x_som/m33_nortos/ti_arm_clang/example.projectspec -ccs.overwrite full

hal_uart_dma_loopback_am13e230x_som_m33_nortos_ti_arm_clang-build: hal_uart_dma_loopback_am13e230x_som_m33_nortos_ti_arm_clang-clean
hal_uart_dma_loopback_am13e230x_som_m33_nortos_ti_arm_clang-build: ## build
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects hal_uart_dma_loopback_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects hal_uart_dma_loopback_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug

hal_uart_dma_loopback_am13e230x_som_m33_nortos_ti_arm_clang-clean: ## clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
	    -application projectBuild -ccs.projects hal_uart_dma_loopback_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release -ccs.clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects hal_uart_dma_loopback_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug -ccs.clean
