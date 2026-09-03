
export: hal_uart_modbus_rtu_am13e230x_som_m33_nortos_iar_arm-export
build: hal_uart_modbus_rtu_am13e230x_som_m33_nortos_iar_arm-build
clean: hal_uart_modbus_rtu_am13e230x_som_m33_nortos_iar_arm-clean

hal_uart_modbus_rtu_am13e230x_som_m33_nortos_iar_arm-export: ## export
	@echo exporting hal_uart_modbus_rtu_am13e230x_som_m33_nortos_iar_arm
	@$(MKDIR) $(IAR_WORKSPACE)/hal_uart_modbus_rtu_am13e230x_som_m33_nortos_iar_arm
	@$(COPY) examples/hal/uart/hal_uart_modbus_rtu/am13e230x_som/m33_nortos/iar_arm/hal_uart_modbus_rtu_am13e230x_som_m33_nortos_iar_arm.ewd $(IAR_WORKSPACE)/hal_uart_modbus_rtu_am13e230x_som_m33_nortos_iar_arm
	@$(COPY) examples/hal/uart/hal_uart_modbus_rtu/am13e230x_som/m33_nortos/iar_arm/hal_uart_modbus_rtu_am13e230x_som_m33_nortos_iar_arm.ewp $(IAR_WORKSPACE)/hal_uart_modbus_rtu_am13e230x_som_m33_nortos_iar_arm
	@$(COPY) examples/hal/uart/hal_uart_modbus_rtu/am13e230x_som/m33_nortos/iar_arm/hal_uart_modbus_rtu_am13e230x_som_m33_nortos_iar_arm.ipcf $(IAR_WORKSPACE)/hal_uart_modbus_rtu_am13e230x_som_m33_nortos_iar_arm
	@$(COPY) examples/hal/uart/hal_uart_modbus_rtu/am13e230x_som/m33_nortos/iar_arm/SysConfig_Generated_Files.ipcf $(IAR_WORKSPACE)/hal_uart_modbus_rtu_am13e230x_som_m33_nortos_iar_arm

hal_uart_modbus_rtu_am13e230x_som_m33_nortos_iar_arm-build: ## build
	@$(IAR_CLI) $(IAR_WORKSPACE)/hal_uart_modbus_rtu_am13e230x_som_m33_nortos_iar_arm/hal_uart_modbus_rtu_am13e230x_som_m33_nortos_iar_arm.ewp -build Debug -varfile tools/iar/TI_AM13E230X_SDK_IAR_VARS_$(OS_NAME).custom_argvars
	@$(IAR_CLI) $(IAR_WORKSPACE)/hal_uart_modbus_rtu_am13e230x_som_m33_nortos_iar_arm/hal_uart_modbus_rtu_am13e230x_som_m33_nortos_iar_arm.ewp -build Release -varfile tools/iar/TI_AM13E230X_SDK_IAR_VARS_$(OS_NAME).custom_argvars

hal_uart_modbus_rtu_am13e230x_som_m33_nortos_iar_arm-clean: ## clean
	@$(IAR_CLI) $(IAR_WORKSPACE)/hal_uart_modbus_rtu_am13e230x_som_m33_nortos_iar_arm/hal_uart_modbus_rtu_am13e230x_som_m33_nortos_iar_arm.ewp -clean Debug -varfile tools/iar/TI_AM13E230X_SDK_IAR_VARS_$(OS_NAME).custom_argvars
	@$(IAR_CLI) $(IAR_WORKSPACE)/hal_uart_modbus_rtu_am13e230x_som_m33_nortos_iar_arm/hal_uart_modbus_rtu_am13e230x_som_m33_nortos_iar_arm.ewp -clean Release -varfile tools/iar/TI_AM13E230X_SDK_IAR_VARS_$(OS_NAME).custom_argvars