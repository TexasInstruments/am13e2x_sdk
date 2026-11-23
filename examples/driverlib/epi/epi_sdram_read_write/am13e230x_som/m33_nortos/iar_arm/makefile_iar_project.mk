
export: epi_sdram_read_write_am13e230x_som_m33_nortos_iar_arm-export
build: epi_sdram_read_write_am13e230x_som_m33_nortos_iar_arm-build
clean: epi_sdram_read_write_am13e230x_som_m33_nortos_iar_arm-clean

epi_sdram_read_write_am13e230x_som_m33_nortos_iar_arm-export: ## export
	@echo exporting epi_sdram_read_write_am13e230x_som_m33_nortos_iar_arm
	@$(MKDIR) $(IAR_WORKSPACE)/epi_sdram_read_write_am13e230x_som_m33_nortos_iar_arm
	@$(COPY) examples/driverlib/epi/epi_sdram_read_write/am13e230x_som/m33_nortos/iar_arm/epi_sdram_read_write_am13e230x_som_m33_nortos_iar_arm.ewd $(IAR_WORKSPACE)/epi_sdram_read_write_am13e230x_som_m33_nortos_iar_arm
	@$(COPY) examples/driverlib/epi/epi_sdram_read_write/am13e230x_som/m33_nortos/iar_arm/epi_sdram_read_write_am13e230x_som_m33_nortos_iar_arm.ewp $(IAR_WORKSPACE)/epi_sdram_read_write_am13e230x_som_m33_nortos_iar_arm
	@$(COPY) examples/driverlib/epi/epi_sdram_read_write/am13e230x_som/m33_nortos/iar_arm/epi_sdram_read_write_am13e230x_som_m33_nortos_iar_arm.ipcf $(IAR_WORKSPACE)/epi_sdram_read_write_am13e230x_som_m33_nortos_iar_arm
	@$(COPY) examples/driverlib/epi/epi_sdram_read_write/am13e230x_som/m33_nortos/iar_arm/SysConfig_Generated_Files.ipcf $(IAR_WORKSPACE)/epi_sdram_read_write_am13e230x_som_m33_nortos_iar_arm

epi_sdram_read_write_am13e230x_som_m33_nortos_iar_arm-build: ## build
	@$(IAR_CLI) $(IAR_WORKSPACE)/epi_sdram_read_write_am13e230x_som_m33_nortos_iar_arm/epi_sdram_read_write_am13e230x_som_m33_nortos_iar_arm.ewp -build Debug -varfile tools/iar/TI_AM13E2X_SDK_IAR_VARS_$(OS_NAME).custom_argvars
	@$(IAR_CLI) $(IAR_WORKSPACE)/epi_sdram_read_write_am13e230x_som_m33_nortos_iar_arm/epi_sdram_read_write_am13e230x_som_m33_nortos_iar_arm.ewp -build Release -varfile tools/iar/TI_AM13E2X_SDK_IAR_VARS_$(OS_NAME).custom_argvars

epi_sdram_read_write_am13e230x_som_m33_nortos_iar_arm-clean: ## clean
	@$(IAR_CLI) $(IAR_WORKSPACE)/epi_sdram_read_write_am13e230x_som_m33_nortos_iar_arm/epi_sdram_read_write_am13e230x_som_m33_nortos_iar_arm.ewp -clean Debug -varfile tools/iar/TI_AM13E2X_SDK_IAR_VARS_$(OS_NAME).custom_argvars
	@$(IAR_CLI) $(IAR_WORKSPACE)/epi_sdram_read_write_am13e230x_som_m33_nortos_iar_arm/epi_sdram_read_write_am13e230x_som_m33_nortos_iar_arm.ewp -clean Release -varfile tools/iar/TI_AM13E2X_SDK_IAR_VARS_$(OS_NAME).custom_argvars