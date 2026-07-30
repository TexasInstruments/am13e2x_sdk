
# utility commands used in build
ifeq ($(OS_NAME),WINDOWS)
# CCS_PATH is defined in `imports_<device>.mk` which should be included before this makefile
    CYGWIN_PATH=$(CCS_PATH)/utils/cygwin
    export COPY=$(CYGWIN_PATH)/cp
    export COPYDIR=$(CYGWIN_PATH)/cp -r
    export ECHO=$(CYGWIN_PATH)/echo
    export MKDIR=$(CYGWIN_PATH)/mkdir -p
    export PWD=cd
    export PYTHON=python
    export RM=$(CYGWIN_PATH)/rm -f
    export RMDIR=$(CYGWIN_PATH)/rm -rf
    export SED=$(CYGWIN_PATH)/sed
    export SHELL=cmd.exe
    export SCRIPT_EXT=bat
    export TEE=$(CYGWIN_PATH)/tee
endif
ifeq ($(OS_NAME),LINUX)
    export COPY=cp
    export COPYDIR=cp -r
    export ECHO=echo
    export MKDIR=mkdir -p
    export PWD=pwd
    export PYTHON=python3
    export RM=rm -f
    export RMDIR=rm -rf
    export SED=sed
    export SCRIPT_EXT=sh
    export TEE=tee
endif

# SysConfig related variables
SYSCFG_NODE = $(SYSCFG_PATH)/nodejs/node
SYSCFG_NWJS = $(SYSCFG_PATH)/nw/nw
SYSCFG_GUI_SCRIPT=$(SYSCFG_PATH)/sysconfig_gui.$(SCRIPT_EXT)
