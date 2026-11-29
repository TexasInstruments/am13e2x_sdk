
export TI_SDK_PATH=$(CURDIR)
include make/host_os.mk
include imports_am13e232x.mk
include make/utils_commands.mk

IAR_WORKSPACE=$(TI_SDK_PATH)/build/am13e232x/iar_projects

all: export build

include examples/benchmarks/aci/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/benchmarks/coremark/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/cmsis/cmsis_dsp_fft/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/cmsis/cmsis_dsp_svm/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/compatibility/stm32g4_hal/DMA_FLASHToRAM/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/compatibility/stm32g4_hal/GPIO_IOToggle/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/compatibility/stm32g4_hal/SPI/SPI_Poll_Master/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/compatibility/stm32g4_hal/SPI/SPI_Poll_Slave/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/compatibility/stm32g4_hal/UART/UART_Printf/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/dcl/DF22/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/dcl/PI/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/dcl/PID/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/driverlib/adc/adc_dma_transfer/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/driverlib/adc/adc_external_reference/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/driverlib/adc/adc_interrupt/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/driverlib/adc/adc_mcpwm_trigger/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/driverlib/adc/adc_performance_cpu_latency/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/driverlib/adc/adc_ppb_limit/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/driverlib/adc/adc_results_fifo/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/driverlib/adc/adc_software_triggered_conversion/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/driverlib/adc/adc_timg_trigger/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/driverlib/aes/crypto_aes_ccm/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/driverlib/aes/crypto_aes_cmac/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/driverlib/aes/crypto_aes_enc_dec_dma/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/driverlib/aes/crypto_aes_enc_dec_polling/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/driverlib/aes/crypto_aes_gcm/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/driverlib/cmpsslite/cmpsslite_dac_output/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/driverlib/cmpsslite/cmpsslite_mcpwm_asynchronous_trip/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/driverlib/crcp/crcp_checksum/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/driverlib/dma/dma_block_transfer/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/driverlib/dma/dma_fill_table/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/driverlib/dma/dma_table_transfer/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/driverlib/ecap/ecap_apwm_generation/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/driverlib/ecap/ecap_capture_pwm/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/driverlib/epwm/epwm_basic_pwm_generation/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/driverlib/epwm/epwm_hrduty/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/driverlib/eqep/eqep_frequency_measurement/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/driverlib/eqep/eqep_position_speed/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/driverlib/flash/flash_eeprom_emulation/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/driverlib/flash/flash_programming/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/driverlib/gpio/gpio_toggle_output/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/driverlib/gsc/gsc_privilege_nonprivilege/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/driverlib/i2c/i2c_external_loopback_interrupt/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/driverlib/i2c/i2c_external_loopback_polling/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/driverlib/keystorectl/keystore_cmac/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/driverlib/mcan/mcan_fifo_loopback/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/driverlib/mcan/mcan_loopback/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/driverlib/mcan/mcan_message_rx/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/driverlib/mcan/mcan_message_tx/mcan_message_tx/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/driverlib/mcpwm/mcpwm_adcsoc_trigger_gen/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/driverlib/mcpwm/mcpwm_basic_pwm_generation/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/driverlib/mcpwm/mcpwm_dma_transfer/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/driverlib/mcpwm/mcpwm_global_load_use_case/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/driverlib/mcpwm/mcpwm_performance_cpu_latency/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/driverlib/mcpwm/mcpwm_tripzone/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/driverlib/pga/pga_noninverting_mode/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/driverlib/sdfm/sdfm_filter_sync_cpuread/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/driverlib/spi/spi_external_loopback_polling/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/driverlib/sysctl/sysctl_extclkout/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/driverlib/sysctl/sysctl_frequency_clock_counter/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/driverlib/systick/systick_periodic_timer/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/driverlib/timer/timer_capture_edge_capture/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/driverlib/timer/timer_capture_period/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/driverlib/timer/timer_capture_period_and_duty/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/driverlib/timer/timer_capture_pulse_width/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/driverlib/timer/timer_capture_two_channel_edge/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/driverlib/timer/timer_compare_edge_count/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/driverlib/timer/timer_oneshot_interrupt/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/driverlib/timer/timer_periodic_interrupt/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/driverlib/timer/timer_pwm_1ch_centre_aligned/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/driverlib/timer/timer_pwm_2ch_edge_aligned/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/driverlib/uart/uart_external_loopback_interrupt/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/driverlib/uart/uart_external_loopback_polling/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/driverlib/uart/uart_internal_loopback/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/driverlib/wwdt/wwdt_interval_timer_mode/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/driverlib/wwdt/wwdt_window_mode/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/empty/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/hal/i2c/i2c_loopback_interrupt/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/hal/i2c/i2c_loopback_polling/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/hal/lin/hal_lin_loopback_interrupt/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/hal/lin/hal_lin_loopback_polling/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/hal/mcan/hal_mcan_loopback_interrupt/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/hal/mcan/hal_mcan_loopback_polling/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/hal/spi/hal_spi_dma_loopback/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/hal/spi/hal_spi_loopback/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/hal/uart/hal_uart_dma_loopback/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/hal/uart/hal_uart_log/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/hal/uart/hal_uart_loopback/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/kernel/freertos/mpu_demo/am13e232x_lp/m33_freertos_mpu/iar_arm/makefile_iar_project.mk
include examples/kernel/freertos/task_switch/am13e232x_lp/m33_freertos/iar_arm/makefile_iar_project.mk
include examples/mathlib/fastrts/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/security/mcuboot_boot_manager/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/security/mcuboot_fw_update/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include examples/security/security_empty/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include solutions/motor_control/ufoc_lp_bxl/3sh_sen_less_foc_drv8323rh/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
# include solutions/networking/ethercat/examples/cia402_solution/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
# include solutions/networking/ethercat/examples/cia402_solution_freertos/am13e232x_lp/m33_freertos/iar_arm/makefile_iar_project.mk
# include solutions/networking/ethercat/examples/dc_echoback_solution/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
# include solutions/networking/ethercat/examples/echoback_solution/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk
include solutions/networking/ethercat/examples/pdi_test/am13e232x_lp/m33_nortos/iar_arm/makefile_iar_project.mk

export: ## am13e232x: export all IAR projects

build: ## am13e232x: build all exported projects

clean: ## am13e232x: clean all built projects

scrub: ## am13e232x: remove all exported project files and directories
	$(RMDIR) $(IAR_WORKSPACE)

help: ## Show help message
	@grep -hE "^\S+:.*##" $(MAKEFILE_LIST) | sed -e 's/:[[:blank:]]*\(##\)[[:blank:]]*/\1/' | column -s '##' -t
