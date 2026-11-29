
export: freertos_mpu_demo_am13e230x_som_m33_freertos_mpu_ti_arm_clang-export
build: freertos_mpu_demo_am13e230x_som_m33_freertos_mpu_ti_arm_clang-build
clean: freertos_mpu_demo_am13e230x_som_m33_freertos_mpu_ti_arm_clang-clean

freertos_mpu_demo_am13e230x_som_m33_freertos_mpu_ti_arm_clang-export: ## export
	@echo exporting freertos_mpu_demo_am13e230x_som_m33_freertos_mpu_ti_arm_clang
	@$(MKDIR) $(CCS_WORKSPACE)
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) -application projectCreate -ccs.projectSpec examples/kernel/freertos/mpu_demo/am13e230x_som/m33_freertos_mpu/ti_arm_clang/example.projectspec -ccs.overwrite full

freertos_mpu_demo_am13e230x_som_m33_freertos_mpu_ti_arm_clang-build: freertos_mpu_demo_am13e230x_som_m33_freertos_mpu_ti_arm_clang-clean
freertos_mpu_demo_am13e230x_som_m33_freertos_mpu_ti_arm_clang-build: ## build
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects freertos_mpu_demo_am13e230x_som_m33_freertos_mpu_ti_arm_clang -ccs.configuration Release
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects freertos_mpu_demo_am13e230x_som_m33_freertos_mpu_ti_arm_clang -ccs.configuration Debug

freertos_mpu_demo_am13e230x_som_m33_freertos_mpu_ti_arm_clang-clean: ## clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
	    -application projectBuild -ccs.projects freertos_mpu_demo_am13e230x_som_m33_freertos_mpu_ti_arm_clang -ccs.configuration Release -ccs.clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects freertos_mpu_demo_am13e230x_som_m33_freertos_mpu_ti_arm_clang -ccs.configuration Debug -ccs.clean
