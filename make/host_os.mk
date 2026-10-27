
# detect host OS
ifeq ($(OS),Windows_NT)
    OS_NAME:=WINDOWS
else
    UNAME_S:=$(shell uname -s)
    ifneq (,$(filter $(UNAME_S),Linux Darwin))
        OS_NAME:=LINUX
    endif
endif
