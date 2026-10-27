
export: mcpwm_performance_cpu_latency_am13e230x_som_m33_nortos_ti_arm_clang-export
build: mcpwm_performance_cpu_latency_am13e230x_som_m33_nortos_ti_arm_clang-build
clean: mcpwm_performance_cpu_latency_am13e230x_som_m33_nortos_ti_arm_clang-clean

mcpwm_performance_cpu_latency_am13e230x_som_m33_nortos_ti_arm_clang-export: ## export
	@echo exporting mcpwm_performance_cpu_latency_am13e230x_som_m33_nortos_ti_arm_clang
	@$(MKDIR) $(CCS_WORKSPACE)
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) -application projectCreate -ccs.projectSpec examples/driverlib/mcpwm/mcpwm_performance_cpu_latency/am13e230x_som/m33_nortos/ti_arm_clang/example.projectspec -ccs.overwrite full

mcpwm_performance_cpu_latency_am13e230x_som_m33_nortos_ti_arm_clang-build: mcpwm_performance_cpu_latency_am13e230x_som_m33_nortos_ti_arm_clang-clean
mcpwm_performance_cpu_latency_am13e230x_som_m33_nortos_ti_arm_clang-build: ## build
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects mcpwm_performance_cpu_latency_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects mcpwm_performance_cpu_latency_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug

mcpwm_performance_cpu_latency_am13e230x_som_m33_nortos_ti_arm_clang-clean: ## clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
	    -application projectBuild -ccs.projects mcpwm_performance_cpu_latency_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release -ccs.clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects mcpwm_performance_cpu_latency_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug -ccs.clean
