
export: eqep_position_speed_am13e230x_som_m33_nortos_iar_arm-export
build: eqep_position_speed_am13e230x_som_m33_nortos_iar_arm-build
clean: eqep_position_speed_am13e230x_som_m33_nortos_iar_arm-clean

eqep_position_speed_am13e230x_som_m33_nortos_iar_arm-export: ## export
	@echo exporting eqep_position_speed_am13e230x_som_m33_nortos_iar_arm
	@$(MKDIR) $(IAR_WORKSPACE)/eqep_position_speed_am13e230x_som_m33_nortos_iar_arm
	@$(COPY) examples/driverlib/eqep/eqep_position_speed/am13e230x_som/m33_nortos/iar_arm/eqep_position_speed_am13e230x_som_m33_nortos_iar_arm.ewd $(IAR_WORKSPACE)/eqep_position_speed_am13e230x_som_m33_nortos_iar_arm
	@$(COPY) examples/driverlib/eqep/eqep_position_speed/am13e230x_som/m33_nortos/iar_arm/eqep_position_speed_am13e230x_som_m33_nortos_iar_arm.ewp $(IAR_WORKSPACE)/eqep_position_speed_am13e230x_som_m33_nortos_iar_arm
	@$(COPY) examples/driverlib/eqep/eqep_position_speed/am13e230x_som/m33_nortos/iar_arm/eqep_position_speed_am13e230x_som_m33_nortos_iar_arm.ipcf $(IAR_WORKSPACE)/eqep_position_speed_am13e230x_som_m33_nortos_iar_arm
	@$(COPY) examples/driverlib/eqep/eqep_position_speed/am13e230x_som/m33_nortos/iar_arm/SysConfig_Generated_Files.ipcf $(IAR_WORKSPACE)/eqep_position_speed_am13e230x_som_m33_nortos_iar_arm

eqep_position_speed_am13e230x_som_m33_nortos_iar_arm-build: ## build
	@$(IAR_CLI) $(IAR_WORKSPACE)/eqep_position_speed_am13e230x_som_m33_nortos_iar_arm/eqep_position_speed_am13e230x_som_m33_nortos_iar_arm.ewp -build Debug -varfile tools/iar/TI_AM13E230X_SDK_IAR_VARS_$(OS_NAME).custom_argvars
	@$(IAR_CLI) $(IAR_WORKSPACE)/eqep_position_speed_am13e230x_som_m33_nortos_iar_arm/eqep_position_speed_am13e230x_som_m33_nortos_iar_arm.ewp -build Release -varfile tools/iar/TI_AM13E230X_SDK_IAR_VARS_$(OS_NAME).custom_argvars

eqep_position_speed_am13e230x_som_m33_nortos_iar_arm-clean: ## clean
	@$(IAR_CLI) $(IAR_WORKSPACE)/eqep_position_speed_am13e230x_som_m33_nortos_iar_arm/eqep_position_speed_am13e230x_som_m33_nortos_iar_arm.ewp -clean Debug -varfile tools/iar/TI_AM13E230X_SDK_IAR_VARS_$(OS_NAME).custom_argvars
	@$(IAR_CLI) $(IAR_WORKSPACE)/eqep_position_speed_am13e230x_som_m33_nortos_iar_arm/eqep_position_speed_am13e230x_som_m33_nortos_iar_arm.ewp -clean Release -varfile tools/iar/TI_AM13E230X_SDK_IAR_VARS_$(OS_NAME).custom_argvars