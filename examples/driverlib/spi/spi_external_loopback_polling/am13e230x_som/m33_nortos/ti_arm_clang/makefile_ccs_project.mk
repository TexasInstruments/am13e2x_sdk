
export: spi_external_loopback_polling_am13e230x_som_m33_nortos_ti_arm_clang-export
build: spi_external_loopback_polling_am13e230x_som_m33_nortos_ti_arm_clang-build
clean: spi_external_loopback_polling_am13e230x_som_m33_nortos_ti_arm_clang-clean

spi_external_loopback_polling_am13e230x_som_m33_nortos_ti_arm_clang-export: ## export
	@echo exporting spi_external_loopback_polling_am13e230x_som_m33_nortos_ti_arm_clang
	@$(MKDIR) $(CCS_WORKSPACE)
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) -application projectCreate -ccs.projectSpec examples/driverlib/spi/spi_external_loopback_polling/am13e230x_som/m33_nortos/ti_arm_clang/example.projectspec -ccs.overwrite full

spi_external_loopback_polling_am13e230x_som_m33_nortos_ti_arm_clang-build: spi_external_loopback_polling_am13e230x_som_m33_nortos_ti_arm_clang-clean
spi_external_loopback_polling_am13e230x_som_m33_nortos_ti_arm_clang-build: ## build
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects spi_external_loopback_polling_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects spi_external_loopback_polling_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug

spi_external_loopback_polling_am13e230x_som_m33_nortos_ti_arm_clang-clean: ## clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
	    -application projectBuild -ccs.projects spi_external_loopback_polling_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release -ccs.clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects spi_external_loopback_polling_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug -ccs.clean
