
export: 1sh_sl_foc_drv8329a_am13e230x_lp_m33_nortos_iar_arm-export
build: 1sh_sl_foc_drv8329a_am13e230x_lp_m33_nortos_iar_arm-build
clean: 1sh_sl_foc_drv8329a_am13e230x_lp_m33_nortos_iar_arm-clean

1sh_sl_foc_drv8329a_am13e230x_lp_m33_nortos_iar_arm-export: ## export
	@echo exporting 1sh_sl_foc_drv8329a_am13e230x_lp_m33_nortos_iar_arm
	@$(MKDIR) $(IAR_WORKSPACE)/1sh_sl_foc_drv8329a_am13e230x_lp_m33_nortos_iar_arm
	@$(COPY) solutions/motor_control/ufoc_lp_bxl/1sh_sl_foc_drv8329a/am13e230x_lp/m33_nortos/iar_arm/1sh_sl_foc_drv8329a_am13e230x_lp_m33_nortos_iar_arm.ewd $(IAR_WORKSPACE)/1sh_sl_foc_drv8329a_am13e230x_lp_m33_nortos_iar_arm
	@$(COPY) solutions/motor_control/ufoc_lp_bxl/1sh_sl_foc_drv8329a/am13e230x_lp/m33_nortos/iar_arm/1sh_sl_foc_drv8329a_am13e230x_lp_m33_nortos_iar_arm.ewp $(IAR_WORKSPACE)/1sh_sl_foc_drv8329a_am13e230x_lp_m33_nortos_iar_arm
	@$(COPY) solutions/motor_control/ufoc_lp_bxl/1sh_sl_foc_drv8329a/am13e230x_lp/m33_nortos/iar_arm/1sh_sl_foc_drv8329a_am13e230x_lp_m33_nortos_iar_arm.ipcf $(IAR_WORKSPACE)/1sh_sl_foc_drv8329a_am13e230x_lp_m33_nortos_iar_arm
	@$(COPY) solutions/motor_control/ufoc_lp_bxl/1sh_sl_foc_drv8329a/am13e230x_lp/m33_nortos/iar_arm/SysConfig_Generated_Files.ipcf $(IAR_WORKSPACE)/1sh_sl_foc_drv8329a_am13e230x_lp_m33_nortos_iar_arm

1sh_sl_foc_drv8329a_am13e230x_lp_m33_nortos_iar_arm-build: ## build
	@$(IAR_CLI) $(IAR_WORKSPACE)/1sh_sl_foc_drv8329a_am13e230x_lp_m33_nortos_iar_arm/1sh_sl_foc_drv8329a_am13e230x_lp_m33_nortos_iar_arm.ewp -build Debug -varfile tools/iar/TI_AM13E2X_SDK_IAR_VARS_$(OS_NAME).custom_argvars
	@$(IAR_CLI) $(IAR_WORKSPACE)/1sh_sl_foc_drv8329a_am13e230x_lp_m33_nortos_iar_arm/1sh_sl_foc_drv8329a_am13e230x_lp_m33_nortos_iar_arm.ewp -build Release -varfile tools/iar/TI_AM13E2X_SDK_IAR_VARS_$(OS_NAME).custom_argvars

1sh_sl_foc_drv8329a_am13e230x_lp_m33_nortos_iar_arm-clean: ## clean
	@$(IAR_CLI) $(IAR_WORKSPACE)/1sh_sl_foc_drv8329a_am13e230x_lp_m33_nortos_iar_arm/1sh_sl_foc_drv8329a_am13e230x_lp_m33_nortos_iar_arm.ewp -clean Debug -varfile tools/iar/TI_AM13E2X_SDK_IAR_VARS_$(OS_NAME).custom_argvars
	@$(IAR_CLI) $(IAR_WORKSPACE)/1sh_sl_foc_drv8329a_am13e230x_lp_m33_nortos_iar_arm/1sh_sl_foc_drv8329a_am13e230x_lp_m33_nortos_iar_arm.ewp -clean Release -varfile tools/iar/TI_AM13E2X_SDK_IAR_VARS_$(OS_NAME).custom_argvars