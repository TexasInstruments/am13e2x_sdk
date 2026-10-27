
export: crypto_aes_enc_dec_polling_am13e230x_som_m33_nortos_ti_arm_clang-export
build: crypto_aes_enc_dec_polling_am13e230x_som_m33_nortos_ti_arm_clang-build
clean: crypto_aes_enc_dec_polling_am13e230x_som_m33_nortos_ti_arm_clang-clean

crypto_aes_enc_dec_polling_am13e230x_som_m33_nortos_ti_arm_clang-export: ## export
	@echo exporting crypto_aes_enc_dec_polling_am13e230x_som_m33_nortos_ti_arm_clang
	@$(MKDIR) $(CCS_WORKSPACE)
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) -application projectCreate -ccs.projectSpec examples/driverlib/aes/crypto_aes_enc_dec_polling/am13e230x_som/m33_nortos/ti_arm_clang/example.projectspec -ccs.overwrite full

crypto_aes_enc_dec_polling_am13e230x_som_m33_nortos_ti_arm_clang-build: crypto_aes_enc_dec_polling_am13e230x_som_m33_nortos_ti_arm_clang-clean
crypto_aes_enc_dec_polling_am13e230x_som_m33_nortos_ti_arm_clang-build: ## build
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects crypto_aes_enc_dec_polling_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects crypto_aes_enc_dec_polling_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug

crypto_aes_enc_dec_polling_am13e230x_som_m33_nortos_ti_arm_clang-clean: ## clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
	    -application projectBuild -ccs.projects crypto_aes_enc_dec_polling_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Release -ccs.clean
	@$(CCS_CLI) -workspace $(CCS_WORKSPACE) \
		-application projectBuild -ccs.projects crypto_aes_enc_dec_polling_am13e230x_som_m33_nortos_ti_arm_clang -ccs.configuration Debug -ccs.clean
