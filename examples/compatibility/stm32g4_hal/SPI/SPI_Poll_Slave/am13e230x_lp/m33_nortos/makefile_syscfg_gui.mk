
# Get the directory where this makefile is located
MAKEFILE_DIR := $(dir $(lastword $(MAKEFILE_LIST)))

export TI_SDK_PATH := $(abspath $(MAKEFILE_DIR)/../../../../../../..)
include $(TI_SDK_PATH)/make/host_os.mk
include $(TI_SDK_PATH)/imports_am13e230x.mk
include $(TI_SDK_PATH)/make/utils_commands.mk

syscfg-gui:
	$(SYSCFG_GUI_SCRIPT) --product $(TI_SDK_PATH)/.metadata/product.json --output $(MAKEFILE_DIR)/cmake_syscfg_generated/ $(MAKEFILE_DIR)/example.syscfg