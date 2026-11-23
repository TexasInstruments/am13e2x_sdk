
export: dc_echoback_solution_am13e232x_lp_m33_nortos_iar_arm-export
build: dc_echoback_solution_am13e232x_lp_m33_nortos_iar_arm-build
clean: dc_echoback_solution_am13e232x_lp_m33_nortos_iar_arm-clean

dc_echoback_solution_am13e232x_lp_m33_nortos_iar_arm-export: ## export
	@echo exporting dc_echoback_solution_am13e232x_lp_m33_nortos_iar_arm
	@$(MKDIR) $(IAR_WORKSPACE)/dc_echoback_solution_am13e232x_lp_m33_nortos_iar_arm
	@$(COPY) solutions/networking/ethercat/examples/dc_echoback_solution/am13e232x_lp/m33_nortos/iar_arm/dc_echoback_solution_am13e232x_lp_m33_nortos_iar_arm.ewd $(IAR_WORKSPACE)/dc_echoback_solution_am13e232x_lp_m33_nortos_iar_arm
	@$(COPY) solutions/networking/ethercat/examples/dc_echoback_solution/am13e232x_lp/m33_nortos/iar_arm/dc_echoback_solution_am13e232x_lp_m33_nortos_iar_arm.ewp $(IAR_WORKSPACE)/dc_echoback_solution_am13e232x_lp_m33_nortos_iar_arm
	@$(COPY) solutions/networking/ethercat/examples/dc_echoback_solution/am13e232x_lp/m33_nortos/iar_arm/dc_echoback_solution_am13e232x_lp_m33_nortos_iar_arm.ipcf $(IAR_WORKSPACE)/dc_echoback_solution_am13e232x_lp_m33_nortos_iar_arm
	@$(COPY) solutions/networking/ethercat/examples/dc_echoback_solution/am13e232x_lp/m33_nortos/iar_arm/SysConfig_Generated_Files.ipcf $(IAR_WORKSPACE)/dc_echoback_solution_am13e232x_lp_m33_nortos_iar_arm

dc_echoback_solution_am13e232x_lp_m33_nortos_iar_arm-build: ## build
	@$(IAR_CLI) $(IAR_WORKSPACE)/dc_echoback_solution_am13e232x_lp_m33_nortos_iar_arm/dc_echoback_solution_am13e232x_lp_m33_nortos_iar_arm.ewp -build Debug -varfile tools/iar/TI_AM13E2X_SDK_IAR_VARS_$(OS_NAME).custom_argvars
	@$(IAR_CLI) $(IAR_WORKSPACE)/dc_echoback_solution_am13e232x_lp_m33_nortos_iar_arm/dc_echoback_solution_am13e232x_lp_m33_nortos_iar_arm.ewp -build Release -varfile tools/iar/TI_AM13E2X_SDK_IAR_VARS_$(OS_NAME).custom_argvars

dc_echoback_solution_am13e232x_lp_m33_nortos_iar_arm-clean: ## clean
	@$(IAR_CLI) $(IAR_WORKSPACE)/dc_echoback_solution_am13e232x_lp_m33_nortos_iar_arm/dc_echoback_solution_am13e232x_lp_m33_nortos_iar_arm.ewp -clean Debug -varfile tools/iar/TI_AM13E2X_SDK_IAR_VARS_$(OS_NAME).custom_argvars
	@$(IAR_CLI) $(IAR_WORKSPACE)/dc_echoback_solution_am13e232x_lp_m33_nortos_iar_arm/dc_echoback_solution_am13e232x_lp_m33_nortos_iar_arm.ewp -clean Release -varfile tools/iar/TI_AM13E2X_SDK_IAR_VARS_$(OS_NAME).custom_argvars