
export: timer_capture_period_am13e230x_som_m33_nortos_iar_arm-export
build: timer_capture_period_am13e230x_som_m33_nortos_iar_arm-build
clean: timer_capture_period_am13e230x_som_m33_nortos_iar_arm-clean

timer_capture_period_am13e230x_som_m33_nortos_iar_arm-export: ## export
	@echo exporting timer_capture_period_am13e230x_som_m33_nortos_iar_arm
	@$(MKDIR) $(IAR_WORKSPACE)/timer_capture_period_am13e230x_som_m33_nortos_iar_arm
	@$(COPY) examples/driverlib/timer/timer_capture_period/am13e230x_som/m33_nortos/iar_arm/timer_capture_period_am13e230x_som_m33_nortos_iar_arm.ewd $(IAR_WORKSPACE)/timer_capture_period_am13e230x_som_m33_nortos_iar_arm
	@$(COPY) examples/driverlib/timer/timer_capture_period/am13e230x_som/m33_nortos/iar_arm/timer_capture_period_am13e230x_som_m33_nortos_iar_arm.ewp $(IAR_WORKSPACE)/timer_capture_period_am13e230x_som_m33_nortos_iar_arm
	@$(COPY) examples/driverlib/timer/timer_capture_period/am13e230x_som/m33_nortos/iar_arm/timer_capture_period_am13e230x_som_m33_nortos_iar_arm.ipcf $(IAR_WORKSPACE)/timer_capture_period_am13e230x_som_m33_nortos_iar_arm
	@$(COPY) examples/driverlib/timer/timer_capture_period/am13e230x_som/m33_nortos/iar_arm/SysConfig_Generated_Files.ipcf $(IAR_WORKSPACE)/timer_capture_period_am13e230x_som_m33_nortos_iar_arm

timer_capture_period_am13e230x_som_m33_nortos_iar_arm-build: ## build
	@$(IAR_CLI) $(IAR_WORKSPACE)/timer_capture_period_am13e230x_som_m33_nortos_iar_arm/timer_capture_period_am13e230x_som_m33_nortos_iar_arm.ewp -build Debug -varfile tools/iar/TI_AM13E2X_SDK_IAR_VARS_$(OS_NAME).custom_argvars
	@$(IAR_CLI) $(IAR_WORKSPACE)/timer_capture_period_am13e230x_som_m33_nortos_iar_arm/timer_capture_period_am13e230x_som_m33_nortos_iar_arm.ewp -build Release -varfile tools/iar/TI_AM13E2X_SDK_IAR_VARS_$(OS_NAME).custom_argvars

timer_capture_period_am13e230x_som_m33_nortos_iar_arm-clean: ## clean
	@$(IAR_CLI) $(IAR_WORKSPACE)/timer_capture_period_am13e230x_som_m33_nortos_iar_arm/timer_capture_period_am13e230x_som_m33_nortos_iar_arm.ewp -clean Debug -varfile tools/iar/TI_AM13E2X_SDK_IAR_VARS_$(OS_NAME).custom_argvars
	@$(IAR_CLI) $(IAR_WORKSPACE)/timer_capture_period_am13e230x_som_m33_nortos_iar_arm/timer_capture_period_am13e230x_som_m33_nortos_iar_arm.ewp -clean Release -varfile tools/iar/TI_AM13E2X_SDK_IAR_VARS_$(OS_NAME).custom_argvars