
export: freertos_task_switch_am13e230x_lp_m33_freertos_iar_arm-export
build: freertos_task_switch_am13e230x_lp_m33_freertos_iar_arm-build
clean: freertos_task_switch_am13e230x_lp_m33_freertos_iar_arm-clean

freertos_task_switch_am13e230x_lp_m33_freertos_iar_arm-export: ## export
	@echo exporting freertos_task_switch_am13e230x_lp_m33_freertos_iar_arm
	@$(MKDIR) $(IAR_WORKSPACE)/freertos_task_switch_am13e230x_lp_m33_freertos_iar_arm
	@$(COPY) examples/kernel/freertos/task_switch/am13e230x_lp/m33_freertos/iar_arm/freertos_task_switch_am13e230x_lp_m33_freertos_iar_arm.ewd $(IAR_WORKSPACE)/freertos_task_switch_am13e230x_lp_m33_freertos_iar_arm
	@$(COPY) examples/kernel/freertos/task_switch/am13e230x_lp/m33_freertos/iar_arm/freertos_task_switch_am13e230x_lp_m33_freertos_iar_arm.ewp $(IAR_WORKSPACE)/freertos_task_switch_am13e230x_lp_m33_freertos_iar_arm
	@$(COPY) examples/kernel/freertos/task_switch/am13e230x_lp/m33_freertos/iar_arm/freertos_task_switch_am13e230x_lp_m33_freertos_iar_arm.ipcf $(IAR_WORKSPACE)/freertos_task_switch_am13e230x_lp_m33_freertos_iar_arm
	@$(COPY) examples/kernel/freertos/task_switch/am13e230x_lp/m33_freertos/iar_arm/SysConfig_Generated_Files.ipcf $(IAR_WORKSPACE)/freertos_task_switch_am13e230x_lp_m33_freertos_iar_arm

freertos_task_switch_am13e230x_lp_m33_freertos_iar_arm-build: ## build
	@$(IAR_CLI) $(IAR_WORKSPACE)/freertos_task_switch_am13e230x_lp_m33_freertos_iar_arm/freertos_task_switch_am13e230x_lp_m33_freertos_iar_arm.ewp -build Debug -varfile tools/iar/TI_AM13E230X_SDK_IAR_VARS_$(OS_NAME).custom_argvars
	@$(IAR_CLI) $(IAR_WORKSPACE)/freertos_task_switch_am13e230x_lp_m33_freertos_iar_arm/freertos_task_switch_am13e230x_lp_m33_freertos_iar_arm.ewp -build Release -varfile tools/iar/TI_AM13E230X_SDK_IAR_VARS_$(OS_NAME).custom_argvars

freertos_task_switch_am13e230x_lp_m33_freertos_iar_arm-clean: ## clean
	@$(IAR_CLI) $(IAR_WORKSPACE)/freertos_task_switch_am13e230x_lp_m33_freertos_iar_arm/freertos_task_switch_am13e230x_lp_m33_freertos_iar_arm.ewp -clean Debug -varfile tools/iar/TI_AM13E230X_SDK_IAR_VARS_$(OS_NAME).custom_argvars
	@$(IAR_CLI) $(IAR_WORKSPACE)/freertos_task_switch_am13e230x_lp_m33_freertos_iar_arm/freertos_task_switch_am13e230x_lp_m33_freertos_iar_arm.ewp -clean Release -varfile tools/iar/TI_AM13E230X_SDK_IAR_VARS_$(OS_NAME).custom_argvars