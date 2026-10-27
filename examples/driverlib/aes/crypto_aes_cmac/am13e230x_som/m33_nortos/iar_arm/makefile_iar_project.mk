
export: crypto_aes_cmac_am13e230x_som_m33_nortos_iar_arm-export
build: crypto_aes_cmac_am13e230x_som_m33_nortos_iar_arm-build
clean: crypto_aes_cmac_am13e230x_som_m33_nortos_iar_arm-clean

crypto_aes_cmac_am13e230x_som_m33_nortos_iar_arm-export: ## export
	@echo exporting crypto_aes_cmac_am13e230x_som_m33_nortos_iar_arm
	@$(MKDIR) $(IAR_WORKSPACE)/crypto_aes_cmac_am13e230x_som_m33_nortos_iar_arm
	@$(COPY) examples/driverlib/aes/crypto_aes_cmac/am13e230x_som/m33_nortos/iar_arm/crypto_aes_cmac_am13e230x_som_m33_nortos_iar_arm.ewd $(IAR_WORKSPACE)/crypto_aes_cmac_am13e230x_som_m33_nortos_iar_arm
	@$(COPY) examples/driverlib/aes/crypto_aes_cmac/am13e230x_som/m33_nortos/iar_arm/crypto_aes_cmac_am13e230x_som_m33_nortos_iar_arm.ewp $(IAR_WORKSPACE)/crypto_aes_cmac_am13e230x_som_m33_nortos_iar_arm
	@$(COPY) examples/driverlib/aes/crypto_aes_cmac/am13e230x_som/m33_nortos/iar_arm/crypto_aes_cmac_am13e230x_som_m33_nortos_iar_arm.ipcf $(IAR_WORKSPACE)/crypto_aes_cmac_am13e230x_som_m33_nortos_iar_arm
	@$(COPY) examples/driverlib/aes/crypto_aes_cmac/am13e230x_som/m33_nortos/iar_arm/SysConfig_Generated_Files.ipcf $(IAR_WORKSPACE)/crypto_aes_cmac_am13e230x_som_m33_nortos_iar_arm

crypto_aes_cmac_am13e230x_som_m33_nortos_iar_arm-build: ## build
	@$(IAR_CLI) $(IAR_WORKSPACE)/crypto_aes_cmac_am13e230x_som_m33_nortos_iar_arm/crypto_aes_cmac_am13e230x_som_m33_nortos_iar_arm.ewp -build Debug -varfile tools/iar/TI_AM13E230X_SDK_IAR_VARS_$(OS_NAME).custom_argvars
	@$(IAR_CLI) $(IAR_WORKSPACE)/crypto_aes_cmac_am13e230x_som_m33_nortos_iar_arm/crypto_aes_cmac_am13e230x_som_m33_nortos_iar_arm.ewp -build Release -varfile tools/iar/TI_AM13E230X_SDK_IAR_VARS_$(OS_NAME).custom_argvars

crypto_aes_cmac_am13e230x_som_m33_nortos_iar_arm-clean: ## clean
	@$(IAR_CLI) $(IAR_WORKSPACE)/crypto_aes_cmac_am13e230x_som_m33_nortos_iar_arm/crypto_aes_cmac_am13e230x_som_m33_nortos_iar_arm.ewp -clean Debug -varfile tools/iar/TI_AM13E230X_SDK_IAR_VARS_$(OS_NAME).custom_argvars
	@$(IAR_CLI) $(IAR_WORKSPACE)/crypto_aes_cmac_am13e230x_som_m33_nortos_iar_arm/crypto_aes_cmac_am13e230x_som_m33_nortos_iar_arm.ewp -clean Release -varfile tools/iar/TI_AM13E230X_SDK_IAR_VARS_$(OS_NAME).custom_argvars