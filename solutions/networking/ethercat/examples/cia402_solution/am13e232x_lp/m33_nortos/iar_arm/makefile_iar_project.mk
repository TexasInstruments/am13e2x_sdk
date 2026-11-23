
export: cia402_solution_am13e232x_lp_m33_nortos_iar_arm-export
build: cia402_solution_am13e232x_lp_m33_nortos_iar_arm-build
clean: cia402_solution_am13e232x_lp_m33_nortos_iar_arm-clean

cia402_solution_am13e232x_lp_m33_nortos_iar_arm-export: ## export
	@echo exporting cia402_solution_am13e232x_lp_m33_nortos_iar_arm
	@$(MKDIR) $(IAR_WORKSPACE)/cia402_solution_am13e232x_lp_m33_nortos_iar_arm
	@$(COPY) solutions/networking/ethercat/examples/cia402_solution/am13e232x_lp/m33_nortos/iar_arm/cia402_solution_am13e232x_lp_m33_nortos_iar_arm.ewd $(IAR_WORKSPACE)/cia402_solution_am13e232x_lp_m33_nortos_iar_arm
	@$(COPY) solutions/networking/ethercat/examples/cia402_solution/am13e232x_lp/m33_nortos/iar_arm/cia402_solution_am13e232x_lp_m33_nortos_iar_arm.ewp $(IAR_WORKSPACE)/cia402_solution_am13e232x_lp_m33_nortos_iar_arm
	@$(COPY) solutions/networking/ethercat/examples/cia402_solution/am13e232x_lp/m33_nortos/iar_arm/cia402_solution_am13e232x_lp_m33_nortos_iar_arm.ipcf $(IAR_WORKSPACE)/cia402_solution_am13e232x_lp_m33_nortos_iar_arm
	@$(COPY) solutions/networking/ethercat/examples/cia402_solution/am13e232x_lp/m33_nortos/iar_arm/SysConfig_Generated_Files.ipcf $(IAR_WORKSPACE)/cia402_solution_am13e232x_lp_m33_nortos_iar_arm

cia402_solution_am13e232x_lp_m33_nortos_iar_arm-build: ## build
	@$(IAR_CLI) $(IAR_WORKSPACE)/cia402_solution_am13e232x_lp_m33_nortos_iar_arm/cia402_solution_am13e232x_lp_m33_nortos_iar_arm.ewp -build Debug -varfile tools/iar/TI_AM13E2X_SDK_IAR_VARS_$(OS_NAME).custom_argvars
	@$(IAR_CLI) $(IAR_WORKSPACE)/cia402_solution_am13e232x_lp_m33_nortos_iar_arm/cia402_solution_am13e232x_lp_m33_nortos_iar_arm.ewp -build Release -varfile tools/iar/TI_AM13E2X_SDK_IAR_VARS_$(OS_NAME).custom_argvars

cia402_solution_am13e232x_lp_m33_nortos_iar_arm-clean: ## clean
	@$(IAR_CLI) $(IAR_WORKSPACE)/cia402_solution_am13e232x_lp_m33_nortos_iar_arm/cia402_solution_am13e232x_lp_m33_nortos_iar_arm.ewp -clean Debug -varfile tools/iar/TI_AM13E2X_SDK_IAR_VARS_$(OS_NAME).custom_argvars
	@$(IAR_CLI) $(IAR_WORKSPACE)/cia402_solution_am13e232x_lp_m33_nortos_iar_arm/cia402_solution_am13e232x_lp_m33_nortos_iar_arm.ewp -clean Release -varfile tools/iar/TI_AM13E2X_SDK_IAR_VARS_$(OS_NAME).custom_argvars