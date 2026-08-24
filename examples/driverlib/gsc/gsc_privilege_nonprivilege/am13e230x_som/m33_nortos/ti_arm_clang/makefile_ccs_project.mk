
export: gsc_privilege_nonprivilege_am13e230x_som_m33_nortos_ti_arm_clang-export
build: gsc_privilege_nonprivilege_am13e230x_som_m33_nortos_ti_arm_clang-build
clean: gsc_privilege_nonprivilege_am13e230x_som_m33_nortos_ti_arm_clang-clean

gsc_privilege_nonprivilege_am13e230x_som_m33_nortos_ti_arm_clang-export: ## export
	@echo exporting gsc_privilege_nonprivilege_am13e230x_som_m33_nortos_ti_arm_clang
	@$(MKDIR) $(CCS_WORKSPACE)
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) -application projectCreate -ccs.projectSpec examples/driverlib/gsc/gsc_privilege_nonprivilege/am13e230x_som/m33_nortos/ti_arm_clang/example.projectspec -ccs.overwrite full

gsc_privilege_nonprivilege_am13e230x_som_m33_nortos_ti_arm_clang-build: gsc_privilege_nonprivilege_am13e230x_som_m33_nortos_ti_arm_clang-clean
gsc_privilege_nonprivilege_am13e230x_som_m33_nortos_ti_arm_clang-build: ## build
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects gsc_privilege_nonprivilege_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects gsc_privilege_nonprivilege_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug

gsc_privilege_nonprivilege_am13e230x_som_m33_nortos_ti_arm_clang-clean: ## clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
	    -application projectBuild -ccs.projects gsc_privilege_nonprivilege_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release -ccs.clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects gsc_privilege_nonprivilege_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug -ccs.clean
