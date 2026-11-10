
export: pdi_test_am13e232x_lp_m33_nortos_ti_arm_clang-export
build: pdi_test_am13e232x_lp_m33_nortos_ti_arm_clang-build
clean: pdi_test_am13e232x_lp_m33_nortos_ti_arm_clang-clean

pdi_test_am13e232x_lp_m33_nortos_ti_arm_clang-export: ## export
	@echo exporting pdi_test_am13e232x_lp_m33_nortos_ti_arm_clang
	@$(MKDIR) $(CCS_WORKSPACE)
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) -application projectCreate -ccs.projectSpec solutions/networking/ethercat/examples/pdi_test/am13e232x_lp/m33_nortos/ti_arm_clang/example.projectspec -ccs.overwrite full

pdi_test_am13e232x_lp_m33_nortos_ti_arm_clang-build: pdi_test_am13e232x_lp_m33_nortos_ti_arm_clang-clean
pdi_test_am13e232x_lp_m33_nortos_ti_arm_clang-build: ## build
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects pdi_test_am13e232x_lp_m33_nortos_ti_arm_clang -ccs.configuration Release
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects pdi_test_am13e232x_lp_m33_nortos_ti_arm_clang -ccs.configuration Debug

pdi_test_am13e232x_lp_m33_nortos_ti_arm_clang-clean: ## clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
	    -application projectBuild -ccs.projects pdi_test_am13e232x_lp_m33_nortos_ti_arm_clang -ccs.configuration Release -ccs.clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects pdi_test_am13e232x_lp_m33_nortos_ti_arm_clang -ccs.configuration Debug -ccs.clean
