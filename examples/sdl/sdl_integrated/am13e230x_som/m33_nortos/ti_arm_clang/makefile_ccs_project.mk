
export: sdl_integrated_am13e230x_som_m33_nortos_ti_arm_clang-export
build: sdl_integrated_am13e230x_som_m33_nortos_ti_arm_clang-build
clean: sdl_integrated_am13e230x_som_m33_nortos_ti_arm_clang-clean

sdl_integrated_am13e230x_som_m33_nortos_ti_arm_clang-export: ## export
	@echo exporting sdl_integrated_am13e230x_som_m33_nortos_ti_arm_clang
	@$(MKDIR) $(CCS_WORKSPACE)
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) -application projectCreate -ccs.projectSpec examples/sdl/sdl_integrated/am13e230x_som/m33_nortos/ti_arm_clang/example.projectspec -ccs.overwrite full

sdl_integrated_am13e230x_som_m33_nortos_ti_arm_clang-build: sdl_integrated_am13e230x_som_m33_nortos_ti_arm_clang-clean
sdl_integrated_am13e230x_som_m33_nortos_ti_arm_clang-build: ## build
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects sdl_integrated_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects sdl_integrated_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug

sdl_integrated_am13e230x_som_m33_nortos_ti_arm_clang-clean: ## clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
	    -application projectBuild -ccs.projects sdl_integrated_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release -ccs.clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects sdl_integrated_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug -ccs.clean
