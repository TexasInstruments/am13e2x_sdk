
export: pga_noninverting_mode_am13e230x_som_m33_nortos_ti_arm_clang-export
build: pga_noninverting_mode_am13e230x_som_m33_nortos_ti_arm_clang-build
clean: pga_noninverting_mode_am13e230x_som_m33_nortos_ti_arm_clang-clean

pga_noninverting_mode_am13e230x_som_m33_nortos_ti_arm_clang-export: ## export
	@echo exporting pga_noninverting_mode_am13e230x_som_m33_nortos_ti_arm_clang
	@$(MKDIR) $(CCS_WORKSPACE)
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) -application projectCreate -ccs.projectSpec examples/driverlib/pga/pga_noninverting_mode/am13e230x_som/m33_nortos/ti_arm_clang/example.projectspec -ccs.overwrite full

pga_noninverting_mode_am13e230x_som_m33_nortos_ti_arm_clang-build: pga_noninverting_mode_am13e230x_som_m33_nortos_ti_arm_clang-clean
pga_noninverting_mode_am13e230x_som_m33_nortos_ti_arm_clang-build: ## build
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects pga_noninverting_mode_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects pga_noninverting_mode_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug

pga_noninverting_mode_am13e230x_som_m33_nortos_ti_arm_clang-clean: ## clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
	    -application projectBuild -ccs.projects pga_noninverting_mode_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release -ccs.clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects pga_noninverting_mode_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug -ccs.clean
