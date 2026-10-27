
export: pga_noninverting_mode_am13e230x_lp_m33_nortos_iar_arm-export
build: pga_noninverting_mode_am13e230x_lp_m33_nortos_iar_arm-build
clean: pga_noninverting_mode_am13e230x_lp_m33_nortos_iar_arm-clean

pga_noninverting_mode_am13e230x_lp_m33_nortos_iar_arm-export: ## export
	@echo exporting pga_noninverting_mode_am13e230x_lp_m33_nortos_iar_arm
	@$(MKDIR) $(IAR_WORKSPACE)/pga_noninverting_mode_am13e230x_lp_m33_nortos_iar_arm
	@$(COPY) examples/driverlib/pga/pga_noninverting_mode/am13e230x_lp/m33_nortos/iar_arm/pga_noninverting_mode_am13e230x_lp_m33_nortos_iar_arm.ewd $(IAR_WORKSPACE)/pga_noninverting_mode_am13e230x_lp_m33_nortos_iar_arm
	@$(COPY) examples/driverlib/pga/pga_noninverting_mode/am13e230x_lp/m33_nortos/iar_arm/pga_noninverting_mode_am13e230x_lp_m33_nortos_iar_arm.ewp $(IAR_WORKSPACE)/pga_noninverting_mode_am13e230x_lp_m33_nortos_iar_arm
	@$(COPY) examples/driverlib/pga/pga_noninverting_mode/am13e230x_lp/m33_nortos/iar_arm/pga_noninverting_mode_am13e230x_lp_m33_nortos_iar_arm.ipcf $(IAR_WORKSPACE)/pga_noninverting_mode_am13e230x_lp_m33_nortos_iar_arm
	@$(COPY) examples/driverlib/pga/pga_noninverting_mode/am13e230x_lp/m33_nortos/iar_arm/SysConfig_Generated_Files.ipcf $(IAR_WORKSPACE)/pga_noninverting_mode_am13e230x_lp_m33_nortos_iar_arm

pga_noninverting_mode_am13e230x_lp_m33_nortos_iar_arm-build: ## build
	@$(IAR_CLI) $(IAR_WORKSPACE)/pga_noninverting_mode_am13e230x_lp_m33_nortos_iar_arm/pga_noninverting_mode_am13e230x_lp_m33_nortos_iar_arm.ewp -build Debug -varfile tools/iar/TI_AM13E230X_SDK_IAR_VARS_$(OS_NAME).custom_argvars
	@$(IAR_CLI) $(IAR_WORKSPACE)/pga_noninverting_mode_am13e230x_lp_m33_nortos_iar_arm/pga_noninverting_mode_am13e230x_lp_m33_nortos_iar_arm.ewp -build Release -varfile tools/iar/TI_AM13E230X_SDK_IAR_VARS_$(OS_NAME).custom_argvars

pga_noninverting_mode_am13e230x_lp_m33_nortos_iar_arm-clean: ## clean
	@$(IAR_CLI) $(IAR_WORKSPACE)/pga_noninverting_mode_am13e230x_lp_m33_nortos_iar_arm/pga_noninverting_mode_am13e230x_lp_m33_nortos_iar_arm.ewp -clean Debug -varfile tools/iar/TI_AM13E230X_SDK_IAR_VARS_$(OS_NAME).custom_argvars
	@$(IAR_CLI) $(IAR_WORKSPACE)/pga_noninverting_mode_am13e230x_lp_m33_nortos_iar_arm/pga_noninverting_mode_am13e230x_lp_m33_nortos_iar_arm.ewp -clean Release -varfile tools/iar/TI_AM13E230X_SDK_IAR_VARS_$(OS_NAME).custom_argvars