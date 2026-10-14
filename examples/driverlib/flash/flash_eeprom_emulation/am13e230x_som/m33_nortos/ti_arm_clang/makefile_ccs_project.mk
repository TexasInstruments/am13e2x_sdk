
export: flash_eeprom_emulation_am13e230x_som_m33_nortos_ti_arm_clang-export
build: flash_eeprom_emulation_am13e230x_som_m33_nortos_ti_arm_clang-build
clean: flash_eeprom_emulation_am13e230x_som_m33_nortos_ti_arm_clang-clean

flash_eeprom_emulation_am13e230x_som_m33_nortos_ti_arm_clang-export: ## export
	@echo exporting flash_eeprom_emulation_am13e230x_som_m33_nortos_ti_arm_clang
	@$(MKDIR) $(CCS_WORKSPACE)
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) -application projectCreate -ccs.projectSpec examples/driverlib/flash/flash_eeprom_emulation/am13e230x_som/m33_nortos/ti_arm_clang/example.projectspec -ccs.overwrite full

flash_eeprom_emulation_am13e230x_som_m33_nortos_ti_arm_clang-build: flash_eeprom_emulation_am13e230x_som_m33_nortos_ti_arm_clang-clean
flash_eeprom_emulation_am13e230x_som_m33_nortos_ti_arm_clang-build: ## build
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects flash_eeprom_emulation_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects flash_eeprom_emulation_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug

flash_eeprom_emulation_am13e230x_som_m33_nortos_ti_arm_clang-clean: ## clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
	    -application projectBuild -ccs.projects flash_eeprom_emulation_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release -ccs.clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects flash_eeprom_emulation_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug -ccs.clean
