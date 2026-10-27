
export: DF22_am13e230x_som_m33_nortos_ti_arm_clang-export
build: DF22_am13e230x_som_m33_nortos_ti_arm_clang-build
clean: DF22_am13e230x_som_m33_nortos_ti_arm_clang-clean

DF22_am13e230x_som_m33_nortos_ti_arm_clang-export: ## export
	@echo exporting DF22_am13e230x_som_m33_nortos_ti_arm_clang
	@$(MKDIR) $(CCS_WORKSPACE)
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) -application projectCreate -ccs.projectSpec examples/dcl/DF22/am13e230x_som/m33_nortos/ti_arm_clang/example.projectspec -ccs.overwrite full

DF22_am13e230x_som_m33_nortos_ti_arm_clang-build: DF22_am13e230x_som_m33_nortos_ti_arm_clang-clean
DF22_am13e230x_som_m33_nortos_ti_arm_clang-build: ## build
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects DF22_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects DF22_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug

DF22_am13e230x_som_m33_nortos_ti_arm_clang-clean: ## clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
	    -application projectBuild -ccs.projects DF22_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release -ccs.clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects DF22_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug -ccs.clean
