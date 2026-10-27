
export: gpio_output_toggle_am13e230x_som_m33_nortos_iar_arm-export
build: gpio_output_toggle_am13e230x_som_m33_nortos_iar_arm-build
clean: gpio_output_toggle_am13e230x_som_m33_nortos_iar_arm-clean

gpio_output_toggle_am13e230x_som_m33_nortos_iar_arm-export: ## export
	@echo exporting gpio_output_toggle_am13e230x_som_m33_nortos_iar_arm
	@$(MKDIR) $(IAR_WORKSPACE)/gpio_output_toggle_am13e230x_som_m33_nortos_iar_arm
	@$(COPY) examples/driverlib/gpio/gpio_toggle_output/am13e230x_som/m33_nortos/iar_arm/gpio_output_toggle_am13e230x_som_m33_nortos_iar_arm.ewd $(IAR_WORKSPACE)/gpio_output_toggle_am13e230x_som_m33_nortos_iar_arm
	@$(COPY) examples/driverlib/gpio/gpio_toggle_output/am13e230x_som/m33_nortos/iar_arm/gpio_output_toggle_am13e230x_som_m33_nortos_iar_arm.ewp $(IAR_WORKSPACE)/gpio_output_toggle_am13e230x_som_m33_nortos_iar_arm
	@$(COPY) examples/driverlib/gpio/gpio_toggle_output/am13e230x_som/m33_nortos/iar_arm/gpio_output_toggle_am13e230x_som_m33_nortos_iar_arm.ipcf $(IAR_WORKSPACE)/gpio_output_toggle_am13e230x_som_m33_nortos_iar_arm
	@$(COPY) examples/driverlib/gpio/gpio_toggle_output/am13e230x_som/m33_nortos/iar_arm/SysConfig_Generated_Files.ipcf $(IAR_WORKSPACE)/gpio_output_toggle_am13e230x_som_m33_nortos_iar_arm

gpio_output_toggle_am13e230x_som_m33_nortos_iar_arm-build: ## build
	@$(IAR_CLI) $(IAR_WORKSPACE)/gpio_output_toggle_am13e230x_som_m33_nortos_iar_arm/gpio_output_toggle_am13e230x_som_m33_nortos_iar_arm.ewp -build Debug -varfile tools/iar/TI_AM13E230X_SDK_IAR_VARS_$(OS_NAME).custom_argvars
	@$(IAR_CLI) $(IAR_WORKSPACE)/gpio_output_toggle_am13e230x_som_m33_nortos_iar_arm/gpio_output_toggle_am13e230x_som_m33_nortos_iar_arm.ewp -build Release -varfile tools/iar/TI_AM13E230X_SDK_IAR_VARS_$(OS_NAME).custom_argvars

gpio_output_toggle_am13e230x_som_m33_nortos_iar_arm-clean: ## clean
	@$(IAR_CLI) $(IAR_WORKSPACE)/gpio_output_toggle_am13e230x_som_m33_nortos_iar_arm/gpio_output_toggle_am13e230x_som_m33_nortos_iar_arm.ewp -clean Debug -varfile tools/iar/TI_AM13E230X_SDK_IAR_VARS_$(OS_NAME).custom_argvars
	@$(IAR_CLI) $(IAR_WORKSPACE)/gpio_output_toggle_am13e230x_som_m33_nortos_iar_arm/gpio_output_toggle_am13e230x_som_m33_nortos_iar_arm.ewp -clean Release -varfile tools/iar/TI_AM13E230X_SDK_IAR_VARS_$(OS_NAME).custom_argvars