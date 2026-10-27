
export: cmpsslite_dac_output_am13e230x_lp_m33_nortos_iar_arm-export
build: cmpsslite_dac_output_am13e230x_lp_m33_nortos_iar_arm-build
clean: cmpsslite_dac_output_am13e230x_lp_m33_nortos_iar_arm-clean

cmpsslite_dac_output_am13e230x_lp_m33_nortos_iar_arm-export: ## export
	@echo exporting cmpsslite_dac_output_am13e230x_lp_m33_nortos_iar_arm
	@$(MKDIR) $(IAR_WORKSPACE)/cmpsslite_dac_output_am13e230x_lp_m33_nortos_iar_arm
	@$(COPY) examples/driverlib/cmpsslite/cmpsslite_dac_output/am13e230x_lp/m33_nortos/iar_arm/cmpsslite_dac_output_am13e230x_lp_m33_nortos_iar_arm.ewd $(IAR_WORKSPACE)/cmpsslite_dac_output_am13e230x_lp_m33_nortos_iar_arm
	@$(COPY) examples/driverlib/cmpsslite/cmpsslite_dac_output/am13e230x_lp/m33_nortos/iar_arm/cmpsslite_dac_output_am13e230x_lp_m33_nortos_iar_arm.ewp $(IAR_WORKSPACE)/cmpsslite_dac_output_am13e230x_lp_m33_nortos_iar_arm
	@$(COPY) examples/driverlib/cmpsslite/cmpsslite_dac_output/am13e230x_lp/m33_nortos/iar_arm/cmpsslite_dac_output_am13e230x_lp_m33_nortos_iar_arm.ipcf $(IAR_WORKSPACE)/cmpsslite_dac_output_am13e230x_lp_m33_nortos_iar_arm
	@$(COPY) examples/driverlib/cmpsslite/cmpsslite_dac_output/am13e230x_lp/m33_nortos/iar_arm/SysConfig_Generated_Files.ipcf $(IAR_WORKSPACE)/cmpsslite_dac_output_am13e230x_lp_m33_nortos_iar_arm

cmpsslite_dac_output_am13e230x_lp_m33_nortos_iar_arm-build: ## build
	@$(IAR_CLI) $(IAR_WORKSPACE)/cmpsslite_dac_output_am13e230x_lp_m33_nortos_iar_arm/cmpsslite_dac_output_am13e230x_lp_m33_nortos_iar_arm.ewp -build Debug -varfile tools/iar/TI_AM13E230X_SDK_IAR_VARS_$(OS_NAME).custom_argvars
	@$(IAR_CLI) $(IAR_WORKSPACE)/cmpsslite_dac_output_am13e230x_lp_m33_nortos_iar_arm/cmpsslite_dac_output_am13e230x_lp_m33_nortos_iar_arm.ewp -build Release -varfile tools/iar/TI_AM13E230X_SDK_IAR_VARS_$(OS_NAME).custom_argvars

cmpsslite_dac_output_am13e230x_lp_m33_nortos_iar_arm-clean: ## clean
	@$(IAR_CLI) $(IAR_WORKSPACE)/cmpsslite_dac_output_am13e230x_lp_m33_nortos_iar_arm/cmpsslite_dac_output_am13e230x_lp_m33_nortos_iar_arm.ewp -clean Debug -varfile tools/iar/TI_AM13E230X_SDK_IAR_VARS_$(OS_NAME).custom_argvars
	@$(IAR_CLI) $(IAR_WORKSPACE)/cmpsslite_dac_output_am13e230x_lp_m33_nortos_iar_arm/cmpsslite_dac_output_am13e230x_lp_m33_nortos_iar_arm.ewp -clean Release -varfile tools/iar/TI_AM13E230X_SDK_IAR_VARS_$(OS_NAME).custom_argvars