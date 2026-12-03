# Cross-platform Makefile for binary signing in CCS post-build
# Usage: $(MAKE) -f ti_cst_sign_binary.mk sign-rom ELF_FILE=... DEVICE=... CG_TOOL_ROOT=... [KEY_INDEX=...] [ROM_IMG_VERSION=...] [MCUBOOT_IMG_VERSION=...] [SESSION=...] [SESSION_PASSWORD=...]
# Examples:
#   With --dev-session: $(MAKE) -f ... sign-rom ELF_FILE=app.out DEVICE=am13e230x CG_TOOL_ROOT=/path KEY_INDEX=1
#   With custom session: $(MAKE) -f ... sign-rom ELF_FILE=app.out DEVICE=am13e230x CG_TOOL_ROOT=/path KEY_INDEX=2 SESSION=mysession SESSION_PASSWORD=mypass

.PHONY: sign-rom sign-mcuboot

# Validate inputs
ifndef ELF_FILE
$(error ERROR: ELF_FILE not specified)
endif
ifndef CG_TOOL_ROOT
$(error ERROR: CG_TOOL_ROOT not specified)
endif
ifndef DEVICE
DEVICE := am13e230x
endif

# Signing session parameters
KEY_INDEX ?= 1
# ROM signing accepts an integer image version (1-4); MCUBOOT accepts a dotted version
ROM_IMG_VERSION ?= 1
MCUBOOT_IMG_VERSION ?= 1.0
SESSION ?=
SESSION_PASSWORD ?=

# Build session arguments
ifeq ($(SESSION),)
SESSION_ARGS := --dev-session
else
SESSION_ARGS := --session $(SESSION) --session-password $(SESSION_PASSWORD)
endif

# Check if ELF file exists
ifeq ($(wildcard $(ELF_FILE)),)
$(error ERROR: ELF file not found: $(ELF_FILE))
endif

# Platform detection
ifeq ($(OS),Windows_NT)
PLATFORM := Windows
OBJCOPY := $(CG_TOOL_ROOT)\bin\tiarmobjcopy.exe
CST_TOOL := $(LOCALAPPDATA)\tisecprov\sessions\ti_cst.exe
else
PLATFORM := Unix
OBJCOPY := $(CG_TOOL_ROOT)/bin/tiarmobjcopy
CST_TOOL := $(HOME)/.local/bin/ti_cst
endif

# Get directory and filename
ELF_DIR := $(dir $(ELF_FILE))
ifeq ($(ELF_DIR),)
ELF_DIR := .
endif
ELF_BASE := $(basename $(notdir $(ELF_FILE)))

# Output files
BIN_FILE := $(ELF_DIR)$(ELF_BASE)_temp.bin
SIGNED_BIN := $(ELF_DIR)$(ELF_BASE)_signed.bin
ROM_HEADER := $(ELF_DIR)rom_header.bin
ROM_TRAILER := $(ELF_DIR)rom_trailer.bin
MCUBOOT_HEADER := $(ELF_DIR)mcuboot_header.bin
MCUBOOT_TRAILER := $(ELF_DIR)mcuboot_trailer.bin

# TI CST availability check (convert backslashes so $(wildcard) works on Windows)
ifeq ($(wildcard $(subst \,/,$(CST_TOOL))),)
CST_FOUND := 0
else
CST_FOUND := 1
endif

ifeq ($(CST_FOUND),0)
# TI CST missing: warn and skip signing without failing the build
sign-rom sign-mcuboot:
	@echo "[SIGN] WARNING: TI CST not found at $(CST_TOOL)"
	@echo "[SIGN] Please install the TI CST. Skipping binary signing; output will be unsigned."
else

# ROM signing
sign-rom:
	@echo "[SIGN-ROM] Platform: $(PLATFORM)"
	@echo "[SIGN-ROM] Device: $(DEVICE)"
	@echo "[SIGN-ROM] Key Index: $(KEY_INDEX)"
	@echo "[SIGN-ROM] Image Version: $(ROM_IMG_VERSION)"
	@echo "[SIGN-ROM] Session Args: $(SESSION_ARGS)"
	@echo "[SIGN-ROM] ELF file: $(ELF_FILE)"
	@echo "[SIGN-ROM] Extracting binary..."
	$(OBJCOPY) --remove-section=.header --remove-section=.trailer --remove-section=.BCRConfig --remove-section=.BSLConfig --gap-fill=0xFF -O binary $(ELF_FILE) $(BIN_FILE)
	@echo "[SIGN-ROM] Signing binary..."
	$(CST_TOOL) --device $(DEVICE) sign-binary --binary $(BIN_FILE) $(SESSION_ARGS) --key-index $(KEY_INDEX) --img-version $(ROM_IMG_VERSION)
	@echo "[SIGN-ROM] Updating .header section..."
	$(OBJCOPY) --update-section=.header=$(ROM_HEADER) $(ELF_FILE)
	@echo "[SIGN-ROM] Updating .trailer section..."
	$(OBJCOPY) --update-section=.trailer=$(ROM_TRAILER) $(ELF_FILE)
	@echo "[SIGN-ROM] Cleaning up..."
	@rm -f $(BIN_FILE)
	@echo "[SIGN-ROM] Finished!"

# MCUBOOT signing
sign-mcuboot:
	@echo "[SIGN-MCUBOOT] Platform: $(PLATFORM)"
	@echo "[SIGN-MCUBOOT] Device: $(DEVICE)"
	@echo "[SIGN-MCUBOOT] Key Index: $(KEY_INDEX)"
	@echo "[SIGN-MCUBOOT] Image Version: $(MCUBOOT_IMG_VERSION)"
	@echo "[SIGN-MCUBOOT] Session Args: $(SESSION_ARGS)"
	@echo "[SIGN-MCUBOOT] ELF file: $(ELF_FILE)"
	@echo "[SIGN-MCUBOOT] Extracting binary..."
	$(OBJCOPY) --remove-section=.header --remove-section=.trailer --gap-fill=0xFF -O binary $(ELF_FILE) $(BIN_FILE)
	@echo "[SIGN-MCUBOOT] Signing binary..."
	$(CST_TOOL) --device $(DEVICE) imgtool-sign $(SESSION_ARGS) --key-index $(KEY_INDEX) --cmac 128 --img-version $(MCUBOOT_IMG_VERSION) --align 1 --header-size 0x20 --slot-size 0x30000 --pad-header $(BIN_FILE) $(SIGNED_BIN)
	@echo "[SIGN-MCUBOOT] Updating .header section..."
	$(OBJCOPY) --update-section=.header=$(MCUBOOT_HEADER) $(ELF_FILE)
	@echo "[SIGN-MCUBOOT] Updating .trailer section..."
	$(OBJCOPY) --update-section=.trailer=$(MCUBOOT_TRAILER) $(ELF_FILE)
	@echo "[SIGN-MCUBOOT] Cleaning up..."
	@rm -f $(BIN_FILE)
	@echo "[SIGN-MCUBOOT] Finished!"

endif
